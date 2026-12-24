"""Sky's rounds and its dark (docs/game/field-games.md, Lights out): a
HeelNavi on his round who meets MegaMan is the layer's next battle, and
walked into from behind he is the one surprised. On an act's second layer
the power is out: a meeting costs some of the light, a cyberbattery fills
it, the last one brings the power back, a switch lights the floor while
MegaMan stands on it."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from layer_firestorm import ARRIVE, CONTINUE, WIN  # noqa: E402
from layer_lookouts import sneak  # noqa: E402

PAGED = ('repeat', 'press A; wait 30', 'chat=closed', 20)
# (on the first one's round, until he has come: his shout, and the battle)
MET = [('do', 'by watched'), ('until', 'chat=open|screen=battle', 900)]
# (the power goes as MegaMan is free to walk, the words a second later)
DARK = [*ARRIVE, PAGED, ('expect', 'areagame=blackout'), ('expect', 'power=out')]


def sky(seed=3, depth=4, dev='quiet,god'):
    return f'CYBERWORLD_STATE_POS=1 --scene emu --net-biome 2 --run-depth {depth} --seed {seed} --dev {dev}'


def battery(n):
    """MegaMan walks onto battery `n` and takes it."""
    return [('do', f'by battery{n}; hold AHEAD 30'), ('until', f'batteriestaken={n}', 120)]


MANY = {
    'met': dict(
        GUARDS='On his round: the first shouts, the battle is the layer\'s own on even ground, and he is gone when MegaMan is back, on '
               'this visit and after a CONTINUE. The next says nothing. The lights stay on through an act\'s first layer.',
        START=sky(),
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=blackout'), ('expect', 'walkersgone=0'), ('expect', 'batteries=0'), ('expect', 'power=on'),
            *MET,
            ('expect', 'chat=open'), ('expect', 'walkersgone=1'),
            ('repeat', 'press A; wait 30', 'screen=battle', 20),
            ('expect', 'battle=patrol'),
            *WIN,
            ('expect', 'battles=1'), ('expect', 'walkersgone=1'), ('expect', 'power=on'),
            *CONTINUE,
            ('expect', 'walkersgone=1'), ('expect', 'battles=1'),
            ('do', 'wait 130; by watched2'),
            ('until', 'screen=battle', 900),
            ('expect', 'battle=patrol'), ('expect', 'walkersgone=2'), ('expect', 'chat=closed'),
            *WIN,
            ('expect', 'battles=2'),
        ]),
    'from-behind': dict(
        GUARDS='MegaMan runs into his back: no shout, a battle with a column of the enemy\'s ground.',
        START=sky(),
        STEPS=[
            *ARRIVE,
            ('do', 'by walker; hold B+AHEAD 40'),
            ('until', 'screen=battle', 600),
            ('expect', 'battle=ambush'), ('expect', 'walkersgone=1'), ('expect', 'chat=closed'),
            *WIN,
            ('expect', 'battles=1'), ('expect', 'walkersgone=1'),
        ]),
    'under-the-map': dict(
        GUARDS='While MegaMan stands and reads the map nobody comes; as he walks on under it they do, and the battle closes it.',
        START=sky(),
        STEPS=[
            *ARRIVE,
            ('do', 'by watched; press SELECT; wait 20'), ('expect', 'map=open'), ('keep', 'walker'),
            ('do', 'wait 600'), ('expect', 'map=open'), ('expect', 'walkersgone=0'),
            ('repeat', 'hold LEFT 8; hold RIGHT 8', 'walkersgone=1', 60),
            ('until', 'chat=open', 120), ('expect', 'map!=open'),
        ]),
    'lights-out': dict(
        GUARDS='The second layer: the power goes as MegaMan arrives, his light in the middle of its five sizes. A meeting costs one, a '
               'battery gives them all, the second the power; what has been, a CONTINUE keeps.',
        START=sky(depth=5),
        STEPS=[
            *DARK,
            ('expect', 'light=3'), ('expect', 'batteries=2'), ('expect', 'batteriestaken=0'),
            *MET, ('repeat', 'press A; wait 30', 'screen=battle', 20), ('expect', 'battle=patrol'), *WIN,
            ('expect', 'light=2'), ('expect', 'power=out'),
            *CONTINUE,
            ('expect', 'light=2'), ('expect', 'power=out'), ('expect', 'walkersgone=1'),
            *battery(1), ('expect', 'light=5'), ('expect', 'power=out'),
            *CONTINUE,
            ('expect', 'light=5'), ('expect', 'power=out'), ('expect', 'batteriestaken=1'),
            *battery(2), ('expect', 'power=back'),
            ('until', 'chat=open', 200), PAGED,
            *CONTINUE,
            ('expect', 'power=back'), ('expect', 'batteriestaken=2'), ('expect', 'chat=closed'),
        ]),
    'on-the-switch': dict(
        GUARDS='The floor is lit for as long as MegaMan stands on a switch, and the patrols walk on under it.',
        START=sky(depth=5),
        STEPS=[
            *DARK,
            ('expect', 'switched=no'),
            ('do', 'by switch; hold AHEAD 32; wait 20'), ('expect', 'switched=yes'), ('expect', 'power=out'),
            ('do', 'hold AHEAD 40; wait 20'), ('expect', 'switched=no'), ('expect', 'light=3'),
        ]),
    'sneakrun': dict(
        GUARDS='A SneakRun bought and used: a patrol doesn\'t hear MegaMan, whichever way he comes, and is the one surprised.',
        START=sky(seed=7, depth=5, dev='quiet,god,zenny=6000'),
        STEPS=[
            *DARK, *sneak(300), PAGED,
            *MET,
            ('until', 'screen=battle', 300), ('expect', 'battle=ambush'), ('expect', 'chat=closed'),
            *WIN,
            ('expect', 'light=3'),
        ]),
    'on-an-older-net': dict(
        GUARDS='An act dressed as BN4\'s comp stands on another map of BN6\'s: the same rounds, the same dark.',
        START=sky(seed=12, depth=5), NEEDS=('bn5', 'bn4'),
        STEPS=[
            *DARK,
            ('expect', 'areafrom=bn4'), ('expect', 'light=3'), ('expect', 'walkers>=2'),
            *MET, ('repeat', 'press A; wait 30', 'screen=battle', 20), ('expect', 'battle=patrol'),
            *WIN[:-1], PAGED, ('until', 'held=none', 600),            # (MegaMan has a word on whose virus that was)
            ('expect', 'light=2'),
            *battery(1), *battery(2), ('expect', 'power=back'),
        ]),
    'switched-off': dict(
        GUARDS='Area games off on the EXTRAS page: nobody walks a round, the light stays on, and Sky has its random battles.',
        START=sky(dev='god') + ' --setup endless,0,0,0,0,128',
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=none'),
            ('repeat', 'hold LEFT 40; hold RIGHT 40', 'screen=battle', 60),
            ('expect', 'battle!=patrol'),
        ]),
    'the-act-walked': dict(
        GUARDS='The autopilot through both of the act\'s layers, the second in the dark, and out by their exits.',
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --net-biome 2 --run-depth 4 --seed 3 --dev quiet,god,onehit,hp=1000',
        STEPS=[
            ('expect', 'areagame=blackout'),
            ('until', 'layer=5', 30000), ('expect', 'areagame=blackout'),
            ('until', 'layer=6', 30000), ('expect', 'areagame=none'),
        ]),
}
