"""The Arena from the Net Square (docs/online/arena/): a Practice NetBattle
asked of another player's MegaMan, taken, fought to its end by both games,
its result on both cards and in each game's record; a challenge turned
down and one called off; a player whose game closes mid-battle, the
other's card saying so and his own run going on; and a player whose link
drops mid-battle for some seconds, the battle held on both games and
fought to its end (protocol v21, issue #180)."""
import scenarios_online as online
from scenarios_online import soon

# (arenaboth: a game takes a challenge at once and plays its battle by script, charged shots; arenahp: its own MegaMan's
# HP. The scripts are the same on both sides and the link's timing decides between equals (9 to 0 one run, 0 to 4 the
# next), so Alpha comes with HP no script's shots take and Beta with one shot's)
FIGHT = online.HOME + ',arenaboth,arenadelay=6,arenahp=200'
FIGHT_WEAK = online.HOME + ',arenaboth,arenadelay=6,arenahp=5'
CAST = dict(NEEDS=online.NEEDS, SERVER=True)
# (issue #854: each MegaMan in his player's look, given by the dev switch until the Square carries the peer's: Alpha's
# armour red and suit green, Beta's armour yellow, suit purple and accent green; each game names its own look first)
LOOK_A, LOOK_B, LOOK_C = '0306FF0207FF', '06040B010309', '0B0B0B050507'
# (both in the plaza, Alpha within A's reach of Beta and facing him: BN6's talk probe reaches 8 ahead, a peer within 24 of it)
PAIR = online.course(
    online.into_square(),
    online.into_square('beta'),
    soon('peers~Beta'),
    ('@beta', 'do', 'place 116 -52 5; wait 10'),
    ('do', 'place 92 -52 1; wait 10'),
)
MEET = online.course(PAIR, soon('peer~Beta at 116 -52'))
# (his card paged to its options, Battle the first: the challenge)
CHALLENGE = [('repeat', 'press A; wait 10', 'choice=1/3', 20), *online.pick('challenge~to Beta|visit=battle')]

BATTLE_MENU = [
    ('repeat', 'press A; wait 10', 'choice=1/3', 20),
    ('do', 'wait 35; press A; wait 60'), ('expect', 'choice=1/2'),
]

# Mr.Prog on the arrival lane. One A opens the setup, even in an empty channel.
ATTENDANT = [('do', 'place 84 87 3; wait 15; press A; wait 35'), ('expect', 'terminal~arena')]
EDIT = [('do', 'press A; wait 100'), ('expect', 'terminal~editing')]
SWAP = 'press A; wait 30; press RIGHT; wait 30; press A; wait 40'
LEAVE_EDITOR = '; press B; wait 60'
CLOSE = [('do', 'press B; wait 45'), ('expect', 'visit=square'), ('expect', 'arena=idle')]
CONFIRM = 'press RIGHT; wait 5; press A; wait 15'

MANY = {
    'archive-folder': dict(CAST, START=online.HOME, STEPS=online.course(
        # File Cannon A at home. In the Square save a third A over the first B.
        online.paged(), ('do', 'chip 1 B 1; wait 150; place -144 84 3; wait 20; press A; wait 65'),
        ('expect', 'terminal~ready'), ('do', 'press A; wait 6; ' + CONFIRM),
        ('expect', 'terminal~codes 1 complete 0'), ('do', 'press B; wait 30'), ('keep', 'chips folder spares'),
        online.into_square(), ('expect', 'peers=0'),
        ('do', 'hold RIGHT 6; hold DOWN+RIGHT+B 26; wait 12; press A; wait 35'), ('expect', 'terminal~arena'),
        EDIT, ('do', 'press DOWN; wait 16; press DOWN; wait 16; ' + SWAP + LEAVE_EDITOR),
        ('expect', 'terminal~notice 3'), ('expect', 'archivefolder~invalid -1 saved 0001 third 0001'),
        CLOSE, online.home_again(), ('same', 'chips folder spares'),
        ('restart', online.HOME.replace('--scene home', '--scene title')),
        ('repeat', 'press START; wait 40', 'title=menu'), ('repeat', 'press A; wait 40', 'scene=emu'),
        ('until', "place=Lan's HP", 1200), ('repeat', 'mash A 60', 'held=none', 20),
        ('same', 'chips folder spares'), ('do', 'place -40 -8 7; wait 20; place 16 72 3; wait 10'),
        soon('visit=square', '', 900), soon('held=none', '', 600), ATTENDANT,
        ('expect', 'archivefolder~invalid -1 saved 0001 third 0001'),
    )),
    'archive-limit': dict(CAST, START=online.HOME, STEPS=online.course(
        # One Library copy. Adding a second unfiled code needs repair. Discard returns to the attendant.
        online.paged(), ('do', 'chip 1 B 1; wait 150'), ('keep', 'chips folder spares'),
        online.into_square(), ATTENDANT, EDIT,
        ('do', SWAP + '; press DOWN; wait 16; press A; wait 25; press LEFT; wait 24; '
               'press DOWN; wait 18; press A; wait 28' + LEAVE_EDITOR),
        ('expect', 'archivefolder~first 0801 invalid 1 saved 0000'),
        ('do', 'press B; wait 8'), ('expect', 'terminal~confirm 5 yes 0'),
        ('do', CONFIRM), ('expect', 'visit=square'), ATTENDANT, ('expect', 'archivefolder~first 0001 invalid -1 saved 0000'),
        CLOSE, online.home_again(), ('same', 'chips folder spares'),
    )),
    'archive-battle': dict(CAST, START=FIGHT, GAMES={'beta': FIGHT_WEAK}, STEPS=online.course(
        MEET, BATTLE_MENU,
        ('do', 'press DOWN; wait 12'), ('expect', 'choice=2/2'),
        online.pick('challenge~to Beta|visit=battle'),
        soon('arena=battle', '', 1200), soon('arena=battle', 'beta', 900),
        ('expect', 'arenaform~4 hp 1000/1000 buster 3/3/3'),
        ('@beta', 'expect', 'arenaform~4 hp 1000/1000 buster 3/3/3'),
    )),
    'archive-edit': dict(CAST, START=FIGHT, GAMES={'beta': FIGHT_WEAK}, STEPS=online.course(
        MEET, ATTENDANT, EDIT, ('do', SWAP + LEAVE_EDITOR),
        ('expect', 'terminal~notice 3'), ('expect', 'archivefolder~saved 0801'),
        CLOSE, ('do', 'place 92 -52 1; wait 10'),
        BATTLE_MENU, ('do', 'press DOWN; wait 12'), online.pick('challenge~to Beta|visit=battle'),
        soon('arena=battle', '', 1200), soon('arena=battle', 'beta', 900),
        ('expect', 'arenaform~first 0801/0001'), ('@beta', 'expect', 'arenaform~first 0001/0801'),
    )),
    # The match starts in the plaza. A third player sees it there, takes the Arena warp,
    # asks the referee to watch and comes back to the stands. Gamma enters first so
    # the walk starts on the centre lane and Alpha is Gamma's first reported peer.
    'watch-from-square': dict(CAST, START=FIGHT, GAMES={'beta': FIGHT, 'gamma': online.HOME}, STEPS=online.course(
        online.into_square('gamma'), PAIR, ('do', 'wait 40'), CHALLENGE,
        soon('visit=battle', '', 900),
        soon('peer~Alpha at 92 -52 in plaza battle', 'gamma', 900),
        ('@gamma', 'do', 'wait 30'),
        ('@gamma', 'repeat', 'hold UP+RIGHT+B 6', 'part=arena', 90),
        soon('held=none', 'gamma', 600),
        ('@gamma', 'do', 'wait 150; place 404 86 3; wait 15'),
        ('@gamma', 'repeat', 'press A; wait 12', 'choice=1/2', 40),
        online.pick('visit=watching', 'gamma'),
        ('@gamma', 'do', 'wait 80'),
        ('@gamma', 'repeat', 'press B; wait 10', 'visit=square', 30),
        ('@gamma', 'expect', 'part=arena'),
    )),
    'netbattle': dict(CAST, START=FIGHT, GAMES={'beta': FIGHT_WEAK}, STEPS=online.course(
        MEET, CHALLENGE,
        soon('visit=battle', '', 600),
        soon('visit=battle', 'beta', 600),
        soon('arena=battle', '', 900),             # the way in: both PETs linked, the Custom screen
        ('expect', 'peer~Beta at 116 -52 in plaza battle'),
        soon('arena=over', '', 6000),              # fought to its end by both games' scripts
        ('expect', 'arenacard=won'),
        ('expect', 'arenahp>=1'),                   # his own HP left, then the other's: "196 0"
        ('expect', 'arenahp~ 0'),
        ('expect', 'rematch=open no'),             # asked on the card, the cursor on No
        soon('arena=over', 'beta', 600),
        ('@beta', 'expect', 'arenacard=lost'),
        ('@beta', 'expect', 'arenahp<=0'),            # "0 196": his own, then the other's
        ('repeat', 'press B; wait 10', 'visit=square', 20),
        ('expect', 'bout=won against Beta won 1 lost 0'),
        ('expect', 'bouts=1'),
        ('expect', 'squarex=92'),                  # back where he stood
        ('@beta', 'repeat', 'press B; wait 10', 'visit=square', 20),
        ('@beta', 'expect', 'bout=lost against Alpha won 0 lost 1'),
    )),
    # (both games' cores take both looks before they start: the battle fought to its end, every hash agreed)
    'netbattle-looks': dict(CAST, START=FIGHT + f',arenalook={LOOK_A}/{LOOK_B}', GAMES={'beta': FIGHT_WEAK + f',arenalook={LOOK_B}/{LOOK_A}'},
        STEPS=online.course(
            MEET, CHALLENGE,
            soon('arena=battle', '', 1500),
            soon('arena=battle', 'beta', 600),
            ('expect', 'arenalooks=on'),
            ('@beta', 'expect', 'arenalooks=on'),
            soon('arena=over', '', 6000),
            ('expect', 'arenacard=won'),
            soon('arena=over', 'beta', 600),
            ('@beta', 'expect', 'arenacard=lost'),
        )),
    # (the mutation: Beta given another look for Alpha, his cores' palettes apart: the games part before the first frame)
    'netbattle-looks-apart': dict(CAST, START=FIGHT + f',arenalook={LOOK_A}/{LOOK_B}', GAMES={'beta': FIGHT_WEAK + f',arenalook={LOOK_B}/{LOOK_C}'},
        STEPS=online.course(
            MEET, CHALLENGE,
            soon('arenastop=apart', '', 1500),
            soon('arenastop=apart', 'beta', 600),
            ('expect', 'bouts=0'),
        )),
    'challenge-turned-down': dict(CAST, START=online.HOME, GAMES={'beta': online.HOME}, STEPS=online.course(
        MEET, CHALLENGE,
        soon('challenge~to Beta'),
        soon('challenge~from Alpha', 'beta'),
        ('@beta', 'repeat', 'press A; wait 10', 'choice~/2', 20),   # "Alpha's MegaMan wants a Practice NetBattle!", paged
        ('@beta', 'repeat', 'wait 4', 'choice=2/2', 90),            # "Take it?", the cursor on No
        ('@beta', 'do', 'press A; wait 10'),
        soon('challenge=none', 'beta'),
        soon('challenge=none'),
        ('repeat', 'press A; wait 10', 'chat=closed', 20),   # MegaMan's word on it
        ('expect', 'arena=idle'),
        ('expect', 'bouts=0'),
        ('expect', 'visit=square'),
        ('@beta', 'expect', 'visit=square'),
        ('@beta', 'expect', 'bouts=0'),
    )),
    'challenge-called-off': dict(CAST, START=online.HOME, GAMES={'beta': online.HOME}, STEPS=online.course(
        MEET, CHALLENGE,
        soon('challenge~to Beta'),
        soon('challenge~from Alpha', 'beta'),
        ('do', 'wait 30'),
        ('repeat', 'press A; wait 10', 'choice=1/3', 20),    # his card again: Call off in Battle's place
        online.pick('challenge=none'),
        soon('challenge=none'),
        soon('challenge=none', 'beta'),
        ('@beta', 'repeat', 'press A; wait 10', 'chat=closed', 20),
        ('@beta', 'expect', 'arena=idle'),
        ('expect', 'bouts=0'),
    )),
    'leaves-mid-battle': dict(CAST, START=FIGHT, GAMES={'beta': FIGHT}, STEPS=online.course(
        online.paged('beta'),
        ('@beta', 'keep', 'hp zenny spares place'),
        MEET, CHALLENGE,
        soon('arena=battle', '', 900),
        soon('arena=battle', 'beta', 900),
        ('do', 'wait 120'),
        # (Beta's game closed in the fight, as his system closes it; then started again: CONTINUE at the gate's checkpoint)
        ('@beta', 'restart', '--scene title'),
        soon('arena=over', '', 1200),
        ('expect', 'arenacard=stopped'),
        ('repeat', 'press B; wait 10', 'visit=square', 20),
        ('expect', 'bout~stopped'),
        soon('peers=0', '', 600),
        ('@beta', 'repeat', 'press START; wait 40', 'title=menu'),
        ('@beta', 'expect', 'cursor=continue'),
        ('@beta', 'repeat', 'press A; wait 40', 'scene=emu'),
        ('@beta', 'until', 'where=town', 1200),
        ('@beta', 'repeat', 'mash A 60; wait 30', 'chat=closed'),
        ('@beta', 'same', 'hp zenny spares place'),
        ('@beta', 'expect', 'visit=home'),
    )),
    # (Beta's link cut mid-battle for four seconds, as a lost network leaves it: his game tries again, takes his place
    # and the battle back; both games' keys the link lost sent again, and the battle fought to its end on both)
    'link-drops-mid-battle': dict(CAST, START=FIGHT, GAMES={'beta': FIGHT_WEAK}, STEPS=online.course(
        MEET, CHALLENGE,
        soon('arena=battle', '', 900),
        soon('arena=battle', 'beta', 900),
        ('do', 'wait 120'),
        ('@beta', 'do', 'reconnect cut 4'),
        soon('arenalink~down', 'beta', 120),        # the link down, the battle held on
        ('@beta', 'expect', 'arena=battle'),
        soon('link=up', 'beta', 900),               # back: his place taken back
        ('@beta', 'expect', 'resumes=1'),
        ('@beta', 'expect', 'arenalink~up'),
        ('@beta', 'expect', 'arena=battle'),
        ('expect', 'arena=battle'),                 # Alpha's battle waited on his keys, never stopped
        soon('arena=over', '', 6000),
        ('expect', 'arenacard=won'),
        soon('arena=over', 'beta', 600),
        ('@beta', 'expect', 'arenacard=lost'),
        ('@beta', 'expect', 'arenalink>=1'),          # his keys the link lost sent again (its first number: resent)
    )),
    # (v32: the keys over UDP too. Beta's WebSocket cut mid-battle for four seconds: his keys and Alpha's still come by
    # datagram, relayed by the server that holds his place, so Alpha's battle never waits on him (over the WebSocket alone
    # it waited 228 ticks and Beta's 236, link-drops-mid-battle before v32), and both fight it to its end)
    'udp-through-a-drop': dict(CAST, START=FIGHT, GAMES={'beta': FIGHT_WEAK}, STEPS=online.course(
        MEET, CHALLENGE,
        soon('arena=battle', '', 900),
        soon('arena=battle', 'beta', 900),
        ('do', 'wait 120'),
        ('expect', 'arenalink~udpup'),
        ('@beta', 'expect', 'arenalink~udpup'),
        ('keep', 'arenaudp arenaframes'),
        ('@beta', 'do', 'reconnect cut 4'),
        online.paced('arenalink~down', 'beta', 4),   # (looked for over the cut's four seconds of the clock)
        ('do', 'wait 180'),                         # three seconds into the cut
        # (Beta's frames came to Alpha by datagram with his WebSocket down, and Alpha's battle went on: over the WebSocket
        # alone none came and it stood. Not the ticks it waited, which a loaded machine's slow game makes whatever the
        # link: 590 in this cut's 180 ticks with both games crawling, issue #1033)
        ('moved', 'arenaudp', '>=1'),
        ('moved', 'arenaframes', '>=1'),
        soon('link=up', 'beta', 900),
        soon('arena=over', '', 6000),
        ('expect', 'arenacard=won'),
        soon('arena=over', 'beta', 600),
        ('@beta', 'expect', 'arenacard=lost'),
    )),
    # (a bad network between both games and the server: everything 40 ms on its way, nothing through for some 120 ms every
    # second or two, no datagrams. The other's keys fall short here again and again, so each game asks for frames of delay on
    # them and is lent them over the server, and the battle goes to its end on both, every hash agreeing, on delays that
    # changed under way. How often a picture stood is tests/test_arena_pace.c's to say: a loaded machine makes waits of its own)
    'late-keys': dict(NEEDS=online.NEEDS, SERVER=dict(network='--way 40 --noise 3 --every 1.5 --block 120 --no-udp --seed 5'),
                      START=FIGHT.replace('arenadelay=6', 'arenawindow=3'), GAMES={'beta': FIGHT_WEAK.replace('arenadelay=6,arenahp=5', 'arenawindow=3,arenahp=60')},
                      STEPS=online.course(
        MEET, CHALLENGE,
        soon('arena=battle', '', 1500),
        soon('arena=battle', 'beta', 900),
        ('expect', 'arenalink~udpdown'),
        soon('arenapace!~asked 0', '', 1800),
        soon('arenapace!~lent 0', 'beta', 600),
        soon('arena=over', '', 6000),
        ('expect', 'arenacard=won'),
        soon('arena=over', 'beta', 600),
        ('@beta', 'expect', 'arenacard=lost'),
    )),
    # (a first NetBattle on fresh data folders, its delay the server's: the window asked with guessed from the run's
    # own core, no battle's cost kept yet (issue #180); fought to its end on both, every hash agreeing. The delays START
    # gives are the server's rule's (server/tests' test_own_delays) and this machine's speed: own 0 0 on an idle one, its
    # windows covering the trip; under load the core's frame costs 2.4 times as much, the window guessed is 2 where it was
    # 8 and the server rightly gives a delay (issue #1033). So the guess and the battle are held here, not one speed)
    'first-netbattle': dict(CAST, START=FIGHT.replace(',arenadelay=6', ''), GAMES={'beta': FIGHT_WEAK.replace(',arenadelay=6', '')},
                            STEPS=online.course(
        MEET, CHALLENGE,
        soon('arena=battle', '', 900),
        soon('arena=battle', 'beta', 900),
        ('expect', 'arenaask~guessed'),
        ('@beta', 'expect', 'arenaask~guessed'),
        ('expect', 'arenalink~own'),
        ('@beta', 'expect', 'arenalink~own'),
        soon('arena=over', '', 6000),
        ('expect', 'arenacard=won'),
        soon('arena=over', 'beta', 600),
        ('@beta', 'expect', 'arenacard=lost'),
    )),
    'server-gone-mid-battle': dict(CAST, START=FIGHT, GAMES={'beta': FIGHT}, STEPS=online.course(
        online.paged(),
        ('keep', 'hp zenny spares place'),
        MEET, CHALLENGE,
        soon('arena=battle', '', 900),
        soon('arena=battle', 'beta', 900),
        ('do', 'wait 60'),
        ('server', 'stop'),
        soon('arena=over', '', 1800),              # the battle stopped, its card saying so
        ('expect', 'arenacard=stopped'),
        ('repeat', 'press B; wait 10', 'visit=waiting|visit=home', 20),
        ('repeat', 'press B; wait 10', 'visit=home', 6),   # the Square's link gone too: B, home
        ('expect', 'visitended=lost'),
        ('repeat', 'mash A 60; wait 30', 'chat=closed'),
        ('same', 'hp zenny spares place'),
    )),
}
