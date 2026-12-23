"""Green's kitchen (docs/game/field-games.md): the Recovery Mr. Prog has no
patch, two vegetables stand near him, and what MegaMan cuts of each in
BN6's own six keys heals him: 40 grams whole, a third of his max HP."""

ARRIVE = [('do', 'wait 150; mash A 300; wait 20'), ('repeat', 'mash A 60; wait 30', 'chat=closed'),
          ('until', 'held=none', 600)]
CONTINUE = [
    ('restart', '--scene title --dev quiet'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 2400),
    ('until', 'held=none', 600),
]
READ = [('repeat', 'press A; wait 30', 'chat=closed', 12), ('until', 'held=none', 600)]


def green(depth=5, seed=3, dev='quiet,hp=200/60', biome=3):
    return f'CYBERWORLD_STATE_POS=1 --scene emu --net-biome {biome} --run-depth {depth} --seed {seed} --dev {dev}'


def begin(n):
    return [('do', f'by vegetable{n}; press A'), ('until', 'chat=open', 300),
            ('repeat', 'press A; wait 20', 'cutnext!=none', 12)]


# (a frame alone: a frame later BN6 asks for the next key, and so does ASKED)
KEY = 'hold ASKED 1; wait 7'


def cut(n):
    """The n-th vegetable, whole: the keys it asks for, what it gave read."""
    return [*begin(n), ('repeat', KEY, 'cutnext=none', 12), ('until', 'chat=open', 900), *READ]


MANY = {
    'both-cut': dict(
        GUARDS='An act\'s first layer, arrows alone: the cook gives nothing himself, each vegetable a third of max HP, and once '
               'both are cut nobody stands there and he gives nothing again.',
        START=green(depth=4, seed=5),
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=kitchen'), ('expect', 'vegetables=2'),
            ('do', 'by heal; press A; wait 60'), ('expect', 'chat=open'), *READ,
            ('expect', 'hp=60/200'),
            *cut(1), ('expect', 'hp=126/200'), ('expect', 'vegetables=1'), ('expect', 'grams=40'),
            *cut(2), ('expect', 'hp=192/200'), ('expect', 'vegetables=0'), ('expect', 'grams=80'),
            ('do', 'by heal; press A; wait 60'), ('expect', 'chat=open'), *READ,
            ('expect', 'hp=192/200'),
        ]),
    'out-of-time': dict(
        GUARDS='No key before the clock is out: that one is bad, it heals nothing, the other still stands. One key right gives its five grams.',
        START=green(),
        STEPS=[
            *ARRIVE,
            *begin(1), ('until', 'chat=open', 900), *READ,
            ('expect', 'hp=60/200'), ('expect', 'vegetables=1'), ('expect', 'grams=0'),
            *begin(2), ('do', KEY), ('until', 'chat=open', 900), *READ,
            ('expect', 'hp=68/200'), ('expect', 'vegetables=0'), ('expect', 'grams=5'),
        ]),
    'at-full-hp': dict(
        GUARDS='At full HP MegaMan leaves it standing.',
        START=green(dev='quiet,hp=200/200'),
        STEPS=[
            *ARRIVE,
            ('do', 'by vegetable1; press A'), ('until', 'chat=open', 300), *READ,
            ('expect', 'vegetables=2'), ('expect', 'cutnext=none'), ('expect', 'hp=200/200'),
        ]),
    'left-between-two': dict(
        GUARDS='The game quit after the first and CONTINUEd: that one stays cut, its grams on the gauge, the other gives the rest.',
        START=green(),
        STEPS=[
            *ARRIVE,
            *cut(1), ('expect', 'hp=126/200'), ('do', 'wait 120'),
            *CONTINUE,
            ('expect', 'vegetables=1'), ('expect', 'hp=126/200'), ('expect', 'grams=40'),
            *cut(2), ('expect', 'hp=192/200'), ('expect', 'vegetables=0'), ('expect', 'grams=80'),
        ]),
    'left-mid-cut': dict(
        GUARDS='The game quit with the clock running: MegaMan is free after the CONTINUE, no vegetable gives twice.',
        START=green(),
        STEPS=[
            *ARRIVE,
            *begin(1), ('do', f'{KEY}; {KEY}'),
            *CONTINUE,
            ('repeat', 'press A; wait 30', 'cutnext=none', 40), ('until', 'held=none', 1200), ('repeat', 'press B; wait 30', 'chat=closed', 12),
            ('do', 'wait 60'), ('expect', 'held=none'),
            *cut(2), ('expect', 'vegetables<=1'), ('expect', 'hp<=192/200'),
        ]),
    'crowded': dict(
        GUARDS='The second cycle, L and R among the keys, on a layer with more Navis than BN6\'s 32 places for what overlaps hold: '
               'the vegetables answer A all the same (src/emu/map_bodies.h).',
        START=green(depth=29, seed=2),
        STEPS=[*ARRIVE, *cut(1), ('expect', 'hp=126/200'), *cut(2), ('expect', 'hp=192/200')]),
    'switched-off': dict(
        GUARDS='Area games off on the EXTRAS page: nothing stands there and the Recovery Mr. Prog has his patch.',
        START=green() + ' --setup endless,0,0,0,0,128',
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=none'),
            ('do', 'by heal; press A; wait 60'), ('repeat', 'press A; wait 40', 'chat=closed', 20),
            ('expect', 'hp!=60/200'),
        ]),
    'the-act-walked': dict(
        GUARDS='The autopilot, hurt, goes to the vegetables, plays their keys and leaves by the exit pad.',
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --net-biome 3 --run-depth 5 --seed 3 --dev quiet,onehit,hp=200/60',
        STEPS=[
            ('expect', 'areagame=kitchen'),
            ('until', 'grams>=40', 30000),
            ('until', 'layer=6', 30000),
        ]),
}
