"""Mick's Navi and the ones who hide (docs/game/friend-duties/not-looking.md).
Three lost Navis in a dark corner and one pool of light. The layer deals the
corner, so the same pad finds the same three."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from home_pet import left_on  # noqa: E402

FLAG = 'CYBERWORLD_FRIENDS=1 CYBERWORLD_STATE_POS=1 '
FREE = ('until', 'held=none', 600)
GEAR = 'hp zenny bugfrags folder chips programs'


def dive(depth, seed=2, dev=''):
    return f'{FLAG}--scene emu --seed {seed} --run-depth {depth} --dev quiet,friends=9{dev}'


# (B closes whatever the arrival has to say)
MEET = [('do', 'wait 190; mash B 400; wait 60'), ('repeat', 'mash B 65; wait 40', 'held=none', 30), FREE,
        ('expect', "duty=Mick's Navi project 7")]
WALK = ('do', 'by patrol; wait 22; press A; wait 80')
ROWS = ('repeat', 'press A; wait 90', 'choice=1/2', 14)
LIGHT = [('do', 'wait 30; press A; wait 60'), ('expect', 'dutystage=1'), ('expect', 'search~out 0 of 3')]
OVER = ('until', 'dutystage=0', 4600)
# Seed 2: one behind the shogi piece in the middle, one at the left wall, on
# the right the one with the sign. The light stops short of each.
RIGHT = [('do', 'hold UP 24; hold RIGHT 40; wait 30'), ('until', 'search~out 1 of 3', 900)]
LEFT = [('do', 'hold LEFT 66; wait 30'), ('until', 'search~out 2 of 3', 1100)]
MIDDLE = [('do', 'hold RIGHT 22; wait 30'), ('until', 'search~out 3 of 3', 1100)]
ALL = RIGHT + LEFT + MIDDLE + [OVER]
PICK = [('repeat', 'press A; wait 70', 'pick~friend', 14), ('do', 'wait 60')]
TAKE = [('do', 'press A; wait 60'), ('repeat', 'press A; wait 70', 'patrol~away', 14), FREE]
SAVE = [('do', 'press START; wait 40; press UP; wait 10; press A; wait 60'), ('expect', 'chat=open'),
        ('repeat', 'press A; wait 20', 'chat=closed', 40), FREE]
CONTINUE = [('restart', FLAG + '--scene title --dev quiet'), ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=continue'), ('repeat', 'press A; wait 40', 'scene=emu')]

MANY = {
    'three': dict(
        GUARDS="Wait beside three of them until they come out. Quit before the thanks, CONTINUE and take one of three programs, once.",
        START=dive(1), STEPS=MEET + [('keep', GEAR), WALK, ROWS] + LIGHT + ALL + [
            ('expect', 'dutytimes=1 last 1 news 1'), ('expect', 'mick~played 1 came 3 met 1 here 3 guest 1'), ('same', GEAR),
            ('expect', 'emblems~[Not looking]'),
        ] + PICK + CONTINUE + PICK + [
            ('expect', 'dutytimes=1 last 1 news 1'), ('expect', 'mick~here 3'), ('same', GEAR),
        ] + TAKE + [('moved', 'programs', 1), ('same', 'hp zenny bugfrags folder chips')] + SAVE + [('keep', GEAR)] + CONTINUE + [
            ('until', 'patrol~away', 1200), ('do', 'wait 200'), FREE, ('expect', 'patrol~away'), ('same', GEAR),
        ]),
    'not-at-them': dict(
        GUARDS="Right in the face they run and hide somewhere else, and nobody gets braver by it. Beside them the same one comes out.",
        START=dive(1), STEPS=MEET + [WALK, ROWS] + LIGHT + [
            ('do', 'hold UP 40'), ('until', 'shy1~running', 90), ('expect', 'shy1~ran 1'), ('expect', 'shy1~nerve 0 '),
            ('until', 'shy1~hiding', 240), ('do', 'hold UP 14; hold LEFT 6'), ('until', 'search~out 1 of 3', 1100),
            ('expect', 'shy1~ran 1'),
        ]),
    'not-in-their-eyes': dict(
        GUARDS="The light on somebody's eyes, over the top of their thing and well off the floor, is right in their face as well.",
        START=dive(1), STEPS=MEET + [WALK, ROWS] + LIGHT + [
            ('do', 'hold LEFT 30; wait 20; hold UP 56; wait 14'), ('expect', 'shy0~ran 0'), ('do', 'hold LEFT 24'),
            ('until', 'shy0~running', 60), ('expect', 'shy0~ran 1'), ('expect', 'shy0~nerve 0 '), ('expect', 'shy1~ran 0'),
        ]),
    'later': dict(
        GUARDS="On a later dive one of them hides like somebody else, in the dark they change places on tiptoe, and the lamp is out sooner.",
        START=dive(1), STEPS=MEET + [WALK, ROWS] + LIGHT + ALL + [
            ('expect', 'mick~played 1 came 3 met 1'), ('restart', dive(1, 3)),
        ] + MEET + [WALK, ROWS] + LIGHT + [
            ('expect', 'shy0~way 12 '), ('expect', 'shy1!~way 12 '), ('until', 'shy0~sneaking|shy1~sneaking|shy2~sneaking', 1500),
            ('until', 'dutystage=0', 2700), ('expect', 'dutytimes=1 last 2 news 2'),
        ]),
    'nobody': dict(
        GUARDS="Leave the light where it is for the whole song. Nobody comes out, and what he sat on is still something.",
        START=dive(1), STEPS=MEET + [('keep', GEAR), WALK, ROWS] + LIGHT + [
            OVER, ('expect', 'dutytimes=0 last 2 news 2'), ('expect', 'mick~came 0 met 0 here 0 guest 0'),
        ] + CONTINUE + [
            ('repeat', 'press A; wait 70', 'patrol~away', 20), FREE, ('moved', 'bugfrags', 1), ('same', 'hp zenny folder chips programs'),
        ]),
    'one': dict(
        GUARDS="One out and the lamp switched off. A CONTINUE still knows it was one, and there is one program to take.",
        START=dive(1), STEPS=MEET + [('keep', GEAR), WALK, ROWS] + LIGHT + RIGHT + [
            ('do', 'hold B 60'), OVER, ('expect', 'dutytimes=0 last 2 news 2'), ('expect', 'mick~came 1 met 1 here 1'),
        ] + CONTINUE + PICK + [('expect', 'mick~here 1')] + TAKE + [('moved', 'programs', 1), ('same', 'hp zenny bugfrags folder chips')]),
    'not-now': dict(
        GUARDS="No at the question or a look inside costs nothing. No at the prize leaves them waiting with it.",
        START=dive(1), STEPS=MEET + [
            ('keep', GEAR), WALK, ROWS, ('do', 'press B; wait 60'), FREE, ('expect', 'patrol~duty'), ('expect', 'dutystage=0'),
            ('do', 'press A; wait 80'), ROWS,
        ] + LIGHT + [
            ('do', 'hold B 60'), ('until', 'dutystage=0', 300), FREE, ('expect', 'patrol~duty'), ('expect', 'dutytimes=0 last 0 news 0'), ('same', GEAR),
            ('do', 'press A; wait 80'), ROWS,
        ] + LIGHT + ALL + PICK + [
            ('do', 'press B; wait 60'), FREE, ('expect', 'patrol~duty'), ('same', GEAR), ('do', 'press A; wait 80'),
        ] + PICK + TAKE + [('moved', 'programs', 1)]),
    'own-song': dict(
        GUARDS="A song of the player's own on the run rests under the scene, its capsule out of the picture, and goes on after it.",
        START=dive(1, dev=',recordings'), FILES=left_on('0 13'), STEPS=MEET + [
            ('expect', 'runmusic=bn6:13 plays'), ('expect', 'capsule~song'), WALK, ROWS,
        ] + LIGHT + [
            ('expect', 'runmusic=bn6:13 held'), ('expect', 'capsule~off'), ('do', 'hold B 60'), OVER,
            ('until', 'runmusic=bn6:13 plays', 120), ('expect', 'capsule~song'),
        ]),
    'ds-song': dict(
        GUARDS="A layer's song on the DS's own driver is silent under the scene as well, and goes on after it.",
        START=dive(1).replace('--dev', '--net-biome x0 --dev'), NEEDS=('bn5',), STEPS=MEET + [
            ('expect', 'dsmusic~13 plays'), WALK, ROWS,
        ] + LIGHT + [
            ('expect', 'dsmusic~13 held'), ('do', 'hold B 60'), OVER, ('until', 'dsmusic~13 plays', 120),
        ]),
    'gift-first': dict(
        GUARDS="Mr.Prog's Dive Gift or theirs, never both. With his in the bag there is still something under the crate.",
        START=dive(1), STEPS=MEET + [
            ('do', 'by gift; wait 10; press A; wait 60'), ('repeat', 'press A; wait 60', 'pick~gift', 14), ('do', 'wait 60; press A; wait 60'),
            ('repeat', 'press A; wait 60', 'chat=closed', 14), FREE, ('keep', GEAR), WALK, ROWS,
        ] + LIGHT + ALL + [
            ('repeat', 'press A; wait 70', 'patrol~away', 20), FREE, ('moved', 'bugfrags', 1), ('same', 'hp zenny folder chips programs'),
        ]),
}
