"""Named routes to the screens agents reach most (tools/cw.py's goto): each
a start (the game's options) and play.py's commands from there, checked to
arrive where its name says by the state's `screen` line. Arguments given
with a route follow its own, so `--seed 7 --net-biome 3` picks a layer.

Each route's input waits out the fades before its presses: a press during
one is lost (docs/devtools/agents-tools.md).
"""

# (Options from the title: SELECT; it opens on its Display page in a fresh
# game, R turning to Audio, L to Game: Controls, Fast forward, Statistics)
TITLE = ['--scene', 'title']
OPTIONS = 'wait 60; press SELECT; wait 40'
# (Lan's room at a new run: Dad's call paged, Lan free from about frame 530)
TOWN = ['--scene', 'town', '--seed', '2']
ROOM = 'wait 40; mash A 460; wait 30'
# (the PET's menu, ours over BN6's (#793): Down walks BN6's list folded in two
# columns, Folder, SubChip, Library, MegaMan, Forms, Colours, Stamps, E-Mail, KeyItem, then
# Options in Comm's place; Up from the top is Save, which says nothing in Lan's room)
PET = ROOM + '; press START; wait 40'
PET_ROWS = ('folder', 'subchip', 'library', 'megaman', 'forms', 'looks', 'navi-log', 'mail', 'keyitem', 'options')
# (a layer: the arrival's words paged, then the run's opening gift picked,
# its first offer; quiet keeps random battles off)
NET = ['--scene', 'emu', '--dev', 'quiet']
GIFT = 'press A; wait 60; press A; wait 60'
LAYER = 'wait 150; mash A 300; wait 20; ' + GIFT
# (a BN5 Darkloid in BN6's engine, at V1 (BN5's ROM beside BN6's): the foes step
# (docs/devtools/battle-on-demand.md) with his moved id at column 5, row 2; ids by xnavi_recipe.h's XN_ID_OF, their seats
# 7-10: docs/multirom/navis.md, The Darkloids)
DARKLOIDS = {'shademan': 0x1E0, 'blizzardman': 0x1E4, 'cloudman': 0x1E8, 'cosmoman': 0x1EC}
# (Lan's HP after act 2, its arrival's words paged)
HP = ['--scene', 'home', '--run-depth', '7', '--seed', '3']


def pet_entry(row):
    return PET + ''.join('; press DOWN' for _ in range(row)) + '; press A; wait 60'


ROUTES = {
    # name: (start, commands, the screen it arrives on)
    'title': (TITLE, 'wait 80', 'title'),
    'options': (TITLE, OPTIONS, 'options-display'),
    'controls': (TITLE, OPTIONS + '; press L; wait 20; press A; wait 40', 'controls'),
    'options/display': (TITLE, OPTIONS, 'options-display'),
    'options/audio': (TITLE, OPTIONS + '; press R; wait 20', 'options-audio'),
    'options/game': (TITLE, OPTIONS + '; press L; wait 20', 'options-game'),
    'setup': (['--scene', 'setup'], 'wait 60', 'title'),   # (the title's own: its scene's name)
    'saves': (['--scene', 'saves'], 'wait 60', 'saves'),
    'launcher': (['--scene', 'launcher'], 'wait 60', 'launcher'),
    'room': (TOWN, ROOM, 'town'),
    'pet': (TOWN, PET, 'pet'),
    **{f'pet/{name}': (TOWN, pet_entry(row), screen) for row, (name, screen) in
       enumerate(zip(PET_ROWS, ('folders', 'subchip', 'library', 'status', 'forms', 'looks', 'navi-log', 'mail', 'keyitem', 'options-display')))},
    'jukebox': (TOWN, pet_entry(PET_ROWS.index('keyitem')) + '; press DOWN; press RIGHT; wait 14; press A; wait 40', 'jukebox'),
    'layer': (NET, LAYER, 'map'),
    'battle': (NET, LAYER + '; battle; wait 240', 'battle'),
    **{f'darkloid/{name}': (NET, LAYER + f'; foes {v1:X}@52; wait 200', 'battle') for name, v1 in DARKLOIDS.items()},
    'hp': (HP, 'wait 600' + '; press A; wait 88' * 6, 'town'),
}


def route(name):
    """(start, commands, screen) of a route; SystemExit naming them where none."""
    if name not in ROUTES:
        raise SystemExit(f'no route {name!r}: {", ".join(ROUTES)}')
    start, commands, screen = ROUTES[name]
    return list(start), commands, screen
