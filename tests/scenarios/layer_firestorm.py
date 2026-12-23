"""Robot Control's firestorm (docs/game/field-games.md, Behind the cube): near
a steel cube the floor reddens, BN6's embers fly from one side and its fire
comes from there. Behind the cube it leaves MegaMan alone; out in the open
one flame takes a twentieth of his max HP and it's over."""

ARRIVE = [('do', 'wait 150; mash A 300; wait 20'), ('repeat', 'mash A 60; wait 30', 'chat=closed'),
          ('until', 'held=none', 600), ('do', 'wait 130')]
CONTINUE = [
    ('restart', '--scene title --dev quiet'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 2400),
    ('until', 'held=none', 600),
]
WIN = [
    ('until', 'phase=custom', 1500),
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('do', 'wipe'), ('until', 'phase=results', 900),
    ('repeat', 'press A; wait 40', 'doing=map', 20),
    ('until', 'held=none', 600),
]
# (an act's first storm has its words first)
SAID = [('until', 'chat=open', 120), ('repeat', 'press A; wait 20', 'chat=closed', 12), ('until', 'storm=embers', 120)]
OVER = [('until', 'storm=fire', 300), ('until', 'storm=none', 400)]


def robots(seed=3, depth=5, dev='quiet,hp=200/200'):
    return f'CYBERWORLD_STATE_POS=1 --scene emu --net-biome 11 --run-depth {depth} --seed {seed} --dev {dev}'


MANY = {
    'behind-the-cube': dict(
        GUARDS='In a cube\'s lee the whole storm passes and takes nothing, and that cube has no second one. The next cube\'s begins with no words.',
        START=robots(),
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=firestorm'), ('expect', 'storms>=2'), ('keep', 'storms'),
            ('do', 'by lee1'), *SAID, *OVER,
            ('expect', 'hp=200/200'), ('moved', 'storms', -1), ('expect', 'held=none'),
            ('do', 'wait 200'), ('expect', 'storm=none'),
            ('do', 'by lee2'), ('until', 'storm=embers', 60), ('expect', 'chat=closed'), *OVER,
            ('expect', 'hp=200/200'), ('expect', 'doing=map'), ('expect', 'battles=0'),
        ]),
    'in-the-open': dict(
        GUARDS='On the side the fire comes from: one flame, a twentieth of max HP, the storm over with it and MegaMan free. Never his last HP.',
        START=robots(dev='quiet,hp=200/5'),
        STEPS=[
            *ARRIVE,
            ('do', 'by cube1'), *SAID,
            ('until', 'storm=none', 700),
            ('expect', 'hp=1/200'), ('until', 'held=none', 300), ('expect', 'doing=map'),
        ]),
    'on-an-older-net': dict(
        GUARDS='An act dressed as BN4\'s Dracky Comp stands on another map of BN6\'s: the same storm, safe behind the cube, a burn out in the open '
               '(the layer never started, its map none of Robot Control\'s).',
        START=robots(seed=1), NEEDS=('bn5', 'bn4'),
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=firestorm'),
            ('do', 'by lee1'), *SAID, *OVER, ('expect', 'hp=200/200'),
            ('do', 'by cube2'), ('until', 'storm=embers', 60), ('until', 'storm=none', 700), ('expect', 'hp=190/200'),
        ]),
    'to-the-exit': dict(
        GUARDS='MegaMan runs onto the exit pad with the fire on: the battle the layer still owes comes all the same, then the next layer.',
        START=robots(dev='quiet,god,hp=200/200'),
        STEPS=[
            *ARRIVE,
            ('expect', 'battles=0'),
            ('do', 'by lee1'), *SAID,
            ('do', 'by exit'), ('until', 'screen=battle', 600), ('expect', 'battles=1'), ('expect', 'layer=5'),
            *WIN,
            ('until', 'layer=6', 600), ('until', 'held=none', 600), ('expect', 'hp=200/200'),   # (he stands on the pad)
        ]),
    'left-mid-storm': dict(
        GUARDS='The game quit under the embers: the CONTINUE has MegaMan behind the same cube on a quiet floor, and its storm comes again, whole, then the next.',
        START=robots(),
        STEPS=[
            *ARRIVE,
            ('keep', 'storms'),
            ('do', 'by lee1'), *SAID, ('moved', 'storms', -1),
            *CONTINUE,
            ('expect', 'areagame=firestorm'), ('expect', 'storm=none'), ('moved', 'storms', 0),
            ('until', 'chat=open', 300), *SAID[1:], *OVER,
            ('expect', 'hp=200/200'), ('moved', 'storms', -1), ('until', 'held=none', 60),
            ('do', 'by lee2'), ('until', 'storm=embers', 60), *OVER,
            ('expect', 'hp=200/200'), ('expect', 'doing=map'),
        ]),
    'switched-off': dict(
        GUARDS='Area games off on the EXTRAS page: no cube, no storm.',
        START=robots() + ' --setup endless,0,0,0,0,128',
        STEPS=[*ARRIVE, ('expect', 'areagame=none')]),
    'the-act-walked': dict(
        GUARDS='The autopilot through both of the act\'s layers, behind every cube it meets, and out by their exits.',
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --net-biome 11 --run-depth 4 --seed 3 --dev quiet,onehit,god,hp=200/200',
        STEPS=[
            ('expect', 'areagame=firestorm'), ('expect', 'storms=1'),
            ('until', 'layer=5', 30000), ('expect', 'areagame=firestorm'),
            ('until', 'layer=6', 30000), ('expect', 'areagame=none'),
        ]),
}
