"""Sketch C for 0.27.0, "Tactical Grid": nine bars for the owner's ear, not a
cut. A tune of its own on the house band (house_music.py: 0.17.0's, in the
manner of BN5's "Virus Busting", song 0x15; its habits in
sketch_bust_lib.py), none of 0x15's notes nor 0.17.0's, 0.22.0's, 0.24.0's
nor 0.25.0's:
a sleek, syncopated SciLab tactical groove in the mid-upper pocket: the
hook sits on D-flat, steps and hops up to F and A-flat on the off-beat,
then snaps down to E-flat and climbs F -> G -> B-flat across E-flat 6; the
answer answers low-to-high in tight steps and rests on C; the cadence
traces Bmaj7's B -> D-sharp -> F-sharp and locks onto Csus2's D and G.

The highs stay held down through sketch_route_lib.py (the owner's standing
direction from 0.25.0).

    python3 tools/trailer_music.py OUT.wav --piece sketch_op_c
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
    'hook': [(0, 12, 'Db5'), (12, 6, 'Db5'), (18, 12, 'F5'), (30, 18, 'Ab5'), (48, 12, 'Eb5'), (60, 6, 'F5'),
             (66, 12, 'G5'), (78, 18, 'Bb5')],
    'answer': [(0, 12, 'G5'), (12, 12, 'Eb5'), (24, 12, 'Eb5'), (36, 12, 'G5'), (48, 12, 'F5'), (60, 12, 'Db5'),
               (72, 24, 'C5')],
    'answer2': [(0, 12, 'Ab5'), (12, 6, 'G5'), (18, 18, 'Eb5'), (36, 12, 'Eb5'), (48, 12, 'F5'), (60, 6, 'F5'),
                (66, 6, 'Ab5'), (72, 24, 'F5')],
    'cadence': [(0, 12, 'B4'), (12, 6, 'B4'), (18, 12, 'D#5'), (30, 18, 'F#5'), (48, 18, 'D5'), (66, 12, 'G5'),
                (78, 18, 'G5')],
    'climb': [(0, 12, 'F5'), (12, 6, 'Eb5'), (18, 12, 'F5'), (30, 18, 'Ab5'), (48, 12, 'G5'), (60, 6, 'F5'),
              (66, 12, 'G5'), (78, 18, 'Bb5')],
    'climb2': [(0, 12, 'Ab5'), (12, 6, 'G5'), (18, 12, 'Ab5'), (30, 18, 'C6'), (48, 12, 'G5'), (60, 12, 'G5'),
               (72, 24, 'E5')],
    'pickup': [(78, 6, 'Bb4'), (84, 6, 'C5'), (90, 6, 'C5')],
    'top': 'F5',
}

BARS = B.bars(B.SKETCH)
BANNER = (2 * 4 * 60 / BPM, 2.9)


def arrangement():
    return R.sketch(TUNE)
