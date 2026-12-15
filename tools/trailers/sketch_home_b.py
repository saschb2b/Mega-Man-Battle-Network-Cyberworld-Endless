"""0.29.0 • Skipping Stones • the call on the house band."""
from trailers import sketch_home_lib as H
from trailers.sketch_route_lib import (CHORD_SAMPLES, DS_LEVEL, HARDWARE, REVERB, SOUNDFONT)
from trailers.sketch_route_lib import (BPM, DS_ENV, DS_GAIN, MIX, SAMPLED_LEADS, SAMPLED_PARTS, TAIL, instruments)

TUNE = {
    'hook': H.line('./1 F5/1 F5/1 Db5/2 F5/1 Ab5/2 ./1 Bb5/1 Bb5/1 G5/2 Eb5/3'),
    'answer': H.line('Eb5/1 G5/2 G5/1 Eb5/2 C5/2 Db5/3 Db5/1 F5/4'),
    'answer2': H.line('Ab5/2 G5/2 Eb5/1 Eb5/1 C5/2 Db5/1 F5/2 F5/1 Ab5/4'),
    'cadence': H.line('./1 F#5/1 F#5/1 D#5/2 B4/3 C5/2 D5/1 D5/1 G5/4'),
    'climb': H.line('F5/1 F5/1 Ab5/3 F5/1 Db5/2 Eb5/1 Eb5/1 F5/3 Bb5/3'),
    'climb2': H.line('Ab5/1 Ab5/1 C6/3 Ab5/1 F5/2 E5/1 E5/1 G5/3 C5/3'),
    'pickup': H.line('./13 G4/1 C5/1 C5/1'),
    'top': 'Ab5',
}
BARS = H.B.bars(H.B.SKETCH)


def arrangement():
    return H.R.sketch(TUNE)
