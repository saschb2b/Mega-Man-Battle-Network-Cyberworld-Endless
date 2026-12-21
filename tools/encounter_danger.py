#!/usr/bin/env python3
"""encounter_danger.py families|pairs|battles FILE [--jobs N] [--seeds 3,5] [--out FILE]:
what a battle costs MegaMan, measured in BN6's engine (the encounter groups'
measuring, docs/game/progression/encounter-groups.md; docs/devtools/encounter-tags.md).

By default, families and battles run twice, headless, MegaMan at 2000 HP
(`--dev quiet,hp=2000`, the `foes` step, CYBERWORLD_BATTLE_PROBE's lines):

  idle   MegaMan stands at his panel and does nothing for some 20 seconds: the HP
         he loses in 20 (the battle's pressure on a standing
         target), the panels of his side that changed type, those the enemy
         took, and whether more enemies came than the battle set (a summon).
  fight  the test autopilot fights it with the starting folder: the HP it
         loses, whether it wins inside 50 seconds, and how long that takes.
  rows, columns, cross   optional fixed movement inputs without attacking.
         Use a separate output file. These do not set balance numbers.

`families` fights every family of tools/encounter_data/tags.tsv alone at V1
(its tricks and its pressure); `pairs` every two families of the pool
together at V1, standing where their leans put them, idle alone (the pairs'
pass: which two press harder together than their own pressures add up to;
rows already in --out are not fought again, so a run stopped goes on);
`battles FILE` the battles of a file of lines
"label<TAB>ID@CR/ID@CR..." (enemy ids in hex at column and row, as the foes
step takes them). Rows are appended to --out (tab separated, numbers and
our own labels alone). Needs the ROMs (local only) and the host build
(`build.py host`); one battle is one run of about ten seconds."""
import argparse
import concurrent.futures
import itertools
import os
import re
import shutil
import subprocess
import sys
import in_docker  # noqa: E402  (a path as the container sees it: tools/in_docker.py)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK = os.path.join(ROOT, '.build', 'encounter')
DATA = os.path.join(ROOT, 'tools', 'encounter_data')
ROM_DIR = os.environ.get('CYBERWORLD_ROM_DIR', os.path.expanduser('~/.cache/mmbn-ref/roms'))
PROBE = re.compile(r'^probe t(\d+) phase ([0-9a-f]+) hp (-?\d+) foes (\d+) foehp (\d+) panels (\S+)')
IDLE_FRAMES, FIGHT_FRAMES = 1300, 3000
# Fixed inputs, never a reaction to the foe. A hit, a pull or a missing panel can interrupt a step.
STEPS = {'rows': ('UP', 'DOWN', 'DOWN', 'UP'),
         'columns': ('LEFT', 'RIGHT', 'RIGHT', 'LEFT'),
         'cross': ('UP', 'DOWN', 'RIGHT', 'LEFT', 'DOWN', 'UP', 'LEFT', 'RIGHT')}
COLUMNS = ['label', 'mode', 'spec', 'seed', 'frames', 'won', 'hp_lost', 'pressure20', 'own_panels', 'foe_panels', 'taken', 'foes', 'foes_most']


def run_one(label, spec, mode, seed):
    """One battle of `spec`, idle or fought: its row (a dict), None where the battle never began."""
    name = re.sub(r'[^A-Za-z0-9]+', '_', f'{label}_{mode}_{seed}')
    data = os.path.join(WORK, 'runs', name)
    shutil.rmtree(data, ignore_errors=True)
    os.makedirs(data)
    env = dict(os.environ, CYBERWORLD_BATTLE_PROBE='1', CYBERWORLD_ROM_DIR=ROM_DIR, CYBERWORLD_DOCKER_NAME='encounter')
    if mode != 'fight':
        # Leave the Custom screen with no chip. Move on one axis or across both, or stand still.
        walk = f'{IDLE_FRAMES + 200}:'
        if mode in STEPS:
            steps = STEPS[mode]
            walk = ','.join(f'3:{steps[i % len(steps)]},27:' for i in range((IDLE_FRAMES + 200) // 30))
        script = '200:,' + '4:A,26:,' * 40 + f'0:foes {spec},260:,4:START,10:,4:A,{walk}'
        frames = 200 + 1200 + 274 + IDLE_FRAMES + 200
    else:
        env['CYBERWORLD_AUTOPILOT'] = '1'
        script = f'400:,0:foes {spec},{FIGHT_FRAMES + 400}:'
        frames = 400 + FIGHT_FRAMES + 400
    cmd = ['nice', '-n', '10', sys.executable, os.path.join(ROOT, 'build.py'), 'shot', '--scene', 'emu', '--run-depth', '2', '--seed', str(seed),
           '--dev', 'quiet,hp=2000', '--data-dir', in_docker.guest(data), '--frames', str(frames), '--input', script]
    r = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True)
    shutil.rmtree(data, ignore_errors=True)
    lines = [PROBE.match(x) for x in (r.stdout + r.stderr).splitlines()]
    probes = [(int(m[1]), int(m[2], 16), int(m[3]), int(m[4]), int(m[5]), m[6]) for m in lines if m]
    fight = [p for p in probes if p[1] == 0x0C and p[2] >= 0]
    if not fight:
        return None
    first, start_hp, start_foes, start_panels = fight[0][0], fight[0][2], fight[0][3], fight[0][5]
    limit = FIGHT_FRAMES if mode == 'fight' else IDLE_FRAMES
    fight = [p for p in fight if p[0] - first <= limit]
    won = next((p for p in fight if p[3] == 0), None)
    last = won or fight[-1]
    at20 = [p for p in fight if p[0] - first <= 1200][-1]
    own, foe, taken = set(), set(), set()
    for p in fight:
        for k, (a, b) in enumerate(zip(start_panels, p[5])):
            if a.lower() != b.lower():
                (own if k % 6 < 3 else foe).add(b.lower())
            if k % 6 < 3 and b.isupper():
                taken.add(k)
    return {'label': label, 'mode': mode, 'spec': spec, 'seed': seed, 'frames': last[0] - first, 'won': int(won is not None),
            'hp_lost': start_hp - last[2], 'pressure20': start_hp - at20[2], 'own_panels': ''.join(sorted(own)) or '-',
            'foe_panels': ''.join(sorted(foe)) or '-', 'taken': len(taken), 'foes': start_foes, 'foes_most': max(p[3] for p in fight)}


def family_battles():
    """Every family of the tags' dump alone at V1, in the enemy's middle panel."""
    out = []
    with open(os.path.join(DATA, 'tags.tsv')) as f:
        for line in f:
            c = line.rstrip('\n').split('\t')
            if c[0] == 'ver' and c[3] == '0':
                out.append((f'{c[1]}:{c[2]}', f'{int(c[4]):X}@52'))
    return out


def pair_battles(done):
    """Every two families of the pool (measured alone, not summoned, not bound to special panels) at V1, as a group of
    two stands (tools/encounter_tags.py place), but those `done` holds."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import encounter_tags as tags
    fams = tags.load()[0]
    tags.measured(fams)
    return [(label, spec) for label, spec in tags.pair_specs(fams).items() if label not in done]


def subsets(label, spec):
    """Keep the original positions and terrain while removing partners one at a time."""
    parts = spec.split('/')
    foes = [p for p in parts if re.fullmatch(r'[0-9A-Fa-f]+@[1-6][1-3]', p)]
    setup = [p for p in parts if p not in foes]
    if not 1 <= len(foes) <= 3 or any(not p.startswith(('field@', 'mm@', 'sides@')) for p in setup):
        sys.exit(f'{label}: --subsets expects one to three ID@CR enemies and optional field, mm or sides')
    for size in range(1, len(foes) + 1):
        for indices in itertools.combinations(range(len(foes)), size):
            suffix = ''.join('abc'[i] for i in indices)
            yield f'{label}-{suffix}', '/'.join([foes[i] for i in indices] + setup)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('what', choices=['families', 'pairs', 'battles'])
    ap.add_argument('file', nargs='?', help='battles: lines of label<TAB>spec')
    ap.add_argument('--jobs', type=int, default=2, help='runs side by side')
    ap.add_argument('--seeds', default='3', help='comma-separated seeds (only fight takes more than the first)')
    ap.add_argument('--modes', default='idle,fight', help='comma-separated idle,rows,columns,cross,fight (pairs: idle or fight)')
    ap.add_argument('--out', default=os.path.join(WORK, 'danger.tsv'))
    ap.add_argument('--most', type=int, default=0, help='pairs: as many this run at most (0: all that are left)')
    ap.add_argument('--subsets', action='store_true', help='battles: also test every nonempty subset at the same positions')
    a = ap.parse_args()
    if a.what == 'battles' and not a.file:
        ap.error('battles requires a file of labeled setups')
    if a.subsets and a.what != 'battles':
        ap.error('--subsets requires battles FILE')
    modes = a.modes.split(',')
    if set(modes) - {'idle', 'fight', *STEPS} or len(set(modes)) != len(modes):
        ap.error('expected distinct modes from idle,rows,columns,cross,fight')
    if a.what == 'families':
        battles = family_battles()
    elif a.what == 'pairs':
        if any(m in STEPS for m in modes):
            ap.error('use battles for movement tests, the pairs tables take only idle or fight')
        done = set()
        if os.path.exists(a.out):
            with open(a.out) as f:
                done = {line.split('\t')[0] for line in f}
        battles = pair_battles(done)
        if a.most:
            print(f'{len(battles)} pairs left, {min(a.most, len(battles))} this run')
            battles = battles[:a.most]
        modes = ['fight'] if a.modes == 'fight' else ['idle']   # (standing by default, --modes fight for the cost)
    else:
        with open(a.file) as f:
            battles = [tuple(x.rstrip('\n').split('\t')[:2]) for x in f if x.strip() and not x.startswith('#')]
        if a.subsets:
            battles = [part for label, spec in battles for part in subsets(label, spec)]
    seeds = [int(s) for s in a.seeds.split(',')]
    jobs = []
    for label, spec in battles:
        for mode in modes:
            jobs += [(label, spec, mode, s) for s in (seeds if mode == 'fight' else seeds[:1])]
    os.makedirs(os.path.dirname(a.out) or '.', exist_ok=True)
    fresh = not os.path.exists(a.out)
    missed = 0
    with open(a.out, 'a') as out, concurrent.futures.ThreadPoolExecutor(a.jobs) as pool:
        if fresh:
            out.write('\t'.join(COLUMNS) + '\n')
        # (a run whose battle never began, the machine busy: once more)
        for job, row in zip(jobs, pool.map(lambda j: run_one(*j) or run_one(*j), jobs)):
            if row is None:
                missed += 1
                print('no battle:', *job, file=sys.stderr)
                continue
            out.write('\t'.join(str(row[c]) for c in COLUMNS) + '\n')
            out.flush()
    print(f'{len(jobs) - missed} battles measured into {os.path.relpath(a.out, ROOT)}' + (f', {missed} never began' if missed else ''))
    return 1 if missed else 0


if __name__ == '__main__':
    sys.exit(main())
