"""On the first rebuilt Net a real green Mystery Data carries Lan's
call. Its fate determines whether we can switch escorts. The same
back-row attacker comes either way. Quitting with the question open
keeps it due, quitting after the answer keeps the choice."""

START = '--scene emu --seed 3 --run-depth 20 --dev quiet,god'
ARRIVE = [('do', 'wait 130; mash A 560; wait 30'), ('repeat', 'mash A 60; wait 30', 'chat=closed'),
          ('until', 'held=none', 600)]
OPEN = [*ARRIVE, ('expect', 'echo=trace'), ('do', 'battle'), ('until', 'phase=custom', 1200),
        ('do', 'wait 90; press START; wait 10; press A'), ('until', 'custom>5', 600)]
WIN = [('do', 'wipe; wait 60'),
       ('until', 'phase=results', 600)]
ASK = [('repeat', 'press A; wait 14', 'choice=2/2', 80), ('expect', 'echosignal=ask')]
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


MANY = {
    'trace': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 2 --run-depth 17 --dev god,onehit,hp=1000',
                  STEPS=[('until', 'echosteps=24', 4000), ('until', 'layer=20', 35000),
                         ('expect', 'echosteps=24'), ('expect', 'echo=trace'),
                         ('until', 'layer=21', 9000), ('expect', 'echo=near'),
                         ('until', 'layer=22', 9000), ('expect', 'echo=together')]),
    'stay': dict(START=START, STEPS=[*OPEN, *WIN, *ASK, ('do', 'press A; wait 60'), *pair('front', 'PlsBulb3')]),
    'switch': dict(START=START, STEPS=[
        *OPEN, *WIN, *ASK, *CONTINUE, *ASK,
        ('do', 'press LEFT; press A; wait 60'), ('until', 'held=none', 600), ('expect', 'echosignal=ground'),
        *CONTINUE, *pair('ground', 'Cateen'),
    ]),
    'break': dict(START=START, STEPS=[
        *OPEN, ('do', 'press UP; mash B 160'), *WIN, ('expect', 'gemreward=none'),
        ('repeat', 'press A; wait 14', 'echosignal=lost', 80),
        ('do', 'mash A 200; wait 30'), *pair('lost', 'PlsBulb3'),
    ]),
}
