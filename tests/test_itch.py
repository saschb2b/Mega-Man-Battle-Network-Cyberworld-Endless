#!/usr/bin/env python3
"""tools/itch.py's download, checked before anything is pushed (docs/project/itch.md): the release's SHA256SUMS.txt
read, a file's check (missing, not the release's bytes), a stalled fetch cut and tried again, and a file that stays
wrong stopping the push, named. A fake `gh` stands on PATH and serves a folder of release files; butler is never
called and itch.io is never reached. build.py test runs it."""
import hashlib
import os
import shutil
import stat
import sys
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import itch  # noqa: E402

FAKE_GH = '''#!{python}
import os, sys, time
args = sys.argv[1:]
dest = args[args.index('--dir') + 1]
names = [args[i + 1] for i, a in enumerate(args) if a == '--pattern']
state, release = os.environ['FAKE_STATE'], os.environ['FAKE_RELEASE']
stall, wrong = os.environ.get('FAKE_STALL'), os.environ.get('FAKE_WRONG')
for name in names:
    data = open(os.path.join(release, name), 'rb').read()
    marker = os.path.join(state, 'asked-' + name)
    first = not os.path.exists(marker)
    open(marker, 'w').close()
    if name == wrong:
        data = data[:len(data) // 2]         # a stalled copy, kept every time it is asked for
    if name == stall and first:
        open(os.path.join(dest, name), 'wb').write(data[:len(data) // 2])
        time.sleep(600)                      # the connection hangs: nothing more comes
    open(os.path.join(dest, name), 'wb').write(data)
'''


def sha(data):
    return hashlib.sha256(data).hexdigest()


SUMS = 'SHA256SUMS.txt'   # the release's file of sums, as the workflow publishes it


# (the fake gh is a script with a #! line, which Windows cannot start: there `gh` is the real
# one, which would reach GitHub; build.py test run on Windows skips these, CI runs them on Linux)
@unittest.skipIf(os.name == 'nt', 'the fake gh is a #! script, which Windows cannot run')
class ItchDownload(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix='itch-test-')
        self.release = os.path.join(self.tmp, 'release')
        self.state = os.path.join(self.tmp, 'state')
        self.work = os.path.join(self.tmp, 'itch')
        os.makedirs(self.release)
        os.makedirs(self.state)
        self.names = [name for _, name, _ in itch.CHANNELS]
        self.data = {name: f'release file {i} {name}\n'.encode() * (40 + i) for i, name in enumerate(self.names)}
        for name, data in self.data.items():
            with open(os.path.join(self.release, name), 'wb') as f:
                f.write(data)
        with open(os.path.join(self.release, SUMS), 'w', encoding='utf-8') as f:
            for name in self.names:
                f.write(f'{sha(self.data[name])}  {name}\n')
        fake = os.path.join(self.tmp, 'bin')
        os.makedirs(fake)
        gh = os.path.join(fake, 'gh')
        with open(gh, 'w', encoding='utf-8') as f:
            f.write(FAKE_GH.format(python=sys.executable))
        os.chmod(gh, os.stat(gh).st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)
        self.env = {k: os.environ.get(k) for k in ('PATH', 'FAKE_STATE', 'FAKE_RELEASE', 'FAKE_STALL', 'FAKE_WRONG')}
        os.environ.update(PATH=fake + os.pathsep + self.env['PATH'], FAKE_STATE=self.state, FAKE_RELEASE=self.release,
                          FAKE_STALL='', FAKE_WRONG='')
        self.saved = (itch.WORK, getattr(itch, 'STALL', None))
        itch.WORK, itch.STALL = self.work, 2

    def tearDown(self):
        itch.WORK, itch.STALL = self.saved
        for k, v in self.env.items():
            if v is None:
                os.environ.pop(k, None)
            else:
                os.environ[k] = v
        shutil.rmtree(self.tmp, ignore_errors=True)

    def where(self, tag='v9.9.9'):
        return os.path.join(self.work, tag)

    def test_the_sums_read_and_a_file_checked(self):
        folder = os.path.join(self.tmp, 'folder')
        os.makedirs(folder)
        digests = {name: sha(data) for name, data in self.data.items()}
        names = self.names[:4]
        # one whole, one truncated, one with another file's bytes, one missing
        with open(os.path.join(folder, names[0]), 'wb') as f:
            f.write(self.data[names[0]])
        with open(os.path.join(folder, names[1]), 'wb') as f:
            f.write(self.data[names[1]][:10])
        with open(os.path.join(folder, names[2]), 'wb') as f:
            f.write(self.data[names[3]])
        bad = itch.check(folder, names, digests)
        self.assertEqual([n for n, _ in bad], [names[1], names[2], names[3]])
        self.assertIn('partial download', bad[0][1])
        self.assertEqual(itch.read_sums(os.path.join(self.release, SUMS)), {n: sha(self.data[n]) for n in self.names})

    def test_a_stalled_fetch_is_cut_and_fetched_again(self):
        os.environ['FAKE_STALL'] = self.names[3]
        where = itch.download('v9.9.9')
        self.assertEqual(where, self.where())
        digests = itch.read_sums(os.path.join(where, SUMS))
        self.assertEqual(itch.check(where, self.names, digests), [])
        self.assertTrue(os.path.exists(os.path.join(self.state, 'asked-' + self.names[3])))
        self.assertEqual([f for f in os.listdir(where) if f.startswith('fetch-')], [])

    def test_a_file_that_stays_wrong_stops_the_push_named(self):
        os.environ['FAKE_WRONG'] = self.names[5]
        with self.assertRaises(SystemExit) as stop:
            itch.download('v9.9.9')
        self.assertIn(self.names[5], str(stop.exception))
        self.assertIn('not pushed', str(stop.exception))
        self.assertNotIn(self.names[4], str(stop.exception))
        # (push takes its files through download first: butler is never reached)
        butler = itch.butler
        itch.butler = lambda: self.fail('butler was called: the push should have stopped before it')
        try:
            with self.assertRaises(SystemExit):
                itch.push('v9.9.9', False, True)
        finally:
            itch.butler = butler


if __name__ == '__main__':
    result = unittest.main(exit=False, verbosity=1)
    sys.exit(0 if result.result.wasSuccessful() else 1)
