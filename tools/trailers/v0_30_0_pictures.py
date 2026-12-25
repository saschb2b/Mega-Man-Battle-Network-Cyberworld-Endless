"""Pictures for the 0.30.0 notes: the cut's moments once more, as a player
has them (no film switch, the HUD on), and whole frames of the PRs that
made the rest, from the project's pr-media history.

After python3 tools/trailer.py 0.30.0 --keep --footage, run
python3 tools/trailers/v0_30_0_pictures.py (--footage films the takes below
again; NAME ... makes those pictures alone). Fetch pr-media first in a
single-branch clone. ROMs as for the cut (v0_30_0_footage.py)."""
import io
import os
from pathlib import Path
import subprocess
import sys
import tempfile

from PIL import Image, ImageSequence

sys.path[:0] = [str(Path(__file__).resolve().parents[n]) for n in (1, 2)]
import before_after  # noqa: E402
import build  # noqa: E402
import pil_nearest  # noqa: F401,E402  (whole pixels on every Pillow build)
from trailers import cinema_takes  # noqa: E402
from trailers import v0_30_0_footage as cut  # noqa: E402
import layer_kitchen  # noqa: E402
import layer_lookouts  # noqa: E402

ROOT = Path(build.ROOT)
WORK = ROOT / '.build' / 'trailer-0.30.0'
SHOTS = ROOT / 'docs' / 'screenshots'
CLIPS = ROOT / 'docs' / 'clips'
MEDIA = 'fcb5e2280c61bafbc38014c37b30dc84e4d0f6e0:prs/'
GAME = (240, 160)
BIG = (480, 320)


def played(name, **more):
    """A take of the cut's as a player sees it: plain, with the HUD."""
    return {**{k: v for k, v in cut.TAKES[name].items() if k not in ('lit', 'hud')}, 'played': True, **more}


TAKES = {
    'n-jack-in': played('jack-in', film='place -40 -8 7; wait 10; press R; wait 400'),
    'n-bus': played('bus'),
    'n-hammer': played('hammer'),
    'n-unknown': played('unknown'),
    'n-train': played('train'),
    'n-lamp': played('lamp'),
    'n-fire': played('fire'),
    'n-spirits': played('spirits'),
    'n-capsule': played('capsule'),
    'n-lookout': dict(played=True, start=layer_lookouts.undernet(), steps=layer_lookouts.ARRIVE + [('do', 'wait 130; by lookout')],
                      film='wait 30; hold AHEAD 40; wait 60'),
    'n-kitchen': dict(played=True, start=layer_kitchen.green(), steps=layer_kitchen.ARRIVE + layer_kitchen.begin(1),
                      film='wait 20; ' + f'{layer_kitchen.KEY}; wait 8; ' * 6 + 'wait 90'),
    'n-watch': dict(played=True, start=layer_lookouts.undernet(), steps=layer_lookouts.ARRIVE + [('do', 'wait 500; by lookout')], film='wait 200'),
    'n-pet': dict(played=True, start='layer --seed 4 --dev quiet', steps=[('do', 'wait 90; press START; wait 45')], film='wait 2'),
    'n-dream': played('dream', steps=[('do', 'wait 130')], film='wait 250'),
}


def recorded(path):
    """A picture of a PR's, as it lies there."""
    data = subprocess.check_output(['git', 'show', MEDIA + path], cwd=ROOT)
    with Image.open(io.BytesIO(data)) as im:
        im.load()
        return im.copy() if not getattr(im, 'is_animated', False) else [
            (f.convert('RGB'), f.info.get('duration', 100)) for f in ImageSequence.Iterator(im)]


def whole(im, at=(0, 0), by=2):
    """One whole frame of the game out of a sheet or a wider canvas: `by` screen pixels a pixel, its corner `at`."""
    im = im.convert('RGB').crop((at[0], at[1], at[0] + GAME[0] * by, at[1] + GAME[1] * by))
    assert im.size == (GAME[0] * by, GAME[1] * by)
    return im.resize(GAME, Image.NEAREST)


def take(name, sample):
    with Image.open(WORK / name / f'{sample:05d}.png') as im:
        assert im.size == GAME
        return im.convert('RGB')


def save(name, im):
    im = im.resize(BIG, Image.NEAREST) if im.size == GAME else im
    im.save(SHOTS / f'{name}-30.png', optimize=True)


def pair(name, old, new, left='Before', right='0.30.0'):
    save(name, before_after.pair(old, new, left, right))


def beside(*frames, gap=8, columns=None):
    """Whole frames in rows, twice their size."""
    columns = columns or len(frames)
    rows = -(-len(frames) // columns)
    im = Image.new('RGB', (columns * (BIG[0] + gap) - gap, rows * (BIG[1] + gap) - gap), (16, 24, 40))
    for i, f in enumerate(frames):
        im.paste(f.resize(BIG, Image.NEAREST), (i % columns * (BIG[0] + gap), i // columns * (BIG[1] + gap)))
    return im


# ---- clips: every second frame of a take (30 a second), or a PR's GIF at its own pace ----

def filmed(name, first, last):
    return [take(name, i) for i in range(first, last, 2)]


def both(path, first, last, right=None):
    """A PR's GIF of two games side by side, as it lies there, or named where
    it has no words: the second game's picture begins at `right`."""
    named = (lambda im: before_after.pair(whole(im), whole(im, (right, 0)), 'Before', '0.30.0')) if right else (lambda im: im)
    return paced(recorded(path)[first:last], named)


def paced(frames, drawn):
    """Thirty frames a second out of a GIF's, each as long as it stood there."""
    out, owed = [], 0.0
    for im, ms in frames:
        owed += ms * 30 / 1000
        frame = drawn(im)
        while owed >= 0.5:
            out.append(frame)
            owed -= 1
    return out


def replayed(path, first, last, at=(0, 0), by=2):
    """Frames first to last of a PR's GIF of one game."""
    return paced(recorded(path)[first:last], lambda im: whole(im, at, by))


def clip(name, frames, poster=0):
    """docs/clips/NAME-30.webm, .mp4, .png and .gif; frames of two games side by side at their own size."""
    size = frames[0].size
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        (Path(tmp) / 'png').mkdir()
        for i, im in enumerate(frames):
            im.save(Path(tmp) / 'png' / f'{i:05d}.png')
        frames[poster].save(CLIPS / f'{name}-30.png', optimize=True)
        if build.encode_clip(f'{name}-30', tmp, str(CLIPS), len(frames), size, size != GAME):
            raise SystemExit(f'could not encode {name}')


def halves(path, right=488, frame=None):
    """Before and now out of a PR's picture that has them side by side."""
    im = recorded(path)
    im = im if frame is None else im[frame][0]
    return whole(im), whole(im, (right, 0))


FRIENDS = 't3/friend-missions-base/'
PICTURES = {
    # ---- the story ----
    'unknown': lambda: save('unknown', take('n-unknown', 120)),
    'glitch': lambda: save('glitch', whole(recorded('run-soundtrack/pill-glitch.png'))),
    # ---- the friends ----
    'bus': lambda: save('bus', take('n-bus', 60)),
    'dinner': lambda: save('dinner', beside(whole(recorded('mom-at-home/dinner.gif')[17][0]), whole(recorded('mom-at-home/dinner.gif')[200][0]))),
    # ---- the areas ----
    'act-two': lambda: save('act-two', whole(recorded('feat/act-two-guardians-cross-words/judgeman-act2.png'))),
    'cross': lambda: save('cross', whole(recorded('feat/act-two-guardians-cross-words/tengu-words.png'))),
    # (the wiki's, web/wiki/pages/Area_games.md)
    'lookout': lambda: save('lookout', take('n-watch', 168)),
    'kitchen': lambda: save('kitchen', take('n-kitchen', 52)),
    'patrol': lambda: save('patrol', take('n-lamp', 98)),
    'firestorm': lambda: save('firestorm', take('n-fire', 90)),
    'spirits': lambda: save('spirits', take('n-spirits', 24)),
    # ---- the cartridges ----
    'japanese': lambda: save('japanese', take('cartridges', 109)),
    'cartridges': lambda: pair('cartridges', *(recorded(f'friendship-story-intro/roms-{w}.png').convert('RGB') for w in ('before', 'after'))),
    'rom-copy': lambda: save('rom-copy', beside(*(whole(recorded(f'release/0.30.0/rom-copy-{w}.png')) for w in ('offer', 'ask')))),
    'copy-from': lambda: save('copy-from', whole(recorded('release/0.30.0/rom-copy-offer.png'))),   # (the wiki's)
    'bn5-music': lambda: save('bn5-music', whole(recorded('feat/bn5-gba-music/options-gba.png'), by=4)),
    # ---- the PET ----
    'emblems': lambda: save('emblems', whole(recorded('navi-log-friends/pages.gif')[40][0])),
    'pet-menu': lambda: save('pet-menu', take('n-pet', 1)),       # (the wiki's)
    'title-marks': lambda: pair('title-marks', *(whole(recorded('fix/title-marks/before-after.png'), at) for at in ((0, 324), (484, 324)))),
    # ---- the build ----
    'programs': lambda: save('programs', beside(*(whole(recorded('navicust-net/draft.png'), (x, 0)) for x in (0, 480)))),
    'moods': lambda: save('moods', beside(*(whole(recorded('navicust-net/moods.png'), at) for at in ((0, 0), (480, 0), (0, 320), (480, 320))), columns=2)),
    'vendor': lambda: save('vendor', beside(whole(recorded('navicust-vendor/vendor.png'), (488, 0)), whole(recorded('navicust-vendor/board.png'), (488, 0)))),
    'undernet-program': lambda: save('undernet-program', beside(*(whole(recorded('navicust-supply/undernet.png'), (x, 0)) for x in (0, 496)))),
    'server': lambda: pair('server', *(whole(recorded(f'feat/fair-value-of-odd-chips/server-10-12-{w}.png'), (16, 32)) for w in ('before', 'after'))),
    'dark-prize': lambda: save('dark-prize', beside(*(whole(recorded(f'feat/bn5-dark-victories/{n}.png')) for n in ('knightman-after', 'knightman-says')))),
    'chip-power': lambda: pair('chip-power', *(whole(recorded(f'fix/trade-chip-power/trade-{w}.png')) for w in ('before', 'after'))),
    # ---- viruses, the weekly dive ----
    'den-card': lambda: save('den-card', whole(recorded('weekly-dive-words/battler.png'))),
    'dive': lambda: save('dive', beside(*(whole(recorded(f'weekly-dive-words/{n}.png')) for n in ('portal', 'card')))),
    'dive-card': lambda: save('dive-card', whole(recorded('feat/dive-without-a-partner/battler-after.png'))),
    # ---- better than before ----
    'liberation-view': lambda: pair('liberation-view', *halves('fix/liberation-view-l/l-view.gif', frame=37)),
    'liberation-souls': lambda: pair('liberation-souls', *halves('fix/liberation-view-l/souls.png')),
    'liberation-nebula': lambda: pair('liberation-nebula', *halves('fix/liberation-view-l/nebula.png')),
    'liberation-roulette': lambda: pair('liberation-roulette', *halves('fix/liberation-roulette-strip/roulette.gif', frame=50)),
    'floors': lambda: pair('floors', *halves('fix/liberation-roulette-strip/strip.png')),
    'psp': lambda: save('psp', recorded('feat/psp-memory/after-battle.png').convert('RGB')),
    'depth-icon': lambda: pair('depth-icon', *(recorded('fix/depth-lighting-corners/pet-icon.png').convert('RGB').crop((x, 30, x + 960, 670)) for x in (0, 968))),
    'busting': lambda: pair('busting', *(whole(recorded(f'fix/busting-rank/{w}.png'), (24, 48), 3) for w in ('before', 'after'))),
    'ghosts': lambda: pair('ghosts', *(whole(recorded(f'fix/graveyard-level-eraseman-ghosts/ghosts-{w}.png')) for w in ('before', 'after'))),
}
MOVING = {
    'began': lambda: clip('began', filmed('night', 430, 700), 60),
    'jack-in': lambda: clip('jack-in', filmed('n-jack-in', 112, 400), 100),
    'dream': lambda: clip('dream', filmed('n-dream', 0, 250), 95),
    'roll': lambda: clip('roll', replayed(FRIENDS + 'roll.gif', 36, 110), 30),
    'glide': lambda: clip('glide', replayed(FRIENDS + 'glide.gif', 62, 96) + replayed(FRIENDS + 'glide.gif', 130, 175), 100),
    'mick': lambda: clip('mick', replayed(FRIENDS + 'mick.gif', 62, 122), 60),
    'tab': lambda: clip('tab', replayed(FRIENDS + 'tab.gif', 50, 112), 60),
    'gutsman': lambda: clip('gutsman', filmed('n-hammer', 60, 215), 45),
    'areas': lambda: clip('areas', filmed('n-lookout', 14, 66) + filmed('n-kitchen', 16, 100) + filmed('n-lamp', 44, 120)
                          + filmed('n-fire', 40, 130) + filmed('n-spirits', 0, 96), 60),
    'train': lambda: clip('train', replayed('feat-charge-line/ride.gif', 26, 100), 20),
    'capsule': lambda: clip('capsule', replayed('data-capsule/news.gif', 8, 100), 20),
    'song': lambda: clip('song', replayed('data-capsule/player.gif', 12, 120), 60),
    'keynote': lambda: clip('keynote', replayed('keynote/den.gif', 54, 174), 200),
    'partner': lambda: clip('partner', both('virus-partner-revisit/swordy-v3.gif', 0, 140), 40),
    'exit-pad': lambda: clip('exit-pad', both('explore-hitches/exit-pad.gif', 0, 177), 60),
    'corner': lambda: clip('corner', both('fix/liberation-corners/corner.gif', 0, 58, right=492), 40),
}


if __name__ == '__main__':
    os.environ.setdefault('CYBERWORLD_DOCKER_NAME', 'cw-lifeline-notes')
    args = sys.argv[1:]
    named = [a for a in args if a[0] != '-']
    if '--footage' in args:
        cinema_takes.film_all(str(WORK), TAKES, only=[a for a in named if a in TAKES] or None)
    for made in (PICTURES, MOVING):
        for name in [n for n in made if n in named or not named and '--footage' not in args]:
            made[name]()
            print('made', name, flush=True)
