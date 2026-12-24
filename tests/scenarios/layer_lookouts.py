"""The Undernet's lookouts (docs/game/field-games.md): seen by one or
walking into one starts the layer's next battle, and he is gone after it.
A SneakRun hides MegaMan, the EXTRAS switch brings the random battles
back."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from layer_keepers import BUY, leave  # noqa: E402

ARRIVE = [('do', 'wait 150; mash A 300; wait 20'), ('repeat', 'mash A 60; wait 30', 'chat=closed'),
          ('until', 'held=none', 600)]
CONTINUE = [
    ('restart', '--scene title'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 2400),
]
# (past the half a scene's grace, on the line the first of them keeps)
SEEN = [('do', 'wait 130; by watched'), ('until', 'chat=open|screen=battle', 600)]
WIN = [
    ('until', 'phase=custom', 1500),
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('do', 'wipe'), ('until', 'phase=results', 900),
    ('repeat', 'press A; wait 40', 'doing=map', 20),
    ('until', 'held=none', 600),
]


def sneak(heal):
    """A SneakRun from the layer's Net Dealer and out of the PET, zenny for
    it at hand. `heal` is what his heal costs in this act: his tool is on
    the row under it."""
    return [
        ('do', 'by shop; wait 10'),
        ('repeat', 'press A; wait 30', 'screen=shop'),
        ('do', 'wait 105'),
        ('repeat', 'press DOWN; wait 14', f'price={heal}', 8),
        ('repeat', 'press DOWN; wait 14', 'price=500', 2),
        ('do', BUY),
        ('expect', 'subchips~sneakrun 1'),
        *leave(),
        ('do', 'press START; wait 40; press DOWN; wait 10; press A; wait 65' + '; press DOWN; wait 14' * 3),
        ('expect', 'screen=subchip'),
        ('repeat', 'press A; wait 40', 'choice=1/2'),
        ('do', 'press A; wait 60'),
        ('repeat', 'press A; wait 30', 'subchips~sneakrun 0', 8),
        ('repeat', 'press B; wait 40', 'doing=map', 8),
        ('until', 'held=none', 600),
    ]


def undernet(seed=3, depth=13, dev='god'):
    return f'CYBERWORLD_STATE_POS=1 --scene emu --seed {seed} --run-depth {depth} --dev {dev}'


MANY = {
    'seen': dict(
        GUARDS='On a line for a third of a second: the first shouts, the battle is the layer\'s own on even ground, and he '
               'is gone when MegaMan is back, on this visit and after a CONTINUE. The next to see him says nothing.',
        START=undernet(),
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=lookouts'), ('expect', 'lookoutsgone=0'), ('expect', 'battles=0'),
            *SEEN,
            ('expect', 'chat=open'), ('expect', 'lookoutsgone=1'),
            ('repeat', 'press A; wait 30', 'screen=battle', 20),
            ('expect', 'battle=lookout'),
            *WIN,
            ('expect', 'battles=1'), ('expect', 'lookoutsgone=1'),
            *CONTINUE,
            ('expect', 'lookoutsgone=1'), ('expect', 'battles=1'),
            ('do', 'wait 130; by watched2'),
            ('until', 'screen=battle', 600),
            ('expect', 'battle=lookout'), ('expect', 'lookoutsgone=2'), ('expect', 'chat=closed'),
            *WIN,                                     # (and MegaMan free after it: held for good, once)
            ('expect', 'battles=2'),
        ]),
    'caught': dict(
        GUARDS='MegaMan walks into one from behind: a battle with a column of the enemy\'s ground.',
        START=undernet(),
        STEPS=[
            *ARRIVE,
            ('do', 'wait 130; by lookout; hold AHEAD 40'),
            ('until', 'screen=battle', 600),
            ('expect', 'battle=ambush'), ('expect', 'lookoutsgone=1'), ('expect', 'chat=closed'),
            *WIN,
            ('expect', 'battles=1'), ('expect', 'lookoutsgone=1'),
        ]),
    'caught-in-a-crowd': dict(
        GUARDS='The same on a layer with fifteen Navis, whose bodies filled BN6\'s 32 places for what overlaps: his was dropped and '
               'MegaMan walked through him (src/emu/map_bodies.h).',
        START=undernet(seed=13, depth=29, dev='god,quiet') + ' --net-biome 5', NEEDS=('bn5', 'bn4'),
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=lookouts'),
            ('do', 'wait 130; by lookout; hold AHEAD 40'),
            ('until', 'screen=battle', 600),
            ('expect', 'battle=ambush'), ('expect', 'lookoutsgone=1'),
        ]),
    'left-under-the-shout': dict(
        GUARDS='The game quit as he shouts: the CONTINUE has MegaMan where he was seen, the shout again and his battle, once.',
        START=undernet(),
        STEPS=[
            *ARRIVE, *SEEN, ('expect', 'chat=open'), ('expect', 'lookoutsgone=1'),
            *CONTINUE,
            ('until', 'chat=open', 600), ('expect', 'lookoutsgone=1'),
            ('repeat', 'press A; wait 30', 'screen=battle', 20),
            ('expect', 'battle=lookout'),
            *WIN,
            ('do', 'wait 300'),
            ('expect', 'doing=map'), ('expect', 'battles=1'), ('expect', 'lookoutsgone=1'),
        ]),
    'sneakrun': dict(
        GUARDS='A SneakRun bought and used: nobody sees MegaMan on a line, until its walk is done.',
        START=undernet(seed=20, depth=14, dev='god,zenny=6000'),
        STEPS=[
            *ARRIVE, *sneak(600),
            ('do', 'by watched; wait 400'),
            ('expect', 'doing=map'), ('expect', 'lookoutsgone=0'), ('expect', 'battles=0'),
        ]),
    'switched-off': dict(
        GUARDS='Area games off on the EXTRAS page: nobody stands there, and the Undernet has its random battles.',
        START=undernet() + ' --setup endless,0,0,0,0,128',
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=none'),
            ('repeat', 'hold LEFT 40; hold RIGHT 40', 'screen=battle', 60),
            ('expect', 'battle!=lookout'),
        ]),
    'the-act-walked': dict(
        GUARDS='The autopilot through both of the act\'s Undernet layers: their exit pads open with no random battle owed.',
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 13 --dev god,onehit,hp=1000',
        STEPS=[
            ('expect', 'areagame=lookouts'),
            ('until', 'layer=14', 30000), ('expect', 'areagame=lookouts'),
            ('until', 'layer=15', 30000), ('expect', 'areagame=none'),
        ]),
}
