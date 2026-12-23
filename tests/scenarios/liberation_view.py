"""L held on a dark layer's board is BN5's L view (docs/game/liberation/building/words-and-banners.md):
the D-pad moves the camera, B faster, MegaMan stands, and L let go brings it
back to him. A player's report (Discord, 22 December 2026): L brought up
BN6's own word from Lan instead, MegaMan held under its box and the view
left open, drifting by whatever was held as he pressed it. BN6's L speaks
there once the story's first mail is in, which every profile has from its
first guardian on, so each course has it in (event flag 0x1CA0). The state
says `boardview` and `cameraoff` (across, down). What the view's panels
hold is the cartridge's own: tools/bn5_ds.py checks it against the ROMs.
`staletiles` counts the floor's tiles in the picture that are not the map's.
The view opened lights each enemy's reach, and for 30 frames the floor's
picture is made again; a camera still on its way right as those end had the
column just come in written over with one gone by."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from liberation_board import BRIEFED, DARK, Course  # noqa: E402

START = 'CYBERWORLD_STATE_POS=1 ' + DARK
MAILED = ('do', 'flags 0x1CA0 0x1CA0 1; wait 5')
QUIET = [('expect', 'chat=closed'), ('expect', 'held=none')]
HOME = [('expect', 'boardview=shut'), ('until', 'camera=megaman', 120), ('expect', 'cameraoff=0 0')]
# ... and A beside a dark panel opens his command as ever
FREE = Course().command('dark').steps[len(BRIEFED):]

MANY = {
    'look': dict(NEEDS=('bn5',), START=START, GUARDS="BN5's L view: no word of BN6's, the camera by the D-pad, home as L is let go.", STEPS=BRIEFED + [
        MAILED,
        ('do', 'press L; wait 20'), *QUIET, *HOME,
        ('keep', 'stands'),
        ('do', 'hold L 10'), ('expect', 'boardview=open'), ('expect', 'cameraoff=0 0'),
        ('do', 'hold L+DOWN 5'), ('expect', 'cameraoff=0 20'),
        ('do', 'hold L+B+DOWN 5'), ('expect', 'cameraoff=0 60'),
        ('do', 'hold L+B+UP 5; hold L+RIGHT 5; hold L 30'), ('expect', 'cameraoff=20 20'),
        ('do', 'hold L+LEFT 10; hold L+UP 10; hold L 10'), ('expect', 'cameraoff=-20 -20'),
        ('do', 'wait 2'), *HOME, *QUIET,
        # (as reported: a way held before L, and after it)
        ('do', 'hold LEFT 2; hold LEFT+L 5; hold LEFT 2; wait 2'), *HOME, *QUIET,
        *FREE,
    ]),
    'floor': dict(NEEDS=('bn5',), START=START, GUARDS="The floor is the board's to the picture's edge, wherever the view goes.", STEPS=BRIEFED + [
        MAILED, ('expect', 'staletiles=0'),
        ('do', 'hold L+B+DOWN 20; hold L+B+RIGHT 14; hold L 5'), ('expect', 'cameraoff=112 160'), ('expect', 'staletiles=0'),
        ('do', 'wait 2'), *HOME, ('expect', 'staletiles=0'),
        ('do', 'hold L+B+LEFT 22; hold L+B+RIGHT 12; hold L 5'), ('expect', 'cameraoff=-24 28'), ('expect', 'staletiles=0'),
    ]),
    'plain': dict(START=START, GUARDS="With BN6's ROM alone the board has no such view: L does nothing, and he walks on under it.", STEPS=BRIEFED + [
        MAILED, ('expect', 'boardlook=plain'),
        ('do', 'press L; wait 20'), *QUIET,
        ('do', 'hold L+DOWN 10'), ('expect', 'boardview=shut'), ('expect', 'camera=megaman'), *QUIET,
        *FREE,
    ]),
}
