"""0.29.0 • Lights on the Pier • the answer from the pond."""
from trailers import sketch_home_lib as H
from trailers.sketch_route_lib import (CHORD_SAMPLES, DS_LEVEL, HARDWARE, REVERB, SOUNDFONT)
from trailers.sketch_home_lib import (BARS, BPM, DS_ENV, DS_GAIN, MIX, SAMPLED_LEADS, SAMPLED_PARTS, TAIL, instruments)

MELODY = (
    'Db4/2 Ab4/5 F4/1 Eb4/2 G4/1 G4/1 Bb4/4',
    'Ab4/6 G4/1 Eb4/1 C4/4 ./2 C4/1 C4/1',
    'Db4/2 Ab4/5 F4/1 Eb4/2 Bb4/1 Bb4/1 Ab4/4',
    'G4/2 Ab4/1 Bb4/3 G4/2 Eb4/6 Eb4/1 F4/1',
    'Gb4/3 Gb4/1 Bb4/2 Db5/2 Db5/3 Bb4/1 Ab4/2 Gb4/2',
    'F4/2 Ab4/4 Ab4/1 C5/1 Bb4/3 Bb4/1 G4/4',
    'Db4/2 Ab4/5 F4/1 Eb4/2 G4/1 G4/1 Bb4/4',
    'Ab4/6 G4/1 Eb4/1 Ab4/8',
)


def arrangement():
    return H.garden(MELODY)
