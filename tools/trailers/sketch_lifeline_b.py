"""A sketch for 0.30.0, "Lifeline", its second round: 0.20.0's "Battle
Drive" (sketch_red_a.py, its band and its nine bars in D minor) with the
orchestra behind it, begun on a music box and ended on a name. 24 seconds,
the harder of the two: sketch_lifeline_a.py has the form."""
from trailers import lifeline_lib as B
from trailers import sketch_red_a as drive
from trailers import sketch_red_lib as L
from trailers.lifeline_lib import BPM, HALL, ORCHESTRA  # noqa: F401
from trailers.sketch_lifeline_a import breath, heard, levels, name, quiet, swells
from trailers.sketch_red_lib import CHORD_SAMPLES, SAMPLED_LEADS, SAMPLED_PARTS, SOUNDFONT  # noqa: F401

CALL = ((0, 'D5'), (18, 'D5'), (36, 'A5'))
FROM = 3                               # the bar the band comes in on
BREATH, NAME = 12 * 96, 13 * 96
BARS, TAIL, LOUD = 15, 0.8, 0.0
BAND = dict(B.BAND, instruments=L.instruments, env=L.DS_ENV, gains=L.DS_GAIN, reverb=L.REVERB, hardware=L.HARDWARE,
            channels=dict(sq1=0.10, sq2=0.13, wave=0.11, noise=0.11, fx=0.05),       # (its highs held down as 0.25.0's are)
            parts={
                'drums': dict(plays=('kick', 'snare', 'clap', 'tom_hi', 'tom_mid', 'tom_lo', 'noise', 'fx'), hall=0.05),
                'guitar': dict(plays=('gtr', 'mute'), hall=0.08),
                'strings': dict(plays=('pad', 'pad_m', 'pad_M', 'pad_d', 'brass', 'hit'), hall=0.22),
                'lead': dict(plays=('sq1', 'sflead', 'echo', 'bell'), hall=0.18),
                'counter': dict(plays=('horn', 'vln', 'vibes'), hall=0.3),
                'backing': dict(plays=('sq2', 'mallet', 'ep2'), hall=0.12),
                'bass': dict(plays=('wave', 'sfbass'), hall=0.0),
            })
CHORDS = {
    'Dm9': ('D2 A2', 'F3 A3 D4', 'F4 A4 E5'), 'Dm7': ('D2 A2', 'F3 A3 D4', 'F4 A4 D5'), 'Bbmaj7': ('Bb1 F2', 'F3 Bb3 D4', 'F4 D5 F5'),
    'Csus4': ('C2 G2', 'F3 G3 C4', 'F4 C5 F5'), 'C': ('C2 G2', 'E3 G3 C4', 'E4 G4 C5'), 'Fmaj7': ('F1 C2', 'F3 A3 C4', 'A4 C5 F5'),
    'Gm7': ('G1 D2', 'F3 Bb3 D4', 'F4 Bb4 D5'), 'Asus4': ('A1 E2', 'E3 A3 D4', 'E4 A4 D5'), 'A': ('A1 E2', 'E3 A3 C#4', 'E4 A4 C#5'),
    'Ebmaj7': ('Eb2 Bb2', 'G3 Bb3 Eb4', 'G4 Bb4 Eb5'), 'F': ('F1 C2', 'F3 A3 C4', 'A4 C5 F5'), 'Am7': ('A1 E2', 'G3 C4 E4', 'G4 C5 E5'),
    'Em9': ('E2 B2', 'G3 B3 E4', 'G4 B4 F#5'), 'Cmaj7': ('C2 G2', 'G3 B3 E4', 'G4 B4 E5'),
}


def plain(line):
    return [(t, n, note) for t, n, note, *_ in line]


def arrangement():
    band, plan = drive.arrangement(), drive.plan()
    s = type(band)()
    ring = 9 * 96                      # (its last bar is the name here)
    s.ds = [(e[0] + FROM * 96,) + tuple(e[1:]) for e in band.ds if e[0] < ring]
    for ch, notes in band.psg.items():
        s.psg[ch] = [(e[0] + FROM * 96,) + tuple(e[1:]) for e in notes if e[0] < ring]
    quiet(s, plain(drive.HOOK), ('D2 F3 A3 E4', 'Bb1 F3 Bb3 D4'))
    for bar in range(1, 9):
        for t, n, chord in L.halves(drive.CHORDS[bar]):
            B.behind(s, 96 * (FROM + bar) + t, n - 2, CHORDS[chord], 96)
        if bar < 5 or bar == 8:
            B.tune(s, 'horns', 96 * (FROM + bar), plain(plan[bar]['lead']), 100, -12)
    B.struck(s, 96 * (FROM + 1), 116, 'D2')
    breath(s, BREATH, [(t, note) for t, _, note in L.up([(t, 12, note) for t, note in CALL], 2)], 'B1 F#2 B2 D#3 A3')           # (the band is a tone higher by then)
    L.ring(s, NAME // 96, 'Cmaj7', 'B5')
    name(s, NAME, CHORDS['Cmaj7'], 'C2', 'G3 E4 B4')
    return s


SPEAKER = [(287, 0.0), (288, 1.0), (366, 1.0), (384, 0.0)]
SWELLS = swells(NAME)
LEVEL = levels((FROM + 1) * 96, BREATH, NAME)


def sounds(o):
    return heard(o, CALL, BREATH, NAME, 32.7)
