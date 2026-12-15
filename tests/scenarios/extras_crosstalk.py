"""Crosstalk (docs/game/crosstalk.md). Supply the radio reading only.
The fork, packet choices, walk, intercepted battle, chip scripts and
CONTINUE are the game's. No real network is used by these scenarios."""

FORK = '--scene emu --seed 4 --run-depth 4 --setup endless,0,0,0,0,5 --dev quiet,crosstalk=2'
SPAN = '--scene emu --seed 4 --run-depth 5 --setup endless,0,0,0,0,5 --dev side=5,crosstalk='
ARRIVE = [('do', 'wait 150; mash A 300; wait 20'), ('repeat', 'mash A 60; wait 30', 'chat=closed')]
PICK = [('repeat', 'hold UP+RIGHT 12', 'screen=crosstalk', 20), ('do', 'wait 24')]
CONTINUE = [
    ('restart', '--scene title'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 2400),
    ('do', 'wait 40'),
    ('expect', 'sidelayer=crosstalk'),
]
MENU = 'hold SELECT 4; hold SELECT+R 4; wait 6; '
WIN = MENU + 'press DOWN; press DOWN; press DOWN; press DOWN; press A; wait 60'

MANY = {
    'fork-and-return': dict(
        GUARDS='The risked row at the fork leads to the radio crossing. A player without a link can continue it, '
               'with the cut remembered. Win once, take both chips once and go on to the guardian.',
        START=FORK,
        STEPS=[
            *ARRIVE,
            ('do', 'by exit; wait 2'),
            ('until', 'wayready=yes', 300),
            ('expect', 'waykinds=line crosstalk'),
            ('expect', 'wayrow=0'),
            ('do', 'press DOWN; press A; wait 60'),
            ('until', 'sidelayer=crosstalk', 600),
            *ARRIVE,
            ('expect', 'layer=5'),
            ('expect', 'wiring=2'),
            *PICK,
            ('expect', 'bridge=0'),
            ('do', 'press LEFT; press A; wait 60'),
            ('expect', 'bridge=2'),
            ('keep', 'signal1'), ('keep', 'signal2'), ('keep', 'signal3'),
            *CONTINUE,
            ('expect', 'wiring=2'),
            ('expect', 'bridge=2'),
            ('same', 'signal1'), ('same', 'signal2'), ('same', 'signal3'),
            ('do', 'wait 200'),
            ('repeat', 'hold UP+RIGHT 12', 'intercept=fighting', 32),
            ('until', 'turn>=1', 1200),
            ('do', 'wait 90; press START; wait 10; press A'),
            ('until', 'custom>0', 600),
            ('do', WIN),
            ('repeat', MENU + 'press A; wait 120', 'doing=map', 12),
            ('expect', 'intercept=won'),
            ('repeat', 'press A; wait 40', 'transmitted=yes', 30),
            ('repeat', 'press A; wait 40', 'chat=closed', 20),
            *CONTINUE,
            ('expect', 'transmitted=yes'),
            ('do', 'wait 200'),
            ('expect', 'chat=closed'),
            ('do', 'hold UP+RIGHT 110; wait 60'),
            ('until', 'layer=6', 600),
            ('expect', 'sidelayer=none'),
        ]),
    'take-plain': dict(
        GUARDS='The default row still leads to the regular second layer.',
        START=FORK,
        STEPS=[*ARRIVE, ('do', 'by exit; wait 2'), ('until', 'wayready=yes', 300),
               ('expect', 'waykinds=line crosstalk'), ('do', 'press A; wait 60'),
               ('until', 'layer=5', 600), ('expect', 'sidelayer=none')]),
}

for bars, key in [(1, 'RIGHT'), (3, 'UP')]:
    MANY[f'line-{bars}'] = dict(
        GUARDS=f'The {bars}-bar wiring, A held on opening chooses nothing. Cut line {bars} and walk into its encounter.',
        START=SPAN + str(bars),
        STEPS=[*ARRIVE, ('do', 'hold UP+RIGHT+A 120'), ('expect', 'screen=crosstalk'),
               ('expect', 'bridge=0'), ('expect', f'wiring={bars}'),
               ('do', f'wait 12; press {key}; press A; wait 36'), ('expect', f'bridge={bars}'),
               ('repeat', 'hold UP+RIGHT 12', 'intercept=fighting', 32)])
