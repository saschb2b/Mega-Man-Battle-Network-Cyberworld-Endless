"""0.30.0's trailer, the first of the cinematic kind
(.claude/skills/trailer/cinematic.md): one title, a night at the lab, a boy
who will not wait and does, the friends, and the rest in a breath.

The shots are in v0_30_0_shots.py, their footage in v0_30_0_footage.py, the
music laid on them in v0_30_0_music.py. What is drawn here is what the game
does not show: a line of light in the black, the title it ends in, and the
end card. Rendered at 1080p and 60 a second."""
from trailers import cinema as c
from trailers import cinema_takes, v0_30_0_footage
from trailers.v0_30_0_shots import AT, FRAMES, SHOTS, TITLE, VERSION

FPS, SIZE = 60, (c.W, c.H)
BN6_ONLY = ()
PLAY_LABEL = f'Watch the {TITLE} trailer'
POSTER_TAKE = ('roll', 120)            # the still's picture: a line thrown across the dark
GAME = 'CYBERWORLD ENDLESS'
OWN = 'Free. Play it with your own Battle Network 6 Gregar, 5 Double Team DS and 4.'
SITE = 'saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless'
NOTE = 'An unofficial fan project, not affiliated with Capcom.'


def _opening(im, n):
    """The black, frame n of the whole: a line of light, and whose film this is."""
    gone = 1 - c.eased((n - 92) / 34)
    c.wire(im, 552, 250 * c.eased((n - 10) / 26), 0.9 * gone, at=(n - 18) / 16 - 1.05 if 18 <= n < 52 else None)
    c.middle(im, c.tracked(GAME, 'Regular', 25, 0.62), 512, much=0.9 * c.eased((n - 24) / 18) * gone)


def black(im, f, shot, work):
    _opening(im, f)


def night(im, f, shot, work):
    _opening(im, AT['night'] + f)


def title(im, f, shot, work):
    """Out of the white: the name, and the line under it with one beat of a heart on it."""
    im = c.far(f'{work}/galaxy/00200.png', f, shot.frames, 0.30)
    near = 1 + 0.035 * f / shot.frames
    words = c.tracked(TITLE.upper(), 'Light', 132, 0.36)
    c.middle(im, c.scaled(words, near), 520, shade=0.35, soft=14)
    reach = (words.width / 2 + 40) * near
    c.wire(im, 636, reach * c.eased((f - 44) / 40), 1.0, at=(f - 78) / 26 - 1.02 if 78 <= f < 132 else None)
    c.middle(im, c.tracked(GAME, 'Regular', 25, 0.62), 700, much=0.85 * c.eased((f - 88) / 26))
    im = c.out_of_white(im, f)
    return c.dimmed(im, min(1.0, (shot.frames - f) / 22))


def end(im, f, shot, work):
    """Where it is, and whose games it plays with."""
    logo = c.logo()
    im.paste(logo, ((c.W - logo.width) // 2, 286), logo)
    c.middle(im, c.tracked(f'{TITLE}   {VERSION}'.upper(), 'Regular', 30, 0.42), 622, much=0.95)
    c.middle(im, c.tracked(OWN, 'Regular', 29, 0.02), 742, much=0.92)
    c.middle(im, c.tracked(SITE, 'Regular', 29, 0.02), 796, colour=(150, 205, 255))
    c.middle(im, c.tracked(NOTE, 'Regular', 21, 0.03), 1010, much=0.6)
    return c.dimmed(im, min(c.eased((f + 1) / 18), c.eased((shot.frames - f) / 26)))


OVER = dict(black=black, night=night, title=title, end=end)


def _work():
    import trailer
    return trailer.WORK


def _still(words, y):
    """The picture that stands for the film: a whole frame of it, the name
    in the sky above, `words` low in the middle."""
    from PIL import Image
    take, frame = POSTER_TAKE
    with Image.open(f'{_work()}/{take}/{frame:05d}.png') as im:
        im = c.seen(im.convert('RGB'), c.WHOLE, 0, 0)
    im = c.shaded(im, top=300, bottom=330)
    c.middle(im, c.tracked(TITLE.upper(), 'Light', 132, 0.36), 126, shade=0.35, soft=14)
    c.middle(im, words, y, shade=0.6)
    return im


def _small(im):
    from PIL import Image
    return im.resize((1280, 720), Image.LANCZOS)


def POSTER():
    """trailer.png: what the site shows until the film is played."""
    return _small(_still(c.tracked(GAME, 'Regular', 27, 0.62), 1006))


def PLAY_POSTER(label):
    """trailer-play.png, for the pages that can only link the film: the same, with a ring to press."""
    im = _still(c.tracked(label, 'Regular', 34, 0.06), 1006)
    return _small(c.play(im, c.W // 2, 890, 62))


def scenes():
    return {}                          # (none of the kit's old way: footage() films them)


def footage(keep):
    cinema_takes.film_all(_work(), v0_30_0_footage.takes(_work()), keep)


def compose(only=None):
    c.Cinema(_work(), SHOTS, OVER).compose(only)


assert FRAMES <= 70 * FPS
