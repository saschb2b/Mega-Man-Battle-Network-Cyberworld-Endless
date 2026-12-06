"""BN6's camera follows MegaMan on every layer (issue #1016: on a player's
layer 30 the view stayed still while he walked out of the picture, the
PET's Save no help). The state's `camera` line names its holder:
`megaman` (BN6's map follows him), `board` (a liberation's pan), `still`
(mode 0 and no one holding it: the bug). The engine takes BN6's camera in
one place, a liberation's board (liberation_camera.c); the hold a board
won by a teammate never let go is `team-won`. Whatever leaves it still,
the layer's checkpoint (its arrival, the PET's Save) and the next layer's
start give it back to him (camera.c), and say so in the log: the `camera
still` dev step leaves it so by hand."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from liberation_board import BRIEFED, PRIZED, RESULT, Course  # noqa: E402

RUN = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 3 --run-depth 2 --dev quiet'

ARRIVE = [
    ('do', 'wait 150; mash A 300; wait 20'),                    # the arrival's words paged
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('expect', 'held=none'),
    ('until', 'camera=megaman', 300),
]
PAGED = ('repeat', 'press A; wait 30', 'held=none', 40)
STILL = [('do', 'camera still; wait 2'), ('expect', 'camera=still'), ('do', 'hold DOWN 40; wait 4'), ('expect', 'camera=still')]

MANY = {
    # The guard: the camera left still on a layer (as the board's hold left it), mended by the PET's Save, the
    # checkpoint MegaMan free and no board's pan under way.
    'mended-by-save': dict(START=RUN, STEPS=ARRIVE + STILL + [
        ('do', 'press START; wait 60'),
        ('expect', 'screen=pet'),
        ('do', 'press UP; wait 20; press A; wait 4'),           # its last row, Save
        ('repeat', 'press A; wait 10', 'talk=director', 8),     # "Run saved."
        ('expect', 'camera=megaman'),
        PAGED,
        ('do', 'hold UP 40; wait 4'),
        ('expect', 'camera=megaman'),
    ]),
    # ... and by the next layer's start: a camera left still went on through every layer after (BN6's map entry
    # keeps the camera's mode, camera_init).
    'mended-on-the-next-layer': dict(START=RUN, STEPS=ARRIVE + STILL + [
        ('do', 'by exit; wait 2'),
        ('until', 'layer=3', 900),
        ('until', 'screen=map', 600),
        ('until', 'camera=megaman', 300),
    ]),
}


# A board whose Darkloid a teammate deletes: the prize's switch back to MegaMan put him in play halfway, its pan
# home skipped once he was, and the camera stayed still on the board done, the next layers and through the PET's
# Save (the player's clip: a teammate by the exit pad, the board's PHASE/PAR panel gone).
def team_won():
    c = Course(('expect', 'mate1=Colonel 200/200 ready'))
    # (seed 5's team board: four phases of a command each, the last DarkHole Colonel's in the fourth; in the fifth
    # Colonel takes a BonusPanel and a panel, MegaMan walks to the Darkloid's ring and passes; in the sixth MegaMan
    # frees a panel of the ring, and Colonel takes the Darkloid from it)
    for _ in range(4):
        c.command('next').take().win(1)
        c.add(RESULT, ('repeat', 'press A; wait 20', 'inplay=Colonel', 40), ('repeat', 'press A; wait 20', 'board=move', 40))
        c.command('next').take().win(1).paged()
    c.add(('expect', 'darkholes=0'), ('expect', 'inplay=MegaMan'), ('do', 'press R; wait 10'),
          ('repeat', 'press A; wait 20', 'inplay=Colonel', 40), ('repeat', 'press A; wait 20', 'board=move', 40))
    c.bonus()
    c.command('next').take().win(1)
    c.add(RESULT, ('repeat', 'press A; wait 20', 'inplay=MegaMan', 40), ('repeat', 'press A; wait 20', 'board=move', 40))
    c.passed('next').add(('repeat', 'press A; wait 20', 'board=move', 60), ('expect', 'boardphase=6'), ('expect', 'inplay=MegaMan'))
    c.command('next', faces='ring').take().win(1)
    c.add(RESULT, ('repeat', 'press A; wait 20', 'inplay=Colonel', 40), ('repeat', 'press A; wait 20', 'board=move', 40))
    c.command('darkloid').take().win(1)
    c.add(RESULT, ('expect', 'darkloid~deleted'), PRIZED,
          ('expect', 'inplay=MegaMan'), ('expect', 'camera=megaman'),
          ('do', 'hold DOWN+RIGHT 40; wait 4'), ('expect', 'camera=megaman'))
    return c.steps


MANY['team-won'] = dict(START='--scene emu --seed 5 --run-depth 5 --dev dark,god,souls=1', STEPS=team_won(), NEEDS=('bn5',))
