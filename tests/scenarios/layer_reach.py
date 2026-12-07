"""A's reach on a layer (issue #1018): wide on flat ground, so a player
need not line up with what he means, but never across a gap. One blue
Mystery Data, 52 units off: from the floor it stands on, straight along
it, A takes it; from a platform across a panel of void, sixteen panels'
walk round, A does nothing, as BN6 would make MegaMan walk there. Up a
ramp, which he walks, A still reaches what stands at its top.

That is Options' A's reach on Wide, the reach a headless start plays with.
On BN6, as a player's game comes (--dev settings reads the data folder's
settings, a fresh one's the defaults), A is BN6's own: from 52 units it
does nothing and walks MegaMan nowhere; walked up to the data, it takes
it."""

# (an act's middle layer, BN6's alone: its blue Mystery Data at (108,
# -380) stands on a walkway running on along -x, panels at x 76 and 44,
# and the platform at x 172 to 236 lies across one panel of void, x 140;
# MegaMan put down 52 units off it on either side, facing it: facing 1 +x,
# 5 -x)
LAYER = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 5 --run-depth 2 --dev quiet'
# (the same layer by a player's settings: A's reach BN6's)
BN6 = LAYER + ',settings'
# (an Undernet layer with a stair two panels wide climbing +x from world
# (-68, 196) to floor 32 high, a blue Mystery Data at its top, (12, 244);
# docs/rom/net-maps.md's Height layer)
RAMP = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 4 --net-biome 5 --run-depth 5 --dev quiet'

ARRIVE = [
    ('do', 'wait 150; mash A 300; wait 20'),                    # the arrival's words paged
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('expect', 'held=none'),
    ('do', 'wait 300'),                                         # the layer's card gone, MegaMan's first words past
    ('expect', 'held=none'),
]
# (a chat's boxes to its end, and MegaMan's word after it where he has one)
PAGED = [('repeat', 'press A; wait 30', 'held=none'), ('do', 'wait 40'), ('repeat', 'press A; wait 30', 'held=none')]

MANY = {
    # flat ground: taken from 52 units, as the widened reach has it
    'flat-ground': dict(START=LAYER, STEPS=ARRIVE + [
        ('keep', 'bluetaken'),
        ('do', 'place 56 -380 1; wait 10; press A; wait 60'),
        ('expect', 'chat=open'),
        *PAGED,
        ('moved', 'bluetaken', 1),
    ]),
    # across a gap: the same 52 units over a panel of void, and A does
    # nothing (no chat, nothing taken), pressed twice
    'across-a-gap': dict(START=LAYER, STEPS=ARRIVE + [
        ('keep', 'bluetaken'),
        ('do', 'place 160 -380 5; wait 10; press A; wait 60'),
        ('expect', 'chat=closed'),
        ('expect', 'held=none'),
        ('do', 'press A; wait 60'),
        ('expect', 'chat=closed'),
        ('same', 'bluetaken'),
    ]),
    # BN6's reach, a player's default: nothing from 52 units, and no walk
    # up (he stands where he was put); walked up to the data till it stops
    # him, A takes it
    'bn6-reach': dict(START=BN6, STEPS=ARRIVE + [
        ('keep', 'bluetaken'),
        ('do', 'place 56 -380 1; wait 10; press A; wait 60'),
        ('expect', 'chat=closed'),
        ('expect', 'pos~56 -380 '),
        ('same', 'bluetaken'),
        ('do', 'hold UP+RIGHT 40; wait 10; press A; wait 60'),
        ('expect', 'chat=open'),
        *PAGED,
        ('moved', 'bluetaken', 1),
    ]),
    # up a ramp: walked most of the way up from its foot, MegaMan still
    # under the raised floor's height, and A takes what stands at its top
    # (the ramp's walls stand beside it, none across; BN6's own probe takes
    # nothing more than 8 units above or below him, so not from its foot)
    'up-a-ramp': dict(START=RAMP, STEPS=ARRIVE + [
        ('keep', 'bluetaken'),
        ('do', 'place -64 244 1; wait 10; hold UP+RIGHT 26; wait 10; press A; wait 60'),
        ('expect', 'chat=open'),
        *PAGED,
        ('moved', 'bluetaken', 1),
    ]),
}
