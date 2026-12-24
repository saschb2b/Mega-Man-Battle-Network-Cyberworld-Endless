"""His Cross is his class (docs/game/field-games.md): a Cross the run holds
adds its Navi's way to the area's game. EraseCross deletes a lookout with an
A, TomahawkCross has longer to chop, SpoutCross walks through the fire,
ElecCross keeps its light in the dark. Any other Cross plays it as everybody
does."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from layer_blackout import DARK, MET  # noqa: E402
from layer_firestorm import ARRIVE, OVER, SAID  # noqa: E402
from layer_kitchen import begin, cut  # noqa: E402
from layer_lookouts import WIN  # noqa: E402


def holding(cross, biome, depth=5, seed=3, dev='quiet,hp=200/200'):
    """A run that brought Cross `cross` (its navi, 1 to 10)."""
    return (f'CYBERWORLD_STATE_POS=1 --scene emu --net-biome {biome} --run-depth {depth} --seed {seed} '
            f'--setup endless,0,0,0,{cross} --dev {dev}')


MANY = {
    'erase-cross': dict(
        GUARDS='An A beside a lookout and he is gone: no shout, no battle, nothing held afterwards. Walked into, the next one '
               'is a battle all the same.',
        START=holding(4, 5, depth=4, dev='quiet,god'),
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=lookouts'), ('expect', 'trick=EraseCross'),
            ('do', 'by lookout; press A; wait 20'), ('expect', 'held!=none'),
            ('until', 'held=none', 120),
            ('expect', 'lookoutsgone=1'), ('expect', 'battles=0'), ('expect', 'screen=map'),
            ('do', 'hold AHEAD 30; wait 60'), ('expect', 'battles=0'), ('expect', 'screen=map'),   # (nobody there)
            ('do', 'by lookout2; hold AHEAD 40'), ('until', 'screen=battle', 600),
            ('expect', 'battle=ambush'), ('expect', 'lookoutsgone=2'),
            *WIN,
            ('expect', 'battles=1'), ('expect', 'lookoutsgone=2'),
        ]),
    'another-cross': dict(
        GUARDS='With ElecCross, which has nothing to do with them, an A beside a lookout is a touch like any other: his battle.',
        START=holding(2, 5, depth=4, dev='quiet,god'),
        STEPS=[
            *ARRIVE,
            ('expect', 'trick=none'),
            ('do', 'by lookout; press A'), ('until', 'screen=battle', 600), ('expect', 'battle=ambush'),
        ]),
    'tomahawk-cross': dict(
        GUARDS='Six seconds for a carrot and not four, for the same grams.',
        START=holding(7, 3, dev='quiet,hp=200/60'),
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=kitchen'), ('expect', 'trick=TomahawkCross'),
            *begin(1), ('expect', 'cutclock>300'), ('expect', 'cutclock<=360'),
            ('do', 'wait 250'), ('expect', 'cutnext!=none'),
            ('until', 'chat=open', 900), ('repeat', 'press A; wait 30', 'chat=closed', 12), ('until', 'held=none', 600),
            *cut(2), ('expect', 'hp=126/200'), ('expect', 'grams=40'),
        ]),
    'spout-cross': dict(
        GUARDS='Out in the open, on the side the fire comes from: the whole storm goes over him and takes nothing.',
        START=holding(6, 11),
        STEPS=[
            *ARRIVE,
            ('expect', 'areagame=firestorm'), ('expect', 'trick=SpoutCross'),
            ('do', 'by cube1'), *SAID, *OVER,
            ('expect', 'hp=200/200'), ('expect', 'held=none'), ('expect', 'doing=map'),
        ]),
    'elec-cross': dict(
        GUARDS='The power goes and his light is whole, on the gauge too, and a meeting takes none of it.',
        START=holding(2, 2, dev='quiet,god'),
        STEPS=[
            *DARK,
            ('expect', 'trick=ElecCross'), ('expect', 'light=5'),
            *MET, ('repeat', 'press A; wait 30', 'screen=battle', 20), ('expect', 'battle=patrol'), *WIN,
            ('expect', 'light=5'), ('expect', 'power=out'), ('expect', 'walkersgone=1'),
        ]),
}
