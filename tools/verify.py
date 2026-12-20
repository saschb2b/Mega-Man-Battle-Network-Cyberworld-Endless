#!/usr/bin/env python3
"""Run project checks in order. Repeat the last batch in this worktree with -.

  tools/verify.py scenarios routes + shot options/audio
  tools/verify.py probe layer --expect 'layer=1' --state hp,layer
  tools/verify.py -             # same arguments, current sources and environment
  tools/verify.py --show        # inspect those arguments without running them

Separate checks with a standalone +. shot uses cw.py --strict, probe adds
--no-picture. Other targets take their usual arguments. Full output goes to
.build/verify/last.log (one previous log kept). Exit on the first failure.
"""
from collections import deque
import json
from pathlib import Path
import re
import shlex
import signal
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / '.build' / 'verify'
BUILD = 'ui-atlas host linux test lint tiles town world pacing economy atlas tour xdiff xrecords npc-anims'.split()
TOOLS = 'heap3ds mp2k_verify old_checkpoint xproxy field_check'.split()
SPECIAL = ['shot', 'probe', 'scenarios']
IMPORTANT = re.compile(r'^FAIL|^KNOWN|^SKIP|^XPASS|(?i:\b(?:error|warning):)|\*\*\*|\b(?:OUTSIDE|OVER)\b|^ +closing:')


def commands(args):
    groups = [[]]
    for arg in args:
        if arg == '+':
            groups.append([])
        else:
            groups[-1].append(arg)
    if not all(groups):
        raise SystemExit('missing check before or after +')
    return groups


def command(group):
    target, *args = group
    if target in ('shot', 'probe'):
        return ['tools/cw.py', 'shot', '--strict'] + (['--no-picture'] if target == 'probe' else []) + args
    if target in TOOLS + ['scenarios']:
        return [f'tools/{target}.py', *args]
    if target in BUILD and '--update' not in args:
        return ['build.py', *group]
    raise SystemExit(f'expected a check from {" ".join(SPECIAL + BUILD + TOOLS)} (no --update)')


def report(group, lines, code):
    """The log is evidence. Only the child exit status decides success."""
    target = group[0]
    first, last, tail = [], deque(maxlen=6), deque(maxlen=6)
    skipped = {}
    count = 0
    failed = False
    for line in lines:
        if not line.strip():
            continue
        tail.append(line)
        if target == 'scenarios' and line.startswith('SKIP ') and '  needs ' in line:
            reason = line.split('  needs ', 1)[1].split(' in ', 1)[0]
            skipped[reason] = skipped.get(reason, 0) + 1
        elif (IMPORTANT.search(line) or line.startswith(('     step ', '     kept:', '     it passes now:'))
              or target in ('shot', 'probe') and ('--state' in group or ' · screen ' in line or
                 line.startswith(('picture ', 'until ', '(the route', 'frame ', 'frames differ:', 'state: ')))):
            failed |= line.startswith('FAIL')
            (first if count < 6 else last).append(line)
            count += 1
    # Keep bounded context even for long traces. Closing evidence and skip
    # counts should survive a flood of warnings.
    detail = first + ([f'... {count - 12} more in log'] if count > 12 else []) + list(last)
    if skipped:
        detail.append('SKIP ' + ', '.join(f'{n} need {what}' for what, n in skipped.items()))
    if code and not failed and not any(line.startswith(('until ', '(the route')) for line in detail):
        detail.extend(line for line in tail if line not in detail)
    if target not in ('shot', 'probe') and tail and tail[-1] not in detail:
        detail.append(tail[-1])
    return [line[:240] + ('…' if len(line) > 240 else '') for line in detail]


_SUBPROCESS_RUN = subprocess.run


def run_child(cmd, stdout):
    """Run child command forwarding termination signals and waiting for cleanup."""
    if subprocess.run is not _SUBPROCESS_RUN:
        return subprocess.run(cmd, cwd=ROOT, stdout=stdout, stderr=subprocess.STDOUT).returncode
    proc = subprocess.Popen(cmd, cwd=ROOT, stdout=stdout, stderr=subprocess.STDOUT)
    sigs = [s for s in (signal.SIGTERM, getattr(signal, 'SIGHUP', None), signal.SIGINT) if s is not None]
    prev = {}
    got = []

    def forward(sig, _frame):
        if got:
            return
        got.append(sig)
        if proc.poll() is None:
            try:
                proc.send_signal(sig)
            except OSError:
                pass

    for s in sigs:
        prev[s] = signal.signal(s, forward)
    try:
        while True:
            try:
                code = proc.wait(timeout=15 if got else None)
                return 128 + got[0] if got else code
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait(timeout=5)
                return 128 + got[0]
            except KeyboardInterrupt:
                forward(signal.SIGINT, None)
    finally:
        for s, old in prev.items():
            signal.signal(s, old)


def run(args, work=WORK):
    if not args or '--help' in args or '-h' in args:
        print(__doc__, 'Checks:', *SPECIAL, *BUILD, *TOOLS)
        return 0
    saved = work / 'args.json'
    if args in (['-'], ['--show']):
        if not saved.exists():
            raise SystemExit('no previous batch in this worktree')
        previous = json.loads(saved.read_text(encoding='utf-8'))
        if args == ['--show']:
            print(' '.join(map(shlex.quote, previous)))
            return 0
        args = previous
    groups = commands(args)
    calls = [command(group) for group in groups]
    work.mkdir(parents=True, exist_ok=True)
    saved.write_text(json.dumps(args), encoding='utf-8')
    path = work / 'last.log'
    if path.exists():
        path.replace(work / 'previous.log')
    with path.open('w+b') as log:
        for i, (group, call) in enumerate(zip(groups, calls), 1):
            log.write(('$ ' + ' '.join(map(shlex.quote, call)) + '\n').encode())
            start = log.tell()
            log.flush()
            began = time.monotonic()
            code = run_child([sys.executable, *call], log)
            elapsed = time.monotonic() - began
            log.seek(start)
            lines = (line.decode(errors='replace').rstrip() for line in log)
            summary = report(group, lines, code)
            status = f'FAIL exit {code}' if code else 'ok'
            verdict = f'[{i}/{len(groups)}] {group[0]} {status} ({elapsed:.1f}s)'
            log.write(('\n' + verdict + '\n').encode())
            print(verdict, *summary, sep='\n', flush=True)
            if code:
                print(f'Full log: {path.relative_to(ROOT) if work == WORK else path}')
                return code if code > 0 else 128 - code
    return 0


if __name__ == '__main__':
    sys.exit(run(sys.argv[1:]))
