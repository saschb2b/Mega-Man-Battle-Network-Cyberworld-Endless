#!/usr/bin/env python3
"""field_check.py [--shapes surrounded,wide,narrow] [--versions 0,2] [--only NAME ...] [--jobs N] [--fight FRAMES]:
can every virus family's battle be won on each of a liberation's fields (issue #987; docs/devtools/field-check.md).

A liberation's battle sets its foes out on BN5's fields (src/director/liberation_field.c): MegaMan's four columns, his
two, or Surrounded, the enemy's columns 1-2 and 5-6 with him between. BN6's own families never met those fields, and
the ones moved from BN5 and BN4 met them only in their own games: Shrubby walked off the field's edge on a Surrounded
field and the game stood still (issue #987). So every family the engine holds, BN6's 29, BN5's moved and BN4's, at
each version asked, is fought on each field asked: three of it set out by the foes step, the autopilot fighting and
MegaMan unable to fall (--dev god, hp=9999: a V3's blow passes 100 HP in one), FIGHT frames for them to move, cross and use what they hold, then the wipe step
(every foe's HP 0). The battle must then end and the map come back: a game that stood still, crashed or kept its
battle FAILs, with the frame BN6's own count stopped at.

Runs the host build (build/host/cyberworld, tools/cw.py's), BN5's and BN4's ROMs beside BN6's where they are read
(the default ROM folder, ~/.cache/mmbn-ref/roms). Local only, as everything that needs the game. Exits 0 when every
battle could be won."""
import argparse
import json
import os
import re
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cw  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
START = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 1 --net-biome 0 --dev god,quiet,hp=9999'
XV_FIRST_ID = 0x200   # (src/emu/xvirus.h: the moved families' first enemy id)
BN6_FAMILIES = 29     # (BN6's virus AI indexes 1-29, version v of family f at enemy id 1 + 6 (f - 1) + v)

# (each field: its pattern for the foes step, MegaMan's panel, the three foes' panels; column then row)
SHAPES = {
    'surrounded': ('sides@33 mm@32', ('52', '12', '23')),   # two on the right pair, one on the left: one crosses
    'wide': ('sides@30 mm@22', ('52', '61', '63')),          # MegaMan's four columns, theirs 5-6
    'narrow': ('sides@3C mm@12', ('42', '51', '63')),        # MegaMan's two, theirs 3-6
}


def families():
    """(name, first enemy id) of every family the engine holds: BN6's own, BN5's moved (tests/xdiff/families.json) and
    BN4's (src/emu/xvirus_bn4.c's recipes)"""
    out = [(f'BN6 AI {f}', 1 + 6 * (f - 1)) for f in range(1, BN6_FAMILIES + 1)]
    with open(os.path.join(ROOT, 'tests', 'xdiff', 'families.json')) as f:
        out += [(f'{fam["name"]} (BN5)', int(fam['ids6'][0], 0)) for fam in json.load(f)['families']]
    with open(os.path.join(ROOT, 'src', 'emu', 'xvirus_bn4.c')) as f:
        text = f.read()
    for name, plus in re.findall(r'\.name = "(\w+) \(BN4\'s\)",.*?\.first_id = XV_FIRST_ID \+ (0x[0-9A-Fa-f]+)', text, re.S):
        out.append((f'{name} (BN4)', XV_FIRST_ID + int(plus, 16)))
    return out


def word(state, key):
    for line in state.splitlines():
        if line.startswith(key + ' '):
            return line[len(key) + 1:]
    return ''


def battle(name, first, version, shape, fight):
    """one battle: (verdict, its line)"""
    sides, panels = SHAPES[shape]
    foe = f'{first + version:X}'
    spec = ' '.join(f'{foe}@{p}' for p in panels) + ' ' + sides
    # (a process each: the games' folders are named by it, tools/cw.py's one_shot)
    p = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'cw.py'), 'shot', START, '--do',
                        f'wait 300; foes {spec}; wait {fight}; wipe', '--until', 'screen=map', '--limit', '2400',
                        '--no-picture'], cwd=ROOT, capture_output=True, text=True)
    state = p.stdout
    if p.returncode or not state.startswith('frame '):
        return 'FAIL', f'{name} v{version} {shape}: the game stopped ({(p.stdout + p.stderr).strip()[-300:]})'
    # (a battle the autopilot won before the wipe is counted among the deleted, not always among the battles)
    if '· screen battle ·' not in state.split('\n')[0] and '· screen map ·' not in state.split('\n')[0]:
        return 'FAIL', f'{name} v{version} {shape}: MegaMan fell or the run ended ({state.splitlines()[0]})'
    if all(word(state, k) in ('', '0') for k in ('battles', 'viruses', 'navis')):
        return 'SKIP', f'{name} v{version} {shape}: no battle began (foes {spec})'
    end, gameframe = state.split()[1], word(state, 'gameframe')
    if '· screen map ·' in state.split('\n')[0]:
        return 'PASS', f'{name} v{version} {shape}: won'
    return 'FAIL', (f'{name} v{version} {shape}: still {word(state, "doing")} at frame {end}, BN6\'s own count at '
                    f'{gameframe} (foes {spec})')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[1])
    ap.add_argument('--shapes', default='surrounded,wide,narrow')
    ap.add_argument('--versions', default='0,2', help='versions from 0 (V1); 2 is V3')
    ap.add_argument('--only', nargs='*', help='families whose name holds one of these')
    ap.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 2) // 2))
    ap.add_argument('--fight', type=int, default=2400, help='frames fought before the wipe')
    a = ap.parse_args()
    cw.build('host')
    shapes = a.shapes.split(',')
    for s in shapes:
        if s not in SHAPES:
            sys.exit(f'no field {s!r} ({", ".join(SHAPES)})')
    fams = [f for f in families() if not a.only or any(o.lower() in f[0].lower() for o in a.only)]
    work = [(n, i, int(v), s) for n, i in fams for v in a.versions.split(',') for s in shapes]
    print(f'{len(work)} battles: {len(fams)} families, versions {a.versions}, {", ".join(shapes)}; {a.jobs} at once', flush=True)
    t0, lock, tally = time.time(), threading.Lock(), {'PASS': 0, 'FAIL': 0, 'SKIP': 0}
    fails = []

    def go(w):
        verdict, line = battle(*w, a.fight)
        with lock:
            tally[verdict] += 1
            print(f'{verdict} {line}', flush=True)
            if verdict == 'FAIL':
                fails.append(line)

    with ThreadPoolExecutor(a.jobs) as ex:
        list(ex.map(go, work))
    print(f'\n{tally["PASS"]} won, {tally["FAIL"]} FAIL, {tally["SKIP"]} skipped, in {time.time() - t0:.0f} s')
    for line in fails:
        print(f'FAIL {line}')
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
