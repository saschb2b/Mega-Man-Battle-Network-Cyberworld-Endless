"""A quit as a layer's exit is taken, then CONTINUE: the next layer, and
what the layer left had earned (the fuzz of quits' first find: from the
exit's warp to the arrival's checkpoint a quit kept the layer before from
its last checkpoint, its battles and their prizes lost). Here with the next
layer made and its checkpoint not saved yet; next_layer_in_the_dark.py quits
before it is made."""

START = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 4 --run-depth 2'

STEPS = [
    ('until', 'zenny>0|chips>30', 20000),     # a battle of layer 2's paid, in what BN6's dice drew
    ('expect', 'layer=2'),
    ('repeat', 'wait 4', 'leaving=made', 4000),   # the exit taken: the dark of its warp, some twenty frames (an until looks every sixty)
    ('expect', 'layer=3'),
    ('expect', 'saves=1'),                    # (layer 2's checkpoint alone: layer 3's not saved yet)
    ('keep', 'layer area zenny chips'),
    ('restart', '--scene title'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 2400),
    ('same', 'layer area zenny chips'),
]
