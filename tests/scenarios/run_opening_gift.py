"""The run's opening gift: the Mr.Prog by the first layer's arrival offers
one of three (two HPMemory, a chip, a NaviCust program), on the pick's
own screen, which takes no A until it has been seen; each pick is taken
once, and the Prog has nothing more to give. After a run that ended
before its first guardian he adds an HPMemory."""


def gift(row, got):
    return dict(
        START='--scene emu --seed 3 --dev quiet',
        STEPS=[
            ('expect', 'layer=1'),
            ('expect', 'hp=100/100'),
            ('do', 'wait 150'),
            ('repeat', 'press A; wait 30', 'screen=reward-pick', 40),   # the arrival's words, then his
            ('expect', 'pick=gift'),
            ('expect', 'offers~hpmemory:2 chip:'),
            ('expect', 'offers~program:'),
            ('expect', 'pickrows=3'),         # no skip: the gift waits for its pick
            ('expect', 'pickrow=0'),
            ('expect', 'pickready=no'),       # an A pressed through his lines takes nothing
            ('do', 'press A; wait 20'),
            ('expect', 'screen=reward-pick'),
            ('do', 'press B; wait 20'),       # nor does B leave it
            ('expect', 'screen=reward-pick'),
            ('do', '; '.join(['press DOWN; wait 10'] * row) if row else 'wait 10'),
            ('expect', f'pickrow={row}'),
            ('repeat', 'wait 30', 'pickready=yes'),
            ('do', 'press A; wait 30'),
            ('expect', 'screen=map'),         # taken: "MegaMan got:"
            ('repeat', 'press A; wait 30', 'chat=closed', 20),
            ('expect', got),
            ('do', 'wait 30; press A; wait 60'),   # the Prog again: his thanks, no second gift
            ('repeat', 'press A; wait 30', 'chat=closed', 20),
            ('expect', 'screen=map'),
            ('expect', got),
        ],
    )


# a run that ended before its first guardian: the next run's Prog adds an HPMemory
EARLY = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('do', 'foes 01@52 01@41 01@63'),
    ('until', 'phase=custom', 1200),
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('until', 'doing=gameover|scene=title', 3000),
    ('repeat', 'press A; wait 60', 'scene=title', 30),
    ('expect', 'ended=deleted'),
    ('restart', '--scene emu --seed 3 --dev quiet'),
    ('do', 'wait 150'),
    ('repeat', 'press A; wait 30', 'screen=reward-pick', 40),
    ('expect', 'pick=gift'),
    ('expect', 'hp=120/120'),                 # his extra, given with his words
    ('expect', 'offers~hpmemory:2 chip:'),
    ('repeat', 'wait 30', 'pickready=yes'),
    ('do', 'press A; wait 30'),
    ('repeat', 'press A; wait 30', 'chat=closed', 20),
    ('expect', 'hp=160/160'),
]

MANY = {
    'hpmemory': gift(0, 'hp=140/140'),
    # (a chip and a program leave his HP as it was; what the Pack and the
    # NaviCust then hold is the layer scenarios' to read)
    'chip': gift(1, 'hp=100/100'),
    'program': gift(2, 'hp=100/100'),
    'after-an-early-loss': dict(START='--scene emu --seed 5 --run-depth 2 --dev fragile', STEPS=EARLY),
}


def pack(kinds, size, helpers=0):
    source = 'archive' if kinds else 'support'
    return dict(
        GUARDS="A fitting attack leads and one pick awards the whole pack.",
        START=f'--scene emu --seed 3 --setup short,0,0,{helpers} --dev quiet,archive={kinds}',
        STEPS=[
            ('do', 'wait 150'), ('repeat', 'press A; wait 30', 'screen=reward-pick', 40),
            ('expect', 'pick=gift'), ('expect', f'giftlead={source} direct'), ('expect', 'giftpower>=60'),
            ('expect', f'giftfits={size}'), ('keep', 'chips folder'),
            ('do', 'press DOWN; wait 100'), ('expect', 'pickof=chip'), ('expect', 'pickready=yes'),
            ('do', 'press A; wait 30'), ('repeat', 'press A; wait 30', 'chat=closed', 20),
            ('moved', 'chips', size), ('same', 'folder'),
        ])


MANY['support'] = pack(0, 1)
MANY['first-archive'] = pack(10, 1)
MANY['archive-pack'] = pack(50, 3)
MANY['archive-star'] = pack(25, 2, helpers=8)


OPEN = [
    ('do', 'wait 150'), ('repeat', 'press A; wait 30', 'screen=reward-pick', 40),
    ('until', 'pickready=yes', 180), ('expect', 'offers~hpmemory:2'), ('expect', 'giftroll=ready'),
    ('keep', 'offers giftpack chips folder hp programs'),
]

ROLL = OPEN + [
    ('do', 'hold R 42; wait 8'), ('expect', 'giftroll=no'), ('same', 'offers giftpack chips folder hp programs'),
    ('do', 'press A; wait 30'), ('expect', 'giftroll=ready'), ('same', 'offers giftpack chips folder hp programs'),
    ('do', 'press R; press LEFT; wait 8'), ('expect', 'giftroll=yes'),
    ('do', 'press B; wait 8'), ('expect', 'giftroll=ready'), ('same', 'offers giftpack chips folder hp programs'),
    ('do', 'press R; press LEFT; hold A 65; wait 30'), ('expect', 'giftroll=used'), ('same', 'chips folder hp programs'),
    ('keep', 'offers giftpack'), ('do', 'press R; wait 30'), ('same', 'offers giftpack chips folder hp programs'),
]


MANY['reroll'] = dict(
    GUARDS="Default No and B keep the offer. Confirming once changes all three gifts. Holding A takes none.",
    START='--scene emu --seed 3 --dev quiet,archive=50',
    STEPS=ROLL + [
        ('expect', 'offers=hpmemory:3 chip:2 program:35'), ('expect', 'giftfits=3'),
        ('do', 'press A; wait 30'), ('repeat', 'press A; wait 30', 'held=none', 20),
        ('expect', 'hp=160/160'), ('same', 'chips folder programs'),
    ])


MANY['reroll-low'] = dict(
    GUARDS="A low roll gives exactly one HPMemory.",
    START='--scene emu --seed 1 --dev quiet',
    STEPS=ROLL + [
        ('expect', 'offers~hpmemory:1'), ('expect', 'giftlead=support direct'), ('expect', 'giftfits=1'),
        ('do', 'press A; wait 30'), ('repeat', 'press A; wait 30', 'held=none', 20),
        ('expect', 'hp=120/120'), ('same', 'chips folder programs'),
    ])


MANY['reroll-continue'] = dict(
    GUARDS="Quitting on the new gift resumes before the talk with the same replacement and no second roll.",
    START='--scene emu --seed 3 --dev quiet,archive=50',
    STEPS=ROLL + [
        ('restart', '--scene title'), ('repeat', 'press START; wait 40', 'title=menu'),
        ('repeat', 'press A; wait 40', 'scene=emu'), ('do', 'wait 150'),
        ('repeat', 'press A; wait 30', 'screen=reward-pick', 40),
        ('expect', 'giftroll=used'), ('same', 'offers giftpack chips folder hp programs'),
        ('do', 'wait 110; hold R 48; wait 10; press DOWN; wait 10'), ('expect', 'pickof=chip'),
        ('same', 'offers giftpack'), ('expect', 'giftpack=3 2* 34S 20*'),
        ('do', 'press A; wait 30'), ('repeat', 'press A; wait 30', 'held=none', 20),
        ('moved', 'chips', 3), ('same', 'folder hp programs'),
        ('expect', 'spares~2*'), ('expect', 'spares~34S'), ('expect', 'spares~20*'),
    ])


MANY['reroll-program'] = dict(
    GUARDS="A reroll on the program row keeps the cursor there and grants the new program alone.",
    START='--scene emu --seed 3 --dev quiet,archive=50',
    STEPS=OPEN + [
        ('expect', 'offers~program:1'),
        ('do', 'press UP; press R; press LEFT; press A; wait 30'),
        ('expect', 'pickof=program'), ('expect', 'giftroll=used'), ('expect', 'offers~program:35'),
        ('do', 'press A; wait 30'), ('repeat', 'press A; wait 30', 'held=none', 20),
        ('moved', 'programs', 1), ('same', 'chips folder hp'),
    ])
