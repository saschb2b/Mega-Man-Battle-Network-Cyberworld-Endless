"""check.py WHAT TICKS: a sound of Double Team DS as the cartridge's own sound
driver plays it (dshost, on the title screen) and as the engine's does (trace),
side by side. Run by tools/ds_verify.py in the dslab image: the cartridge at
/rom.nds, its files in /work. One line, and the first differences where there
are any; exits 1 with them.

WHAT: a song's number, played in place of the title's; "fx" and an effect's, in
place of the one START plays there; or one of SCENES, effects made up here that
sound together, for the rules of which gives way. TICKS: how much of a song; an
effect and a scene are played whole.

What must agree: every channel's volume, rate, pan and start in every tick
(191.95 a second), and every sample of the mix. Two things are the original's
own and depend on the moment a sound began at (docs/rom/ds-sound.md):

- it asks whether a wave still sounds some way into its tick, later where the
  DS's other processor has just spoken to it. A wave that ends in that tick can
  then count as over a tick early. Where the registers part there, the engine's
  player is given the original's answers and must agree from there on, and
  every answer unlike its own must be such an end;
- it tells the hardware of one channel after another, so that some of a tick's
  changes come a sample or two after others. For the mix the engine's player
  is told when each came."""
import pathlib
import struct
import subprocess
import sys

import numpy as np

CLOCK = 33513982                      # the DS's, and a tick of its sound driver in it
TICK = 64 * 2728
OPENING = 5                           # START is pressed first here, seconds, and the title's song begins
SDAT = 0xFBEC00                       # src/emu/bn5_ds.h, BN5_DS_SDAT
EFFECTS, PLAYERS = 41, 4              # ... BN5_DS_SFX_ARCHIVE, and the archive's list of its players
INSTRUMENTS, EACH = 0x141884, 127     # a song's instruments, those the game loads: program numbers, 0xFF their end
# the effects the title plays: when, seconds, the key that asks for it (dshost.cpp's), and the row it names. (The
# game stops one effect and begins the next in two orders, and a tick of the driver can fall between them: the old
# one is then gone a tick before the new one comes. At these moments none does)
MOMENTS = [(6.25, None, 0x28E), (8.05, 3, 0x067), *((9.6 + i / 4, 7, 0x066) for i in range(12))]
SKIP = '3@5'                          # START, to the title
OURS = (0x065, 0x067, 0x066)          # the same for the engine's player, which has no row past 418
SPARE = 0x0E0                         # an effect of a long sequence: the scenes' own are written over it
LONGEST = 1920                        # ticks of an effect that has no end


def held(program, key, velocity=127):
    """An effect of one note, nine seconds long. Its program: 1 a pulse, 7 noise, 260 a wave that loops"""
    return bytes([0x81, 0x80 | program >> 7, program & 127, key, velocity, 0x87, 0x04, 0xFF])


# name: how many the player is to take at once (11 on the cartridge); up to three effects, asked for in turn at
# MOMENTS, the last as often as there are any left: a sequence, its channels' priority, its own; how many are asked for
PULSE, NOISE, LOOP = 1, 7, 260
SCENES = {
    'the-next-takes-the-place': (1, [(held(NOISE, 50), 64, 64), (held(PULSE, 60), 64, 64)], 2),
    'a-lower-is-refused': (1, [(held(NOISE, 50), 64, 80), (held(PULSE, 60), 64, 64)], 2),
    'the-first-of-equals-goes': (2, [(held(NOISE, 40), 64, 64), (held(PULSE, 60), 64, 64), (held(PULSE, 67), 64, 64)], 3),
    'the-lowest-goes': (2, [(held(NOISE, 40), 64, 80), (held(PULSE, 60), 64, 64), (held(PULSE, 67), 64, 72)], 3),
    'eleven-at-once': (11, [(held(LOOP, 60), 64, 64), (held(LOOP, 64), 64, 64), (held(LOOP, 67, 40), 64, 64)], 14),
    'the-quietest-channel-goes': (11, [(held(NOISE, 40, 90), 64, 64), (held(NOISE, 50, 60), 64, 64), (held(NOISE, 60, 80), 64, 64)], 3),
    'no-channel-of-a-higher': (11, [(held(NOISE, 40, 90), 64, 64), (held(NOISE, 50, 60), 64, 64), (held(NOISE, 60, 80), 32, 64)], 3),
}

RECORD = np.dtype([('clock', '<u8'), ('mixed', '<u4'), ('value', '<u4'), ('addr', '<u2'), ('size', '<u2')])
ROW = np.dtype([('on', 'u1'), ('start', 'u1'), ('pan', 'u1'), ('sound', 'u1'), ('volume', '<u2'), ('timer', '<u2')])
RATE, LEVEL, SIDE = range(3)          # trace.c's MOMENTS


class Cartridge:
    """Its sound archive, and what is changed of it in memory"""

    def __init__(self):
        with open('/rom.nds', 'rb') as f:
            self.rom = f.read()
        self.info, self.fat = SDAT + self.u32(SDAT + 24), SDAT + self.u32(SDAT + 32) + 12
        self.effects = SDAT + self.u32(self.fat + 16 * EFFECTS)
        self.commands = self.effects + self.u32(self.effects + 24)
        self.lines = []

    def u32(self, at):
        return struct.unpack_from('<I', self.rom, at)[0]

    def entry(self, which, n):
        return self.info + self.u32(self.info + self.u32(self.info + 8 + 4 * which) + 4 + 4 * n)

    def put(self, at, data):
        self.lines.append(f'{at:x} {data.hex()}')

    def row(self, effect):
        return self.effects + 32 + 12 * effect

    def song(self, song):
        """The title's song made this one, its instruments with it, and every sound effect silent"""
        entry, listed = self.entry(0, song), INSTRUMENTS + EACH * song
        self.put(self.entry(0, 1), self.rom[entry:entry + 12])
        self.put(INSTRUMENTS + EACH, self.rom[listed:listed + EACH])
        for i in range(self.u32(self.effects + 28)):
            if self.u32(self.row(i)) != 0xFFFFFFFF:
                self.put(self.commands + self.u32(self.row(i)), b'\xff')

    def alone(self, rows):
        """The title's song silent, and of its effects those of these rows alone: {the title's: ours}"""
        title = struct.unpack_from('<H', self.rom, self.entry(0, 1))[0]
        self.put(SDAT + self.u32(self.fat + 16 * title) + 28, b'\xff')
        played = [struct.unpack_from('<I', row)[0] for row in rows.values()]
        for at in {self.u32(self.row(effect)) for _, _, effect in MOMENTS if effect not in rows} - set(played):
            self.put(self.commands + at, b'\xff')
        for effect, row in rows.items():
            self.put(self.row(effect), row)

    def effect(self, effect):
        at = self.row(effect)
        self.alone({MOMENTS[1][2]: self.rom[at:at + 12]})

    def scene(self, most, effects, _):
        self.put(self.entry(PLAYERS, 0), bytes([most]))
        at, rows = self.u32(self.row(SPARE)), {}
        for i, (sequence, channel, player) in enumerate(effects):
            self.put(self.commands + at, sequence)
            row = rows[MOMENTS[i][2]] = struct.pack('<IHBBBBH', at, 0, 100, channel, player, 0, 0)
            self.put(self.row(OURS[i]), row)
            at += len(sequence)
        self.alone(rows)


def start_of(tick):
    """The sample a tick of the engine's player begins at: 171 and 170 by turns"""
    return (341 * tick + 1) // 2


class Original:
    """What the cartridge's driver did from the first note past the `opening`, seconds, on"""

    def __init__(self, log, ticks, opening):
        log = log[log['clock'] > opening * CLOCK]
        writes = log[(log['size'] > 0) & (log['addr'] >= 0x400) & (log['addr'] < 0x500)]
        notes = writes[(writes['size'] == 1) & (writes['addr'] % 16 == 3) & (writes['value'] >= 0x80)]
        if not len(notes):
            sys.exit('the original never began it')
        begin = int(notes['clock'][0])
        tick = np.floor((writes['clock'].astype(np.int64) - begin) / TICK + 0.5).astype(int)
        kept = (tick >= 0) & (tick < ticks)
        self.ticks, self.tick, self.writes = ticks, tick[kept], writes[kept]
        self.first = int(notes['mixed'][0])     # the samples mixed before that note
        self.answers = answers(log[log['size'] == 0], begin, ticks)

    def registers(self):
        """Each channel's after each tick"""
        rows, now, i = np.zeros((self.ticks, 16), ROW), np.zeros(16, ROW), 0
        for tick in range(self.ticks):
            now['start'] = 0
            while i < len(self.tick) and self.tick[i] == tick:
                channel, register = now[self.writes['addr'][i] >> 4 & 15], self.writes['addr'][i] & 15
                value, size = int(self.writes['value'][i]), self.writes['size'][i]
                if register == 0:
                    channel['volume'] = channel['volume'] & 0x300 | value & 0x7F if size == 1 else value & 0x37F
                    if size == 4:
                        channel['pan'], channel['sound'], channel['on'] = value >> 16 & 127, value >> 24 & 127, value >> 31
                elif register == 2:
                    channel['pan'] = value & 127
                elif register == 3:
                    channel['on'], channel['sound'] = value >> 7, value & 127
                    channel['start'] |= value >> 7
                elif register == 8:
                    channel['timer'] = -value & 0xFFFF
                i += 1
            rows[tick] = now
        return rows

    def moments(self, first):
        """How many samples into the engine's ticks, from its `first` on, each channel was told of each. Where the first
        note came late in its tick others come before theirs: every tick is then taken to begin that much earlier"""
        channel, register, size, value = self.writes['addr'] >> 4 & 15, self.writes['addr'] & 15, self.writes['size'], self.writes['value']
        begins = (register == 3) & (value >= 0x80)
        silences = (register == 3) & (value < 0x80) | (register == 0) & (size == 4)
        begun = np.zeros((self.ticks, 16), bool)
        begun[self.tick[begins], channel[begins]] = True
        begun = begun[self.tick, channel]
        when = self.writes['mixed'].astype(int) - self.first - (start_of(first + self.tick) - start_of(first)) + 1
        early = max(0, -int(when.min()))
        self.first -= early
        when += early
        out = np.zeros((self.ticks, 16, 3), 'u1')
        for which, writes in ((LEVEL, silences), (RATE, ~begun & silences), (RATE, begins), (RATE, ~begun & (register == 8)),
                              (LEVEL, ~begun & (register == 0) & (size < 4)), (SIDE, ~begun & (register == 2))):
            at = np.nonzero(writes)[0][::-1]    # (the first of several counts)
            out[self.tick[at], channel[at], which] = np.clip(when[at], 0, 255)
        return out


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


def engine(name, what, ticks, *given):
    """Its registers from its first note on, that note's tick, and trace.c's word on the answers"""
    out = subprocess.run(['/work/trace', '/rom.nds', f'{name}.patch', what, str(ticks + 400), f'{name}.reg', f'{name}.mix', *given],
                         check=True, capture_output=True, text=True).stdout.split()
    rows = np.fromfile(f'{name}.reg', ROW).reshape(-1, 16)
    first = int(np.nonzero(rows['start'].any(1))[0][0])
    return rows[first:first + ticks], first, [int(n) for n in out]


def differences(theirs, ours):
    """[tick, channel, what, the original's, the engine's]: a channel's volume, rate and pan while it sounds,
    how it begins, and where it is silenced: a wave that ends by itself is not told"""
    n = min(len(theirs), len(ours))
    theirs, ours = theirs[:n], ours[:n]
    sounds, now = np.zeros((n, 16), bool), np.zeros(16, bool)
    for tick in range(n):
        now = (now | (theirs['start'][tick] > 0)) & ((ours['on'][tick] > 0) | (theirs['start'][tick] > 0))
        sounds[tick] = now
    out = []
    for what in ('start', 'volume', 'timer', 'pan', 'sound', 'on'):
        unlike = theirs[what] != ours[what]
        if what == 'sound':
            unlike &= theirs['start'] > 0
        elif what == 'on':
            unlike &= (ours['on'] > 0) | (theirs['sound'] >= 0x60)
        elif what != 'start':
            unlike &= sounds
        out += [(int(t), int(c), what, int(theirs[what][t, c]), int(ours[what][t, c])) for t, c in np.argwhere(unlike)]
    return sorted(out), int((theirs['start'] > 0).sum())


def mixes(name, first, theirs_first, ticks):
    """The samples of the two mixes that are not the same, and how many there are"""
    theirs = np.fromfile(f'{name}.ds', '<i2').reshape(-1, 2)[theirs_first - 1:]
    ours = np.fromfile(f'{name}.mix', '<i2').reshape(-1, 2)[start_of(first):start_of(first + ticks)]
    n = min(len(theirs), len(ours))
    return np.nonzero((theirs[:n] != ours[:n]).any(1))[0], n


def whole(name, what):
    """An effect's length in ticks, by the engine's player: a little past its last sound"""
    rows, _, _ = engine(name, what, LONGEST)
    return min(LONGEST, int(np.nonzero(rows['on'].any(1))[0][-1]) + 24)


def when(theirs, moments):
    """What the engine is to play for a scene: each effect in the tick the original began it in, or, where that is
    not heard, the one it was asked for in"""
    asked = [int((at - moments[0][0]) * CLOCK / TICK) for at, _, _ in moments]
    starts = np.nonzero((theirs['start'] > 0).any(1))[0]
    ticks = [next((int(t) for t in starts if abs(t - at) < 20), at) for at in asked]
    return 'fx' + ','.join(f'{OURS[min(i, 2)]}@{tick}' for i, tick in enumerate(ticks))


def main():
    what, ticks = sys.argv[1], int(sys.argv[2])
    cartridge, name, title, moments, opening = Cartridge(), what, what, MOMENTS[1:2], OPENING
    if what in SCENES:
        cartridge.scene(*SCENES[what])
        moments = MOMENTS[:SCENES[what][2]]
        ticks = int((moments[-1][0] + 1 - moments[0][0]) * CLOCK / TICK)
    elif what.startswith('fx'):
        cartridge.effect(int(what[2:]))
        title, what = f'effect 0x{int(what[2:]):03X}', what + '@0'
    else:
        cartridge.song(int(what))
        title = f'song 0x{int(what):02X}'
    with open(f'{name}.patch', 'w') as f:
        f.write('\n'.join(cartridge.lines) + '\n')
    if not what.isdigit():
        opening = moments[0][0] - 0.05
        ticks = ticks if name in SCENES else whole(name, what)
    # (a song begins at once, some seconds in; an effect when it is asked for)
    seconds = (16 if what.isdigit() else opening + 0.5) + ticks * TICK / CLOCK
    keys = ','.join([SKIP] + [f'{key}@{at - 0.05}' for at, key, _ in moments if key is not None])
    subprocess.run(['dshost', '/rom.nds', str(seconds), f'{name}.patch', f'{name}.log', f'{name}.ds', keys], check=True)
    original = Original(np.fromfile(f'{name}.log', RECORD), ticks, opening)
    theirs = original.registers()
    if name in SCENES:
        what = when(theirs, moments)
    ours, first, _ = engine(name, what, ticks)
    apart, notes = differences(theirs, ours)
    parted = apart[0][0] if apart else None
    original.moments(first).tofile(f'{name}.moments')
    original.answers.tofile(f'{name}.told')
    ours, _, (ends, other) = engine(name, what, ticks, f'{name}.moments', f'{name}.told')
    apart, notes = differences(theirs, ours)
    if other:
        apart.append(('its word on a wave that does not end there', other))
    how = 'the same' if parted is None else f'the same with the original\'s word on {ends} ends of a wave (first apart in tick {parted})'
    unlike, samples = mixes(name, first, original.first, ticks)
    if len(unlike):
        apart.append((f'{len(unlike)} samples unlike, the first', int(unlike[0])))
    print(f'{title}: {"FAIL" if apart else "PASS"}: {ticks} ticks, {notes} notes, {samples} samples, '
          f'{f"{len(apart)} differences" if apart else how}')
    for a in apart[:12]:
        print('   ', *a)
    for kind in () if apart else ('patch', 'log', 'ds', 'reg', 'mix', 'moments', 'told'):   # (a song's are 50 MB)
        pathlib.Path(f'{name}.{kind}').unlink(missing_ok=True)
    sys.exit(bool(apart))


main()
