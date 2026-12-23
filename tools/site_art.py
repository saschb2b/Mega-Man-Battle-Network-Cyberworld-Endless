#!/usr/bin/env python3
"""The project site's interface frames (web/assets/ui/*.png), drawn as pixel
art in the colours of BN6's PET screens and scaled 3x by CSS border-image.

Nothing here comes from the ROM: the shapes are drawn from code, only the
colours were measured from screenshots (docs/screenshots and the PET's own
screens). Run it after changing a frame; the PNGs are committed.

    python3 tools/site_art.py
"""
import math
import os

from PIL import Image

OUT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'web', 'assets', 'ui')

# the PET's colours (Cybeast Gregar's green PET)
GREEN = (8, 189, 115)
GREEN_LINE = (74, 231, 115)
DARK_GREEN = (0, 123, 74)
CYAN = (66, 198, 231)
CYAN_HI = (107, 222, 255)
CYAN_LO = (16, 140, 239)
WHITE = (247, 255, 247)
TEAL = (33, 115, 140)
NAVY = (16, 82, 107)
SLOT = (16, 99, 107)
SLOT_EDGE = (33, 74, 82)
PLATE = (0, 189, 74)
PLATE_HI = (198, 255, 140)
PLATE_LO = (0, 140, 56)
PLATE_OUT = (33, 74, 82)
PAPER = (247, 247, 247)
METAL_HI = (198, 222, 239)
METAL = (165, 189, 214)
METAL_LO = (99, 132, 148)
CARD = (222, 222, 239)
CARD_LO = (173, 181, 198)
INK = (41, 41, 41)
EXIT = (0, 49, 74)
OLIVE = (74, 123, 66)
GOLD = (255, 214, 16)
GOLD_LO = (198, 90, 0)


def rounded(size, r, layers, fill, bevel=None):
    """A square frame of `size` pixels: rings of (thickness, colour) from the
    outside in, corners rounded by `r`, then the fill. A colour may be a pair
    (upper-left, lower-right) for a bevel."""
    im = Image.new('RGBA', (size, size), (0, 0, 0, 0))
    for y in range(size):
        for x in range(size):
            px, py = x + 0.5, y + 0.5
            # distance inside a rounded square of side `size` and radius r
            dx = max(r - px, 0, px - (size - r))
            dy = max(r - py, 0, py - (size - r))
            if dx > 0 and dy > 0:
                d = r - math.hypot(dx, dy)
            else:
                d = min(px, py, size - px, size - py)
            if d <= 0:
                continue
            depth, colour = 0, fill
            for thick, c in layers:
                if d <= depth + thick:
                    colour = c
                    break
                depth += thick
            if isinstance(colour[0], tuple):
                colour = colour[0] if px + py < size else colour[1]
            im.putpixel((x, y), colour + (255,))
    return im


def pill(width, height, layers, fill, flat_left=False):
    """A plate whose ends come to a point (the PET's stat pills), or with a
    flat left end and a slanted right one (its menu plates)."""
    im = Image.new('RGBA', (width, height), (0, 0, 0, 0))
    mid = (height - 1) / 2
    for y in range(height):
        slope = int(abs(y - mid) + 0.5)
        left = 0 if flat_left else slope
        right = width - 1 - (y // 2 if flat_left else slope)
        for x in range(left, right + 1):
            # distance to the outline, in whole pixels
            d = min(x - left, right - x, y, height - 1 - y)
            colour = fill
            depth = 0
            for thick, c in layers:
                if d < depth + thick:
                    colour = c
                    break
                depth += thick
            if isinstance(colour[0], tuple):
                colour = colour[0] if y < mid else colour[1]
            im.putpixel((x, y), colour + (255,))
    return im


def tile():
    """The PET screen's floor: green with a light diagonal every 16 pixels."""
    im = Image.new('RGB', (16, 16), GREEN)
    for i in range(16):
        for w in range(2):
            im.putpixel(((i + w) % 16, 15 - i), GREEN_LINE)
    return im


# 12x12 icons for the menu plates and rows, drawn here. Letters pick colours.
ICON_INK = {
    'k': (33, 74, 82), 'w': WHITE, 's': CARD_LO, 'c': CYAN, 'b': CYAN_LO, 'n': NAVY,
    'y': GOLD, 'o': (247, 165, 0), 'g': GREEN_LINE, 'r': (255, 41, 33),
}
ICONS = {
    # a cursor arrow: jack in
    'play': """
..kk........
..kyk.......
..kook......
..koook.....
..kooook....
..koooook...
..koooook...
..kooook....
..koook.....
..kook......
..kyk.......
..kk........""",
    # an arrow into a tray: download
    'get': """
....kkkk....
....kyyk....
....kyyk....
..kkkyykkk..
..kyyyyyyk..
...kyyyyk...
....kyyk....
.....kk.....
kk........kk
kck......kck
kcckkkkkkcck
kkkkkkkkkkkk""",
    # an arrow out of a tray: a backup brought in (the player's Load)
    'put': """
.....kk.....
....kyyk....
...kyyyyk...
..kyyyyyyk..
..kkkyykkk..
....kyyk....
....kyyk....
....kkkk....
kk........kk
kck......kck
kcckkkkkkcck
kkkkkkkkkkkk""",
    # a screen's four corners: fullscreen
    'full': """
kkkkk..kkkkk
kwwwk..kwwwk
kwkkk..kkkwk
kwk......kwk
kkk......kkk
............
............
kkk......kkk
kwk......kwk
kwkkk..kkkwk
kwwwk..kwwwk
kkkkk..kkkkk""",
    # a red cross: forget it all
    'erase': """
kk........kk
krk......krk
.krk....krk.
..krk..krk..
...krkkrk...
....krrk....
....krrk....
...krkkrk...
..krk..krk..
.krk....krk.
krk......krk
kk........kk""",
    # a battle chip
    'chip': """
.kkkkkkkkkk.
.kwwwwwwwwk.
.kwkkkkkkwk.
.kwkbccbkwk.
.kwkcyyckwk.
.kwkbccbkwk.
.kwkkkkkkwk.
.kwwwwwwwwk.
.kwoowwsswk.
.kwwwwwwwwk.
.kkkkkkkkkk.
............""",
    # a speaker and its sound: the trailer's sound on
    'sound': """
.....k......
....kk...c..
...kwk....c.
kkkwwk.c...c
kwwwwk..c..c
kwwwwk..c..c
kwwwwk..c..c
kwwwwk..c..c
kkkwwk.c...c
...kwk....c.
....kk...c..
.....k......""",
    # the speaker crossed out: sound off
    'muted': """
.....k......
....kk......
...kwk......
kkkwwk.r...r
kwwwwk..r.r.
kwwwwk...r..
kwwwwk..r.r.
kwwwwk.r...r
kkkwwk......
...kwk......
....kk......
.....k......""",
    # steps down: the run, layer by layer
    'layers': """
kkkkkk......
kwccck......
kbbbbk......
kkkkkkkkk...
...kwccck...
...kbbbbk...
...kkkkkkkkk
......kwccck
......kbbbbk
......kkkkkk
............
............""",
    # a monitor with code: the source
    'code': """
kkkkkkkkkkkk
knnnnnnnnnnk
kngggnnnnnnk
knnnggggnnnk
kngggggnnnnk
knnnnnnnnnnk
kkkkkkkkkkkk
....kssk....
..kkkkkkkk..
..kssssssk..
..kkkkkkkk..
............""",
    # a monitor with a picture: a desktop
    'pc': """
kkkkkkkkkkkk
kbbbbbbbbbbk
kbbbwwbbbbbk
kbbbbbbbbbbk
kggggbbggggk
kggggggggggk
kkkkkkkkkkkk
....kssk....
..kkkkkkkk..
..kssssssk..
..kkkkkkkk..
............""",
    # a handheld
    'handheld': """
..kkkkkkkk..
..kssssssk..
..kskkkksk..
..kskcbksk..
..kskbcksk..
..kskkkksk..
..kssssssk..
..kkskssrk..
..kkkssrsk..
..kskssssk..
..kssssssk..
..kkkkkkkk..""",
    # a wide handheld, two sticks beside its screen: the Steam Deck
    'wide': """
............
............
.kkkkkkkkkk.
kssskkkksssk
kskskbcksssk
kssskcbksrsk
kssskbbksksk
kssskkkksssk
.kk......kk.
............
............
............""",
    # a New 3DS, open: two screens over the hinge, the Circle Pad and A
    '3ds': """
.kkkkkkkkkk.
.kssssssssk.
.kskkkkkksk.
.kskcbbbksk.
.kskbbbbksk.
.kskkkkkksk.
.kkkkkkkkkk.
.kssssssssk.
.kyskkkksrk.
.ksskcbkssk.
.ksskkkkssk.
.kkkkkkkkkk.""",
    # a Switch: its screen between the two Joy-Cons, a stick on each
    'switch': """
............
............
.kkkkkkkkkk.
kcckkkkkkrrk
kcskbbbbkrrk
kcckbwbbkrsk
kcckbbbbkrrk
kcckbbbbksrk
kcckkkkkkrrk
.kkkkkkkkkk.
............
............""",
    # a PlayStation Vita: its wide screen, a stick at each end below it
    'vita': """
............
............
..kkkkkkkk..
.kssssssssk.
kskkkkkkkksk
kskbwbbbbksk
kskbbbbbbksk
knkkkkkkkknk
.kssssssssk.
..kkkkkkkk..
............
............""",
    # a controller: the PS4 and the PS5, its D-pad and face buttons
    'pad': """
............
............
............
.kkkkkkkkkk.
kssssssssssk
ksnssssssrsk
knnnsssscsck
ksnssssssysk
ksssskkssssk
kssk....kssk
.kk......kk.
............""",
    # a phone: the Android app
    'phone': """
...kkkkkk...
..kssssssk..
..kbbbbbbk..
..kbwwbbbk..
..kbbbbbbk..
..kbbbbbbk..
..kggbbggk..
..kggggggk..
..kbbbbbbk..
..kssssssk..
..ksskkssk..
...kkkkkk...""",
    # a globe: the browser
    'web': """
....kkkk....
..kkcbbckk..
.kccbccbcck.
.kbbbbbbbbk.
kccbccccbcck
kccbccccbcck
kbbbbbbbbbbk
kccbccccbcck
.kccbccbcck.
.kbbbbbbbbk.
..kkcbbckk..
....kkkk....""",
    # a letter
    'mail': """
............
............
kkkkkkkkkkkk
kskwwwwwwksk
kwskwwwwkswk
kwwskwwkswwk
kwwwskkswwwk
kwwwwsswwwwk
kwwwwwwwwwwk
kkkkkkkkkkkk
............
............""",
    # the letter opened: its flap up, its inside showing
    'mail-open': """
............
.....kk.....
...kkwwkk...
.kkwwwwwwkk.
kkkkkkkkkkkk
kksssssssskk
kwksssssskwk
kwwksssskwwk
kwwwksskwwwk
kwwwwkkwwwwk
kwwwwwwwwwwk
kkkkkkkkkkkk""",
    # a star: the repository's star on GitHub
    'star': """
.....kk.....
....kyyk....
....kyyk....
...kyyyyk...
kkkkyyyykkkk
kyyyyyyyyyok
.kyyyyyyyok.
..kyyyyyok..
..kyyyyyok..
.kyyokkyyok.
.kyok..kyok.
.kkk....kkk.""",
    # a person and a plus: follow on GitHub
    'follow': """
...kkkk.....
..kwwwwk..y.
..kwwwwk.yyy
..kwwwwk..y.
...kkkk.....
..kkkkkk....
.kcccccck...
kcccccccck..
kcccccccck..
kcccccccck..
kkkkkkkkkk..
............""",
    # a beetle: a bug to report
    'bug': """
..s......s..
...s....s...
....kkkk....
...knnnnk...
s.kkkkkkkk.s
.krrrkkrrrk.
skrwrkkrrrks
.krrrkkrwrk.
skrrrkkrrrks
.krrrkkrrrk.
s.krrkkrrk.s
...kkkkkk...""",
    # a cup and its steam: a coffee for the project
    'coffee': """
...c..c.....
..c..c......
...c..c.....
............
kkkkkkkkk...
kwwwwwwwkkk.
kwwwwwwwk.k.
kwwwwwwwk.k.
kwwwwwwwkkk.
.kwwwwwk....
kkkkkkkkkkk.
.kkkkkkkkk..""",
    # two arrows, there and back: a save moved between systems
    'swap': """
......kk....
kkkkkkkyk...
kyyyyyyyyk..
kyyyyyyyyk..
kkkkkkkyk...
......kk....
....kk......
...kckkkkkkk
..kcccccccck
..kcccccccck
...kckkkkkkk
....kk......""",
    # a tower with two drives and its light: a Net Square of your own
    'server': """
..kkkkkkkk..
..kwwwwwwk..
..kwnnncwk..
..kwwwwwwk..
..kwnnncwk..
..kwwwwwwk..
..kwwwwwwk..
..kwwwwgwk..
..kssssssk..
..kkkkkkkk..
...kk..kk...
............""",
    # a feed's tile: a reader hears of every version
    'feed': """
.kkkkkkkkkk.
kooooooooook
kowwwwoooook
koooowwwoook
koooooowwook
kowwwooowook
kooowwoowwok
koooowwoowok
kooooowoowok
kowwoowoowok
kowwoowoowok
.kkkkkkkkkk.""",
    # two speech bubbles, one answering the other: the Discussions
    'talk': """
............
....kkkkkkkk
....kcccccck
kkkkkkkkccck
kwwwwwwkccck
kwssswwkccck
kwwwwwwkkkkk
kwsswwwk.kk.
kkkkkkkk.k..
.kk.........
.k..........
............""",
    # a bubble with three dots, someone typing: the chat
    'chat': """
............
..kkkkkkkk..
.kbbbbbbbbk.
kbbbbbbbbbbk
kbwwbwwbwwbk
kbwwbwwbwwbk
kbbbbbbbbbbk
.kbbbbbbbbk.
..kkbbkkkk..
....kbk.....
....kk......
............""",
}


def icon(rows):
    rows = rows.strip('\n').split('\n')
    im = Image.new('RGBA', (12, 12), (0, 0, 0, 0))
    for y, row in enumerate(rows):
        row = row[:12]
        for x, ch in enumerate(row):
            if ch in ICON_INK:
                im.putpixel((x, y), ICON_INK[ch] + (255,))
    return im


# The player page's cartridges (web/play/): what the game's launcher draws
# (src/launcher/launcher_cart.c), pixel for pixel at its small size: a Game
# Boy Advance cartridge, a DS card, and an open spot in the shape of each.
# After the real things' proportions, never traced. The page prints the
# label from the player's ROM.
PAK = {'size': (92, 57), 'label': (11, 12, 70, 36), 'hi': (126, 134, 152), 'mid': (74, 80, 92), 'lo': (48, 53, 63),
       'line': (18, 22, 30), 'recess': (34, 38, 46)}
DS_CARD = {'size': (53, 57), 'label': (4, 4, 45, 46), 'hi': (98, 104, 118), 'mid': (54, 58, 70), 'lo': (34, 37, 46),
           'line': (14, 16, 22), 'recess': (22, 24, 30)}
SHADOW, SHADOW_BY = (0, 0, 0, 80), 2
STRIP, STRIP_H, PRINT = (32, 36, 46), 9, (232, 238, 244)
DS = ('####...####', '#...#.#....', '#...#.#....', '#...#..###.', '#...#.....#', '#...#.....#', '####..####.')


def in_pak(x, y):
    """The cartridge's outline: shoulders wider than its foot, an arch along its top."""
    (w, h), rise = PAK['size'], 2
    side, down = min(x, w - 1 - x), y - rise
    along = side - w * 27 // 100
    arch = min(rise, 0 if along < 1 else 1 if along < 4 else 2)
    if side < 0 or y >= h or down < -arch:
        return False
    if y < h // 5:
        return side + down >= 2
    return side >= (w * 2 + 50) // 100 + (y == h - 1)


def in_card(x, y):
    """The DS card's: its lower left corner cut, its foot a pixel narrower at the right."""
    w, h = DS_CARD['size']
    up = h - 1 - y
    if not (0 <= x < w and 0 <= y < h) or (y == 0 and x in (0, w - 1)) or (up < 4 and x < (4, 2, 1, 1)[up]):
        return False
    return up >= 8 or x < w - 1


def shape_of(kind):
    return in_card if kind is DS_CARD else in_pak


def shell(kind):
    """The cartridge or the card without its label's print, its shadow beside it."""
    inside, (w, h) = shape_of(kind), kind['size']
    im = Image.new('RGBA', (w + SHADOW_BY, h + SHADOW_BY), (0, 0, 0, 0))

    def box(x, y, bw, bh, c):
        for j in range(y, y + bh):
            for i in range(x, x + bw):
                im.putpixel((i, j), c + (255,))

    def arrow(x, y, half, rows, c):
        for r in range(rows):
            reach = half * (rows - r) // rows
            box(x - reach, y + r, 2 * reach + 1, 1, c)

    for y in range(im.height):
        for x in range(im.width):
            if not inside(x, y):
                if inside(x - SHADOW_BY, y - SHADOW_BY):
                    im.putpixel((x, y), SHADOW)
                continue
            edge = not (inside(x - 1, y) and inside(x + 1, y) and inside(x, y - 1) and inside(x, y + 1))
            lit = not (inside(x, y - 2) and inside(x - 2, y))
            dim = not (inside(x, y + 2) and inside(x + 2, y))
            im.putpixel((x, y), kind['line' if edge else 'hi' if lit else 'lo' if dim else 'mid'] + (255,))
    lx, ly, lw, lh = kind['label']
    if kind is DS_CARD:
        box(lx - 1, ly - 1, lw + 2, lh + 2, kind['recess'])
        box(lx, ly, lw, STRIP_H, STRIP)
        for j, row in enumerate(DS):
            for i, ch in enumerate(row):
                if ch == '#':
                    im.putpixel((lx + 2 + i, ly + 1 + j), PRINT + (255,))
        for k in range(4):
            box(lx, ly + lh - 4 + k, k + 1, 1, kind['recess'])
        arrow(w // 2, h - 5, 2, 2, kind['hi'])
        return im
    # (the thumb's hollow under the arch, its lower lip in the light)
    start = w * 29 // 100
    wide, deep = w - 2 * start, ly - 5
    for i in range(wide):
        off = 2 * i - (wide - 1)
        down = deep * (wide * wide - off * off) // (wide * wide)
        box(start + i, 2, 1, down, kind['lo'])
        box(start + i, 2 + down, 1, 1, kind['hi'])
    # (the label's bed: dark where its rim shades it, light where the rim faces up)
    box(lx - 2, ly - 2, lw + 4, lh + 4, kind['hi'])
    box(lx - 2, ly - 2, lw + 3, lh + 3, kind['lo'])
    box(lx - 1, ly - 1, lw + 2, lh + 2, kind['recess'])
    foot = ly + lh + 3
    arrow(w // 2, foot, w * 9 // 100, (h - 3 - foot + 1) * 2 // 3, kind['lo'])
    return im


def open_spot(kind, colour):
    """The recess it goes in, its edge in dashes of three, a gap of two, clockwise."""
    inside, (w, h) = shape_of(kind), kind['size']
    im = Image.new('RGBA', (w + SHADOW_BY, h + SHADOW_BY), (0, 0, 0, 0))
    for y in range(h):
        for x in range(w):
            if not inside(x, y):
                continue
            at = (x if not inside(x, y - 1) else w + y if not inside(x + 1, y) else
                  2 * w + h - x if not inside(x, y + 1) else 2 * (w + h) - y if not inside(x - 1, y) else -1)
            im.putpixel((x, y), (colour if at >= 0 and at % 5 < 3 else (10, 58, 80)) + (255,))
    return im


def main():
    os.makedirs(OUT, exist_ok=True)
    art = {
        # a panel: dark outline, cyan, a white line, cyan, teal, then navy
        'panel': rounded(15, 4, [(1, DARK_GREEN), (2, CYAN), (1, WHITE), (1, CYAN), (1, TEAL)], NAVY),
        # the same around a picture of the game
        'screen': rounded(11, 3, [(1, DARK_GREEN), (1, CYAN_HI), (2, CYAN), (1, TEAL)], (0, 0, 0)),
        # a slot for numbers and rows, sunk into a panel
        'slot': rounded(9, 3, [(1, SLOT_EDGE)], SLOT),
        # a row lit by the cursor
        'slot-on': rounded(9, 3, [(1, GOLD_LO)], (123, 99, 16)),
        # the navigator's text box: a metal rim, a green frame, paper
        'textbox': rounded(15, 4, [(1, METAL_LO), (1, (METAL_HI, METAL)), (1, METAL), (1, DARK_GREEN), (2, GREEN_LINE)], PAPER),
        # a chip's card, as the Library shows one
        'card': rounded(11, 2, [(1, INK), (1, (PAPER, CARD_LO))], CARD),
        # the dark plate the EXIT sits on
        'exit': rounded(9, 4, [(1, OLIVE)], EXIT),
        # menu plates: flat left, slanted right; the lit one brighter
        'plate': pill(20, 16, [(1, PLATE_OUT), (1, (PLATE_HI, PLATE_LO))], PLATE, flat_left=True),
        'plate-on': pill(20, 16, [(1, PLATE_OUT), (1, ((255, 255, 200), (0, 160, 64)))], (74, 231, 115), flat_left=True),
        # a stat pill, pointed at both ends
        'pill': pill(20, 13, [(1, CYAN_LO), (1, (CYAN_HI, CYAN))], CYAN),
        'pill-gold': pill(20, 13, [(1, GOLD_LO), (1, ((255, 247, 165), (247, 165, 0)))], (255, 198, 33)),
    }
    for name, kind in (('pak', PAK), ('card', DS_CARD)):
        art[f'cart-{name}'] = shell(kind)
        art[f'cart-{name}-spot'] = open_spot(kind, CYAN)
        art[f'cart-{name}-spot-on'] = open_spot(kind, GOLD)
    for name, im in art.items():
        im.save(os.path.join(OUT, f'{name}.png'), optimize=True)
    for name, rows in ICONS.items():
        art[f'icon-{name}'] = icon(rows)
        art[f'icon-{name}'].save(os.path.join(OUT, f'icon-{name}.png'), optimize=True)
    tile().save(os.path.join(OUT, 'floor.png'), optimize=True)
    print('wrote', ', '.join(sorted(list(art) + ['floor'])), 'to', OUT)


if __name__ == '__main__':
    main()
