"""The NaviCust vendor's workbench (docs/game/navicust.md, 4): a program
compressed for BugFrags, on the board where it stands, back onto the
command line where that took it off, and off the board; its code the
profile's after a CONTINUE and in the next run; nothing taken by a purse
too light or by B. And the board read past a program taken off it, whose
slot BN6 leaves empty: MegaMan said the one after it was not on the board."""

import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from programs_net import ARRIVE, board  # noqa: E402

DOWN = 'press DOWN; wait 10; '
FIFTY = '--talk bugfrags:10'        # BugFrags, once the arrival's words are paged


def start(dev, more=FIFTY):
    return f'--scene emu --seed 3 --run-depth 2 --dev quiet,{dev} {more}'


HERE = [*ARRIVE, ('until', 'bugfrags=50', 900)]


ASKED = ('repeat', 'press A; wait 40', 'choice=1/2', 20)
BENCH = [                           # the vendor's second row, his screen
    ('do', 'by programs; wait 10'), ASKED,
    ('do', DOWN), ('expect', 'choice=2/2'), ('do', 'press A; wait 40'),
    ('until', 'pick=workshop', 300), ('until', 'pickready=yes', 300),
]
PAID = [('do', 'press A; wait 20'), ('expect', 'working=yes'), ('until', 'screen=map', 300), ('repeat', 'mash A 60; wait 20', 'chat=closed', 15)]
OPEN = [('do', 'press START; wait 30; press DOWN; press DOWN; press DOWN; press A; wait 40; press A; wait 60'), ('expect', 'screen=navicust')]
RUN = [                             # the board run as it is, the cursor on RUN!
    ('repeat', 'press A; wait 40', 'screen=status', 20), ('repeat', 'press B; wait 40', 'doing=map', 15),
    ('repeat', 'mash A 60; wait 20', 'chat=closed', 15),
]

MANY = {
    # SuprArmr's lowest three go: it stands with them under the line
    'placed': dict(START=start('program=1'), STEPS=[
        *HERE, *board(DOWN), ('expect', 'ncpboard=4:2,3:7'), ('expect', 'ncpcodes=0'),
        *BENCH, ('expect', 'workprice=9'), *PAID,
        ('expect', 'bugfrags=41'), ('expect', 'ncpboard=4:2,3:4'), ('expect', 'ncpbugs=none'), ('expect', 'ncpcodes=1'),
        *OPEN, *RUN, ('expect', 'ncpboard=4:2,3:4'), ('expect', 'ncpbugs=none'),
    ]),
    # ... or on it, and goes a row down
    'moved': dict(START=start('program=1'), STEPS=[
        *HERE, *board(), ('expect', 'ncpboard=4:2,2:7'), *BENCH, *PAID,
        ('expect', 'ncpboard=4:2,3:4'), ('expect', 'ncpbugs=none'), *OPEN, *RUN, ('expect', 'ncpbugs=none'),
    ]),
    'off-board': dict(START=start('program=1'), STEPS=[
        *HERE, *BENCH, *PAID, ('expect', 'ncpboard=none'), ('expect', 'ncpcodes=1'), *board(DOWN), ('expect', 'ncpboard=4:2,3:4'),
        # none left to compress: his list at once
        ('do', 'by programs; wait 10'), ('repeat', 'press A; wait 40', 'screen=shop', 20),
    ]),
    'what-fits': dict(START=start('programs=3'), STEPS=[
        *HERE, *BENCH, ('expect', 'pickrows=3'), ('expect', 'workfits=0'), ('do', DOWN), ('expect', 'workfits=3'),   # Custom2, too big for a 4x4 board
    ]),
    'too-dear': dict(START=start('program=1', ''), STEPS=[
        *ARRIVE, *BENCH, ('expect', 'bugfrags=0'), ('do', 'press A; wait 60'), ('expect', 'working=no'), ('expect', 'pick=workshop'),
        ('do', 'press B; wait 40'), ('until', 'held=none', 300), ('expect', 'ncpcodes=0'), ('do', 'by programs; wait 10'), ASKED,
    ]),
    # He sets UnderSht, then SuprArmr, takes UnderSht off again: SuprArmr in the second slot, the first empty
    'slot-empty': dict(START=start('programs=1,program=13', ''), STEPS=[
        *ARRIVE, *OPEN,
        ('do', DOWN + 'press A; wait 20; press RIGHT; wait 10; press RIGHT; wait 10; press A; wait 30'),
        ('do', 'press UP; wait 10; press A; wait 20; press A; wait 30'), ('expect', 'ncpboard=52:4,2:2 4:2,2:7'),
        ('do', 'press LEFT; wait 20; press A; wait 30; press DOWN; wait 10; press A; wait 40'), ('expect', 'ncpboard=- 4:2,2:7'),
        ('do', 'press RIGHT; wait 20; press RIGHT; wait 20'), *RUN, ('expect', 'ncpoff=52'),
    ]),
    # BN6's list holds RUN! as an item from its first visit on: SoulT+1, after it, was never named
    'soult-off': dict(START=start('program=48', ''), NEEDS=('bn5',), STEPS=[*ARRIVE, ('expect', 'ncpoff=192'), *OPEN, ('do', DOWN), *RUN, ('expect', 'ncpoff=192')]),
}
