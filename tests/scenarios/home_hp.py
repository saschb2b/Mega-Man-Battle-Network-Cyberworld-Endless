"""Lan's HP after an act (docs/world/home/lans-hp.md, going-back.md): the
arrival and what it shows, the pink pad's ROUTE panel (docs/game/ways-on.md): the
ways on its first page, the ways back its second, no link square a way; a way back's trip, the Net's clock a notch
on and kept, the courier heard, the jack-out to Lan's room and back, and a
CONTINUE that finds home as it was."""

# (home before layer 7, act 2 won: the route `hp`'s start)
HOME = '--scene home --run-depth 7 --seed 3'
FREE = ('until', 'held=none', 600)
PAGED = ('repeat', 'press A; wait 20', 'chat=closed', 40)
ARRIVED = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]
# The old link locations remain inert. One now faces empty sky and
# the other lies under the Online Gate's approach.
LINK_ON = 'place 68 -16 7; wait 30'
# (the pink pad walked onto where the run forks: the ROUTE panel up)
PAD = 'place 267 0 1; wait 10; hold UP+RIGHT 25'
PANEL = [('do', PAD), ('until', 'ways=up', 300), ('expect', 'wayrows=2')]
TAKE = [('until', 'wayready=yes', 200), ('repeat', 'press A; wait 30', 'ways=none', 10)]
LINK_BACK = 'place -34 36 1; wait 30'
ON_LAYER = [('until', 'where=layer', 900), ('repeat', 'mash A 60', 'held=none', 30)]


def garden(reverse):
    return dict(
        GUARDS="Walk from the blue pad, climb one Green Area stair, cross the upper walk and descend the other "
               + ("from practice to the lab." if reverse else "to the right, with both lookouts still gardens."),
        START="CYBERWORLD_STATE_POS=1 " + HOME + (' --dev lab,viruses=0x10000' if reverse else ''),
        STEPS=ARRIVED + [
            ('do', 'wait 60; hold UP+RIGHT ' + ('400' if reverse else '272')),
            ('do', 'hold UP+LEFT 62'),
            ('expect', 'pos~' + ('144' if reverse else '16') + ' -85 10 '),
            ('do', 'hold UP+LEFT 64'),
            ('expect', 'bay=' + ('VirusBattler' if reverse else 'Sky Garden')),
            ('do', 'hold ' + ('DOWN+LEFT' if reverse else 'UP+RIGHT') + ' 64'),
            ('expect', 'bay=Sky Garden'),
            ('expect', 'pos~' + ('81' if reverse else '79') + ' -171 32 '),
            ('do', 'hold ' + ('DOWN+LEFT' if reverse else 'UP+RIGHT') + ' 64'),
            ('expect', 'bay=' + ('Battle Lab' if reverse else 'Sky Garden')),
            ('do', 'hold DOWN+RIGHT 128'),
            ('expect', 'pos~' + ('17' if reverse else '143') + ' -12 0 '),
            ('do', 'hold UP+RIGHT 240' if not reverse else 'hold UP+RIGHT 360'),
            ('expect', 'ways=up'),
        ])


def saved_floor(where, then):
    return ARRIVED + [
        ('do', 'wait 60; ' + where + '; wait 20'),
        ('do', 'press START; wait 40; press UP; wait 10; press A; wait 60'),
        ('expect', 'chat=open'), PAGED, FREE,
        ('restart', 'CYBERWORLD_STATE_POS=1 --scene title'),
        ('repeat', 'press START; wait 40', 'title=menu'),
        ('expect', 'cursor=continue'),
        ('repeat', 'press A; wait 40', 'scene=emu'),
        ('until', "place=Lan's HP", 1200),
        ('do', 'wait 120'), FREE,
        ('expect', 'pos~' + then + ' '),
        ('expect', 'portals=on 2 back 2'),
    ]


MANY = {
    'continue-on-bridge': dict(
        GUARDS="A PET save between the two stairs reopens on top of the bridge and can walk down to the boardwalk.",
        START='CYBERWORLD_STATE_POS=1 ' + HOME,
        STEPS=saved_floor('hold UP+RIGHT 272; hold UP+LEFT 126; hold UP+RIGHT 64', '79 -171 32') + [
            ('do', 'hold UP+RIGHT 64; hold DOWN+RIGHT 130'),
            ('expect', "bay=Lan's HP"),
        ]),
    'continue-from-old-floor': dict(
        GUARDS="A save at the old lab approach now over sky reopens clear of the blue pad, still in the HP.",
        START='CYBERWORLD_STATE_POS=1 ' + HOME,
        STEPS=saved_floor('place -56 -42 7', '-254 -14 0') + [
            ('do', 'hold UP+RIGHT 540'), ('expect', 'ways=up'),
        ]),
    'upper-walk': garden(False),
    'upper-walk-reverse': garden(True),
    'request-board': dict(
        GUARDS="The board beside the courier opens the same three posts. Leaving clears the burst without taking a job.",
        START=HOME, STEPS=ARRIVED + [
            ('do', 'place -134 -128 7; wait 10; press A; wait 36'),
            ('expect', 'bay=Requests'),
            ('expect', 'chat=open'), ('repeat', 'press A; wait 30', 'screen=requests', 15),
            ('expect', 'post=1/3 edge'), ('expect', 'pay=LifeAur U'), ('expect', 'accept=browse'),
            ('do', 'press B; wait 40'), FREE, ('expect', 'courier=heard'),
            ('expect', 'request=none held 0 settled 0'),
        ]),
    'archive-slot': dict(
        GUARDS="A walk from the blue pad through the first turn reaches the archive terminal without crossing a portal.",
        START=HOME, STEPS=ARRIVED + [
            ('do', 'wait 60; hold UP+RIGHT 144; hold DOWN+RIGHT 126; wait 12'),
            ('expect', 'bay=Chip Archive'),
            ('do', 'press A; wait 32'), ('expect', 'screen=archive'),
        ]),
    'den-lookout': dict(
        GUARDS="Before the BtlrCard the last lower turn is an ordinary lookout, even over the future ring.",
        START=HOME, STEPS=ARRIVED + [
            ('do', 'wait 60; hold UP+RIGHT 400; hold DOWN+RIGHT 124; wait 120'),
            ('expect', "place=Lan's HP"), ('expect', "bay=Lan's HP"), ('expect', 'portals=on 2 back 2'),
        ]),
    'den-link': dict(
        GUARDS="Walk straight through the last turn to the den. Approach its visible rim from the grass "
               "and return to the branch. Neither arrival bounces back or spends a route.",
        START='CYBERWORLD_STATE_POS=1 ' + HOME + ' --dev viruses=1',
        STEPS=ARRIVED + [
            ('keep', 'chips folder'), ('do', 'wait 60; hold UP+RIGHT 400; hold DOWN+RIGHT 74; wait 6'),
            ('expect', 'bay=To Virus Den'), ('expect', 'chat=closed'),
            ('do', 'hold DOWN+RIGHT 52; wait 200'), ('expect', 'place=Virus Den'), ('expect', 'bay=Virus Den'), FREE,
            ('expect', 'pos~-64 -80 0 '),
            ('do', 'hold DOWN+LEFT 2; wait 12'), ('expect', "bay=To Lan's HP"),
            ('do', 'hold DOWN+LEFT 20; wait 200'), ('expect', "place=Lan's HP"), FREE,
            ('expect', 'pos~144 76 0 '), ('expect', 'bay=To Virus Den'),
            ('expect', 'portals=on 2 back 2'), ('same', 'chips folder'),
            ('do', 'hold UP+LEFT 92; wait 24'), ('expect', "bay=Lan's HP"),
        ] + PANEL),
    'online-walk': dict(
        GUARDS="From the blue pad the middle turn announces the Online Gate before its core opens the question.",
        START=HOME, STEPS=ARRIVED + [
            ('do', 'wait 60; hold UP+RIGHT 272; hold DOWN+RIGHT 42; wait 6'),
            ('expect', 'bay=Online Gate'), ('expect', 'chat=closed'),
            ('do', 'hold DOWN+RIGHT 50; wait 36'), ('expect', 'chat=open'),
        ]),
    'arrival': dict(
        GUARDS="Lan's HP after act 2: MegaMan's words paged, two ways on and two back lit, layer 7 ahead, the courier waiting, the visit's order open, MegaMan whole.",
        START=HOME,
        STEPS=ARRIVED + [
            ('expect', "place=Lan's HP"),
            ('expect', 'portals=on 2 back 2'),
            ('expect', 'ahead=layer 7'),
            ('expect', 'courier=waiting'),
            ('expect', 'order=open'),
            ('expect', 'hour=afternoon'),
            ('expect', 'hp=100/100'),
            ('expect', 'lab=none'),
        ]),
    'pink-pad-asks': dict(
        GUARDS="The pink pad where two ways lead on: the ROUTE panel, B leaves it and MegaMan stays home; stepped on anew it asks again, and its row is the next act's first layer, no trip and no notch on the clock.",
        START=HOME,
        STEPS=ARRIVED + PANEL + [
            ('expect', 'screen=route'),
            ('do', 'press B; wait 60'),
            ('expect', 'ways=none'),
            ('expect', "place=Lan's HP"),
            ('do', 'place 100 -20 1; wait 30'),                         # off it and on again
        ] + PANEL + TAKE + ON_LAYER + [
            ('expect', 'layer=7'),
        ]),
    'route-missed': dict(
        GUARDS="A dark layer's route left unfound (--dev missed): the ROUTE panel's third row, faded, which no A takes, the ways on beside it as ever.",
        START=HOME + ' --dev missed',
        STEPS=ARRIVED + [
            ('do', PAD), ('until', 'ways=up', 300),
            ('expect', 'waykinds=line line missed'),
            ('expect', 'wayrow=0'),
            ('do', 'press DOWN; wait 10; press DOWN; wait 150'),
            ('expect', 'wayrow=2'),
            ('expect', 'wayto=???'),
            ('expect', 'wayready=no'),
            ('do', 'press A; wait 40'),
            ('expect', 'ways=up'),                                      # no A takes it
            ('do', 'press UP; wait 10; press UP; wait 10'),
            ('expect', 'wayrow=0'),
        ] + TAKE + ON_LAYER + [
            ('expect', 'layer=7'),
        ]),
    'pink-pad-other-way': dict(
        GUARDS="The panel's other row: the next act's first layer by the other way.",
        START=HOME,
        STEPS=ARRIVED + PANEL + [
            ('expect', 'waypage=on'),
            ('expect', 'waykinds=line line'),
            ('expect', 'wayrow=0'),
            ('do', 'press DOWN; wait 10'),
            ('expect', 'wayrow=1'),
        ] + TAKE + ON_LAYER + [
            ('expect', 'layer=7'),
        ]),
    'area-games-on-the-rows': dict(
        GUARDS="Two ways on whose first layer holds the same tournament: each row says the game its area plays, which is what the choice is about (docs/game/field-games.md).",
        START='--scene home --run-depth 7 --seed 6',
        STEPS=ARRIVED + PANEL + [
            ('expect', 'wayto=Green HP'), ('expect', 'wayfact=Fresh veggies'),
            ('do', 'press DOWN; wait 10'),
            ('expect', 'wayto=Robot Control Comp'), ('expect', 'wayfact=Firestorm'),
        ]),
    'way-taken-then-quit': dict(
        GUARDS="The other way taken, and the game quit as BN6's link takes MegaMan off (issue #1038's question: home_rebuild "
               "works the ways out again with the first taken): CONTINUE finds home as it was saved, its ways the same two, "
               "and the other way taken again leads to layer 7 by it.",
        START=HOME,
        STEPS=ARRIVED + PANEL + [
            ('do', 'press DOWN; wait 10'),
            ('expect', 'wayrow=1'),
            ('keep', 'wayto'),
        ] + TAKE + [
            ('restart', '--scene title'),
            ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=continue'),
            ('repeat', 'press A; wait 40', 'scene=emu'),
            ('until', "place=Lan's HP", 1200),
            ('repeat', 'mash A 60', 'held=none', 20),
            ('expect', 'ahead=layer 7'),
            ('do', 'place 100 -20 1; wait 30'),
        ] + PANEL + [
            ('do', 'press DOWN; wait 10'),
            ('expect', 'wayrow=1'),
            ('same', 'wayto'),
        ] + TAKE + ON_LAYER + [
            ('expect', 'layer=7'),
        ]),
    'link-is-no-way-on': dict(
        GUARDS="Where a link once led on, the edge of the walk stops MegaMan and no warp is left.",
        START=HOME,
        STEPS=ARRIVED + [
            ('do', LINK_ON),
            ('do', 'wait 60'),
            ('expect', 'chat=closed'),
            ('do', 'hold UP+LEFT 30; wait 120'),                        # against the edge towards the old link
            ('expect', "place=Lan's HP"),
            ('expect', 'chat=closed'),
        ]),
    'way-back-on-its-page': dict(
        GUARDS="The ways back are the panel's second page, L or R to it: B from there stays home, the clock unmoved and both ways back still there; its row taken is a trip to a layer won, a notch on the Net's clock.",
        START=HOME,
        STEPS=ARRIVED + PANEL + [
            ('expect', 'waypages=2'),
            ('do', 'press R; wait 20'),
            ('expect', 'waypage=back'),
            ('expect', 'waykinds=back back'),
            ('do', 'press B; wait 60'),
            FREE,
            ('expect', "place=Lan's HP"),
            ('expect', 'portals=on 2 back 2'),
            ('do', 'place 100 -20 1; wait 30'),
        ] + PANEL + [
            ('do', 'press L; wait 20'),
            ('expect', 'waypage=back'),
        ] + TAKE + ON_LAYER + [
            ('expect', 'back=from layer 7'), ('expect', 'exitlink=home'),
            ('expect', 'clock=1'),
            ('expect', 'layer<7'),
        ]),
    'link-back-is-no-way': dict(
        GUARDS="The link that was a way back: stepped on, it asks nothing and takes MegaMan nowhere.",
        START=HOME,
        STEPS=ARRIVED + [
            ('do', LINK_BACK),
            ('do', 'wait 90'),
            ('expect', 'chat=closed'),
            ('expect', "place=Lan's HP"),
        ]),
    'trip-back-and-the-clock': dict(
        GUARDS="A trip back by the autopilot: a layer of an act won, the Net's clock at one notch; its exit pad home again, that way back dark for the visit and the clock kept; then the way on to layer 7, the clock still one.",
        START='CYBERWORLD_AUTOPILOT=1 CYBERWORLD_AUTOPILOT_BACK=1 ' + HOME + ' --dev god,onehit',
        STEPS=[
            ('until', 'back=from layer 7', 6000),
            ('expect', 'clock=1'),
            ('until', 'where=town', 12000),
            ('expect', 'clock=1'),
            ('expect', 'portals=on 2 back 1'),
            ('expect', 'ahead=layer 7'),
            ('until', 'layer=7', 6000),
            ('expect', 'clock=1'),
        ]),
    'clock-kept-by-continue': dict(
        GUARDS="The Net's clock is the run's: two notches at home are two after a quit and CONTINUE.",
        START=HOME + ' --dev clock=2',
        STEPS=ARRIVED + [
            ('expect', 'clock=2'),
            ('keep', 'clock portals ahead zenny hp folder'),
            ('restart', '--scene title'),
            ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=continue'),
            ('repeat', 'press A; wait 40', 'scene=emu'),
            ('until', "place=Lan's HP", 1200),
            ('repeat', 'mash A 60', 'held=none', 20),
            ('same', 'clock portals ahead zenny hp folder'),
        ]),
    'portal-checked': dict(
        GUARDS="A facing the pink pad from its edge where the run forks: nothing said (its ways are the panel's), and he stays home until he steps on it.",
        START=HOME,
        STEPS=ARRIVED + [
            ('do', 'place 261 -15 1; wait 30; press A; wait 40'),
            ('expect', 'chat=closed'),
            ('expect', 'ways=none'),
            ('expect', "place=Lan's HP"),
        ]),
    'courier-heard': dict(
        GUARDS="The courier in Lan's HP: talked to, he names what waits in town, and his burst goes once he is heard.",
        START=HOME,
        STEPS=ARRIVED + [
            ('expect', 'courier=waiting'),
            ('do', 'place -112 -98 7; wait 10; press A; wait 30'),
            ('expect', 'chat=open'),
            ('repeat', 'press A; wait 30', 'screen=requests', 15),
            ('do', 'press A; wait 10; press B; wait 10'), ('expect', 'accept=browse'),
            ('do', 'press B; wait 40'), FREE, ('expect', 'courier=heard'),
            ('repeat', 'press A; wait 30', 'screen=requests', 15),
            ('do', 'press B; wait 40'), FREE,
            ('expect', 'request=none held 0 settled 0'),
            ('expect', 'courier=heard'),
        ]),
    'jack-out-and-in': dict(
        GUARDS="R in Lan's HP: BN6's \"MegaMan, jack out?\" on No stays; Yes sets Lan at his PC, R there jacks in again, and home is as it was.",
        START=HOME,
        STEPS=ARRIVED + [
            ('keep', 'portals ahead order hp zenny'),
            ('do', 'press R; wait 40'),
            ('repeat', 'press A; wait 30', 'choice=2/2'),
            ('do', 'press A; wait 60'),                                 # No
            FREE,
            ('expect', "place=Lan's HP"),
            ('do', 'press R; wait 40'),
            ('repeat', 'press A; wait 30', 'choice=2/2'),
            ('do', 'press LEFT; wait 20'),
            ('repeat', 'press A; wait 40', "place=Lan's Room", 20), FREE,
            ('do', 'press R; wait 40'),                                 # he stands at his PC
            ('until', "place=Lan's HP", 900),
            ('repeat', 'mash A 60', 'held=none', 20),
            ('same', 'portals ahead order hp zenny'),
        ]),
}
