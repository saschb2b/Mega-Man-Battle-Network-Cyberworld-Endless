"""0.25.0's music: a tune of its own on the house band (house_music.py),
the third piece written to the blueprint (.claude/skills/trailer/
blueprint.md, The music). The band is 0.17.0's: original, in the manner of
BN5's "Virus Busting" (BN5 Team Colonel's song 0x15), none of its notes
nor its chords in their order; its habits, read from the ROM, are in
sketch_bust_lib.py's docstring, and what the band does on each of the
cut's slots in house_music.py's.

On this cut's slots (CHOOSE YOUR WAY), the band as it is, the hello the
band's own (three boxes on four bars, no widening):
- The ROUTE screen (the first segment, six bars) is the band's first
  kind, the hook into the climb: the hook under the section card, its
  cadence, the hook and its answer as the ways are listed and the map
  drawn, then the climb's two bars as a way is taken, up to the major V.
- The tournament (the second, five bars) is the hook on a new chord
  (B-flat minor) with its second answer, the hook twice more (the second
  time over D-flat) and the cadence: the groove under the ring.
- The run's setup and the small things (the third, five bars) are the
  break: two bars of the drums and the stab alone, the drop, the pickup
  at its end, one bar of the hook, then the climb.
- MegaMan's forms (the last, six bars) are the climax: the hook and its
  answer twice with the saw under the lead, the hook again and its
  cadence on the last form; the recap's climb is the release.

The highs are held down, on the owner's word for this release (30
November 2026: "try this time not to let the highs peak so much in the
music. I love the other parts though"): the band's notes, parts and
groove are house_music.py's, and sketch_route_lib.py turns down what made
the peaks above 3 kHz, the crash and the hats (what was measured, and
what was changed, in its docstring). The piece on tune A: 5.5% of its
energy above 3 kHz as the house band stood (music_check.py), 3.7% here;
its loudest 20 ms above 3 kHz -21.3 dB against full scale then, -24.0
here; above 6 kHz -22.7 and -26.6.

The tune is one of three sketches for the owner's ear (sketch_route_a,
"Two ways on"; _b, "Weighed"; _c, "Where the lines meet"); `SKETCH` names
the one grown here, and his pick is that one line and a render.

FORM is the cut's slots in bars, which v0_25_0.py reads: the cold open,
the title, Dad's hello, four segments (a section card and its shots), the
recap, Dad's thanks, the stinger and the end card.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from trailers import house_music as B  # noqa: E402
from trailers import sketch_route_a as SKETCH  # noqa: E402  (the owner's pick goes here)
from trailers import sketch_route_lib as R  # noqa: E402
from trailers.sketch_route_lib import (BPM, CHORD_SAMPLES, DS_ENV, DS_GAIN, DS_LEVEL, HARDWARE, MIX,  # noqa: E402,F401
                                       REVERB, SAMPLED_LEADS, SAMPLED_PARTS, SOUNDFONT, TAIL, instruments)

SEGMENTS = (6, 5, 5, 6)                      # each segment's bars, its section card the first
FORM = B.form(SEGMENTS)
BARS = B.bars(FORM)
TUNE = SKETCH.TUNE
# (the 3DS HOME Menu's banner: the climax's hook)
BANNER = (B.first(FORM, 'segment', len(SEGMENTS) - 1) * 4 * 60 / BPM, 2.9)
BANNER_AUDIO = '3ds/banner-0.25.0.wav'


def arrangement():
    return R.arrangement(FORM, TUNE)
