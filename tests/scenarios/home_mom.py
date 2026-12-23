"""Lan's mother in his house (docs/world/home/mom.md): her chores at each
hour of the run's day, what she says asked and unasked, how she and Lan
keep out of each other's way, the night his father is home, and her
husband's keynote, which she was at and the TV recorded."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from home_jackin import FREE, JACK_IN, PAGED  # noqa: E402
from home_town import OUT  # noqa: E402
from keynote import OPENS, RINGS, SKIPPED, WATCHED  # noqa: E402

ROOM = 'CYBERWORLD_STATE_POS=1 --scene town --seed 2'
SETTLED = ('do', 'wait 40; mash A 460; wait 30')                    # Dad's call paged
STAIRS, FRONT = OUT[:3], OUT[3:] + [('do', 'hold UP 30'), ('until', "place=Lan's House", 600), FREE]   # down from his room; out of the front door and in again
UP = [('do', 'place 16 -108 7; wait 10; hold UP+LEFT 40'), ('until', "place=Lan's Room", 600), FREE]
TITLE = 'CYBERWORLD_STATE_POS=1 --scene title --dev quiet'
CONTINUE = [('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'), ('repeat', 'press A; wait 40', 'scene=emu'),
            ('until', "place~Lan's", 1200), ('do', 'wait 120')]
RUNS = 'hold B+UP+RIGHT 40; hold B+DOWN+LEFT 40'                          # along the hall and back
JACK_OUT = [
    ('do', 'press R; wait 40'), ('repeat', 'press A; wait 30', 'choice=2/2'),   # BN6's "MegaMan, jack out?" opens on No
    ('do', 'press LEFT; wait 20'), ('repeat', 'press A; wait 40', "place=Lan's Room", 20),
]
# his mother calls him down from his room
CALLED = [('until', 'chat=open', 300), PAGED, FREE, *STAIRS]


def after(acts, more=''):
    """Lan in his room after so many acts of an endless run, MegaMan's greeting in Lan's HP paged."""
    return f'CYBERWORLD_STATE_POS=1 {more}--scene home --run-depth {3 * acts + 1} --seed 3', [
        ('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]


def round_of(*chores):
    """She is at each of them in turn, at its place."""
    return [step for name, x, y in chores for step in (
        ('until', f'mom={name} busy at {x} {y}', 3000), ('until', f'mom!~{name}', 3000))]


def asks(x, y, face):
    return [('do', f'place {x} {y} {face}; wait 20'), ('repeat', 'press A; wait 30', 'chat=open', 4), PAGED, FREE]


def hour(name, acts, first, chores):
    start, home = after(acts)
    return dict(
        GUARDS=f"Lan's house in the {name}: his mother is at {first} as he comes down the stairs, then goes about the hour's chores, each at its place.",
        START=start,
        STEPS=home + JACK_OUT + [FREE] + STAIRS + [('expect', f'hour={name}'), ('expect', f'mom~{first} busy'), ('expect', 'dad=out'), *round_of(*chores)])


MANY = {
    'morning': dict(
        GUARDS="Lan's house as a run begins: his mother washes up as he comes down the stairs, then goes round the window, the plant and the TV and back to the sink.",
        START=ROOM,
        STEPS=[SETTLED, FREE] + STAIRS + [
            ('expect', 'hour=morning'), ('expect', 'mom~sink busy'), ('expect', 'dad=out'), ('expect', 'tv=opening'),
            *round_of(('sink', 68, -104), ('window', 88, -12), ('plant', -68, -105), ('tv', -28, -108), ('sink', 68, -104)),
        ]),
    'afternoon': hour('afternoon', 2, 'fridge', (('fridge', 72, -62), ('shoes', -56, 36), ('picture', 116, 22), ('tv', -28, -108))),
    'evening': hour('evening', 4, 'stove', (('stove', 74, -84), ('counter', 60, -84), ('door', -48, 36), ('fridge', 72, -62))),
    'asked': dict(
        GUARDS="A at Lan's mother: she speaks, stays by her chore meanwhile, says another thing the next time, and goes on with her round after it.",
        START=ROOM,
        STEPS=[SETTLED, FREE] + STAIRS + asks(68, -86, 7) + [
            ('expect', 'momasked=1 told 0 dined 0'), ('expect', 'mom~sink busy'), *asks(68, -86, 7), ('expect', 'momasked=2 told 0 dined 0'),
            ('do', 'place 20 -40 3'), ('until', 'mom~window busy', 3000),
        ]),
    'in-her-way': dict(
        GUARDS="Lan in the kitchen's way out as his mother is done with the dishes: she stays in there. Met on her way to the window she stops "
               "before him, then walks round him; where there is no way round she goes for something else.",
        START=ROOM,
        STEPS=[SETTLED, FREE] + STAIRS + [
            ('do', 'place 68 -66 7; wait 1500'), ('expect', 'mom~sink busy'),
            ('do', 'place 20 -40 3'), ('until', 'mom~window walks', 3000),
            ('do', 'place 68 -34 7; wait 120'), ('expect', 'mom~window walks at 68 -4'), ('keep', 'mom'), ('do', 'wait 20'), ('same', 'mom'),
            ('until', 'mom=window busy at 88 -12', 1200), ('expect', 'pos~68 -34 '),
            ('do', 'place 20 -40 3'), ('until', 'mom~plant walks', 3000), ('until', 'mom~plant walks at 14 -', 900),
            ('do', 'place -12 -104 5'), ('until', 'mom~tv|mom~sink|mom~window', 3000), ('expect', 'chat=closed'),
        ]),
    'front-door': dict(
        GUARDS="Lan in at his front door: his mother is on her way there, in the evening to listen for her husband, in the afternoon to the shoes, "
               "stops before him, answers there, and goes on; and she is about something else as he comes in the next time.",
        START=after(4)[0],
        STEPS=after(4)[1] + JACK_OUT + [FREE] + STAIRS + FRONT + [
            ('expect', 'mom~door walks'), ('until', 'mom~door walks at -3', 400), ('do', 'press A; wait 30'), ('expect', 'chat=open'), PAGED, FREE,
            ('do', 'press A; wait 30'), ('expect', 'chat=open'), PAGED, FREE, ('expect', 'momasked=2 told 0 dined 0'),
            ('until', 'mom~fridge busy', 3000), *FRONT, ('expect', 'mom~fridge busy'),
        ]),
    'no-running': dict(
        GUARDS="Lan running about the house for six seconds: his mother tells him not to, once, and he is free again.",
        START=ROOM,
        STEPS=[SETTLED, FREE] + STAIRS + [
            ('repeat', f'place 10 26 1; {RUNS}', 'chat=open', 8), PAGED, FREE,
            ('do', 'place 10 26 1; ' + '; '.join([RUNS] * 6)), ('expect', 'chat=closed'), ('expect', "place=Lan's House"),
        ]),
    'at-her-things': dict(
        GUARDS="BN6's own words on the fridge and on the pan, read with Lan's mother elsewhere: she has heard him at each, once a visit.",
        START=ROOM,
        STEPS=[SETTLED, FREE] + STAIRS + [('until', 'mom~plant busy', 3000)] + [
            step for spot in ('72 -60 1', '74 -88 1') for step in (
                ('do', f'place {spot}; wait 10; press A; wait 30'), ('expect', 'chat=open'), ('expect', 'talk=none'),
                ('repeat', 'press A; wait 12', 'talk=director', 40), PAGED, FREE,
                ('do', f'place {spot}; wait 20; press A; wait 30'), ('expect', 'chat=open'), PAGED, ('do', 'wait 30'), ('expect', 'held=none'))]),
    'dinner': dict(
        GUARDS="The night before the Nest: Lan's mother calls him down, his father is home, the four of them have dinner, and asked again each "
               "has a word of their own; the next such night they meet otherwise.",
        START=after(6)[0],
        STEPS=after(6)[1] + JACK_OUT + [
            *CALLED, ('expect', 'hour=night'), ('expect', 'dad=home'), ('expect', 'mom~dinner busy'),
            ('expect', 'momasked=0 told 0 dined 0'), *asks(4, -80, 1), ('expect', 'momasked=0 told 0 dined 1'),
            ('expect', "emblems~[Dinner's ready]"),
            *asks(4, -80, 1), *asks(60, -66, 7), ('expect', 'place=Lan\'s House'),
            ('restart', TITLE), *CONTINUE, *JACK_OUT, *CALLED, ('expect', 'dad=home'), ('expect', 'momasked=0 told 0 dined 1'), *asks(4, -80, 1),
        ]),
    'keynote': dict(
        GUARDS="SciLab's keynote watched in Lan's HP: the TV at home plays it, his mother calls him down, comes to meet him and tells him she "
               "was there, once; the TV goes on with it while he is home, and with its opening again at the next visit.",
        START=after(2, 'CYBERWORLD_KEYNOTE=on ')[0],
        STEPS=after(2)[1] + [('do', 'wait 60; keynote mail')] + RINGS + OPENS + WATCHED + JACK_OUT + [
            *CALLED, ('expect', 'mom~watching'), ('expect', 'tv=keynote'), ('expect', 'momasked=0 told 0 dined 0'),
            ('until', 'chat=open', 400), ('expect', 'mom~at -12 '), PAGED, FREE, ('expect', 'momasked=0 told 1 dined 0'),
            ('until', 'mom~shoes busy|mom~picture busy|mom~fridge busy|mom~tv busy', 3000), ('expect', 'tv=keynote'),
            ('do', 'place -40 -106 7; wait 10; press A; wait 30'), ('expect', 'talk=director'), PAGED, FREE,
            *UP, ('do', 'wait 300'), ('expect', 'chat=closed'), *STAIRS, ('expect', 'tv=keynote'), ('do', 'wait 200'), ('expect', 'chat=closed'),
            ('restart', TITLE), *CONTINUE, *JACK_OUT, FREE, ('do', 'wait 200'), ('expect', 'chat=closed'), *STAIRS,
            ('expect', 'tv=opening'), ('expect', 'mom~fridge'), ('expect', 'momasked=0 told 1 dined 0'),
        ]),
    'keynote-skipped': dict(
        GUARDS="The keynote left at its start, so nothing worth a tape: Lan's mother tells of it all the same, and the TV shows what it always does.",
        START=after(2, 'CYBERWORLD_KEYNOTE=on ')[0],
        STEPS=after(2)[1] + [('do', 'wait 60; keynote mail')] + RINGS + OPENS + SKIPPED + JACK_OUT + [
            *CALLED, ('expect', 'mom~watching'), ('expect', 'tv=opening'),
            ('until', 'chat=open', 400), PAGED, FREE, ('expect', 'momasked=0 told 1 dined 0'),
        ]),
    'continue-in-the-house': dict(
        GUARDS="The game quit by the fridge in Lan's house and gone on with: his mother is there, not where he stands but at another chore of the hour; "
               "he is free, and she comes to the fridge, answers, and goes on with her round.",
        START=after(2)[0],
        STEPS=after(2)[1] + JACK_OUT + [FREE] + STAIRS + [
            ('until', 'mom~picture busy', 3000),
            ('do', 'place 72 -48 7; wait 10; press START; wait 40; press UP; wait 10; press A; wait 60'), ('expect', 'chat=open'), PAGED, FREE,
            ('restart', TITLE), *CONTINUE, FREE, ('expect', "place=Lan's House"), ('expect', 'mom~shoes busy'),
            ('expect', 'pos~72 -48 '), ('do', 'hold DOWN+RIGHT 16; wait 10'), ('expect', 'pos!~72 -48 '), ('do', 'place 72 -48 7'),
            ('until', 'mom~fridge busy', 6000), *asks(72, -44, 7), ('until', 'mom~shoes busy', 3000)]),
}
