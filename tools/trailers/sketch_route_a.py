"""Sketch A for 0.25.0, "Two ways on": nine bars for the owner's ear, not a
cut. A tune of its own on the house band (house_music.py: 0.17.0's, in the
manner of BN5's "Virus Busting", song 0x15; its habits in
sketch_bust_lib.py), none of 0x15's notes nor 0.17.0's, 0.22.0's nor
0.24.0's:
the hook is a fork: from E-flat one way up the pentatonic (E-flat, F, A-flat,
held) and from the same E-flat the other way down it, the first way's
mirror (E-flat, C, B-flat, held), a question left on the dominant's fifth;
the answer brings the two back together, down from A-flat and up from C to
one F; the cadence takes the way up on the Lydian chord and comes down the
sus chord to its hanging second: the bright one, the ROUTE screen's map as
a tune.

The highs are held down, on the owner's word for this release (30
November 2026: "try this time not to let the highs peak so much in the
music. I love the other parts though"; sketch_route_lib.py, what made the
peaks and what was turned down): this tune on the house band as it stood
read 6.4% of its energy above 3 kHz (music_check.py) and here 4.4%; its
loudest 20 ms above 3 kHz -20.9 dB against full scale and here -23.6,
above 6 kHz -22.3 and -26.2.

    python3 tools/trailer_music.py OUT.wav --piece sketch_route_a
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
    'hook': [(0, 12, 'Eb5'), (12, 6, 'F5'), (18, 24, 'Ab5'), (48, 12, 'Eb5'), (60, 6, 'C5'),
             (66, 18, 'Bb4'), (84, 6, 'C5'), (90, 6, 'Eb5')],
    'answer': [(0, 18, 'Ab5'), (18, 6, 'G5'), (24, 18, 'F5'), (42, 6, 'F5'), (48, 6, 'C5'), (54, 6, 'C5'),
               (60, 12, 'Eb5'), (72, 24, 'F5')],
    'answer2': [(0, 6, 'Bb4'), (6, 6, 'C5'), (12, 12, 'Eb5'), (24, 24, 'G5'), (48, 12, 'Ab5'), (60, 6, 'F5'),
                (66, 6, 'F5'), (72, 24, 'Eb5')],
    'cadence': [(0, 12, 'C#5'), (12, 6, 'D#5'), (18, 24, 'F#5'), (48, 12, 'G5'), (60, 6, 'F5'),
                (66, 30, 'D5')],
    'climb': [(0, 12, 'C5'), (12, 12, 'Eb5'), (24, 24, 'F5'), (48, 12, 'Eb5'), (60, 12, 'Ab5'), (72, 24, 'Bb5')],
    'climb2': [(0, 12, 'F5'), (12, 12, 'Ab5'), (24, 18, 'Bb5'), (42, 6, 'Bb5'), (48, 12, 'C6'), (60, 12, 'G5'),
               (72, 24, 'E5')],
    'pickup': [(78, 6, 'Bb4'), (84, 6, 'Bb4'), (90, 6, 'Db5')],
    'top': 'G5',
}

BARS = B.bars(B.SKETCH)
BANNER = (2 * 4 * 60 / BPM, 2.9)


def arrangement():
    return R.sketch(TUNE)
