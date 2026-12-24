"""Everybody in Dr. Hikari's lab moves as they can, and the game under the
scene goes on (docs/game/base-camp.md). The other MegaMan's stand has two
animations, its lamp on and off, and was told a person's fourth: BN6 took
stray bytes for it. A GBA gets over them. A PSP did not, so from his first
evening home on the game stood still under every scene, nobody in it said a
word, and the run after it never came
(docs/engine/emulation/psp-and-ds.md)."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base_camp import NEEDS  # noqa: E402

HE_IS_HOME, TYPED, ALBUM, RISES, STOPPED, DOOR, DREW, BREAKFAST, SHH = 15, *range(18, 26)


def scene(n):
    return f'--scene town --seed 2 --setup endless --run-depth 13 --dev story={n}'


def goes_on(n):
    """A while into the scene: its words come, and the game's frames are counted by the game."""
    return [('until', f'camp={n}', 600), ('do', 'wait 30'), ('expect', 'campposes=own'), ('keep', 'gameframe'), ('do', 'wait 240'),
            ('moved', 'gameframe', '>=200'), ('expect', 'campposes=own'), ('repeat', 'press A; wait 24', 'campline>=0', 60)]


def told_in_turn(first, *rest):
    return dict(NEEDS=NEEDS, START=scene(first), STEPS=goes_on(first) + [s for n in rest for s in (('restart', scene(n)), *goes_on(n))])


MANY = {
    'he-is-home': dict(GUARDS="His first evening at the lab, on his stand.", **told_in_turn(HE_IS_HOME)),
    'before-it-stops': dict(GUARDS="The three nights the program is looked for.", **told_in_turn(TYPED, ALBUM, RISES)),
    'once-it-stands-there': dict(GUARDS="The morning it has stopped, its door, and what it drew.", **told_in_turn(STOPPED, DOOR, DREW)),
    'and-after': dict(GUARDS="The breakfast, and the last evening.", **told_in_turn(BREAKFAST, SHH)),
}
