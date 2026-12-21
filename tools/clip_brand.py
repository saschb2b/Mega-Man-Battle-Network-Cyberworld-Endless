#!/usr/bin/env python3
"""Build the battle movies' two trailer cues and title artwork.

python3 tools/clip_brand.py (Pillow, qrcode 8.2 and the trailers' music
image). Only the finished mix and graphics travel with the game.
"""
import io
import struct
from pathlib import Path
import subprocess
import sys
import types
import wave

import in_docker
import trailer_music as music
from trailers import house_music as band
from trailers import v0_29_0_music as follow

ROOT = Path(music.ROOT)
DOWNLOAD = 'https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/download/'
RATE = 32000
INTRO, OUTRO = 66, 48


def cue(closing):
    """Follow Me at its original 150 BPM, two ticks per video frame.
    Keep the house mix, including the squares doubling the sampled parts,
    the highs held back since 0.25.0 and the band's stereo placement.
    """
    assert follow.BPM == 150
    source = follow.arrangement()
    at = band.first(follow.FORM, 'stinger' if closing else 'title') * music.BAR
    # The pickup into the title lands the full band on the reveal.
    start = at if closing else at - 2*16
    end = at + music.BAR

    def passage(events):
        return [(t-start, min(n, end-t), *note) for t, n, *note in events if start <= t < end]

    s = music.Score()
    s.ds = passage(source.ds)
    s.psg = {ch: passage(events) for ch, events in source.psg.items()}
    if closing:
        # Keep the trailer's Fm9, falling bass, kick and softened crash.
        # Let the pond's celesta and steel pan answer the title hook on
        # the two words' landings in place of its long saw and guitar.
        s.psg['sq1'] = []
        s.ds = [(t, n, inst, note, round(vel*0.68), *rest)
                for t, n, inst, note, vel, *rest in s.ds if inst not in ('sflead', 'gtr')]
        s.hit('pad_m', 0, 0, 84, 'F3', 77)
        for t, n, pitch, pan in ((0, 18, 'Ab5', -0.25), (18, 6, 'F5', 0.15), (24, 38, 'F5', 0.28)):
            s.hit('glint', 0, t, n, pitch, 127, pan)
            s.hit('mallet', 0, t, n, pitch, 116, -pan)
            s.hit('pan', 0, t, n, pitch, 80, -pan)
    part = types.SimpleNamespace(**vars(follow))
    part.arrangement = lambda: s
    return part


def render():
    for closing, frames in ((False, INTRO), (True, OUTRO)):
        wav = io.BytesIO()
        music.render(wav, cue(closing), seconds=frames / 30, rate=RATE)
        wav.seek(0)
        with wave.open(wav) as track:
            assert track.getnchannels() == track.getsampwidth() == 2
            sys.stdout.buffer.write(track.readframes(track.getnframes()))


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
    cut = INTRO * RATE * 4 // 30
    assert len(data) == cut + OUTRO * RATE * 4 // 30
    emu = ROOT / 'src/emu'
    with (emu / 'clip_brand.h').open('w') as out:
        out.write('/* Original art, written by tools/clip_brand.py. */\n')
        out.write('#ifndef CW_CLIP_BRAND_H\n#define CW_CLIP_BRAND_H\n#include <stdint.h>\n\n')
        artwork(out)
        out.write('#endif\n')

    # Match the measured battle level (about -15 LUFS) at the cut.
    # Store the stereo mix at the exact movie rate, ready for either
    # the PCM writer or Android's AAC encoder.
    for name, part in [('opening', data[:cut]), ('closing', data[cut:])]:
        samples = [round(x*0.60) for x, in struct.iter_unpack('<h', part)]
        with (emu / f'clip_{name}.h').open('w') as out:
            out.write('/* Follow Me on FluidR3 GM, written by tools/clip_brand.py. */\n')
            guard = f'CW_CLIP_{name.upper()}_H'
            out.write(f'#ifndef {guard}\n#define {guard}\n#include <stdint.h>\n\n')
            out.write(f'static const int16_t clip_{name}[] = {{\n')
            for i in range(0, len(samples), 24):
                out.write('\t' + ','.join(map(str, samples[i:i+24])) + ',\n')
            out.write('};\n\n#endif\n')


if __name__ == '__main__':
    if '--render' in sys.argv:
        render()
    else:
        generate()
