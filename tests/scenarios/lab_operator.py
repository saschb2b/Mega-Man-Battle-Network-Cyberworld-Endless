"""BN4's three operator cards in the Battle Lab. Exercise BN6's real
folder editor and gauge, then use fixed decks to distinguish BN4's attack
powers from the values on the command cards or BN6's own LongSwrd.
See docs/game/real-op.md.
"""

START = '--scene home --run-depth 7 --seed 3 --dev lab,god'
ARRIVE = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), ('until', 'held=none', 600)]
FIELD = [
    ('do', 'lab all; wait 60'),
    ('do', 'press RIGHT; wait 14; press RIGHT; wait 14; press A; wait 20; press A; wait 60'),
    ('do', 'press B; wait 20; press R; wait 20; press R; wait 20; press DOWN; wait 10; press DOWN; wait 10; '
           'press RIGHT; wait 24; press DOWN; wait 10; press RIGHT; wait 15; press UP; wait 18'),
    ('expect', 'lab~page stage'),
]
BATTLE = [('do', 'press START; wait 300'), ('until', 'custom=gauge 100%', 850), ('expect', 'opbattle=active'), ('do', 'wait 15')]


def mode(chip, damage):
    return dict(
        GUARDS=f"The operator's repeating order uses {damage} damage per shot in the Lab.",
        START=START, NEEDS=('bn4', 'bn5'),
        STEPS=ARRIVE + [('do', f'chip {chip} A 30; wait 2')] + FIELD + BATTLE + [
            ('expect', f'ophand={chip} {chip} {chip}'),
            ('keep', 'enemyhp'),
            ('do', 'press A; wait 10'),
            ('expect', f'opmode={chip}'),
            ('expect', 'optimer=458'),
            ('repeat', 'wait 5', 'enemyhp<100', 65),
            ('moved', 'enemyhp', -damage),
            ('until', 'enemyhp=0', 380),
        ],
    )


MANY = {
    'sp-power': dict(
        GUARDS="CosmoMan SP uses its attack power when Real-Op deals it straight to the field.",
        START=START, NEEDS=('bn4', 'bn5'),
        STEPS=ARRIVE + [('do', 'chip 516 C 30; wait 2')] + FIELD + BATTLE + [
            ('expect', 'ophand=516 516 516'),
            ('do', 'press A'),
            ('expect', 'opchip=516'),
            ('expect', 'oppower=80'),
        ],
    ),
    'editor': dict(
        GUARDS="Only the Real-Op editor lends the three commands. Its edits stay in this visit, BugChain stays out of both packs.",
        START=START, NEEDS=('bn4', 'bn5'),
        STEPS=ARRIVE + [('keep', 'folder')] + FIELD + [
            ('do', 'press A; wait 140'),
            ('expect', 'screen=folder-edit'),
            ('expect', 'laborders=20 20 20'),
            ('expect', 'labchain=0'),
            ('do', 'press RIGHT; wait 20;' + ' press R; wait 12;' * 5 + ' press DOWN; wait 15; shot'),
            ('do', 'press A; wait 15; press LEFT; wait 15; press A; wait 17; press B; wait 50'),
            ('do', 'press A; wait 120; shot'),
            ('expect', 'folder~first CannMode A'),
            ('expect', 'foldercard=DrkCanon'),
            ('do', 'press B; wait 70; press DOWN; wait 10; press RIGHT; wait 15; press UP; wait 18; press A; wait 140'),
            ('expect', 'screen=folder-edit'),
            ('expect', 'laborders=0 0 0'),
            ('expect', 'labchain=0'),
            ('same', 'folder'),
        ],
    ),
    'cannmode': mode(727, 40),
    'swrdmode': mode(728, 80),
    'finalgun': dict(
        GUARDS="FinalGun charges for two seconds of play before firing its own hidden attack.",
        START=START, NEEDS=('bn4', 'bn5'),
        STEPS=ARRIVE + [('do', 'chip 729 A 15; wait 2')] + FIELD + BATTLE + [
            ('repeat', 'press B; wait 130', 'ophand~729', 15),
            ('until', 'custom=gauge 100%', 850),
            ('do', 'press A; wait 10'),
            ('expect', 'opmode=729'),
            ('expect', 'optimer=98'),
            ('do', 'wait 97'),
            ('expect', 'optimer=1'),
            ('do', 'wait 24; shot; wait 32; shot; wait 32; shot; wait 312'),
            ('expect', 'enemyhp=0'),
        ],
    ),
}
