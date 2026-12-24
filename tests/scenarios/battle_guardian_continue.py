"""A CONTINUE around a guardian. Issue #614: continued at his Guardian
Data, BN4's GutsMan logged in again, unseen, and stood on it, and no A
took it; a guardian deleted before a CONTINUE stays gone, and his data is
taken, the exit opening (BN6's HeatMan too). And 0.22.0's CONTINUE at his
door, which forgot him: after his title card, the act's card read
"Guardian: ???" again; it names him."""

# (the autopilot to his data: a quit as it shows, CONTINUE, and on; the
# game's options again, as a test start's area and guardian are its own)


def data(options):
    return [
        ('until', 'guardian~beaten', 6000),
        ('keep', 'guardian area'),
        ('repeat', 'wait 10', 'data=fresh|data=waiting', 60),
        ('restart', f'CYBERWORLD_AUTOPILOT=1 --scene title {options}'),
        ('repeat', 'press START; wait 40', 'title=menu'),
        ('expect', 'cursor=continue'),
        ('repeat', 'press A; wait 40', 'scene=emu'),
        ('until', 'screen=map', 2400),
        ('same', 'guardian area'),            # gone, and his data there
        ('expect', 'data=fresh|data=waiting'),
        ('expect', 'barrier=shut'),
        ('expect', 'navis=1'),
        ('until', 'exitpad=open', 3000),      # taken: the way on
        ('expect', 'data=taken'),
        ('expect', 'barrier=open'),
        ('expect', 'hp=100/200'),
        ('until', 'where=town', 1200),
        ('until', "place=Lan's HP", 600),
        ('until', 'hp=200/200', 900),
    ]


# (a quit in his fight comes back to the arena's door, where the run was
# saved as MegaMan stepped in)
DOOR = [
    ('expect', 'guardian=??? waiting'),
    ('until', 'battle=guardian', 4000),
    ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene title --guardian 1 --dev onehit,quiet'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('repeat', 'wait 10', 'card=area', 120),  # the act's card, before his own
    ('expect', 'cardsays~Guardian: HeatMan /'),
    ('until', 'battle=guardian', 2400),       # and he is met again at once
    ('until', 'guardian=HeatMan beaten', 4000),
]

# Taken but not open yet. Neither the reward nor the pan plays twice.
OPENING = [
    ('until', 'screen=reward-pick', 6000),
    ('repeat', 'wait 6', 'staging=opening', 200),
    ('do', 'wait 12'),
    ('expect', 'quit=here'),
    ('expect', 'camera=arena'),
    ('expect', 'barrier=shut'),
    ('expect', 'data=taken'),
    ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene title --guardian 1 --dev quiet'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 2400),
    ('until', 'exitpad=open', 600),
    ('expect', 'barrier=open'),
    ('expect', 'camera=megaman'),
    ('expect', 'guardian=HeatMan done'),
    ('expect', 'hp=100/200'),
    ('expect', 'navis=1'),
    ('until', 'where=town', 1200),
    ('until', 'hp=200/200', 900),
]

# On seed 3 the line from HeatMan (140,-348) goes up-left. The
# barrier must actually stop MegaMan before the portal at (140,-476).
WALL = [
    ('until', 'data=fresh|data=waiting', 6000),
    ('restart', 'CYBERWORLD_STATE_POS=1 --scene title --guardian 1 --dev quiet'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'data=waiting', 2400),
    ('repeat', 'mash A 30', 'held=none', 30),
    ('do', 'wait 220; place 140 -410 7; wait 5; hold UP+LEFT 75; wait 2'),
    ('expect', 'pos~140 -432 0'),
    ('do', 'hold UP+LEFT+B 30'),
    ('expect', 'pos~140 -432 0'),
    ('expect', 'barrier=shut'),
    ('expect', 'exitpad=shut'),
    ('expect', 'data=waiting'),
]

def dark_prize(chip, base_hp, reward, area='--net-biome x15', name='GutsMan', pack='packbn4'):
    """Use one chip against the area's guardian. Quit at the crystal and collect it after CONTINUE."""
    options = f'{area} --dev quiet,onehit,god,folder={chip}'
    cont = [('repeat', 'press START; wait 40', 'title=menu'), ('repeat', 'press A; wait 40', 'scene=emu')]
    return dict(
        START=f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 6 --run-depth 3 {options}',
        NEEDS=('bn4', 'bn5'),
        GUARDS=f"Only a dark power used in the winning fight gives {name}'s DS. Guardian Data keeps the grade through CONTINUE.",
        STEPS=[
            ('until', 'battle=guardian', 6000),
            ('restart', f'--scene title {options}'),   # Take over at the door. The autopilot avoids DarkChips.
            *cont,
            ('repeat', 'mash A 30; wait 10', 'battle=guardian', 120),
            ('until', 'turn>=1', 1800),
            ('do', 'wait 90; press A; wait 20; press START; wait 10; press A'),
            ('until', 'custom>0', 600),
            ('expect', f'nextchip={chip}'),
            ('do', 'wait 20; press A; wait 100'),
            ('expect', 'hand=0'),
            ('do', 'wipe'),
            ('repeat', 'press A; wait 40', 'guardian~beaten', 90),
            ('expect', f'basehp={base_hp}'),
            ('repeat', 'mash A 15; wait 30', 'data=fresh|data=waiting', 60),
            ('restart', f'CYBERWORLD_AUTOPILOT=1 --scene title {options}'),
            *cont,
            ('until', 'data=taken', 5000),
            ('until', f'guardian={name} done', 3000),
            ('expect', 'chips=31'),
            ('expect', f'{pack}~{reward}'),
        ])


# (BN5's, the seed's own guardian there: one --guardian names is no CONTINUE's)
KNIGHTMAN = ('--net-biome x0', 'KnightMan', 'packbn5')

MANY = {
    'data/gutsman-dark': dark_prize(695, 80, 537),    # DrkCanon
    'data/gutsman-base': dark_prize(286, 100, 535),   # DrkSword without a BugFrag ran as Sword
    'data/knightman-dark': dark_prize(695, 80, 501, *KNIGHTMAN),
    'data/knightman-base': dark_prize(286, 100, 499, *KNIGHTMAN),
    'wall': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet', STEPS=WALL),
    'opening': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet', STEPS=OPENING),
    'data/heatman': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet',
                         STEPS=data('--guardian 1 --dev quiet')),
    # (BN4's ACDC Area, which run seed 6 has GutsMan guard, by the run's own
    # coin: --guardian's is a test start's and no CONTINUE's; the weak
    # autopilot ends his fight)
    'data/gutsman': dict(START='CYBERWORLD_AUTOPILOT=weak --scene emu --seed 6 --run-depth 3 --net-biome x15 --dev quiet',
                         STEPS=[('expect', 'area=ACDC Area'), ('until', 'guardian=GutsMan fighting', 4000)] + data('--net-biome x15 --dev quiet'),
                         NEEDS=('bn4',)),
    'door': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet', STEPS=DOOR),
}
