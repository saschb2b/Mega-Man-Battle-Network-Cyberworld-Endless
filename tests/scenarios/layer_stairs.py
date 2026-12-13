"""The foot of Mr. Weather Comp's stair stays behind MegaMan (#1128).
Walk up and back down to ground level inside the original map's bridge
rectangle. Priority 3 there hid him under the last step on both trips."""

START = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 8 --net-biome 14 --run-depth 8 --dev quiet,xroms=0'
STEPS = [
    ('do', 'wait 150; mash A 300; wait 400'),
    ('expect', 'held=none'),
    ('do', 'place -28 -48 7; wait 20; hold UP+LEFT 95; wait 6'),
    ('expect', 'pos~-28 -205 64 '),
    ('expect', 'fieldpriority=2'),
    ('do', 'hold DOWN+RIGHT 84; wait 6'),
    ('expect', 'pos~-28 -59 0 '),
    ('expect', 'fieldpriority=2'),
]
