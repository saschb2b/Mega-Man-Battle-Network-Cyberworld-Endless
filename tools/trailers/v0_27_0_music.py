"""0.27.0's music: a tune of its own on the house band (house_music.py),
the fourth piece written to the blueprint (.claude/skills/trailer/
blueprint.md, The music). The band is 0.17.0's: original, in the manner of
BN5's "Virus Busting" (BN5 Team Colonel's song 0x15), none of its notes
nor its chords in their order; its habits, read from the ROM, are in
sketch_bust_lib.py's docstring, and what the band does on each of the
cut's slots in house_music.py's.

On this cut's slots (REAL OPERATION), the band with its highs held down
through sketch_route_lib.py (the owner's standing direction from 0.25.0):
- New 3DS in 3D (the first segment, five bars) is the hook into the climb:
  the hook under the section card, its cadence, the hook again, then the
  climb's two bars up to the major V.
- Cyberworld Map (the second, five bars) is the hook on B-flat minor with
  its second answer, the hook twice more and the cadence.
- Fresh Finish (the third, four bars) is the break: two bars of the drums
  and the stab alone (the drop, with the pickup at its end), then the
  climb's two bars lifting into the climax.
- Real Operation (the last, six bars) is the climax: the hook and its
  answer twice with the saw under the lead, the hook again and its
  cadence; the recap's climb is the release.

The tune is Sketch A ("Slot In", sketch_op_a.py), chosen by the owner on
11 December 2026 ("Go with A").

FORM is the cut's slots in bars, which v0_27_0.py reads: the cold open,
the title, Dad's hello, four segments (a section card and its shots), the
recap, Dad's thanks, the stinger and the end card.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from trailers import house_music as B  # noqa: E402
from trailers import sketch_op_a as SKETCH  # noqa: E402
from trailers import sketch_route_lib as R  # noqa: E402
from trailers.sketch_route_lib import (BPM, CHORD_SAMPLES, DS_ENV, DS_GAIN, DS_LEVEL, HARDWARE, MIX,  # noqa: E402,F401
                                       REVERB, SAMPLED_LEADS, SAMPLED_PARTS, SOUNDFONT, TAIL, instruments)

SEGMENTS = (5, 5, 4, 6)                      # each segment's bars, its section card the first
FORM = B.form(SEGMENTS)
BARS = B.bars(FORM)
TUNE = SKETCH.TUNE
# (the 3DS HOME Menu's banner: the climax's hook)
BANNER = (B.first(FORM, 'segment', len(SEGMENTS) - 1) * 4 * 60 / BPM, 2.9)
BANNER_AUDIO = '3ds/banner-0.27.0.wav'


def arrangement():
    return R.arrangement(FORM, TUNE)
