"""The sparring HeelNavi in Lan's HP (issue #921; docs/world/level-design/virus-battler.md,
Practice at home): there once the profile holds the BtlrCard, he runs a
Virus Battler's rounds with no stake on a screen of ours, each round
BN6's own fought inside a snapshot of the game, so a round won or lost
changes nothing of the run; the screen comes back with the round's mark,
the cursor on the next after a win, and his first words are said once a
profile."""

# (home before layer 7; the card holding ErthDrgn beside Mettaur and Gunner, whose V1 with Mettaur wins Red's rounds)
HOME = '--scene home --run-depth 7 --seed 3'
FREE = ('until', 'held=none', 600)
ARRIVED = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]
RUN = 'hp zenny bugfrags folder chips unlockers subchips mail request portals ahead'
# (the HeelNavi, from the floor before him, facing him: his words, then his screen)
SCREEN = [
    ('do', 'place 144 -188 7; wait 10'),
    ('repeat', 'press A; wait 40', 'spar=screen', 20),
]
# (A on the cursor's round once the screen is ready for it)
FIGHT = [('do', 'wait 70'), ('repeat', 'press A; wait 20', 'spar=fighting', 10)]
# (BN6's VIRUS LIST: Mettaur, its first entry, picked; then ErthDrgn, its
# fourteenth; OK; each placed on a panel of its own; "Fight with this set?" Yes)
DOWN_13 = '; '.join(['press DOWN 3; wait 8'] * 13)
PAIR = [
    ('until', 'vbscreen=list', 1200),
    ('repeat', 'press A; wait 30', 'vbpicked=1'),
    ('do', DOWN_13),
    ('repeat', 'press A; wait 30', 'vbpicked=2'),
    ('repeat', 'press A; wait 40', 'vbscreen=placing'),
    ('repeat', 'press A; wait 40', 'vbplaced=1'),
    ('do', 'press UP; wait 10'),
    ('repeat', 'press A; wait 40', 'vbplaced=2'),
    ('repeat', 'press A; wait 40', 'vbscreen=fight', 20),
    ('until', 'spar=screen', 3000),               # the viruses fight on their own, all is put back, the screen again
]
# (... Mettaur alone: RIGHT to OK)
ALONE = [
    ('until', 'vbscreen=list', 1200),
    ('repeat', 'press A; wait 30', 'vbpicked=1'),
    ('do', 'press RIGHT; wait 10'),
    ('repeat', 'press A; wait 40', 'vbscreen=placing'),
    ('repeat', 'press A; wait 40', 'vbplaced=1'),
    ('repeat', 'press A; wait 40', 'vbscreen=fight', 20),
    ('until', 'spar=screen', 3000),
]

MANY = {
    'no-heel-without-card': dict(
        GUARDS="A profile without the BtlrCard finds nobody at the HeelNavi's place.",
        START=HOME,
        STEPS=ARRIVED + [('expect', 'spar=none')],
    ),
    'rounds-change-nothing': dict(
        GUARDS="His screen: R turns the series, A fights Red's first round, won with the card's viruses, the screen back "
               "with its mark and the cursor on the second, lost with Mettaur alone; B leaves, the run and its zenny as "
               "they were, and his next talk is a box and the screen.",
        START=HOME + ' --dev viruses=0x10000',
        STEPS=ARRIVED + [('expect', 'spar=heel'), ('keep', RUN)] + SCREEN + [
            ('expect', 'sparpage=1'),
            ('expect', 'sparat=1/3'),
            ('expect', 'sparsays=hello'),
            ('do', 'wait 30; press R; wait 10'),
            ('expect', 'sparpage=2'),
            ('expect', 'sparat=1/5'),
            ('do', 'press L; wait 10'),
            ('expect', 'sparpage=1'),
            *FIGHT,
            *PAIR,
            ('expect', 'sparsays=won'),
            ('expect', 'sparat=2/3'),
            ('same', RUN),
            ('do', 'wait 30; press UP; wait 10'),
            ('expect', 'sparmark=WON'),
            ('do', 'press DOWN; wait 10'),
            *FIGHT,
            *ALONE,
            ('expect', 'sparsays!=won'),
            ('expect', 'sparat=2/3'),
            ('do', 'wait 30'),
            ('repeat', 'press B; wait 20', 'spar=heel', 10),
            FREE,
            ('same', RUN),
            ('repeat', 'press A; wait 40', 'spar=screen', 20),   # a box now, then the screen
            ('expect', 'sparsays=hello'),
            ('do', 'wait 30'),
            ('repeat', 'press B; wait 20', 'spar=heel', 10),
        ],
    ),
}
