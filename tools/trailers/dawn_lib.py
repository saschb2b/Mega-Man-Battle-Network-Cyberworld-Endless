"""The band and the material of 0.30.0's three sketches and its piece
(trailer_orchestra.py plays them: FluidR3 GM at 48 kHz in a hall).

What it grows from is BN5's 0x0E, the song the game's opening plays as the
city's lights come back (docs/multirom/music.md), read from the ROM with the
trailer skill's song_habits.py and used for its habits alone, none of its
notes: D major near 150 beats a minute, chords leaning on the sixth and the
fourth with a tone from outside now and then, an arpeggio in sixteenths
thrown from side to side a bar at a time, a bass that hammers one note, and
tunes that repeat a note before they step away from it.

The tune is four notes, said as somebody says "five more minutes": twice the
same, a step up, and then down (CALL, a question) or further up (ANSWER).

A tick is a frame at 60 a second, a beat 24, a bar 96. Every part here takes
its first tick, so a piece lays them where its picture is."""
import math

from trailer_music import BAR, key

BPM = 150
SOUNDFONT = 'FluidR3 GM (trailer_orchestra.py)'
BEAT = 24

# ---- the band: GM program, gain in dB, how much of it the hall gets ----
ORCHESTRA = {
    'piano': dict(program=0, gain=5.0, hall=0.55, loose=8, uneven=4, low=60),
    'cello': dict(program=42, gain=-3.0, hall=0.5, loose=10, uneven=4, pan=0.2, low=60),
    'violins': dict(program=48, gain=-5.0, hall=0.5, loose=14, uneven=5, pan=-0.25, low=170),
    'violins2': dict(program=48, gain=-3.0, hall=0.5, loose=16, uneven=5, pan=-0.05, low=150, seed=2),
    'violas': dict(program=49, gain=-8.0, hall=0.5, loose=16, uneven=4, pan=0.15, low=110),
    'low': dict(program=48, gain=-2.5, hall=0.4, loose=12, uneven=4, pan=0.3, low=40),
    'short': dict(program=48, gain=-8.0, hall=0.3, loose=5, uneven=9, pan=0.25, low=60),
    'trem': dict(program=44, gain=-1.0, hall=0.5, loose=20, uneven=6, low=90),
    'horns': dict(program=60, gain=-2.0, hall=0.6, loose=12, uneven=4, pan=-0.15, low=70),
    'brass': dict(program=61, gain=-9.0, hall=0.45, loose=6, uneven=6, pan=0.1, low=70),
    'bones': dict(program=57, gain=-6.0, hall=0.5, loose=8, uneven=5, pan=0.2, low=45),
    'choir': dict(program=52, gain=-1.0, hall=0.7, loose=25, uneven=5, low=140),
    'oohs': dict(program=53, gain=-13.0, hall=0.7, loose=20, uneven=5, low=140),
    'flute': dict(program=73, gain=-9.0, hall=0.55, loose=10, uneven=5, pan=-0.2, low=200),
    'harp': dict(program=46, gain=-10.0, hall=0.45, loose=5, uneven=8, pan=0.1, low=80),
    'pizz': dict(program=45, gain=-6.0, hall=0.35, loose=6, uneven=8, pan=0.2, low=60),
    'celesta': dict(program=8, gain=-9.0, hall=0.6, loose=5, uneven=5, pan=0.15, low=200),
    'box': dict(program=10, gain=0.0, hall=0.6, loose=6, uneven=4, low=200),
    'glock': dict(program=9, gain=-14.0, hall=0.6, loose=4, uneven=6, pan=0.25, low=400),
    'pad': dict(program=89, gain=-3.0, hall=0.5, loose=0, uneven=0, low=45),
    'halo': dict(program=94, gain=-10.0, hall=0.6, loose=0, uneven=0, low=120),
    'pulse': dict(program=38, gain=-7.0, hall=0.05, loose=0, uneven=6, low=38, high=2600),
    'saw': dict(program=81, gain=-12.0, hall=0.25, loose=0, uneven=5, low=160, high=7000),
    'taiko': dict(program=116, gain=-6.5, hall=0.4, loose=6, uneven=8, low=34),
    'timp': dict(program=47, gain=-6.0, hall=0.5, loose=4, uneven=5, low=36),
    'drums': dict(program=48, bank=128, gain=-8.0, hall=0.45, loose=4, uneven=7, low=40),
    'kit': dict(program=16, bank=128, gain=-7.0, hall=0.12, loose=0, uneven=8, low=38),
}
SQUARES = {
    'sq1': dict(gain=-24.0, hall=0.45, duty=0.75, decay=0.16, soft=4200),
    'sq2': dict(gain=-23.0, hall=0.5, duty=0.5, decay=0.5, soft=5200),
}
HALL = dict(seconds=3.6, dark=0.32, before=0.024, level=0.9)
AIR = (5000, 6.0)

# ---- what music_check.py holds the piece against ----
SAMPLED_PARTS = {'lead': ('horns', 'violins2', 'piano', 'cello', 'flute', 'box'), 'backing': ('harp', 'saw', 'short'), 'bass': ('pulse', 'low')}
SAMPLED_LEADS = ('violins',)
CHORD_SAMPLES = {}

CALL = (('A4', 0, 24), ('A4', 24, 24), ('B4', 48, 36), ('F#4', 84, 72))
ANSWER = (('A4', 0, 24), ('A4', 24, 24), ('B4', 48, 36), ('D5', 84, 72))
LIFT = (('D5', 0, 24), ('D5', 24, 24), ('E5', 48, 36), ('C#5', 84, 72))
RISE = (('D5', 0, 24), ('D5', 24, 24), ('E5', 48, 36), ('F#5', 84, 72))
CROWN = (('F#5', 0, 24), ('F#5', 24, 24), ('G5', 48, 36), ('A5', 84, 96))

# ---- the chords: the bass, the low strings, the violas, the violins, and an
# arpeggio's five tones, whose second is struck between all the others ----
CHORDS = {
    'Bm9': ('B1', 'B2 F#3', 'D4 F#4', 'A4 C#5 F#5', 'B4 F#4 D5 C#5 F#5'),
    'Bm7': ('B1', 'B2 F#3', 'D4 F#4', 'A4 D5 F#5', 'B4 F#4 D5 A4 F#5'),
    'Gmaj9': ('G1', 'G2 D3', 'B3 D4', 'A4 D5 F#5', 'B4 F#4 D5 A4 F#5'),
    'D/F#': ('F#1', 'F#2 D3', 'A3 F#4', 'D4 A4 D5', 'A4 F#4 D5 E5 F#5'),
    'D': ('D2', 'D2 A2', 'F#3 D4', 'A4 D5 F#5', 'A4 F#4 D5 E5 F#5'),
    'A/C#': ('C#2', 'C#3 A3', 'C#4 E4', 'A4 E5', 'A4 E4 C#5 D5 E5'),
    'A': ('A1', 'A2 E3', 'C#4 E4', 'A4 C#5 E5', 'A4 E4 C#5 E5 A5'),
    'Asus': ('A1', 'A2 E3', 'D4 E4', 'A4 D5 E5', 'A4 E4 D5 E5 A5'),
    'Gadd9': ('G1', 'G2 D3', 'B3 D4', 'A4 B4 D5', 'B4 G4 D5 A4 G5'),
    'Em9': ('E2', 'E2 B2', 'G3 D4', 'B4 E5 F#5', 'B4 G4 D5 F#5 E5'),
    'Em7': ('E2', 'E2 B2', 'G3 D4', 'B4 E5', 'B4 G4 D5 E5 G5'),
    'F#m7': ('F#2', 'F#2 C#3', 'A3 E4', 'A4 C#5 E5', 'A4 E4 C#5 F#4 E5'),
    'Bb/D': ('D2', 'D2 A2', 'D3 F3', 'A3 Bb3', 'A4 D4 F4 Bb4 D5'),              # (from outside: the call nobody expects)
}


def k(name, up=0):
    return (key(name) if isinstance(name, str) else name) + up


def say(s, inst, at, tune, vel=92, up=0, stretch=1.0, last=None, pan=0.0):
    """A tune's four notes from tick `at`, `up` semitones away."""
    for i, (name, t, n) in enumerate(tune):
        long = (last if last and i == len(tune) - 1 else n) * stretch
        s.hit(inst, 0, round(at + t * stretch), round(long), k(name, up), vel + (0, -6, 6, 0)[i], pan)


def square(s, ch, at, tune, vel=100, up=0, stretch=1.0, pan=0.0):
    """The same on one of the Game Boy's squares, under who plays it."""
    for name, t, n in tune:
        s.note(ch, 0, round(at + t * stretch), max(4, round(n * stretch) - 2), k(name, up), vel, pan=pan, decay=0.4)


def hold(s, inst, at, long, names, vel=80, spread=0.4):
    """A chord held."""
    ks = names.split()
    for i, name in enumerate(ks):
        s.hit(inst, 0, at, long, k(name), vel, -spread + 2 * spread * i / max(1, len(ks) - 1))


ROW = (0, 1, 2, 1, 3, 1, 2, 1, 4, 1, 3, 1, 2, 1, 3, 1)


def arpeggio(s, inst, at, long, names, vel=70, grow=0, side=0.5, step=6, square=None, start=0):
    """A chord's five tones in sixteenths, low one between the others, thrown
    to the other side with every bar; `square` doubles it on the Game Boy's."""
    ks = [k(n) for n in names.split()]
    n = long // step
    for i in range(n):
        t = at + i * step
        tone = ks[ROW[(i + start) % 16] % len(ks)]
        v = vel + grow * i / max(1, n - 1) + (7 if (i + start) % 4 == 0 else 0)
        pan = side * (1 if ((t - at) // BAR) % 2 else -1)
        s.hit(inst, 0, t, step + 2, tone, round(v), pan)
        if square:
            s.note(square, 0, t, step - 1, tone, round(min(127, v + 12)), pan=pan)


def hammer(s, at, long, name, vel=84, grow=0, step=6, octave=(), inst='pulse'):
    """The bass on one note in sixteenths, the beat's first a little harder,
    an octave up where `octave` says (sixteenths of the bar)."""
    n = long // step
    for i in range(n):
        v = vel + grow * i / max(1, n - 1) + (12 if i % 4 == 0 else 0 if i % 2 == 0 else -9)
        s.hit(inst, 0, at + i * step, step - 1, k(name, 12 if i % 16 in octave else 0), round(min(127, v)))


def heart(s, at, beats, vel=80, name='C3', grow=0, step=24):
    """Two strokes and a rest: a heart, far down."""
    for i in range(beats):
        v = round(vel + grow * i / max(1, beats - 1))
        s.hit('taiko', 0, at + i * step, 20, k(name), v, -0.1)
        s.hit('taiko', 0, at + i * step + 7, 14, k(name, -2), max(1, v - 22), 0.1)


def roll(s, at, long, vel=40, to=112, step=3, inst='drums', name='D2', pan=0.0):
    n = max(1, long // step)
    for i in range(n):
        s.hit(inst, 0, at + i * step, step, k(name), round(vel + (to - vel) * (i / max(1, n - 1)) ** 1.6), pan)


def swell(points):
    return [(t, max(0, min(127, v))) for t, v in points]


def dips(first, beats, floor=74, top=118, step=24):
    """An expression that ducks under every beat's kick and comes back."""
    out = []
    for i in range(beats):
        t = first + i * step
        out += [(t, floor), (t + 9, (floor + top) // 2), (t + 18, top), (t + step - 1, top)]
    return out


def db(x):
    return 20 * math.log10(x)


def strings(s, at, long, chord, vel=80, low=True, high=True, more=0):
    """The strings' chord in its three layers."""
    _, bottom, middle, top, _ = CHORDS[chord]
    if low:
        hold(s, 'low', at, long, bottom, vel + more, 0.2)
    hold(s, 'violas', at, long, middle, vel, 0.25)
    if high:
        hold(s, 'violins', at, long, top, vel, 0.4)


def running(s, at, long, chord, vel=70, grow=0, insts=('harp',), square=None, side=0.5):
    """The arpeggio of a chord on some instruments, the first with the square."""
    for i, inst in enumerate(insts):
        arpeggio(s, inst, at, long, CHORDS[chord][4], vel - 6 * i, grow, side * (1 if i % 2 == 0 else -1), square=square if i == 0 else None)


def stab(s, at, chord, vel=100, long=16, insts=('brass', 'short')):
    """A short tutti on a cut."""
    _, bottom, middle, top, _ = CHORDS[chord]
    for inst in insts:
        hold(s, inst, at, long, f'{bottom} {middle}' if inst != 'violins' else top, vel, 0.3)


def beat(s, at, beats, vel=92, claps=True, hats=True, grow=0):
    """The run's drums: a kick on every beat, a clap on every other, hats in sixteenths."""
    for i in range(beats):
        t, v = at + i * BEAT, min(127, round(vel + grow * i / max(1, beats - 1)))
        s.hit('kit', 0, t, 12, 36, v)
        if claps and i % 2:
            s.hit('kit', 0, t, 12, 39, v - 14, 0.08)
            s.hit('drums', 0, t, 12, 38, v - 34, -0.1)
        for j in range(4 if hats else 0):
            s.hit('kit', 0, t + 6 * j, 5, 42, v - (22, 44, 28, 44)[j], 0.3)


def shaker(s, at, beats, vel=60, grow=0):
    """Something small and dry in sixteenths: air over a quiet band."""
    for i in range(4 * beats):
        s.hit('kit', 0, at + 6 * i, 5, 69, round(vel + grow * i / max(1, 4 * beats - 1) - (0, 22, 10, 22)[i % 4]), 0.35)


def struck(s, at, vel=110, low='D2', cymbal=True):
    """One blow of the whole back row."""
    s.hit('drums', 0, at, 60, 36, vel)
    s.hit('taiko', 0, at, 60, k(low), vel, -0.1)
    s.hit('timp', 0, at, 60, k(low), vel - 6)
    if cymbal:
        s.hit('drums', 0, at, 140, 49, vel - 8, 0.2)
