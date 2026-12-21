"""One red crystal, opened through BN6's talk. Seed 6 holds a trap,
seed 4 a chip. An Untrap used in the PET has already been paid for."""

LAYER = 'CYBERWORLD_STATE_POS=1 --scene emu --seed {} --run-depth 2 --dev quiet,god,onehit'
TRAP = LAYER.format(6) + ' --talk untrap:10'
ARRIVE = [('do', 'wait 150; mash A 300; wait 60; by red; wait 20'), ('expect', 'redtrap=clear')]
OPEN = [('do', 'press A; wait 120')]
OFFER = ARRIVE + OPEN + [('expect', 'choice=1/3')]
RISK = [('do', 'press DOWN; wait 6; press A; wait 100'), ('expect', 'redtaken=1')]
PAID = [
    ('expect', 'chips=31'), ('expect', 'redtrap=clear'),
    ('repeat', 'press A; wait 30', 'held=none'),
    ('do', 'press A; wait 60'), ('expect', 'held=none'),
    ('expect', 'redtaken=1'), ('expect', 'chips=31'),
]
CONTINUE = [
    ('restart', 'CYBERWORLD_STATE_POS=1 --scene title --dev quiet'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 1200), ('until', 'held=none', 600),
    ('do', 'wait 120'), ('expect', 'held=none'), ('expect', 'redtaken=1'),
]

MANY = {
    # Two plain greens. Leave the first one's 75 zenny alone and
    # replace the chip in the second one.
    'keep-zenny': dict(START=LAYER.format(25), STEPS=[
        ('do', 'wait 150; mash A 300; wait 60; by green; wait 20; press A; wait 120; mash A 90; wait 40'),
        ('expect', 'greentaken=1'), ('expect', 'zenny=75'), ('expect', 'chips=30'),
        ('do', 'by red; wait 15'), *OPEN, ('expect', 'choice=1/2'), ('expect', 'redtaken=0'),
    ]),
    'leave': dict(START=TRAP, STEPS=OFFER + [
        ('keep', 'chips subchips'),
        ('do', 'press A; wait 45'), ('expect', 'held=none'),
        *OPEN, ('do', 'press UP; wait 10'), ('expect', 'choice=3/3'),
        ('do', 'press B; wait 45'), ('expect', 'held=none'),
        ('expect', 'redtaken=0'), ('same', 'chips subchips'),
        *OPEN, ('expect', 'choice=1/3'),
    ]),
    'risk-chip': dict(START=LAYER.format(4), STEPS=ARRIVE + OPEN + [
        ('expect', 'choice=1/2'), *RISK, *PAID, *CONTINUE, ('expect', 'chips=31'),
    ]),
    'risk-battle': dict(START=TRAP, STEPS=OFFER + RISK + [
        ('expect', 'redtrap=sprung'), ('expect', 'chips=30'), ('expect', 'subchips~untrap 1'),
        ('do', 'press A; wait 180'), ('expect', 'battle=red'),
        ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
        ('repeat', 'mash B 40; press UP; mash B 40; press DOWN; mash B 40; press DOWN; mash B 40; press UP', 'phase=results', 30),
        ('repeat', 'press A; wait 20', 'screen=map', 40),
        ('do', 'wait 120'), ('expect', 'held=none'), ('expect', 'subchips~untrap 1'),
        ('expect', 'redtaken=1'), ('expect', 'redtrap=sprung'),
        ('keep', 'chips zenny'), *CONTINUE, ('same', 'chips zenny'), ('expect', 'redtrap=sprung'),
    ]),
    'spend': dict(START=TRAP, STEPS=OFFER + [
        ('do', 'press UP; wait 6'), ('expect', 'choice=3/3'),
        ('do', 'press A; wait 100'), ('expect', 'subchips~untrap 0'), *PAID,
    ]),
    'pet': dict(START=TRAP + ',untrap:30', STEPS=ARRIVE + [
        ('expect', 'subchips~untrap 2'),
        ('do', 'press START; wait 40; press DOWN; wait 6; press A; wait 60'),
        ('expect', 'screen=subchip'),
        ('do', 'press DOWN; wait 6; ' * 4 + 'press A; wait 90'), ('expect', 'choice=1/2'),
        ('do', 'press A; wait 90; press A; wait 45; press B; wait 50; press B; wait 60'),
        ('expect', 'screen=map'), ('expect', 'untrap=active'), ('expect', 'subchips~untrap 1'),
        # A once. No choice or second payment, even with another Untrap in stock.
        *OPEN, ('expect', 'redtaken=1'), ('expect', 'untrap=off'), *PAID, ('expect', 'subchips~untrap 1'),
    ]),
}
