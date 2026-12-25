"""A cinematic trailer's lettering (.claude/skills/trailer/cinematic.md,
Words): capitals of the logo's own make (tools/steam_art.py's, the title
screen's), leaning as it leans, a pixel of theirs six of the screen's as the
game's own are. The first cut wrote in thin Lato, "not yet a cinematic mmbn
trailer" to the owner. The end card's lines, too long for these, are the
site's fonts. Nothing here is from the ROM.

    drawn('BLACKOUTS')                  a line of them as a small picture, a letter pixel a pixel
    paste(im, small, x, y, pixel=6)     a small picture on the large one
    line('Free. Bring your own.', 34)   a line in the site's font, as a mask
"""
from functools import lru_cache
import os

from PIL import Image, ImageDraw, ImageFont

import steam_art as art

PIXEL = 6                              # the screen's pixels a pixel of these
LEAN = art.LEAN
FONTS = os.path.join(art.ROOT, 'web', 'assets', 'fonts')
SPACE = 4

# the logo has eleven letters; these are the others and the figures, in its strokes (two pixels down, one across)
GLYPHS = {
    **art.GLYPHS,
    'A': ('.#####.', '##...##', '##...##', '##...##', '#######', '##...##', '##...##', '##...##', '##...##'),
    'F': ('#######', '##.....', '##.....', '##.....', '######.', '##.....', '##.....', '##.....', '##.....'),
    'G': ('.#####.', '##...##', '##.....', '##.....', '##.####', '##...##', '##...##', '##...##', '.#####.'),
    'H': ('##...##', '##...##', '##...##', '##...##', '#######', '##...##', '##...##', '##...##', '##...##'),
    'I': ('##',) * 9,
    'J': ('.....##', '.....##', '.....##', '.....##', '.....##', '.....##', '##...##', '##...##', '.#####.'),
    'K': ('##...##', '##..##.', '##.##..', '####...', '###....', '####...', '##.##..', '##..##.', '##...##'),
    'M': ('##...##', '###.###', '#######', '##.#.##', '##.#.##', '##...##', '##...##', '##...##', '##...##'),
    'P': ('######.', '##...##', '##...##', '##...##', '######.', '##.....', '##.....', '##.....', '##.....'),
    'Q': ('.#####.', '##...##', '##...##', '##...##', '##...##', '##...##', '##.#.##', '##..##.', '.###.##'),
    'T': ('######',) + ('..##..',) * 8,
    'U': ('##...##',) * 8 + ('.#####.',),
    'V': ('##...##',) * 6 + ('.##.##.', '..###..', '...#...'),
    'X': ('##...##', '##...##', '.##.##.', '..###..', '..###..', '..###..', '.##.##.', '##...##', '##...##'),
    'Z': ('#######', '.....##', '....##.', '...##..', '..##...', '.##....', '##.....', '##.....', '#######'),
    "'": ('##', '##', '.#', '..', '..', '..', '..', '..', '..'),
    '.': ('..', '..', '..', '..', '..', '..', '..', '##', '##'),
    '0': ('.####.',) + ('##..##',) * 7 + ('.####.',),
    '1': ('.##', '###') + ('.##',) * 7,
    '2': ('.####.', '##..##', '....##', '....##', '...##.', '..##..', '.##...', '##....', '######'),
    '3': ('.####.', '##..##', '....##', '....##', '..###.', '....##', '....##', '##..##', '.####.'),
    '4': ('##..##', '##..##', '##..##', '##..##', '######', '....##', '....##', '....##', '....##'),
    '5': ('######', '##....', '##....', '##....', '#####.', '....##', '....##', '##..##', '.####.'),
    '6': ('.####.', '##..##', '##....', '##....', '#####.', '##..##', '##..##', '##..##', '.####.'),
    '7': ('######', '....##', '....##', '...##.', '...##.', '..##..', '..##..', '..##..', '..##..'),
    '8': ('.####.', '##..##', '##..##', '##..##', '.####.', '##..##', '##..##', '##..##', '.####.'),
    '9': ('.####.', '##..##', '##..##', '##..##', '.#####', '....##', '....##', '##..##', '.####.'),
}
STEEL = [(178, 226, 255), (226, 246, 255), (255, 255, 255), (255, 255, 255), (255, 255, 255), (226, 246, 255), (178, 226, 255), (122, 196, 250), (84, 164, 236)]
RINGS = ((6, 12, 30), (28, 92, 168))   # an outline of ink, and the name's own blue round it


def mask(words):
    """A line as rows of 0 and 1, each letter as wide as it is."""
    high = art.GLYPH_H
    wide = sum((SPACE if c == ' ' else len(GLYPHS[c][0])) + 1 for c in words) - 1 + (high - 1) // LEAN
    rows, x = [[0] * wide for _ in range(high)], 0
    for c in words:
        if c != ' ':
            for r, row in enumerate(GLYPHS[c]):
                for i, p in enumerate(row):
                    if p == '#':
                        rows[r][x + i + (high - 1 - r) // LEAN] = 1
        x += (SPACE if c == ' ' else len(GLYPHS[c][0])) + 1
    return rows


@lru_cache(None)
def drawn(words, fill=tuple(STEEL), rings=RINGS):
    """A line in those colours from top to bottom, its rings round it, as a small picture."""
    rows, edge = mask(words.upper()), len(rings)
    im = Image.new('RGBA', (len(rows[0]) + 2 * edge, len(rows) + 2 * edge), (0, 0, 0, 0))
    art.stamp(im, rows, edge, edge, list(fill), list(rings))
    return im


def paste(im, small, x, y, much=1.0, pixel=PIXEL):
    """A small picture on the large one, each of its pixels a square."""
    if much <= 0:
        return
    big = small.resize((small.width * pixel, small.height * pixel), Image.NEAREST)
    alpha = big.getchannel('A')
    im.paste(big.convert('RGB'), (round(x), round(y)), alpha.point(lambda v: int(v * much)) if much < 1 else alpha)


def centred(im, small, y, much=1.0, pixel=PIXEL, x=None):
    """The same with its middle at `y`, and at `x` or the picture's own middle."""
    x = im.width / 2 if x is None else x
    paste(im, small, x - small.width * pixel / 2, y - small.height * pixel / 2, much, pixel)


@lru_cache(None)
def _font(name, size, weight=None):
    font = ImageFont.truetype(os.path.join(FONTS, name), size)
    if weight:
        font.set_variation_by_axes([weight])
    return font


def line(words, size):
    """A line in the site's own font, both cases, as a mask. Its B, C and
    figures are Silkscreen's: Pixelify's B reads as a G (the owner, 26
    October) and its 5 as an S."""
    plain, caps = _font('pixelify-sans.woff2', size, 600), _font('silkscreen-400.woff2', round(size * 0.94))
    foot, other = plain.getbbox('H')[3], caps.getbbox('H')[3]
    wide = [(caps if c in 'BC0123456789' else plain).getlength(c) for c in words]
    im = Image.new('L', (int(sum(wide)) + 4, round(size * 1.5)), 0)
    d, x = ImageDraw.Draw(im), 2.0
    for c, w in zip(words, wide):
        if c in 'BC0123456789':
            d.text((round(x), foot - other), c, font=caps, fill=255)
        else:
            d.text((round(x), 0), c, font=plain, fill=255, features=['-liga'])
        x += w
    return im.crop((0, 0, im.width, min(im.height, im.getbbox()[3] + 2)))
