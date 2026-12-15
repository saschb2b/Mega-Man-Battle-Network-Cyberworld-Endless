"""Home Away from Home. Three pairs of sketches, the same little call in
each pair at home and in battle. The action band is sketch_route_lib's.
The garden plays in its relative major, three bars to four of the band.

BN5's Beach Day (0x06, song_habits.py --offset 53): 112 bpm, major
sevenths, suspended dominants and a borrowed flat VII. The kick leans
into beat three a sixteenth early. Short, repeated notes change sides
over an octave bass. Here a steel pan answers the lead, the glint on
the water is a celesta and the offbeats are nylon guitar. All original
lines and changes. Only FluidR3 GM supplies the samples.
"""
from trailers import house_music as B
import trailer_soundfont as sf
from trailer_music import Score, key, keys
from trailers import sketch_bust_lib as L
from trailers import sketch_route_lib as R


def line(notes):
    """Note lengths in sixteenths. A dot leaves the space open."""
    out, tick = [], 0
    for word in notes.split():
        note, length = word.split('/')
        n = int(length) * 6
        if note != '.':
            out.append((tick, n, note))
        tick += n
    if tick != 96:
        raise ValueError(notes)
    return out


BPM = B.BPM * 3 / 4
BARS, TAIL = 8, 1
SAMPLED_PARTS = {'lead': ('pan',), 'backing': ('nylon',), 'bass': ('finger',)}
SAMPLED_LEADS = ('glint',)
DS_ENV = dict(B.DS_ENV, pan=(255, 0, 245, 196), nylon=(255, 0, 255, 176),
              finger=(255, 0, 232, 175), glint=(255, 0, 255, 185))
DS_GAIN = dict(B.DS_GAIN, pan=0.46, nylon=0.30, finger=0.53, glint=0.24)
# Let the short hats breathe in the space the battle guitar leaves.
MIX = tuple((name, tracks, 0.124 if name == 'hats' else gain) for name, tracks, gain in R.MIX)
# Each half ends gently on Ab. The final time the major V calls the band back.
GARDEN = [('Dbmaj7', 'Eb6'), ('Abmaj7',), ('Bbm7', 'Ebsus4'), ('Abmaj7',),
          ('Gbmaj7',), ('Fm7', 'Eb6'), ('Dbmaj7', 'Eb6'), ('Abmaj7',)]


def instruments():
    return dict(B.instruments(), pan=sf.instrument(114, [72], 1.6, fade=0.16),
                nylon=sf.instrument(24, [67], 0.6), finger=sf.instrument(33, [45], 1.2),
                glint=sf.instrument(8, [79], 0.42))


def rhythm(s, bar, fill):
    for p, v in ((0, 92), (7, 64), (8, 85), (10, 68)):
        s.hit('kick', bar, p * 6, 6, vel=v)
    for p in (4, 12):
        s.hit('clap', bar, p * 6, 6, vel=68, pan=-0.08)
    for p in (0, 1, 2, 4, 6, 8, 9, 10, 12, 14):
        opened = p in (4, 12)
        s.note('noise', bar, p * 6, 5 if opened else 2, 0, (65, 40, 69)[p % 4],
               **(L.V.OPEN if opened else L.V.HAT))
    if fill:
        for t, pitch in ((24, 64), (33, 60), (36, 62), (42, 60)):
            s.hit('hand', bar, t, 6, pitch, 88, -0.22)


def garden_bar(s, bar, chords, melody, answer=False, fill=False):
    """One current of plucked notes. The right answers the left."""
    L.chords(s, bar, chords, vel=72)
    rhythm(s, bar, fill)
    for h in range(2):
        root, arp, *_ = L.H[chords[h % len(chords)]]
        a = keys(arp)
        t = 48 * h
        for offset, length, octave, vel in ((0, 15, 0, 112), (18, 7, 12, 68),
                                             (30, 11, 0, 96), (42, 3, 0, 54)):
            pitch = key(root) + octave
            s.note('wave', bar, t + offset, length, pitch, vel, **L.BASS)
            s.hit('finger', bar, t + offset, length, pitch, vel)
        for i, index in enumerate((0, 0, 2, 1, 1, 2, 3, 2)):
            side = (0.82 if h else -0.82) * (1 if i < 4 else -1)
            pitch = a[index] - (0 if answer else 12)
            at = t + i * 6
            # The soft echo only answers offbeats. Leave space for the pan.
            for dt, vel in ([(0, 72)] if i % 2 == 0 else [(0, 56), (3, 32)]):
                s.note('sq2', bar, at + dt, 3, pitch, vel, pan=side, **L.ARP)
                s.hit('nylon', bar, at + dt, 3, pitch, vel, side)
        bell = a[1 if answer else 2] + 12
        for dt, vel in ((6, 40), (12, 78), (18, 42), (30, 56), (36, 76), (42, 36)):
            s.hit('glint', bar, t + dt, 5, bell, vel, -0.42 if h else 0.42)
    for t, n, k in melody:
        vel = 104 if n > 6 else 82
        s.note('sq1', bar, t, n, k, vel - 20, **L.LEAD)
        s.hit('pan', bar, t, n, k, vel, 0.07)


def garden(melodies):
    s = Score()
    for i, chords in enumerate(GARDEN):
        garden_bar(s, i, chords, line(melodies[i]), i >= 4, i in (3, 5))
    return s
