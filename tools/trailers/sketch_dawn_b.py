"""Sketch B for 0.30.0, "deep": the Net at night. A drone, somebody's PET
that rings a long way off and is not picked up, low strings and a choir on
one held bass, the tune in minor on the horns; it grows until everything
stops, one ring, and the blow. (The band and the song it grows from:
dawn_lib.py.)"""
from trailer_music import BAR, Score
from trailers.cinema_shots import seconds
from trailers.dawn_lib import (AIR, BPM, CHORD_SAMPLES, HALL, ORCHESTRA, SAMPLED_LEADS, SAMPLED_PARTS, SOUNDFONT, SQUARES,  # noqa: F401
                               arpeggio, heart, hold, k, roll, say, struck, swell)

BARS, TAIL, LOUD = 18, 1.6, 4.0
RISES, WHOLE, STOPS, BLOW = 6, 10, 14, 15
FALLS = (('F#4', 0, 24), ('F#4', 24, 24), ('G4', 48, 36), ('D4', 84, 84))
CLIMBS = (('F#4', 0, 24), ('F#4', 24, 24), ('G4', 48, 36), ('B4', 84, 84))
ASKS = (('B4', 0, 24), ('B4', 24, 24), ('C#5', 48, 36), ('A#4', 84, 84))
# (low strings, choir, arpeggio) over the bass that stays
BM, G, EM, FS = (('B1 F#2', 'F#3 B3 D4', 'B4 F#4 D5 C#5 F#5'), ('B1 G2', 'G3 B3 D4', 'B4 G4 D5 A4 G5'),
                 ('B1 E2', 'G3 B3 E4', 'B4 G4 E5 F#5 E5'), ('A#1 F#2', 'F#3 A#3 C#4', 'A#4 F#4 C#5 E5 F#5'))


def arrangement():
    s = Score()
    for i, (low, voices, _) in enumerate((BM, BM, G, EM, BM, G, EM, FS)):
        t = (2 + i) * BAR
        hold(s, 'low', t, BAR, low, 66 + 4 * i, 0.2)
        if i:
            hold(s, 'choir' if i > 3 else 'oohs', t, BAR, voices, 66 + 4 * i, 0.4)
    s.hit('piano', 0, 1 * BAR, 180, k('F#5'), 52, 0.1)
    s.hit('piano', 0, 3 * BAR, 180, k('C#5'), 50, 0.1)
    say(s, 'cello', 4 * BAR, FALLS, 92, -12)
    heart(s, RISES * BAR, 16, 66, 'B1', grow=40)
    say(s, 'horns', RISES * BAR, FALLS, 84)
    say(s, 'horns', (RISES + 2) * BAR, CLIMBS, 92, last=36)
    hold(s, 'trem', RISES * BAR, 2 * BAR, 'B3 D4', 70, 0.4)
    hold(s, 'trem', (RISES + 2) * BAR, 2 * BAR - 4, 'C#4 F#4 C#5', 84, 0.4)
    roll(s, (WHOLE - 1) * BAR + 24, 68, 36, 104, 3, 'timp', 'F#1')
    for i, (low, voices, arp) in enumerate((BM, G, EM, FS)):
        t, long = (WHOLE + i) * BAR, BAR if i < 3 else BAR - 6
        hold(s, 'low', t, long, low, 112, 0.2)
        hold(s, 'bones', t, long, low, 96, 0.2)
        hold(s, 'choir', t, long, voices, 108, 0.4)
        hold(s, 'violas', t, long, voices, 96, 0.3)
        arpeggio(s, 'short', t, long, arp, 80, 10, 0.5, square='sq2')
        struck(s, t, 108, low.split()[0], cymbal=i % 2 == 0)
        for j in (36, 48, 72, 84):
            s.hit('taiko', 0, t + j, 20, k(low.split()[0]), 84 + j // 8, 0.15)
    for i, tune in enumerate((CLIMBS, ASKS)):
        say(s, 'horns', (WHOLE + 2 * i) * BAR, tune, 110)
        say(s, 'violins2', (WHOLE + 2 * i) * BAR, tune, 108, 12)
        say(s, 'violins', (WHOLE + 2 * i) * BAR, tune, 104, 24)
    t = BLOW * BAR
    struck(s, t, 122, 'B1')
    hold(s, 'choir', t + 30, 190, 'F#3 B3 D4', 66, 0.4)
    say(s, 'piano', t + 90, FALLS, 66, last=110)
    return s


SWELLS = {
    'low': swell([(2 * BAR, 10), (4 * BAR, 84), (RISES * BAR, 80), (WHOLE * BAR, 122), (STOPS * BAR, 124)]),
    'oohs': swell([(3 * BAR, 20), (6 * BAR, 110)]),
    'choir': swell([(6 * BAR, 60), (WHOLE * BAR, 116), (STOPS * BAR, 124), (BLOW * BAR, 60), (BLOW * BAR + 100, 100), (BLOW * BAR + 220, 20)]),
    'trem': swell([(RISES * BAR, 20), (WHOLE * BAR, 124)]),
    'horns': swell([(RISES * BAR, 84), (WHOLE * BAR, 120)]),
}


def shut(tick, back, much):
    return [(seconds(tick - 1), 0.0), (seconds(tick + 5), much), (seconds(tick + back) - 0.05, much), (seconds(tick + back), 0.0)]


HALL = dict(HALL, seconds=4.6, dark=0.5, shut=[(0.0, 0.0), *shut(STOPS * BAR - 4, 30, -22.0)])


def sounds(o):
    t = BLOW * BAR
    return [(0.0, o.deep(seconds(WHOLE * BAR), 35, swells=0.16), -31, 0.2),
            (0.0, o.air(20.0, low=140, high=900), -48, 0.0),
            (seconds(BAR + 48), o.ring(1, (81, 86)), -37, 0.9),
            (seconds(4 * BAR + 48), o.ring(1, (81, 86)), -36, 0.9),
            (seconds(8 * BAR + 48), o.ring(1, (81, 86)), -35, 0.9),
            (seconds((WHOLE - 1) * BAR), o.rush(seconds(BAR), 200, 4800, peak=0.97), -27, 0.4),
            (seconds(STOPS * BAR + 30), o.ring(1, (81, 86)), -29, 0.6),
            (seconds(t), o.boom(6.0, 30.9), -8.5, 0.25),
            (seconds(t + 20), o.deep(5.0, 23, swells=0.3), -34, 0.15)]


LEVEL = [(0.0, 1.5), (seconds(RISES * BAR), 0.0), (seconds(WHOLE * BAR), -2.0), (seconds(STOPS * BAR), -2.0), (seconds(STOPS * BAR + 12), 0.0),
         (seconds(BLOW * BAR - 1), 0.0), (seconds(BLOW * BAR), 1.0), (seconds(BARS * BAR) + TAIL - 1.6, 0.0), (seconds(BARS * BAR) + TAIL - 0.05, -40.0)]
