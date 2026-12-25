"""A cinematic trailer's footage (.claude/skills/trailer/cinematic.md): every
frame of the game, 60 a second, filmed as the scenarios are driven
(docs/devtools/scenarios.md), so a take can wait for what the game does
instead of counting frames to it, and begin from any scenario's steps.

A take is a dict:

    start   a scenario's START: route, flags, and variables before them
    steps   a scenario's STEPS up to the moment
    film    play.py's commands, filmed: 'wait 60; press A; wait 120'
    lit     the game's own Depth lighting at 1440 x 960 (docs/engine/voxel.md),
            else its plain picture, 240 x 160
    hud     True keeps the HUD over the world, where the area's game is on it
    played  True: the picture as a player has it, HP, names and all (the notes')
    files   {name: text} written into its data folder first (settings.ini)
    needs   the other games' ROMs it plays with, both as they come
    roms    'empty' for a folder with no ROM in it (the ROMs screen)

Its frames are WORK/name/00000.png on. A take MegaMan wiggles in is refused
(docs/devtools/headless-shot.md, A walk recorded). Two games run at once and
no more: the machine is somebody's (AGENTS.md)."""
import os
import shutil
import sys
from concurrent.futures import ProcessPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
AT_ONCE = 2
LIT = (1440, 960)


def _flags(take):
    size = LIT if take.get('lit') else (240, 160)
    film = '' if take.get('played') else f' --film {"hud" if take.get("hud") else "on"}'
    return f'{film} --size {size[0]}x{size[1]}' + (' --depth-lighting on' if take.get('lit') else '')


def _pieces(film):
    """The commands one by one, a long wait or hold in parts a batch can
    picture frame by frame (play.py's MAX_SHOTS)."""
    import play
    for command in (c.strip() for c in film.split(';')):
        words = command.split()
        if words and words[0] in ('wait', 'hold') and int(words[-1]) > play.MAX_SHOTS:
            left = int(words[-1])
            while left > 0:
                yield ' '.join([*words[:-1], str(min(left, play.MAX_SHOTS))])
                left -= play.MAX_SHOTS
        elif command:
            yield command


def film(work, name, take):
    """One take into work/name; how many frames it has."""
    sys.path[:0] = [p for p in (ROOT, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tests', 'scenarios')) if p not in sys.path]
    import cw
    import cw_pictures as pics
    import play
    import scenarios
    out, game = os.path.join(work, name), os.path.join(work, 'game-' + name)
    shutil.rmtree(out, ignore_errors=True)
    shutil.rmtree(game, ignore_errors=True)
    os.makedirs(out)
    os.makedirs(os.path.join(game, 'data'))
    for path, text in take.get('files', {}).items():
        with open(os.path.join(game, 'data', path), 'w', encoding='utf-8') as f:
            f.write(text)
    empty = os.path.join(game, 'roms')      # (the game keeps a copy of a ROM dropped on it there)
    os.makedirs(empty)
    roms = empty if take.get('roms') == 'empty' else scenarios.rom_folder(scenarios.have_roms(), take.get('needs', ('bn4', 'bn5')))
    waiting, made = [], 0

    def keep(paths):
        nonlocal made
        for path in paths:
            pics.load(path).save(os.path.join(out, f'{made:05d}.png'), compress_level=1)
            with open(path, 'w'):       # (emptied, not removed: play.py numbers its pictures by how many lie there)
                pass
            made += 1

    def walked(state, word):
        """`wiggles`, how often he has so far, or `wiggled`, the frame he last did (src/dev/walk_watch.h)"""
        return int(scenarios.words(state, [word])[word].split()[1])
    try:
        state, _ = scenarios.start(game, take['start'] + _flags(take), not take.get('files'), roms)
        kept = {}
        for step in take.get('steps', ()):
            if step[0] == 'restart':
                step = ('restart', step[1] + _flags(take))
            state, _ = scenarios.step_run(game, step, state, kept, roms)
        before = walked(state, 'wiggles')
        for command in _pieces(take['film']):
            # (a step of no frames has no picture: it would take the last one's place)
            end, _, shots, _, state = cw.batch(game, command, every=1, picture=command.split()[0] not in play.DEV_STEPS)
            waiting += [path for _, path in shots]
            keep(waiting[:-1])          # (a film's picture is written as the next frame is shown)
            waiting = waiting[-1:]
        cw.batch(game, 'wait 1', picture=False)
        keep(waiting)
        if walked(state, 'wiggles') > before:
            raise ValueError(f'he wiggles {walked(state, "wiggles") - before} times in it, the last at {made - 1 - end + walked(state, "wiggled"):05d}.png')
    finally:
        play.stop(game)
        shutil.rmtree(game, ignore_errors=True)
    return made


def film_all(work, takes, keep=False, only=None):
    """Every take, or those named in `only`; with `keep` the ones not yet there."""
    todo = [n for n in takes if (not only or n in only)
            and not (keep and os.path.isdir(os.path.join(work, n)) and os.listdir(os.path.join(work, n)))]
    with ProcessPoolExecutor(AT_ONCE) as pool:
        jobs = {n: pool.submit(film, work, n, takes[n]) for n in todo}
        failed = []
        for n, job in jobs.items():
            try:
                print(f'filmed {n}: {job.result()} frames', flush=True)
            except BaseException as e:      # noqa: BLE001  (the others go on; what failed is said at the end)
                shutil.rmtree(os.path.join(work, n), ignore_errors=True)
                failed.append(f'{n}: {type(e).__name__} {e}')
    if failed:
        raise SystemExit('not filmed: ' + '; '.join(failed))
