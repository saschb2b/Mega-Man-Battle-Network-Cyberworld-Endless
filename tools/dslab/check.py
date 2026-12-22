"""check.py SONG TICKS: a song of Double Team DS as the cartridge's own sound
driver plays it (dshost, on the title screen in place of the title's song) and
as the engine's does (trace), side by side. Run by tools/ds_verify.py in the
dslab image: the cartridge at /rom.nds, its files in /work. One line, and the
first differences where there are any; exits 1 with them.

What must agree: every channel's volume, rate, pan and start in every tick
(191.95 a second), then the mix, by third-octave bands. One difference is the
original's own: it asks whether a wave still sounds some way into its tick,
later where the DS's other processor has just spoken to it, which depends on
the frame a song began in. A wave that ends in that tick can then count as
over a tick early (docs/rom/ds-sound.md). Where a song
parts there, the engine's player is given the original's answers and must
agree from there on, and every answer unlike its own must be such an end."""
import struct
import subprocess
import sys

import numpy as np

CLOCK = 33513982                      # the DS's, and a tick of its sound driver in it
TICK = 64 * 2728
RATE = CLOCK / 1024                   # what its sound unit mixes at
OPENING = 5 * CLOCK                   # START is pressed first here (dshost.cpp)
SDAT = 0xFBEC00                       # src/emu/bn5_ds.h, BN5_DS_SDAT
EFFECTS = 41                          # ... BN5_DS_SFX_ARCHIVE
INSTRUMENTS, EACH = 0x141884, 127     # a song's instruments, those the game loads: program numbers, 0xFF their end
WORST_BAND, LEAST_LIKE = 0.3, 0.998   # dB, and the correlation of the bands' levels over time

RECORD = np.dtype([('clock', '<u8'), ('mixed', '<u4'), ('value', '<u4'), ('addr', '<u2'), ('size', '<u2')])
ROW = np.dtype([('on', 'u1'), ('start', 'u1'), ('pan', 'u1'), ('spare', 'u1'), ('volume', '<u2'), ('timer', '<u2')])


def patch(song):
    """The title's song made this one, its instruments with it, and every sound effect silent"""
    with open('/rom.nds', 'rb') as f:
        rom = f.read()

    def u32(at):
        return struct.unpack_from('<I', rom, at)[0]

    info, fat = SDAT + u32(SDAT + 24), SDAT + u32(SDAT + 32) + 12

    def entry(n):
        return info + u32(info + u32(info + 8) + 4 + 4 * n)

    lines = [f'{entry(1):x} {rom[entry(song):entry(song) + 12].hex()}',
             f'{INSTRUMENTS + EACH:x} {rom[INSTRUMENTS + EACH * song:INSTRUMENTS + EACH * (song + 1)].hex()}']
    effects = SDAT + u32(fat + 16 * EFFECTS)
    data = effects + u32(effects + 24)
    for i in range(u32(effects + 28)):
        at = u32(effects + 32 + 12 * i)
        if at != 0xFFFFFFFF:
            lines.append(f'{data + at:x} ff')
    return '\n'.join(lines) + '\n'


def original(log, ticks):
    """The registers after each tick from the song's first note, what the driver was
    told of each channel in it, and the samples mixed before it"""
    log = log[log['clock'] > OPENING]
    writes = log[(log['size'] > 0) & (log['addr'] >= 0x400) & (log['addr'] < 0x500)]
    notes = writes[(writes['size'] == 1) & (writes['addr'] % 16 == 3) & (writes['value'] >= 0x80)]
    if not len(notes):
        sys.exit('the original never began the song')
    begin = int(notes['clock'][0])
    at = np.floor((writes['clock'].astype(np.int64) - begin) / TICK + 0.5).astype(int)
    rows, now = np.zeros((ticks, 16), ROW), np.zeros(16, ROW)
    writes, at = writes[at >= 0], at[at >= 0]
    i = 0
    for tick in range(ticks):
        now['start'] = 0
        while i < len(at) and at[i] == tick:
            channel, register = now[writes['addr'][i] >> 4 & 15], writes['addr'][i] & 15
            value, size = int(writes['value'][i]), writes['size'][i]
            if register == 0:
                channel['volume'] = channel['volume'] & 0x300 | value & 0x7F if size == 1 else value & 0x37F
                if size == 4:
                    channel['pan'], channel['on'] = value >> 16 & 127, value >> 31
            elif register == 2:
                channel['pan'] = value & 127
            elif register == 3:
                channel['on'] = value >> 7
                channel['start'] |= value >> 7
            elif register == 8:
                channel['timer'] = -value & 0xFFFF
            i += 1
        rows[tick] = now
    return rows, answers(log[log['size'] == 0], begin, ticks), int(notes['mixed'][0]) + 1


def answers(asked, begin, ticks):
    """A tick's questions end with one of each channel for the other processor, 0 to 15; the
    driver's own of its active channels stand before them, from the last channel down"""
    at = np.floor((asked['clock'].astype(np.int64) - begin) / TICK + 0.02).astype(int)
    first, last = (np.searchsorted(at, np.arange(ticks), side) for side in ('left', 'right'))
    told = np.full((ticks, 16), 2, 'u1')
    for tick in range(ticks):
        some = asked[first[tick]:last[tick]]
        if len(some) < 17 or (some['addr'][-16:] != np.arange(16)).any():
            continue
        above = 16
        for q in some[-17::-1]:
            if q['addr'] >= above:
                break
            above = q['addr']
            told[tick, above] = q['value']
    return told


def engine(song, ticks, given=None):
    out = subprocess.run(['/work/trace', '/rom.nds', str(song), str(ticks + 400), f'{song}.reg', f'{song}.mix', *([given] if given else [])],
                         check=True, capture_output=True, text=True).stdout.split()
    rows = np.fromfile(f'{song}.reg', ROW).reshape(-1, 16)
    first = int(np.nonzero(rows['start'].any(1))[0][0])
    return rows[first:first + ticks], first * 341 // 2 + first % 2, [int(n) for n in out]


def differences(theirs, ours):
    """[tick, channel, what, the original's, the engine's]: a channel's volume, rate and pan while it sounds"""
    n = min(len(theirs), len(ours))
    theirs, ours = theirs[:n], ours[:n]
    sounds, now = np.zeros((n, 16), bool), np.zeros(16, bool)
    for tick in range(n):
        now = (now | (theirs['start'][tick] > 0)) & ((ours['on'][tick] > 0) | (theirs['start'][tick] > 0))
        sounds[tick] = now
    out = []
    for what in ('start', 'volume', 'timer', 'pan'):
        unlike = theirs[what] != ours[what]
        out += [(int(t), int(c), what, int(theirs[what][t, c]), int(ours[what][t, c]))
                for t, c in np.argwhere(unlike if what == 'start' else unlike & sounds)]
    return sorted(out), int((theirs['start'] > 0).sum())


def bands(mix):
    """Third-octave bands' levels in dB, every 20 ms"""
    window, hop = np.hanning(2048), 640
    frames = np.lib.stride_tricks.sliding_window_view(mix.astype(float).mean(1), 2048)[::hop]
    power = np.abs(np.fft.rfft(frames * window, axis=1)) ** 2
    edges = 80 * 2 ** (np.arange(23) / 3) / RATE * 2048
    return np.array([power[:, int(np.ceil(lo)):int(np.ceil(hi))].sum(1) for lo, hi in zip(edges, edges[1:])]) + 1e-9


def mixes(theirs, ours):
    n = min(len(theirs), len(ours))
    a, b = bands(theirs[:n]), bands(ours[:n])
    whole = 10 * np.log10(a.sum(1))
    heard = whole > whole.max() - 50
    apart = 10 * np.log10(b.sum(1) / a.sum(1))[heard]
    a, b = 10 * np.log10(a), 10 * np.log10(b)
    loud = a > a.max() - 45
    return float(np.abs(apart).max()), float(np.corrcoef(a[loud], b[loud])[0, 1])


def main():
    song, ticks = int(sys.argv[1]), int(sys.argv[2])
    with open(f'{song}.patch', 'w') as f:
        f.write(patch(song))
    subprocess.run(['dshost', '/rom.nds', str(16 + ticks * TICK / CLOCK), f'{song}.patch', f'{song}.log', f'{song}.ds'], check=True)
    theirs, told, theirs_at = original(np.fromfile(f'{song}.log', RECORD), ticks)
    ours, ours_at, _ = engine(song, ticks)
    apart, notes = differences(theirs, ours)
    how = 'the same'
    if apart:
        told.tofile(f'{song}.told')
        first = apart[0]
        ours, ours_at, (ends, other) = engine(song, ticks, f'{song}.told')
        apart, notes = differences(theirs, ours)
        how = f'the same with the original\'s word on {ends} ends of a wave (first apart in tick {first[0]})'
        if other:
            apart.append(('its word on a wave that does not end there', other))
    mix = [np.fromfile(path, '<i2').reshape(-1, 2)[at:] for path, at in ((f'{song}.ds', theirs_at), (f'{song}.mix', ours_at))]
    band, like = mixes(*mix)
    good = not apart and band <= WORST_BAND and like >= LEAST_LIKE
    print(f'0x{song:02X}: {"PASS" if good else "FAIL"}: {ticks} ticks, {notes} notes, {how if not apart else f"{len(apart)} differences"}; '
          f'the mix within {band:.2f} dB in every band, r {like:.4f}')
    for a in apart[:12]:
        print('   ', *a)
    sys.exit(not good)


main()
