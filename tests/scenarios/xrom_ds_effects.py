"""Double Team DS's sound effects on the DS's own sound driver in a battle
(docs/multirom/music.md, The DS's own sound): what BN6 asks its sound engine
for from one of their song slots, by a chip, a virus and a Navi moved from
BN5, is played by the DS's instead."""

LAYER = 'layer --net-biome x0 --dev quiet,god --seed 2'
FIGHT = [('do', 'wait 30; press START; wait 10; press A; wait 60'), ('expect', 'phase=fight')]


def foe(ids, effect):
    return [('expect', 'dseffects=none asked 0 last 000'), ('do', f'foes {ids}'), ('until', 'phase=custom', 1200)] + FIGHT + [
        ('until', f'dseffects~last {effect}', 2400)]


MANY = {
    'chip': dict(
        GUARDS="MrkCan1's shot, one of BN5's sounds: asked of the DS's driver once, over with its wave.",
        START=LAYER, NEEDS=('bn5',),
        STEPS=[
            ('do', 'chip 411 K 30; foes 01@52'), ('until', 'phase=custom', 1200),
            ('do', 'wait 30; press A; wait 10; press START; wait 10; press A'), ('until', 'custom>0', 900),
            ('expect', 'dseffects=none asked 0 last 000'),
            ('do', 'press A'), ('repeat', 'wait 2', 'dseffects=0BD asked 1 last 0BD', 40),
            ('do', 'wait 60'), ('expect', 'dseffects=none asked 1 last 0BD'),
        ]),
    'virus': dict(
        GUARDS="Skarab's attack sounds from the DS's driver.",
        START=LAYER, NEEDS=('bn5',), STEPS=foe('24E@52', '0B7')),
    'navi': dict(
        GUARDS="KnightMan's attack sounds from the DS's driver.",
        START=LAYER, NEEDS=('bn5',), STEPS=foe('1D4@52', '0C0')),
}
