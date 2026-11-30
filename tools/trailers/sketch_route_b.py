"""Sketch B for 0.25.0, "Weighed": nine bars for the owner's ear, not a
cut. A tune of its own on the house band (house_music.py: 0.17.0's, in the
manner of BN5's "Virus Busting", song 0x15; its habits in
sketch_bust_lib.py), none of 0x15's notes nor 0.17.0's, 0.22.0's nor
0.24.0's:
the hook weighs a choice, rocking low between D-flat and B-flat, each turn
shorter than the last (18, 12, 12, 6 ticks), then takes it: a leap of a
sixth up to G, held, and down C minor's notes; the answer is an arch
that comes to rest on D-flat, and the cadence weighs wider, a fourth on
the Lydian chord (D-sharp, A-sharp), and takes the same G: the dark one,
the risked way (the Undernet, a dark layer), the band's drive under a
brooding lead.

The highs are held down, on the owner's word for this release (30
November 2026: "try this time not to let the highs peak so much in the
music. I love the other parts though"; sketch_route_lib.py, what made the
peaks and what was turned down): this tune on the house band as it stood
read 6.0% of its energy above 3 kHz (music_check.py) and here 4.2%; its
loudest 20 ms above 3 kHz -21.7 dB against full scale and here -24.0,
above 6 kHz -23.0 and -26.7.

    python3 tools/trailer_music.py OUT.wav --piece sketch_route_b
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
    'hook': [(0, 18, 'Db5'), (18, 12, 'Bb4'), (30, 12, 'Db5'), (42, 6, 'Bb4'), (48, 30, 'G5'), (78, 6, 'Eb5'),
             (84, 12, 'C5')],
    'answer': [(0, 12, 'C5'), (12, 12, 'Eb5'), (24, 18, 'Ab5'), (42, 6, 'G5'), (48, 18, 'F5'), (66, 6, 'Eb5'),
               (72, 24, 'Db5')],
    'answer2': [(0, 6, 'G5'), (6, 6, 'G5'), (12, 12, 'Eb5'), (24, 24, 'C5'), (48, 12, 'Db5'), (60, 12, 'F5'),
                (72, 18, 'Ab5'), (90, 6, 'F5')],
    'cadence': [(0, 18, 'D#5'), (18, 12, 'A#4'), (30, 12, 'D#5'), (42, 6, 'A#4'), (48, 36, 'G5'), (84, 12, 'D5')],
    'climb': [(0, 18, 'F5'), (18, 6, 'Db5'), (24, 12, 'F5'), (36, 12, 'Ab5'), (48, 18, 'G5'), (66, 6, 'Eb5'),
              (72, 12, 'G5'), (84, 12, 'Bb5')],
    'climb2': [(0, 18, 'C6'), (18, 6, 'Ab5'), (24, 12, 'Bb5'), (36, 12, 'Ab5'), (48, 12, 'G5'), (60, 12, 'Bb5'),
               (72, 24, 'E5')],
    'pickup': [(78, 6, 'F5'), (84, 6, 'Eb5'), (90, 6, 'Eb5')],
    'top': 'F5',
}

BARS = B.bars(B.SKETCH)
BANNER = (2 * 4 * 60 / BPM, 2.9)


def arrangement():
    return R.sketch(TUNE)
