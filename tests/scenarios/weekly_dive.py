"""The week's dive is a net of its own and says so (docs/online/weekly-net.md, Telling a dive from a run): the card, the
map's corner, the PET, the saves and the Battler's card name it in words no run of the player's own has, and what is
won on it goes with it. A player took one for a new run (23 December 2026), its virus pets for lost ones; since then the
Virus Den and its partners stay home altogether (docs/game/virus-partner.md, Closed on a weekly dive).

--scene dive begins one as the Square's portal does, with no server: --seed is its net and its week, so the same seed
again is that week's second dive and another seed a later week's."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import virus_partner as den  # noqa: E402

DEV = ' --dev quiet,battler=1'
DIVE = '--scene dive --seed 7' + DEV
TITLE = '--scene title --dev '
ON_LAYER = ('until', 'where=layer', 1200)
CLOSED = ('repeat', 'press A; wait 10', 'chat=closed', 30)
ARRIVED = [ON_LAYER, ('until', 'chat=open', 600), CLOSED]
CONTINUE = [('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'), ('repeat', 'press A; wait 40', 'scene=emu')]
# the Battler's card borrowed, his question answered No
CARD = [('do', 'by battler; wait 10'), ('repeat', 'press A; wait 30', 'btlrcard=lent', 60),
        ('repeat', 'press B; wait 30', 'chat=closed', 60), ('do', 'wait 30')]
# home by the dev step, onto the lawn where the Den's warp is
LAWN = ('do', 'home; wait 200; mash A 500; wait 140; place 176 118 3; wait 30')
# the dev menu's "Win this battle", its fifth row, against a Rare Piranha
RARE = [('do', 'foes B@52'), ('until', 'turn>=1', 1200), ('do', 'wait 90; press START; wait 10; press A'), ('until', 'custom>0', 600),
        ('do', 'hold SELECT 4; hold SELECT+R 4; wait 6; ' + 'press DOWN; ' * 4 + 'press A; wait 60'),
        ('repeat', 'press A; wait 10', 'doing=map', 60)]
# (fragile: the first hit deletes)
DELETED = [('do', 'foes 01@52 01@41 01@63'), ('until', 'phase=custom', 1200),
           ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
           ('until', 'doing=gameover|scene=title', 3000), ('repeat', 'press A; wait 60', 'title=summary', 30)]

MANY = {
    'named-for-what-it-is': dict(
        GUARDS="A dive's first layer shows the dive's own card where a run has its act's, the map's corner and the PET's PLACE say "
               "Deep Net, and its saves and the quit prompt say dive. A run of the player's own has none of it.",
        START=DIVE,
        STEPS=[
            ('until', 'card=area', 1200),
            ('expect', 'cardsays~Weekly Dive / What you find here stays here / Guardian: ???'),
            ('expect', 'cardsays!~Act'),
            ('expect', 'label=Deep Net 1'), ('expect', 'petplace=Deep Net 1'),
            ('until', 'chat=open', 600), CLOSED,
            ('until', 'capsulesays=Dive saved', 600),
            ('expect', 'quitsays~dive'),
            ('restart', '--scene emu --seed 7 --dev quiet'),
            ('until', 'card=area', 1200),
            ('expect', 'cardsays~Act 1'), ('expect', 'cardsays!~Weekly'),
            ('expect', 'label=Layer 1'), ('expect', 'petplace!~Deep Net'),
            ('until', 'chat=open', 600), CLOSED,
            ('until', 'capsulesays=Run saved', 600),
            ('expect', 'quitsays~run'),
        ]),
    'card-again-on-continue': dict(
        GUARDS="CONTINUE on a dive shows its card again. The week's second dive starts without it, and a later week's has it.",
        START=DIVE,
        STEPS=[
            *ARRIVED,
            ('restart', TITLE + 'quiet'), *CONTINUE,
            ('until', 'card=area', 2400), ('expect', 'cardsays~Weekly Dive'), ('expect', 'label=Deep Net 1'),
            ('restart', DIVE), ON_LAYER, ('do', 'wait 240'), ('expect', 'chat=closed'), ('expect', 'card=none'), ('expect', 'label=Deep Net 1'),
            ('restart', DIVE.replace('seed 7', 'seed 8')), ('until', 'card=area', 1200), ('expect', 'cardsays~Weekly Dive'),
        ]),
    'viruses-stay-down-there': dict(
        GUARDS="A dive's BtlrCard and the family that joined it end with the dive. The next run of the player's own holds none, "
               "and its end told of nothing opened. SAVES names the dive until then.",
        START=DIVE,
        STEPS=[
            *ARRIVED, *CARD, ('expect', 'virusdata=2'), *RARE, ('expect', 'virusdata=3'),
            ('restart', 'saves'), ('expect', 'heredive=1'), ('expect', 'herelayer=0'),
            ('restart', TITLE + 'quiet,fragile'), *CONTINUE, ON_LAYER, ('until', 'screen=map', 2400), ('do', 'wait 60'), CLOSED,
            ('expect', 'btlrcard=lent'), ('expect', 'virusdata=3'),
            *DELETED, ('expect', 'opened=nothing'), ('expect', 'diveend~crew 0/0'),
            ('restart', 'saves'), ('expect', 'heredive=0'),
            ('restart', '--scene emu --seed 3 --run-depth 4' + DEV), ('do', 'wait 150; mash A 300; wait 20'),
            ('repeat', 'mash A 60; wait 30', 'chat=closed'),
            ('expect', 'label=Layer 4'), ('expect', 'btlrcard=none'), ('expect', 'virusdata=0'),
        ]),
    'den-stays-home': dict(
        GUARDS="A player who raises viruses dives without them: no card, no partner, and no way from Lan's HP into the Den. The "
               "Battler lends his card for his series alone. In the next run of their own the card, its viruses and the partner are back.",
        START=den.HOME,
        STEPS=[
            *den.ENTER, *den.TEAM,
            ('restart', DIVE), *ARRIVED, ('expect', 'btlrcard=none'), ('expect', 'partner=none'), ('expect', 'chips=30'),
            *CARD, ('expect', 'virusdata=2'), ('expect', 'partner=none'), ('expect', 'chips=30'),
            LAWN, ('expect', "label=Lan's HP"), ('do', 'press A; wait 175'), ('expect', "place=Lan's HP"), ('expect', 'partner=none'),
            ('restart', '--scene setup --seed 13'), ('do', 'wait 60'), ('expect', 'startpartner=1 A'), ('do', 'press START; wait 60'),
            ('repeat', 'wait 30', 'scene=emu'), ('expect', 'partner~1 chip 768 A hp 40 form V1'),
        ]),
}
