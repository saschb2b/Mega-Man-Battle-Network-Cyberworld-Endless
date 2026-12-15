"""0.29.0 • Lights on the Pier • the call on the house band."""
from trailers import sketch_home_lib as H
from trailers.sketch_route_lib import (CHORD_SAMPLES, DS_LEVEL, HARDWARE, REVERB, SOUNDFONT)
from trailers.sketch_route_lib import (BPM, DS_ENV, DS_GAIN, MIX, SAMPLED_LEADS, SAMPLED_PARTS, TAIL, instruments)

TUNE = {
    'hook': H.line('Db5/2 Ab5/4 Ab5/1 F5/1 Eb5/2 G5/1 G5/1 Bb5/3 G5/1'),
    'answer': H.line('Ab5/4 G5/1 G5/1 Eb5/2 F5/4 F5/1 Eb5/1 Db5/2'),
    'answer2': H.line('G5/1 Ab5/4 G5/1 Eb5/2 F5/2 Ab5/1 Ab5/1 F5/4'),
    'cadence': H.line('B4/2 F#5/4 F#5/1 D#5/1 D5/2 G5/1 G5/1 C5/4'),
    'climb': H.line('Db5/3 Db5/1 F5/2 Ab5/2 Bb5/4 Bb5/1 Ab5/1 F5/2'),
    'climb2': H.line('Eb5/3 Eb5/1 Ab5/2 C6/2 G5/3 G5/1 F5/1 E5/3'),
    'pickup': H.line('./13 Ab4/1 Bb4/1 C5/1'),
    'top': 'Ab5',
}
BARS = H.B.bars(H.B.SKETCH)


def arrangement():
    return H.R.sketch(TUNE)
