"""What 0.25.0's three sketches and its piece share (sketch_route_a, _b and
_c, v0_25_0_music.py; not a piece of its own): the house band
(house_music.py) as it is, its notes, its parts and its groove untouched,
with its highs held down. The owner, of 0.25.0's music (30 November 2026):
"try this time not to let the highs peak so much in the music. I love the
other parts though."

What made the peaks, measured on sketch A played by the house band as it
stood (each part's energy above 3 kHz and above 6 kHz by the bar and at
the mix's loudest 20 ms, before the limiter):
- the crash, on the second noise channel (`fx`): 23% of the energy above
  3 kHz, 29% of that above 6 kHz, and the loudest part in every one of the
  mix's eight loudest moments up there (the heads of bars 1, 2, 4 and 8);
- the hats, the open ones above all (one on every "and", ringing 6 ticks):
  37% above 3 kHz, 46% above 6 kHz, as loud as the crash where the first
  open hat falls into the crash's tail (tick 12 of a crash's bar), which
  was the loudest moment of all; a GBA has one noise channel and would
  play one of the two;
- the squares doubling the lead and the backing: 13% and 7% above 3 kHz.
The samples (the guitar's stab, the saw, the xylophone, the drums) are
18% together: MP2K mixes them at 13379 Hz, and they are left as they were.

So, here and nowhere else (house_music.py and every older piece render as
before):
- the crash 4 dB down (`fx` 0.08 to 0.05);
- the hats 1.6 dB down (`noise` 0.12 to 0.10), the open hats two of the
  channel's sixteen levels softer (9 to 7), and every hat that falls in a
  crash's first half bar at six tenths: no two accents of the noise
  channels on one tick;
- the lead's square softer from B-flat 5 up (velocity 14 less: level 14 to
  12), and the tunes written to stay under C6 but for a climb's one or
  two notes. The squares' levels stay: they are steady, not peaks, and
  they are what reads as a GBA.

The numbers (sketch A; music_check.py's "highs above 3 kHz" and
.build/rel025-music/highs.py's peak, the loudest 20 ms above 3 kHz against
the mix's mean power) are in each sketch's docstring.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from trailer_music import key  # noqa: E402
from trailers import house_music as B  # noqa: E402
from trailers import sketch_vb_lib as V  # noqa: E402
from trailers.house_music import (BPM, CHORD_SAMPLES, DS_ENV, DS_GAIN, DS_LEVEL, HARDWARE,  # noqa: E402,F401
                                  REVERB, SAMPLED_LEADS, SAMPLED_PARTS, SOUNDFONT, TAIL, instruments)

# (the house's but for the two noise channels: hats 0.12, fx 0.08 there)
MIX = (('lead', ('sq1',), 0.10), ('arp', ('sq2',), 0.14), ('bass', ('wave',), 0.12),
       ('hats', ('noise',), 0.10), ('fx', ('fx',), 0.05))
OPEN_HAT = 0.75                 # an open hat's velocity (80 to 60: level 9 to 7 of 15)
UNDER_CRASH = 0.6               # a hat's while a crash's first half bar sounds
CRASH_BAR = 48                  # (ticks: the crash's own length in the kit)
LEAD_TOP = key('Bb5')           # from here up the lead's square is softer
LEAD_SOFT = 14


def tamed(s):
    """the house band's score with its highs held down (the docstring):
    the hats' velocities and the lead's square's top notes; the notes,
    their places and their lengths stay"""
    crashes = [t for t, n, k, vel, o in s.psg['fx'] if o.get('env') == V.CRASH['env']]
    noise = []
    for t, n, k, vel, o in s.psg['noise']:
        if o.get('env') == V.OPEN['env']:
            vel = round(vel * OPEN_HAT)
        if any(c <= t < c + CRASH_BAR for c in crashes):
            vel = round(vel * UNDER_CRASH)
        noise.append((t, n, k, vel, o))
    s.psg['noise'] = noise
    s.psg['sq1'] = [(t, n, k, vel - LEAD_SOFT if k >= LEAD_TOP else vel, o) for t, n, k, vel, o in s.psg['sq1']]
    return s


def sketch(tune):
    """house_music.sketch's nine bars, the highs held down"""
    return tamed(B.sketch(tune))


def arrangement(slots, tune):
    """house_music.arrangement's piece, the highs held down"""
    return tamed(B.arrangement(slots, tune))
