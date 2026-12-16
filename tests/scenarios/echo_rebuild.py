"""On the first rebuilt Net a real green Mystery Data carries Lan's
call. Its fate determines whether we can switch escorts. The same
back-row attacker comes either way. Quitting with the question open
keeps it due, quitting after the answer keeps the choice."""

START = '--scene emu --seed 3 --run-depth 20 --dev quiet,god'
ARRIVE = [('do', 'wait 130; mash A 560; wait 30'), ('repeat', 'mash A 60; wait 30', 'chat=closed'),
          ('until', 'held=none', 600)]
OPEN = [*ARRIVE, ('expect', 'echo=trace'), ('do', 'battle'), ('until', 'phase=custom', 1200),
        ('do', 'wait 90; press START; wait 10; press A'), ('until', 'custom>5', 600)]
WIN = [('do', 'hold SELECT 4; hold SELECT+R 4; wait 6; ' + 'press DOWN; ' * 4 + 'press A; wait 60'),
       ('until', 'phase=results', 600)]
ASK = [('repeat', 'press A; wait 14', 'choice=2/2', 80), ('expect', 'echosignal=ask'),
       ('expect', 'echopath=right'), ('expect', 'echoface=normal')]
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


# Clear the other battles for the long walk. The escort checks above
# leave their actual HP intact, so the two tests use separate runs.
MANY = {
    'replay': dict(START=START, STEPS=[
        ('until', 'echovoice=recorded', 1200), ('do', 'wait 310'),
        ('expect', 'echovoice=recorded'), ('expect', 'chat=open'), ('expect', 'echoface=copy'),
        ('do', 'press A; wait 90'), ('expect', 'echoface=copy'),  # Lan on the recording
        ('repeat', 'press A; wait 14', 'echovoice=live', 20),
        ('expect', 'echoface=normal'), ('expect', 'echopath=none'), *ARRIVE, ('expect', 'echovoice=none'),
    ]),
    'promise': dict(START=START.replace('depth 20', 'depth 22'), STEPS=[
        ('until', 'echovoice=recorded', 1200), ('expect', 'echo=together'),
        # The voice on the line changes sides before the field projection turns.
        ('expect', 'echoface=copy'), ('repeat', 'press A; wait 14', 'echoface=normal', 12),
        ('expect', 'echovoice=recorded'), ('repeat', 'press A; wait 14', 'echoface=copy', 12),
        ('repeat', 'press A; wait 14', 'echovoice=live', 30), ('expect', 'echoface=normal'), *ARRIVE,
        ('expect', 'echovoice=none'), ('expect', 'battles=0'),
    ]),
    'which-two': dict(START=START.replace('depth 20', 'depth 39'), STEPS=[
        ('until', 'echovoice=recorded', 1200), ('expect', 'echo=trace'),
        ('repeat', 'press A; wait 14', 'echovoice=live', 20), ('expect', 'echoface=copy'),
        ('repeat', 'press A; wait 14', 'echoface=normal', 12), ('expect', 'chat=open'), *ARRIVE,
        ('expect', 'echovoice=none'),
    ]),
    'memory': dict(START='--scene emu --seed 1 --run-depth 2 --dev fragile', STEPS=[
        *ARRIVE, ('expect', 'echo=none'), ('do', 'foes 01@52 01@41 01@63'),
        ('until', 'phase=custom', 1200),
        ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
        ('until', 'doing=gameover|scene=title', 3000),
        ('repeat', 'press A; wait 60', 'scene=title', 30), ('expect', 'ended=deleted'),
        ('restart', '--scene emu --seed 3 --run-depth 2 --dev quiet'), *ARRIVE,
        ('expect', 'echo=stop'), ('expect', 'echosteps=0'), ('expect', 'echosignal=none'),
        ('do', 'by exit; wait 60'), ('until', 'layer=3', 900), ('expect', 'echo=step'),
    ]),
    'gentle': dict(START=START + ' --setup endless,0,0,4', STEPS=[
        *ARRIVE, ('expect', 'echo=none'), ('expect', 'echosignal=none'),
    ]),
    'second-nest': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 2 --run-depth 38 --dev quiet,god,wipe,hp=1000',
                        STEPS=[('until', 'guardian~beaten', 15000), ('until', 'echo=core', 8000)]),
    'trace': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 2 --run-depth 17 --dev god,wipe,hp=1000',
                  STEPS=[('until', 'echosteps=24', 4000), ('until', 'layer=20', 35000),
                         ('expect', 'echosteps=24'), ('expect', 'echo=trace'),
                         ('until', 'layer=21', 9000), ('expect', 'echo=near'),
                         ('until', 'layer=22', 9000), ('expect', 'echo=together')]),
    'stay': dict(START=START, STEPS=[
        *OPEN, *WIN, ('repeat', 'press A; wait 14', 'echoface=copy', 80),
        ('repeat', 'press A; wait 14', 'echoface=normal', 12),  # Lan asks how long
        ('repeat', 'press A; wait 14', 'echoface=copy', 12),    # the copy replies
        ('repeat', 'press A; wait 14', 'echoface=normal', 12),  # MegaMan, same face
        ('expect', 'echopath=none'), *ASK, ('do', 'press A; wait 60'), *pair('front', 'PlsBulb3'),
    ]),
    'switch': dict(START=START, STEPS=[
        *OPEN, *WIN, *ASK, *CONTINUE, *ASK,
        ('do', 'press LEFT; wait 15'), ('expect', 'echopath=left'), ('expect', 'echosignal=ask'),
        ('do', 'press RIGHT; wait 15'), ('expect', 'echopath=right'), ('expect', 'echosignal=ask'),
        ('do', 'press LEFT; press A; wait 60'), ('until', 'held=none', 600),
        ('expect', 'echopath=none'), ('expect', 'echosignal=ground'),
        *CONTINUE, *pair('ground', 'Cateen'),
    ]),
    'break': dict(START=START, STEPS=[
        *OPEN, ('do', 'press UP; mash B 160'), *WIN, ('expect', 'gemreward=none'),
        ('repeat', 'press A; wait 14', 'echosignal=lost', 80),
        ('until', 'echoface=copy', 180), ('repeat', 'press A; wait 14', 'echoface=normal', 12),
        ('do', 'mash A 200; wait 30'), *pair('lost', 'PlsBulb3'),
    ]),
}
