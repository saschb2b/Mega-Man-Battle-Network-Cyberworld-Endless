"""A sketch for 0.30.0, "Lifeline", its second round: 0.29.0's tune, "Follow
Me", where the piece itself has 0.17.0's and 0.24.0's. 21 seconds, the
piece's whole way in little: the tune at half its pace on a music box, the
phone with its first three notes, the band out of a PET's speaker and then
at full width, the orchestra behind it, a breath, and the name."""
from trailers import house_music as H
from trailers import lifeline_lib as B
from trailers import sketch_bust_lib as L
from trailers.lifeline_lib import (BAND, BPM, CHORD_SAMPLES, HALL, ORCHESTRA, SAMPLED_LEADS, SAMPLED_PARTS, SOUNDFONT)  # noqa: F401
from trailers.sketch_home_a import TUNE

CALL = ((0, 'Ab5'), (18, 'F5'), (36, 'Eb5'))
T = 'tune'
PLAN = {
    3: ('band', ('Fm9',), (T, 'pickup'), (), None),
    4: ('a', ('Bbm7', 'Eb6'), (T, 'hook'), ('crash', 'climax'), None), 5: ('a', ('Abmaj7', 'Dbmaj7'), (T, 'answer'), ('climax',), None),
    6: ('a', ('Dbmaj7', 'Eb6'), (T, 'hook'), ('climax',), None), 7: ('a', ('Bmaj7', 'Csus2'), (T, 'cadence'), ('climax',), None),
    8: ('b', ('Dbmaj7', 'Ebsus2'), (T, 'climb'), ('crash',), None), 9: ('b', ('Fm7', 'C'), (T, 'climb2'), ('toms',), None),
}
BREATH, NAME = 10 * 96, 11 * 96
BARS, TAIL, LOUD = 13, 0.8, 0.0


def quiet(s, line, chords):
    """A tune's first bar at half its pace on a music box, a chord a bar under it."""
    for i, chord in enumerate(chords):
        B.hold(s, 'warm', 96 * i, 92, chord, 62, 0.3)
    B.tune(s, 'box', 0, line, 84, stretch=2)
    B.whisper(s, 0, line, stretch=2)


def breath(s, at, call, drone):
    """The three notes a long way off, and what falls into the name."""
    for t, name in call:
        s.hit('glock', 0, at + t, 60, B.k(name, 12), 60, 0.2)
        s.hit('celesta', 0, at + t, 60, B.k(name), 66)
    B.hold(s, 'trem', at + 36, 56, drone, 96, 0.4)
    B.roll(s, 'timp', at + 48, 44, 30, 108, drone.split()[0])


def name(s, at, chord, root, horns):
    """The orchestra under the name: one blow, and a chord that opens."""
    B.struck(s, at, 124, root)
    s.hit('cymbals', 0, at, 180, 49, 127, -0.4)
    s.hit('cymbals', 0, at, 180, 57, 124, 0.5)
    B.behind(s, at, 150, chord, 120, violins=True)
    B.hold(s, 'horns', at, 150, horns, 116, 0.3)


def swells(at):
    peaks = ((at - 60, at, 180),)
    return {'choir': B.swelling(92, peaks), 'violas': B.swelling(92, peaks), 'violins': B.swelling(104, peaks), 'low': B.swelling(112, peaks),
            'horns': B.swelling(110, peaks), 'trem': [(at - 60, 34), (at, 127)]}


def heard(o, call, breath_, name_, low):
    """The phone, the air before the name and the hit under it."""
    def t(tick):
        return tick / 60
    beeps = [(t(a), n / 60, key) for a, n, key in B.ringing(0, 0, call)]
    return [(t(192), o.phone(beeps, 1.0), -24, 0.25), (t(240), o.phone(beeps, 1.0), -23, 0.25),
            (t(breath_ + 24), o.rush(t(name_ - breath_ - 24), 240, 7500, seed=71, peak=0.985), -17, 0.3), (t(name_), o.boom(5.0, low), -14, 0.2)]


def levels(band, breath_, name_):
    return [(0, -7.0), (band / 60 - 0.8, -4.0), (band / 60, 0.0), (breath_ / 60, 0.0), (breath_ / 60 + 0.2, -3.0), (name_ / 60 - 0.02, -2.0), (name_ / 60, 4.0),
            (name_ / 60 + 1.6, 2.0), (name_ / 60 + 3.6, -14.0), (name_ / 60 + 3.98, -40.0)]


def arrangement():
    s, b = H.Score(), B.banded(PLAN, {T: TUNE})
    quiet(s, TUNE['hook'], ('Bb1 F3 Ab3 Db4', 'Eb2 G3 Bb3 C4'))
    L.stab(b, 2, ('Fm9',), vel=70)
    for q in range(16):
        b.note('noise', 2, 6 * q, 3, 0, 24 + 3 * q, **L.V.HAT)
    for bar in range(4, 10):
        for j, chord in enumerate(PLAN[bar][1]):
            B.behind(s, 96 * bar + 48 * j, 46, B.PLAIN.get(chord, chord), 96)
        if bar < 8:
            B.tune(s, 'horns', 96 * bar, TUNE[PLAN[bar][2][1]], 104, -12)
    B.struck(s, 96 * 4, 116, 'Bb1')
    breath(s, BREATH, CALL, 'C2 G2 C3 E3 Bb3')
    L.power(b, 0, NAME, 100, 'Db3', vel=118, fall=True)
    b.hit('pad_m', 0, NAME, 150, 'F3', 112, -0.35)
    b.note('sq1', 0, NAME, 110, 'Ab5', 112, **L.LEAD)
    b.note('wave', 0, NAME, 110, 'Db3', 127, **L.HELD)
    b.note('fx', 0, NAME, 96, 0, 122, **L.V.CRASH)
    name(s, NAME, 'Dbmaj7', 'Db1', 'Ab3 F4 Ab4')
    return B.joined(s, b)


SPEAKER = [(191, 0.0), (192, 1.0), (276, 1.0), (288, 0.0)]
SWELLS = swells(NAME)
LEVEL = levels(288, BREATH, NAME)


def sounds(o):
    return heard(o, CALL, BREATH, NAME, 34.6)
