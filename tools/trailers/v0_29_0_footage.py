"""Home Away from Home. Additional shots and the visit to the Net Square.

The server and three games are local to the capture. Two friends standing
on the gems give the plaza its live signs. See tests/scenarios/online_square.py.
The third follows the floor lights into the ring.
"""
import hashlib
from pathlib import Path
import subprocess
import tempfile

import build
import trailer_online as online
from trailers import v0_29_0_action as action
from trailers import v0_29_0_home as home


def scenario_frames(work, name, reached, commands, every, before=None):
    """Film a short sequence after a scenario has built its own save."""
    import cw
    import cw_pictures as pics
    import play
    import scenarios as sc

    run = sc.load()[name]
    roms = sc.rom_folder(sc.have_roms(), run['needs'])
    with tempfile.TemporaryDirectory(dir=work) as game:
        try:
            state, _ = sc.start(game, run['start'], True, roms)
            kept = {}
            for step in run['steps']:
                state, _ = sc.step_run(game, step, state, kept, roms)
                if reached(step):
                    break
            else:
                raise RuntimeError(f'{name} did not reach its trailer shot')
            if before:
                cw.batch(game, before)
            frames = []
            for command in commands:
                _, _, shots, _, _ = cw.batch(game, command, every=every)
                frames.extend(pics.game(pics.load(path)) for _, path in shots)
            return frames
        finally:
            play.stop(game)


def rift(work, keep):
    """Play the approach in the empty arena at half speed.
    See docs/game/bosses/sequence.md."""
    out = Path(work) / 'rift-arena'
    if keep and all((out / f'{i:04d}.png').is_file() for i in range(60)):
        return
    frames = scenario_frames(work, 'echo-rebuild/host',
                             lambda step: step[0] == 'repeat' and step[2] == 'ambush=empty',
                             ['wait 20'] * 3, every=1, before='wait 52; hold AHEAD 45; wait 7')
    # Two frames later the surprise is visible. If the run changes,
    # check the last frame by eye again before using it.
    if len(frames) != 60 or hashlib.sha256(frames[-1].tobytes()).hexdigest()[:16] != 'cee4546c712559e5':
        raise RuntimeError('The rift take changed. Review the cut before the reveal.')
    out.mkdir(exist_ok=True)
    for i, frame in enumerate(frames):
        frame.save(out / f'{i:04d}.png')


def slots(work, keep):
    """Two genuine checkpoints, then switch between them in RUNS."""
    out = Path(work) / 'run-slots'
    if keep and (out / '0047.png').is_file():
        return
    frames = scenario_frames(work, 'screens-title/full-list-and-guarded-abandon',
                             lambda step: step == ('expect', 'slot=3'),
                             ['wait 12; press UP; wait 24', 'press UP; wait 36'], every=2)
    if len(frames) != 48:
        raise RuntimeError('Expected one bar in RUNS')
    out.mkdir(exist_ok=True)
    for i, frame in enumerate(frames):
        frame.save(out / f'{i:04d}.png')


def movie(work, keep):
    """Use the game’s actual .mov for the replay, without its audio.
    A failed or partial save should stop the cut, not freeze the shot."""
    root = Path(work)
    out = root / 'movie'
    clips = list((root / 'data-save-battle' / 'replays').glob('win-*.mov'))
    if len(clips) != 1:
        raise RuntimeError('Expected one Mettaur victory in replays')
    # The replay uses frames 182 through 266. Never patch a short
    # export with pictures from a previous victory.
    frames = [out / f'{k:04d}.png' for k in range(182, 267)]
    if (keep and all(frame.is_file() for frame in frames)
            and frames[-1].stat().st_mtime_ns >= clips[0].stat().st_mtime_ns):
        return
    out.mkdir(exist_ok=True)
    frames[-1].unlink(missing_ok=True)
    subprocess.run(['ffmpeg', '-v', 'error', '-xerror', '-y', '-i', clips[0], '-an',
                    '-fps_mode', 'passthrough', '-frames:v', '267', '-start_number', '0',
                    out / '%04d.png'], check=True)
    if not frames[-1].is_file():
        raise RuntimeError('Mettaur replay ended early. Review the battle take.')


def promenade():
    gate = online.PAGED + '0:place 16 72 3,285:,'

    def player(name, script, film=False):
        return dict(name=name, script=gate + script, files={'netpass.ini': 'stamps=1\n'},
                    first=1380 if film else None, last=1940, frames=1941, bn5=False)

    return dict(seed=120, games=[
        player('mira', '0:place 212 44 3,420:'),
        player('dex', '0:place 20 -148 3,420:'),
        player('lan', '50:,48:DOWN+LEFT,35:,94:UP+RIGHT+B,95:,70:RIGHT,95:', True)])


def take(start, steps):
    script, (first, last) = build.n24_script(steps + '; shot')
    return start.split(), {}, script, first, last


EDIT = ('press START; wait 48; press A; wait 68; press A; wait 48; press A; wait 60; '
        'hold DOWN 136; shot; hold DOWN 49; wait 100')
TV = build.N24_ROOM + 'place -62 80 3; wait 10; hold DOWN 24; wait 300; place -44 -109 7; wait 20; shot; wait 280'
SIGNAL = '--scene emu --seed 4 --run-depth 5 --setup endless,0,0,0,0,5 --dev side=5,crosstalk=2'
PAD = ('wait 150; mash A 300; wait 60; shot; hold DOWN 43; hold RIGHT 21; wait 26; '
       'press A; wait 70; hold UP 33; wait 4; hold DOWN+LEFT 211; wait 36')
# Take Box Them In and return one act later after winning with
# three or fewer enemy panels left.
# The same handoff gives the field its check, then opens First request
# in the Navi Log from the notice (tests/scenarios/home_requests.py).
COURIER = home.HOME + 'place -112 -98 7; wait 20; shot; '
POSTS = (COURIER + 'press A; wait 60; press A; wait 60; press DOWN; wait 80; '
         'press A; wait 20; press LEFT; wait 64; press A; wait 12')
CLEAR = COURIER + 'press A; wait 35; ' + 'press A; wait 20; ' * 6 + 'wait 140; hold START 35; wait 120'
CLOUD = '--scene emu --seed 15 --run-depth 2 --net-biome 7 --dev quiet,pieces=8 --pad xbox'
# The sixth Cross, outside the five for battle (layer_locks/cloud-spare-dust).
DUST = ('wait 150; mash A 300; wait 100; flags 0xE2 0xE2 1; flags 0xE4 0xE4 1; '
        'flags 0xE6 0xE7 1; flags 0xE9 0xE9 1; wait 4; flags 0xEB 0xEB 1; wait 4; by block; wait 15; '
        'shot; press A; wait 60; ' + 'press A; wait 22; ' * 9 + 'hold DOWN+RIGHT 54; wait 12')
EXTRA = {
    'vp-folder': home.take(home.DEN + home.TEAM + EDIT),
    'living-room': take('--scene town --seed 2', TV),
    'signals': take(SIGNAL, PAD),
    'posts': take('--scene home --seed 44 --run-depth 7 --pad xbox', POSTS),
    'clear': take('--scene home --seed 44 --run-depth 10 --pad xbox --dev job=18,jobstate=2', CLEAR),
    'dust': take(CLOUD, DUST),
    'save-battle': home.take(home.SECOND + '; wait 305; press SELECT; wait 180', dev=',onehit,god'),
    'archive': home.take(home.HOME + home.ARCHIVE + 'shot; wait 40; ' + 'press A; wait 40; ' * 7
                         + 'wait 90', dev=',archive=30'),
}
SCENES = {**home.SCENES, **action.SCENES, **EXTRA}
BN6_ONLY = home.BN6_ONLY + action.BN6_ONLY + tuple(EXTRA)
MARKS = {
    'promenade-lan': 94, 'living-room': 65, 'vp-folder': 18, 'signals': 12,
    'archive': {1: 'at the counter', 50: 'Mr.Prog'},
    'posts': {46: 'three offers', 94: 'Box Them In', 140: 'Yes'},
    'clear': {92: 'AreaGrab *', 114: 'Request Clear', 161: 'First request', 205: 'Navi Log'},
    'save-battle': {84: 'counter', 135: 'double delete', 276: 'save video', 325: 'saved to replays'},
    'movie': {182: 'Mettaur appears', 246: 'wave'},
    'dust': {128: 'DustMan', 156: 'cloud gone', 199: 'across'},
}
