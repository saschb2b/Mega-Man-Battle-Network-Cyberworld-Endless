"""Issue #1000: a CONTINUE whose checkpoint (run.state) does not load goes
back to the title, which says so, and keeps the run's files. It ran BN6
from its power-on under the black screen, its own title and music; its
CONTINUE took BN6's own save onto the layer, MegaMan at 100 HP and the
folder damaged chips, and the next checkpoint wrote over the run."""

START = '--scene emu --seed 3 --run-depth 2 --dev quiet'

STEPS = [
    ('do', 'wait 150; mash A 300; wait 20'),                    # the arrival's words paged
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('restart', '--scene title'),
    ('keep', 'saved'),
    ('damage', 'run.state'),                                    # a copy cut short
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu|unloaded=up'),
    ('until', 'scene=title', 300),                              # back, never BN6's own title under the black
    ('expect', 'unloaded=up'),
    ('expect', 'title=menu'),
    ('same', 'saved'),
    ('do', 'wait 600; mash START 200; mash A 400; wait 300'),   # what the player pressed through BN6's title
    ('untouched', 'run.state'),
]
