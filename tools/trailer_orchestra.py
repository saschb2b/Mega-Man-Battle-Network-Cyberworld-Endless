#!/usr/bin/env python3
"""A cinematic trailer's music (.claude/skills/trailer/cinematic.md): a
piece of tools/trailers/ with an ORCHESTRA, its Score (trailer_music.py's)
played by FluidSynth with the FluidR3 GM soundfont at 48 kHz, each
instrument a part of its own, in a hall made here; the Game Boy's squares
beside them, and sounds made here from sines and noise for what the picture
does. trailer_music.py plays the same soundfont as a GBA would, 8-bit at
13379 Hz with 40 ms of echo: a piece that begins near silence and ends in
one low hit has neither the quiet nor the room there.

    python3 tools/trailer_music.py OUT.wav --piece sketch_x_a     (its render_any comes here)
    python3 tools/trailer_orchestra.py OUT.wav --piece NAME [--rate R] [--start S --seconds S] [--parts DIR]
        (in docker/Dockerfile.cinema's image, which has both; --parts keeps each part's WAV)

What a piece names, beside its BPM, BARS, TAIL and arrangement():

    ORCHESTRA = {'piano': dict(program=0, gain=-3, hall=0.35), ...}
        an instrument of the score (Score.hit's): its GM program (bank 128 a
        drum kit), its gain in dB, how much of it the hall gets (0-1), and
        where wanted `low` and `high` (all under or over so many hertz taken
        out), `loose` (milliseconds its notes stray from the grid), `uneven`
        (how far their velocity does), `pan` (-1 to 1)
    SWELLS = {'strings': [(tick, 0-127), ...]}       an instrument's expression, joined by straight lines
    SQUARES = {'sq1': dict(gain=-18, hall=0.4, duty=0.25, decay=0.6), ...}    the Score's own channels
    BAND, FADERS, SPEAKER       the trailers' own band beside it, played as a GBA plays it (trailer_band.py)
    HALL = dict(seconds=3.4, dark=0.35, before=0.02, level=0.8, shut=[(second, dB), ...])
        how long its sound takes to die, how dull it is, how much later it
        comes; `shut` lets it down where something ends at once
    LEVEL = [(second, dB), ...]                      the whole mix's level, joined by straight lines
    LOUD = 6.0                                       dB put into the limiter, whose ceiling is -1 dB
    AIR = (5000, 5.0)                                the whole's top: from about so many hertz up, so many dB more
    def sounds(o): return [(second, o.boom(6.0), -4.0, 0.2), ...]
        its own sounds: when, what (this module's makers), how loud its
        loudest 50 ms are, the hall's share
"""
import importlib
import math
import os
import random
import struct
import subprocess
import sys
import tempfile
import wave

import in_docker  # noqa: E402  (docker run's user: tools/in_docker.py)
import trailer_music as tm

try:
    import numpy as np
except ImportError:          # (the 3DS build's banner reads a piece with the standard library alone)
    np = None

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RATE = 48000
IMAGE = 'cyberworld-cinema'            # docker/Dockerfile.cinema
FONT = os.environ.get('CW_SOUNDFONT', '/usr/share/sounds/sf2/FluidR3_GM.sf2')
FINE = 20                              # MIDI ticks in one of the score's


# ---- the score as MIDI, an instrument a file ----

def _vlq(n):
    out = [n & 0x7F]
    while n > 0x7F:
        n >>= 7
        out.append(0x80 | n & 0x7F)
    return bytes(reversed(out))


def _between(points, t):
    """The value at `t` of points joined by straight lines, held outside them."""
    if t <= points[0][0]:
        return points[0][1]
    for (t0, v0), (t1, v1) in zip(points, points[1:]):
        if t < t1:
            return v0 + (v1 - v0) * (t - t0) / (t1 - t0)
    return points[-1][1]


def midi(notes, spec, swell, bpm, ticks):
    """An instrument's notes as a MIDI file of `ticks` of the score's: a
    channel for each place in the stereo picture, notes strayed by `loose`."""
    drums = spec.get('bank', 0) == 128
    rnd = random.Random(spec.get('seed', 1))
    pans = sorted({round((e[5] + spec.get('pan', 0.0)) * 8) for e in notes})
    channels = [c for c in range(16) if c != 9]
    of = {p: 9 if drums else channels[i % len(channels)] for i, p in enumerate(pans)}
    out = [(0, 0, bytes([0xFF, 0x51, 3]) + round(60e6 / bpm).to_bytes(3, 'big'))]
    for p, c in of.items():
        place = max(0, min(127, round(64 + p / 8 * 63)))
        out += [(0, 1, bytes([0xC0 | c, spec['program']])), (0, 2, bytes([0xB0 | c, 10, place])), (0, 2, bytes([0xB0 | c, 7, 127])),
                (0, 2, bytes([0xB0 | c, 101, 0])), (0, 2, bytes([0xB0 | c, 100, 0])), (0, 3, bytes([0xB0 | c, 6, 12]))]
        if swell:
            last = None
            for t in range(0, ticks, 3):
                v = max(0, min(127, round(_between(swell, t))))
                if v != last:
                    out.append((t * FINE, 2, bytes([0xB0 | c, 11, v])))
                last = v
    stray = spec.get('loose', 0) / 1000 * bpm * 24 / 60        # (in the score's ticks)
    for e in notes:
        t, n, _, k, vel, pan = e[:6]
        c = of[round((pan + spec.get('pan', 0.0)) * 8)]
        at = max(0, round((t + (rnd.gauss(0, stray / 2) if stray else 0)) * FINE))
        vel = max(1, min(127, round(vel + (rnd.uniform(-1, 1) * spec.get('uneven', 0)))))
        out += [(at, 5, bytes([0x90 | c, k, vel])), (at + max(1, round(n * FINE)), 4, bytes([0x80 | c, k, 0]))]
        for i in range(int(n) + 1) if len(e) > 6 else ():
            w = max(0, min(16383, round(8192 + tm.bent(e[6], i) / 12 * 8192)))
            out.append((at + i * FINE, 3, bytes([0xE0 | c, w & 127, w >> 7])))
    out.sort(key=lambda e: e[:2])
    body, last = bytearray(), 0
    for t, _, data in out + [(max(ticks * FINE, max(e[0] for e in out)), 9, b'\xff\x2f\x00')]:
        body += _vlq(t - last) + data
        last = t
    return b'MThd' + struct.pack('>IHHH', 6, 0, 1, 24 * FINE) + b'MTrk' + struct.pack('>I', len(body)) + bytes(body)


def played(data, n):
    """A MIDI file's sound, n samples of it, by FluidSynth: no reverb or
    chorus of its own."""
    with tempfile.TemporaryDirectory() as d:
        mid, wav = os.path.join(d, 'a.mid'), os.path.join(d, 'a.wav')
        with open(mid, 'wb') as f:
            f.write(data)
        subprocess.run(['fluidsynth', '-n', '-i', '-q', '-g', '0.5', '-r', str(RATE), '-R', '0', '-C', '0', '-o', 'synth.polyphony=1024',
                        '-T', 'raw', '-O', 'float', '-F', wav, FONT, mid], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        x = np.fromfile(wav, dtype='<f4').reshape(-1, 2)
    y = np.zeros((n, 2), np.float32)
    y[:min(n, len(x))] = x[:n]
    return y


# ---- filters, the hall, the limiter ----

def _spectrum(x, n):
    return np.fft.rfft(x, n, axis=0)


def band(x, low=0.0, high=0.0, soft=2.0):
    """x without what is under `low` hertz and over `high`, each side's
    slope 6 x `soft` dB an octave, no phase moved."""
    n = 1 << (len(x) + RATE // 4 - 1).bit_length()
    f = np.fft.rfftfreq(n, 1 / RATE)
    g = np.ones_like(f)
    if low:
        g *= 1 / np.sqrt(1 + (low / np.maximum(f, 1e-3)) ** (2 * soft))
    if high:
        g *= 1 / np.sqrt(1 + (f / high) ** (2 * soft))
    X = _spectrum(x, n)
    return np.fft.irfft(X * (g[:, None] if x.ndim == 2 else g), n, axis=0)[:len(x)].astype(np.float32)


def shelf(x, hertz, db):
    """x with everything well over `hertz` so many dB up, a slope of an octave or two between."""
    n = 1 << (len(x) + RATE // 4 - 1).bit_length()
    f = (np.fft.rfftfreq(n, 1 / RATE) / hertz) ** 4
    g = np.sqrt((1 + f * 10 ** (db / 10)) / (1 + f))
    return np.fft.irfft(_spectrum(x, n) * g[:, None], n, axis=0)[:len(x)].astype(np.float32)


def room(seconds, dark, before, seed=11):
    """A hall's answer to a click: a few early walls, then noise that dies
    away in `seconds` (60 dB), the high faster the darker it is, each side its own."""
    rnd = np.random.default_rng(seed)
    n = int((seconds * 1.15 + before) * RATE)
    out = np.zeros((n, 2), np.float32)
    t = np.arange(n) / RATE
    edges = [0, 180, 500, 1400, 3600, 8000, 16000]
    for i in range(6):
        long = seconds * (1.1, 1.05, 1.0, 1 - 0.5 * dark, 1 - 1.1 * dark, max(0.12, 1 - 1.9 * dark))[i]
        x = band(rnd.standard_normal((n, 2)), edges[i], edges[i + 1], 3.0)
        out += x * (10 ** (-3 * t / long))[:, None] * (0.8, 1.0, 1.0, 0.85, 0.6, 0.35)[i]
    out *= np.minimum(1, t / 0.035)[:, None]           # (the late sound gathers)
    for k in range(9):
        at = int((0.011 + 0.0085 * k * (1 + 0.13 * math.sin(k * 2.4))) * RATE)
        out[at, k % 2] += 2.6 * 0.82 ** k
        out[at + 37 + 11 * k, 1 - k % 2] += 1.7 * 0.82 ** k
    out = np.roll(out, int(before * RATE), axis=0)
    out[:int(before * RATE)] = 0
    f, h = np.fft.rfftfreq(n, 1 / RATE), np.abs(np.fft.rfft(out, axis=0)) ** 2
    return out / math.sqrt(float(h[(f > 250) & (f < 2500)].mean()))        # (as loud as what goes in, where the tunes are)


def loudest(x):
    """How loud a sound is where it is loudest, over 50 ms."""
    e = np.cumsum(np.concatenate([[0.0], (np.asarray(x, np.float64) ** 2).mean(axis=1)]))
    w = min(len(x), RATE // 20)
    return math.sqrt(float((e[w:] - e[:-w]).max()) / w) + 1e-12


def through(x, ir):
    n = 1 << (len(x) + len(ir) - 1).bit_length()
    return np.fft.irfft(_spectrum(x, n) * _spectrum(ir, n), n, axis=0)[:len(x)].astype(np.float32)


def limited(x, ceiling):
    """x held under `ceiling`: its gain let down 4 ms before a peak and back
    up over a quarter of a second."""
    hop = 48
    n = len(x) // hop + 1
    peak = np.zeros(n)
    a = np.abs(x).max(axis=1)
    pad = np.zeros(n * hop)
    pad[:len(a)] = a
    peak = pad.reshape(n, hop).max(axis=1)
    want = np.minimum(1.0, ceiling / np.maximum(peak, 1e-9))
    ahead = 4
    least = want.copy()
    for k in range(1, ahead + 1):
        least[:-k] = np.minimum(least[:-k], want[k:])
        least[k:] = np.minimum(least[k:], want[:-k])
    gain, g, up = np.empty(n), 1.0, 1 - math.exp(-hop / RATE / 0.25)
    for i in range(n):
        g = least[i] if least[i] < g else g + (least[i] - g) * up
        gain[i] = g
    kernel = np.ones(ahead) / ahead
    gain = np.minimum(np.convolve(np.pad(gain, ahead, 'edge'), kernel, 'same')[ahead:-ahead], least)
    at = np.interp(np.arange(len(x)), np.arange(n) * hop + hop / 2, gain)
    return np.clip(x * at[:, None], -ceiling, ceiling), gain


# ---- the Game Boy's channels, at the full rate ----

def squares(notes, spec, bpm, n):
    """The score's sq1 or sq2 (or its wave, `duty` 0: a triangle), each note
    built of its harmonics, so nothing folds back."""
    out = np.zeros((n, 2), np.float32)
    for t, length, k, vel, o in notes:
        f = tm.hz(k)
        a, dur = int(t * RATE * 60 / (bpm * 24)), length * 60 / (bpm * 24)
        m = min(n - a, int((dur + 0.06) * RATE))
        if m <= 0:
            continue
        s = np.arange(m) / RATE
        duty, x = o.get('duty', spec.get('duty', 0.25)), np.zeros(m)
        h = 1
        while h * f < min(9000, RATE / 2):
            w = math.sin(math.pi * h * duty) / h if duty else (0 if h % 2 == 0 else (-1) ** (h // 2) / h ** 2)
            x += w / (1 + (h * f / spec.get('soft', 5200)) ** 2) * np.cos(2 * math.pi * h * f * s)
            h += 1
        env = np.minimum(1, s / 0.004) * np.exp(-s / o.get('decay', spec.get('decay', 0.5)))
        env *= np.clip((dur + 0.05 - s) / 0.05, 0, 1)
        p = o.get('pan', spec.get('pan', 0.0))
        x = x * env * (vel / 127) ** 1.6
        out[a:a + m, 0] += x * math.cos((p + 1) * math.pi / 4)
        out[a:a + m, 1] += x * math.sin((p + 1) * math.pi / 4)
    return out


# ---- sounds made here, for what the picture does ----

def _time(seconds):
    return np.arange(int(seconds * RATE)) / RATE


def _noise(n, seed):
    return np.random.default_rng(seed).standard_normal(n)


def cut(x, seconds):
    """A sound broken off after so long."""
    x = x[:int(seconds * RATE)].copy()
    x[-960:] *= np.linspace(1, 0, min(960, len(x)))[-960:, None].astype(np.float32)
    return x


def wide(x, seed=5, spread=0.4):
    """One line made two: each side a little later in its own way."""
    a, b = int(0.0031 * RATE), int(0.0047 * RATE)
    left, right = x + spread * np.roll(x, a), x + spread * np.roll(x, b)
    return np.stack([left, right], 1).astype(np.float32)


def typing(seconds, seed=3, a_second=7.0, stops=((0.0, 0.0),)):
    """A keyboard under tired fingers: strokes in bursts, a click and the
    key's bottom, now and then the longer one of the space bar; quiet
    between `stops` (from, to)."""
    rnd, out, t = random.Random(seed), np.zeros((int((seconds + 0.2) * RATE), 2), np.float32), 0.05
    while t < seconds:
        if not any(a <= t < b for a, b in stops):
            space = rnd.random() < 0.14
            s = _time(0.09 if space else 0.05)
            click = band(_noise(len(s), rnd.randrange(1 << 30)), 1700 if not space else 900, 6500 if not space else 3000)
            x = click * np.exp(-s / (0.004 if not space else 0.007)) + 0.5 * np.sin(2 * math.pi * (240 if not space else 150) * s) * np.exp(-s / 0.012)
            x *= rnd.uniform(0.45, 1.0)
            a, p = int(t * RATE), rnd.uniform(-0.35, 0.05)
            out[a:a + len(s), 0] += (x * (1 - p) / 2)[:len(out) - a]
            out[a:a + len(s), 1] += (x * (1 + p) / 2)[:len(out) - a]
        t += rnd.expovariate(a_second) * 0.6 + 0.4 / a_second + (rnd.uniform(0.15, 0.45) if rnd.random() < 0.13 else 0)
    return out


def rumble(seconds, seed=21, rise=0.5):
    """The ground: noise under 70 hertz that grows for a `rise`th of it, and what stands on the shelves."""
    s = _time(seconds)
    low = np.stack([band(_noise(len(s), seed), 22, 74, 4.0), band(_noise(len(s), seed + 1), 22, 74, 4.0)], 1)
    rattle = band(_noise(len(s), seed + 2), 900, 3800) * (0.5 + 0.5 * np.sin(2 * math.pi * 23 * s)) ** 6
    env = np.minimum(1, (s / (seconds * rise + 1e-6)) ** 2) * np.clip((seconds - s) / (0.35 * seconds), 0, 1)
    low /= np.abs(low).max()
    return ((low + wide(rattle)[:, :] * 0.035) * env[:, None]).astype(np.float32)


def power_down(seconds=2.4, start=196.0, seed=31):
    """A city's hum let go: a chord of mains tones that falls away, darker as it falls."""
    s = _time(seconds)
    fall = np.exp(-(s / seconds) ** 2 * 3.2)
    x = np.zeros(len(s))
    for ratio, a in ((1, 1.0), (1.5, 0.5), (2.01, 0.4), (3.02, 0.22), (0.5, 0.8)):
        ph = np.cumsum(start * ratio * fall) / RATE * 2 * math.pi
        x += a * (np.sin(ph) + 0.35 * np.sin(2 * ph) + 0.18 * np.sin(3 * ph))
    env = np.minimum(1, s / 0.03) * np.clip((seconds - s) / seconds, 0, 1) ** 1.4
    return wide(x * env / 3, spread=0.5)


def breaker(seed=41, low=62.0):
    """A block of the city going out: a heavy switch, far away."""
    s = _time(0.7)
    x = np.sin(2 * math.pi * low * s * (1 + 0.5 * np.exp(-s / 0.012))) * np.exp(-s / 0.11)
    x += 0.35 * band(_noise(len(s), seed), 300, 2400) * np.exp(-s / 0.018)
    return wide(x, spread=0.3)


def _tone(f, s, duty=0.25, top=12000):
    """A square of `duty` at f hertz over the seconds s, built of its harmonics."""
    return sum(math.sin(math.pi * h * duty) / h * np.cos(2 * math.pi * h * f * s) for h in range(1, 16) if h * f < top)


def phone(beeps, seconds, small=5200.0):
    """A PET rings: [(second, how long, key), ...], each a square and its
    fifth over it, out of a speaker that has nothing under 700 hertz."""
    out = np.zeros(int(seconds * RATE))
    for at, long, k in beeps:
        a, s = int(at * RATE), _time(long)
        x = (_tone(tm.hz(k), s) + 0.4 * _tone(tm.hz(k + 12), s, 0.5)) * np.minimum(1, np.minimum(s, s[::-1]) / 0.002)
        out[a:a + len(x)] += x[:max(0, len(out) - a)]
    return np.stack([np.tanh(1.8 * band(out, 700, small, 3.0))] * 2, 1).astype(np.float32)


def blips(times, k=77):
    """A chat box's letters, a short dry tick each, one a little higher now and then."""
    out = np.zeros((int((max(times) + 0.1) * RATE), 2), np.float32)
    for i, at in enumerate(times):
        a, s = int(at * RATE), _time(0.018)
        x = _tone(tm.hz(k + (0, 0, 2, 0, -2)[i % 5]), s, 0.5) * np.exp(-s / 0.006) * np.minimum(1, s / 0.0008)
        out[a:a + len(s)] += x[:, None].astype(np.float32)
    return out


def warp(seconds=0.5, low=400.0, high=3600.0, seed=43):
    """Somebody leaves the Net as a beam: a tone that shoots up in steps, and the air behind it."""
    s = _time(seconds)
    up = np.minimum(1, s / (seconds * 0.6))
    f = low * (high / low) ** (np.floor(up * 14) / 14)
    x = np.sign(np.sin(2 * math.pi * np.cumsum(f) / RATE)) * np.exp(-s / (seconds * 0.4))
    air = band(_noise(len(s), seed), 1200, 7000) * up * np.exp(-s / (seconds * 0.35))
    return wide(band(x, 300, 6000) * 0.5 + air / np.abs(air).max() * 0.6, spread=0.5)


def crickets(seconds, seed=45):
    """A summer night outside a window: two of them, far off, three short pulls each."""
    rnd, out = random.Random(seed), np.zeros((int(seconds * RATE), 2), np.float32)
    for f, every, side in ((4350.0, 0.62, 0.3), (4720.0, 0.83, 0.75)):
        t = rnd.uniform(0.0, 0.3)
        while t < seconds - 0.2:
            for pull in range(3):
                a, s = int((t + 0.036 * pull) * RATE), _time(0.024)
                x = np.sin(2 * math.pi * f * s) * np.sin(math.pi * s / 0.024) ** 2 * (0.6, 0.8, 1.0)[pull]
                out[a:a + len(s), 0] += (x * (1 - side))[:len(out) - a]
                out[a:a + len(s), 1] += (x * side)[:len(out) - a]
            t += every * rnd.uniform(0.94, 1.12)
    return out


def burst(seconds=0.9, low=58.0, seed=47):
    """Something blows up: a thump, the fire after it and its crackle."""
    s = _time(seconds)
    ph = 2 * math.pi * np.cumsum(low * (1 + 2.4 * np.exp(-s / 0.03))) / RATE
    fire = band(_noise(len(s), seed), 60, 1100) * np.exp(-s / (seconds * 0.3))
    crack = band(_noise(len(s), seed + 1), 1100, 5200) * np.exp(-s / (seconds * 0.12))
    x = np.sin(ph) * np.exp(-s / 0.16) + 0.9 * fire / np.abs(fire).max() + 0.4 * crack / np.abs(crack).max()
    return wide(np.tanh(1.7 * x) * np.clip((seconds - s) / 0.1, 0, 1), spread=0.35)


def flame(seconds, seed=49):
    """A jet of fire held on: a roar that flutters."""
    s = _time(seconds)
    flutter = 0.7 + 0.3 * np.sin(2 * math.pi * 17 * s + 2 * np.sin(2 * math.pi * 3.1 * s))
    x = band(_noise(len(s), seed), 180, 1500) + 0.5 * band(_noise(len(s), seed + 1), 1500, 4800)
    return wide(x * flutter * np.minimum(1, s / 0.03) * np.clip((seconds - s) / 0.08, 0, 1), spread=0.5)


def rush(seconds, low=300.0, high=5200.0, seed=51, up=True, peak=0.92):
    """Air past the ears: noise whose colour climbs (or sinks) to its peak and is let go."""
    s = _time(seconds)
    u = s / seconds if up else 1 - s / seconds
    out = np.zeros((len(s), 2), np.float32)
    steps = 14
    for i in range(steps):
        c = low * (high / low) ** (i / (steps - 1))
        w = np.exp(-((u * (steps - 1) - i) / 1.5) ** 2)
        x = np.stack([band(_noise(len(s), seed + 2 * i), c / 1.5, c * 1.5), band(_noise(len(s), seed + 2 * i + 1), c / 1.5, c * 1.5)], 1)
        out += (x / (np.abs(x).max() + 1e-9) * w[:, None]).astype(np.float32)
    env = np.where(s < seconds * peak, (s / (seconds * peak)) ** 2.2, np.clip((seconds - s) / (seconds * (1 - peak)), 0, 1))
    return out * env[:, None].astype(np.float32) * 0.6


def boom(seconds=7.0, low=36.7, seed=61):
    """The one hit: a low tone that sinks onto its note and stays, its
    octaves over it for a speaker too small for it, a skin, the air it moves."""
    s = _time(seconds)
    ph = 2 * math.pi * np.cumsum(low * (1 + 1.6 * np.exp(-s / 0.045))) / RATE
    x = np.sin(ph) + 0.8 * np.sin(2 * ph) * np.exp(-s / 1.2) + 0.45 * np.sin(3 * ph) * np.exp(-s / 0.7) + 0.4 * np.sin(4 * ph) * np.exp(-s / 0.5)
    x = np.tanh(1.5 * x) * np.exp(-s / (seconds * 0.33)) * np.clip((seconds - s) / 0.8, 0, 1)
    skin = band(_noise(len(s), seed), 60, 1400) * np.exp(-s / 0.09)
    air = np.stack([band(_noise(len(s), seed + 1), 120, 900), band(_noise(len(s), seed + 2), 120, 900)], 1) * (np.exp(-s / 1.1) * np.minimum(1, s / 0.02))[:, None]
    return (np.stack([x, x], 1) * 0.8 + wide(skin / np.abs(skin).max()) * 0.7 + air / np.abs(air).max() * 0.2).astype(np.float32)


def deep(seconds, k=26, seed=71, swells=0.32):
    """What is left after it: a low fifth that breathes `swells` times a second."""
    s = _time(seconds)
    out = np.zeros((len(s), 2))
    for i, (ratio, a) in enumerate(((1, 1.0), (1.003, 0.7), (1.498, 0.42), (2.004, 0.3), (0.5, 0.5))):
        f = tm.hz(k) * ratio
        for side in (0, 1):
            out[:, side] += a * np.sin(2 * math.pi * f * (1 + 0.0009 * side) * s + i * 1.3 + side)
    breath = 0.72 + 0.28 * np.sin(2 * math.pi * swells * s - 1.2)
    env = np.minimum(1, s / 1.2) * np.clip((seconds - s) / 2.0, 0, 1)
    return (out * (breath * env)[:, None] / 2.4).astype(np.float32)


def air(seconds, seed=81, low=250.0, high=1500.0):
    """A place's own quiet: soft noise, slow in its colour."""
    s = _time(seconds)
    x = np.stack([band(_noise(len(s), seed), low, high), band(_noise(len(s), seed + 1), low, high)], 1)
    move = 0.7 + 0.3 * np.sin(2 * math.pi * 0.13 * s + 1)
    env = np.minimum(1, s / 0.6) * np.clip((seconds - s) / 0.8, 0, 1)
    return (x / np.abs(x).max() * (move * env)[:, None]).astype(np.float32)


def pulse(seconds=0.5, k=74, soft=0.09):
    """The line's own sound: one soft tone, a heartbeat on a wire."""
    s = _time(seconds)
    f = tm.hz(k)
    x = (np.sin(2 * math.pi * f * s) + 0.25 * np.sin(4 * math.pi * f * s)) * np.exp(-s / soft) * np.minimum(1, s / 0.004)
    return wide(x, spread=0.2)


# ---- the whole ----

def shaped(x, points, scale=1.0):
    """x at the levels of `points`, (second or what `scale` makes one of, dB), joined by straight lines."""
    if not points:
        return x
    t = np.arange(len(x)) / RATE
    return x * (10 ** (np.interp(t, [p[0] * scale for p in points], [p[1] for p in points]) / 20))[:, None].astype(np.float32)


def mixed(piece, n, parts=None):
    """The piece's parts and sounds in their hall, n samples."""
    score, bpm = piece.arrangement(), piece.BPM
    ticks = math.ceil(n / RATE * bpm * 24 / 60)
    dry, wet = np.zeros((n, 2), np.float32), np.zeros((n, 2), np.float32)
    house = getattr(piece, 'BAND', None)

    def add(name, x, gain, hall):
        x = x * 10 ** (gain / 20)
        if parts:
            write(os.path.join(parts, name + '.wav'), np.clip(x, -1, 1), RATE)
        nonlocal dry, wet
        dry += x
        if hall:
            wet += x * hall

    plays = set()
    if house:
        import trailer_band
        plays = trailer_band.names(house)
        for name, x in trailer_band.played(score, house, bpm, n).items():
            spec = house['parts'][name]
            x = shaped(x, getattr(piece, 'FADERS', {}).get(name), 60 / (bpm * 24))
            x = trailer_band.through_speaker(x, getattr(piece, 'SPEAKER', None), bpm, band)
            add('band-' + name, x, spec.get('gain', 0.0) + house.get('level', 0.0), spec.get('hall', 0.1))
    unknown = {e[2] for e in score.ds} - set(piece.ORCHESTRA) - plays
    if unknown:
        raise SystemExit(f'no ORCHESTRA entry for {", ".join(sorted(unknown))}')
    for name, spec in piece.ORCHESTRA.items():
        notes = [e for e in score.ds if e[2] == name and e[0] < ticks]
        if not notes:
            continue
        x = played(midi(notes, spec, getattr(piece, 'SWELLS', {}).get(name), bpm, ticks), n)
        if spec.get('low') or spec.get('high'):
            x = band(x, spec.get('low', 0), spec.get('high', 0))
        add(name, x, spec.get('gain', 0.0), spec.get('hall', 0.3))
    for ch, spec in getattr(piece, 'SQUARES', {}).items():
        if score.psg[ch] and ch not in plays:
            add(ch, squares(score.psg[ch], spec, bpm, n), spec.get('gain', -18), spec.get('hall', 0.4))
    for i, (at, x, gain, hall) in enumerate(piece.sounds(sys.modules[__name__]) if hasattr(piece, 'sounds') else ()):
        a = int(at * RATE)
        y = np.zeros((n, 2), np.float32)
        y[max(0, a):a + len(x)] = x[max(0, -a):max(0, n - a)] / loudest(x)
        add(f'sound-{i:02d}', y, gain, hall)
    h = getattr(piece, 'HALL', dict(seconds=3.0, dark=0.35, before=0.02))
    wet = through(band(wet, 90, 9000), room(h['seconds'], h['dark'], h['before'])) * h.get('level', 0.8)
    x = shaped(dry + shaped(wet, h.get('shut')), getattr(piece, 'LEVEL', None))
    if getattr(piece, 'AIR', None):
        x = shelf(x, *piece.AIR)
    return band(x, 24, 0)


def write(path, x, rate):
    y = np.clip(np.round(x * 32767), -32768, 32767).astype('<i2')
    with wave.open(path, 'wb') as w:
        w.setnchannels(2)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(y.tobytes())


def render(path, piece, seconds=None, rate=RATE, start=0.0, parts=None):
    """The piece into the WAV at `path`; only `seconds` of it from `start`,
    faded out over its last half second, where given, resampled to `rate`."""
    whole = int((tm.seconds_at(piece.BARS * tm.BAR, piece.BPM) + piece.TAIL) * RATE)
    x = mixed(piece, whole, parts) * 10 ** (getattr(piece, 'LOUD', 0.0) / 20)
    x, gain = limited(x, 10 ** (-1 / 20))
    print(f'limiter: {20 * math.log10(gain.min()):.1f} dB at most, over 1 dB in {100 * float((gain < 0.891).mean()):.0f}% of it')
    if seconds:
        x = x[int(start * RATE):int((start + seconds) * RATE)].copy()
        fade = int(0.5 * RATE)
        x[-fade:] *= np.linspace(1, 0, fade)[:, None]
        x[:720] *= np.linspace(0, 1, 720)[:, None]
    if rate != RATE:
        t = np.arange(int(len(x) * rate / RATE)) * RATE / rate
        x = band(x, 0, 0.45 * rate, 6)
        x = np.stack([np.interp(t, np.arange(len(x)), x[:, c]) for c in (0, 1)], 1)
    write(path, x, rate)


def available():
    """Whether FluidSynth, numpy and the soundfont are here (the image's)."""
    from shutil import which
    return bool(np and which('fluidsynth') and os.path.exists(FONT))


def render_any(path, piece, seconds=None, rate=RATE, start=0.0, parts=None):
    """render(), here or in the image (built when missing); `path` inside the repository."""
    if available():
        return render(path, piece, seconds, rate, start, parts)
    if subprocess.call(['docker', 'image', 'inspect', IMAGE], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL):
        subprocess.check_call(['docker', 'build', '-t', IMAGE, '-f', os.path.join(ROOT, 'docker', 'Dockerfile.cinema'), os.path.join(ROOT, 'docker')])

    def inside(p):
        rel = os.path.relpath(os.path.abspath(p), ROOT)
        if rel.startswith('..'):
            raise SystemExit(f'{p}: outside the repository, which the image mounts')
        return '/src/' + rel
    cmd = ['docker', 'run', '--rm', '--name', f'cw-cinema-music-{os.getpid()}', '-u', in_docker.user(), '-v', f'{ROOT}:/src', '-w', '/src/tools',
           '-e', 'PYTHONDONTWRITEBYTECODE=1', '-e', 'OPENBLAS_NUM_THREADS=2', IMAGE, 'python3', 'trailer_orchestra.py', inside(path),
           '--piece', piece.__name__.split('.')[-1], '--rate', str(rate), '--start', repr(start)]
    subprocess.check_call(cmd + (['--seconds', repr(seconds)] if seconds else []) + (['--parts', inside(parts)] if parts else []))


if __name__ == '__main__':
    import trailer_orchestra as here   # (the pieces' sounds() get this module by its name)
    args = sys.argv[1:]
    seconds, rate = tm.option(args, '--seconds', float, None), tm.option(args, '--rate', int, RATE)
    start, name, parts = tm.option(args, '--start', float, 0.0), tm.option(args, '--piece', str, None), tm.option(args, '--parts', str, None)
    here.render_any(args[0], importlib.import_module('trailers.' + name), seconds, rate, start, parts)
