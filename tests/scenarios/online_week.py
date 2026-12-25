"""The week's DeepNet (docs/online/weekly-net.md, docs/online/shared-dive.md):
the portal by the Board and its Yes into the dive's first layer, another
diver seen there and his dot on the map (issue #728), a crew by standing
together (issue #714), formed and
split by walking together and apart, four at most, and a battle of one
fought by both unasked (issue #715) and through a dropped link (issue
#180), a crew formed again after one diver's link came back (#180) and
however long it was away (#751), the Board's posts of the week,
CONTINUE and RUNS with a dive and a personal checkpoint, and the server
gone on a dive, which goes on
alone and links again once it is back (#751).

The week's net is the server's own (its seed from its key and the calendar
week), so the dive's layer is another each run: these courses read nothing
of its layout but that both divers arrive on the same spot."""
import scenarios_online as online
from scenarios_online import soon

CAST = dict(START=online.HOME, NEEDS=online.NEEDS, SERVER=True)
PORTAL = 'place -108 182 3; wait 10'    # before the week's portal, facing it (seed 120's Square)


def dive(game=''):
    """The week's portal by the Board spoken to, its Yes, its word paged: the dive's first layer, its arrival words paged."""
    return online.course(
        online.at(game, ('do', PORTAL), ('repeat', 'press A; wait 10', 'choice~/2', 20)),
        online.yes(game),
        online.at(game, ('repeat', 'press A; wait 10', 'dive=on', 30), ('until', 'where=layer', 1200), ('until', 'chat=open', 600),
                  ('repeat', 'press A; wait 10', 'chat=closed', 20)))


MANY = {
    'no-archive': dict(CAST, GUARDS="The weekly Pack keeps its spares, and the archive desk stays closed.", STEPS=online.course(
        online.into_square(), dive(),
        ('do', 'chip 1 B 1; wait 40'), ('keep', 'chips folder spares'),
        ('do', 'home; wait 200; mash A 500; wait 140'), ('expect', "place=Lan's HP"),
        ('expect', 'archive~none'), ('expect', 'filing~send 0 food 0 news 0'),
        ('same', 'chips folder spares'),
    )),
    'no-story': dict(CAST, GUARDS="The way home tells the base camp's next scene in one's own run and none in the week's dive: others are racing the same net.",
                     START=online.HOME + ',story=99,storytold=2', STEPS=online.course(
        ('repeat', 'press A; wait 20', 'camp=2', 90), ('repeat', 'press START; wait 20', 'camp=0', 40),
        online.into_square(), dive(), ('expect', 'camp=0'),
        ('do', 'home; wait 200; mash A 500; wait 140'), ('expect', "place=Lan's HP"),
        ('expect', 'camp=0'), ('expect', 'storynow=0'),
    )),
    'song-of-its-own': dict(CAST, GUARDS="The week's net has an album of its own: a run's song from the Jukebox waits outside it, and its file is left alone.",
                            START=online.HOME + ',recordings', FILES={'jukebox.ini': 'song = 0 13\nrun = 0 13\nmode = 0\n'}, STEPS=online.course(
        ('expect', 'runmusic~bn6:13 held'), online.into_square(), dive(), ('expect', 'runmusic=none'),
    )),
    'dive-together': dict(CAST, GAMES={'beta': online.HOME}, STEPS=online.course(
        online.into_square(),
        ('expect', 'weekoffer=new'),
        dive(),
        ('expect', 'layer=1'),
        ('expect', 'divelink=on'),
        ('expect', 'divers=0'),
        ('expect', 'visit=home'),                  # no visit: the Square's link kept for the dive
        online.into_square('beta'),
        soon('peers=0', 'beta'),                   # Alpha is in the dive, not the Square
        dive('beta'),
        soon('divers~Beta', '', 600),              # each on the other's layer
        soon('divers~Alpha', 'beta', 600),
        soon('tags~Beta', '', 600),                # ... his name over his MegaMan
        soon('tags~Alpha', 'beta', 600),
        # (no asking: Beta arrived where Alpha stands, and the server made them a crew within a second, issue #714;
        # a dive's layer runs faster than the clock, so the clock's seconds are waited out as such)
        ('sleep', 1.5),
        soon('crew=2: Alpha Beta', '', 600),
        soon('crew=2: Alpha Beta', 'beta', 600),
    )),
    'board-lists-the-week': dict(CAST, SERVER=dict(weeks=[('Mira', 7, False, 31), ('Dex', 4, False, 12)]), STEPS=online.course(
        online.into_square(),
        soon('weekboard~Mira'),
        ('expect', 'weekboard~Dex'),
        ('expect', 'weekboard~7'),
    )),
    # (a dive pulled back once by its crew marked "*" after its layer, and the mark said; issue #718)
    'board-marks-a-pull-back': dict(CAST, SERVER=dict(weeks=[('Mira', 7, False, 31, True), ('Dex', 4, False, 12)]),
                                    STEPS=online.course(
        online.into_square(),
        soon('weekboard~Mira:7*'),
        ('expect', 'weekboard~Dex:4 '),
        ('expect', 'weekboard~*:pulled back once by the crew.'),
    )),
    # (the link down: the dive goes on at once, and after twenty seconds of the clock is left solo, its link let go;
    # a layer runs faster than the clock headless, so the wait is counted in looks, not frames)
    'server-gone-on-a-dive': dict(CAST, STEPS=online.course(
        online.into_square(),
        dive(),
        ('expect', 'divelink=on'),
        ('expect', 'link=up'),
        ('keep', 'layer area hp'),
        ('server', 'stop'),
        ('repeat', 'wait 30', 'link=reconnecting', 200),
        ('do', 'hold UP 20; wait 20'),             # MegaMan walks on meanwhile
        ('expect', 'dive=on'),
        ('expect', 'where=layer'),
        # (past the transport's 30 seconds the dive goes on alone and starts its link again now and then, for as long
        # as it lasts (issue #751): never let go for the rest of the dive; the clock's seconds, a layer outruns it)
        ('sleep', 33.0),
        soon('divestate=away', '', 900),
        ('expect', 'divelink=on'),
        ('expect', 'dive=on'),
        ('same', 'layer area hp'),
        # (the server back: the dive's link with it within its next start, 15 seconds at most)
        ('server', 'start'),
        ('sleep', 16.0),
        soon('divestate=up', '', 1800),
        ('expect', 'link=up'),
        ('expect', 'dive=on'),
        ('same', 'layer area hp'),
    )),
}

# A crew's battle fought together, unasked (issue #715): Alpha's battle with Beta standing where he does puts both
# on one field with no key pressed on Beta's game. Its games start without --dev quiet, whose hold of the random
# battles the battle step obeys; nobody walks, so BN6 rolls none of its own.
LOUD = online.HOME.replace('quiet,', '')
MANY['crew-battle-unasked'] = dict(CAST, START=LOUD, GAMES={'beta': LOUD}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('expect', 'join=none'),
    ('@beta', 'expect', 'join=none'),
    ('do', 'battle; wait 10'),
    soon('join=fighting', 'beta', 900),
    soon('join=fighting', '', 900),
))

# On screen only (issue #750, the owner's call of 22 November 2026): a crew holds no wider than the picture. Beta past
# the far reach is still in Alpha's picture (`insight`) and still in the crew for crew_split_ms, and Alpha's battle
# then offers him nothing; the crew is gone while each still sees the other. The joiner's band names whose battle
# he is taken into ("Alpha's battle!"), long enough to read.
MANY['crew-on-screen-only'] = dict(CAST, START=LOUD, GAMES={'beta': LOUD}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    # A wall on the weekly map can push Beta off a panel edge (96 to 104 on seed e004d5c6).
    # Stand on panel centres as in divers-on-the-map. Both spots are 96 pixels across from
    # Alpha, first 16 up and then 48 up, past the crew's vertical reach of 44.
    ('do', 'place 0 0 3 panel; wait 5'),
    ('@beta', 'do', 'place 64 32 3 panel; wait 5'),
    ('sleep', 0.5),
    soon('mapdots=1: Beta(1,-2)*', '', 900),
    ('expect', 'crew=2: Alpha Beta'),
    ('expect', 'insight~Beta'),
    ('@beta', 'expect', 'insight~Alpha'),
    ('@beta', 'do', 'place 96 0 3 panel; wait 5'),    # still seen, still a crew for crew_split_ms
    ('sleep', 0.5),
    soon('mapdots=1: Beta(0,-3)*', '', 900),
    ('expect', 'insight~Beta'),
    ('expect', 'crew=2: Alpha Beta'),
    ('do', 'battle; wait 10'),                         # Alpha's battle: Beta, at the picture's edge, offered none
    soon('screen=battle', '', 600),
    ('@beta', 'expect', 'join=none'),
    ('@beta', 'expect', 'screen=map'),
    ('sleep', 2.5),
    soon('crew=0', 'beta', 600),
    ('@beta', 'expect', 'insight~Alpha'),             # the crew gone before he is out of sight
    ('@beta', 'do', 'place 0 32 3; wait 5'),          # back by Alpha's side as Alpha's battle ends: no crew yet
))

# The joiner's band names whose battle (issue #750): Beta taken into Alpha's, "Alpha's battle!" over its start.
MANY['crew-battle-named'] = dict(CAST, START=LOUD, GAMES={'beta': LOUD}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('do', 'battle; wait 10'),
    soon('party~fight', 'beta', 900),
    ('@beta', 'expect', 'band=none'),                  # never over the field's Custom screen (issue #781)
    # (the Custom screen closed on both, each pressed once it takes keys: the field's opens eleven frames into the fight,
    # at the clock's pace, and a START before it was lost, Alpha's A then a chip, his OK never)
    soon('partycustom=chips', '', 600),
    ('do', 'press START; wait 10; press A; wait 10'),
    soon('partycustom=chips', 'beta', 600),            # (Beta's own, on his game)
    ('@beta', 'do', 'press START; wait 10; press A; wait 10'),
    soon("band=Alpha's battle!", 'beta', 600),         # whose battle, on the field
    ('@beta', 'do', 'wait 30; shot'),
))

# A partner's picks through a frame early on the clock (22 November 2026): a game a moment ahead of the clock (a device
# catching up a frame, a headless game) has a frame now and then on which no key of its own goes, and a message of his
# turn made then was lost; the field, waiting on his picks after the lead's OK, held its first Custom screen to the
# turn's 30-second limit and gave him none. partyearly=1 on Beta's game puts each message of his turn on such a frame
# first; both games' keys the bot's (partybot=1: each screen's chips picked and its OK pressed), so nobody presses.
BOTS = LOUD.replace('onlinename={name}', 'onlinename={name},partybot=1')
MANY['crew-picks-through-an-early-frame'] = dict(CAST, START=BOTS, GAMES={'beta': BOTS.replace('partybot=1', 'partybot=1,partyearly=1')},
                                                 STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('do', 'battle; wait 10'),
    soon('party~fight', 'beta', 900),
    soon('partyturn~agree', 'beta', 600),              # his own screen open on his game
    soon("band=Alpha's battle!", 'beta', 600),         # the first Custom screen closed with his picks, not at its limit
))

# A crew's battle through a dropped link (issue #180): Beta's own link cut for three seconds mid-fight; the server
# holds his seat, both fields wait on his keys and go on together once he is back, the hashes agreeing after it
MANY['crew-battle-through-a-drop'] = dict(CAST, START=LOUD, GAMES={'beta': LOUD}, STEPS=online.course(
    MANY['crew-battle-unasked']['STEPS'],
    soon('party~fight', '', 900),
    soon('party~fight', 'beta', 900),
    soon('partyagreed>=2', '', 900),
    ('@beta', 'do', 'reconnect cut 3'),
    soon('partylink=down', 'beta', 120),
    soon('partylink=up', 'beta', 900),              # back: his seat taken back
    ('expect', 'partylink=up'),                     # Alpha's field waited on him, never let him go
    soon('partyagreed>=7', '', 1500),               # the fields together again, every seat's hash agreeing
    soon('partyagreed>=7', 'beta', 600),
    ('@beta', 'expect', 'partylink=up'),
))

# A diver's link back after a drop (issue #180): Beta's own link cut for three seconds on the layer; the server
# took him out of his room and his crew as it dropped, his game enters the room again once back: each sees the other
# again, the crew forms again, and a battle of Alpha's is joined by both as before the drop
MANY['crew-again-after-a-drop'] = dict(CAST, START=LOUD, GAMES={'beta': LOUD}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('@beta', 'do', 'reconnect cut 3'),
    soon('link=reconnecting', 'beta', 120),
    soon('crew=0', '', 600),                        # Alpha's crew split at the drop
    # (the cut and the transport's tries at 0.5, 1 and 2 seconds are the clock's: a dive's layer outruns it)
    ('sleep', 4.0),
    soon('link=up', 'beta', 1800),                  # back: his place taken back
    soon('divers~Alpha', 'beta', 600),              # the room entered again: each sees the other
    soon('divers~Beta', '', 600),
    ('sleep', 1.5),
    soon('crew=2: Alpha Beta', 'beta', 600),        # the crew formed again by nearness
    soon('crew=2: Alpha Beta', '', 600),
    ('do', 'battle; wait 10'),
    soon('join=fighting', 'beta', 900),             # and a battle of Alpha's joined by both
    soon('join=fighting', '', 900),
))



def link_down(seconds):
    """Beta's own link cut `seconds` on the layer (issue #751): the band says it is down at once (and that he dives
    alone, past the transport's 30 seconds), then back; the room entered again, each sees the other, the crew again.
    Pictures of Beta's game kept (shot): down, away where it goes so long, back."""
    away = seconds > 30
    return online.course(
        ('@beta', 'do', f'reconnect cut {seconds}'),
        soon('divestate=down', 'beta', 120),
        ('sleep', 1.5),
        ('@beta', 'do', 'wait 1; shot'),
        # (the cut and the tries are the clock's: a dive's layer outruns it)
        *([('sleep', 34.0), soon('divestate=away', 'beta', 600), ('@beta', 'do', 'wait 1; shot')] if away else []),
        # (past the transport's 30 seconds the dive starts the link again every 15 seconds at most: one more such wait)
        ('sleep', max(1.0, seconds - (35.5 if away else 1.5)) + (16.0 if away else 0.0)),
        soon('divestate=up', 'beta', 3600),
        ('@beta', 'do', 'wait 20; shot'),
        soon('divers~Alpha', 'beta', 600),
        soon('divers~Beta', '', 600),
        ('sleep', 1.5),
        soon('crew=2: Alpha Beta', 'beta', 600),
        soon('crew=2: Alpha Beta', '', 600),
    )


# A dropped link on a layer (issue #751): 5, 30 and 120 seconds; the dive taken up again however long it was away,
# a crewmate's battle joined after it as before
for cut in (5, 30, 120):
    MANY[f'link-down-{cut}s'] = dict(CAST, START=LOUD, GAMES={'beta': LOUD}, STEPS=online.course(
        MANY['dive-together']['STEPS'],
        link_down(cut),
        ('do', 'battle; wait 10'),
        soon('join=fighting', 'beta', 900),
        soon('join=fighting', '', 900),
    ))

# A link cut during a join (issue #751): nobody held for an answer the drop has made impossible. Beta answers his
# offers two seconds late (joinwait=120, dev), a window for the cut. The joiner's cut: he is back on the map at once,
# and Alpha, his only crewmate offered it, fights the battle alone as soon as the server knows (not the offer's 3
# seconds and 3 more). The owner's cut: Alpha fights his battle alone at once, and Beta is let go as the server tells
# him it went on without him.
SLOW = LOUD + ',joinwait=120'
MANY['join-cut-joiner'] = dict(CAST, START=LOUD, GAMES={'beta': SLOW}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('do', 'battle; wait 10'),
    soon('join=joined', 'beta', 120),
    ('@beta', 'do', 'reconnect cut 4'),
    soon('join=none', 'beta', 30),                  # back on the map at once
    ('@beta', 'expect', 'doing=map'),
    soon('join=none', '', 120),                     # Alpha alone within the server's notice
    soon('doing=battle', '', 300),
))
MANY['join-cut-owner'] = dict(CAST, START=LOUD, GAMES={'beta': SLOW}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('do', 'battle; wait 2; reconnect cut 4'),
    soon('join=none', '', 30),                      # Alpha fights it alone at once
    soon('doing=battle', '', 300),
    soon('join=none', 'beta', 120),                 # Beta let go as the server tells him
    ('@beta', 'expect', 'doing=map'),
))

# A link cut as the portal is taken (issue #751): the dive begins with its link down, kept, and takes it up again
# once back, not solo for the rest of the dive
MANY['portal-cut'] = dict(CAST, STEPS=online.course(
    online.into_square(),
    ('do', PORTAL),
    ('repeat', 'press A; wait 10', 'choice~/2', 20),
    online.yes(),
    ('do', 'reconnect cut 3'),
    ('repeat', 'press A; wait 10', 'dive=on', 60),
    ('until', 'where=layer', 1200),
    ('expect', 'divelink=on'),
    ('sleep', 4.5),                                     # the cut and a try again: the clock's
    soon('divestate=up', '', 1800),
    ('expect', 'link=up'),
))

# Crews by nearness (issue #714): together where they stand, apart once one walks off, together again as he comes
# back; between the near reach and the far (along x, 64 and 88 world units: protocol.json's crew_near_* and crew_far_*,
# issue #750) a crew stays as it was, looked at again and again. MegaMan is put
# down by world units, wherever the week's layer has its floor: only the distance between the two counts here.
EDGE = [step for _ in range(6) for step in (('sleep', 0.5), ('do', 'wait 10'), ('expect', 'crew=2: Alpha Beta'),
                                            ('@beta', 'do', 'wait 10'), ('@beta', 'expect', 'crew=2: Alpha Beta'))]
MANY['crew-by-nearness'] = dict(CAST, GAMES={'beta': online.HOME}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('do', 'place 0 0 3; wait 5'),
    ('@beta', 'do', 'place 80 0 3; wait 5'),          # past the near reach, within the far: still a crew
    *EDGE,
    ('@beta', 'do', 'place 600 0 3; wait 5'),         # walked off: none, on both, past crew_split_ms
    ('sleep', 2.5),
    soon('crew=0', 'beta', 600),
    soon('crew=0', '', 600),
    ('@beta', 'do', 'place 80 0 3; wait 5'),          # within the far reach but not the near: none yet
    ('sleep', 2),
    ('do', 'wait 10'),
    ('expect', 'crew=0'),
    ('@beta', 'do', 'place 48 0 3; wait 5'),          # within the near reach: a crew again
    ('sleep', 1.5),
    soon('crew=2: Alpha Beta', '', 600),
    soon('crew=2: Alpha Beta', 'beta', 600),
))

# Every diver on the layer a dot on the map (issue #728): each game sees the other's, ringed in the crew's colour
# while the two are a crew, moving as he walks, and dimmer once he has walked out of the crew. The dots are told by
# their panel from MegaMan's, so the layer's layout plays no part; SELECT held shows the map for its picture (`shot`),
# the second screen's too (`second`). Each MegaMan is put down at the centre of his panel (`place ... panel`): the
# week's layer is another each run, and one put down by a wall's edge was pushed a panel's width off it (64 0 to 64 8).
MAP = 'hold SELECT 20; shot; second; hold SELECT 4'
MANY['divers-on-the-map'] = dict(CAST, GAMES={'beta': online.HOME}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('do', 'place 0 0 3 panel; wait 5'),
    ('@beta', 'do', 'place 64 0 3 panel; wait 5'),    # two panels off, in the crew
    soon('mapdots=1: Beta(0,-2)*', '', 600),
    soon('mapdots=1: Alpha(0,2)*', 'beta', 600),
    ('do', MAP),
    ('@beta', 'do', MAP),
    ('@beta', 'do', 'place 576 0 3 panel; wait 5'),   # eighteen panels off: his dot goes with him
    soon('mapdots~Beta(0,-18)', '', 600),
    ('sleep', 2.5),                                    # out of the crew past crew_split_ms: dimmer, no ring
    soon('mapdots=1: Beta(0,-18)', '', 600),
    soon('mapdots=1: Alpha(0,18)', 'beta', 600),
    ('do', MAP),
    ('@beta', 'do', 'place 0 160 3 panel; wait 5'),   # and across: five panels the other way, still apart
    soon('mapdots~Beta(5,0)', '', 600),
    ('expect', 'crew=0'),
    ('do', MAP),
))

# A crew of four where the layer has little room (issue #755): a guardian's layer whose own NPCs leave two of BN6's
# sixteen for the others (diveroom=2, as layer 3 of week 2967 left), all four at its door in a crew. Each game gives
# its two MegaMen to crewmates (never to a stranger before them), and the third crewmate, with no MegaMen left, still
# has his name and his ring where he stands, the state counting him undrawn.
NEXT_GUARDIAN = 'hold SELECT 2; hold SELECT+R 4; wait 10; ' + 'press DOWN; wait 4; ' * 8 + 'press A; wait 30'
ROOM2 = online.HOME + ',diveroom=2'
CREW4 = ('beta', 'gamma', 'delta')


def to_the_door(game=''):
    """The dev menu's Next guardian, its arrival paged, then by the arena's way in."""
    return online.at(game, ('do', NEXT_GUARDIAN), ('until', 'where=layer', 1200), ('repeat', 'press A; wait 15', 'chat=closed', 20),
                     ('expect', 'layer=3'), ('do', 'by arena; wait 10'), ('repeat', 'press A; wait 15', 'chat=closed', 20))


# A fixed week_seed whose layer 3 leaves at least two of BN6's sixteen NPC slots (13/16 own NPCs), so diveroom=2 always
# builds both crewmate puppets rather than intermittently landing on a 15-16 NPC guardian layer (issue #1157).
WEEK_ROOM2 = dict(settings=dict(week_seed=0x6CA7F95B))
MANY['crew-drawn-with-little-room'] = dict(CAST, SERVER=WEEK_ROOM2, START=ROOM2, GAMES={name: ROOM2 for name in CREW4}, STEPS=online.course(
    online.into_square(),
    dive(),
    *[part for name in CREW4 for part in online.course(online.into_square(name), dive(name))],
    # (first on layer 1, each on his own spot a panel or two apart, for the picture: one crewmate with no MegaMan)
    ('do', 'place 0 0 3; wait 5'),
    ('@beta', 'do', 'place 48 0 3; wait 5'),
    ('@gamma', 'do', 'place 0 48 3; wait 5'),
    ('@delta', 'do', 'place 48 48 3; wait 5'),
    ('sleep', 1.5),
    soon('crew=4: Alpha Beta Gamma Delta', '', 900),
    soon('rings>=3', '', 300),
    ('expect', 'undrawn~1: '),
    ('do', 'shot'),
    to_the_door(),
    *[to_the_door(name) for name in CREW4],
    ('sleep', 1.5),
    soon('crew=4: Alpha Beta Gamma Delta', '', 900),
    soon('rings>=3', '', 300),                         # a ring under all three, the one with no MegaMan too
    ('expect', 'undrawn~1: '),
    ('do', 'shot'),
    *[step for name in CREW4 for step in (soon('rings>=3', name, 300), ('@' + name, 'expect', 'undrawn~1: '))],
    ('@delta', 'do', 'shot'),
))

# Nothing of ours over BN6's screens or our cards (issue #781; director_cover): Beta arriving where Alpha stands has
# no names, rings or arrival mark across the act's title card, the mark counted from the card's end; Beta's link cut,
# his crew is put away under "Reconnecting..." (`band` says so) and comes back with the link; Beta taken into
# Alpha's battle reads whose it is over the staging's still map, and nothing once the field shows.
MANY['drawn-over-nothing'] = dict(CAST, START=LOUD, GAMES={'beta': LOUD}, STEPS=online.course(
    online.into_square(),
    dive(),
    online.into_square('beta'),
    online.at('beta', ('do', PORTAL), ('repeat', 'press A; wait 10', 'choice~/2', 20)),
    online.yes('beta'),
    online.at('beta', ('repeat', 'press A; wait 10', 'dive=on', 30), ('until', 'where=layer', 1200)),
    ('@beta', 'until', 'cover=card', 900),             # the act's title card over Alpha where he stands
    ('@beta', 'expect', 'tags=0'),
    ('@beta', 'expect', 'rings=0'),
    ('@beta', 'expect', 'arrival=none'),
    ('@beta', 'do', 'shot'),
    ('@beta', 'until', 'cover!=card', 900),
    soon('arrival=marked', 'beta', 300),               # (its two seconds from the card's end)
    ('@beta', 'repeat', 'press A; wait 10', 'chat=closed', 20),
    ('sleep', 1.5),
    soon('crew=2: Alpha Beta', 'beta', 600),
    soon('tags~Alpha', 'beta', 300),
    ('@beta', 'do', 'reconnect cut 4'),                 # Beta's link cut four seconds
    ('sleep', 1.5),
    soon('band~Reconnecting', 'beta', 300),
    ('@beta', 'expect', 'tags=0'),
    ('@beta', 'expect', 'rings=0'),
    ('@beta', 'expect', 'crewview=0'),
    ('@beta', 'expect', 'mapdots=0'),
    ('@beta', 'do', 'shot'),
    ('sleep', 8),                                      # (the cut's four seconds, and the next try after it)
    soon('link=up', 'beta', 900),
    soon('tags~Alpha', 'beta', 900),                   # back with the link
    soon('crew=2: Alpha Beta', 'beta', 900),
    ('do', 'battle; wait 10'),
    soon('party~fight', 'beta', 900),
    ('@beta', 'expect', 'band=none'),                   # never over the field's Custom screen
    ('@beta', 'do', 'wait 20; shot'),
    # (the Custom screen closed on both, each pressed once it takes keys as in crew-battle-named: whose battle on the
    # field, each mark under its MegaMan)
    soon('partycustom=chips', '', 600),
    ('do', 'press START; wait 10; press A; wait 10'),
    soon('partycustom=chips', 'beta', 600),
    ('@beta', 'do', 'press START; wait 10; press A; wait 10'),
    soon("band=Alpha's battle!", 'beta', 600),
    ('@beta', 'do', 'wait 20; shot'),
    soon('marks~apart', '', 600),
    ('do', 'wait 30; shot'),
    ('@beta', 'do', 'wait 30; shot'),
))

# A crewmate's plate with his layer (issue #781): Alpha a layer down by the dev menu, still in the crew for
# crew_away_ms, Beta's plate reads "Alpha L2 100/100", its layer apart from its HP. Looked for from his going, his game
# running on unstepped: Chaud's call opens on every act's second layer, and the plate reads "Alpha BUSY" while it is up
# (looked for after Alpha's own steps, the call was often open first).
NEXT_LAYER = 'hold SELECT 2; hold SELECT+R 4; wait 10; ' + 'press DOWN; wait 4; ' * 7 + 'press A; wait 30'
MANY['plate-another-layer'] = dict(CAST, GAMES={'beta': online.HOME}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('do', NEXT_LAYER),
    online.paced('mate0~layer 2', 'beta', 9),
    ('@beta', 'do', 'shot'),
    ('expect', 'layer=2'),
))

# Five divers on one spot: four in a crew, the first there, and the fifth outside it; one of the four walks off and
# the fifth, standing there, takes his place.
FIVE = {name: online.HOME for name in ('beta', 'gamma', 'delta', 'echo')}
MANY['crew-of-four-and-a-fifth'] = dict(CAST, GAMES=FIVE, STEPS=online.course(
    online.into_square(),
    dive(),
    *[part for name in ('beta', 'gamma', 'delta') for part in online.course(online.into_square(name), dive(name))],
    ('sleep', 1.5),
    soon('crew=4: Alpha Beta Gamma Delta', '', 900),
    online.into_square('echo'),
    dive('echo'),
    soon('divers~Echo', '', 600),
    ('sleep', 2),
    ('@echo', 'do', 'wait 10'),
    ('@echo', 'expect', 'crew=0'),
    ('@echo', 'expect', 'rings=0'),                   # (issue #758: no "about to be" ring where the crew is full)
    ('@echo', 'expect', "comings=Alpha's crew is full"),
    ('expect', 'crew=4: Alpha Beta Gamma Delta'),
    ('@delta', 'do', 'place 2000 0 3; wait 5'),
    ('sleep', 3.5),                                   # out after crew_split_ms, Echo in a second after
    soon('crew=0', 'delta', 600),
    ('expect', 'comings=none'),                       # (walked off: the plates' and the ring's to show, no line)
    soon('crew=4: Alpha Beta Gamma Echo', '', 900),
    soon('crew=4: Alpha Beta Gamma Echo', 'echo', 600),
))

# A crewmate busy (BN6's PET open on his map: not free to go in) says so at once (CREW busy, issue #715), so Alpha's
# battle begins as his own without the window's three seconds: a second of the clock later it is under way, nobody
# called. Before the busy answer Alpha stood "calling" through the window.
MANY['crew-battle-busy'] = dict(CAST, START=LOUD, GAMES={'beta': LOUD}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('@beta', 'do', 'press START; wait 40'),
    ('do', 'battle; wait 10'),
    ('sleep', 1),                                 # (both games run on at the clock's pace meanwhile)
    ('expect', 'join=none'),
    soon('screen=battle', '', 600),
    ('@beta', 'expect', 'join=none'),
))

# Far apart, no crew: each battle his own, nobody held.
MANY['crew-battles-apart'] = dict(CAST, START=LOUD, GAMES={'beta': LOUD}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('@beta', 'do', 'place 600 0 3; wait 5'),
    ('do', 'place 0 0 3; wait 5'),
    ('sleep', 2.5),
    soon('crew=0', '', 600),
    ('do', 'battle; wait 10'),
    ('expect', 'join=none'),
    soon('screen=battle', '', 600),
    ('@beta', 'expect', 'join=none'),
    ('@beta', 'expect', 'screen=map'),
))

# The crew's sign (issue #716): a crewmate's name in the crew's colour (`tags`' NAME*) and a ring under his feet
# (`rings`), on both games; gone as he walks off and the crew splits; a dotted ring as he comes back within
# the near reach, the server's second not yet passed (`NAME(forming)`), and the crew's again after it.
MANY['crew-sign'] = dict(CAST, GAMES={'beta': online.HOME}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('do', 'place 0 0 3; wait 5'),
    ('@beta', 'do', 'place 48 0 3; wait 5'),
    ('sleep', 1.5),
    soon('rings=1: Beta', '', 600),
    ('expect', 'tags=1: Beta*'),
    ('expect', 'crew=2: Alpha Beta'),
    soon('rings=1: Alpha', 'beta', 600),
    ('@beta', 'expect', 'tags=1: Alpha*'),
    ('@beta', 'do', 'place 600 0 3; wait 5'),         # walked off: the crew split past crew_split_ms
    ('sleep', 2.5),
    soon('crew=0', '', 600),
    ('expect', 'rings=0'),
    soon('crew=0', 'beta', 600),
    ('@beta', 'expect', 'rings=0'),
    ('@beta', 'do', 'place 48 0 3; wait 5'),          # back within the near reach: about to be a crew
    soon('rings=1: Beta(forming)', '', 300),
    ('expect', 'tags=1: Beta'),
    ('sleep', 1.5),
    soon('rings=1: Beta', '', 600),
    ('expect', 'tags=1: Beta*'),
))

# A crewmate pulled back (issue #718; docs/online/shared-dive.md, A deletion in a crew): on both games of a crew's
# field the MegaMen of a seat mask are deleted at the battle loop's 20th iteration and its enemies 60 later (partyend,
# partydel: the same on each, as the field must be), each game's pad the Arena's bot (partybot).
def pulled(mask):
    return LOUD.replace('onlinename={name}', 'onlinename={name},partyend=20,partybot=1,partydel=%d' % mask)


def crew_fight(start, between=()):
    """Both divers crewed, Alpha's battle joined by Beta, fought to its end on the field; `between` Beta's steps once
    his results are paged, before Alpha's are (a game not stepped runs on at the clock's pace meanwhile)."""
    return dict(CAST, START=start, GAMES={'beta': start}, STEPS=online.course(
        MANY['dive-together']['STEPS'],
        ('do', 'battle; wait 10'),
        soon('join=fighting', 'beta', 900),   # (the battle short: Alpha's may be at its results already)
        # (BN6's results on each game's own pad, A through them)
        ('@beta', 'repeat', 'press A; wait 20', 'crewend!=none|dive=none', 120),
        online.course(*between),
        ('repeat', 'press A; wait 20', 'crewend!=none|dive=none', 120),
    ))


BETA = pulled(2)   # (seat 1, Beta's: the battle's owner, Alpha, is seat 0)
# Beta deleted, the crew's win: Beta back on the layer with Alpha's quarter, Alpha's HP the less for it, Beta's
# pull-back spent and his band saying so; Alpha's free. The band is read as Beta comes back, before Alpha's results are
# paged: a line shows for three and a half seconds of the clock on the field (dive_band.c's FEED_MS), and Beta, not
# stepped while Alpha pages, ran on at the clock's pace past it (issue #1034: 355 frames, about six seconds).
MANY['crew-pulls-back'] = dict(crew_fight(BETA), STEPS=online.course(
    crew_fight(BETA, between=[
        ('@beta', 'expect', 'crewend~won'),
        ('@beta', 'expect', 'crewend~pulled'),
        ('@beta', 'expect', 'pullback=spent'),
        ('@beta', 'expect', 'dive=on'),
        soon('where=layer', 'beta', 600),
        ('@beta', 'expect', 'hp>0'),
        ('@beta', 'repeat', 'press A; wait 10', 'chat=closed', 20),   # (the band shows over no chat box: issue #781)
        soon('band~pulled us back', 'beta', 600),
    ])['STEPS'],
    ('expect', 'crewend~gave'),
    ('expect', 'pullback=free'),
))
# ... and a second deletion: spent, the dive over as alone; Alpha gives nothing.
MANY['crew-pulls-back-once'] = dict(crew_fight(BETA), STEPS=online.course(
    MANY['crew-pulls-back']['STEPS'],
    soon('join=none', '', 600),
    soon('join=none', 'beta', 600),
    ('do', 'battle; wait 10'),
    soon('join=fighting', 'beta', 900),
    ('@beta', 'repeat', 'press A; wait 20', 'dive=none', 120),
    ('repeat', 'press A; wait 20', 'join=none', 120),
    ('expect', 'crewend~won'),
    ('expect', 'pullback=free'),
))
# The field lost, both deleted: each dive over, as before.
MANY['crew-lost-ends-both'] = dict(crew_fight(pulled(3)), STEPS=online.course(
    crew_fight(pulled(3))['STEPS'],
    soon('dive=none', 'beta', 600),
    soon('dive=none', '', 600),
))
# A quit after the pull-back, and the dive taken up again from the portal: still spent.
MANY['crew-pull-back-kept'] = dict(crew_fight(BETA), STEPS=online.course(
    MANY['crew-pulls-back']['STEPS'],
    ('@beta', 'restart', BETA.replace('--scene home', '--scene title')),   # (the game closed on the dive)
    ('@beta', 'repeat', 'press START; wait 40', 'title=menu'),
    ('@beta', 'repeat', 'press A; wait 40', 'scene=emu'),
    ('@beta', 'until', 'where=layer', 1200),
    ('@beta', 'expect', 'pullback=spent'),
))

# Comings and goings (issue #758): three crewed; Beta's PET open, his plate busy on the others'; Gamma's game quit, his
# signal gone on Alpha's band; Gamma's game started again and his dive kept on, on the layer again, his signal back.
MANY['comings-and-goings'] = dict(CAST, GAMES={'beta': online.HOME, 'gamma': online.HOME}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    online.into_square('gamma'), dive('gamma'),
    ('sleep', 1.5),
    soon('crew=3: Alpha Beta Gamma', '', 600),
    ('@beta', 'do', 'press START; wait 40'),
    ('sleep', 1.5),
    soon('mate0=Beta hp 100/100 layer busy', '', 300),
    soon('mate1=Beta hp 100/100 layer busy', 'gamma', 300),
    ('@beta', 'repeat', 'press B; wait 20', 'screen=map', 10),
    ('@gamma', 'restart', online.HOME),               # (Gamma's game quit, as a player's system quits it)
    ('sleep', 1.5),
    soon("comings=Gamma's signal is gone...", '', 600),
    soon("comings=Gamma's signal is gone...", 'beta', 600),
    # (his game started again, through the gate and the portal's "Keep diving", on the layer again)
    online.into_square('gamma'),
    soon('weekoffer=again', 'gamma', 600),
    online.at('gamma', ('do', PORTAL), ('repeat', 'press A; wait 10', 'choice~/', 20)),
    ('@gamma', 'repeat', 'wait 4', 'choice=1/3', 90),
    ('@gamma', 'do', 'press A; wait 6'),
    online.at('gamma', ('repeat', 'press A; wait 10', 'dive=on', 30), ('until', 'where=layer', 1200)),
    ('sleep', 1.5),
    soon("comings=Gamma's signal is back!", '', 600),
    soon('crew=3: Alpha Beta Gamma', '', 600),
))

# A full guardian's door (issue #753): five divers on the guardian's layer, four into the door's queue and the
# fifth after them. The four see the party by name on their plates, the leader first; the fifth is told the party
# is full and keeps his keys (START opens his PET); once one of the four goes alone, a place is open and the fifth,
# asking again, is in. MegaMan's words on the way in are paged before the door is taken, where A is not yet the
# leader's "Go in" (#752).
DOOR = ('alpha', 'beta', 'gamma', 'delta', 'echo')


def to_layer(game):
    """On to the guardian's layer (the dev menu's Next guardian), its words paged."""
    return online.at(game,
                     ('do', 'guardian; wait 60'),
                     ('until', 'screen=map', 900),
                     ('repeat', 'press B; wait 15', 'chat=closed', 30))


def to_door(game):
    """In at the arena's door: his words on the way in paged with A, before the door is taken (B is "not yet")."""
    return online.at(game,
                     ('do', 'by arena; wait 60'),
                     ('repeat', 'press A; wait 30', 'chat=closed', 30),
                     ('do', 'by arena; wait 5; hold AHEAD 90; wait 30'))


def at_a_full_door():
    names = {g: g.capitalize() for g in DOOR}
    steps = online.course(online.into_square(), dive())
    for g in DOOR[1:]:
        steps += online.course(online.into_square(g), dive(g))
    for g in DOOR:
        steps += to_layer('' if g == 'alpha' else g)
    steps += online.course(soon('divers~Echo', '', 600), to_door(''), soon('door=queued: Alpha', '', 300))
    for k, g in enumerate(DOOR[1:4], 2):
        steps += online.course(to_door(g), soon('door=queued: ' + ' '.join(names[d] for d in DOOR[:k]), g, 300))
    steps += online.course(
        soon('door=queued: Alpha Beta Gamma Delta', '', 300),
        ('expect', 'crewview=3 party'),                   # the leader's plates: the other three, by name
        ('expect', 'mate0~Beta'),
        soon('crewview=3 party', 'beta', 300),
        ('@beta', 'expect', 'mate0~Alpha'),               # ... and a member's: the leader first
        to_door('echo'),
        soon('door=full', 'echo', 300))
    return steps


GAMES5 = {g: online.HOME for g in DOOR[1:]}
MANY['door-full'] = dict(CAST, GAMES=GAMES5, STEPS=online.course(
    at_a_full_door(),
    ('@echo', 'do', 'press START; wait 40'),              # his keys his own: START opens the PET
    ('@echo', 'expect', 'screen=pet'),
    ('@echo', 'repeat', 'press B; wait 20', 'screen=map', 10),
    ('@echo', 'expect', 'door=full'),
    ('@delta', 'do', 'press B; wait 10'),                 # Delta goes alone: a place opens
    ('sleep', 3.5),
    soon('door=queued: Alpha Beta Gamma Echo', 'echo', 600),
))
MANY['door-full-alone'] = dict(CAST, GAMES=GAMES5, STEPS=online.course(
    at_a_full_door(),
    ('@echo', 'do', 'press A; wait 10'),                  # A: in alone, the arena closing round him
    soon('card=title', 'echo', 600),
    ('expect', 'door=queued: Alpha Beta Gamma Delta'),    # the four's party as it was
))

# The Board without a visit (issue #759): Alpha deleted on the dive's first layer (fragile: the first hit deletes),
# his game never back in the Square; Beta, in the Square, reads him on the Board, the server's post from his end.
FRAGILE = online.HOME.replace('quiet,', 'fragile,')
MANY['dive-end-on-the-board'] = dict(CAST, START=FRAGILE, GAMES={'beta': online.HOME}, STEPS=online.course(
    online.into_square(),
    dive(),
    ('expect', 'divelink=on'),
    online.into_square('beta'),
    ('do', 'foes 01@42 mm@22; wait 10'),               # (a Mettaur in MegaMan's row: its wave the first hit)
    ('repeat', 'press START; wait 10; press A; wait 90', 'dive=none', 60),   # (the Custom screen's OK, no chip: the first hit deletes)
    soon('weekboard~Alpha:1', 'beta', 600),
))


# After a dive, CONTINUE returns there and takes up its link again.
# Once the dive ends, the personal run at the gate is still there.
TITLE = online.HOME.replace('--scene home', '--scene title')


def back_in(game=''):
    """The game closed and started at its title, CONTINUE: on the dive's layer again."""
    return online.at(game, ('restart', TITLE), ('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'),
                     ('expect', 'divesaved=1'), ('repeat', 'press A; wait 40', 'scene=emu'), ('until', 'where=layer', 1200))


# Both checkpoints stay reachable after losing the connection. Change
# which one was played last, restart, and take CONTINUE both ways.
MENU = [('restart', TITLE), ('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue')]
RUNS = [('do', 'press DOWN; wait 6; press A; wait 20'), ('expect', 'title=runs')]
PLAY = ('repeat', 'press A; wait 40', 'scene=emu')
MANY['continue-last-played'] = dict(CAST, STEPS=online.course(
    online.into_square(), dive(), ('server', 'stop'),
    *MENU, *RUNS,
    ('repeat', 'press UP; wait 6', 'slot=1', 3),
    PLAY, ('until', 'where=town', 1200), ('expect', 'dive=none'),
    *MENU, PLAY, ('until', 'where=town', 1200), ('expect', 'dive=none'),
    *MENU, *RUNS, ('expect', 'slot=1'),
    ('do', 'press DOWN; wait 6; press START; wait 6'),
    ('expect', 'slot=dive'), ('expect', 'slotdepth=1'), ('expect', 'slotplayed!=0'),
    PLAY, ('until', 'where=layer', 1200), ('expect', 'dive=on'),
    *MENU, PLAY, ('until', 'where=layer', 1200), ('expect', 'dive=on'),
))


MANY['dive-kept-apart'] = dict(CAST, STEPS=online.course(
    online.paged(),
    ('keep', 'hp zenny bugfrags place spares'),
    online.into_square(),
    dive(),
    ('expect', 'dive=on'),
    back_in(),
    ('expect', 'dive=on'),
    ('expect', 'layer=1'),
    soon('divelink=on', '', 900),
    soon('divestate=up', '', 900),             # (the Square answered: the dive's room entered again)
    ('restart', FRAGILE.replace('--scene home', '--scene title')),   # (closed again; fragile: the next hit deletes)
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'where=layer', 1200),
    ('do', 'foes 01@42 mm@22; wait 10'),               # (a Mettaur in MegaMan's row: its wave the first hit)
    ('repeat', 'press START; wait 10; press A; wait 90', 'dive=none', 60),
    ('restart', TITLE),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'divesaved=0'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'where=town', 1200),             # the normal run's CONTINUE, at the gate
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('same', 'hp zenny bugfrags place spares'),
))

# ... with a crew: Beta's game closed on the layer, CONTINUE puts him back there, Alpha sees him again, the crew forms.
MANY['dive-continue-crew'] = dict(CAST, GAMES={'beta': online.HOME}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    back_in('beta'),
    soon('divelink=on', 'beta', 900),
    ('sleep', 2),                                     # (the server's crew_form_ms, on its clock)
    soon('divers~Beta', '', 900),
    soon('crew=2: Alpha Beta', 'beta', 900),
    soon('crew=2: Alpha Beta', '', 600),
))

# The door waits for the crew (issue #752, the owner's call of 22 November 2026): Alpha at the guardian's door with
# Beta, his crewmate, still on the layer. Alpha mashes A as a player pages through the arena's words: the door waits
# (a press is no "Go in" while a crewmate is on the way) and Beta's band says Alpha waits at the door. Beta comes,
# mashing A too; the wait is over, Alpha's A takes both in, and they fight the guardian on one field.
MANY['door-waits-crew'] = dict(CAST, GAMES={'beta': online.HOME}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    soon('crew=2: Alpha Beta', '', 600),
    to_layer(''),
    to_layer('beta'),
    soon('divers~Beta', '', 600),
    ('sleep', 1.5),                                       # the crew told where Beta is (crew_vitals_ms)
    to_door(''),
    soon('door=queued: Alpha', '', 300),
    ('expect', 'doorwait~for 1'),                         # waiting for one crewmate
    ('do', 'mash A 60; wait 10'),                         # A mashed: no "Go in" while he is waited for
    ('expect', 'door=queued: Alpha'),
    soon('band~Alpha waits at the door', 'beta', 600),   # Beta told, on the same layer
    to_door('beta'),
    ('@beta', 'do', 'mash A 60'),
    soon('door=queued: Alpha Beta', '', 300),
    ('expect', 'doorwait=0 for 0'),                       # all here: the wait over
    ('do', 'wait 30; press A; wait 10'),                  # the leader's A
    *[step for _ in range(30) for step in (('do', 'press A; wait 20'), ('@beta', 'do', 'press A; wait 20'))],
    soon('partyfield~seat', '', 3000),                    # the guardian's words paged on both, the fight on
    soon('partyfield~seat', 'beta', 3000),
    ('expect', 'partyfield~2 seat'),                      # two MegaMen on one field
))

# The way in (issue #779): a second dive of the week from A on the portal to walking on layer 1 in three presses of
# A and DOWN: the unfinished dive's options at once (A), "Start over" (DOWN, A); the first layer's words and the act's
# card were the week's first dive's, and are not said again.
MANY['second-dive-of-the-week'] = dict(CAST, STEPS=online.course(
    online.into_square(), dive(),
    ('expect', 'layer=1'),
    ('restart', online.HOME),                         # (the game quit on the dive: unfinished)
    online.into_square(),
    soon('weekoffer=again', '', 600),
    ('do', PORTAL),
    ('do', 'press A; wait 10'),                       # 1: the portal's box, its options
    ('repeat', 'wait 4', 'choice=1/3', 90),
    ('do', 'wait 20; press DOWN; wait 6'),            # 2: Start over (a moment after the options are up)
    ('expect', 'choice=2/3'),
    ('do', 'press A; wait 6'),                        # 3
    ('repeat', 'wait 10', 'dive=on', 60),
    ('until', 'where=layer', 1200),
    ('do', 'wait 240'),
    ('expect', 'chat=closed'),                        # no words, no card: walking
    ('expect', 'talk=none'),
))

# The page before a player's first dive (docs/online/weekly-net.md, Telling a dive from a run)
MANY['rule-until-the-first-yes'] = dict(CAST, GUARDS="The portal says that one's own net waits and all finds stay on the dive before a "
                                        "player's first Yes. A No leaves it to be said again, a Yes has it told for good. A "
                                        "player with a Virus Den by then hears once more that it waits as well.",
                                        STEPS=online.course(
    online.into_square(), ('expect', 'weekrule=due'),
    ('do', PORTAL), ('repeat', 'press A; wait 10', 'choice~/2', 20), ('expect', 'choice=2/2'),
    ('repeat', 'press A; wait 10', 'chat=closed', 20), ('expect', 'dive=none'), ('expect', 'weekrule=due'),
    dive(),
    ('restart', online.HOME), online.into_square(), ('expect', 'weekoffer=again'), ('expect', 'weekrule=told'),
    ('restart', online.HOME + ',viruses=1'), online.into_square(), ('expect', 'weekrule=due'),
))

# A queued diver's link cut at the door (issue #751): the server took him out of its queue as it dropped; back, his
# game joins it again (else, past 10 seconds down, he goes in alone): Beta, come to the door after, finds both in it
MANY['door-cut'] = dict(CAST, GAMES={'beta': online.HOME}, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    soon('crew=2: Alpha Beta', '', 600),
    to_layer(''),
    to_layer('beta'),
    soon('divers~Beta', '', 600),
    ('sleep', 1.5),
    to_door(''),
    soon('door=queued: Alpha', '', 300),
    ('do', 'reconnect cut 3'),
    ('sleep', 4.5),                                       # the cut and a try again: the clock's
    soon('divestate=up', '', 1200),
    soon('door=queued: Alpha', '', 300),                  # joined again
    to_door('beta'),
    ('@beta', 'do', 'mash A 60'),
    soon('door=queued: Alpha Beta', 'beta', 300),         # the server's queue knows him again
))

# The door waits for the crew as it was (issue #778): Alpha, Beta and Gamma a crew on the guardian's layer. Alpha goes
# on ahead, out of their sight, and the crew splits (#770: a crew lives on screen); at the door it still waits for the
# two who were his crew ("Waiting for crew 2"). They come one after the other; each is told of the door once, and
# Gamma, in the queue, reads his own line, not a flare.
THREE = {'beta': online.HOME, 'gamma': online.HOME}
MANY['door-waits-who'] = dict(CAST, GAMES=THREE, STEPS=online.course(
    online.into_square(), dive(),
    online.into_square('beta'), dive('beta'),
    online.into_square('gamma'), dive('gamma'),
    ('sleep', 1.5),
    soon('crew=3: Alpha Beta Gamma', '', 900),
    to_layer(''), to_layer('beta'), to_layer('gamma'),
    ('sleep', 1.5),
    soon('crew~3: Alpha', '', 900),
    ('do', 'by arena; wait 60'),                          # Alpha ahead, out of their sight,
    ('repeat', 'press A; wait 30', 'chat=closed', 30),
    ('sleep', 3),                                         # ... the crew split (crew_split_ms)
    soon('crew=0', '', 600),
    ('do', 'by arena; wait 5; hold AHEAD 90; wait 30'),   # and in at the door: it waits for the two
    soon('door=queued: Alpha', '', 300),
    ('expect', 'doorwait~for 2'),
    ('expect', 'band~Waiting for crew'),
    soon('band~Alpha waits at the door', 'beta', 600),
    to_door('beta'),
    soon('door=queued: Alpha Beta', '', 300),
    ('expect', 'doorwait~for 1'),
    to_door('gamma'),
    soon('door=queued: Alpha Beta Gamma', '', 300),
    ('expect', 'doorwait=0 for 0'),                       # all here: the wait over
    ('@gamma', 'do', 'wait 30'),
    ('@gamma', 'expect', 'band=Alpha leads 3  B:Go alone'),   # his own line: Beta's join told him nothing again
))

# An HP reward on a crew's field reaches the run once (issue #769): Alpha, the battle's owner, on 20 HP of 100, so BN6's
# results pick from the rows of a MegaMan low on HP; whatever they give, the run's HP after it is the field's as its
# fight ended and the reward once (the field's read stops before the results' recovery, BN6_PHASE_LEAVING).
# (partyreward=32818: the results' reward 0x8032, HP+50, on every game of the field; partydel=8, a seat nobody holds, so
# that the enemies fall 60 iterations after partyend whatever they are)
LOW = LOUD.replace('onlinename={name}', 'onlinename={name},hp=100/20,partyend=20,partybot=1,partyreward=32818,partydel=8')
MANY['crew-reward-once'] = dict(crew_fight(LOW), STEPS=online.course(
    crew_fight(LOW)['STEPS'],
    ('expect', 'crewend~won'),
    ('expect', 'crewend~reward 8032'),
    ('expect', 'hp=70/100'),                      # (the field's own MegaMan: 20 and the reward once; 100 before, its cap)
    ('@beta', 'expect', 'hp=70/100'),             # (a partner: BN6's results gave him nothing on the field)
))

# A dive's end screen of its own (issue #769): Beta's second deletion on a crew's field ends his dive; his title opens
# the dive's RESULT, the crew's battles fought and won, and his place on the week's Board as the server answers it.
MANY['dive-end-screen'] = dict(crew_fight(BETA), STEPS=online.course(
    MANY['crew-pulls-back']['STEPS'],
    soon('join=none', '', 600),
    soon('join=none', 'beta', 600),
    ('do', 'battle; wait 10'),
    soon('join=fighting', 'beta', 900),
    ('@beta', 'repeat', 'press A; wait 20', 'page=result', 120),   # (BN6's results paged; the dive's RESULT on the title)
    ('@beta', 'expect', 'diveend~crew 2/2'),
    soon('diveend~place 1', 'beta', 600),
))


# Down in a crew's battle, told (issue #780): Beta deleted on the field while Alpha fights on, the one line in his band,
# the pull-back unspent; and in his next crew's battle, deleted again with it spent. partyend at 40, early enough that the bots have not won yet, and the
# field fights on a while after he falls; the enemies 60 iterations after (partydel).
DOWN = LOUD.replace('onlinename={name}', 'onlinename={name},partyend=40,partybot=1,partydel=2')
MANY['crew-down-told'] = dict(crew_fight(DOWN), STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('do', 'battle; wait 10'),
    soon('join=fighting', 'beta', 900),
    ('@beta', 'repeat', 'press A; wait 20', 'partydown=unspent|crewend!=none', 120),
    ('@beta', 'expect', 'partydown=unspent'),
    ('@beta', 'expect', 'hpbox_hp=0'),                # (his own box, 0: never the lead's HP over the band)
    ('@beta', 'repeat', 'press A; wait 20', 'crewend!=none|dive=none', 120),
    ('repeat', 'press A; wait 20', 'crewend!=none|dive=none', 120),
    ('@beta', 'expect', 'pullback=spent'),
    soon('join=none', '', 600),
    soon('join=none', 'beta', 600),
    ('do', 'battle; wait 10'),
    soon('join=fighting', 'beta', 900),
    ('@beta', 'repeat', 'press A; wait 20', 'partydown=spent|page=result', 120),
    ('@beta', 'expect', 'partydown=spent'),
    ('@beta', 'expect', 'hpbox_hp=0'),
))

# A held as the field hands the game back: no press on the layer. The run's own core stands still under the field, its
# last keys those from before it, so a button still held as a fallen MegaMan's game went back came to BN6 as a new
# press: the A that kept paging talked to the NPC before him, and in the chat his game answered his crewmate's next
# battle busy (crew-down-told's failures, Mr.Prog's "HELLO, MEGAMAN!"). Both stand by the layer's first NPC, facing it
# (his A there opens its chat: something to talk to); Beta deleted on the field, A held through his fall and the
# field's end into the layer; no chat opens there, and the next battle has him again.
# Keep a first-layer NPC in reach for the opening chat. A random weekly
# seed can give the layer no one to talk to before the battle.
WEEK_NPC = dict(settings=dict(week_seed=0xABAEDAFA))
MANY['crew-a-held-over'] = dict(crew_fight(DOWN), SERVER=WEEK_NPC, STEPS=online.course(
    MANY['dive-together']['STEPS'],
    ('do', 'by npc; wait 10'),
    ('@beta', 'do', 'by npc; wait 10'),
    ('@beta', 'do', 'press A; wait 40'),
    ('@beta', 'expect', 'chat=open'),
    ('@beta', 'repeat', 'press A; wait 20', 'chat=closed', 20),
    ('sleep', 1.5),
    soon('crew=2: Alpha Beta', 'beta', 600),
    ('do', 'battle; wait 10'),
    soon('join=fighting', 'beta', 900),
    ('@beta', 'repeat', 'hold A 120', 'crewend!=none|dive=none', 30),   # (one A, its batches back to back)
    ('@beta', 'do', 'wait 30; shot'),                 # (let go: time for a chat it had opened to show)
    ('@beta', 'expect', 'where=layer'),
    ('@beta', 'expect', 'chat=closed'),
    ('repeat', 'press A; wait 20', 'crewend!=none|dive=none', 120),
    soon('join=none', '', 600),
    soon('join=none', 'beta', 600),
    ('do', 'battle; wait 10'),
    soon('join=fighting', 'beta', 900),
))

# Crewmates in looks of their own share one field (issue #879): three divers, each MegaMan in another look, are taken
# into Alpha's battle together, and at the guardian's door into one fight. The field is built from BN6's own colours
# on every game, each seat's look riding with his MegaMan into the battle sprite's spare palettes: every hash agrees,
# and each seat's MegaMan is drawn in his own player's look (`partylooks`, seat by seat), as in a NetBattle.
LOOKS = {'': 'look=2.2,2.9,2.12', 'beta': 'look=3.6,3.2,3.11', 'gamma': 'look=4.2,4.5,4.9'}
DRAWN = ('partylooks~0:drawn', 'partylooks~1:drawn', 'partylooks~2:drawn')


def in_looks(start):
    return {game or 'alpha': start + ',' + look for game, look in LOOKS.items()}


def three_dive():
    return online.course(*[part for game in LOOKS for part in online.course(online.into_square(game), dive(game))],
                         ('sleep', 1.5),
                         soon('crew=3: Alpha Beta Gamma', '', 900),
                         soon('crew=3: Alpha Beta Gamma', 'beta', 600),
                         soon('crew=3: Alpha Beta Gamma', 'gamma', 600))


CREW_LOOKS = in_looks(LOUD)
MANY['crew-battle-in-looks'] = dict(CAST, START=CREW_LOOKS['alpha'], GAMES={g: CREW_LOOKS[g] for g in ('beta', 'gamma')},
                                    STEPS=online.course(
    three_dive(),
    ('do', 'battle; wait 10'),
    soon('join=fighting', 'beta', 900),
    soon('join=fighting', 'gamma', 900),
    *[soon('partyagreed>=3', game, 1500) for game in LOOKS],   # the fields one: every seat's hash agrees
    *[soon(c, game, 600) for game in LOOKS for c in DRAWN],   # each MegaMan in his own player's look, on every game
    # (each Custom screen closed, every seat's own: the three on the open field, still each in his own look)
    *[step for game in LOOKS for step in soon('partycustom=chips', game, 600)
      + online.at(game, ('do', 'press START; wait 10; press A; wait 10'))],
    ('do', 'wait 90'),
    *[soon(c, game, 600) for game in LOOKS for c in DRAWN],
    ('do', 'shot'),
    ('@beta', 'do', 'shot'),
))

DOOR_LOOKS = in_looks(online.HOME)
MANY['guardian-in-looks'] = dict(CAST, START=DOOR_LOOKS['alpha'], GAMES={g: DOOR_LOOKS[g] for g in ('beta', 'gamma')},
                                 STEPS=online.course(
    three_dive(),
    *[to_layer(game) for game in LOOKS],
    soon('divers~Gamma', '', 600),
    ('sleep', 1.5),                                       # the crew told where each is (crew_vitals_ms)
    *[to_door(game) for game in LOOKS],
    *[online.at(game, ('do', 'mash A 60')) for game in ('beta', 'gamma')],
    soon('door=queued: Alpha Beta Gamma', '', 600),
    ('do', 'wait 30; press A; wait 10'),                  # the leader's A
    *[step for _ in range(30) for game in LOOKS for step in online.at(game, ('do', 'press A; wait 20'))],
    *[soon('partyfield~3 seat', game, 3000) for game in LOOKS],   # three MegaMen on one field
    *[soon('partyagreed>=3', game, 1500) for game in LOOKS],
    *[soon(c, game, 600) for game in LOOKS for c in DRAWN],
    ('do', 'shot'),
))
