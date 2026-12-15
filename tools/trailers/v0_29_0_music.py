"""Follow Me, 0.29.0. The owner's pick, pair A, 15 December 2026.

The greeting and the dive play in F minor. Stop on the last beat of
the greeting and leave the way open for the Den. Its 12 bars at 112.5
occupy exactly 16 at 150. The little falling call drops an octave and
passes from saw to steel pan. The last two bars turn back towards F
minor. Hand drums hand the pulse back to the band's toms and the same
partner comes in on the downbeat. The two bands share a single mix.

To hear either cue separately, render this piece and cut at HOME and
AWAY (seconds). No tempo effect, sampled recording or ROM sound.
"""
from trailers import house_music as B
from trailer_music import BAR, Score
from trailers import sketch_garden_a as garden
from trailers import sketch_home_a as action
from trailers import sketch_home_lib as H
from trailers import sketch_route_lib as R
from trailers.sketch_route_lib import (BPM, CHORD_SAMPLES, DS_LEVEL, HARDWARE, MIX, REVERB, SOUNDFONT, TAIL)
from trailers.sketch_home_lib import DS_ENV, DS_GAIN, instruments

SEGMENTS = (4, 6, 6, 6, 6)
FORM = B.form(SEGMENTS)
BARS = B.bars(FORM)
START = B.first(FORM, 'segment')
RETURN = B.first(FORM, 'segment', 3)
HOME, AWAY = (bar * 240 / BPM for bar in (START, RETURN))
BANNER = (B.first(FORM, 'segment', 4) * 240 / BPM, 2.9)
BANNER_AUDIO = '3ds/banner-0.29.0.wav'
SAMPLED_PARTS = {k: v + H.SAMPLED_PARTS[k] for k, v in B.SAMPLED_PARTS.items()}
SAMPLED_LEADS = B.SAMPLED_LEADS + H.SAMPLED_LEADS


def shore():
    """The boardwalk, the residents' games and the evolution. A beat
    on the water replaces the full band before the saw re-enters."""
    s = Score()
    chords = H.GARDEN + [('Bbm7', 'Ebsus4'), ('Abmaj7',), ('Dbmaj7', 'Ebsus2'), ('Fm7', 'C')]
    lines = garden.MELODY + (garden.MELODY[2], garden.MELODY[3],
                             'F4/3 F4/1 Ab4/2 F4/2 Bb4/3 Bb4/1 Ab4/2 F4/2',
                             'Ab4/2 C5/3 C5/1 Ab4/2 G4/4 ./4')
    assert len(chords) * BPM == (RETURN - START) * H.BPM
    for i, (harmony, line) in enumerate(zip(chords, lines)):
        H.garden_bar(s, i, harmony, H.line(line), i in (4, 5, 10), i in (3, 5, 9))
    return s


def arrangement():
    # Build the house band's two action segments consecutively so the
    # reprise has its own climb before the full doubled climax.
    band = R.arrangement(B.form(SEGMENTS[3:]), action.TUNE)
    pond = shore()
    at, back = START * BAR, RETURN * BAR

    def join(main, calm, hats=False):
        events = []
        for t, n, *note in main:
            if t < at - 24:
                events.append((t, min(n, at - 24 - t), *note))
            elif t >= at:
                events.append((t + back - at, n, *note))
        # Every garden sixteenth (six ticks) takes eight ticks at band
        # tempo. Scale note ends too, keeping the real gaps between them.
        for t, n, *note in calm:
            tick = at + round(t * BPM / H.BPM)
            end = min(back - 24, at + round((t + n) * BPM / H.BPM))
            if tick < end:
                if hats:
                    note[1] = round(note[1] * 1.24)
                events.append((tick, end - tick, *note))
        return events

    s = Score()
    for ch in s.psg:
        s.psg[ch] = join(band.psg[ch], pond.psg[ch], ch == 'noise')
    s.ds = join(band.ds, pond.ds)
    # A two-note pickup in the new voice. Keep the last eighth empty.
    for t, k in ((72, 'C5'), (78, 'Bb4')):
        s.hit('pan', START - 1, t, 6, k, 87, 0.08)
    B.L.toms(s, RETURN - 1, vel=94)
    pickup = Score()
    B.L.lead(pickup, RETURN - 1, action.TUNE['pickup'], vel=108)
    B.doubled(pickup)
    s.ds.extend(pickup.ds)
    s.psg['sq1'].extend(pickup.psg['sq1'])
    return s
