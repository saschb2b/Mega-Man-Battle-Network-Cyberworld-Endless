"""Sketch B for 0.27.0, "Synchro Pulse": nine bars for the owner's ear, not a
cut. A tune of its own on the house band (house_music.py: 0.17.0's, in the
manner of BN5's "Virus Busting", song 0x15; its habits in
sketch_bust_lib.py), none of 0x15's notes nor 0.17.0's, 0.22.0's, 0.24.0's
nor 0.25.0's:
a heroic, soaring melodic arc for Real Operation's synchro surge and the
3DS's tilted 3D stage: the hook opens high on A-flat, drops to F and leaps
to B-flat, then glides across E-flat 6 (G, F, E-flat, rebounding to G);
the answer rises cleanly through A-flat and B-flat to a sustained F; the
cadence shines on F-sharp and A-sharp over the Lydian Bmaj7 before settling
on Csus2's G.

The highs stay held down through sketch_route_lib.py (the owner's standing
direction from 0.25.0).

    python3 tools/trailer_music.py OUT.wav --piece sketch_op_b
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
    'hook': [(0, 18, 'Ab5'), (18, 6, 'F5'), (24, 12, 'F5'), (36, 12, 'Bb5'), (48, 18, 'G5'), (66, 6, 'F5'),
             (72, 12, 'Eb5'), (84, 12, 'G5')],
    'answer': [(0, 12, 'Ab5'), (12, 12, 'Ab5'), (24, 12, 'G5'), (36, 12, 'Eb5'), (48, 18, 'F5'), (66, 6, 'Ab5'),
               (72, 24, 'F5')],
    'answer2': [(0, 18, 'C5'), (18, 6, 'Eb5'), (24, 12, 'Eb5'), (36, 12, 'G5'), (48, 18, 'Ab5'), (66, 6, 'F5'),
                (72, 24, 'Db5')],
    'cadence': [(0, 18, 'F#5'), (18, 6, 'D#5'), (24, 12, 'D#5'), (36, 12, 'A#5'), (48, 24, 'G5'), (72, 12, 'F5'),
                (84, 12, 'G5')],
    'climb': [(0, 18, 'Db5'), (18, 6, 'F5'), (24, 12, 'F5'), (36, 12, 'Ab5'), (48, 18, 'Bb5'), (66, 6, 'Ab5'),
              (72, 24, 'Bb5')],
    'climb2': [(0, 18, 'C6'), (18, 6, 'Ab5'), (24, 12, 'Ab5'), (36, 12, 'F5'), (48, 18, 'G5'), (66, 6, 'G5'),
               (72, 24, 'E5')],
    'pickup': [(78, 6, 'Eb5'), (84, 6, 'F5'), (90, 6, 'F5')],
    'top': 'G5',
}

BARS = B.bars(B.SKETCH)
BANNER = (2 * 4 * 60 / BPM, 2.9)


def arrangement():
    return R.sketch(TUNE)
