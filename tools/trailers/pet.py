"""The trailer frame from 0.29.0. The paths in the site's hero lead
into the chapters. Keep the clock, the in-game pictures and Dad's boxes
in house.py so that older cuts still render with their original look.
See .claude/skills/trailer/blueprint.md.
"""
from functools import lru_cache
from pathlib import Path
import random

from PIL import Image, ImageDraw, ImageFont

import steam_art as art
import trailer_youtube
from trailers import house as h

INK = (3, 12, 31)
NAVY = (6, 25, 52)
OCEAN = (13, 61, 88)
EDGE = (39, 117, 153)
ICE = (130, 245, 255)
LIME = (198, 255, 140)
LIGHT = (212, 243, 255)
GOLD = (255, 214, 16)
COFFEE = trailer_youtube.COFFEE.removeprefix('https://')


def enlarge(im, n):
    return im.resize((im.width * n, im.height * n), Image.NEAREST)


def place(im, stamp, x, y):
    im.paste(stamp, (x - stamp.width // 2, y - stamp.height // 2), stamp)


def stripes(d, x, y):
    """The three slanted strokes before a heading on the site."""
    for i, ink in enumerate((art.GREEN, art.GREEN_HI, LIME)):
        a = x + 15 * i
        d.polygon([(a, y + 14), (a + 11, y - 14), (a + 20, y - 14), (a + 9, y + 14)], ink)


def badge(d, x, y, version):
    d.rounded_rectangle((x, y - 23, x + 174, y + 23), radius=5, fill='#00412e', outline=art.GREEN, width=3)
    d.rectangle((x + 16, y - 5, x + 26, y + 5), art.GREEN_HI)
    line(d, x + 99, y, 'v' + version, 30, LIME, 700, 'mm')


@lru_cache(None)
def pixel(size, weight):
    font = ImageFont.truetype(h.PIXEL, size)
    font.set_variation_by_axes([weight])
    return font


def fit(words, size, weight, width):
    while size > 12 and pixel(size, weight).getlength(words) > width:
        size -= 1
    return size


def line(d, x, y, words, size, colour, weight=500, anchor='lm'):
    d.text((x, y), words, font=pixel(size, weight), fill=colour, anchor=anchor, features=['-liga'])


@lru_cache(None)
def logo(n):
    # The Steam mark's original 142 by 32 pixels, including its keyline.
    mark, _ = art.logo()
    return enlarge(mark, n)


@lru_cache(None)
def emblem():
    mask = art.infinity_mask(.44)
    w, hgt = art.size(mask)
    im = Image.new('RGBA', (w + 4, hgt + 4))
    art.stamp(im, mask, 2, 2, art.INF_FILL, art.RINGS)
    return enlarge(im, 2)


@lru_cache(None)
def sky():
    return art.sky(h.LW, h.LH, (3, 11, 33), (9, 54, 84)).convert('RGB')


def glint(d, x, y, r, colour):
    d.line((x - r, y, x + r, y), colour)
    d.line((x, y - r, x, y + r), colour)
    d.point((x, y), h.WHITE)


@lru_cache(None)
def stars():
    rng = random.Random(29)
    return [(rng.randrange(h.LW), rng.randrange(h.LH), rng.randrange(96)) for _ in range(84)]


def field(fr):
    im = sky().copy()
    d = ImageDraw.Draw(im)
    for x, y, phase in stars():
        a = (fr + phase) % 96
        y = (y - (fr + phase) // 4) % h.LH
        if a < 16:
            glint(d, x, y, min(a, 16 - a) // 4, h.FRAME)
        else:
            d.line((x, y, x, y + 1), EDGE)
    return im


@lru_cache(None)
def title_background():
    """The same Net as the homepage, in 16:9. Shade the lettering's
    side once, leaving the lit junction to the right of every title."""
    hero, _ = art.hero()
    im = hero.crop((51, 2, 265, 122)).convert('RGB')
    shade = Image.new('L', im.size)
    d = ImageDraw.Draw(shade)
    for x in range(im.width):
        opacity = max(0, min(1, (174 - x) / 58))
        d.line((x, 0, x, im.height), round(236 * opacity))
    return Image.composite(Image.new('RGB', im.size, '#04152b'), im, shade)


def screen(d, x, y, scale, accent):
    """The inner border stops one pixel short of the whole game picture."""
    r, b = x + 240 * scale - 1, y + 160 * scale - 1
    for pad, colour in [(15, INK), (12, h.FRAME_LO), (9, h.FRAME_HI), (6, OCEAN), (3, INK)]:
        d.rectangle((x - pad, y - pad, r + pad, b + pad), outline=colour, width=3)
    for a, dx in ((x - 12, 1), (r + 12, -1)):
        for c, dy in ((y - 12, 1), (b + 12, -1)):
            for offset, length, colour in ((0, 54, ICE), (57, 14, accent)):
                d.line((a + dx * offset, c, a + dx * (offset + length), c), colour, 5)
            d.line((a, c, a, c + dy * 30), ICE, 5)


@lru_cache(None)
def qr():
    # qrencode -8 -l Q -s 1 -m 4 -o coffee.png https://buymeacoffee.com/saschb2b
    # Keep the four-module quiet zone and use an integer scale throughout.
    with Image.open(Path(__file__).with_name('coffee.png')) as im:
        return enlarge(im.convert('RGB'), 6)


@lru_cache(None)
def landing():
    im = Image.new('RGBA', (136, 56))
    art.net(im, 68, 20, [(0, 0, 4, 4), (1, 4, 7, 'v'), (4, 1, 7, 'u')], 0, specks=False)
    return enlarge(im, 3)


class Trailer(h.Trailer):
    def backdrop(self, fr):
        return enlarge(self.base(fr), 3).crop((0, 0, h.W, h.H))

    def big_frame(self, fr):
        im = self.backdrop(fr)
        d = ImageDraw.Draw(im)
        screen(d, *h.BIG, 4, self.accent)
        for x in (74, 1206):
            for i in range(3):
                ink = self.accent if i == fr // self.beat % 3 else EDGE
                d.polygon([(x - 13, 316 + 36 * i), (x, 324 + 36 * i), (x + 13, 316 + 36 * i),
                           (x + 13, 325 + 36 * i), (x, 333 + 36 * i), (x - 13, 325 + 36 * i)], ink)
        return im, d

    def draw_title(self, fr, play=None):
        """One title for the series. Only the name, version and release
        status vary. The poster uses the status line as its play link."""
        k = fr - self.slots['title'][0]
        bg = title_background().copy()
        d = ImageDraw.Draw(bg)
        for x, y, delay in ((165, 62, 0), (193, 26, 22), (148, 101, 46)):
            t = (k - delay) % 72
            if t < 16:
                glint(d, x, y, min(t, 16 - t) // 2, ICE)
        im = enlarge(bg, 6).crop((0, 0, h.W, h.H))
        place(im, logo(5), 431, 238)
        d = ImageDraw.Draw(im)
        if k >= self.beat:
            size = fit(self.name, 69, 600, 725)
            line(d, 84, 412, self.name, size, h.WHITE, 600)
        if play:
            d.polygon([(86, 488), (86, 522), (113, 505)], GOLD)
            line(d, 136, 505, play, 40, h.WHITE, 600)
        elif k >= 2 * self.beat:
            version = 'v' + self.version
            line(d, 84, 505, version, 40, LIME, 600)
            x = 84 + round(pixel(40, 600).getlength(version)) + 24
            line(d, x, 505, '·  ' + self.status.capitalize(), 40, LIGHT)
        return im

    def play_poster(self, label):
        return self.draw_title(self.poster, play=label)

    def heading(self, im, label, number, share):
        d = ImageDraw.Draw(im)
        d.rectangle((0, 0, h.W, 81), fill='#04233a')
        d.rectangle((0, 80, h.W, 83), fill=art.GREEN)
        stripes(d, 62, 47)
        line(d, 130, 46, number, 38, self.accent, 700)
        line(d, 198, 46, label, fit(label, 42, 700, 405), h.WHITE, 700)
        # Custom gauge. The last beat lights the whole bar.
        d.rectangle((623, 36, 962, 57), fill=INK, outline=EDGE, width=2)
        for i in range(24):
            x = 627 + 14 * i
            ink = ICE if share >= 1 else self.accent if i / 24 < share else OCEAN
            d.rectangle((x, 40, x + 10, 53), ink)
        place(im, emblem(), 1011, 46)
        badge(d, 1054, 46, self.version)

    def chapter_icon(self, seg):
        return h.icon(seg.icon or 'icon-layers', 7)

    def preview(self, shot):
        return shot.sample(shot.start + self.beat, self.beat)

    def menu(self, im, seg, shot, fr):
        d = ImageDraw.Draw(im)
        place(im, landing(), 250, 178)
        k = fr - seg.card
        dy = round(32 * (1 - h.ease((k + 1) / 10))) + (0, -3, -6, -3)[k // 6 % 4]
        place(im, self.chapter_icon(seg), 250, 153 + dy)
        for i, entry in enumerate(seg.shots):
            active = entry == shot
            y = 279 + (77 if len(seg.shots) == 3 else 69) * i
            x = 51 - round(54 * (1 - h.ease((k + 1 - i * 2) / 6)))
            if k < i * 2:
                continue
            if active:
                d.rounded_rectangle((x, y - 31, x + 408, y + 31), 6, '#007947', '#42eb8c', width=3)
                progress = (fr + 1 - shot.start) / (shot.bars * self.bar)
                d.rectangle((x + 4, y + 27, x + 4 + round(400 * progress), y + 30), GOLD)
                d.polygon([(x + 377, y - 11), (x + 392, y), (x + 377, y + 11)], GOLD)
            else:
                d.rounded_rectangle((x, y - 31, x + 408, y + 31), 6, NAVY)
            preview = h.pic(*self.preview(entry)).resize((72, 48), Image.Resampling.BOX)
            im.paste(preview, (x + 13, y - 24))
            size = fit(entry.tag, 32, 600, 260)
            line(d, x + 104, y - 1, entry.tag, size, h.WHITE if active else LIGHT, 600)
        if shot:
            self.detail(d, shot, fr)

    def detail(self, d, shot, fr):
        """Chapters of three shots have room under their tabs for two lines."""

    def caption(self, d, words, count=''):
        d.rectangle((0, 611, h.W, h.H), fill='#04233a')
        d.rectangle((0, 611, h.W, 614), fill=EDGE)
        if count:
            words = f'{count} {words}'
        size = fit(words, 46, 700, 1140)
        line(d, 640, 656, words, size, h.WHITE, 700, 'mm')

    def opener(self, seg, fr):
        """An opening bar on the chapter's motif, or a take of its own."""
        frame = field(fr)
        place(frame, self.chapter_icon(seg), 120, 80)
        return enlarge(frame.crop((0, 0, 240, 160)), 3), seg.label

    def picture(self, seg, shot, fr):
        frame = h.pic(*shot.sample(fr, self.beat))
        if fr - shot.start < h.OPEN:
            prev = seg.shots.index(shot) - 1
            old = h.pic(*seg.shots[prev].sample(shot.start - 1, self.beat)) if prev >= 0 else None
            small = self.base(fr)
            self.arrive(small, old, frame, fr, shot, seg)
            frame = small.crop((*h.PIC, h.PIC[0] + 240, h.PIC[1] + 160))
        return enlarge(frame, 3)

    def draw_segment(self, fr):
        seg, shot = self.where(fr)
        im = self.backdrop(fr)
        d = ImageDraw.Draw(im)
        self.heading(im, seg.label, seg.number, (fr - seg.card) / (seg.bars * self.bar - self.beat))
        self.menu(im, seg, shot, fr)
        x, y = (v * h.S for v in h.PIC)
        screen(d, x, y, 3, self.accent)
        if shot:
            frame = self.picture(seg, shot, fr)
            self.caption(d, shot.caption, shot.count)
        else:
            frame, caption = self.opener(seg, fr)
            self.caption(d, caption)
        im.paste(frame, (x, y))
        return im

    def draw_recap(self, fr):
        start, end = self.slots['recap']
        im = self.backdrop(fr)
        d = ImageDraw.Draw(im)
        k = fr - start
        self.heading(im, 'Also in this update', f'{len(self.segments) + 1:02d}', k / (end - start - self.beat))
        pair = 2 * (k // self.bar)
        for j, tile in enumerate(self.recap[pair:pair + 2]):
            elapsed = k % self.bar - j * 2 * self.beat
            # Hold the second picture in shadow until beat three, then
            # let it play at the original rate from its first sample.
            x = 113 + j * 574
            screen(d, x, 127, 2, self.accent)
            frame = tile.frame(max(elapsed, 0))
            if elapsed < 0:
                frame = Image.blend(Image.new('RGB', frame.size, NAVY), frame, 0.45)
            im.paste(enlarge(frame, 2), (x, 127))
            if elapsed >= 0:
                line(d, x + 240, 508, tile.lines[0], 38, h.WHITE, 700, 'mm')
                line(d, x + 240, 553, tile.lines[1], 32, LIME, 600, 'mm')
        self.caption(d, *self.recap_caption)
        return im

    @lru_cache(None)
    def closing(self, credits):
        """One uninterrupted address and QR across the last four bars.
        The footer changes on the downbeat, the scan target never moves."""
        im = Image.new('RGB', (h.W, h.H), NAVY)
        d = ImageDraw.Draw(im)
        place(im, logo(3), 318, 100)
        line(d, 1185, 99, f'v{self.version}  ·  {self.status.capitalize()}', 40, h.WHITE, 600, 'rm')
        d.rectangle((0, 176, h.W, 468), '#093e56')
        d.rectangle((0, 173, h.W, 176), art.GREEN)
        im.paste(qr(), (944, 199))
        place(im, h.icon('icon-mail-open', 6), 118, 236)
        line(d, 188, 235, 'From Saschb2b', 42, LIME, 700)
        line(d, 84, 300, "A coffee helps me pay for the Net Square's server", 32, LIGHT)
        line(d, 84, 339, "and the tools I use for each update.", 32, LIGHT)
        d.rounded_rectangle((82, 380, 420, 444), 6, '#04233a', '#c8a951', width=3)
        place(im, h.icon('icon-coffee', 4), 124, 411)
        line(d, 165, 411, 'Buy me a coffee', 30, GOLD, 600)
        line(d, 453, 411, COFFEE, 30, h.WHITE, 600)
        if credits:
            h.address(d, 640, 511, h.SITE, ICE)
            for i, words in enumerate(self.systems):
                line(d, 640, 554 + 30 * i, words, 26, h.WHITE, 600, 'mm')
            for i, words in enumerate(self.foot):
                line(d, 640, 624 + 24 * i, words, 20, h.SOFT, 400, 'mm')
        else:
            line(d, 640, 575, self.thanks_line.capitalize(), 54, h.WHITE, 700, 'mm')
        return im

    def draw_stinger(self, fr):
        return self.closing(False).copy()

    def draw_end(self, fr):
        return self.closing(True).copy()
