"""0.30.0's trailer, the first of the cinematic kind
(.claude/skills/trailer/cinematic.md): the logo and the update's name over
the Net, a night at the lab, a boy who will not go to bed and does, the
friends, and the rest in a breath.

The shots are in v0_30_0_shots.py, their footage in v0_30_0_footage.py, the
music laid on them in v0_30_0_music.py. What is drawn here is what the game
does not show: the lockup at the beginning, the name in the dark at the end,
the maker's note and the end card. Rendered at 1080p and 60 a second."""
from functools import lru_cache
from pathlib import Path

from PIL import Image

import trailer_youtube
from trailers import cinema as c
from trailers import cinema_letters as letters
from trailers import cinema_takes
from trailers import cinema_title as t
from trailers import house
from trailers import v0_30_0_footage
from trailers.v0_30_0_shots import AT, FRAMES, SHOTS, TITLE, VERSION  # noqa: F401  (AT: sheets.py's)

FPS, SIZE = 60, (c.W, c.H)
BN6_ONLY = ()
PLAY_LABEL = f'Watch the {TITLE} trailer'
POSTER_TAKE = ('roll', 204)            # the still's picture: a line thrown across the dark, low enough to be seen under the name
NAME = TITLE.upper()
OWN = 'Free. Play it with your own Battle Network 6 Gregar, 5 Double Team DS and 4.'
SITE = 'saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless'
NOTE = 'An unofficial fan project, not affiliated with Capcom.'
THANKS = ('A coffee helps me pay for the', "Net Square's server and the tools", 'I use for each update.')      # (the homepage's words)
COFFEE = trailer_youtube.COFFEE.removeprefix('https://')
YOUTUBE_HOOK = f'{TITLE}: the Endless Net Gets a Story'
THUMBNAILS = [
    dict(hero=('roll', 200), region=(80, 34, 160), words=('WHO KEEPS', 'CALLING?'), lit=1),
    dict(hero=('hammer', 132), region=(74, 34, 160), words=('FRIENDS', 'JOIN IN!'), lit=1, side='right'),
    dict(hero=('train', 104), region=(0, 14, 240), words=('RIDE THE', 'TRAIN!'), lit=1, side='right'),
]
LIGHTS = (0.26, 0.42, 0.58)            # the Net under the logo's three parts; under the whole name it is as bright as it is


def _lights(f):
    """How bright the Net is under the logo: a step a part, each with a flash, and all of it with the name."""
    level, since = (1.0, f - t.SHINE) if f >= t.SHINE else max((LIGHTS[i], f - b) for i, b in enumerate(t.BEATS) if f >= b)
    return level + (0.45 if f >= t.SHINE else 0.16) * max(0.0, 1 - since / 12) ** 2


def _lit(im, much):
    return im if much == 1.0 else im.point(lambda v: min(255, int(v * much)))


def name(im, f, shot, work):
    """The logo, a part of it on each of the band's three hits, and the update's name under it."""
    im = _lit(c.sunk(im, shot, f), _lights(f))
    t.lockup(im, NAME, f, y=226)
    return c.dimmed(im, min(1.0, (shot.frames - f) / 14))


def title(im, f, shot, work):
    """Out of the white: the name by itself on its line, and one beat of a heart that runs along it."""
    im = c.far(f'{work}/deep/00060.png', f, shot.frames, 0.35)     # (what he falls through, right before)
    t.word(im, NAME, 999, 540, pixel=9, wire=1.0)
    if 96 <= f < 144:
        c.wire(im, t.waist(540, 9), c.W * 0.56, 0.9, at=(f - 96) / 24 - 1)
        t.word(im, NAME, 999, 540, pixel=9, wire=0)
    im = c.out_of_white(im, f)
    return c.dimmed(im, min(1.0, (shot.frames - f) / 22))


@lru_cache(None)
def _code():
    """The address as a code to scan (coffee.png, as pet.py makes it), nine of the screen's pixels a module."""
    with Image.open(Path(__file__).with_name('coffee.png')) as im:
        return im.convert('RGB').resize((im.width * 9, im.height * 9), Image.NEAREST)


def coffee(im, f, shot, work):
    """The maker's own note beside a counter with coffee on it. The address in
    full and its code stand still for all four bars."""
    much, left = min(c.eased((f + 1) / 16), c.eased((shot.frames - f) / 14)), 1090
    im = c.aside(im, 930, 1110)
    letters.paste(im, letters.drawn('FROM SASCHB2B'), left - 8, 150, much, pixel=4)
    for i, words in enumerate(THANKS):
        c.lay(im, letters.line(words, 38), (left, 236 + 50 * i), much=0.95 * much)
    im.paste(c.dimmed(_code(), much), (left, 420))
    cup = house.icon('icon-coffee', 5)
    im.paste(cup.convert('RGB'), (left, 824), cup.getchannel('A').point(lambda v: int(v * much)))
    c.lay(im, letters.line('Buy me a coffee', 42), (left + cup.width + 22, 830), colour=(255, 214, 120), much=much)
    c.lay(im, letters.line(COFFEE, 46), (left, 900), much=much)
    return im


def end(im, f, shot, work):
    """Where it is, and whose games it plays with."""
    t.lockup(im, NAME, 999, y=330)
    letters.centred(im, letters.drawn(f'VERSION {VERSION}'), 590, pixel=4)
    c.middle(im, letters.line(OWN, 34), 760, much=0.95)
    c.middle(im, letters.line(SITE, 34), 822, colour=(150, 215, 255))
    c.middle(im, letters.line(NOTE, 26), 1004, much=0.62)
    return c.dimmed(im, min(c.eased((f + 1) / 12), c.eased((shot.frames - f) / 26)))


OVER = dict(name=name, title=title, coffee=coffee, end=end)


def _work():
    import trailer
    return trailer.WORK


def _still():
    """The picture that stands for the film: a whole frame of it, the logo and the name in the sky above."""
    from PIL import Image
    take, frame = POSTER_TAKE
    with Image.open(f'{_work()}/{take}/{frame:05d}.png') as im:
        im = c.seen(im.convert('RGB'), c.WHOLE, 0, 0)
    return t.lockup(c.shaded(im, top=520, bottom=300, much=0.7), NAME, 999, y=226)


def _small(im):
    from PIL import Image
    return im.resize((1280, 720), Image.LANCZOS)


def POSTER():
    """trailer.png: what the site shows until the film is played."""
    return _small(_still())


def PLAY_POSTER(label):
    """trailer-play.png, for the pages that can only link the film: the same, with a ring to press."""
    im = _still()
    letters.centred(im, letters.drawn(label), 1010, pixel=5)
    return _small(c.play(im, c.W // 2, 900, 62))


def scenes():
    return {}                          # (none of the kit's old way: footage() films them)


def footage(keep):
    cinema_takes.film_all(_work(), v0_30_0_footage.takes(_work()), keep)


def compose(only=None):
    c.Cinema(_work(), SHOTS, OVER).compose(only)


assert FRAMES <= 84 * FPS
