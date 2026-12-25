"""A cinematic trailer's picture (.claude/skills/trailer/cinematic.md): the
game's whole frame as large as the screen takes it, moving slowly one way,
its own light carried into the sides; black, white, a few words in one
corner in the logo's own letters (cinema_letters.py), one title
(cinema_title.py). No frame round it, no captions, nobody who presents it.

The game's picture is 3:2 and the screen 16:9. Nothing of it is cut off: at
6.75 screen pixels a game pixel it stands as high as the screen, and what is
left on both sides is its own edge, mirrored, out of focus and falling into
the dark. `placed` refuses a shot that would push any of it off the screen.

A cut gives its shots (cinema_shots.py's list) and what it draws over them:

    Cinema(work, shots, over={name: draw(im, f, shot, work)}).compose(only)

writes work/frames/00000.png on, 1920 x 1080 and 60 a second, on four cores."""
from concurrent.futures import ProcessPoolExecutor
from functools import lru_cache
import math
import os

from PIL import Image, ImageChops, ImageDraw, ImageFilter

import pil_nearest  # noqa: F401  (Pillow's nearest resize kept working: tools/pil_nearest.py)
from trailers.cinema_letters import PIXEL, drawn, paste
from trailers.cinema_shots import starts

W, H = 1920, 1080
GAME = (240, 160)
WIDE = (320, 180)                      # the game's frame with its light round it, in game pixels
WHOLE = H / GAME[1]                    # 6.75: the frame as high as the screen
CORES = 4
WHITE = (255, 255, 255)
CORNER = (132, 958)                    # where the corner's words begin, on their middle


# ---- words ----

def lay(im, mask, xy, colour=WHITE, much=1.0, shade=0.0, soft=6):
    """A mask on the picture in a colour, `much` of it, over its own soft shadow."""
    if much <= 0:
        return
    x, y = round(xy[0]), round(xy[1])
    if shade:
        pad = 3 * soft
        dark = Image.new('L', (mask.width + 2 * pad, mask.height + 2 * pad), 0)
        dark.paste(mask, (pad, pad))
        dark = dark.filter(ImageFilter.GaussianBlur(soft)).point(lambda v: min(255, int(v * 2.2 * shade * much)))
        im.paste((0, 0, 0), (x - pad, y - pad), dark)
    im.paste(colour, (x, y), mask.point(lambda v: int(v * much)) if much < 1 else mask)


def middle(im, mask, y, **how):
    lay(im, mask, ((im.width - mask.width) / 2, y - mask.height / 2), **how)


def eased(t):
    """0 to 1, slow at both ends."""
    t = max(0.0, min(1.0, t))
    return t * t * (3 - 2 * t)


@lru_cache(None)
def _corner():
    """The dark the corner's words stand in, whatever the picture has there: the light falls away towards it."""
    small = Image.new('L', (W // 8, H // 8))
    px = small.load()
    for y in range(small.height):
        for x in range(small.width):
            px[x, y] = int(225 * max(0.0, 1 - math.hypot(x * 8 / 1000, (H - y * 8) / 330)) ** 0.8)
    return small.resize((W, H), Image.BICUBIC)


def label(im, words, f):
    """The corner's words, there and gone with their picture: they run in on
    a thread of light from the screen's edge and stand from its fourth frame
    on, white for as long as they move."""
    if not words:
        return
    im.paste((0, 0, 0), (0, 0), _corner())
    small = drawn(words, ((255, 255, 255),) * 9) if f < 4 else drawn(words)
    x, y = CORNER[0] - (150, 60, 20, 5)[f] if f < 4 else CORNER[0], CORNER[1]
    thread = Image.new('L', im.size, 0)
    px, long, ran = thread.load(), x + 40, (f + 3) / 9
    for i in range(max(0, long)):
        v = 150 + 60 * i / long + 255 * math.exp(-((i / long - ran) / 0.12) ** 2)
        px[i, y], px[i, y + 1] = min(255, int(v)), min(255, int(v * 0.6))
    shine(im, thread, (196, 226, 255), 5)
    paste(im, small, x, y - small.height * PIXEL / 2)


# ---- light: a line of it, and out of white ----

def shine(im, mask, colour=WHITE, glow=0, much=1.0):
    """A mask added to the picture as light, with a glow of `glow` pixels round it."""
    if much <= 0:
        return im
    box = mask.getbbox()
    if not box:
        return im
    pad = 4 * glow + 2
    box = (max(0, box[0] - pad), max(0, box[1] - pad), min(im.width, box[2] + pad), min(im.height, box[3] + pad))
    core = mask.crop(box)
    if glow:
        core = ImageChops.add(core, core.filter(ImageFilter.GaussianBlur(glow)).point(lambda v: min(255, v * 4)))
    lit = Image.merge('RGB', [core.point(lambda v, c=c: int(v * c / 255 * much)) for c in colour])
    im.paste(ImageChops.add(im.crop(box), lit), box[:2])
    return im


def wire(im, y, reach, much=1.0, at=None, colour=(196, 226, 255), middle=W // 2):
    """A thin line of light `reach` pixels to each side, thinner towards its
    ends; `at` (-1 to 1) a pulse that runs along it."""
    if reach < 2 or much <= 0:
        return im
    line = Image.new('L', (W, 9), 0)
    px = line.load()
    for x in range(max(0, int(middle - reach)), min(W, int(middle + reach) + 1)):
        u = abs(x - middle) / reach
        v = 150 * (1 - u ** 3)
        if at is not None:
            near = (x - middle) / reach - at
            v += 255 * math.exp(-(near / 0.045) ** 2)
        px[x, 4] = min(255, int(v))
        px[x, 5] = min(255, int(v * 0.55))
    mask = Image.new('L', im.size, 0)
    mask.paste(line, (0, int(y) - 4))
    shine(im, mask, colour, 5, much)
    if at is not None and -1 <= at <= 1:
        x = middle + at * reach
        dot = Image.new('L', im.size, 0)
        ImageDraw.Draw(dot).ellipse([x - 9, y - 2.4, x + 9, y + 2.4], fill=255)
        shine(im, dot, WHITE, 14, much)
    return im


def out_of_white(im, f, held=8, falls=70):
    """The picture coming out of white: all of it for `held` frames, then less and less."""
    much = 1.0 if f < held else max(0.0, 1 - (f - held) / falls) ** 2.2
    return Image.blend(im, Image.new('RGB', im.size, WHITE), much) if much > 0.002 else im


@lru_cache(8)
def _far(path, soft):
    """A frame of the game as nothing but its light: far out of focus, larger than the screen."""
    with Image.open(path) as im:
        small = im.convert('RGB').resize((480, 320), Image.BOX).crop((0, 25, 480, 295))
    return small.filter(ImageFilter.GaussianBlur(soft)).resize((W // 4 * 5 // 4, H // 4 * 5 // 4), Image.BICUBIC)


def far(path, f, frames, much=0.3, soft=16):
    """That light behind a title, moving slowly."""
    im, t = _far(path, soft), f / max(1, frames - 1)
    w, h = im.width * (0.92 - 0.08 * t), im.height * (0.92 - 0.08 * t)
    x, y = (im.width - w) / 2, (im.height - h) / 2
    return dimmed(im.resize((W, H), Image.BICUBIC, box=(x, y, x + w, y + h)), much)


def shaded(im, top=0, bottom=0, much=0.8):
    """The picture falling into the dark over its first `top` rows and its last `bottom`: where a still's words stand."""
    fall = Image.new('L', (1, im.height))
    for y in range(im.height):
        t = max(1 - y / top if top else 0, 1 - (im.height - 1 - y) / bottom if bottom else 0, 0)
        fall.putpixel((0, y), int(255 * much * eased(t)))
    im.paste((0, 0, 0), (0, 0), fall.resize(im.size))
    return im


def sunk(im, shot, f, top=250, sides=330):
    """A shot's picture sinking into the dark at its top and its sides, with
    no light round it: what a lockup stands on. That picture is smaller than
    the screen, and its edge right under the letters would show."""
    z, x, y = placed(shot, f)
    left, above = W / 2 + (x - GAME[0] / 2) * z, H / 2 + (y - GAME[1] / 2) * z
    down, across = Image.new('L', (1, H)), Image.new('L', (W, 1))
    for v in range(H):
        down.putpixel((0, v), int(255 * eased((v - above) / top)))
    for v in range(W):
        across.putpixel((v, 0), int(255 * eased(min(v - left, left + GAME[0] * z - v) / sides)))
    mask = ImageChops.multiply(down.resize((W, H)), across.resize((W, H)))
    return ImageChops.multiply(im, mask.convert('RGB'))


def aside(im, bright, dark):
    """The picture falling into the dark from left to right, all of it until column `bright` and none after `dark`: what a note stands beside."""
    across = Image.new('L', (im.width, 1))
    for v in range(im.width):
        across.putpixel((v, 0), int(255 * (1 - eased((v - bright) / (dark - bright)))))
    return ImageChops.multiply(im, across.resize(im.size).convert('RGB'))


def play(im, x, y, r):
    """A thin ring with a play mark in it, as light on the picture."""
    k = 4
    mask = Image.new('L', (2 * (r + 8) * k,) * 2, 0)
    d, mid = ImageDraw.Draw(mask), (r + 8) * k
    d.ellipse([mid - r * k, mid - r * k, mid + r * k, mid + r * k], outline=255, width=4 * k)
    d.polygon([(mid - 0.30 * r * k, mid - 0.46 * r * k), (mid - 0.30 * r * k, mid + 0.46 * r * k), (mid + 0.52 * r * k, mid)], fill=255)
    mask = mask.resize((2 * (r + 8),) * 2, Image.LANCZOS)
    whole = Image.new('L', im.size, 0)
    whole.paste(mask, (x - r - 8, y - r - 8))
    return shine(im, whole, (226, 240, 255), 7)


# ---- the frame and its light ----

@lru_cache(None)
def _falloff(k):
    """How bright the sides are: two thirds beside the frame, near nothing at the screen's edge."""
    mask = Image.new('L', (WIDE[0], WIDE[1]))
    px = mask.load()
    for y in range(WIDE[1]):
        for x in range(WIDE[0]):
            out = max(abs(x + 0.5 - WIDE[0] / 2) - GAME[0] / 2, abs(y + 0.5 - WIDE[1] / 2) - GAME[1] / 2, 0)
            px[x, y] = int(255 * 0.62 * max(0.0, 1 - out / 34) ** 1.4)
    return mask.resize((WIDE[0] * k, WIDE[1] * k), Image.BICUBIC).convert('RGB')


def lit_round(im):
    """The game's frame in the middle of its own light: k times 320 x 180, k
    the take's own scale (6) or, for the game's plain picture, 8."""
    plain = im.size == GAME
    k = 8 if plain else im.width // GAME[0]
    small = im if plain else im.resize(GAME, Image.BOX)
    mx, my = (WIDE[0] - GAME[0]) // 2, (WIDE[1] - GAME[1]) // 2
    around = Image.new('RGB', WIDE)
    for dx in (-1, 0, 1):
        for dy in (-1, 0, 1):
            part = small.transpose(Image.FLIP_LEFT_RIGHT) if dx else small
            part = part.transpose(Image.FLIP_TOP_BOTTOM) if dy else part
            around.paste(part, (mx + dx * GAME[0], my + dy * GAME[1]))
    around = around.filter(ImageFilter.GaussianBlur(4.5)).resize((WIDE[0] * k, WIDE[1] * k), Image.BICUBIC)
    around = ImageChops.multiply(around, _falloff(k))
    around.paste(im.resize((GAME[0] * k, GAME[1] * k), Image.NEAREST) if plain else im, (mx * k, my * k))
    return around, k


def placed(shot, f):
    """(screen pixels a game pixel, the picture's middle off the screen's in game pixels) at frame f of a shot."""
    t = eased(f / max(1, shot.frames - 1)) * 0.35 + f / max(1, shot.frames - 1) * 0.65     # (never quite still, never a jerk)
    z = shot.push[0] + (shot.push[1] - shot.push[0]) * t
    (x0, y0), (x1, y1) = shot.drift
    x, y = x0 + (x1 - x0) * t, y0 + (y1 - y0) * t
    for off, side, screen in ((x, GAME[0], W), (y, GAME[1], H)):
        if (side / 2 + abs(off)) * z > screen / 2 + 0.5:
            raise SystemExit(f'{shot.name}: the game\'s frame would leave the screen at frame {f} (cinematic.md: whole frames only)')
    return z, x, y


def seen(im, z, x, y):
    """A frame of the game as the screen shows it."""
    big, k = lit_round(im)
    w, h = W * k / z, H * k / z
    cx, cy = big.width / 2 - x * k, big.height / 2 - y * k
    box = (cx - w / 2, cy - h / 2, cx + w / 2, cy + h / 2)
    past = max(-box[0], box[2] - big.width), max(-box[1], box[3] - big.height)
    if max(past) > 0:                   # (small or to one side there is more dark round it than the light reaches)
        px, py = (int(max(0, v)) + 2 for v in past)
        more = Image.new('RGB', (big.width + 2 * px, big.height + 2 * py))
        more.paste(big, (px, py))
        big, box = more, (box[0] + px, box[1] + py, box[2] + px, box[3] + py)
    return big.resize((W, H), Image.BICUBIC, box=box)


def dimmed(im, much):
    return im if much >= 0.999 else im.point(lambda v: int(v * max(0.0, much)))


# ---- the cut ----

class Cinema:
    def __init__(self, work, shots, over=None):
        self.work, self.shots, self.over = work, shots, over or {}
        self.at = starts(shots)

    def take(self, name, i):
        have = len([f for f in os.listdir(os.path.join(self.work, name)) if f.endswith('.png')])
        if not 0 <= i < have:
            raise SystemExit(f'{name}: frame {i} of {have}')
        with Image.open(os.path.join(self.work, name, f'{i:05d}.png')) as im:
            return im.convert('RGB')

    def frame(self, n):
        shot = next(s for s in reversed(self.shots) if self.at[s.name] <= n)
        f = n - self.at[shot.name]
        if shot.take:
            im = seen(self.take(shot.take, shot.shown(f)), *placed(shot, f))
            fade = min(1.0, (f + 1) / (shot.fade[0] + 1), (shot.frames - f) / (shot.fade[1] + 1))
            im = dimmed(im, fade)
        else:
            im = Image.new('RGB', (W, H))
        label(im, shot.label, f)
        if shot.name in self.over:
            im = self.over[shot.name](im, f, shot, self.work) or im
        return im

    def write(self, frames):
        for n in frames:
            self.frame(n).save(os.path.join(self.work, 'frames', f'{n:05d}.png'), compress_level=1)
        return len(frames)

    def compose(self, only=None):
        out = os.path.join(self.work, 'frames')
        os.makedirs(out, exist_ok=True)
        whole = sum(s.frames for s in self.shots)
        if only is None:
            for f in os.listdir(out):       # (a longer cut's last frames would stay on its end)
                os.remove(os.path.join(out, f))
        frames = sorted(only) if only else range(whole)
        parts = [list(frames)[i:i + 40] for i in range(0, len(frames), 40)]
        with ProcessPoolExecutor(CORES) as pool:
            done = 0
            for n in pool.map(self.write, parts):
                done += n
                if done % 400 < n:
                    print(f'{done} of {len(frames)} frames', flush=True)
