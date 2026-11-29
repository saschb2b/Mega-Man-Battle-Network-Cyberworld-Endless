"""A seed of the player's own (issue #915, docs/game/meta/seeded-runs.md):
the JACK-IN SETUP's SEED row on Random, its digits typed (Up and Down turn
one, Left and Right move, A keeps it), the run jacked in on it, MegaMan
deleted on its first layer, and the summary: the run's seed the one typed,
the run seeded, nothing opened, the run played but no record kept;
then the next setup back on Random, the seed typed a press of its arrows
away."""

# (onehit: a buster shot deletes the Mettaur in MegaMan's row; fragile: the
# first hit of the two left deletes him)
START = '--scene setup --dev onehit,fragile'

STEPS = [
    ('until', 'title=setup', 600),
    ('do', 'wait 30; press UP; wait 10'),                       # from JACK IN! up to the last row
    ('expect', 'row=seed'),
    ('expect', 'seed=random'),
    ('do', 'press A; wait 6; press UP; wait 4; press UP; wait 4; press RIGHT; wait 4; press DOWN; wait 4'),
    ('expect', 'seedtyping=1'),
    ('expect', 'seed=2F000000'),
    ('do', 'press A; wait 10'),
    ('expect', 'seed=2F000000'),
    ('repeat', 'press START; wait 60', 'scene=emu'),            # the setup's START: jack in
    # Lan's room (Dad's call paged), R at his PC, Lan's HP's pink pad
    # (AGENTS.md's town row's places), the first layer
    ('until', 'where=town', 1200),
    ('do', 'wait 40; mash A 460; wait 30'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('do', 'place -40 -8 7; wait 10; press R; wait 500'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('do', 'place 171 0 1; wait 10; hold UP+RIGHT 25'),
    ('until', 'where=layer', 1200),
    ('expect', 'layer=1'),
    ('do', 'wait 150'),
    ('repeat', 'press A; wait 30', 'screen=reward-pick', 40),   # the arrival's words, then the run's opening gift
    ('repeat', 'wait 30', 'pickready=yes'),
    ('do', 'press A; wait 30'),
    ('repeat', 'press A; wait 30', 'chat=closed', 20),
    ('until', 'screen=map', 600),
    ('do', 'foes 01@52 01@41 01@63'),
    ('until', 'phase=custom', 1200),
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('repeat', 'mash B 30', 'down>=1'),
    ('until', 'doing=gameover|scene=title', 3000),              # a Mettaur's wave: deleted
    ('repeat', 'press A; wait 60', 'scene=title', 30),
    ('expect', 'title=summary'),
    ('expect', 'ended=deleted'),
    ('expect', 'seed=2F000000'),                                # the run made on the seed as typed
    ('expect', 'seeded=yes'),
    ('repeat', 'press A; wait 40', 'page=records'),
    ('expect', 'opened=nothing'),
    ('expect', 'newbest=no'),
    ('repeat', 'press A; wait 40', 'title=start'),
    ('expect', 'runs=1'),                                       # a run played...
    ('expect', 'best=0'),                                       # ... no record kept
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('repeat', 'press A; wait 40', 'title=setup'),
    ('expect', 'seed=random'),                                  # the next setup on Random
    ('do', 'wait 20; press UP; wait 10; press RIGHT; wait 10'),
    ('expect', 'row=seed'),
    ('expect', 'seed=2F000000'),                                # ... the last seed an arrow away
]
