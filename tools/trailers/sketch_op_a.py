"""Sketch A for 0.27.0, "Slot In": nine bars for the owner's ear, not a
cut. A tune of its own on the house band (house_music.py: 0.17.0's, in the
manner of BN5's "Virus Busting", song 0x15; its habits in
sketch_bust_lib.py), none of 0x15's notes nor 0.17.0's, 0.22.0's, 0.24.0's
nor 0.25.0's:
the hook uses Battle Network's classic double-struck sixteenth command before
a leap: two F's snapping up to A-flat, stepping down to F and E-flat, then
two G's punching up to B-flat and back to G over E-flat 6 — crisp, urgent,
like slotting Battle Chips in Real Operation. The answer replies from G up
to A-flat and falls through E-flat to F; the cadence hits the Lydian Bmaj7
with doubled D-sharps up to F-sharp and resolves onto Csus2's G and D.

The highs stay held down through sketch_route_lib.py (the owner's standing
direction from 0.25.0: keep the highs from peaking while keeping the rest
of the house band intact).

    python3 tools/trailer_music.py OUT.wav --piece sketch_op_a
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from trailers import house_music as B  # noqa: E402
from trailers import sketch_route_lib as R  # noqa: E402
from trailers.sketch_route_lib import (BPM, CHORD_SAMPLES, DS_ENV, DS_GAIN, DS_LEVEL, HARDWARE, MIX,  # noqa: E402,F401
                                       REVERB, SAMPLED_LEADS, SAMPLED_PARTS, SOUNDFONT, TAIL, instruments)

# a bar is 96 ticks; (tick, ticks, note)
TUNE = {
    'hook': [(0, 6, 'F5'), (6, 6, 'F5'), (12, 18, 'Ab5'), (30, 6, 'Ab5'), (36, 6, 'F5'), (42, 6, 'Eb5'),
             (48, 6, 'G5'), (54, 6, 'G5'), (60, 18, 'Bb5'), (78, 18, 'G5')],
    'answer': [(0, 12, 'G5'), (12, 6, 'G5'), (18, 18, 'Bb5'), (36, 12, 'G5'), (48, 6, 'F5'), (54, 6, 'F5'),
               (60, 12, 'Ab5'), (72, 24, 'F5')],
    'answer2': [(0, 12, 'Eb5'), (12, 6, 'Eb5'), (18, 18, 'G5'), (36, 12, 'Bb5'), (48, 12, 'F5'), (60, 6, 'F5'),
                (66, 6, 'Eb5'), (72, 24, 'Db5')],
    'cadence': [(0, 6, 'D#5'), (6, 6, 'D#5'), (12, 18, 'F#5'), (30, 6, 'F#5'), (36, 12, 'D#5'),
                (48, 6, 'G5'), (54, 6, 'G5'), (60, 18, 'G5'), (78, 18, 'D5')],
    'climb': [(0, 12, 'F5'), (12, 6, 'F5'), (18, 18, 'Ab5'), (36, 12, 'F5'), (48, 12, 'G5'), (60, 6, 'G5'),
              (66, 6, 'Ab5'), (72, 24, 'Bb5')],
    'climb2': [(0, 12, 'Ab5'), (12, 6, 'Ab5'), (18, 18, 'C6'), (36, 12, 'Ab5'), (48, 12, 'G5'), (60, 6, 'G5'),
               (66, 6, 'F5'), (72, 24, 'E5')],
    'pickup': [(78, 6, 'C5'), (84, 6, 'Eb5'), (90, 6, 'Eb5')],
    'top': 'Ab5',
}

BARS = B.bars(B.SKETCH)
BANNER = (2 * 4 * 60 / BPM, 2.9)


def arrangement():
    return R.sketch(TUNE)
