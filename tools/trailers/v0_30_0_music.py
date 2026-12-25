"""0.30.0's music, "Lifeline", laid on its cut (v0_30_0_shots.py) by the
shots' own names, so a shot made longer takes its bars along. The band, the
tunes and who plays what are in lifeline_lib.py; trailer_orchestra.py plays
it, trailer_band.py the band in it.

What it tells, in bars of 96 frames:

    0  the logo: three hits, F A-flat B-flat, the name's letters up a run of eight, and the C
    2  a lab at night: the falling tune at half its pace on a music box
    6  the ground, an alarm in the band's 3+3+2, and all of it cut off; the lights go out on the tune's six notes
   11  Dad rings, out of a PET's little speaker. He jacks in: the C, and the band is let out of the speaker
   13  down, and up the climb to the drop at 16: the falling tune, horns under it
   20  a window at night: the music box again, broken off by a ring that gets no further than its three notes
   24  who keeps calling: the three notes, and nobody there; "I'll stay on the line!" and the climbing tune answers them
   29  the friends; a punch on the climb's last chord
   34  everything the update brings: both tunes at once, one falling and one climbing, and they meet on the C
   38  a dream on the music box; the blows; a stop on a chord that asks
   40  three notes a long way off, and a fall
   42  the name: the C, over a chord that opens instead of closing. Then the falling tune in A-flat major, a lullaby
   46  the maker's note: the lullaby goes on over the cafe's plucked strings, the band's backing softly round it
   50  the end card, and a phone that rings three notes"""
from trailers import house_music as H
from trailers import lifeline_lib as B
from trailers import sketch_bust_lib as L
from trailers.cinema_shots import boxes, seconds, seen
from trailers.lifeline_lib import (BAND, BPM, CALL, CHORD_SAMPLES, CHORDS, FALLS, HALL, ORCHESTRA, PLAIN, RISES, SAMPLED_LEADS, SAMPLED_PARTS,  # noqa: F401
                                   SOUNDFONT, behind, heart, hold, k, ringing, roll, struck, swelling, tune, whisper)
from trailers.v0_30_0_shots import AT, FRAMES, SHOTS

BARS = FRAMES // 96
TAIL = FRAMES / 60 - BARS * 1.6       # (the sound ends with the picture)
LOUD = 0.0
TUNES = dict(falls=FALLS, rises=RISES)
F, R = 'falls', 'rises'
# the band's bars: (its kind, its chords, the lead's line, flags, the saw's line under it)
PLAN = {
    12: ('intro', ('Fm9',), None, (), None), 13: ('band', ('Fm9',), (F, 'pickup'), (), None),
    14: ('b', ('Dbmaj7', 'Ebsus2'), (F, 'climb'), ('crash',), None), 15: ('b', ('Fm7', 'C'), (F, 'climb2'), ('toms',), None),
    16: ('a', ('Bbm7', 'Eb6'), (F, 'hook'), ('crash',), None), 17: ('a', ('Abmaj7', 'Dbmaj7'), (F, 'answer'), (), None),
    18: ('a', ('Gm7b5', 'Eb6'), (F, 'hook'), ('climax',), None), 19: ('a', ('Bmaj7', 'Csus2'), (F, 'cadence'), ('climax',), None),
    24: ('talk', ('Dbmaj7', 'Ebsus2'), None, (), None), 25: ('talk', ('Fm9',), None, (), None), 26: ('talk', ('Dbmaj7', 'Ebsus4'), None, ('lift',), None),
    27: ('a', ('Bbm7', 'Eb6'), (R, 'hook'), ('crash', 'climax'), (F, 'hook')), 28: ('a', ('Abmaj7', 'Dbmaj7'), (R, 'answer'), ('climax', 'toms'), (F, 'answer')),
    29: ('break', ('Fm9',), None, ('crash',), None), 30: ('break', ('Fm9',), (R, 'pickup'), (), None),
    31: ('a', ('Dbmaj7', 'Eb6'), (R, 'hook'), ('crash',), None), 32: ('b', ('Dbmaj7', 'Ebsus2'), (R, 'climb'), (), None),
    33: ('b', ('Fm7', 'C'), (R, 'climb2'), ('toms',), None),
    34: ('a', ('Bbm7', 'Eb6'), (R, 'hook'), ('crash', 'climax'), (F, 'hook')), 35: ('a', ('Abmaj7', 'Dbmaj7'), (R, 'answer'), ('climax',), (F, 'answer')),
    36: ('a', ('Dbmaj7', 'Eb6'), (R, 'hook'), ('crash', 'climax'), (F, 'hook')), 37: ('a', ('Bmaj7', 'Csus2'), (R, 'cadence'), ('climax', 'toms'), (F, 'cadence')),
}
VOICES = dict(late=67, quake=74, wake=67, unknown=77, help=67, hang=67, stay=84, stranger=72, club=72, gutsman=60, endless=77)   # (who speaks: how high its letters tick)
LAN = 81


def on(shot, frame):
    """The tick a shot shows a frame of its take on."""
    return seen(SHOTS, shot, frame)


LIGHTS = [on('out', f) for f in (366, 372, 391, 397, 404, 408)]      # each part of the city as it goes out
CRY = on('quake', 977)
PUNCH = on('hammer', 138)


def opening(s, b):
    """The logo's three parts on the band's 3+3+2, a letter of the name a sixteenth, and the C they lead to."""
    for (t, note), root, chord, vel in zip(CALL, ('Db3', 'Db3', 'Eb3'), ('Dbmaj7', 'Dbmaj7', 'Ebsus2'), (112, 114, 118)):
        b.hit('kick', 0, t, 6, vel=116)
        b.hit('snare', 0, t, 6, vel=104, pan=0.05)
        L.power(b, 0, t, 14, root, vel=vel)
        b.hit(L.H[chord][2], 0, t, 16, L.H[chord][3], vel, -0.2)
        b.note('wave', 0, t, 14, root, 127, **L.BASS)
        b.note('sq1', 0, t, 15, note, 118, **L.LEAD)
        behind(s, t, 16, chord, 98, violins=True)
        hold(s, 'section', t, 14, CHORDS[chord][1], 100, 0.3)
        s.hit('taiko', 0, t, 30, k(root, -12), 108, -0.1)
        s.hit('timp', 0, t, 30, k(root, -12), 100)
    b.note('fx', 0, 0, 40, 0, 112, **L.V.CRASH)
    for i, name in enumerate(('F4', 'Ab4', 'Bb4', 'C5', 'Eb5', 'F5', 'Ab5', 'Bb5')):
        t = 48 + 6 * i
        b.note('sq1', 0, t, 6, name, 100 + 2 * i, **L.LEAD)
        b.note('sq2', 0, t, 6, k(name, -12), 88 + 2 * i, pan=0.5 if i % 2 else -0.5, **L.ARP)
        b.note('wave', 0, t, 5, 'Eb3', 90 + 4 * i, **L.BASS)
        b.hit('snare', 0, t, 6, vel=50 + 8 * i, pan=0.05)
        s.hit('glock', 0, t, 30, k(name, 12), 60 + 4 * i, 0.2)
    b.hit('pad', 0, 48, 46, 'Eb3', 100, -0.3)
    behind(s, 48, 46, 'Ebsus2', 92)
    L.ring(b, 1, 'Fm9', 'C6', 'F2')
    struck(s, 96, 112, 'F1')
    behind(s, 96, 84, 'Fm9', 104, violins=True)
    hold(s, 'horns', 96, 84, 'F3 C4 F4', 100, 0.3)


def lab(s):
    """The tune as a lullaby, a room round it, and a beat's rest before the ground moves."""
    night, late = AT['night'], AT['late']
    for i, chord in enumerate(('Bb1 F3 Ab3 Db4', 'Eb2 G3 Bb3 C4', 'Ab1 Eb3 Ab3 C4', 'Db2 F3 Ab3 Eb4')):
        hold(s, 'warm', night + 96 * i, 92, chord, 62, 0.3)
        s.hit('low', 0, night + 96 * i, 90, k(chord.split()[0]), 50)
    for at, line in ((night, FALLS['hook']), (late, FALLS['answer'])):
        tune(s, 'box', at, line, 84, stretch=2)
        whisper(s, at, line, stretch=2)


def ground(s, b):
    """It shakes; somebody cries out; an alarm climbs until the current goes."""
    quake, wall, cut = AT['quake'], AT['wall'], AT['line'] - 2
    hold(s, 'trem', quake + 6, wall - quake, 'F2 Gb2 C3', 78, 0.4)
    L.power(b, 0, CRY, 44, 'F2', vel=104, fall=True)
    b.hit('kick', 0, CRY, 6, vel=112)
    struck(s, CRY, 92, 'F1', cymbal=False)
    for i, (t, root) in enumerate(((0, 'F2'), (18, 'F2'), (36, 'F2'), (48, 'Gb2'), (66, 'Gb2'), (84, 'Gb2'), (96, 'G2'), (108, 'Ab2'))):
        b.hit('gtr', 0, wall + t, 10, k(root, 12), 84 + 4 * i, 0.3 if i % 2 else -0.3)
        b.hit('kick', 0, wall + t, 6, vel=90 + 3 * i)
        b.note('wave', 0, wall + t, 10, root, 120, **L.BASS)
        s.hit('taiko', 0, wall + t, 20, k(root, -12), 84 + 4 * i, -0.1)
    for i in range((cut - wall) // 6):
        b.hit('mute', 0, wall + 6 * i, 5, k('F2', 12), 40 + 2 * i)
        b.note('noise', 0, wall + 6 * i, 3, 0, 24 + 3 * i, **L.V.HAT)
    for i in range((cut - wall) // 12):
        b.note('sq2', 0, wall + 12 * i, 11, 'F5' if i % 2 else 'B4', 46 + 5 * i, pan=0.6 if i % 2 else -0.6, **L.ARP)
    for t, names, vel in ((0, 'F2 Gb3 Bb3 F4', 84), (48, 'Gb2 Bb3 Db4 Gb4', 94), (96, 'G2 Bb3 Db4 E4 G4', 108)):
        hold(s, 'trem', wall + t, min(48, cut - wall - t), names, vel, 0.4)
    roll(b, 'snare', wall + 72, cut - wall - 72, 40, 112, step=6)


def dark(s):
    """The city's lights, each with a note of the tune; one star; a morning; and a phone."""
    for (_, _, name), at in zip(FALLS['hook'], LIGHTS):
        s.hit('celesta', 0, at, 60, k(name), 74, 0.2)
        s.hit('glock', 0, at, 60, k(name), 60, -0.2)
        s.note('sq1', 0, at, 5, name, 40, duty=0.25, env=(0, 2, 6, 2), pan=-0.1)
    s.hit('glock', 0, AT['stars'] + 24, 60, k('F6'), 48, 0.3)
    six, wake, jack = AT['six'], AT['wake'], AT['jack-in']
    hold(s, 'warm', six + 4, jack - six - 8, 'Db3 Ab3 C4 F4', 56, 0.3)
    hold(s, 'trem', wake + 24, jack - wake - 26, 'Eb3 Bb3 F4 Bb4', 70, 0.4)


def speaker(b):
    """What Lan hears of it in bed: the band's intro, out of the PET."""
    L.stab(b, 11, ('Fm9',), vel=70)
    for q in range(16):
        b.note('noise', 11, 6 * q, 3, 0, 24 + 3 * q, **L.V.HAT)


def dive(s, b):
    """He jacks in: the C, and the band at full width; the way down, up the climb, and the drop."""
    jack, white, face, whoa, big = (AT[n] for n in ('jack-in', 'dive', 'face', 'endless', 'galaxy'))
    b.note('sq1', 0, jack, 44, 'C6', 112, **L.LEAD)
    struck(s, jack, 90, 'F1')
    for i, (t, _) in enumerate(CALL):                                 # "Jack in!" "MegaMan," "Execute!!"
        hold(s, 'section', jack + t, 12, 'F3 C4 F4', 92 + 6 * i, 0.3)
        b.hit('kick', 0, jack + t, 6, vel=104 + 4 * i)
    roll(b, 'snare', jack + 72, 24, 60, 108, step=6)
    struck(s, white, 100, 'F1')
    behind(s, white, 94, 'Fm9', 88)
    tune(s, 'horns', white, ((0, 18, 'F4'), (18, 18, 'Ab4'), (36, 12, 'Bb4'), (48, 46, 'C5')), 104)
    for at, chord, vel in ((face, 'Dbmaj7', 86), (face + 48, 'Ebsus2', 92), (whoa, 'Fm7', 96), (whoa + 48, 'C', 104)):
        behind(s, at, 46, chord, vel, violins=at >= whoa)
    tune(s, 'violins', face, FALLS['climb'], 90)
    roll(s, 'timp', big - 36, 30, 50, 108, 'C2')
    struck(s, big, 116, 'Bb1')
    below(s, 16, 4, F, ('hook', 'answer', 'hook', 'cadence'))
    for i, name in enumerate(('F5', 'G5', 'Ab5', 'C6', 'Bb5', 'C6', 'A#5', 'G5')):      # (a line of its own, a note a half bar)
        s.hit('violins', 0, big + 48 * i, 47, k(name), 92, -0.1)


def below(s, first, bars, which, lines, vel=104):
    """The orchestra under a run of the band's bars: their chords, and a tune on the horns, an octave down."""
    for i in range(bars):
        for j, chord in enumerate(PLAN[first + i][1]):
            behind(s, 96 * (first + i) + 48 * j, 46, PLAIN.get(chord, chord), 96)
        s.hit('taiko', 0, 96 * (first + i), 40, k('F1'), 92, -0.1)
        tune(s, 'horns', 96 * (first + i), TUNES[which][lines[i]], vel, -12)


def window(s):
    """The lullaby an octave up. It does not get to its end."""
    at, ring = AT['window'] + 24, AT['ringing']
    for t, chord, n in ((0, 'Ab2 F3 Ab3 Eb4', 94), (96, 'Eb2 Ab3 C4 Eb4', 94), (192, 'Ab2 F3 Ab3 Eb4', 24)):
        hold(s, 'warm', at + t, n, chord, 58, 0.3)
    tune(s, 'box', at, FALLS['hook'], 80, 12, stretch=2)
    whisper(s, at, FALLS['hook'], 30, 0, stretch=2)
    tune(s, 'box', at + 192, FALLS['answer'][:1], 76, 12, stretch=1, last=ring - at - 193)


def nobody(s):
    """A number no one knows: a drone, a heart, and then not even that."""
    at, gone = AT['unknown'], AT['gone']
    hold(s, 'low', at, gone - at - 1, 'F1 C2', 84, 0.2)
    hold(s, 'trem', at + 12, gone - at - 14, 'Gb3 C4 F4', 78, 0.4)
    heart(s, at, 3, 84, 'F1', grow=24)


def friends(s, b):
    """The line across the dark, with both tunes; two bars of the drums alone, a climb, and a punch."""
    line, cafe, guts, punch = AT['roll'], AT['cafe'], AT['gutsman'], PUNCH
    for t, name in CALL:                                               # "I'll stay on the line!"
        b.note('sq1', 26, 48 + t, 16, name, 104, **L.LEAD)
    struck(s, line, 108, 'Bb1')
    below(s, 27, 2, F, ('hook', 'answer'))
    tune(s, 'violins', line, RISES['hook'], 96)
    tune(s, 'violins', line + 96, RISES['answer'], 96)
    L.bass(b, 30, ('Fm9',), 'Dbmaj7')
    for i in range(8):                                                 # the cafe: plucked under the tune
        s.hit('pizz', 0, cafe + 12 * i, 10, k('Db3' if i < 4 else 'Eb3', (0, 12, 7, 12)[i % 4]), 88, 0.1)
    for at, chord, vel in ((guts, 'Dbmaj7', 84), (guts + 48, 'Ebsus2', 92), (guts + 96, 'Fm7', 98), (punch, 'C', 108)):
        behind(s, at, 46, chord, vel, violins=True)
    struck(s, punch, 112, 'C2')
    hold(s, 'section', punch, 20, 'C3 G3 C4 E4', 108, 0.3)
    roll(s, 'timp', punch + 24, 22, 60, 110, 'C2')


def rest(s):
    """Both tunes in full; the back row on every other picture."""
    first = AT['train']
    struck(s, first, 118, 'Bb1')
    below(s, 34, 4, F, ('hook', 'answer', 'hook', 'cadence'), 110)
    for i, line in enumerate(('hook', 'answer', 'hook', 'cadence')):
        tune(s, 'violins', first + 96 * i, RISES[line], 100)
        for j, chord in enumerate(PLAN[34 + i][1]):
            hold(s, 'section', first + 96 * i + 48 * j, 14, CHORDS[chord][1], 100, 0.3)


def dream(s):
    """Nobody but the music box, and somebody who hops over a bench."""
    at, blows = AT['dream'], AT['meteor']
    for i, name in enumerate(('Db4', 'F4', 'Ab4', 'C5', 'Db5', 'F5', 'Ab5', 'C6')):
        s.hit('harp', 0, at + 2 * i, 60, k(name), 62 + 3 * i, 0.2)
    hold(s, 'warm', at, 47, 'Db3 F3 Ab3 Eb4', 70, 0.3)
    hold(s, 'warm', at + 48, blows - at - 54, 'Gb2 F3 Bb3 Db4', 70, 0.3)
    tune(s, 'box', at, FALLS['hook'][:-1], 92, 12)
    whisper(s, at, FALLS['hook'][:-1], 40)
    for t, name in ((12, 'Db3'), (34, 'Ab3'), (48, 'Gb2'), (72, 'Db3')):
        s.hit('pizz', 0, at + t, 12, k(name), 92, 0.1)
    for i, name in enumerate(('C7', 'Ab6', 'F6', 'Db6', 'Bb5', 'F5')):
        s.hit('glock', 0, at + 54 + 6 * i, 40, k(name), 50 - 2 * i, 0.4)


def blows(s, b):
    """Three pictures, two white flashes, and a stop on a chord that asks."""
    at, stop = AT['meteor'], AT['light']
    for t, chord, root, vel in ((0, 'Dbmaj7', 'Db3', 112), (24, 'Dbmaj7', 'Db3', 112), (48, 'Ebsus2', 'Eb3', 116), (72, 'C', 'C3', 122), (84, 'C', 'C3', 124)):
        long = 10 if t >= 72 else 22
        L.power(b, 0, at + t, long, root, vel=vel)
        b.hit(L.H[chord][2], 0, at + t, long, L.H[chord][3], vel, -0.3)
        b.hit('kick', 0, at + t, 6, vel=112)
        b.hit('snare', 0, at + t, 6, vel=108, pan=0.05)
        b.note('wave', 0, at + t, long, root, 127, **L.BASS)
        behind(s, at + t, long, chord, 110, violins=True)
        hold(s, 'section', at + t, long, CHORDS[chord][1], 112, 0.3)
        s.hit('taiko', 0, at + t, 30, k(root, -12), 112, -0.1)
        s.hit('drums', 0, at + t, 90, 49, 96, 0.2)
    b.note('fx', 0, at, 40, 0, 116, **L.V.CRASH)
    for t, n, name in ((0, 12, 'F5'), (12, 12, 'G5'), (24, 12, 'Ab5'), (36, 12, 'Bb5'), (48, 22, 'C6'), (72, 10, 'C6'), (84, 10, 'C6')):
        b.note('sq1', 0, at + t, n, name, 118, **L.LEAD)
    for i in range(12):
        if i not in (0, 4, 8):
            b.hit('snare', 0, at + 6 * i, 6, vel=48 + 5 * i, pan=0.05)
    roll(s, 'drums', at + 48, 24, 60, 108, 'D2')
    assert stop == at + 96


def fall(s):
    """Three notes from a long way off, and then down."""
    light, deep, title = AT['light'], AT['deep'], AT['title']
    for t, name in CALL:
        s.hit('glock', 0, light + 24 + t, 60, k(name, 12), 54, 0.2)
        s.hit('celesta', 0, light + 24 + t, 60, k(name), 62, 0.0)
        s.note('sq1', 0, light + 24 + t, 8, name, 26, duty=0.25, env=(0, 2, 6, 2), pan=-0.1)
    hold(s, 'trem', deep, title - deep - 8, 'C2 G2 C3 E3 Bb3', 96, 0.4)
    roll(s, 'timp', deep + 24, title - deep - 32, 24, 106, 'C2')
    roll(s, 'drums', deep + 36, title - deep - 44, 24, 104, 'D2')


def name(s, b):
    """The C, and under it a chord that opens; two more, and it is A-flat major."""
    at, home = AT['title'], AT['five']
    b.note('fx', 0, at, 96, 0, 122, **L.V.CRASH)
    b.hit('kick', 0, at, 6, vel=120)
    b.hit('snare', 0, at, 6, vel=112)
    L.power(b, 0, at, 88, 'Db3', vel=118, fall=True)
    b.hit('pad_m', 0, at, 94, 'F3', 112, -0.35)
    b.hit('pad_m', 0, at, 94, 'F4', 104, 0.35)
    b.note('sq1', 0, at, 92, 'C6', 112, **L.LEAD)
    b.note('wave', 0, at, 92, 'Db3', 127, **L.HELD)
    struck(s, at, 124, 'Db1')
    s.hit('cymbals', 0, at, 180, 49, 127, -0.4)
    s.hit('cymbals', 0, at, 180, 57, 124, 0.5)
    for t, n, chord, vel in ((0, 94, 'Dbmaj7', 122), (96, 94, 'Ebsus2', 92), (192, home - at - 196, 'Eb6', 74)):
        behind(s, at + t, n, chord, vel, violins=True)
    hold(s, 'violins', at, 94, 'F5 Ab5 C6', 118, 0.4)
    for name_, vel in (('C6', 116), ('C7', 104)):
        s.hit('glock', 0, at, 90, k(name_), vel)
    hold(s, 'horns', at, 94, 'Ab3 F4 C5', 116, 0.3)
    hold(s, 'bones', at, 90, 'Db2 Ab2 Db3', 112, 0.3)
    hold(s, 'section', at, 60, 'Ab3 C4 F4', 112, 0.3)
    hold(s, 'horns', at + 96, 94, 'F3 Bb3 Eb4', 86, 0.3)
    tune(s, 'box', at + 96, ((0, 18, 'F5'), (18, 18, 'Ab5'), (36, 12, 'Bb5'), (48, 60, 'C6')), 88, 0, last=80)      # (what runs along the line)


def lullaby(s):
    """The tune once more, in major, for five more minutes; the band packs up; and a phone."""
    at, home, end = AT['five'], AT['coffee'], AT['end']
    hold(s, 'warm', at, 70, 'Db3 F3 Ab3 Eb4', 62, 0.3)
    hold(s, 'warm', at + 72, home - at - 74, 'Ab2 Eb3 C4 Eb4', 62, 0.3)
    tune(s, 'box', at, FALLS['hook'], 84, 12, stretch=1.5)
    whisper(s, at, FALLS['hook'], 34, 0, stretch=1.5)
    hold(s, 'warm', end + 96, 60, 'Ab2 Eb3 C4 G4', 54, 0.3)


def counter(s, b):
    """Four bars at the cafe's counter: the tune on the music box, and it leaves off before its end."""
    at = AT['coffee']
    for i, (names, line, root) in enumerate((('Abmaj7 Dbmaj7', 'answer', 'Ab2'), ('Bbm7 Eb6', 'hook', 'Bb2'), ('Abmaj7 Dbmaj7', 'answer', 'Ab2'),
                                             ('Bbm7 Eb6', None, 'Bb2'))):
        first, second = names.split()
        L.backing(b, at // 96 + i, (first, second), rest=True, vel=-34)
        for j, chord in enumerate((first, second)):
            hold(s, 'warm', at + 96 * i + 48 * j, 46, CHORDS[PLAIN.get(chord, chord)][1], 50, 0.3)
            low = root if not j else {'Dbmaj7': 'Db3', 'Eb6': 'Eb3'}[second]
            for t, up in ((0, 0), (18, 12), (36, 7)):
                s.hit('pizz', 0, at + 96 * i + 48 * j + t, 12, k(low, up), 80 - 3 * (t > 0), 0.1)
        if line:
            tune(s, 'box', at + 96 * i, FALLS[line], 80, 12)
            whisper(s, at + 96 * i, FALLS[line], 30)


def packed(b):
    """The end card's two bars: the backing alone, softly."""
    first = AT['end'] // 96
    H.end_bar(b, first, ('Dbmaj7', 'Ebsus2'), ())
    L.backing(b, first + 1, ('Ab',), rest=True, vel=-30, until=4)


def arrangement():
    s, b = H.Score(), B.banded(PLAN, TUNES)
    for part in (opening, ground, dive, friends, blows, name, counter):
        part(s, b)
    speaker(b)
    packed(b)
    B.joined(s, b)
    for part in (lab, dark, window, nobody, rest, dream, fall, lullaby):
        part(s)
    return s


SPEAKER = [(AT['wake'] - 1, 0.0), (AT['wake'], 1.0), (AT['jack-in'] - 14, 1.0), (AT['jack-in'], 0.0)]


# (into the drop, the line across the dark, the punch, the run, the blows, and all of the title)
PEAKS = ((AT['endless'], AT['galaxy'], 24), (AT['stay'] + 72, AT['roll'], 24), (AT['gutsman'] + 48, PUNCH, 12), (PUNCH + 36, AT['train'], 12),
         (AT['meteor'], AT['beast'], 48), (AT['title'] - 4, AT['title'], AT['coffee'] - AT['title']))
SWELLS = {**{name: swelling(under, PEAKS, 200) for name, under in dict(choir=92, violas=92, violins=104, low=112, horns=110).items()},
          'trem': [(AT['quake'], 40), (CRY, 118), (AT['wall'], 76), (AT['line'], 127), (AT['wake'] + 24, 30), (AT['jack-in'], 120),
                   (AT['unknown'], 30), (AT['gone'], 116), (AT['deep'], 34), (AT['title'], 127)]}


def sounds(o):
    """The picture's own sounds: when, what, how loud, how far away."""
    def t(tick):
        return seconds(tick)

    def rung(tick, up=0, notes=CALL):
        beeps = [(t(a - tick), n / 60, key) for a, n, key in ringing(tick, up, notes)]
        return o.phone(beeps, 1.0)
    line, title, wake, gone, deep = (AT[n] for n in ('line', 'title', 'wake', 'gone', 'deep'))
    quake, unknown, window_ = AT['quake'], AT['unknown'], AT['window']
    out = [
        (t(166), o.warp(0.55), -25, 0.5),                                                             # he beams out of the title
        (t(AT['night']), o.air(t(quake - AT['night']) + 1.0), -50, 0.0),
        (t(AT['night'] + 40), o.typing(t(AT['late'] - AT['night'] - 40)), -28, 0.25),
        (t(quake - 40), o.cut(o.rumble(t(line - quake + 40) + 1.2, rise=0.3), t(line - quake + 40)), -21, 0.1),
        (t(line - 90), o.rush(t(94), 300, 6000, peak=0.98), -25, 0.4),
        (t(line), o.power_down(2.4), -22, 0.5),
        (t(line + 20), o.air(t(wake - line - 20), seed=91, low=120, high=700), -48, 0.0),
        (t(wake), rung(wake, 12), -24, 0.25),
        (t(wake + 48), rung(wake + 48, 12), -23, 0.25),
        (t(AT['plug']), o.rush(t(AT['dive'] - AT['plug']), 500, 7000, seed=54, peak=0.97), -20, 0.3),
        (t(AT['dive']), o.burst(1.0, 50), -19, 0.3),
        (t(AT['endless']), o.rush(t(96), 260, 5200, seed=57, peak=0.97), -23, 0.3),
        (t(AT['fight']), o.flame(t(52)), -22, 0.25),
        (t(on('strike', 32)), o.burst(0.5, 90, seed=101), -23, 0.25),
        (t(on('strike', 40)), o.burst(1.4, 46, seed=103), -17, 0.3),
        (t(window_), o.crickets(t(AT['ringing'] - window_)), -47, 0.1),
        (t(AT['ringing']), rung(AT['ringing']), -20, 0.3),
        (t(unknown + 24), rung(unknown + 24), -27, 0.6),
        (t(unknown), o.cut(o.deep(t(gone - unknown) + 1.0, 29, swells=0.2), t(gone - unknown)), -23, 0.1),
        (t(AT['help'] + 48), rung(AT['help'] + 48), -27, 0.7),
        (t(AT['hang']), rung(AT['hang'], notes=CALL[:2]), -25, 0.6),
        (t(AT['hang'] + 48), o.phone([(t(24 * i), 0.14, k('Ab4')) for i in range(2)], 1.0), -25, 0.3),      # (nobody: busy)
        (t(AT['stay'] + 48), rung(AT['stay'] + 48), -23, 0.4),
        (t(AT['roll'] - 20), o.rush(t(70), 600, 5000, seed=63, peak=0.6), -27, 0.5),
        (t(PUNCH), o.burst(0.6, 64, seed=105), -18, 0.25),
        (t(PUNCH + 12), o.burst(1.3, 44, seed=107), -17, 0.3),
        (t(on('meteor', 3)), o.burst(0.9, 52, seed=109), -16, 0.3),
        (t(AT['volcano']), o.burst(0.9, 56, seed=111), -17, 0.3),
        (t(on('beast', 134)), o.burst(0.5, 70, seed=113), -17, 0.3),
        (t(on('beast', 143)), o.burst(1.2, 48, seed=115), -15, 0.4),
        (t(deep), o.rush(t(title - deep), 240, 7500, seed=71, peak=0.985), -17, 0.3),
        (t(title), o.boom(5.0, 34.6), -14.0, 0.2),
        (t(title + 20), o.deep(t(AT['coffee'] - title), 25, swells=0.36), -33, 0.15),
        (t(AT['end'] + 120), rung(AT['end'] + 120, 12), -34, 0.5),                                     # (it is for you)
    ]
    for i, at in enumerate(LIGHTS):
        out.append((t(at), o.breaker(41 + i, 66 - 3 * i), (-25, -31, -27, -31, -29, -24)[i], 0.6))
    for shot, first, last, _ in boxes(SHOTS):
        out.append((t(first), o.blips([t(4 * i) for i in range((last - first) // 4 + 1)], VOICES.get(shot.name, LAN)), -32, 0.1))
    return out


def shut(tick, back, much=-30.0):
    """The hall let down at a tick, and open again `back` ticks later."""
    return [(seconds(tick - 1), 0.0), (seconds(tick + 5), much), (seconds(tick + back) - 0.05, much), (seconds(tick + back), 0.0)]


HALL = dict(HALL, shut=[(0.0, 0.0), *shut(AT['line'], 20, -18.0), *shut(AT['ringing'], 40, -14.0), *shut(AT['gone'], 24)])
LEVEL = [(seconds(AT[shot] + more), db) for shot, more, db in (
    ('name', 0, -2.5), ('night', -1, -2.5), ('night', 4, -7.0), ('quake', -24, -7.0), ('quake', 0, -2.0), ('wall', 0, -2.0), ('line', 0, 0.0),
    ('out', 0, -2.0), ('wake', 0, -3.0), ('jack-in', 0, 0.0), ('window', 0, 0.0), ('window', 20, -7.0), ('ringing', -1, -7.0), ('ringing', 0, -2.0),
    ('help', 0, -1.0), ('roll', 0, 0.0), ('dream', 0, 0.0), ('dream', 6, -3.0), ('meteor', -1, -3.0), ('meteor', 0, 0.0), ('light', 12, 0.0),
    ('light', 24, -3.0), ('deep', 0, -2.0), ('title', -1, -2.0), ('title', 0, 4.0), ('title', 96, 2.0), ('five', 0, -5.0), ('coffee', 0, -4.0), ('end', 0, -3.0),
    ('end', 158, -3.0), ('end', 189, -30.0))]
BANNER = (34 * 1.6, 2.9)              # (both tunes at once)
BANNER_AUDIO = '3ds/banner-0.30.0.wav'
