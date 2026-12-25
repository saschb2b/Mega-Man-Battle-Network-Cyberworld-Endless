#!/usr/bin/env python3
"""A cinematic trailer held against its rules (../cinematic.md) without ears:
the arc of its sound shot by shot, and the cut's own numbers.

    python3 .claude/skills/trailer/scripts/arc_check.py VERSION [--sound WAV] [--parts DIR]

VERSION's cut is tools/trailers/vX_Y_Z_shots.py and its sound WORK/music.wav
(.build/trailer-VERSION/) or the WAV given. For every shot: when it comes and
how long it stands, how loud the sound is over it as an ear weighs it (LUFS),
its peak, what share of it lies under 150 hertz, how many times a second
something begins, and how far the sound dips right before the cut. With
--parts (trailer_orchestra.py's) how loud each part is under every shot, so
one nobody can hear or one that covers the others shows by its number.

It fails (exit 1) a cut that breaks a rule that can be counted: longer than
its limit, a shot that stands too long without a word, too many words, a chat
box cut off half typed or gone before it can be read, an opening as loud as
the title's hit or with nothing quiet after it, a loudest moment that is not
the title's, or no silence anywhere. Run in docker/Dockerfile.cinema's image,
which has numpy; the script goes there by itself."""
import argparse
import importlib
import math
import os
import subprocess
import sys
import wave

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..'))
sys.path[:0] = [ROOT, os.path.join(ROOT, 'tools')]

LONGEST = 84.0          # seconds the whole may take, the maker's note in it
STANDS = 5.0            # seconds one shot may
NOTE = 6.4              # ... and the maker's note does, the shot named `coffee`: its code is scanned
WORDS = 4               # in a corner's label
LABELS = 14


def decibels(x):
    return 20 * math.log10(x + 1e-9)


def heard(path):
    import numpy as np
    with wave.open(path) as w:
        rate, ch = w.getframerate(), w.getnchannels()
        x = np.frombuffer(w.readframes(w.getnframes()), '<i2').reshape(-1, ch).astype(np.float32) / 32768
    return x, rate


def loudness(x):
    import numpy as np
    return decibels(float(np.sqrt((x ** 2).mean()))) if len(x) else -180.0


def weighed(x, rate):
    """x as an ear (and a player that evens videos out) weighs it: ITU-R
    BS.1770's K curve, the lows let down and the highs up a little."""
    import numpy as np
    n = 1 << (len(x) - 1).bit_length()
    f = np.fft.rfftfreq(n, 1 / rate)
    low = f ** 2 / (f ** 2 + 38.1 ** 2)
    high = np.sqrt((1 + (f / 1190) ** 4 * 10 ** (4 / 10)) / (1 + (f / 1190) ** 4)) * 10 ** (-0.691 / 20)
    return np.fft.irfft(np.fft.rfft(x, n, axis=0) * (low * high)[:, None], n, axis=0)[:len(x)].astype(np.float32) * 2 ** 0.5


def low_share(x, rate, under=150.0):
    """The share of the energy under `under` hertz, %."""
    import numpy as np
    if len(x) < 256:
        return 0.0
    p = np.abs(np.fft.rfft(x.mean(axis=1) * np.hanning(len(x)))) ** 2
    f = np.fft.rfftfreq(len(x), 1 / rate)
    return 100 * float(p[f < under].sum() / (p.sum() + 1e-12))


def onsets(x, rate):
    """The seconds something begins at: the spectrum's sudden growth over
    its own running middle."""
    import numpy as np
    hop, size = rate // 100, 2048
    y = x.mean(axis=1)
    n = max(0, (len(y) - size) // hop)
    window = np.hanning(size)
    spec = np.stack([np.log1p(60 * np.abs(np.fft.rfft(y[i * hop:i * hop + size] * window))) for i in range(n)]) if n else np.zeros((1, 2))
    flux = np.maximum(0, np.diff(spec, axis=0)).sum(axis=1)
    out = []
    for i in range(3, len(flux) - 3):
        near = flux[max(0, i - 40):i + 40]
        if flux[i] == flux[i - 3:i + 4].max() and flux[i] > np.median(near) + 1.2 * near.std() and flux[i] > 18:
            if not out or i / 100 + 0.02 - out[-1] > 0.07:
                out.append(i / 100 + 0.02)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('version')
    ap.add_argument('--sound')
    ap.add_argument('--parts')
    args = ap.parse_args()
    version, sound, parts = args.version, args.sound, args.parts
    try:
        import numpy as np
    except ImportError:
        import in_docker
        cmd = ['docker', 'run', '--rm', '--name', f'cw-cinema-arc-{os.getpid()}', '-u', in_docker.user(), '-v', f'{ROOT}:/src', '-w', '/src',
               '-e', 'PYTHONDONTWRITEBYTECODE=1', '-e', 'OPENBLAS_NUM_THREADS=2', 'cyberworld-cinema', 'python3', os.path.relpath(__file__, ROOT), version]
        for name, path in (('--sound', sound), ('--parts', parts)):
            cmd += [name, os.path.relpath(os.path.abspath(path), ROOT)] if path else []
        raise SystemExit(subprocess.call(cmd))
    cut = importlib.import_module('trailers.v' + version.replace('.', '_') + '_shots')
    from trailers.cinema_shots import FPS, unread
    x, rate = heard(sound or os.path.join(ROOT, '.build', f'trailer-{version}', 'music.wav'))
    begins, ear = onsets(x, rate), weighed(x, rate)
    stems = {f[:-4]: heard(os.path.join(parts, f))[0] for f in sorted(os.listdir(parts)) if f.endswith('.wav')} if parts else {}
    print(f'{"shot":12s} {"at":>6s} {"long":>5s} {"LUFS":>6s} {"peak":>6s} {"low%":>5s} {"on/s":>5s} {"dip":>5s}')
    loud, wrong = {}, []
    for shot in cut.SHOTS:
        at = cut.AT[shot.name] / FPS
        a, b = int(at * rate), int((at + shot.frames / FPS) * rate)
        seg = x[a:b]
        before = [loudness(ear[max(0, a + int(o * rate)):max(1, a + int((o + 0.12) * rate))]) for o in (-0.24, -0.12)]
        loud[shot.name] = loudness(ear[a:b])
        now = sum(1 for t in begins if at <= t < at + shot.frames / FPS) / (shot.frames / FPS)
        print(f'{shot.name:12s} {at:6.2f} {shot.frames / FPS:5.2f} {loud[shot.name]:6.1f} {decibels(float(np.abs(seg).max())):6.1f} '
              f'{low_share(seg, rate):5.0f} {now:5.1f} {min(before) - loudness(ear[a:a + int(0.2 * rate)]):5.1f}')
        if shot.frames / FPS > (NOTE if shot.name == 'coffee' else STANDS):
            wrong.append(f'{shot.name} stands {shot.frames / FPS:.1f} s')
        if len(shot.label.split()) > WORDS:
            wrong.append(f'{shot.name}: {shot.label!r} is more than {WORDS} words')
    wrong += unread(cut.SHOTS)
    whole = cut.FRAMES / FPS
    if stems:
        print('\n' + ' ' * 10 + ' '.join(f'{s.name[:4]:>4s}' for s in cut.SHOTS))
    for n, stem in stems.items():
        row = [loudness(stem[int(cut.AT[s.name] / FPS * rate):int((cut.AT[s.name] + s.frames) / FPS * rate)]) for s in cut.SHOTS]
        print(f'{n:10s}' + ' '.join(f'{v:4.0f}' if v > -65 else '   .' for v in row))
    print('\nby 3 s: ' + ' '.join(f'{loudness(ear[int(t * rate):int((t + 3) * rate)]):.1f}' for t in range(0, int(whole), 3)))
    print(f'{whole:.1f} s, {len(cut.SHOTS)} shots, {sum(1 for s in cut.SHOTS if s.label)} labels, sound {len(x) / rate:.1f} s, peak {decibels(float(np.abs(x).max())):.1f} dB')
    step = rate // 10
    tenth = [loudness(ear[i:i + step]) for i in range(0, len(x) - step, step)]
    at = max(range(len(tenth)), key=tenth.__getitem__) / 10
    title = cut.AT['title'] / FPS
    print(f'loudest tenth of a second {max(tenth):.1f} dB at {at:.1f} s, the title at {title:.1f}')
    if whole > LONGEST:
        wrong.append(f'{whole:.1f} s long')
    if sum(1 for s in cut.SHOTS if s.label) > LABELS:
        wrong.append('too many labels')
    first = cut.SHOTS[0].frames / FPS
    if max(tenth[:int(10 * first)]) > max(tenth) - 2:
        wrong.append('the opening is as loud as the title')
    if min(loud[s.name] for s in cut.SHOTS[:3]) > max(tenth) - 14:
        wrong.append('nothing quiet at the beginning')
    if not title - 0.2 <= at <= title + 1.0:
        wrong.append('the loudest moment is not the title\'s')
    if min(tenth[int(3 * 10):int(title * 10)]) > max(tenth) - 28:
        wrong.append('no silence on the way')
    for w in wrong:
        print('WRONG:', w)
    raise SystemExit(1 if wrong else 0)


if __name__ == '__main__':
    main()
