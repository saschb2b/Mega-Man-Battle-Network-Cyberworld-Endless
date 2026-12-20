"""#1170. Walk both sides of Oran's ground flight up to the raised hub
and back. A missing step at the crest lets MegaMan walk under the hub."""
START = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 249 --net-biome x4 --run-depth 5 --dev quiet'
NEEDS = ('bn5',)
STEPS = [('do', 'wait 250; mash B 300; wait 400; mash B 250; wait 100')]
for y in (-180, -148):
    STEPS += [
        ('do', f'place 124 {y} 1; wait 20'),
        ('expect', f'pos~124 {y} 0 '),
        ('do', 'hold UP+RIGHT 54'),
        ('expect', f'pos~208 {y} 32 '),
        ('do', 'hold UP+RIGHT 53; wait 8'),
        ('expect', f'pos~293 {y} 64 '),
        ('do', 'hold DOWN+LEFT 54'),
        ('expect', f'pos~211 {y} 33 '),
        ('do', 'hold DOWN+LEFT 53; wait 8'),
        ('expect', f'pos~124 {y} 0 '),
    ]
