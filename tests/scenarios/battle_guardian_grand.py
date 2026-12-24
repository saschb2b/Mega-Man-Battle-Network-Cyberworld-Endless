"""Bass at his stone and Gregar in the Nest. The camera leaves the
passage for their pose, finds them again after battle, then holds on
the way out while the barrier actually opens."""

INTRO = [
    ('until', 'staging=approach', 12000),
    ('expect', 'barrier=shut'),
    ('until', 'card=grand', 600),
    ('expect', 'staging=pose'),
    ('expect', 'vignette=clear'),
    ('expect', 'met=beside'),
    ('expect', 'camera=arena'),
    ('expect', 'exitpad=shut'),
]

AFTER = [
    ('until', 'phase=custom|phase=fight', 2400),
    ('expect', 'battle=guardian'),
    ('expect', 'bustingby=boss'),
    ('until', 'guardian~beaten', 10000),
    ('repeat', 'wait 8', 'staging=logout', 200),
    ('expect', 'camera=arena'),
    ('repeat', 'wait 5', 'staging=crystal', 40),
    ('expect', 'barrier=shut'),
    ('until', 'data=fresh|data=waiting', 300),
    ('expect', 'camera=megaman'),
    ('until', 'staging=opening', 6000),
    ('expect', 'data=taken'),
    ('until', 'exitpad=open', 180),
    ('expect', 'barrier=open'),
    ('until', 'staging=off', 180),
    ('expect', 'camera=megaman'),
]

MANY = {
    'bass': dict(
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 19 --net-biome 6 --dev onehit,quiet,hp=1000,god',
        STEPS=INTRO + [('expect', 'cardsays~Bass')] + AFTER),
    'gregar': dict(
        # A hit can delete a fresh profile in one frame, before god restores HP.
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 2 --run-depth 19 --dev onehit,quiet,hp=1000,god',
        STEPS=INTRO + [('expect', 'cardsays~Gregar')] + AFTER),
}
