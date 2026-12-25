"""An update's name as the game's own logo would carry it
(.claude/skills/trailer/cinematic.md, The title): the infinity mark and
CYBERWORLD ENDLESS (tools/steam_art.py, the same as the title screen's), and
under them the name in large letters of the same make, threaded on a line of
light. The owner of the first cut, which wrote it once at the end in a thin
font: "maybe our nice title + logo and then the update title below that".

Everything is drawn at 320 x 180, a pixel of it six of the screen's as the
game's own are in the film, so no letter is finer or coarser than the picture
it stands on; the light alone is the screen's. Nothing here is from the ROM.

    lockup(im, word, f, y=...)          the logo and the name, f frames in: how the film begins
    word(im, word, f, y=...)            the name alone, larger, for the moment it is about

Both come in on the music's ticks: the logo's three parts on `beats`, the
name's letters one after another from `comes` on, all of it alight at `shine`."""
from functools import lru_cache

from PIL import Image, ImageDraw

import steam_art as art
from trailers import cinema as c
from trailers.cinema_letters import PIXEL, centred

TALL, POST, BAR, GAP, LEAN = 27, 7, 6, 4, 3
WAIST = 13                             # the row the line runs through: the colours break there, as in polished metal
BEATS, COMES, EACH, SHINE = (0, 18, 36), 48, 6, 96     # the band's 3+3+2, eight sixteenths, and the bar line

# a letter: its width, and its strokes, each a span of columns for a span of rows
_POST = (0, POST, 0, TALL)
LETTERS = {
    'L': (19, [_POST, (0, 19, TALL - BAR, TALL)]),
    'I': (POST, [_POST]),
    'F': (19, [_POST, (0, 19, 0, BAR), (0, 16, 11, 16)]),
    'E': (19, [_POST, (0, 19, 0, BAR), (0, 16, 11, 16), (0, 19, TALL - BAR, TALL)]),
    'N': (22, [_POST, (15, 22, 0, TALL), 'diagonal']),
}

# from the top row to the bottom one: a sky over a horizon, MegaMan's blues
SKY = [(255, 255, 255), (236, 252, 255), (206, 245, 255), (164, 232, 255), (118, 214, 255), (74, 188, 250), (38, 152, 236), (18, 112, 210)]
GROUND = [(232, 250, 255), (150, 226, 255), (92, 200, 252), (48, 164, 240), (24, 128, 220), (12, 98, 190)]
RIM, INK, EDGE = (112, 226, 255), (6, 12, 30), (28, 92, 168)
LIT = (255, 255, 255)
SHADE = (0.55, 0.74, 0.90)             # a stroke's far edge, in its own blue


def _spans(strokes, r):
    """A letter's columns on row r, before it leans."""
    for s in strokes:
        if s == 'diagonal':            # (a column every fourth row once it leans: no uneven step)
            x = r // 4 + POST + 1 - (TALL - 1 - r) // LEAN
            yield max(0, x), min(22, x + POST + 1)
        elif s[2] <= r < s[3]:
            yield s[0], s[1]


@lru_cache(None)
def letters(word):
    """The mask of each letter on the whole's size, and that size."""
    wide = sum(LETTERS[ch][0] + GAP for ch in word) - GAP + (TALL - 1) // LEAN
    out, x = [], 0
    for ch in word:
        w, strokes = LETTERS[ch]
        mask = Image.new('L', (wide, TALL), 0)
        d = ImageDraw.Draw(mask)
        for r in range(TALL):
            for a, b in _spans(strokes, r):
                off = x + (TALL - 1 - r) // LEAN
                d.line([(off + a, r), (off + b - 1, r)], fill=255)
        out.append(mask)
        x += w + GAP
    return out, (wide, TALL)


def _colour(r):
    side, at, n = (SKY, r, WAIST) if r < WAIST else (GROUND, r - WAIST, TALL - WAIST)
    return side[at * len(side) // n]


@lru_cache(None)
def _letter(word, i, white):
    """Letter i with its outline of ink and its rim, `white` as it catches the light."""
    (mask, (w, h)) = letters(word)[0][i], letters(word)[1]
    on = mask.load()
    im = Image.new('RGBA', (w + 8, h + 8), (0, 0, 0, 0))
    px = im.load()

    def at(x, y):
        return 0 <= x < w and 0 <= y < h and on[x, y] > 0
    for y in range(-3, h + 3):
        for x in range(-3, w + 3):
            if at(x, y):
                rgb = LIT if white else _colour(y)
                if not white and not (at(x + 1, y) and at(x, y + 1)):
                    rgb = tuple(int(v * k) for v, k in zip(rgb, SHADE))
            else:
                near = min((max(abs(dx), abs(dy)) for dy in range(-3, 4) for dx in range(-3, 4) if at(x + dx, y + dy)), default=9)
                if near > 3:
                    continue
                rgb = INK if near < 3 else RIM if white else EDGE
            px[x + 4, y + 4] = rgb + (255,)
    return im


def _glint(im, masks, at):
    """A slant of light on the letters' faces, its middle at column `at` of their top row."""
    w, h = masks[0].size
    band = Image.new('L', (w, h), 0)
    px = band.load()
    for r in range(h):
        for x in range(w):
            off = abs(x + r / LEAN - at)
            px[x, r] = 235 if off < 3 else 130 if off < 6 else 0
    for mask in masks:
        im.paste(LIT + (255,), (4, 4), Image.composite(band, Image.new('L', (w, h), 0), mask))


def named(word, f, each=EACH, white=4, shine=None):
    """The name `f` frames in, letter after letter as the light on the line reaches it: a picture."""
    masks, (w, h) = letters(word)
    im = Image.new('RGBA', (w + 8, h + 8), (0, 0, 0, 0))
    flash = shine is not None and 0 <= f - shine < 3
    states = [None if f < i * each else flash or f < i * each + white for i in range(len(masks))]
    here = [(i, _letter(word, i, state)) for i, state in enumerate(states) if state is not None]
    for _, one in here:
        im.alpha_composite(one)
    for i, one in here:                 # (a letter's outline never lies on its neighbour's face)
        face = Image.new('L', one.size, 0)
        face.paste(masks[i], (4, 4))
        im.paste(one, (0, 0), face)
    if shine is not None and 6 <= f - shine < 40:
        _glint(im, masks, (f - shine - 6) * 6 - 6)
    return im


def waist(y, pixel=PIXEL):
    """Where the line runs through a name with its middle at `y`."""
    return y + (WAIST + 0.5 - TALL / 2) * pixel


def word(im, name, f, y=540, pixel=PIXEL, wire=0.9, each=EACH, shine=None):
    """The update's name with its middle at `y`, the line of light through it from side to side of the screen."""
    ran = (f + each) / (len(name) * each + each)
    if wire and ran > 0:
        c.wire(im, waist(y, pixel), im.width * 0.56 * min(1.0, 0.2 + ran), wire, at=2 * ran - 1 if ran <= 1.05 else None)
    centred(im, named(name, f, each, shine=shine), y, pixel=pixel)
    return im


@lru_cache(None)
def _part(i, white):
    """The logo's mark, CYBERWORLD or ENDLESS on the whole logo's size; `white`, its faces as they catch the light."""
    base, _ = art.logo()
    box = ((0, 0, 53, base.height), (53, 0, base.width, 17), (53, 17, base.width, base.height))[i]
    im = Image.new('RGBA', base.size, (0, 0, 0, 0))
    im.paste(base.crop(box), box[:2])
    if white:
        px = im.load()
        for y in range(im.height):
            for x in range(im.width):
                if px[x, y][3] and px[x, y][:3] != art.INK:
                    px[x, y] = (RIM if px[x, y][:3] == art.EDGE else LIT) + (255,)
    return im


def logo(im, f, y, pixel=PIXEL, beats=BEATS):
    """The game's own mark and name, its middle at `y`: a part on each of
    `beats`, larger for two frames and white for five as it lands."""
    for i, beat in enumerate(beats):
        age = f - beat
        if age >= 0:
            centred(im, _part(i, age < 5), y, pixel=pixel + (2 if age < 1 else 1 if age < 2 else 0))
    return im


def lockup(im, name, f, y=236, beats=BEATS, comes=COMES, each=EACH, shine=SHINE):
    """The logo, and the update's name under it, larger; `y` the middle of both."""
    if f >= comes - each:
        word(im, name, f - comes, y + 112, each=each, shine=shine - comes)
    return logo(im, f, y - 100, beats=beats)
