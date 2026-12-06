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
# (the portals' spots, BN6's map's own: the pink pad at the corridor's end,
# the link up top, a way on before issue #922 and dark now, the link on the left a way back)
# (a link asks where MegaMan steps onto its art, as a walk meets it: its front, 32 before its cells' middle)
LINK_ON = 'place 68 -40 7; wait 30'
# (the pink pad walked onto where the run forks: the ROUTE panel up)
PAD = 'place 171 0 1; wait 10; hold UP+RIGHT 25'
PANEL = [('do', PAD), ('until', 'ways=up', 300), ('expect', 'wayrows=2')]
TAKE = [('until', 'wayready=yes', 200), ('repeat', 'press A; wait 30', 'ways=none', 10)]
LINK_BACK = 'place -27 -70 1; wait 30'
ON_LAYER = [('until', 'where=layer', 900), ('repeat', 'mash A 60', 'held=none', 30)]


MANY = {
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
        GUARDS="The link that was a way on (issue #922: every way on is the pink pad's): stepped on and walked across, it asks nothing and takes MegaMan nowhere.",
        START=HOME,
        STEPS=ARRIVED + [
            ('do', LINK_ON),
            ('do', 'wait 60'),
            ('expect', 'chat=closed'),
            ('do', 'hold UP+LEFT 30; wait 120'),                        # on up the square, onto its cells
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
            ('expect', 'back=from layer 7'),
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
            ('do', 'place 165 -15 1; wait 30; press A; wait 40'),
            ('expect', 'chat=closed'),
            ('expect', 'ways=none'),
            ('expect', "place=Lan's HP"),
        ]),
    'courier-heard': dict(
        GUARDS="The courier in Lan's HP: talked to, he names what waits in town, and his burst goes once he is heard.",
        START=HOME,
        STEPS=ARRIVED + [
            ('expect', 'courier=waiting'),
            ('do', 'place -98 -42 7; wait 10; press A; wait 30'),
            ('expect', 'chat=open'),
            PAGED, FREE,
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
