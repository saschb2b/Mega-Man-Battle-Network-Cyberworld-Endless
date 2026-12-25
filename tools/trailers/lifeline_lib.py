"""The band, the two tunes and the voices of 0.30.0's piece, "Lifeline"
(v0_30_0_music.py). The owner, of the first draft's orchestra: "we should
more lean into our previous music and arrange something new polished from
that" (25 December 2026). So:

- The band is the house's (house_music.py), 150 beats a minute in F minor,
  its highs held down as 0.25.0's are (sketch_route_lib.py), its notes played
  as a GBA plays them (trailer_band.py). An orchestra stands behind it and
  never before it.
- The tunes are two the owner has approved. FALLS is 0.17.0's, whose hook
  comes down from F to C: here Dad and Lan. RISES is 0.24.0's, whose hook
  climbs from the same F to the same C: here the friends. They were written
  over the same chords, so they can be played at once, and meet on the C.
- Three notes are somebody calling: F, A-flat, B-flat, in the band's own
  3+3+2. The C is the answer. A phone rings with the three, an unknown
  caller gets no further than them, and the title falls on the C.

A tick is a frame at 60 a second, a beat 24, a bar 96. What is written here
takes the piece's first tick, so a part lies where its picture is."""
from trailer_music import key
from trailers import house_music as H
from trailers import sketch_bust_lib as L
from trailers import sketch_route_lib as R
from trailers import v0_17_0_music as busting
from trailers.sketch_together_a import TUNE as RISES

BPM = H.BPM
SOUNDFONT = H.SOUNDFONT
FALLS = dict(hook=busting.HOOK, answer=busting.ANSWER, answer2=busting.ANSWER2, cadence=busting.CADENCE,
             climb=busting.CLIMB, climb2=busting.CLIMB2, pickup=busting.PICKUP)
CALL = ((0, 'F5'), (18, 'Ab5'), (36, 'Bb5'))       # (the C that answers them is the picture's to give)

# ---- who plays: the band, a part at a time (trailer_band.py) ----
BAND = dict(instruments=H.instruments, env=H.DS_ENV, gains=H.DS_GAIN, reverb=H.REVERB, hardware=H.HARDWARE, level=-3.0,
            channels={ch: gain for _, chans, gain in R.MIX for ch in chans},
            parts={
                'drums': dict(plays=('kick', 'snare', 'clap', 'tom_hi', 'tom_mid', 'tom_lo', 'hand', 'noise', 'fx'), hall=0.05),
                'guitar': dict(plays=('gtr', 'mute'), hall=0.08),
                'strings': dict(plays=('pad', 'pad_m', 'pad_M', 'pad_d', 'brass'), hall=0.22),
                'lead': dict(plays=('sq1', 'sflead', 'double', 'dlead'), hall=0.18),
                'backing': dict(plays=('sq2', 'mallet'), hall=0.12),
                'bass': dict(plays=('wave', 'sfbass'), hall=0.0),
            })
# ---- and behind it: GM program, gain in dB, how much of it the hall gets ----
ORCHESTRA = {
    'box': dict(program=10, gain=2.0, hall=0.55, loose=6, uneven=4, low=200),
    'celesta': dict(program=8, gain=-9.0, hall=0.6, loose=5, uneven=5, pan=0.15, low=200),
    'glock': dict(program=9, gain=-14.0, hall=0.65, loose=4, uneven=6, pan=0.25, low=400),
    'harp': dict(program=46, gain=-9.0, hall=0.45, loose=5, uneven=8, pan=0.1, low=80),
    'pizz': dict(program=45, gain=-7.0, hall=0.35, loose=6, uneven=8, pan=0.2, low=60),
    'warm': dict(program=89, gain=-5.0, hall=0.5, low=45),
    'violins': dict(program=48, gain=-10.0, hall=0.5, loose=14, uneven=5, pan=-0.25, low=300),
    'violas': dict(program=49, gain=-15.0, hall=0.5, loose=16, uneven=4, pan=0.15, low=160),
    'low': dict(program=48, gain=-8.0, hall=0.35, loose=12, uneven=4, pan=0.2, low=36),
    'trem': dict(program=44, gain=-5.0, hall=0.45, loose=20, uneven=6, low=90),
    'horns': dict(program=60, gain=-6.0, hall=0.55, loose=10, uneven=4, pan=-0.2, low=70),
    'section': dict(program=61, gain=-12.0, hall=0.4, loose=6, uneven=6, pan=0.1, low=70),
    'bones': dict(program=57, gain=-9.0, hall=0.45, loose=8, uneven=5, pan=0.2, low=45),
    'choir': dict(program=52, gain=-7.0, hall=0.7, loose=25, uneven=5, low=260),
    'taiko': dict(program=116, gain=-9.0, hall=0.35, loose=5, uneven=8, low=34),
    'timp': dict(program=47, gain=-9.0, hall=0.45, loose=4, uneven=5, low=36),
    'drums': dict(program=48, bank=128, gain=-11.0, hall=0.4, loose=4, uneven=7, low=40),
    'cymbals': dict(program=48, bank=128, gain=-3.0, hall=0.4, low=300),
}
HALL = dict(seconds=2.9, dark=0.34, before=0.02, level=0.8)

# ---- the band's chords for the orchestra: the low strings, the violas, and the choir and violins ----
CHORDS = {
    'Dbmaj7': ('Db2 Ab2', 'F3 Ab3 C4', 'F4 Ab4 C5'),
    'Eb6': ('Eb2 Bb2', 'G3 Bb3 C4', 'G4 Bb4 C5'),
    'Ebsus2': ('Eb2 Bb2', 'F3 Bb3 Eb4', 'F4 Bb4 Eb5'),
    'Bbm7': ('Bb1 F2', 'F3 Ab3 Db4', 'F4 Ab4 Db5'),
    'Abmaj7': ('Ab1 Eb2', 'G3 C4 Eb4', 'G4 C5 Eb5'),
    'Gm7b5': ('G1 G2', 'F3 Bb3 Db4', 'F4 Bb4 Db5'),
    'Bmaj7': ('B1 F#2', 'D#3 F#3 A#3', 'D#4 F#4 A#4'),
    'Csus2': ('C2 G2', 'D3 G3 C4', 'D4 G4 C5'),
    'C': ('C2 G2', 'E3 G3 C4', 'E4 G4 C5'),
    'Fm7': ('F1 C2', 'Ab3 C4 Eb4', 'Ab4 C5 Eb5'),
    'Fm9': ('F1 F2', 'Ab3 C4 F4', 'Ab4 C5 G5'),
    'Gbmaj7': ('Gb1 Db2', 'F3 Bb3 Db4', 'F4 Bb4 Db5'),
    'Ab': ('Ab1 Eb2', 'Eb3 C4 Eb4', 'Eb4 C5 Eb5'),
    'Db': ('Db2 Ab2', 'F3 Ab3 F4', 'F4 Ab4 F5'),
}
PLAIN = {'Dbmaj7': 'Db', 'Abmaj7': 'Ab'}     # (under a tune: the band's strings have the seventh and the tune the root, a semitone apart: nobody else has either)

# ---- what music_check.py holds the piece against ----
SAMPLED_PARTS = {'lead': ('sflead', 'box', 'horns'), 'backing': ('mallet',), 'bass': ('sfbass',)}
SAMPLED_LEADS = L.SAMPLED_LEADS
CHORD_SAMPLES = H.CHORD_SAMPLES


def k(name, up=0):
    return (key(name) if isinstance(name, str) else name) + up


def tune(s, inst, at, line, vel=92, up=0, stretch=1.0, pan=0.0, last=None):
    """A line of a tune from tick `at` on one of the orchestra's, `stretch` times as slow; its last note `last` ticks long."""
    for i, (t, n, name) in enumerate(line):
        long = last if last and i == len(line) - 1 else max(4, round(n * stretch))
        s.hit(inst, 0, round(at + t * stretch), long, k(name, up), vel - (8 if n <= 6 and t % 24 in (6, 18) else 0), pan)


def whisper(s, at, line, vel=34, up=0, stretch=1.0, pan=-0.2):
    """The same on the Game Boy's square, thin and low: under a music box it is what makes it this game's."""
    for t, n, name in line:
        s.note('sq1', 0, round(at + t * stretch), max(4, round(n * stretch) - 2), k(name, up), vel, duty=0.25, env=(0, 3, 9, 2), vib=(14, 20), pan=pan)


def hold(s, inst, at, long, names, vel=80, spread=0.4):
    """A chord held."""
    ks = names.split()
    for i, name in enumerate(ks):
        s.hit(inst, 0, at, long, k(name), vel, -spread + 2 * spread * i / max(1, len(ks) - 1))


def behind(s, at, long, chord, vel=88, choir=True, low=True, violins=False):
    """The orchestra's chord behind the band's: roots, middle, voices; `violins`, on the strings' upper three too.
    `chord` is a name of CHORDS or three such strings."""
    bottom, middle, top = CHORDS[chord] if isinstance(chord, str) else chord
    if low:
        hold(s, 'low', at, long, bottom, vel, 0.2)
    hold(s, 'violas', at, long, middle, vel, 0.25)
    if choir:
        hold(s, 'choir', at, long, top, vel, 0.35)
    if violins:
        hold(s, 'violins', at, long, top, vel, 0.4)


def swelling(under, peaks, opened=0):
    """An instrument's expression: `under` the band, and up to its full voice into each of `peaks`
    (from, to, how long it stays); at full voice for its first `opened` ticks."""
    out = [(0, 127), (opened - 12, 127), (opened, under)] if opened else [(0, under)]
    for a, b, stay in peaks:
        out += [(a, under), (b, 127), (b + stay, 127), (b + stay + 24, under)]
    return out


def roll(s, inst, at, long, vel=40, to=112, name='F2', step=3, pan=0.0):
    n = max(1, long // step)
    for i in range(n):
        s.hit(inst, 0, at + i * step, step, k(name), round(vel + (to - vel) * (i / max(1, n - 1)) ** 1.6), pan)


def heart(s, at, beats, vel=80, name='F2', grow=0):
    """Two strokes and a rest: a heart, far down."""
    for i in range(beats):
        v = round(vel + grow * i / max(1, beats - 1))
        s.hit('taiko', 0, at + i * 24, 20, k(name), v, -0.1)
        s.hit('taiko', 0, at + i * 24 + 7, 14, k(name, -2), max(1, v - 22), 0.1)


def struck(s, at, vel=110, low='F2', cymbal=True):
    """One blow of the back row."""
    s.hit('drums', 0, at, 60, 36, vel)
    s.hit('taiko', 0, at, 60, k(low), vel, -0.1)
    s.hit('timp', 0, at, 60, k(low), vel - 6)
    if cymbal:
        s.hit('drums', 0, at, 140, 49, vel - 12, 0.2)


def ringing(at, up=0, notes=CALL):
    """A phone's beeps for trailer_orchestra.phone(): each of the three notes twice, quickly, as phones do.
    [(tick, ticks, key)]"""
    return [(at + t + again, 5, k(name, up)) for t, name in notes for again in (0, 7)]


def banded(plan, tunes):
    """The band's bars of a piece, `plan` as house_music.plan()'s with the
    tune's name before its line's and what the saw plays under it: a Score,
    doubled and with its highs held down, to be added to the piece's."""
    s = H.Score()
    for bar, (kind, names, lead, flags, under) in plan.items():
        nxt = plan[bar + 1][1][0] if bar + 1 in plan else None
        line, other = (tunes[x[0]][x[1]] if x else None for x in (lead, under))
        H.one_bar(s, bar, kind, names, line, flags, nxt, under=other)
    return s


def joined(s, band):
    """The band, finished, into the piece's score."""
    R.tamed(H.doubled(band))
    s.ds += band.ds
    for ch, notes in band.psg.items():
        s.psg[ch] += notes
    return s
