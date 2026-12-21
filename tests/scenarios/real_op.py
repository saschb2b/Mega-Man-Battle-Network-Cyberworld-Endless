"""A rolling virus is the attack. The Relay's first squad crosses MegaMan's
row without a separate projectile or a lit panel. No chip or column order
should be needed for him to step out of its path.
"""


def charge(seed, needs, foes):
    return dict(
        GUARDS=f"Real Operation dodges {foes}'s first roll before it hits, then keeps fighting.",
        START=f'CYBERWORLD_EMU_THREAD=1 --scene emu --seed {seed} --run-depth 4 --dev relay,relayyes,quiet',
        NEEDS=needs,
        STEPS=[
            ('do', 'wait 150; mash A 300; wait 30'),
            ('until', 'opbattle=active', 900),
            ('expect', f'enemynames={foes}'),
            ('expect', 'megaman=stands column 2 row 2'),
            ('repeat', 'wait 2', 'megaman~row 1|megaman~row 3', 35),
            ('do', 'wait 12; shot'),
            ('expect', 'hp=100/100'),
            ('do', 'wait 550'),
            ('expect', 'opbattle=active'),
            ('expect', 'drawwaits=0'),
        ],
    )


MANY = {
    'swordy': charge(17, (), 'Swordy+Armadill'),
    'pair': charge(48, ('bn4', 'bn5'), 'Armadill+Armadill'),
}
