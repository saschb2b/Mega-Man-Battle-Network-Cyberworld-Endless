"""Follow Me, 0.29.0. The owner's pick, pair A, 15 December 2026.

The greeting and the dive play in F minor. Stop on the last beat of
the greeting and leave the way open for the Den. Its 15 bars at 112.5
occupy exactly 20 at 150. The little falling call drops an octave and
passes from saw to steel pan. The last two bars turn back towards F
minor. Hand drums hand the pulse back to the band's toms and the same
partner comes in on the downbeat. The two bands share a single mix.

After the card, the pond's celesta repeats the call an octave lower.
Two strings start a fifth apart. As the picture tears, the fifth
falls flat against a rising root. Cut them off before they settle.

To hear either cue separately, render this piece and cut at HOME and
AWAY (seconds). No tempo effect, sampled recording or ROM sound.
"""
import trailer_soundfont as sf
from trailer_music import BAR, Score
from trailers import house_music as B
from trailers import sketch_garden_a as garden
from trailers import sketch_home_a as action
from trailers import sketch_home_lib as H
from trailers import sketch_route_lib as R
from trailers.sketch_route_lib import (BPM, CHORD_SAMPLES, DS_LEVEL, HARDWARE, MIX, REVERB, SOUNDFONT)

HOME_BARS = (3, 5, 6, 6)
AWAY_BARS = (5, 6, 6)
SEGMENTS = HOME_BARS + AWAY_BARS
FORM = B.form(SEGMENTS)
BARS = B.bars(FORM)
# Video frames from the end of the three-bar card. Two ticks per frame.
RIFT_IN, RIFT_TEAR, RIFT_OUT = 12, 46, 72
TAIL = 3.0
START = B.first(FORM, 'segment')
RETURN = B.first(FORM, 'segment', len(HOME_BARS))
HOME, AWAY = (bar * 240 / BPM for bar in (START, RETURN))
BANNER = (B.first(FORM, 'segment', -1) * 240 / BPM, 2.9)
BANNER_AUDIO = '3ds/banner-0.29.0.wav'
SAMPLED_PARTS = {k: v + H.SAMPLED_PARTS[k] for k, v in B.SAMPLED_PARTS.items()}
SAMPLED_LEADS = B.SAMPLED_LEADS + H.SAMPLED_LEADS
DS_ENV = dict(H.DS_ENV, string=(5, 0, 255, 156))
DS_GAIN = dict(H.DS_GAIN, string=0.46)


def instruments():
    # The band's strings, one note at a time so each bank can slide.
    return dict(H.instruments(), string=sf.instrument(48, [53], 2.4))


def after_card(s):
    # Let the last chord end early. Only the head of Follow Me remains.
    s.hit('pad_m', BARS - 1, 0, 42, 'F3', 72, -0.25)
    s.hit('pad', BARS - 1, 0, 42, 'F3', 48, 0.25)
    s.hit('glint', BARS - 1, 0, 21, 'Ab5', 100, -0.36)
    s.hit('glint', BARS - 1, 30, 22, 'F5', 90, 0.36)

    start, tear, cut = 2 * RIFT_IN, 2 * RIFT_TEAR, 2 * RIFT_OUT
    s.hit('glint', BARS, start, 32, 'Ab4', 104, -0.48)
    s.hit('glint', BARS, start + 36, 40, 'F4', 92, 0.48, bend=[(0, 0), (26, 0), (40, -0.6)])
    for pitch, side, slide in [('F3', -0.68, 0.32), ('C4', 0.68, -1.35)]:
        s.hit('string', BARS, start, cut - start, pitch, 78, side,
              bend=[(0, 0), (tear - start, 0), (cut - start, slide)])
    # A breath drawn in, a single crack, then the floor drops away.
    s.note('fx', BARS, tear - 24, 24, 0, sweep=(420, 12000), ramp=(0, 6))
    s.note('fx', BARS, tear, 11, 0, sweep=(66000, 540), ramp=(11, 0))
    s.hit('finger', BARS, tear, cut - tear, 'F2', 122, bend=[(0, 0), (9, -1), (cut - tear, -12)])


def shore():
    """The boardwalk, the residents' games and the evolution. A beat
    on the water replaces the full band before the saw re-enters."""
    s = Score()
    chords = H.GARDEN + [('Bbm7', 'Ebsus4'), ('Abmaj7',), ('Dbmaj7', 'Ebsus2'), ('Fm7', 'C')]
    lines = garden.MELODY + (garden.MELODY[2], garden.MELODY[3],
                             'F4/3 F4/1 Ab4/2 F4/2 Bb4/3 Bb4/1 Ab4/2 F4/2',
                             'Ab4/2 C5/3 C5/1 Ab4/2 G4/4 ./4')
    # The board and the log add four bars on the video clock. Give
    # the pan three bars to answer, resolving as we land in the Den.
    chords = chords[:4] + [chords[i] for i in (5, 2, 3)] + chords[4:]
    lines = lines[:4] + tuple(lines[i] for i in (5, 2, 7)) + lines[4:]
    assert len(chords) == len(lines) and len(chords) * BPM == (RETURN - START) * H.BPM
    for i, (harmony, line) in enumerate(zip(chords, lines)):
        H.garden_bar(s, i, harmony, H.line(line), i in (4, 5, 7, 8, 13), i in (3, 6, 8, 12))
    return s


def arrangement():
    # Build the house band's three action segments consecutively so the
    # reprise has its own climb before the full doubled climax.
    band = R.arrangement(B.form(AWAY_BARS), action.TUNE)
    pond = shore()
    at, back = START * BAR, RETURN * BAR
    final_bar = (BARS - 1) * BAR

    def join(main, calm, hats=False):
        events = []
        for t, n, *note in main:
            if t < at - 24:
                events.append((t, min(n, at - 24 - t), *note))
            elif t >= at and t + back - at < final_bar:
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
    after_card(s)
    return s
