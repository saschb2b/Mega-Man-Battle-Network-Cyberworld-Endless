"""The NaviCust programs a run finds beside its guardians' drafts
(docs/game/navicust.md, 2): one in a blue Mystery Data on each of the
Undernet's layers, the same after a CONTINUE and gone once taken; one
beside a Server's three chips, a pick of one of the four; and the draft
before the Undernet, whose Field program answers its poison and ice, as
FlotShoe does poison."""

import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from extras_battler import WIN  # noqa: E402
from programs_net import ARRIVE, board, start  # noqa: E402

HOLDS = 'hp zenny bugfrags chips programs'
UNDERNET = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 3 --run-depth 13 --dev quiet,god'
SERVER = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 1 --run-depth 3 --dev quiet,god,onehit'
PAGED = ('repeat', 'press A; wait 30', 'held=none', 30)
CONTINUE = [
    ('restart', 'CYBERWORLD_STATE_POS=1 --scene title'), ('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'), ('until', 'screen=map', 1200), ('until', 'held=none', 600),
]


def beaten(*then):
    """The Server's battle won, his pick open; then `then`, and the signal quiet."""
    return dict(START=SERVER, STEPS=[
        *ARRIVE, ('keep', HOLDS), ('do', 'by challenge; wait 10'), ('repeat', 'press A; wait 30', 'choice=2/2', 30),
        ('do', 'press LEFT; wait 10; press A; wait 30'), ('until', 'screen=battle', 1800),
        ('until', 'turn>=1', 1200), ('do', 'wait 90; press START; wait 10; press A'), ('until', 'custom>0', 600), ('do', WIN),
        ('repeat', 'press A; wait 10', 'doing=map', 90), ('repeat', 'press A; wait 30', 'pick=server', 40),
        ('until', 'pickready=yes', 300), ('expect', 'pickrows=4'), ('expect', 'offers~chip'), ('expect', 'offers~program'), ('keep', HOLDS), *then,
    ])


def on_poison(put, *then):
    """FlotShoe in the PET, on the board by `put`; a battle whose every panel is poison (battlefield 0x88), 90 frames stood in it."""
    return dict(START=start(11), STEPS=[
        *ARRIVE, *put, ('do', 'foes 01@61 field@88'), ('until', 'turn>=1', 1200), ('expect', 'hp=100/100'),
        ('do', 'wait 90; press START; wait 10; press A'), ('until', 'custom>0', 600), ('do', 'wait 90'), *then,
    ])


TAKEN = [('do', 'press A; wait 30'), PAGED]
MANY = {
    'undernet-data': dict(START=UNDERNET, STEPS=[
        *ARRIVE, ('expect', 'dataprogram~blue there'), ('keep', 'programs chips zenny bluetaken'),
        ('do', 'by program; wait 10; press A; wait 40'), ('expect', 'chat=open'), PAGED,
        ('expect', 'dataprogram~taken'), ('moved', 'programs', 1), ('moved', 'bluetaken', 1), ('same', 'chips zenny'),
        ('keep', 'dataprogram programs'), *CONTINUE, ('same', 'dataprogram programs'),
    ]),
    # (left where it lies: the same one in the same data)
    'undernet-continued': dict(START=UNDERNET, STEPS=[*ARRIVE, ('keep', 'dataprogram'), *CONTINUE, ('same', 'dataprogram')]),
    # ... the Undernet's layer behind a dark flame, and none on another area's
    'side-layer': dict(START='--scene emu --seed 3 --run-depth 5 --dev quiet,side=1', STEPS=[*ARRIVE, ('expect', 'dataprogram~there')]),
    'elsewhere': dict(START='--scene emu --seed 3 --run-depth 5 --dev quiet', STEPS=[*ARRIVE, ('expect', 'dataprogram=none')]),
    'server-program': beaten(
        ('do', 'press DOWN; wait 10; press DOWN; wait 10; press DOWN; wait 10'), ('expect', 'pickat=4/4'), ('expect', 'pickof=program'),
        *TAKEN, ('moved', 'programs', 1), ('same', 'chips'), ('keep', HOLDS),
        ('do', 'by challenge; wait 10; press A; wait 60'), ('expect', 'screen=map'), PAGED, ('expect', 'screen=map'), ('same', HOLDS)),
    # ... or a chip, B and the pick again on the way to it
    'server-chip': beaten(
        ('do', 'press B; wait 60'), ('expect', 'screen=map'), ('same', HOLDS), ('do', 'by challenge; wait 10'),
        ('repeat', 'press A; wait 30', 'pick=server', 20), ('until', 'pickready=yes', 300), ('expect', 'pickof=chip'),
        *TAKEN, ('moved', 'chips', 1), ('same', 'programs')),
    # Act 4's guardian: FlotShoe, the Undernet's floor before it
    'draft-floor': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 7 --run-depth 12 --guardian 1 --dev onehit,quiet,god,hp=999/999', STEPS=[
        ('until', 'battle=guardian', 6000), ('until', 'pick=draft', 8000), ('expect', 'offers~program:11'),
    ]),
    'flotshoe-off': on_poison([], ('expect', 'hp!=100/100')),
    'flotshoe-on': on_poison(board(), ('expect', 'hp=100/100')),
}
