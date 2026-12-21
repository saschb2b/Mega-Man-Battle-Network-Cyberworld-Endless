#!/usr/bin/env python3
"""Build the battle movies' two original cues and title artwork.

python3 tools/clip_brand.py (Pillow, qrcode 8.2 and the trailers' music
image). Only the finished mix and graphics travel with the game.
"""
import math
from pathlib import Path
import subprocess
import sys

import in_docker
import trailer_music as music
import trailer_soundfont as sf

ROOT = Path(music.ROOT)
SOUNDFONT = sf.SOUNDFONT
DOWNLOAD = 'https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/download/'
BPM = 150  # Two ticks per movie frame. The clash lands after sixteen frames.
INTRO, OUTRO = 66, 48


def score():
    # The pickup leaps to C, slides into the hit, then answers in syncopation.
    a = music.Score()
    a.hit('swish', 0, 0, 31, pan=-0.3)
    a.hit('kick', 0, 2, 12, vel=94)
    a.hit('bass', 0, 3, 10, 'C2', 77, bend=[(0, 7), (9, -4)])
    a.hit('swish', 0, 11, 20, vel=74, pan=0.55)
    for t, note in [(0, 'F4'), (4, 'Ab4'), (8, 'C5')]:
        a.hit('lead', 0, t+20, 4, note, 85 + 3*t, t/6 - 0.65)
    for t, length, note in [(12, 14, 'G5'), (30, 5, 'F5'), (36, 7, 'C5'), (48, 23, 'F5')]:
        t += 20
        a.hit('lead', 0, t, length, note, bend=[(0, -2), (2, 0), (length, 0)])
        a.hit('chime', 0, t, length, note, 77, 0.32)
    for t, note, length in [(12, 'F2', 17), (30, 'Eb2', 5), (36, 'C2', 9), (48, 'F2', 31)]:
        t += 20
        a.hit('bass', 0, t, length, note)
        a.hit('kick', 0, t, 12)
    for t in (32, 68):
        a.hit('power', 0, t, 23, 'F3', pan=-0.26)
        a.hit('crash', 0, t, 30, vel=94, pan=0.25)
    for t in (9, 12, 36, 45, 48):
        a.hit('snare', 0, t+20, 12, vel=82 if t % 6 else 127)
    for i, t in enumerate((18, 24, 42, 54, 60, 66, 72)):
        a.hit('hat', 0, t+20, 5, vel=90, pan=(-1)**i * 0.55)

    # The same leap in major for the gold loop, the two title lines and
    # their glint. A high answer rings over the last electric piano chord.
    b = music.Score()
    for t, pitch, pan in [(0, 'F4', -0.5), (6, 'A4', 0.35), (12, 'C5', -0.25), (22, 'G5', 0.24), (30, 'F5', 0)]:
        b.hit('chime', 0, t, 34, pitch, 120, pan)
        b.hit('bell', 0, t, 42, pitch, 93, -pan)
    for t, pitch in [(0, 'C3'), (30, 'F2')]:
        b.hit('bass', 0, t, 22, pitch, 69)
        b.hit('keys', 0, t, 34, 'F3', 102)
    for i, pitch in enumerate(('A5', 'C6', 'G6')):
        b.hit('bell', 0, 40 + i*4, 24, pitch, 61 - 10*i, -0.5 + 0.5*i)
    return a, b


def render():
    kit = {
        'lead': sf.instrument(81, [74], 0.7),
        'bass': sf.instrument(34, [41], 0.9),
        'power': sf.instrument(30, [53, 60, 65], 0.7),
        'keys': sf.instrument(4, [53, 60, 64, 69, 79], 1.1),
        'chime': sf.instrument(12, [72], 1.0),
        'bell': sf.instrument(8, [79], 1.5),
        'kick': sf.drum(36, 0.17, program=24),
        'snare': sf.drum(40, 0.2, layer=(39,)),
        'hat': sf.drum(42, 0.09),
        'crash': sf.drum(49, 0.58, fade=0.25),
    }
    kit['swish'] = music.Sample(list(reversed(kit['crash'].data[:3900])))
    gain = dict(swish=0.47, lead=0.52, bass=0.65, power=0.56, keys=0.56, chime=0.57,
                bell=0.43, kick=0.98, snare=0.53, hat=0.23, crash=0.37)
    env = {k: (255, 0, 255, 211) for k in kit}
    env.update(lead=(255, 0, 245, 163), bell=(255, 0, 255, 238))
    for part, frames in zip(score(), (INTRO, OUTRO)):
        n = frames * 16000 // 30
        mix = music.render_ds(part.ds, kit, n * music.DS_RATE // 16000 + 2, BPM, env, gain, 41)
        # 16 kHz signed stereo with a little headroom and quiet cuts.
        audio = bytearray()
        for i in range(n):
            pos = i * music.DS_RATE / 16000
            k, f = int(pos), pos % 1
            fade = min(1, i / 55, (n - 1 - i) / 4200)
            for channel in mix:
                v = channel[k] * (1 - f) + channel[k + 1] * f
                audio.append(round(114 * fade * math.tanh(v * 1.45)) & 255)
        sys.stdout.buffer.write(audio)


def artwork(out):
    import qrcode
    import steam_art as art
    from PIL import Image

    # Store the original pixels as short palette rows. The renderer can
    # sweep a reflection across the letters without re-drawing the font.
    palette = []

    def sprite(name, im):
        im = im.crop(im.getbbox())
        out.write(f'static const char {name}[][{im.width + 1}] = {{\n')
        for y in range(im.height):
            line = ''
            for x in range(im.width):
                *rgb, alpha = im.getpixel((x, y))
                if alpha and rgb not in palette:
                    palette.append(rgb)
                line += chr(65 + palette.index(rgb)) if alpha else ' '
            out.write(f'\t"{line}",\n')
        out.write('};\n\n')

    for name, scale in [('stamp', 0.32), ('loop', 1.75)]:
        mask = art.infinity_mask(scale)
        w, h = art.size(mask)
        im = Image.new('RGBA', (w + 4, h + 4))
        art.stamp(im, mask, 2, 2, art.INF_FILL, art.RINGS[:1] if name == 'stamp' else art.RINGS)
        sprite('clip_' + name, im)
    for word in ('CYBERWORLD', 'ENDLESS'):
        mask = art.text_mask(word)
        w, h = art.size(mask)
        im = Image.new('RGBA', (w + 4, h + 4))
        # Lift the type's dark green edges for 4:2:0 at phone size.
        fill = [art.GREEN, art.GREEN_HI, *art.TEXT_FILL[2:-2], art.GREEN_HI, art.GREEN]
        art.stamp(im, mask, 2, 2, fill, art.RINGS)
        sprite('clip_' + word.lower(), im)
    out.write('static const uint32_t clip_palette[] = {\n')
    for r, g, b in palette:
        out.write(f'\t0x{b:02x}{g:02x}{r:02x},\n')
    out.write('};\n\n')
    qr = qrcode.QRCode(border=4)
    qr.add_data(DOWNLOAD, optimize=0)
    rows = qr.get_matrix()
    assert len(rows) == 45
    out.write('static const char clip_qr[][46] = {\n')
    for row in rows:
        out.write('\t"' + ''.join('#' if v else '.' for v in row) + '",\n')
    out.write('};\n\n')


def generate():
    data = subprocess.check_output(['docker', 'run', '--rm', '-u', in_docker.user(),
                                    '-v', f'{ROOT}/tools:/tools:ro', music.MUSIC_IMAGE,
                                    'python3', '/tools/clip_brand.py', '--render'])
    cut = INTRO * 32000 // 30
    assert len(data) == cut + OUTRO * 32000 // 30
    with (ROOT / 'src/emu/clip_brand.h').open('w') as out:
        out.write('/* Original art and FluidR3 GM mix, written by tools/clip_brand.py. */\n')
        out.write('#ifndef CW_CLIP_BRAND_H\n#define CW_CLIP_BRAND_H\n#include <stdint.h>\n\n')
        artwork(out)
        for name, part in [('opening', data[:cut]), ('closing', data[cut:])]:
            out.write(f'static const int8_t clip_{name}[] = {{\n')
            part += bytes(2)  # one silent stereo sample for interpolation at the end
            for i in range(0, len(part), 32):
                out.write('\t' + ','.join(map(str, memoryview(part)[i:i+32].cast('b'))) + ',\n')
            out.write('};\n\n')
        out.write('#endif\n')


if __name__ == '__main__':
    if '--render' in sys.argv:
        render()
    else:
        generate()
