"""0.30.0's music, laid on its cut (v0_30_0_shots.py) by the shots' own
names, so a shot made longer takes its bars along. The band, the tune and
what song it grows from are in dawn_lib.py; trailer_orchestra.py plays it.

The arc: one sound at a time in the lab, the ground, everything cut with the
wall's picture, a silence with a city in it; a pulse as Lan jacks in and the
first big chord where the Net opens; a piano at the window whose tune is
broken off by a ring; the friends, an instrument each, on a bass that climbs;
the band at full in the run of quick pictures, on a chord that asks; silence;
and the answer in one low blow under the title, with room after it.

The tune has the words of the cut: four notes for "five more minutes". They
fall under Dad's line at the start and rise under Lan's at the end."""
from trailer_music import Score
from trailers.cinema_shots import seconds, seen
from trailers.dawn_lib import (AIR, ANSWER, BPM, CALL, CHORD_SAMPLES, CROWN, HALL, LIFT, ORCHESTRA, RISE, SAMPLED_LEADS, SAMPLED_PARTS, SOUNDFONT,  # noqa: F401
                               SQUARES, CHORDS, beat, hammer, heart, hold, k, roll, running, say, shaker, square, stab, strings, struck, swell)
from trailers.v0_30_0_shots import AT, FRAMES, SHOTS

BARS = FRAMES // 96
TAIL = FRAMES / 60 - BARS * 1.6       # (the sound ends with the picture)
LOUD = 5.5
BANNER = 9.0


def on(shot, frame):
    """The tick a shot shows a frame of its take on."""
    return seen(SHOTS, shot, frame)


DARK = [on('out', f) for f in (366, 372, 391, 397, 404, 408)]        # each part of the city as it goes out
PLUG = on('plug', 224)                                               # the plug's white
FACE = on('plug', 296)
STRIKE = on('hammer', 138)


def night(s):
    a, late, quake, wall = AT['night'], AT['late'], AT['quake'], AT['wall']
    hold(s, 'pad', a - 30, late - a + 20, 'B2 F#3 C#4', 62, 0.3)
    hold(s, 'pad', late, quake - late - 6, 'G2 D3 A3', 62, 0.3)
    for t, note, vel in ((a + 30, 'F#5', 62), (a + 84, 'C#5', 54), (a + 150, 'D5', 58), (a + 216, 'A4', 52)):
        s.hit('piano', 0, t, 64, k(note), vel, 0.05)
    hold(s, 'piano', on('late', 583) - 24, 150, 'G2 D3', 38, 0.1)
    say(s, 'piano', on('late', 584), CALL, 64, last=60)
    # the ground, and what they call him
    cry = on('quake', 980)
    hold(s, 'trem', quake + 6, wall - quake, 'B2 C3 F#3', 74, 0.4)
    struck(s, cry, 88, 'B1', cymbal=False)
    hold(s, 'bones', cry, wall - cry + 8, 'B1 F#2 C3', 84, 0.25)
    # the wall, a second area growing on it
    line = AT['line']
    heart(s, wall, (line - wall) // 24, 74, 'B1', grow=34)
    hold(s, 'trem', wall, 48, 'B2 F#3 D4', 82, 0.4)
    hold(s, 'trem', wall + 48, 48, 'C3 G3 E4', 92, 0.4)
    hold(s, 'trem', wall + 96, line - wall - 98, 'D3 A3 F#4 C5', 106, 0.4)
    hold(s, 'low', wall, line - wall - 2, 'B1 B2', 70, 0.2)
    for i, t in enumerate((0, 40, 72, 96, 112, 122)):
        s.hit('glock', 0, wall + t, 40, k('F#6'), 62 + 6 * i, 0.3)
        s.hit('celesta', 0, wall + t, 40, k('F#5'), 66 + 6 * i, 0.3)
    # after the dark: one note a long way off, and the morning
    s.hit('piano', 0, AT['stars'] + 26, 120, k('F#5'), 40, 0.1)
    wake, down = AT['wake'], AT['jack-in']
    said = on('wake', 392)
    hold(s, 'pad', said, down - said, 'D3 A3 E4', 66, 0.3)
    running(s, said + 6, down - said - 6, 'D', 40, 26, ('harp',))
    strings(s, said + 24, down - said - 24, 'Asus', 62, low=False)


def down(s):
    a, plug, big, wide, window, ringing = (AT[n] for n in ('jack-in', 'plug', 'galaxy', 'nebula', 'window', 'ringing'))
    second, third = a + 96, FACE                    # (a bar, and MegaMan's face)
    breath = big - 20
    hammer(s, a, second - a, 'B1', 64, 14)
    hammer(s, second, third - second, 'G1', 80, 12, octave=(6, 14))
    hammer(s, third, breath - third, 'A1', 92, 14, octave=(3, 6, 11, 14))
    running(s, a, second - a, 'Bm9', 62, 8, ('harp', 'saw'), 'sq2')
    running(s, second, third - second, 'Gmaj9', 70, 10, ('harp', 'saw'), 'sq2')
    running(s, third, breath - third, 'Asus', 80, 16, ('harp', 'saw'), 'sq2')
    strings(s, a, second - a, 'Bm9', 56, high=False)
    strings(s, second, third - second, 'Gmaj9', 68)
    strings(s, third, breath - third, 'Asus', 88)
    for t in range(a, plug, 48):
        s.hit('taiko', 0, t, 40, k('B1'), 78, -0.1)
    struck(s, PLUG, 98, 'G1')
    for t in range(PLUG + 24, third, 24):
        s.hit('taiko', 0, t, 20, k('G1'), 82, -0.1)
    struck(s, third, 104, 'A1')
    roll(s, third + 12, breath - third - 12, 40, 104, 3, 'drums')
    roll(s, third + 12, breath - third - 12, 44, 100, 3, 'timp', 'A1')
    hold(s, 'horns', third, breath - third, 'D4 E4 A4', 84, 0.3)
    # the Net opens
    turn, deep, asks, told = big + 96, big + 192, big + 240, big + 276
    struck(s, big, 112, 'G1')
    for t, n, chord, vel in ((big, 96, 'Gmaj9', 96), (turn, 96, 'D/F#', 92), (deep, 48, 'Em9', 88), (asks, 36, 'Asus', 80), (told, window - told, 'A', 76)):
        strings(s, t, n, chord, vel)
        hold(s, 'choir', t, n, {'Gmaj9': 'B3 D4 F#4', 'D/F#': 'A3 D4 F#4', 'Em9': 'B3 D4 G4', 'Asus': 'A3 D4 E4', 'A': 'A3 C#4 E4'}[chord], vel - 10, 0.35)
        running(s, t, n, chord, vel - 26, 0, ('harp',), 'sq2')
        if t != told:
            s.hit('timp', 0, t, 60, k(CHORDS[chord][0]), vel - 12)
    say(s, 'horns', big + 24, ANSWER, 104)
    say(s, 'violins2', big + 24, ANSWER, 84, 12)
    say(s, 'violins', deep, LIFT, 92, last=48)
    say(s, 'horns', deep, LIFT, 80, -12, last=48)
    # the window: a piano, the tune, and its answer that does not come to its end
    hold(s, 'pad', window, AT['window-2'] - window, 'B2 F#3 C#4', 50, 0.3)
    hold(s, 'pad', AT['window-2'], ringing - AT['window-2'] - 4, 'G2 D3 B3', 50, 0.3)
    hold(s, 'piano', window + 12, 84, 'B2 F#3', 46, 0.1)
    say(s, 'piano', window + 12, CALL, 68)
    hold(s, 'piano', AT['window-2'] + 24, 72, 'G2 D3', 44, 0.1)
    say(s, 'piano', AT['window-2'] + 24, ANSWER[:3], 63)
    # the call
    unknown, gone = AT['unknown'], AT['gone']
    hold(s, 'low', unknown, gone - unknown, 'D2 A2', 70, 0.2)
    hold(s, 'violas', unknown + 24, gone - unknown - 26, 'D3 F3 Bb3', 66, 0.3)
    hold(s, 'trem', on('unknown', 50), gone - on('unknown', 50) - 2, 'F3 Bb3 E4 A4', 74, 0.4)
    heart(s, unknown, 5, 66, 'D2', grow=26)


def friends(s):
    nine, bus, ribbon, stranger, club, cafe, guts, blow = (AT[n] for n in ('nine', 'bus', 'roll', 'stranger', 'club', 'cafe', 'gutsman', 'hammer'))
    end = AT['train']
    # Mayl: a cello asks, a flute answers, and the ribbon crosses the night
    running(s, nine, 96, 'Bm9', 46, 6, ('harp',))
    running(s, bus, 96, 'Gmaj9', 52, 8, ('harp',))
    strings(s, nine, 96, 'Bm9', 50, high=False)
    strings(s, bus, 96, 'Gmaj9', 56, high=False)
    say(s, 'cello', nine + 6, CALL, 90, -12, last=48)
    say(s, 'flute', bus, RISE, 98, last=60)
    say(s, 'celesta', bus, RISE, 60, last=60)
    shaker(s, bus, 4, 44, 16)
    shaker(s, ribbon, 8, 62, 14)
    turn, last = ribbon + 96, ribbon + 144
    for t, n, chord, vel in ((ribbon, 96, 'D/F#', 78), (turn, 48, 'Bm7', 90), (last, 48, 'A/C#', 98)):
        strings(s, t, n, chord, vel)
        hold(s, 'choir', t, n, {'D/F#': 'A3 D4 F#4', 'Bm7': 'B3 D4 F#4', 'A/C#': 'A3 C#4 E4'}[chord], vel - 4, 0.35)
        running(s, t, n, chord, vel - 14, 6, ('harp',), 'sq2')
    say(s, 'violins2', ribbon + 12, ANSWER, 96, 12)
    say(s, 'flute', ribbon + 12, ANSWER, 92, 12)
    say(s, 'horns', ribbon + 12, ANSWER, 78)
    say(s, 'violins2', turn + 24, ((('F#5', 0, 24), ('E5', 24, 48))), 92)
    s.hit('timp', 0, ribbon, 60, k('F#1'), 74)
    roll(s, last, 44, 30, 84, 3, 'timp', 'C#2')
    # Dex: plucked, on a bass that climbs a step a bar
    for t, chord, root, vel in ((stranger, 'Em9', 'E2', 78), (club, 'F#m7', 'F#2', 84), (cafe, 'Gmaj9', 'G2', 92)):
        for i in range(8):
            up = (0, 12, 7, 12, 0, 12, 7, 14 if chord == 'Gmaj9' else 12)[i]
            s.hit('pizz', 0, t + 12 * i, 10, k(root) + up, vel + (8 if i % 4 == 0 else -6), 0.1)
        strings(s, t, 92, chord, vel - 26, low=False, high=t != stranger)
    for i, t in enumerate((stranger + 72, stranger + 84, club, club + 48, club + 72, club + 84)):
        s.hit('taiko', 0, t, 20, k('E2'), 66 + 3 * i, -0.1)
    shaker(s, club, 8, 62, 16)
    hammer(s, cafe, 96, 'G1', 74, 10, octave=(6, 14))
    beat(s, cafe, 4, 70, hats=False, grow=10)
    running(s, club, 96, 'F#m7', 44, 8, ('harp',))
    running(s, cafe, 96, 'Gmaj9', 56, 8, ('harp',), 'sq2')
    say(s, 'horns', cafe, CROWN, 88, -12, last=100)
    say(s, 'cello', stranger + 24, (('B4', 0, 24), ('B4', 24, 24), ('D5', 48, 24)), 84, -12)
    say(s, 'cello', club + 24, (('C#5', 0, 24), ('C#5', 24, 24), ('E5', 48, 24)), 90, -12)
    # GutsMan
    hammer(s, guts, 96, 'A1', 84, 14, octave=(6, 14))
    beat(s, guts, 4, 82, hats=False, grow=14)
    running(s, guts, 96, 'A', 66, 12, ('harp', 'saw'), 'sq2')
    strings(s, guts, 96, 'A', 78)
    hold(s, 'horns', guts + 12, 84, 'E4 A4', 84, 0.2)
    strings(s, blow, STRIKE - blow, 'Asus', 92)
    hammer(s, blow, STRIKE - blow, 'A1', 96, 8, octave=(3, 7))
    roll(s, blow, STRIKE - blow - 3, 56, 104, 3, 'drums')
    hold(s, 'brass', blow, STRIKE - blow, 'A2 E3 D4 E4', 84, 0.3)
    struck(s, STRIKE, 122, 'A1')
    stab(s, STRIKE, 'A', 116, 30, ('brass', 'bones', 'short'))
    roll(s, STRIKE + 24, end - STRIKE - 27, 50, 112, 3, 'drums')
    strings(s, STRIKE + 12, end - STRIKE - 14, 'A', 84)


def rest(s):
    a, stop = AT['train'], AT['light']
    cuts = [AT[n] for n in ('train', 'lamp', 'spirits', 'fire', 'cartridges', 'capsule', 'starfish', 'keynote', 'dream')]
    chords = ('Bm7', 'Bm7', 'Gmaj9', 'Asus', 'Em7', 'A', 'Bm7', 'D/F#', 'Asus')         # (it stops on the chord that asks)
    for t, to, chord in zip(cuts, cuts[1:] + [stop], chords):
        hammer(s, t, to - t, CHORDS[chord][0], 98, 4, octave=(3, 6, 11, 14))
        running(s, t, to - t, chord, 88, 6, ('harp', 'saw'), 'sq2', 0.6)
        strings(s, t, to - t, chord, 92)
        stab(s, t, chord, 108, 14, ('brass', 'short'))
        hold(s, 'bones', t, to - t - 2, CHORDS[chord][1], 88, 0.2)
        s.hit('taiko', 0, t, 30, k(CHORDS[chord][0]), 98, -0.1)
    beat(s, a, (stop - a) // 24, 104, grow=10)
    struck(s, a, 118, 'B1')
    s.hit('drums', 0, AT['cartridges'], 120, 49, 100, 0.2)
    # the whole tune, twice as fast, and the last bar holds on to what it asks
    for i, tune in enumerate((CALL, ANSWER, LIFT, CROWN)):
        t = a + 96 * i
        say(s, 'horns', t, tune, 104, stretch=0.5, last=112)
        say(s, 'violins2', t, tune, 100, 12, stretch=0.5, last=112)
        say(s, 'cello', t, tune, 108, -12, stretch=0.5, last=112)
        square(s, 'sq1', t, tune, 104, 12, stretch=0.5)
    dream = AT['dream']
    for t, note, n in ((dream, 'D5', 48), (dream + 48, 'E5', stop - dream - 50)):
        s.hit('horns', 0, t, n, k(note), 108, 0.2)
        s.hit('violins2', 0, t, n, k(note) + 12, 104, 0.2)
        s.hit('cello', 0, t, n, k(note) - 12, 108, -0.2)
    roll(s, stop - 48, 45, 60, 112, 3, 'drums')
    # a small light, and nothing else
    for frame, note, vel in ((10, 'A5', 60), (26, 'F#5', 52), (31, 'D5', 44)):
        s.hit('celesta', 0, on('light', frame), 90, k(note), vel, 0.0)
        s.hit('piano', 0, on('light', frame), 90, k(note), vel - 14, 0.0)
    fall, title = AT['deep'], AT['title']
    roll(s, fall, title - fall - 9, 26, 104, 3, 'timp', 'A1')
    roll(s, fall + 24, title - fall - 33, 24, 108, 3, 'drums')
    hold(s, 'trem', fall, title - fall - 9, 'A2 E3 D4 G4', 96, 0.4)


def name(s):
    title, five, end = AT['title'], AT['five'], AT['end']
    struck(s, title, 124, 'D1')
    s.hit('timp', 0, title, 90, k('D2'), 118)
    hold(s, 'low', title, 120, 'D2 A2 D3', 104, 0.2)
    hold(s, 'bones', title, 60, 'D2 A2 D3', 104, 0.2)
    hold(s, 'horns', title, 120, 'D3 A3 F#4', 96, 0.3)
    hold(s, 'choir', title, 150, 'D4 F#4 A4', 100, 0.35)
    hold(s, 'pad', title + 24, five - title + 60, 'D2 A2 E3', 52, 0.2)
    hold(s, 'violins', title + 60, five - title - 66, 'D5 A5', 74, 0.3)
    say(s, 'piano', title + 84, ANSWER, 74, last=110)
    hold(s, 'piano', title + 84, 160, 'D3 A3', 44, 0.1)
    said = on('five', 592)
    say(s, 'box', said, ANSWER, 78, 12, stretch=0.75, last=140)
    hold(s, 'piano', end, 150, 'D2 A2 E3 F#3', 48, 0.15)
    hold(s, 'violas', end, 130, 'F#3 A3', 40, 0.2)
    s.hit('piano', 0, end + 30, 120, k('A5'), 38, 0.1)


def arrangement():
    s = Score()
    for part in (night, down, friends, rest, name):
        part(s)
    return s


# ---- what swells, and how loud the whole is ----
SWELLS = {
    'pad': swell([(0, 0), (AT['night'], 70), (AT['late'], 96), (AT['quake'], 84), (AT['wake'], 40), (AT['jack-in'], 110), (AT['window'], 84),
                  (AT['ringing'], 70), (AT['title'], 40), (AT['title'] + 96, 100), (AT['five'], 100), (AT['end'], 60)]),
    'trem': swell([(AT['quake'], 30), (on('quake', 980), 112), (AT['wall'], 64), (AT['line'], 112), (AT['unknown'], 24), (AT['gone'], 100),
                   (AT['deep'], 24), (AT['title'], 112)]),
    'low': swell([(AT['wall'], 40), (AT['line'], 120), (AT['jack-in'], 70), (FACE, 100), (AT['galaxy'], 122), (AT['window'], 80), (AT['unknown'], 50),
                  (AT['gone'], 110), (AT['nine'], 90), (AT['roll'], 100), (AT['stranger'], 104), (AT['train'], 122), (AT['title'], 122),
                  (AT['title'] + 120, 40)]),
    'violins': swell([(AT['wake'], 20), (AT['jack-in'], 96), (AT['jack-in'] + 96, 60), (AT['galaxy'] - 20, 118), (AT['galaxy'], 116),
                      (AT['window'], 74), (AT['roll'], 70), (AT['roll'] + 150, 122), (AT['stranger'], 80), (AT['hammer'], 112), (AT['train'], 122),
                      (AT['light'], 122), (AT['title'], 40), (AT['title'] + 130, 100), (AT['five'], 44)]),
    'violins2': swell([(AT['galaxy'], 118), (AT['nebula'], 110), (AT['roll'], 90), (AT['roll'] + 130, 124), (AT['stranger'], 110), (AT['train'], 124)]),
    'violas': swell([(AT['wake'], 30), (AT['jack-in'], 90), (AT['galaxy'], 118), (AT['window'], 70), (AT['unknown'], 24), (AT['gone'], 112),
                     (AT['nine'], 84), (AT['roll'], 90), (AT['roll'] + 150, 120), (AT['stranger'], 96), (AT['train'], 120), (AT['end'], 96),
                     (AT['end'] + 130, 50)]),
    'horns': swell([(FACE, 60), (AT['galaxy'] - 20, 118), (AT['galaxy'], 116), (AT['window'], 80), (AT['roll'], 100), (AT['gutsman'], 80), (AT['hammer'], 120),
                    (AT['title'], 118), (AT['title'] + 110, 30)]),
    'choir': swell([(AT['galaxy'], 100), (AT['galaxy'] + 96, 122), (AT['window'], 60), (AT['roll'], 70), (AT['roll'] + 150, 124), (AT['stranger'], 60), (AT['title'] - 1, 60),
                    (AT['title'], 118), (AT['title'] + 150, 24)]),
    'bones': swell([(AT['quake'], 70), (AT['wall'], 110)]),
    'brass': swell([(AT['hammer'], 60), (STRIKE - 2, 122), (STRIKE, 120)]),
}


def sounds(o):
    """The picture's own sounds: when, what, how loud, how far away."""
    def t(tick):
        return seconds(tick)
    line, title = AT['line'], AT['title']
    out = [
        (t(18), o.pulse(0.7, 86, 0.12), -38, 0.8),                              # the line, in the black
        (t(0), o.air(seconds(AT['quake']) + 1.0), -52, 0.0),
        (t(AT['night'] + 100), o.typing(seconds(on('late', 583) - AT['night'] - 100), stops=((2.9, 3.35),)), -36, 0.25),
        (t(AT['quake'] - 40), o.cut(o.rumble(seconds(line - AT['quake'] + 40) + 1.2, rise=0.3), seconds(line - AT['quake'] + 40)), -27, 0.1),
        (t(line - 90), o.rush(seconds(94), 300, 6000, peak=0.98), -27, 0.4),
        (t(line), o.power_down(2.6), -25, 0.5),
        (t(line + 1), o.pulse(0.5, 93, 0.07), -33, 0.9),
        (t(line + 20), o.air(seconds(AT['wake'] - line - 20), seed=91, low=120, high=700), -50, 0.0),
        (t(AT['wake'] + 1), o.ring(1), -39, 0.35),
        (t(on('wake', 420)), o.ring(1), -36, 0.35),
        (t(AT['plug'] + 6), o.rush(seconds(PLUG - AT['plug'] - 4), 500, 7000, seed=54, peak=0.97), -29, 0.3),
        (t(FACE), o.rush(seconds(AT['galaxy'] - FACE), 260, 5200, seed=57, peak=0.94), -25, 0.3),
        (t(AT['ringing'] + 4), o.ring(1, (81, 86)), -30, 0.5),
        (t(AT['ringing'] + 48), o.ring(1, (81, 86)), -36, 0.6),
        (t(AT['unknown']), o.cut(o.deep(seconds(AT['gone'] - AT['unknown']) + 1.0, 26, swells=0.2), seconds(AT['gone'] - AT['unknown'])), -29, 0.1),
        (t(AT['roll'] - 20), o.rush(seconds(70), 600, 5000, seed=63, peak=0.6), -42, 0.5),
        (t(AT['deep']), o.rush(seconds(title - AT['deep']), 240, 7500, seed=71, peak=0.985), -21, 0.3),
        (t(title), o.boom(5.0, 36.7), -8.5, 0.22),
        (t(title + 20), o.deep(seconds(FRAMES - title) - 0.4, 26, swells=0.36), -37, 0.15),
        (t(title + 78), o.pulse(0.9, 86, 0.16), -42, 0.9),
    ]
    for i, at in enumerate(DARK):
        out.append((t(at), o.breaker(41 + i, 66 - 3 * i), (-27, -33, -29, -33, -31, -26)[i], 0.6))
    return out


def shut(tick, back, much=-30.0):
    """The hall let down at a tick, and open again `back` ticks later."""
    return [(seconds(tick - 1), 0.0), (seconds(tick + 5), much), (seconds(tick + back) - 0.05, much), (seconds(tick + back), 0.0)]


HALL = dict(HALL, shut=[(0.0, 0.0), *shut(AT['line'], 20, -18.0), *shut(AT['ringing'], 40, -12.0), *shut(AT['gone'], 24), *shut(AT['light'], 40, -26.0)])
LEVEL = [(seconds(t), db) for t, db in (
    (0, 1.0), (AT['quake'], 1.0), (AT['wall'], -1.0), (AT['line'], -2.5), (AT['out'], 0.0), (AT['jack-in'], 0.0), (AT['plug'], -2.0), (AT['galaxy'], -2.8),
    (AT['window'], -1.0), (AT['unknown'], 0.0), (AT['nine'], -1.0), (AT['roll'], -2.0), (AT['stranger'] - 30, -3.5), (AT['stranger'], -0.8),
    (AT['hammer'], -1.8), (AT['train'], -4.6), (AT['light'] - 1, -4.2), (AT['light'] + 10, 2.0), (AT['deep'], 0.0), (AT['title'] - 12, -3.0),
    (AT['title'] - 1, -3.0), (AT['title'], 0.0), (AT['end'], 0.0), (FRAMES - 70, -2.0), (FRAMES - 3, -40.0))]
