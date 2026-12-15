"""Crosstalk (docs/game/crosstalk.md). Supply only the Wi-Fi reading
and win the game's battles with the dev menu. The walk, switches,
encounters, chip scripts, exit and CONTINUE all run in the game."""

FORK = '--scene emu --seed 4 --run-depth 4 --setup endless,0,0,0,0,5 --dev quiet,crosstalk=2'
SPAN = '--scene emu --seed 4 --run-depth 5 --setup endless,0,0,0,0,5 --dev side=5,crosstalk='
ARRIVE = [('do', 'wait 150; mash A 300; wait 60'), ('repeat', 'mash A 60; wait 30', 'chat=closed')]
OFFER = [*ARRIVE, ('do', 'by exit; wait 2'), ('until', 'wayready=yes', 300),
         ('expect', 'waykinds=line crosstalk'), ('expect', 'wayrow=0')]
CONTINUE = [
    ('restart', 'CYBERWORLD_STATE_POS=1 --scene title'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 2400),
    ('until', 'held=none', 600), ('do', 'wait 150'),
    ('expect', 'sidelayer=crosstalk'),
]
MENU = 'hold SELECT 4; hold SELECT+R 4; wait 6; '
WIN = MENU + 'press DOWN; press DOWN; press DOWN; press DOWN; press A; wait 60'
AGAIN = MENU + 'press A; wait 65'
MIDDLE = 'hold DOWN 43; hold RIGHT 21; wait 10'
WEST = 'hold DOWN+LEFT 224; hold UP+LEFT 66'
EAST = 'hold DOWN+RIGHT 224; hold UP+RIGHT 66'


def fight(which, win, mask):
    return [
        ('until', 'turn>=1', 1200), ('expect', f'radiofight={which}'),
        ('expect', 'exitpad=shut'), ('expect', 'transmitted=no'),
        ('do', 'wait 90; press START; wait 10; press A'),
        ('until', 'custom>0', 600), ('do', win),
        ('repeat', 'mash A 45; wait 35', 'doing=map', 16),
        ('expect', f'relays={mask}'), ('do', 'wait 65'),
        ('repeat', 'mash A 50; wait 30', 'chat=closed', 16),
        ('do', 'wait 40'),
    ]


MANY = {
    'fork-and-return': dict(
        GUARDS='The field cut, each relay and both chips survive an offline CONTINUE. '
               'Three fights, two chips only after the combined fight, then the guardian layer.',
        START=FORK,
        STEPS=[
            *OFFER, ('do', 'press DOWN; press A; wait 60'),
            ('until', 'sidelayer=crosstalk', 600), *ARRIVE,
            ('expect', 'layer=5'), ('expect', 'wiring=2'), ('expect', 'bridge=0'),
            ('do', MIDDLE), ('expect', 'screen=map'), ('expect', 'radiochoice=2'),
            # The usual field response on R leaves the pad and both lines alone.
            ('do', 'press R; wait 4'), ('until', 'chat=open', 120),
            ('repeat', 'press A; wait 50', 'chat=closed', 8),
            ('expect', 'radiochoice=2'), ('expect', 'bridge=0'),
            ('do', 'press A; wait 70'), ('expect', 'bridge=2'),
            ('keep', 'signal1 signal2 signal3 spares'), *CONTINUE,
            ('expect', 'wiring=2'), ('expect', 'bridge=2'), ('same', 'signal1 signal2 signal3 spares'),
            ('do', 'hold UP 33; wait 4; ' + WEST), *fight(1, WIN, 1),
            ('expect', 'exitpad=shut'), ('expect', 'transmitted=no'), ('same', 'spares'),
            *CONTINUE, ('expect', 'relays=1'), ('expect', 'bridge=2'), ('same', 'spares'),
            ('do', 'hold DOWN+RIGHT 23; hold UP+RIGHT 224; ' + EAST), *fight(2, WIN, 3),
            ('expect', 'exitpad=shut'), ('expect', 'transmitted=no'), ('same', 'spares'),
            ('do', 'hold DOWN+LEFT 23; hold UP+LEFT 480; wait 5; hold UP+RIGHT 300'),
            *fight(3, AGAIN, 3), ('expect', 'intercept=won'), ('expect', 'transmitted=yes'),
            ('expect', 'spares=2: 190* 191*'), ('keep', 'spares'),
            *CONTINUE, ('expect', 'transmitted=yes'), ('expect', 'exitpad=open'), ('same', 'spares'),
            ('do', 'hold UP+RIGHT 116; wait 60'), ('until', 'layer=6', 600),
            ('expect', 'sidelayer=none'),
        ]),
    'take-plain': dict(
        GUARDS='The first row still leads to the ordinary second layer.',
        START=FORK,
        STEPS=[*OFFER, ('do', 'press A; wait 60'), ('until', 'layer=5', 600), ('expect', 'sidelayer=none')]),
    'caches': dict(
        GUARDS='Walk both detours and the outside loop without going back to the hub. '
               'Each spur has one green Mystery Data. The two together leave the exit shut.',
        START=SPAN + '2',
        STEPS=[
            *ARRIVE, ('do', MIDDLE + '; press A; wait 44; hold UP 33; wait 5; hold DOWN+LEFT 221; wait 6; hold UP+LEFT 46'),
            *fight(1, WIN, 1),
            ('do', 'hold UP+LEFT 45; wait 6; hold UP+RIGHT 62; wait 4; hold UP+LEFT 130; wait 10'),
            ('do', 'press A; wait 40; mash A 150; wait 45'), ('expect', 'greentaken=1'),
            ('do', 'hold DOWN+RIGHT 132; wait 5; hold DOWN+LEFT 194; wait 6; hold DOWN+RIGHT 162; wait 4; '
                   'hold UP+RIGHT 98; wait 4; hold DOWN+RIGHT 162; wait 6'),
            ('do', 'hold UP+RIGHT 162; wait 4; hold DOWN+RIGHT 99; wait 4; hold UP+RIGHT 163; wait 10; hold UP+LEFT 115'),
            *fight(2, AGAIN, 3),
            ('do', 'hold UP+LEFT 108; wait 6; hold UP+RIGHT 130; wait 8; press A; wait 45; mash A 130; wait 40'),
            ('expect', 'greentaken=2'), ('expect', 'exitpad=shut'), ('expect', 'transmitted=no'),
        ]),
}

for bars, direction in [(1, 'LEFT'), (3, 'RIGHT')]:
    MANY[f'line-{bars}'] = dict(
        GUARDS=f'The {bars}-bar wiring. Holding A or walking across all the pads cuts nothing. Pink can be first.',
        START=SPAN + str(bars),
        STEPS=[*ARRIVE, ('do', 'hold DOWN+A 43; hold RIGHT+A 21; wait 10'),
               ('expect', 'screen=map'), ('expect', 'radiochoice=2'), ('expect', 'bridge=0'),
               ('expect', f'wiring={bars}'), ('do', f'hold {direction} 64; wait 6'),
               ('expect', f'radiochoice={bars}'), ('do', 'press A; wait 50'), ('expect', f'bridge={bars}'),
               ('do', ('hold UP+RIGHT 65; ' + EAST) if bars == 1 else 'hold DOWN+RIGHT 161; hold UP+RIGHT 66'),
               *fight(2, WIN, 2), ('expect', 'exitpad=shut'), ('expect', 'transmitted=no')])
