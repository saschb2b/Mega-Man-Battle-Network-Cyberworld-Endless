"""A guardian offered no program where the run had begun as a played
game (run_new_after_a_trader_save.py's bug): that MegaMan held the old
game's programs on a full board, so the Guardian Data's draft found
nothing that fit beside them and showed only the ExpMemory and the Soul,
and every dealer sold programs he already held (a player's NaviCust on
0.27.0: "nothing new for a long time"). Here the run trades at a Chip
Trader holding twenty programs, is saved, and the next run's boot is
given that checkpoint as its kept state (--dev bootplayed): the new run
must hold none, and the autopilot takes it to HeatMan, whose data must
hold the draft."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from run_new_after_a_trader_save import ARRIVE, START, STEPS as TRADED  # noqa: E402

STEPS = ARRIVE + TRADED[len(ARRIVE):TRADED.index(('expect', 'programs=20')) + 1] + [
    ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet,bootplayed'),
    ('until', 'screen=map', 2000),
    ('expect', 'programs=0'),                 # the bug: the played game's programs, every dealer's stock one he holds
    ('until', 'battle=guardian', 6000),
    ('until', 'screen=reward-pick', 8000),
    ('expect', 'pick=draft'),                 # (the player's: a full board of the played game's, no program fit)
    ('expect', 'hp=200/200'),                 # the run's own MegaMan: 100, and five HPMemory
]
