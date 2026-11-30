"""Sketch C for 0.25.0, "Where the lines meet": nine bars for the owner's ear, not a
cut. A tune of its own on the house band (house_music.py: 0.17.0's, in the
manner of BN5's "Virus Busting", song 0x15; its habits in
sketch_bust_lib.py), none of 0x15's notes nor 0.17.0's, 0.22.0's nor
0.24.0's:
the hook is the map's two lines: one comes down from B-flat (B-flat,
A-flat), one comes up from E-flat (E-flat, F), a note of each in turn, a
wedge that closes on one G, held, and parts again (B-flat above, E-flat
below); the answer starts on that G and opens the wedge before it
settles on F; the cadence closes it on the Lydian
chord, whose F-sharp and G-sharp step from either side into the sus
chord's G, and falls a fifth to its root, the guardian's door: the
playful one, wide leaps over the band's run.

The highs are held down, on the owner's word for this release (30
November 2026: "try this time not to let the highs peak so much in the
music. I love the other parts though"; sketch_route_lib.py, what made the
peaks and what was turned down): this tune on the house band as it stood
read 6.7% of its energy above 3 kHz (music_check.py) and here 4.6%; its
loudest 20 ms above 3 kHz -21.1 dB against full scale and here -23.4,
above 6 kHz -22.6 and -26.1.

    python3 tools/trailer_music.py OUT.wav --piece sketch_route_c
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
    'hook': [(0, 12, 'Bb5'), (12, 12, 'Eb5'), (24, 6, 'Ab5'), (30, 18, 'F5'), (48, 24, 'G5'), (72, 12, 'Bb5'),
             (84, 12, 'Eb5')],
    'answer': [(0, 18, 'G5'), (18, 6, 'Ab5'), (24, 12, 'F5'), (36, 12, 'Bb5'), (48, 12, 'Eb5'), (60, 12, 'Ab5'),
               (72, 24, 'F5')],
    'answer2': [(0, 12, 'C5'), (12, 12, 'G5'), (24, 6, 'Eb5'), (30, 18, 'Ab5'), (48, 12, 'F5'), (60, 12, 'Db5'),
                (72, 24, 'Eb5')],
    'cadence': [(0, 12, 'A#5'), (12, 12, 'D#5'), (24, 6, 'G#5'), (30, 18, 'F#5'), (48, 18, 'G5'), (66, 6, 'G5'),
                (72, 24, 'C5')],
    'climb': [(0, 12, 'Db5'), (12, 6, 'Ab5'), (18, 6, 'Ab5'), (24, 24, 'F5'), (48, 12, 'Eb5'), (60, 6, 'Bb5'),
              (66, 6, 'Bb5'), (72, 24, 'G5')],
    'climb2': [(0, 12, 'F5'), (12, 6, 'C6'), (18, 6, 'C6'), (24, 24, 'Ab5'), (48, 12, 'Bb5'), (60, 6, 'G5'),
               (66, 30, 'E5')],
    'pickup': [(78, 6, 'F5'), (84, 6, 'G5'), (90, 6, 'Ab5')],
    'top': 'Ab5',
}

BARS = B.bars(B.SKETCH)
BANNER = (2 * 4 * 60 / BPM, 2.9)


def arrangement():
    return R.sketch(TUNE)
