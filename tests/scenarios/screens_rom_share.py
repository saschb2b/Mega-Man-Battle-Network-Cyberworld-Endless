"""The ROMs from one device to another: a game with none finds one that has
all three, asks for them with one press, and plays once the other player
allowed it. The question comes over whatever that player is doing: the
title, a battle, the Net Square. Games of this machine, over its loopback."""
import scenarios_online as online

ALL = ('bn5', 'bn4')
LOCAL = 'CYBERWORLD_SHARE_LOCAL={share} HOME={dir} '
LAUNCHER = LOCAL + '--scene launcher'
CHECK = 'CYBERWORLD_TEST_ROMS=strict ' + LOCAL + '--scene title --launcher off'
# (a host's three ROMs come from a drop: ROMS is both games' folder, and empty)
FILLED = [
    ('do', 'wait 20; drop {roms}; wait 20'),
    ('expect', 'roms=bn6 bn5 bn4'),
    ('expect', 'romfocus=play'),
]
TITLE = [
    *FILLED,
    ('expect', 'romshare=off'),                   # not before its game has begun
    ('do', 'press A; wait 10'),
    ('until', 'screen=title', 600),
    ('until', 'romshare=on', 600),                # nothing to turn on
]
ASKS = [
    ('@beta', 'until', 'romcopy=offered', 100000),
    ('@beta', 'do', 'press A; wait 6'),
    ('@beta', 'expect', 'romcopy=asking'),
]
ASKED = [
    ('until', 'screen=share-question', 20000),
    ('expect', 'romshare=asked'),
]
READY = [
    ('until', 'shareask=no', 200),                # the cursor on No, once the buttons have rested
]
YES = [
    *READY,
    ('do', 'press LEFT; wait 6'),
    ('expect', 'shareask=yes'),
    ('do', 'press A; wait 10'),
]
NO = [
    *READY,
    ('do', 'press A; wait 10'),
    ('expect', 'romshare=on'),
    ('@beta', 'until', 'romnotekind=bad', 100000),
    ('@beta', 'expect', 'romnote~declined'),
    ('@beta', 'expect', 'roms=none'),
]


def two(client, steps, **more):
    return dict(START=LAUNCHER, GAMES={'beta': client}, NEEDS=ALL, ROMS=(), STEPS=steps, **more)


MANY = {
    'one-press': two(LAUNCHER, [
        *FILLED,
        ('@beta', 'do', 'wait 200'),
        ('@beta', 'expect', 'romcopy=none|romfocus=bn6'),   # nobody there yet
        *TITLE[len(FILLED):],
        ('@beta', 'until', 'romcopy=offered', 100000),
        ('@beta', 'expect', 'romfocus=copy'),     # the quickest way in has the cursor
        *ASKS,
        ('@beta', 'expect', 'romnote~Answer Yes on'),
        *ASKED,
        *YES,
        ('expect', 'screen=title'),
        ('@beta', 'until', 'roms=bn6 bn5 bn4', 200000),
        ('@beta', 'expect', 'romfocus=play'),
        ('@beta', 'expect', 'romnote~Ready to play'),
        ('until', 'romshare=on', 20000),
        ('@beta', 'do', 'press A; wait 10'),
        ('@beta', 'until', 'screen=title', 600),
        # kept: the next start needs nobody
        ('@beta', 'restart', 'CYBERWORLD_TEST_ROMS=strict HOME={dir} --scene title'),
        ('@beta', 'expect', 'screen=title'),
        ('@beta', 'expect', 'roms=bn6 bn5 bn4'),
    ]),
    'declined': two(LAUNCHER, [
        *TITLE,
        *ASKS,
        *ASKED,
        *NO,
        ('expect', 'screen=title'),
        # asked again, and taken back before the other player answered: the box says so and waits
        *ASKS,
        *ASKED,
        *READY,
        ('@beta', 'do', 'press B; wait 6'),
        ('@beta', 'until', 'romnote~cancelled', 100000),
        ('until', 'shareask=over', 20000),
        ('do', 'wait 120'),
        ('expect', 'screen=share-question'),
        ('do', 'press A; wait 10'),
        ('expect', 'screen=title'),
        ('expect', 'romshare=on'),
    ]),
    # The battle stands still under the question, and neither the presses
    # meant for it before nor the answer's own reach the other.
    'in-a-battle': two(LAUNCHER, [
        *TITLE,
        ('restart', LOCAL + '--scene emu --seed 1 --run-depth 2 --dev quiet,god'),
        ('do', 'battle; wait 60'),
        ('until', 'battlestep=custom', 2000),
        ('do', 'press START; wait 20'),           # its cursor on OK: an A that got through would begin the fight
        *ASKS,
        ('repeat', 'mash B 10', 'screen=share-question', 2000),
        ('do', 'mash B 60'),
        ('expect', 'romshare=asked'),             # a B mashed on from before is no answer
        *YES,
        ('expect', 'screen=battle'),
        ('do', 'wait 30'),
        ('expect', 'battlestep=custom'),
        ('@beta', 'until', 'roms=bn6 bn5 bn4', 200000),   # sent while the battle goes on
        ('do', 'press A; wait 60'),
        ('expect', 'battlestep=fight'),
    ]),
    # Others play on in the Square: the visit goes on under the question.
    'in-the-square': two(LAUNCHER, [
        *TITLE,
        ('restart', LOCAL + online.HOME),
        *online.into_square(),
        *ASKS,
        *ASKED,
        ('do', 'wait 1800'),
        ('expect', 'screen=share-question'),
        ('expect', 'visit=square'),
        *NO,
        ('do', 'wait 60'),
        ('expect', 'visit=square'),
        ('expect', 'part=plaza'),
        ('@beta', 'expect', 'romcopy=offered'),   # and may ask again
    ], SERVER=True),
    # Turned off on the ROMs screen: nobody is offered anything, the next start neither.
    'turned-off': two(LAUNCHER, [
        *FILLED,
        ('do', 'press LEFT; wait 6'),
        ('expect', 'romfocus=alt'),
        ('expect', 'romnote~You approve each copy'),
        ('do', 'press A; wait 10'),
        ('expect', 'romnote~Sharing is off'),
        ('do', 'press RIGHT; wait 6; press A; wait 10'),
        ('until', 'screen=title', 600),
        ('do', 'wait 60'),
        ('expect', 'romshare=off'),
        ('restart', LOCAL + '--scene title'),
        ('do', 'wait 60'),
        ('expect', 'romshare=off'),
        ('@beta', 'do', 'wait 300'),
        ('@beta', 'expect', 'romcopy=none|romfocus=bn6'),
    ]),
    # A handheld has no picker: A on ROM CHECK, and the game begins with the last ROM.
    'a-handheld-rom-check': two(CHECK, [
        *TITLE,
        ('@beta', 'expect', 'scene=error'),
        *ASKS,
        *ASKED,
        *YES,
        ('@beta', 'until', 'screen=title', 200000),
        ('@beta', 'expect', 'roms=bn6 bn5 bn4'),
    ]),
}
