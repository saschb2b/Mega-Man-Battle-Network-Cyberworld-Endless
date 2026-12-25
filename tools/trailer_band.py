"""The trailers' own band in a cinematic piece: trailer_music.py's Game Boy
channels and Direct Sound samples, note for note and envelope for envelope,
each part by itself at 48 kHz, so trailer_orchestra.py can set the band every
trailer since 0.17.0 is played by (tools/trailers/house_music.py) into a hall
beside an orchestra, let it out of a PET's little speaker, and mix it a part
at a time. numpy, where trailer_music.py is plain Python: seconds, not minutes.

What a piece names for it, beside what trailer_orchestra.py asks for:

    BAND = dict(instruments=house_music.instruments, env=..., gains=..., reverb=40, hardware=32768,
                channels={'sq1': 0.10, 'sq2': 0.14, 'wave': 0.12, 'noise': 0.10, 'fx': 0.05},
                parts={'drums': dict(plays=('kick', 'snare', 'noise', 'fx'), gain=0.0, hall=0.06), ...})
        the band's instruments and levels as the house has them; `parts` which
        of them (and of the Game Boy's channels) go together, how much louder
        in dB and how much of it the hall gets
    FADERS = {'drums': [(tick, dB), ...]}      a part's level, joined by straight lines
    SPEAKER = [(tick, 0-1), ...]               how much of the band comes through a PET's speaker

Two things of a Game Boy Advance's are left out: the 8 bits the whole mix is
cut to (their hiss stands under a quiet scene) and the clipping at its top.
The samples keep their own 8 bits at 10512 hertz, the squares their edges on
the console's 32768 a second: that is how the band sounds."""
import math

import numpy as np

import trailer_music as tm

RATE = 48000


def _squares(notes, bpm, n, hardware):
    """sq1's or sq2's notes, their edges on the rate the console samples at (render_channel's `hardware`)."""
    out, phase = np.zeros((n, 2), np.float32), 0.0
    for at, long, key, _, o, levels in notes:
        pitch = [tm.gb_square(tm.hz(key) * 2 ** (cents(f, long, levels, o) / 1200)) / hardware for f in range(len(levels))]
        edges = np.array([tm.sample_at(at + f, bpm) for f in range(len(levels) + 1)])
        edges = np.minimum(edges, n)
        a, b = edges[0], edges[-1]
        if b <= a:
            continue
        h = (np.arange(a, b) * hardware) // RATE
        tick = np.repeat(np.arange(len(levels)), np.diff(edges))
        first = np.concatenate([[True], np.diff(h) > 0])
        step = np.where(first, np.array(pitch)[tick], 0.0)
        ph = (phase + np.cumsum(step)) % 1.0
        phase = float(ph[-1])
        v = np.where(ph < o.get('duty', 0.5), 1.0, -1.0) * (np.array(levels)[tick] / 15)
        _put(out, a, v, o.get('pan', 0.0))
    return out


def _wave(notes, bpm, n):
    out, phase = np.zeros((n, 2), np.float32), 0.0
    for at, long, key, _, o, levels in notes:
        inc = [tm.gb_wave(tm.hz(key) * 2 ** (cents(f, long, levels, o) / 1200)) / RATE for f in range(len(levels))]
        edges = np.minimum(np.array([tm.sample_at(at + f, bpm) for f in range(len(levels) + 1)]), n)
        a, b = edges[0], edges[-1]
        if b <= a:
            continue
        tick = np.repeat(np.arange(len(levels)), np.diff(edges))
        ph = (phase + np.cumsum(np.array(inc)[tick])) % 1.0
        phase = float(ph[-1])
        table = (np.array(o['wave']) - 7.5) / 7.5
        amp = np.array([1.0 if v >= 10 else 0.5 if v >= 6 else 0.25 if v >= 3 else 0.0 for v in levels])
        _put(out, a, table[(ph * 32).astype(int) % 32] * amp[tick], o.get('pan', 0.0))
    return out


_NOISE = np.array(tm.NOISE, np.float32)


def _noises(notes, bpm, n):
    out, phase = np.zeros((n, 2), np.float32), 0.0
    for at, _, _, _, o, levels in notes:
        if 'sweep' in o:
            a0, b0 = o['sweep']
            clock = [a0 * (b0 / a0) ** (f / max(1, len(levels) - 1)) for f in range(len(levels))]
        else:
            clock = [o['clock']] * len(levels)
        edges = np.minimum(np.array([tm.sample_at(at + f, bpm) for f in range(len(levels) + 1)]), n)
        a, b = edges[0], edges[-1]
        if b <= a:
            continue
        tick = np.repeat(np.arange(len(levels)), np.diff(edges))
        ph = phase + np.cumsum(np.array(clock)[tick] / RATE)
        phase = float(ph[-1])
        _put(out, a, _NOISE[ph.astype(np.int64) % 32767] * (np.array(levels)[tick] / 15), o.get('pan', 0.0))
    return out


def _put(out, at, v, pan):
    out[at:at + len(v), 0] += v * min(1, 1 - pan)
    out[at:at + len(v), 1] += v * min(1, 1 + pan)


def cents(f, long, levels, o):
    """How far a square's or the wave's note is from its key in its frame f (render_channel's)."""
    c, vib = 0.0, o.get('vib')
    if vib and f >= vib[1]:
        x = ((f - vib[1]) * 22 % 256) / 256
        c = vib[0] * (4 * x - 1 if x < 0.5 else 3 - 4 * x)
    if o.get('scoop') and f < 4:
        c -= 100 * o['scoop'] * (4 - f) / 4
    if o.get('drop'):
        c -= o['drop'] * f / max(1, len(levels) - 1)
    if o.get('bend'):
        c += 100 * tm.bent(o['bend'], f)
    return c


def channel(kind, notes, bpm, n, hardware):
    """One of the Game Boy's channels, a note cutting off the one before it."""
    notes = sorted(notes, key=lambda e: e[0])
    whole = []
    for i, (at, long, key, vel, o) in enumerate(notes):
        if o.get('ramp'):
            a, b = o['ramp']
            levels = [round(a + (b - a) * f / max(1, long - 1)) for f in range(long)]
        else:
            levels = tm.cgb_env(max(1, round(15 * vel / 127)), o['env'], long)
        if i + 1 < len(notes):
            levels = levels[:max(0, notes[i + 1][0] - at)]
        if levels:
            whole.append((at, long, key, vel, o, levels))
    return _noises(whole, bpm, n) if kind in ('noise', 'fx') else _wave(whole, bpm, n) if kind == 'wave' else _squares(whole, bpm, n, hardware)


def sampled(events, samples, env, gains, bpm, n):
    """Direct Sound notes at MP2K's rate (render_ds's: the nearest sample, the envelope a frame)."""
    out, frame = np.zeros((n, 2), np.float64), tm.DS_RATE / 60
    for at, long, inst, key, vel, pan, *bend in events:
        smp = samples[inst]
        a, d, sus, r = env[inst]
        base = tm.SAMPLE_RATE / tm.DS_RATE * (2 ** ((key - smp.base) / 12) if smp.base is not None else 1.0)
        start, off = round(tm.seconds_at(at, bpm) * tm.DS_RATE), round(tm.seconds_at(at + long, bpm) * tm.DS_RATE)
        lvl, phase, released, edges, levels, steps = min(255, a), 'a' if a < 255 else 'd' if d else 's', False, [start], [], []
        levels.append(lvl)
        steps.append(base)
        k = 0
        while edges[-1] < n:
            k += 1
            i = math.ceil(start + k * frame)
            edges.append(i)
            released = released or i >= off
            if released:
                lvl = lvl * r >> 8
                if lvl <= 0:
                    break
            elif phase == 'a':
                lvl = min(255, lvl + a)
                phase = 'a' if lvl < 255 else 'd' if d else 's'
            elif phase == 'd':
                lvl = max(sus, lvl * d >> 8)
                phase = 's' if lvl <= sus else 'd'
            elif d:
                lvl = min(lvl, sus)
            levels.append(lvl)
            steps.append(base * 2 ** (tm.bent(bend[0], (i - start) / tm.DS_RATE * bpm * 24 / 60) / 12) if bend else base)
            if smp.loop is None and (i - start) * base > 4 * len(smp.data):
                break
        edges = np.minimum(np.array(edges[:len(levels) + 1]), n)
        long_ = np.diff(edges)
        if not long_.sum():
            continue
        steps, levels = np.repeat(np.array(steps[:len(long_)]), long_), np.repeat(np.array(levels[:len(long_)]), long_)
        pos, data = np.concatenate([[0.0], np.cumsum(steps)[:-1]]), np.array(smp.data)
        if smp.loop is None:
            have = pos < len(data)
            pos, levels = pos[have], levels[have]
        else:
            turn = len(data) - smp.loop
            pos = np.where(pos >= len(data), smp.loop + (pos - smp.loop) % turn, pos)
        v = data[np.minimum(pos.astype(int), len(data) - 1)] * levels / 255 * gains[inst] * vel / 127
        out[start:start + len(v), 0] += v * min(1, 1 - pan)
        out[start:start + len(v), 1] += v * min(1, 1 + pan)
    return out


def echoed(x, reverb):
    """MP2K's echo: the mix of six and seven frames ago, both sides, fed back into both."""
    late, soon, much = 7 * 224, 6 * 224, reverb / 512
    for a in range(late, len(x), soon):
        b = min(len(x), a + soon)
        x[a:b] += ((x[a - late:b - late].sum(axis=1) + x[a - soon:b - soon].sum(axis=1)) * much)[:, None]
    return x


def raised(x, n):
    """The samples' mix at 48 kHz as the console holds each of its values, its steps rounded off at 9 kHz."""
    y = x[np.minimum((np.arange(n) * (tm.DS_RATE / RATE)).astype(np.int64), len(x) - 1)]
    size = 1 << (n + 4096 - 1).bit_length()
    k = 1 - math.exp(-2 * math.pi * 9000 / RATE)
    w = np.exp(-2j * math.pi * np.arange(size // 2 + 1) / size)
    return np.fft.irfft(np.fft.rfft(y, size, axis=0) * (k / (1 - (1 - k) * w))[:, None], size, axis=0)[:n].astype(np.float32)


def through_speaker(x, curve, bpm, band):
    """x as a PET's little speaker gives it, by as much as `curve` says: its middle alone, pushed a little."""
    if not curve:
        return x
    much = np.interp(np.arange(len(x)) / RATE * bpm * 24 / 60, [p[0] for p in curve], [p[1] for p in curve]).astype(np.float32)[:, None]
    if not much.any():
        return x
    small = np.tanh(2.2 * band(x.mean(axis=1), 620, 3300, 4.0)) / 1.5
    return x * (1 - much) + small[:, None].astype(np.float32) * much


def played(score, band, bpm, n):
    """{a part's name: its sound, n samples of it}, all of them on one scale: together the band as trailer_music.py mixes it."""
    samples, out = band['instruments'](), {}
    m = int(n * tm.DS_RATE / RATE) + 2
    raw = {}
    for name, part in band['parts'].items():
        events = [e for e in score.ds if e[2] in part['plays']]
        if events:
            raw[name] = echoed(sampled(events, samples, band['env'], band['gains'], bpm, m), band.get('reverb', 40))
    top = max(float(np.abs(sum(raw.values())).max()), 1e-9) if raw else 1.0
    for name, part in band['parts'].items():
        x = raised(raw[name] * (1.04 / top), n) if name in raw else np.zeros((n, 2), np.float32)
        for ch in ('sq1', 'sq2', 'wave', 'noise', 'fx'):
            if ch in part['plays'] and score.psg[ch]:
                x += channel(ch, score.psg[ch], bpm, n, band.get('hardware', 32768)) * band['channels'][ch]
        if x.any():
            out[name] = x
    return out


def names(band):
    """Every instrument the band has."""
    return {i for part in band['parts'].values() for i in part['plays']}
