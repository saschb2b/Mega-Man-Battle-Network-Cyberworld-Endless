#!/usr/bin/env python3
"""Contact sheets for a trailer, to pick its frames and to review it by eye.

    python3 .claude/skills/trailer/scripts/sheets.py scenes VERSION
        each scene's footage, about 40 pictures a sheet, labelled with the
        footage frame to give a shot (sheets/SCENE.png)
    python3 .claude/skills/trailer/scripts/sheets.py frames VERSION [STEP]
        the drawn trailer every STEP frames (12 by default), 45 a sheet
        (sheets/all0.png, all1.png, ...)
    python3 .claude/skills/trailer/scripts/sheets.py pick VERSION F,F,...
        those frames of the drawn trailer, larger (sheets/pick.png); draw
        them first with tools/trailer.py VERSION --keep --frames F,F,...
    python3 .claude/skills/trailer/scripts/sheets.py joins VERSION
        a drawn cinematic cut, every shot's last frame beside the next one's
        first (sheets/joins0.png, joins1.png, ...)
    python3 .claude/skills/trailer/scripts/sheets.py retaken VERSION OLD
        its takes against those filmed before a change to the game, kept in
        the folder OLD: the same steps give the same frames, so what differs
        is the change. A line a take, and the frame that differs most of
        each, before over after (sheets/retaken0.png, ...)

All in .build/trailer-VERSION/sheets/.
"""
import os
import sys
from concurrent.futures import ProcessPoolExecutor
from functools import partial

from PIL import Image, ImageChops, ImageDraw, ImageStat

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..'))


def grid(paths, labels, cols, size, out):
    rows = (len(paths) + cols - 1) // cols
    sheet = Image.new('RGB', (cols * size[0], rows * (size[1] + 12)), (0, 0, 0))
    d = ImageDraw.Draw(sheet)
    for i, (p, label) in enumerate(zip(paths, labels)):
        x, y = (i % cols) * size[0], (i // cols) * (size[1] + 12)
        sheet.paste(Image.open(p).convert('RGB').resize(size), (x, y))
        d.text((x + 2, y + size[1]), label, fill=(255, 255, 0))
    sheet.save(out)
    print('wrote', os.path.relpath(out, ROOT))


def takes(work):
    """The footage in `work`: each folder that holds a run's frames."""
    return [name for name in sorted(os.listdir(work))
            if name not in ('sheets', 'frames', 'out') and not name.startswith('data-') and frames_of(os.path.join(work, name))]


def frames_of(folder):
    return sorted(f for f in os.listdir(folder) if f.endswith('.png') and f[:4].isdigit()) if os.path.isdir(folder) else []


def joins(version, work, out):
    sys.path[:0] = [ROOT, os.path.join(ROOT, 'tools')]
    import trailers
    cut = trailers.module(version)
    pairs = [(before.name, after.name, cut.AT[after.name]) for before, after in zip(cut.SHOTS, cut.SHOTS[1:])]
    for i in range(0, len(pairs), 12):
        pick = [(f'{name} {f}', f) for before, after, at in pairs[i:i + 12] for name, f in ((before, at - 1), (after, at))]
        grid([os.path.join(work, 'frames', f'{f:05d}.png') for _, f in pick], [label for label, _ in pick], 6, (400, 225),
             os.path.join(out, f'joins{i // 12}.png'))


def retake(work, old, name):
    """How a take differs from the old one: how many frames, the box all of it lies in, and the frame that does most."""
    count, most, worst, box = 0, 0, None, None
    now, was = frames_of(os.path.join(work, name)), frames_of(os.path.join(old, name))
    for f in sorted(set(now) & set(was)):
        before, after = (Image.open(os.path.join(d, name, f)).convert('RGB') for d in (old, work))
        apart = ImageChops.difference(before, after) if before.size == after.size else Image.new('RGB', after.size, 'white')
        here = apart.getbbox()
        if here:
            count += 1
            box = here if box is None else tuple(edge(a, b) for edge, a, b in zip((min, min, max, max), box, here))
            much = sum(ImageStat.Stat(apart).mean)
            if much > most:
                most, worst = much, f
    return name, len(now), len(was), count, box, worst


def retaken(work, old, out):
    names = [name for name in takes(work) if frames_of(os.path.join(old, name))]
    pick = []
    with ProcessPoolExecutor(2) as two:
        for name, now, was, count, box, worst in two.map(partial(retake, work, old), names):
            print(f'{name}: {now} frames, {was} before, '
                  + (f'{count} differ within {box}, most of all {worst[:-4]}' if count else 'all the same'), flush=True)
            if count:
                pick.append((name, worst))
    for i in range(0, len(pick), 4):
        part = pick[i:i + 4]
        grid([os.path.join(d, name, f) for d in (old, work) for name, f in part],
             [f'{name} {f[:-4]} {when}' for when in ('before', 'after') for name, f in part],
             len(part), (480, 320), os.path.join(out, f'retaken{i // 4}.png'))


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ('scenes', 'frames', 'pick', 'joins', 'retaken'):
        sys.exit(__doc__)
    what, version = sys.argv[1], sys.argv[2]
    work = os.path.join(ROOT, '.build', 'trailer-' + version)
    out = os.path.join(work, 'sheets')
    os.makedirs(out, exist_ok=True)
    if what == 'scenes':
        for name in takes(work):
            files = frames_of(os.path.join(work, name))
            pick = files[::max(1, len(files) // 40)][:40]
            grid([os.path.join(work, name, f) for f in pick], [f'{name} {f[:-4]}' for f in pick], 8, (240, 160),
                 os.path.join(out, name + '.png'))
        return
    if what == 'joins':
        return joins(version, work, out)
    if what == 'retaken':
        return retaken(work, os.path.abspath(sys.argv[3]), out)
    frames = os.path.join(work, 'frames')
    if what == 'frames':
        step = int(sys.argv[3]) if len(sys.argv) > 3 else 12
        have = sorted(int(f[:5]) for f in os.listdir(frames) if f.endswith('.png'))
        pick = [f for f in have if f % step == 0]
        for i in range(0, len(pick), 45):
            part = pick[i:i + 45]
            grid([os.path.join(frames, f'{f:05d}.png') for f in part], [str(f) for f in part], 9, (320, 180),
                 os.path.join(out, f'all{i // 45}.png'))
        return
    pick = [int(x) for x in sys.argv[3].split(',')]
    grid([os.path.join(frames, f'{f:05d}.png') for f in pick], [str(f) for f in pick], 3, (640, 360),
         os.path.join(out, 'pick.png'))


if __name__ == '__main__':
    main()
