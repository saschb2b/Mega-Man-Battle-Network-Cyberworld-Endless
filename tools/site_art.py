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


# The player page's cartridges (web/play/): the shape the game's launcher
# draws (src/launcher/launcher_art.c), pixel for pixel at its small size:
# a shell after the Game Boy Advance's in its proportions, a grip along its
# top, the label in a recess in its game's colours with light stripes, the
# face's dark window (the page draws the game's face there from the ROM),
# the connector's slot below. Never traced from a cartridge.
CART_W, CART_H = 92, 58
CART_OUTLINE = (24, 40, 56)
CART_GRIP = (140, 165, 189)
CART_RECESS = (60, 80, 100)
CART_PIN = (198, 150, 40)
CART_FACE = (16, 54, 74)
CART_LABEL = {   # top, foot, stripes
    'bn6': ((8, 189, 115), (0, 140, 82), (74, 231, 115)),
    'bn5': ((49, 156, 222), (16, 99, 165), (107, 222, 255)),
    'bn4': ((231, 74, 49), (165, 24, 16), (255, 140, 107)),
    'bn5-ds': ((148, 99, 222), (74, 41, 156), (214, 189, 255)),
    'bn4-blue': ((57, 99, 239), (24, 41, 148), (132, 181, 255)),
}
LABEL_X, LABEL_Y, LABEL_W, LABEL_H, FACE = 6, 9, 80, 38, 34


def cartridge(game):
    w, h = CART_W, CART_H
    im = Image.new('RGBA', (w, h), (0, 0, 0, 0))

    def inside(x, y):
        if x < 0 or y < 0 or x >= w or y >= h:
            return False
        dx = x if x < w // 2 else w - 1 - x
        return not ((y < 2 and dx + y < 2) or (y == h - 1 and dx == 0))

    def box(x0, y0, bw, bh, c):
        for y in range(y0, y0 + bh):
            for x in range(x0, x0 + bw):
                if 0 <= x < w and 0 <= y < h:
                    im.putpixel((x, y), c + (255,))

    for y in range(h):
        for x in range(w):
            if not inside(x, y):
                continue
            edge = not (inside(x - 1, y) and inside(x + 1, y) and inside(x, y - 1) and inside(x, y + 1))
            c = CART_OUTLINE if edge else METAL
            if not edge and (y == 1 or x == 1):
                c = METAL_HI
            if not edge and (y == h - 2 or x == w - 2):
                c = METAL_LO
            im.putpixel((x, y), c + (255,))
    for x in range(w * 5 // 8, w - 5):
        for y in range(2, 6):
            im.putpixel((x, y), (METAL_LO if x & 1 else CART_GRIP) + (255,))
    top, foot, stripe = CART_LABEL[game]
    box(LABEL_X - 1, LABEL_Y - 1, LABEL_W + 2, LABEL_H + 2, CART_RECESS)
    for y in range(LABEL_H):
        for x in range(LABEL_W):
            # (as C divides: toward zero)
            c = stripe if (x + y) % 12 < 2 else tuple(a + int((b - a) * y / LABEL_H) for a, b in zip(top, foot))
            im.putpixel((LABEL_X + x, LABEL_Y + y), c + (255,))
    box(LABEL_X + 2, LABEL_Y + 2, FACE, FACE, CART_FACE)
    floor = h - 8
    box(3, floor - 1, w - 6, 1, METAL_LO)
    box(w // 2 - 16, h - 5, 32, 4, CART_OUTLINE)
    for x in range(w // 2 - 14, w // 2 + 14, 2):
        box(x, h - 4, 1, 3, CART_PIN)
    for r in range(3):
        box(7 + r, floor + 1 + r, 5 - 2 * r, 1, METAL_LO)
    return im


def open_spot(colour):
    """An open cartridge spot: the recess, its edge in dashes of three, a gap of two."""
    w, h = CART_W, CART_H
    im = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    for y in range(1, h - 1):
        for x in range(1, w - 1):
            im.putpixel((x, y), (10, 58, 80, 255))
    edge = [(x, 0) for x in range(w)] + [(w - 1, y) for y in range(1, h)] + \
        [(x, h - 1) for x in range(w - 2, -1, -1)] + [(0, y) for y in range(h - 2, 0, -1)]
    for i, p in enumerate(edge):
        if i % 5 < 3:
            im.putpixel(p, colour + (255,))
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
    art['cart-bn6'] = cartridge('bn6')
    art['cart-bn5'] = cartridge('bn5')
    art['cart-bn4'] = cartridge('bn4')
    art['cart-bn5-ds'] = cartridge('bn5-ds')
    art['cart-bn4-blue'] = cartridge('bn4-blue')
    art['cart-spot'] = open_spot(CYAN)
    art['cart-spot-on'] = open_spot(GOLD)
    for name, im in art.items():
        im.save(os.path.join(OUT, f'{name}.png'), optimize=True)
    for name, rows in ICONS.items():
        art[f'icon-{name}'] = icon(rows)
        art[f'icon-{name}'].save(os.path.join(OUT, f'icon-{name}.png'), optimize=True)
    tile().save(os.path.join(OUT, 'floor.png'), optimize=True)
    print('wrote', ', '.join(sorted(list(art) + ['floor'])), 'to', OUT)


if __name__ == '__main__':
    main()
