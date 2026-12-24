"""Protect the signal and the two MegaMen cover each other. A separate
call at the depth of a real deletion can change the copied battle.
A loan belongs to this run alone, even across a quit on either side."""

START = '--scene emu --seed 3 --run-depth 20 --dev quiet,god'
ARRIVE = [('do', 'wait 130; mash A 560; wait 30'), ('repeat', 'mash A 60; wait 30', 'chat=closed'),
          ('until', 'held=none', 600)]
OPEN = [*ARRIVE, ('expect', 'echo=trace'), ('do', 'battle'), ('until', 'phase=custom', 1200),
        ('do', 'wait 90; press START; wait 10; press A'), ('until', 'custom>5', 600)]
WIN = [('do', 'hold SELECT 4; hold SELECT+R 4; wait 6; ' + 'press DOWN; ' * 4 + 'press A; wait 60'),
       ('until', 'phase=results', 600)]
CONTINUE = [
    ('restart', '--scene title --dev quiet,god'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 2400),
]


def pair(signal, escort):
    return [
        ('until', 'held=none', 600), ('expect', 'echosignal=' + signal), ('expect', 'battles=1'),
        ('do', 'by exit; wait 60'), ('until', 'layer=21', 900), *ARRIVE,
        ('expect', 'echo=near'), ('expect', 'echosignal=' + signal),
        ('do', 'battle'), ('until', 'phase=custom', 1200),
        ('expect', 'enemynames=' + escort + '+Sniper'),
        ('expect', 'enemyhp>=350'),
    ]


LOSS = '--scene emu --seed 1 --run-depth 2 --dev fragile'
DELETED = [
    *ARRIVE, ('expect', 'echo=none'), ('do', 'foes 01@52 01@41 01@63'),
    ('until', 'phase=custom', 1200),
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('until', 'doing=gameover|scene=title', 3000),
    ('repeat', 'press A; wait 60', 'scene=title', 30), ('expect', 'ended=deleted'),
]
OFFER = [('repeat', 'press A; wait 14', 'choice=2/2', 100),
         ('expect', 'lastloss=2'), ('expect', 'rescue=offer'), ('expect', 'hp=100/100')]
MEMORY = [*DELETED, ('restart', '--scene emu --seed 3 --run-depth 2 --dev quiet'), *OFFER]
RESUME = [('restart', '--scene title --dev quiet'), *CONTINUE[1:]]
GIVE = [('do', 'press LEFT; press A; wait 80'), ('until', 'rescue=saved', 900),
        ('expect', 'loan=25'), ('expect', 'hp=75/100')]
NEXT = [('do', 'by exit; wait 60'), ('until', 'layer=3', 900), *ARRIVE]
HIT = [('do', 'foes 01@52'), ('until', 'phase=custom', 1200),
       ('do', 'wait 90; press START; wait 10; press A'), ('until', 'phase=fight', 900)]


def ambush(dark, again=False):
    # HeatMan V1 has 700 HP. The last run can supply either side of the maximum.
    last, hp = (100, 875) if again else (1000, 1250)
    retry = [] if not again else [
        ('restart', '--scene title --guardian 1 --dev quiet'), *CONTINUE[1:],
        ('repeat', 'press A; wait 24', 'phase=custom', 150),
        ('expect', 'enemynames=DarkMega'), ('expect', 'enemyhp=875'), ('expect', 'navis=0'),
    ]
    body = 'DarkMega' if dark else 'HeatMan'
    return dict(START=f'--scene emu --seed 1 --run-depth 4 --dev hp={last}/1',
                NEEDS=('bn5',) if dark else (), STEPS=[
        *DELETED, ('restart', '--scene emu --seed 3 --run-depth 4 --guardian 1 --dev quiet'),
        ('until', 'rescue=offer', 1500), ('repeat', 'press A; wait 14', 'choice=2/2', 100),
        ('expect', 'lastloss=4'), ('expect', f'lastmax={last}'),
        ('do', 'press A'), *ARRIVE, ('expect', 'rescue=taken'), ('expect', 'hp=100/100'),
        ('do', 'by exit; wait 60'), ('repeat', 'press A; wait 18', 'layer=5', 65), *ARRIVE,
        ('expect', 'echo=none'), ('expect', 'rescue=taken'),
        ('do', 'by exit; wait 60'), ('repeat', 'press A; wait 18', 'layer=6', 65), *ARRIVE,
        ('expect', 'ambush=waiting'),
        ('do', 'by arena; wait 60; mash A 240; wait 40; by arena; wait 5'),
        ('repeat', 'hold AHEAD 3', 'ambush=empty', 60), ('expect', 'staging=off'),
        ('do', 'hold AHEAD 45'), ('until', 'ambush=rift', 300), ('until', 'card=title', 600),
        ('expect', 'ambushbody=' + body), ('until', 'chat=open', 600),
        ('repeat', 'press A; wait 30', 'phase=custom', 60),
        ('expect', 'enemynames=' + body), ('expect', f'guardianhp={hp}'), ('expect', f'enemyhp={hp}'), *retry,
        ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'), *WIN,
        # The act's zenny in either body. BN5 has no reward row for DarkMegaMan, and what lies past its rows held 9216.
        ('repeat', 'wait 5', 'reward!=none', 24), ('expect', 'reward=zenny 588'),
        ('repeat', 'press A; wait 12', 'ambush=clear', 120),
        ('repeat', 'press A; wait 12', 'ambush=release', 60),
        ('until', 'rescue=freed', 300), ('until', 'data=waiting', 400),
        ('expect', 'barrier=shut'), ('expect', 'navis=1'),
        ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene title --guardian 1 --dev quiet'), *CONTINUE[1:],
        ('expect', 'rescue=freed'), ('expect', 'guardian=' + body + ' beaten'),
        ('until', 'exitpad=open', 3000), ('expect', 'data=taken'), ('expect', 'navis=1'),
        ('until', 'where=town', 1200),
    ])


# Clear the other battles for the long walk. The escort checks above
# leave their actual HP intact, so the two tests use separate runs.
MANY = {
    # Give the loan on Layer 2. Lose a different Endless run on Layer 4.
    # The personal record changes, but the first run's rescue stays on 2.
    'parked-loan': dict(START=LOSS, STEPS=[
        *MEMORY, *GIVE, *ARRIVE,
        ('restart', '--scene title'), ('repeat', 'press START; wait 40', 'title=menu'),
        ('do', 'press UP; wait 8; press A; wait 15'), ('expect', 'title=setup'),
        ('repeat', 'press START; wait 60', 'scene=emu'), ('until', 'where=town', 1200),
        ('restart', '--scene emu --seed 1 --run-depth 4 --dev fragile'), *DELETED,
        ('expect', 'slots=1'), *RESUME, ('expect', 'lastloss=2'), ('expect', 'loan=25'),
        *NEXT, ('expect', 'rescue=beyond'),
    ]),
    'replay': dict(START=START, STEPS=[
        ('until', 'echovoice=recorded', 1200), ('do', 'wait 310'),
        ('expect', 'echovoice=recorded'), ('expect', 'chat=open'), ('expect', 'echoface=copy'),
        ('do', 'press A; wait 90'), ('expect', 'echoface=copy'),  # Lan on the recording
        ('repeat', 'press A; wait 14', 'echovoice=live', 20),
        ('expect', 'echoface=normal'), *ARRIVE, ('expect', 'echovoice=none'),
    ]),
    'promise': dict(START=START.replace('depth 20', 'depth 22'), STEPS=[
        ('until', 'echovoice=recorded', 1200), ('expect', 'echo=together'),
        # The voice on the line changes sides before the field projection turns.
        ('expect', 'echoface=copy'), ('repeat', 'press A; wait 14', 'echoface=normal', 12),
        ('expect', 'echovoice=recorded'), ('repeat', 'press A; wait 14', 'echoface=copy', 12),
        ('repeat', 'press A; wait 14', 'echovoice=live', 30), ('expect', 'echoface=normal'), ('expect', 'storytold=0'), *ARRIVE,
        ('expect', 'echovoice=none'), ('expect', 'battles=0'),
        ('expect', 'storytold=20000000'),   # (Lan's word, kept: base_camp.py's `where-will-he-sleep`)
    ]),
    'which-two': dict(START=START.replace('depth 20', 'depth 39'), STEPS=[
        ('until', 'echovoice=recorded', 1200), ('expect', 'echo=trace'),
        ('repeat', 'press A; wait 14', 'echovoice=live', 20), ('expect', 'echoface=copy'),
        ('repeat', 'press A; wait 14', 'echoface=normal', 12), ('expect', 'chat=open'), *ARRIVE,
        ('expect', 'echovoice=none'),
    ]),
    'memory': dict(START=LOSS, STEPS=[
        *MEMORY, *RESUME, *OFFER, *GIVE, ('expect', 'emblems~[Second chance]'), *RESUME, *ARRIVE,
        ('expect', 'rescue=saved'), ('expect', 'loan=25'), ('expect', 'hp=75/100'),
        *NEXT, ('expect', 'echo=step'), ('expect', 'rescue=beyond'), ('expect', 'loan=25'),
        # Losing ten leaves room for 35, short of the entire 38.
        *HIT, ('until', 'hp<75', 900), *WIN, *ARRIVE,
        ('expect', 'hp=65/100'), ('expect', 'rescue=beyond'), ('expect', 'loan=25'),
        *HIT, ('until', 'hp<65', 900), ('do', 'wipe'), *WIN[1:], ('repeat', 'press A; wait 12', 'rescue=returned', 100),
        ('expect', 'hp=93/100'), ('expect', 'loan=0'), *RESUME, *ARRIVE,
        ('expect', 'rescue=returned'), ('expect', 'hp=93/100'), ('expect', 'loan=0'),
    ]),
    'growth': dict(START=LOSS, STEPS=[
        *MEMORY, *GIVE, *ARRIVE, *NEXT,
        # Keep the loan and raise the maximum before we need help.
        ('restart', '--scene title --dev quiet,hp=200/75'), *CONTINUE[1:], *ARRIVE,
        ('expect', 'hp=75/200'), ('expect', 'rescue=beyond'), ('expect', 'loan=25'),
        *HIT, ('until', 'hp<75', 900), *WIN, *ARRIVE,
        ('expect', 'hp=115/200'), ('expect', 'rescue=returned'), ('expect', 'loan=0'),
    ]),
    'nest-loss': dict(START=LOSS.replace('depth 2', 'depth 19'), STEPS=[
        *DELETED,
        ('restart', '--scene emu --seed 3 --run-depth 18 --dev quiet'), *ARRIVE,
        ('expect', 'lastloss=19'), ('expect', 'rescue=none'), ('expect', 'echo=none'),
        ('restart', '--scene emu --seed 3 --run-depth 19 --dev quiet'),
        ('repeat', 'press A; wait 14', 'choice=2/2', 120), ('expect', 'lastloss=19'),
        ('expect', 'rescue=offer'), ('expect', 'navis=0'),
        ('do', 'press B; mash A 360; wait 30'), ('expect', 'rescue=taken'),
        ('expect', 'hp=100/100'), ('expect', 'loan=0'),
    ]),
    'host': ambush(False),
    'dark': ambush(True),
    'retry': ambush(True, again=True),
    'decline': dict(START=LOSS, STEPS=[
        *MEMORY, ('do', 'press A; mash A 250; wait 30'), ('expect', 'rescue=taken'), ('expect', 'emblems!~[Second chance]'),
        ('expect', 'loan=0'), ('expect', 'hp=100/100'), *NEXT,
        ('expect', 'rescue=taken'), ('expect', 'echo=none'),
        # Layer 3 is too early. The next ordinary arena, past a trip home, is his.
        ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene title --dev quiet,wipe,god'), *CONTINUE[1:],
        ('until', 'guardian~beaten', 10000), ('expect', 'rescue=taken'),
        ('until', 'layer=4', 10000), ('until', 'ambush=waiting', 16000), ('expect', 'layer=6'),
    ]),
    'gentle': dict(START=START + ' --setup endless,0,0,4', STEPS=[
        *ARRIVE, ('expect', 'echo=none'), ('expect', 'echosignal=none'),
    ]),
    # Use the actual record in battle and keep all three families from
    # the first fight, even after another fight and a CONTINUE.
    'trio': dict(START=START.replace('depth 20', 'depth 207') + ',hp=1000', STEPS=[
        *ARRIVE, ('expect', 'formationcount=3'), ('do', 'battle'), ('until', 'phase=custom', 1200),
        ('expect', 'enemyhp>500'), ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
        ('do', 'wipe'), *WIN[1:], *ARRIVE, ('expect', 'remembered!~+0'), ('expect', 'formationcount=3'),
        ('do', 'battle'), ('until', 'phase=custom', 1200),
        ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'), ('do', 'wipe'), *WIN[1:], *ARRIVE,
        *CONTINUE, *ARRIVE, ('expect', 'remembered!~+0'), ('expect', 'battles=2'),
    ]),
    'wall': dict(
        START='--scene emu --seed 3960466367 --run-depth 23 --dev quiet,god', NEEDS=('bn5', 'bn4'),
        GUARDS="A rebuilt wall covers its rear partner after a CONTINUE. The third slot keeps its row.",
        STEPS=[
            *ARRIVE, ('expect', 'formation=wall and artillery'), ('expect', 'formationcount=2'),
            *CONTINUE, *ARRIVE, ('do', 'battle'), ('until', 'phase=custom', 1200),
            ('expect', 'enemynames=Dominerd+Catack'), ('expect', 'enemyhp=290'), ('expect', 'enemypanels=41+61'),
            ('restart', '--scene emu --seed 3960133769 --run-depth 25 --dev quiet,god'),
            *ARRIVE, ('expect', 'formation=wall and artillery'), ('do', 'battle'), ('until', 'phase=custom', 1200),
            ('expect', 'enemypanels=41+61+53'),
        ]),
    'wall-limits': dict(
        START='--scene emu --seed 3960315906 --run-depth 29 --dev quiet,god', NEEDS=('bn5', 'bn4'),
        GUARDS="Keep separate rows on a blocked field, in other templates and on the first Net.",
        STEPS=[
            *ARRIVE, ('expect', 'formation=wall and artillery'), ('do', 'battle'), ('until', 'phase=custom', 1200),
            ('expect', 'enemypanels=42+61'),
            ('restart', '--scene emu --seed 3960379258 --run-depth 26 --dev quiet,god'),
            *ARRIVE, ('expect', 'formation=summoner and guard'), ('do', 'battle'), ('until', 'phase=custom', 1200),
            ('expect', 'enemypanels=42+61'),
            ('restart', '--scene emu --seed 3960102093 --run-depth 5 --dev quiet,god'),
            *ARRIVE, ('do', 'battle'), ('until', 'phase=custom', 1200),
            ('expect', 'enemypanels=42+61'),
        ]),
    'deep': dict(START=START.replace('depth 20', 'depth 200'), STEPS=[
        *ARRIVE, ('expect', 'formationcount=3'), *CONTINUE, *ARRIVE,
        ('expect', 'formationcount=3'), ('do', 'battle'), ('until', 'phase=custom', 1200),
        ('expect', 'enemyhp>400'),
    ]),
    'deep-gentle': dict(START=START.replace('depth 20', 'depth 200') + ' --setup endless,0,0,4', STEPS=[
        *ARRIVE, ('do', 'battle'), ('until', 'phase=custom', 1200),
        ('expect', 'enemyhp=340'), ('expect', 'enemynames~Kettle'),
    ]),
    'second-nest': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 2 --run-depth 38 --dev quiet,god,wipe,hp=1000',
                        STEPS=[('until', 'guardian~beaten', 15000), ('until', 'echo=core', 8000)]),
    'trace': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 2 --run-depth 17 --dev god,wipe,hp=1000',
                  STEPS=[('until', 'echosteps=24', 4000), ('until', 'layer=20', 35000),
                         ('expect', 'echosteps=24'), ('expect', 'echo=trace'),
                         ('until', 'layer=21', 9000), ('expect', 'echo=near'),
                         ('until', 'layer=22', 9000), ('expect', 'echo=together')]),
    'cover': dict(START=START, STEPS=[
        *OPEN, *WIN, ('repeat', 'press A; wait 14', 'echoface=copy', 80),
        ('expect', 'echosignal=ground'),
        ('repeat', 'press A; wait 14', 'echoface=normal', 12),
        ('repeat', 'press A; wait 14', 'echoface=copy', 12),
        ('repeat', 'press A; wait 14', 'echoface=normal', 12),
        ('do', 'mash A 500; wait 45'), ('expect', 'chat=closed'),
        *CONTINUE, *pair('ground', 'Cateen'),
    ]),
    'break': dict(START=START, STEPS=[
        *OPEN, ('do', 'press UP; mash B 160'), *WIN, ('expect', 'gemreward=none'),
        ('repeat', 'press A; wait 14', 'echosignal=lost', 80),
        ('until', 'echoface=copy', 180), ('repeat', 'press A; wait 14', 'echoface=normal', 12),
        ('do', 'mash A 200; wait 30'), *pair('lost', 'PlsBulb3'),
    ]),
}
