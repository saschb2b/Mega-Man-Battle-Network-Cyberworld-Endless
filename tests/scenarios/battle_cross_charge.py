"""An older net's chip charged in a Cross, as BN6's own are (Agergo100's
report, 26 December 2026: SideBub1 in AquaCross, this game's SpoutCross).
BN6's test of a chip's charge refuses every id from 400 on, its own
Crosses' pseudo-chips, and the chips moved in from BN5 and BN4 stand from
411: with A held they were used as it was pressed. Held to a full charge
the chip stays in the hand until A is let go, then does what BN6's own do
in that Cross; let go early it is the plain chip; and one BN6's rule
leaves alone is still used as A is pressed."""

# (a run's first layer, MegaMan free on it, no battle but the step's; a hand of one chip)
START = 'layer --seed 15 --net-biome 0 --dev god,quiet,hp=2000,folder={}'

# (each Cross that charges chips: its flag, its place among the forms' names; docs/rom/souls.md, MegaMan's forms)
FLAGS = {'ElecCross': 0xE3, 'SlashCross': 0xE4, 'ChargeCross': 0xE6, 'SpoutCross': 0xE7, 'TomahawkCross': 0xE8, 'GroundCross': 0xEA}

# (a Navi with HP to spare on MegaMan's row, held there: BN6's ProtoMan at his third version)
TARGET, HP = '13F@52', 2000


def crossed(cross, chip):
    """A battle, `cross` chosen on its first Custom screen, one `chip` picked, OK, the fight well begun and the foe held."""
    flag = FLAGS[cross]
    return [
        ('do', f'flags {flag:#x} {flag:#x} 1; foes {TARGET}'),
        ('until', f'drawn~{chip}', 900),
        ('do', 'wait 60; press UP; wait 40; press A; wait 100'),   # CROSSSELECT, his one Cross
        ('repeat', 'press A; wait 10', 'handpicks=1'),
        ('do', 'press START; wait 10; press A'),
        ('until', f'form={cross}', 1200),
        ('until', 'custom>=20', 900),
        ('expect', 'hand=1'),
        ('expect', f'nextchip={chip}'),
        ('expect', f'enemyhp={HP}'),
        ('do', 'status paralysis 900; wait 30'),
    ]


def beast(chip):
    """A battle in Beast Out (--dev powers), its button under OK, one `chip` picked: as crossed()."""
    return [
        ('do', f'foes {TARGET}'),
        ('until', f'drawn~{chip}', 900),
        ('do', 'wait 60'),
        ('repeat', 'press A; wait 10', 'handpicks=1'),
        ('do', 'press START; wait 10; press DOWN; wait 10; press A; wait 60'),
        ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
        ('until', 'form=BeastOut', 1200),
        ('until', 'custom>=20', 900),
        ('expect', 'hand=1'),
        ('expect', f'enemyhp={HP}'),
        ('do', 'status paralysis 900; wait 30'),
    ]


def left(hp):
    """The foe's HP down to `hp` and no further, and MegaMan free again: his buster takes the next point. None: BN6 rolls
    where the hit falls (GroundCross's rocks), so that he is free alone."""
    if hp is None:
        return [
            ('do', 'wait 300'),
            ('keep', 'enemyhp'),
            ('do', 'press B; wait 60'),
            ('moved', 'enemyhp', -1),
            ('expect', 'phase=fight'),
        ]
    return [
        ('repeat', 'wait 20', f'enemyhp={hp}', 20),
        ('do', 'wait 120'),
        ('expect', f'enemyhp={hp}'),
        ('repeat', 'press B; wait 30', f'enemyhp<{hp}', 6),
        ('expect', 'phase=fight'),
    ]


def charged(cross, name, chip, hp, needs=()):
    """A held to a full charge: the chip still in the hand, used as A is let go, the foe left with `hp`."""
    return dict(
        START=START.format(chip), NEEDS=needs, GUARDS=f'{name} charged in {cross}: kept while A is held, used charged as it is let go',
        STEPS=crossed(cross, chip) + [
            ('do', 'hold A 120'),
            ('expect', 'hand=1'),                         # (before the fix: used as A was pressed)
            ('expect', f'enemyhp={HP}'),
            ('do', 'wait 2'),
            ('expect', 'hand=0'),
        ] + left(hp))


def early(cross, name, chip, hp, needs=()):
    return dict(
        START=START.format(chip), NEEDS=needs, GUARDS=f'{name} in {cross}, A let go before the charge is full: the plain chip',
        STEPS=crossed(cross, chip) + [
            ('do', 'hold A 10'),
            ('expect', 'hand=1'),
            ('do', 'wait 2'),
            ('expect', 'hand=0'),
        ] + left(hp))


def uncharged(cross, name, chip, needs=()):
    return dict(
        START=START.format(chip), NEEDS=needs, GUARDS=f"{name} in {cross}: left alone by BN6's rule, used as A is pressed",
        STEPS=crossed(cross, chip) + [
            ('do', 'hold A 30'),
            ('expect', 'hand=0'),
        ])


MANY = {
    # (the report's own chip, 90 a wave; then BN6's own Aqua chip, 100, the measure)
    'spout_sidebub1': charged('SpoutCross', 'SideBub1', 468, HP - 2 * 180, ('bn5',)),
    'spout_sidebub1_early': early('SpoutCross', 'SideBub1', 468, HP - 180, ('bn5',)),
    'spout_widesht': charged('SpoutCross', 'WideSht', 23, HP - 200),
    'spout_widesht_early': early('SpoutCross', 'WideSht', 23, HP - 100),
    'spout_rainyday': uncharged('SpoutCross', 'RainyDay', 454, ('bn5',)),
    # (each other Cross that charges chips, by a chip of its kind BN6 has none of)
    'elec_pulsar1': charged('ElecCross', 'Pulsar1', 414, HP - 70, ('bn5',)),
    'slash_slasher': charged('SlashCross', 'Slasher', 431, HP - 290, ('bn5',)),       # (240, his 50 for a Sword chip, BN6's slash)
    'charge_astroid1': charged('ChargeCross', 'Astroid1', 451, HP - 82, ('bn5',)),    # (60, and what the held A adds)
    'tomahawk_cactbal1': charged('TomahawkCross', 'CactBal1', 483, HP - 60, ('bn5',)),
    'ground_cannball': charged('GroundCross', 'CannBall', 427, None, ('bn5',)),
    # (a Beast form charges a Null chip, which turns into his claws: 120. The sun guns shine only while A is held, and a
    # chip that charges is used as A is let go: GunSol1 is used as A is pressed there too, its three hits of 40 as before)
    'beast_pulsar1': dict(
        START=START.format(414).replace('quiet', 'quiet,powers'), NEEDS=('bn5',), GUARDS='Pulsar1 charged in Beast Out: his claws',
        STEPS=[*beast(414), ('do', 'hold A 60'), ('expect', 'hand=1'), ('do', 'wait 2'), ('expect', 'hand=0'), *left(HP - 120)]),
    'beast_gunsol1': dict(
        START=START.format(639).replace('quiet', 'quiet,powers'), NEEDS=('bn4', 'bn5'), GUARDS='GunSol1 in Beast Out: used as A is pressed, shining while it is held',
        STEPS=[*beast(639), ('do', 'hold A 30'), ('expect', 'hand=0'), ('do', 'hold A 90'), *left(HP - 120)]),
}
