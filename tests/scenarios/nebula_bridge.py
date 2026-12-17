"""#1149. Cross Nebula's raised walkway between two four-panel ramps.
Walk on the plate and the corner beside the Mystery Data before descending."""
START = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 3 --net-biome x3 --run-depth 3 --dev quiet'
NEEDS = ('bn5',)
STEPS = [
    ('do', 'wait 275; mash A 130; wait 35; place 20 12 7; wait 5'),
    ('expect', 'pos~20 12 0 '),
    ('do', 'hold UP+LEFT 129'),
    ('expect', 'pos~20 -179 64 '),
    ('do', 'hold UP+RIGHT 144'),
    ('expect', 'pos~163 -179 64 '),
    ('do', 'hold DOWN+RIGHT 11; hold UP+RIGHT 16; hold DOWN+RIGHT 130; wait 4'),
    ('expect', 'pos~173 24 0 '),
]
