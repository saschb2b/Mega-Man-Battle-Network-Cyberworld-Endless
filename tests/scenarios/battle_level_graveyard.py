"""A battle's Busting Level and time after it, in BN6's own Graveyard: its
map's data lies over the battle's state, and a win there was written down
with level 57 and a time to match. The run log, the statistics, BUSTING S
and the BBS's rank requests read both on the map (a request for level 9
and up counted any win there). They are kept from the battle itself now
(src/director/battle_clock.c)."""

# (seed 1's act 6 is BN6's Graveyard, its map BN6's own)
START = 'layer --seed 1 --run-depth 18 --dev god,onehit,quiet'

STEPS = [
    ('do', 'foes 01@52'),                             # a Mettaur in MegaMan's row
    ('until', 'phase=custom', 1500),
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('repeat', 'press B; wait 30', 'phase=results', 60),
    ('repeat', 'press A; wait 60', 'lastbattle=won', 20),
    ('expect', 'lastlevel>=1'),
    ('expect', 'lastlevel<=11'),
    ('expect', 'lasttime>=1'),
    ('expect', 'lasttime<=3600'),
]
