"""Sketch A for 0.30.0, "warm": a piano says the tune by itself, a cello and
a flute take it up over a harp, then the strings and horns, once, whole; one
low blow, and a music box after it. D major, no drums but the back row.
(The band, the tune and the song it grows from: dawn_lib.py.)"""
from trailer_music import BAR, Score
from trailers.cinema_shots import seconds
from trailers.dawn_lib import (AIR, ANSWER, BPM, CALL, CHORD_SAMPLES, CHORDS, CROWN, HALL, LIFT, ORCHESTRA, RISE, SAMPLED_LEADS,  # noqa: F401
                               SAMPLED_PARTS, SOUNDFONT, SQUARES, hold, k, roll, running, say, strings, struck, swell)

BARS, TAIL, LOUD = 19, 1.6, 4.8
WHOLE = 8                              # the bar the whole band begins in
BLOW = 16


def arrangement():
    s = Score()
    hold(s, 'pad', 0, 2 * BAR, 'B2 F#3 C#4', 60, 0.3)
    hold(s, 'pad', 2 * BAR, 2 * BAR, 'G2 D3 B3', 60, 0.3)
    hold(s, 'piano', 24, 160, 'B2 F#3', 42, 0.1)
    say(s, 'piano', 24, CALL, 68)
    hold(s, 'piano', 2 * BAR + 24, 160, 'G2 D3', 44, 0.1)
    say(s, 'piano', 2 * BAR + 24, ANSWER, 72)
    for i, chord in enumerate(('Bm7', 'Gmaj9', 'D/F#', 'Asus')):
        t = (4 + i) * BAR
        running(s, t, BAR, chord, 50 + 8 * i, 8, ('harp',), 'sq2' if i > 1 else None)
        strings(s, t, BAR, chord, 54 + 9 * i, low=i > 0, high=i > 1)
    say(s, 'cello', 4 * BAR, CALL, 92, -12)
    say(s, 'flute', 6 * BAR, RISE, 96, last=60)
    say(s, 'violins2', 6 * BAR, RISE, 84, last=84)
    roll(s, 7 * BAR + 24, 60, 40, 100, 3, 'timp', 'A1')
    for i, chord in enumerate(('Bm7', 'Gmaj9', 'D/F#', 'Asus', 'Em9', 'A', 'Gadd9', 'Asus')):
        t, long = (WHOLE + i) * BAR, BAR if i < 7 else BAR - 18
        strings(s, t, long, chord, 92 + i)
        hold(s, 'choir', t, long, CHORDS[chord][2], 78 + i, 0.3)
        running(s, t, long, chord, 74, 6, ('harp',), 'sq2')
        s.hit('timp', 0, t, 60, k(CHORDS[chord][0]), 88)
        s.hit('taiko', 0, t, 40, k(CHORDS[chord][0]), 84, -0.1)
    for i, tune in enumerate((CALL, ANSWER, LIFT, CROWN)):
        say(s, 'horns', (WHOLE + 2 * i) * BAR, tune, 104)
        say(s, 'violins2', (WHOLE + 2 * i) * BAR, tune, 104, 12 if i < 3 else 0)
    struck(s, WHOLE * BAR, 104, 'B1')
    roll(s, 15 * BAR, BAR - 18, 40, 112, 3, 'timp', 'A1')
    roll(s, 15 * BAR + 24, BAR - 42, 30, 100, 3, 'drums')
    t = BLOW * BAR
    struck(s, t, 122, 'D1')
    hold(s, 'pad', t + 12, 260, 'D2 A2 E3', 54, 0.2)
    hold(s, 'violins', t + 40, 200, 'D5 A5', 64, 0.3)
    say(s, 'box', t + 72, ANSWER, 78, 12, last=130)
    hold(s, 'piano', t + 156, 130, 'D3 A3 E4 F#4', 44, 0.15)
    return s


SWELLS = {
    'pad': swell([(0, 40), (96, 100), (4 * BAR, 80), (BLOW * BAR, 60), (BLOW * BAR + 90, 100), (BLOW * BAR + 260, 40)]),
    'violins': swell([(6 * BAR, 60), (WHOLE * BAR, 114), (15 * BAR, 122), (BLOW * BAR - 18, 124), (BLOW * BAR, 60), (BLOW * BAR + 140, 100), (BLOW * BAR + 240, 40)]),
    'violins2': swell([(6 * BAR, 80), (WHOLE * BAR, 116), (15 * BAR, 124)]),
    'violas': swell([(4 * BAR, 50), (WHOLE * BAR, 112), (15 * BAR, 122)]),
    'low': swell([(5 * BAR, 60), (WHOLE * BAR, 114), (15 * BAR, 122)]),
    'choir': swell([(WHOLE * BAR, 84), (15 * BAR, 122)]),
}


def sounds(o):
    t = BLOW * BAR
    return [(seconds(6), o.pulse(0.7, 86, 0.12), -38, 0.8),
            (0.0, o.air(12.0), -52, 0.0),
            (seconds(15 * BAR), o.rush(seconds(BAR), 240, 6500, peak=0.93), -25, 0.3),
            (seconds(t), o.boom(5.0, 36.7), -8.5, 0.22),
            (seconds(t + 20), o.deep(4.6, 26, swells=0.36), -37, 0.15)]


LEVEL = [(0.0, 1.0), (seconds(4 * BAR), 0.0), (seconds(WHOLE * BAR), -1.5), (seconds(BLOW * BAR - 14), -2.0), (seconds(BLOW * BAR - 12), -7.0),
         (seconds(BLOW * BAR - 1), -7.0), (seconds(BLOW * BAR), 1.0), (seconds(BARS * BAR) + TAIL - 1.4, 0.0), (seconds(BARS * BAR) + TAIL - 0.05, -40.0)]
