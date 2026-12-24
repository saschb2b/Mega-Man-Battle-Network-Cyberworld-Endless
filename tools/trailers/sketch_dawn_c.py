"""Sketch C for 0.30.0, "running": the Net in a hurry. The arpeggio comes
first and never stops, thrown from side to side a bar at a time; the bass
hammers under it, the drums come in by halves, the tune at twice its pace
goes from the squares to the horns, brass on the cuts; one blow at the end.
(The band, the tune and the song it grows from: dawn_lib.py.)"""
from trailer_music import BAR, Score
from trailers.cinema_shots import seconds
from trailers.dawn_lib import (AIR, ANSWER, BPM, CALL, CHORD_SAMPLES, CHORDS, CROWN, HALL, LIFT, ORCHESTRA, SAMPLED_LEADS, SAMPLED_PARTS,  # noqa: F401
                               SOUNDFONT, SQUARES, beat, hammer, hold, k, roll, running, say, square, stab, strings, struck, swell)

BARS, TAIL, LOUD = 18, 1.6, 4.0
TUNE, BREAK, WHOLE, BLOW = 4, 11, 12, 16
FIRST = ('Bm7', 'Gmaj9', 'D/F#', 'Asus')
AGAIN = ('Bm7', 'Gmaj9', 'Asus')
ALL = ((0, 60, 'Gmaj9'), (60, 36, 'A'), (96, 96, 'A'), (192, 96, 'Em7'), (288, 78, 'Asus'))       # (it stops on the chord that asks)


def arrangement():
    s = Score()
    for i in range(BREAK):
        chord, t = (FIRST + FIRST + AGAIN)[i], i * BAR
        running(s, t, BAR, chord, 62 + 3 * i, 6, ('harp', 'saw'), 'sq2', 0.7)
        if i:
            hammer(s, t, BAR, CHORDS[chord][0], 72 + 3 * i, 6, octave=(6, 14) if i < TUNE else (3, 6, 11, 14))
        if i > 1:
            strings(s, t, BAR if i < 10 else 40, chord, 58 + 4 * i, high=i >= TUNE)
        if i == 10:                     # (its fourth comes down with the tune)
            strings(s, t + 40, BAR - 40, 'A', 98)
        if i >= 2:
            beat(s, t, 4, 78 + 3 * i, claps=i >= TUNE, hats=i >= TUNE)
        if i >= 2 * TUNE:
            stab(s, t, chord, 100, 14)
            stab(s, t + 36, chord, 92, 12)
    tunes = (CALL, ANSWER, LIFT, CROWN)
    for i, tune in enumerate(tunes):
        square(s, 'sq1', (TUNE + i) * BAR, tune, 104, 12, 0.5)
        say(s, 'flute', (TUNE + i) * BAR, tune, 98, 12, 0.5)
        say(s, 'celesta', (TUNE + i) * BAR, tune, 84, 12, 0.5)
    for i, tune in enumerate(tunes[:3]):
        say(s, 'horns', (2 * TUNE + i) * BAR, tune, 106, 0, 0.5)
        say(s, 'violins2', (2 * TUNE + i) * BAR, tune, 100, 12, 0.5)
    t = BREAK * BAR
    running(s, t, BAR, 'Asus', 66, 40, ('harp', 'saw'), 'sq2', 0.7)
    roll(s, t + 24, 68, 30, 112, 3, 'drums')
    roll(s, t + 24, 68, 40, 104, 3, 'timp', 'A1')
    for at, long, chord in ALL:
        t = WHOLE * BAR + at
        running(s, t, long, chord, 90, 6, ('harp', 'saw'), 'sq2', 0.7)
        hammer(s, t, long, CHORDS[chord][0], 100, 4, octave=(3, 6, 11, 14))
        strings(s, t, long, chord, 100)
        hold(s, 'choir', t, long, CHORDS[chord][2], 96, 0.35)
        for j in (0, 36, 72):
            if j < long - 10 and (at + j) % 96 in (0, 36, 72):
                stab(s, t + j, chord, 108 - j // 12, 14, ('brass', 'short', 'bones'))
        s.hit('taiko', 0, t, 40, k(CHORDS[chord][0]), 104, -0.1)
    beat(s, WHOLE * BAR, 15, 108)
    struck(s, WHOLE * BAR, 114, 'G1')
    say(s, 'horns', WHOLE * BAR, LIFT, 110, 0, 0.75)
    say(s, 'violins2', WHOLE * BAR, LIFT, 110, 12, 0.75)
    say(s, 'horns', (WHOLE + 2) * BAR, CROWN, 112, 0, 0.75, last=72)
    say(s, 'violins2', (WHOLE + 2) * BAR, CROWN, 112, 0, 0.75, last=72)
    square(s, 'sq1', (WHOLE + 2) * BAR, CROWN, 110, 12, 0.75)
    t = BLOW * BAR
    struck(s, t, 124, 'D1')
    hold(s, 'pad', t + 10, 200, 'D2 A2 E3', 56, 0.2)
    for i, note in enumerate(('A5', 'F#5', 'D5', 'E5', 'A4')):
        s.hit('celesta', 0, t + 60 + 18 * i, 60, k(note), 74 - 6 * i, 0.3 * (1 if i % 2 else -1))
    return s


SWELLS = {'violins': swell([(4 * BAR, 90), (WHOLE * BAR, 122)]), 'violas': swell([(2 * BAR, 40), (4 * BAR, 104), (WHOLE * BAR, 122)]),
          'low': swell([(2 * BAR, 50), (4 * BAR, 100), (WHOLE * BAR, 122)])}


def sounds(o):
    t = BLOW * BAR
    return [(0.0, o.pulse(0.7, 86, 0.12), -38, 0.8),
            (seconds(3 * BAR), o.rush(seconds(BAR), 300, 6000, peak=0.97), -31, 0.3),
            (seconds(BREAK * BAR), o.rush(seconds(BAR), 240, 7500, peak=0.985), -25, 0.3),
            (seconds(t), o.boom(5.0, 36.7), -8.5, 0.2),
            (seconds(t + 20), o.deep(3.6, 26, swells=0.36), -38, 0.15)]


LEVEL = [(0.0, 0.0), (seconds(4 * BAR), -1.0), (seconds(BREAK * BAR), -2.0), (seconds(WHOLE * BAR), -2.0), (seconds(BLOW * BAR - 14), -2.0),
         (seconds(BLOW * BAR - 12), -8.0), (seconds(BLOW * BAR - 1), -8.0), (seconds(BLOW * BAR), 1.0), (seconds(BARS * BAR) + TAIL - 1.4, 0.0),
         (seconds(BARS * BAR) + TAIL - 0.05, -40.0)]
