#!/usr/bin/env python3
"""The PSP build played in PPSSPP as a PSP has it: 51 MB for the program, 333
MHz (docs/devtools/psp-play.md, docs/engine/emulation/small-handhelds.md).

    python3 build.py psp                              # build/psp/EBOOT.PBP, with a developer's options
    python3 tools/psp_play.py                         # every session below, each judged
    python3 tools/psp_play.py layers snow             # two of them
    python3 tools/psp_play.py --list
    python3 tools/psp_play.py mine --args "--scene emu --seed 5 --dev dark" --seconds 90
    python3 tools/psp_play.py start --profile         # and the functions each second went to

A session starts the EBOOT on a memory stick of its own (kept between runs
with --keep: its ROMs' hashes, its boot state, its save), with args.txt's
words for its command line, and ends at an emulated second. Its pictures,
their sheet (NAME.png), log.txt and the profile are in .build/psp-play.

It fails where the game never drew a frame of its own, ran out of the time
it had or ended before it was up (a crash), could not load the run it was
asked to go on with, had SDL refuse a texture (more than 512 pixels wide
draws nothing), left less than 512 KB of the heap free, or showed frames at
a pace under 55 a second in more than one second of thirty, under 45 in any,
beside a layer's making and a scene's change (a wait of 0.1 to 0.5 seconds,
told apart). PPSSPP counts about a cycle for each instruction and no cache
miss, so its times are the least a PSP takes: a frame's work wants to stay
under 12 ms of its 16.7. The runner is the one psp_bench.py builds
(--bench DIR: another checkout's).
"""
import argparse
import bisect
import collections
import glob
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import in_docker  # noqa: E402  (docker run's user: tools/in_docker.py)
import psp_bench  # noqa: E402

GAME = 'PSP/GAME/cyberworld-endless'
LOADED_AT = 0x08804000        # where a PSP's kernel, and PPSSPP, puts the program
SPARE_KB = 512                # of the heap, at the least
SHOWN = 55                    # frames a second, at the least
LEAST = 45                    # ... in the one second of thirty that may be slower
WAIT = 100                    # ms with no new picture, from where on it is a wait and not a slow frame


def mash(n, every=10):
    """A pressed `n` times, one each `every` frames (the table holds 512 steps, two a press)"""
    return f'4:A,{every - 4}:,' * n


# from the foot of the stairs through Lan's house and out of its door
HOUSE = '100:DOWN+LEFT,6:,60:DOWN,6:,120:DOWN+RIGHT,6:,50:UP+RIGHT,6:,70:DOWN+RIGHT,6:,40:DOWN+LEFT,6:,60:DOWN,240:,'
AROUND = '90:UP,90:RIGHT,90:DOWN,90:LEFT,' * 4 + '200:,'
STROLL = '150:UP+RIGHT,60:,100:DOWN+LEFT,60:,120:UP,120:,' + AROUND
# every line of the opening paged, from the bed to the PC, jacked in, Lan's HP's words, along it onto the pink pad
OPENING = '200:,' + mash(236, 36) + '60:,60:LEFT,6:,6:R,600:,' + mash(9, 36) + '540:UP+RIGHT,300:,'

# name: (emulated seconds, args.txt, env.txt's lines, what it goes through)
SESSIONS = {
    'start': (30, '', '', 'the start, the opening on the TV and the title'),
    'layers': (150, '--scene emu --seed 3 --dev quiet', 'CYBERWORLD_AUTOPILOT=1', 'three layers and the guardian, played by the autopilot'),
    'snow': (75, '--scene town --seed 2 --dev season=1 --input 200:,' + mash(60) + '24:DOWN,200:,' + HOUSE + mash(30) + STROLL, '',
             "Lan's house and Central Town in the snow"),
    'evening': (75, '--scene home --run-depth 13 --seed 3 --dev quiet --input 200:,' + mash(60) + '6:R,60:,6:LEFT,10:,6:A,60:,6:A,600:,'
                '100:DOWN+RIGHT,6:,30:DOWN+LEFT,6:,30:DOWN,200:,' + HOUSE + mash(30) + STROLL, '', "out of Lan's HP into the town in the evening"),
    'glitch': (60, '--scene emu --seed 3 --dev quiet,side=4,glitchstage=5 --input 200:,' + mash(60) + AROUND, '', 'a Glitch layer that turns'),
    'crosstalk': (60, '--scene emu --seed 4 --run-depth 5 --setup endless,0,0,0,0,5 --dev side=5,crosstalk=2,quiet --input 200:,' + mash(60) + AROUND, '',
                  'a Crosstalk layer over its sky'),
    'dark': (75, '--scene emu --seed 5 --run-depth 5 --dev dark --input 200:,' + mash(160) + AROUND, '', 'a liberation'),
    'story': (215, '--scene town --seed 2 --dev story=1,season=-1 --input ' + OPENING, '', "the story's opening, the way into the Net and the first layer"),
    'lab': (90, '--scene town --seed 2 --setup endless --run-depth 13 --dev story=19', 'CYBERWORLD_AUTOPILOT=1',
            'a night at the lab with everybody in it, and what the great display shows'),
    'dream': (90, '--scene town --seed 2 --dev story=27,storytold=67108862 --input 420:,' + '6:RIGHT,70:,' * 6 + '6:LEFT,8:,' * 6 + '90:,' +
              '6:A,700:,6:START,300:,' + '6:RIGHT,60:,6:A,400:,6:START,300:,' * 3 + '6:B,240:,' + mash(20, 36), '',
              'Dream Land with everything told: along the row, four dreams and out of it'),
    'pet': (60, '--scene town --seed 2 --input 200:,' + mash(60) + '6:START,90:,' + '6:DOWN,20:,' * 6 + '6:A,120:,6:B,60:,' +
            '6:DOWN,20:,6:A,120:,6:B,90:,' * 6, '', "the PET's pages"),
    'again': (60, '--scene title --input 300:,6:START,60:,6:START,60:,6:A,400:,' + mash(40) + AROUND, '', 'a second start: CONTINUE from the title'),
}
# what a session's memory stick has been through before it: another start, not judged
BEFORE = {'again': (30, '--scene emu --seed 3 --dev quiet --input 200:,' + mash(40) + AROUND, '')}


def lay_out(name, eboot, args, env, keep):
    """The session's memory stick: the EBOOT, args.txt and env.txt, the frame log on"""
    stick = os.path.join(ROOT, '.build', 'psp-play', name, 'ms')
    game = os.path.join(stick, GAME)
    if not keep:
        shutil.rmtree(stick, ignore_errors=True)
    os.makedirs(os.path.join(game, 'rom'), exist_ok=True)
    shutil.copy(eboot, os.path.join(game, 'EBOOT.PBP'))
    shutil.copy(os.path.join(ROOT, 'src', 'director', 'nt-warrior.ctv'), game)   # (what the TV plays, beside the EBOOT)
    for file, words in (('args.txt', args + '\n'), ('env.txt', env + '\n')):
        with open(os.path.join(game, file), 'w', encoding='utf-8') as f:
            f.write(words)
    settings = os.path.join(game, 'settings.ini')
    if not os.path.exists(settings):
        with open(settings, 'w', encoding='utf-8') as f:
            f.write('frame_log = on\n')
    log = os.path.join(game, 'log.txt')
    if os.path.exists(log):
        os.remove(log)
    return stick


def ppsspp(bench, stick, out, seconds, shots, env, wall=1800):
    """PPSSPP on the stick for `seconds` emulated ones, a picture at each of `shots`; its exit status"""
    roms = os.environ.get('CYBERWORLD_ROM_DIR', os.path.expanduser('~/.cache/mmbn-ref/roms'))
    at = ','.join(f'{s}:/out/s{s:04d}.png' for s in shots)
    said = [a for k, v in env.items() for a in ('-e', f'{k}={v}')]
    with open(os.path.join(out, 'ppsspp.log'), 'w', encoding='utf-8') as log:
        return subprocess.call(['docker', 'run', '--rm', '--name', f'cw-psp-play-{os.getpid()}', '--cpus', '2', '--shm-size=256m',
                                '--user', in_docker.user(), '-e', 'HOME=/tmp', *said, '-v', f'{bench}:/w:ro', '-v', f'{stick}:/s/ms', '-v', f'{out}:/out',
                                '-v', f'{roms}:/s/ms/{GAME}/rom:ro', psp_bench.PPSSPP_IMAGE, '/w/ppsspp/build-headless/PPSSPPHeadless',
                                '--memstick=/s/ms', f'--timeout-wall={wall}', f'--timeout-emulated={seconds}', f'--screenshot-at={at}',
                                f'/s/ms/{GAME}/EBOOT.PBP'], stdout=log, stderr=subprocess.STDOUT)


FRAMES = re.compile(r"frames: (\d+) shown, .*?gaps [\d.]+-([\d.]+) ms .*? a frame's update ([\d.]+) ms .*?, drawing ([\d.]+) ms, .*? the longest update and drawing ([\d.]+) ms")
HEAP = re.compile(r'heap \d+ KB in use, (\d+) KB at most of (\d+) KB')
REFUSED = re.compile(r'Texture dimensions|Couldn.t create texture|Out of memory')


def judge(log):
    """What the session's log.txt says: its lines to print, and what is wrong"""
    seconds, waits, made, wrong, notes, most, heap, loading = [], [], [], [], [], 0, 0, True
    for line in log.splitlines():
        m = FRAMES.match(line)
        if line.startswith('net: layer made in'):
            made.append(line[5:])
            loading = True
        elif m:
            shown, gap, update, drawing, longest = int(m[1]), float(m[2]), float(m[3]), float(m[4]), float(m[5])
            h = HEAP.search(line)
            if h:
                most, heap = max(most, int(h[1])), int(h[2])
            if not loading:
                # (one wait for a change of scene is no slow second: the pace of what is left of it counts)
                seconds.append((shown if gap < WAIT else shown * 1000 / (1000 - gap), update + drawing, longest))
                waits += [gap] if gap >= WAIT else []
            loading = longest > 500      # (the second a layer was made in, or the start)
        elif line.startswith('psp: SDL: ') and REFUSED.search(line):
            wrong.append(line[5:])
        elif line.startswith('resume: ') and 'did not load' in line:
            wrong.append(line)
        elif line.startswith('psp: no room'):
            notes.append(line[5:])
    if not seconds:
        return [], ['no second of frames in log.txt: the game never got going'] + wrong
    slow = [s[0] for s in seconds if s[0] < SHOWN]
    if slow:
        many = len(slow) > len(seconds) // 30 or min(slow) < LEAST
        (wrong if many else notes).append(f'{len(slow)} of {len(seconds)} seconds under {SHOWN} frames, {min(slow):.0f} the fewest')
    if heap and heap - most < SPARE_KB:
        wrong.append(f'{heap - most} KB of the heap to spare, {SPARE_KB} wanted')
    works = sorted(s[1] for s in seconds)
    said = [f'{len(seconds)} seconds, {sum(s[0] for s in seconds) / len(seconds):.1f} frames shown in each; '
            f'a frame {works[len(works) // 2]:.1f} ms of work, {works[-1]:.1f} in the slowest second, the longest {max(s[2] for s in seconds):.1f}',
            f'heap {most} KB at most of {heap}'] + ([f'{len(waits)} waits of {min(waits):.0f} to {max(waits):.0f} ms beside a layer made'] if waits else [])
    return said + made + notes, wrong


def functions(elf):
    """The program's functions, by address"""
    out = subprocess.run(['docker', 'run', '--rm', '-v', f'{os.path.dirname(elf)}:/e:ro', psp_bench.PSPDEV, 'psp-nm', '-n', f'/e/{os.path.basename(elf)}'],
                         capture_output=True, text=True, check=True).stdout
    rows = [l.split() for l in out.splitlines()]
    return [(int(r[0], 16), r[2]) for r in rows if len(r) == 3 and r[1] in 'tT']


def profile(path, elf, top=9):
    """Each second's functions, by the share of its samples; - is outside the program: the code gpSP wrote, or the kernel's wait"""
    table = functions(elf)
    starts = [t[0] for t in table]
    seconds = collections.defaultdict(collections.Counter)
    with open(path, encoding='utf-8') as f:
        for line in f:
            second, pc, _, hits = line.split()
            at = int(pc, 16) - LOADED_AT
            i = bisect.bisect_right(starts, at) - 1
            seconds[int(second)][table[i][1] if 0 <= at <= starts[-1] + 0x10000 and i >= 0 else '-'] += int(hits)
    for s in sorted(seconds):
        all_of_it = sum(seconds[s].values())
        print(f'{s:4d} ' + ', '.join(f'{name} {100 * n / all_of_it:.0f}%' for name, n in seconds[s].most_common(top)))


def sheet(out, path):
    """The session's pictures side by side, each the PSP's whole screen at half its size"""
    from PIL import Image, ImageDraw
    shots, cols = sorted(glob.glob(os.path.join(out, 's*.png'))), 6
    if not shots:
        return False
    page = Image.new('RGB', (cols * 244, (len(shots) + cols - 1) // cols * 152), (64, 64, 64))
    for i, shot in enumerate(shots):
        x, y = i % cols * 244, i // cols * 152
        page.paste(Image.open(shot).convert('RGB').crop((0, 0, 480, 272)).resize((240, 136)), (x + 2, y + 14))
        ImageDraw.Draw(page).text((x + 4, y + 1), f'{int(os.path.basename(shot)[1:5])} s', fill=(255, 255, 160))
    page.save(path)
    return True


def play(name, seconds, args, env, a):
    """The session, its verdict printed; whether it passed"""
    out = os.path.join(ROOT, '.build', 'psp-play', name)
    before = None if a.keep else BEFORE.get(name)
    if before:
        ppsspp(a.bench, lay_out(name, a.eboot, *before[1:], keep=False), out, before[0], [before[0] - 1], {'CW_USER_MB': a.mb})
    stick = lay_out(name, a.eboot, args, env, a.keep or bool(before))
    for old in glob.glob(os.path.join(out, 's*.png')) + [os.path.join(out, 'prof.txt')]:
        if os.path.exists(old):
            os.remove(old)
    said = {'CW_USER_MB': a.mb, **({'CW_PROF': '/out/prof.txt'} if a.profile else {})}
    code = ppsspp(a.bench, stick, out, seconds, range(a.every, seconds, a.every), said)
    try:
        with open(os.path.join(stick, GAME, 'log.txt'), encoding='utf-8', errors='replace') as f:
            log = f.read()
    except FileNotFoundError:
        log = ''
    with open(os.path.join(out, 'log.txt'), 'w', encoding='utf-8') as f:
        f.write(log)
    lines, wrong = judge(log)
    if code:
        wrong.append(f'PPSSPP ended with {code} (ppsspp.log)')
    with open(os.path.join(out, 'ppsspp.log'), encoding='utf-8', errors='replace') as f:
        ran = [line for line in f.read().splitlines() if not line.startswith('Screenshot saved')]
    if not any(line.startswith('TIMEOUT (emulated)') for line in ran):
        wrong.append(f'the game ended before its {seconds} seconds were up: ' + (ran[0] if ran else 'ppsspp.log has no word on it'))
    pictures = sheet(out, out + '.png')
    print(f"{name}: {'FAILED' if wrong else 'passed'}" + (f', {out}.png' if pictures else ''))
    for line in [*wrong, *lines]:
        print('  ' + line[:200])
    if a.profile and os.path.exists(os.path.join(out, 'prof.txt')):
        profile(os.path.join(out, 'prof.txt'), os.path.join(os.path.dirname(a.eboot), 'cyberworld-endless.elf'))
    return not wrong


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n', maxsplit=1)[0])
    ap.add_argument('names', nargs='*', help='sessions (all of them), or a name of your own with --args')
    ap.add_argument('--args', help='args.txt of a session of your own')
    ap.add_argument('--env', default='', help="... and env.txt's line, NAME=VALUE")
    ap.add_argument('--seconds', type=int, default=0, help='emulated seconds')
    ap.add_argument('--every', type=int, default=5, help='a picture each N emulated seconds')
    ap.add_argument('--keep', action='store_true', help='on the memory stick as the last run left it: a second start')
    ap.add_argument('--mb', type=int, default=51, help="what a PSP gives a program (PPSSPP's own is 56)")
    ap.add_argument('--profile', action='store_true', help='each second by function')
    ap.add_argument('--eboot', default=os.path.join(ROOT, 'build', 'psp', 'EBOOT.PBP'))
    ap.add_argument('--bench', default=os.path.join(ROOT, '.build', 'psp-bench'))
    ap.add_argument('--list', action='store_true')
    a = ap.parse_args()
    sys.stdout.reconfigure(line_buffering=True)   # (each session's verdict as it is in, into a log too)
    if a.list:
        for name, (seconds, _, _, what) in SESSIONS.items():
            print(f'{name:10s} {seconds:4d} s  {what}')
        return 0
    a.eboot, a.bench = os.path.abspath(a.eboot), os.path.abspath(a.bench)
    if not os.path.exists(a.eboot):
        sys.exit(f'psp_play: no {a.eboot}: python3 build.py psp')
    psp_bench.setup_ppsspp(a.bench)
    if a.args is not None:
        return 0 if play((a.names or ['mine'])[0], a.seconds or 60, a.args, a.env, a) else 1
    unknown = [n for n in a.names if n not in SESSIONS]
    if unknown:
        sys.exit(f'psp_play: {", ".join(unknown)}: not a session (--list), and no --args')
    passed = []
    for name in a.names or SESSIONS:
        seconds, args, env, _ = SESSIONS[name]
        passed.append(play(name, a.seconds or seconds, args, env, a))
    return 0 if all(passed) else 1


if __name__ == '__main__':
    sys.exit(main())
