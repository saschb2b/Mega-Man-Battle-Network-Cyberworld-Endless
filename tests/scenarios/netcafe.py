"""By the Ducks (docs/game/netcafe.md). The optional visit starts in
town. It's safe to play, decline, return through the ring, or CONTINUE
among the same friends without spending a dive or a chip."""

FLAG = 'CYBERWORLD_FRIENDS=1 '
HOME = FLAG + 'CYBERWORLD_STATE_POS=1 --scene home --run-depth 7 --seed 3 --dev friends=3,viruses=1,lab'
FREE = ('until', 'held=none', 600)
PAGED = ('repeat', 'press A; wait 20', 'chat=closed', 40)
ARRIVED = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]
TO_CAFE = 'hold UP+RIGHT 64; hold DOWN+RIGHT 32; hold UP+RIGHT 52'
ENTER = ARRIVED + [
    ('keep', 'chips folder'),
    ('do', 'wait 60; hold UP+RIGHT 400; hold DOWN+RIGHT 60; ' + TO_CAFE),
    ('until', 'place=NetCafe', 600), FREE, ('do', 'wait 80'),
    ('expect', 'table=1 3 2'), ('expect', 'chat=closed'),
]
GUEST = 'place -40 8 3; wait 12; press A; wait 40'
COUNTER = 'place 12 -4 7; wait 12; press A; wait 40'


def ask(n):
    return ('repeat', 'press A; wait 40', f'choice=1/{n}', 12)


def pick(n):
    return ('do', 'wait 60; ' + 'press DOWN; wait 20; ' * (n - 1) + 'press A; wait 45')


SHORTCUT = ('do', 'wait 60; place 144 48 1; wait 10; ' + TO_CAFE + '; wait 200')
ROLL = FLAG + 'hp --dev friends=2'
READING = 'place 112 8 3; wait 12; press A; wait 40'
LOUNGE = 'place 48 46 3; wait 12; press A; wait 40'


def play(at, expect):
    return [('do', at), ask(3), pick(2), ask(2), pick(1), ('expect', expect)]


TAG = [SHORTCUT, ('keep', 'chips folder friend0')] + play(GUEST, 'tag~guard')
QUAKE = ENTER + play(GUEST, 'quake~wave 0 lane 1 safe 0 age 0 hits 0')
PATROL = ENTER + play(LOUNGE, 'wind~lane 1 tanks 2 3 4')
CREW = ENTER + play(READING, 'crew~at 0 1 fire 16520')
SHOP = ARRIVED + [('restart', HOME)] + ARRIVED + [
    SHORTCUT, ('expect', 'table=3 2 4'), ('keep', 'friend4 chips folder'),
] + play(LOUNGE, 'packgame~cover 0 packed 0')
LEAVE = [('do', 'press B; wait 36'), ('expect', 'chat=closed'), FREE, ('same', 'chips folder')]
DODGE = ('do', 'press UP; hold A 1; wait 75; hold DOWN 1; wait 76; hold UP 1; wait 76; '
              'hold DOWN 1; wait 2; hold DOWN 1; wait 73; hold UP 1; wait 70')

MANY = {
    'turn': dict(
        GUARDS="Take the fork before the Virus Den, walk off the cafe's ring, then walk back through it. The Den still opens.",
        START=HOME, STEPS=ENTER + [
            ('expect', 'pos~-80 0 0 '),
            ('do', 'hold DOWN+LEFT 30; wait 200'), ('expect', "place=Lan's HP"), FREE,
            ('expect', 'pos~220 80 0 '), ('same', 'chips folder'),
            ('do', 'hold UP+LEFT 32; hold DOWN+LEFT 76; hold DOWN+RIGHT 68; wait 200'),
            ('expect', 'place=Virus Den'), FREE,
        ]),
    'chat': dict(
        GUARDS="Keep a choice of partners. Another chat or trip through the link can't advance it.",
        START=HOME, STEPS=ENTER + [
            ('do', GUEST), ask(3), pick(1), ask(2), pick(2), PAGED, FREE,
            ('expect', 'friend1~habit 2 close 1'), ('keep', 'friend1 table'),
            ('do', GUEST), ask(3), pick(1), PAGED, FREE,
            ('do', 'press R; wait 200'), ('expect', "place=Lan's HP"),
            ('do', 'hold UP+RIGHT 35; wait 200'), ('expect', 'place=NetCafe'),
            ('same', 'friend1 table chips folder'),
        ]),
    'aisle': dict(
        GUARDS="Walk from the door to each guest. The table, lounge and bookcase all leave room for a conversation.",
        START=HOME, STEPS=ENTER + [
            ('do', 'hold UP+RIGHT 42; hold DOWN+RIGHT 10; wait 6; press A; wait 80'), ('expect', 'chat=open'),
            ('do', 'mash B 180; wait 18; hold UP+LEFT 10; wait 6; hold UP+RIGHT 90; hold DOWN+RIGHT 48; wait 6; press A; wait 80'),
            ('expect', 'chat=open'), ('do', 'mash B 180; wait 18; hold UP+LEFT 48; wait 8; hold UP+RIGHT 66; hold DOWN+RIGHT 10; wait 6; press A; wait 80'),
            ('expect', 'chat=open'),
        ]),
    'tag': dict(
        GUARDS="Roll runs, then guards. Holding A never takes the next turn. Declining a replay leaves the promise and folder alone.",
        START=ROLL, STEPS=TAG + [
            ('do', 'press LEFT; wait 5; hold A 120'), ('expect', 'tag~run lane 2 age 0'),
            ('do', 'wait 4; press RIGHT; wait 10'), ('expect', 'tag~run lane 1'),
            ('do', 'press A; wait 130'), ask(2), pick(2), FREE, ('same', 'friend0 chips folder'),
        ]),
    'quake': dict(
        GUARDS="Start in safety, dodge five slams, replay with a different opener and leave freely. Gregar alone needs no extra Navi sheet.",
        START=HOME, STEPS=QUAKE + [
            ('keep', 'friend1 hp zenny'), DODGE, ('expect', 'quake~wave 4 lane 1 safe 1'), ('expect', 'quake~hits 0'),
            ('do', 'wait 90'), ask(2), pick(1), ('expect', 'quake~safe 1 age 0'), ('same', 'friend1 hp zenny'),
        ] + LEAVE),
    'hammer': dict(
        GUARDS="GutsMan brings his hammer from BN4. Miss a safe row and leave the round while the next wave approaches.",
        START=HOME, NEEDS=('bn4',), STEPS=QUAKE + [('do', 'press A; wait 90'), ('expect', 'quake~hits 1')] + LEAVE),
    'patrol': dict(
        GUARDS="One gust moves all three Catacks. Remove the last one and try a fresh puzzle with Glide.",
        START=HOME, STEPS=PATROL + [
            ('do', 'press UP; press A; wait 20'), ('expect', 'wind~tanks 5 2 3'),
            ('do', 'press DOWN; press DOWN; press A; wait 20; press UP; press A; wait 20; press UP; press A; wait 20'),
            ('expect', 'wind~tanks 6 3 6'), ('do', 'press DOWN; press A; wait 80'), ask(2), pick(1),
            ('expect', 'wind~tanks 3 4 2'),
            ('do', 'press A; wait 20; press UP; press A; wait 18'), ('expect', 'wind~tanks 5 7 0'),
            ('do', 'wait 80'), ask(2), pick(1), ('expect', 'wind~tanks 4 2 3'),
        ] + LEAVE),
    'crew': dict(
        GUARDS="A rock blocks a spray. Rescue the Bot by facing and putting out three separate fires, with no change to the folder.",
        START=HOME, STEPS=CREW + [
            ('do', 'press A; wait 20'), ('expect', 'crew~at 0 1 fire 16520'),
            ('do', 'press UP; press RIGHT; press A; wait 20'), ('expect', 'crew~fire 16512'),
            ('do', 'press RIGHT; press DOWN; press A; wait 20'), ('expect', 'crew~at 2 0 fire 16384'),
            ('do', 'press DOWN; press DOWN; press RIGHT; press A; wait 20'), ('expect', 'crew~fire 0'),
            ('do', 'wait 80'), ask(2), pick(2), FREE, ('same', 'chips folder'),
        ]),
    'order': dict(
        GUARDS="Cover the AsterLand order and pack each chip from memory. Replay, make a mistake and go back to the table.",
        START=HOME, STEPS=SHOP + [
            ('do', 'press A; press RIGHT; press RIGHT; press A; wait 15'), ('expect', 'packgame~cover 1 packed 1 choice 2'),
            ('do', 'press LEFT; press LEFT; press A; wait 15; press RIGHT; press A; wait 15'), ('expect', 'packgame~packed 3'),
            ('do', 'wait 80'), ask(2), pick(1), ('do', 'press A; press RIGHT; press A; wait 80'), ask(2), pick(2),
            FREE, ('same', 'friend4 chips folder'),
        ]),
    'save-a-seat': dict(
        GUARDS="Choose a guest on the second page and CONTINUE from a PET save in the cafe. A reload isn't another homecoming.",
        START=HOME, STEPS=ENTER + [
            ('do', COUNTER), ask(3), pick(2), ask(3), pick(3), ask(3), pick(3), PAGED, FREE,
            ('expect', 'friends~next 5'), ('keep', 'friends table'),
            ('do', 'press START; wait 40; press UP; wait 10; press A; wait 60'),
            ('expect', 'chat=open'), PAGED, FREE,
            ('restart', FLAG + 'CYBERWORLD_STATE_POS=1 --scene title'),
            ('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'),
            ('repeat', 'press A; wait 40', 'scene=emu'), ('until', 'place=NetCafe', 1200),
            ('do', 'wait 120'), FREE, ('same', 'friends table chips folder'),
        ]),
}

# These coordinates are the actual stop and statue of the seed 2 town.
# Every door between the club, the shop and Lan's PC is BN6's own.
WALK = [
    ('do', 'place -62 80 3; wait 10; hold DOWN 24'),
    ('until', "place=Lan's House", 600), FREE,
    ('do', 'place -78 55 1; wait 10; hold DOWN 30'),
    ('until', 'place=Central Town', 600), FREE,
    ('do', 'place 130 102 7; wait 12; press A; wait 60'),
    ('expect', 'friends~walk 1'), PAGED, FREE,
    ('do', 'place 120 -98 7; wait 14; press A; wait 70'), ask(2),
]
SCHOOL = [s for place, hold, at in (
    ('92 -232 7', 40, '02:06'), ('24 16 7', 30, '02:04'), ('280 -40 7', 30, '02:05'), ('-208 -40 7', 30, '02:00'),
) for s in (('do', f'place {place}; wait 10; hold UP+LEFT {hold}'), ('until', f'at={at}', 600), FREE)]
DESK = ('do', 'place -112 44 7; wait 10; press A; wait 60')
BACK = [s for place, at in (
    ('-132 144 3', '02:05'), ('-252 152 3', '02:04'), ('-252 152 3', '02:06'), ('-60 312 3', '01:00'),
) for s in (('do', f'place {place}; wait 10; hold DOWN+RIGHT 30'), ('until', f'at={at}', 600), FREE)]
YAI = [
    ('do', 'place -156 -40 7; wait 10; hold UP+LEFT 62'),
    ('until', 'place=AsterLand', 600), FREE,
    ('do', 'place -42 -8 7; wait 12; press A; wait 60'),
]
TO_TOWN = [('do', 'place -4 96 3; wait 10; hold DOWN+RIGHT 40'), ('until', 'place=Central Town', 600), FREE]
GO_HOME = [
    ('do', 'place -28 216 7; wait 10; hold UP 40'), ('until', "place=Lan's House", 600), FREE,
    ('do', 'place 16 -108 7; wait 10; hold UP+LEFT 40'), ('until', "place=Lan's Room", 600), FREE,
    ('do', 'place -40 -8 7; wait 10; press R; wait 40'), ('until', "place=Lan's HP", 900),
    ('repeat', 'mash A 60', 'held=none', 20),
    ('do', 'wait 60; place 144 48 1; wait 10; ' + TO_CAFE + '; wait 200'),
    ('expect', 'place=NetCafe'), FREE,
]
SAVE = [
    ('do', 'press START; wait 40; press UP; wait 10; press A; wait 60'),
    ('expect', 'chat=open'), PAGED, FREE,
]
RESUME = [
    ('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
]
MANY.update({
    'school-first': dict(
        GUARDS="Meet Mayl, name the bird, see Dex then Yai, call everyone over and reach the cafe in the same visit without the Den.",
        START=FLAG + 'room --dev friends=1', STEPS=WALK + [pick(1), PAGED, FREE] + SCHOOL + [
            DESK, ('expect', 'friends~walk 2 visits 1'), PAGED, FREE,
        ] + BACK + YAI + [('expect', 'friends~visits 3'), PAGED, FREE] + TO_TOWN + [
            ('do', 'place 120 -98 7; wait 14; press A; wait 60'), ask(2), pick(1), PAGED, FREE, ('expect', 'friends~party 1'),
        ] + GO_HOME + [('expect', 'table=0 1 3')]),
    'shop-first': dict(
        GUARDS="Leave the decision open at the bird, come back for AsterLand first and meet the shop group.",
        START=FLAG + 'room --dev friends=1', STEPS=WALK + [
            ('do', 'wait 40; press B; wait 45'), FREE, ('expect', 'friends~walk 1 visits 0'),
            ('do', 'press A; wait 60'), ask(2), pick(2), PAGED, FREE,
        ] + YAI + [('expect', 'friends~walk 3 visits 2'), PAGED, FREE] + TO_TOWN + GO_HOME + [('expect', 'table=0 2 4')]),
    'default-off': dict(
        GUARDS="The fixture switch alone cannot enable friends, deliver Mayl's note or leave the cafe link in the garden.",
        START='CYBERWORLD_FRIENDS=0 ' + HOME[len(FLAG):], STEPS=ARRIVED + [
            ('do', 'wait 60; place 144 48 1; wait 10; ' + TO_CAFE + '; wait 200'),
            ('expect', "place=Lan's HP"), ('expect', 'mail=0 unread 0'),
        ]),
    'preview-off': dict(
        GUARDS="Load the same cafe save without the preview. MegaMan lands at home, Mayl's mail is gone and the pink route still opens.",
        START=HOME, STEPS=ENTER + [('expect', 'mail=1 unread 1')] + SAVE + [
            ('restart', 'CYBERWORLD_FRIENDS=0 CYBERWORLD_STATE_POS=1 --scene title'),
        ] + RESUME + [
            ('until', "place=Lan's HP", 1200), ('do', 'wait 120'), FREE,
            ('expect', 'mail=0 unread 0'), ('expect', 'pos~-254 -14 0 '), ('same', 'chips folder'),
            ('do', 'hold UP+RIGHT 540'), ('expect', 'ways=up'),
        ]),
    'saved-guest': dict(
        GUARDS="The host calls Roll on the next visit. She keeps the seat even through another skipped visit.",
        START=HOME, STEPS=ENTER + [('do', COUNTER), ask(3), pick(2), ask(3), pick(1), PAGED, FREE, ('expect', 'friends~next 1')] + [
            ('restart', HOME),
        ] + ARRIVED + [
            ('expect', 'friends~seat 1 next 0'), ('restart', HOME),
        ] + ARRIVED + [
            ('do', 'wait 60; place 144 48 1; wait 10; ' + TO_CAFE + '; wait 200'),
            ('expect', 'place=NetCafe'), ('expect', 'friends~seat 1 next 0'), ('expect', 'table~0 2 4'),
        ]),
})

MANY['roll-radio'] = dict(
    GUARDS="Even without an album Roll can play the room's song. She remembers the request, and the PET gains no recording.",
    START=FLAG + 'hp --dev friends=2', STEPS=[SHORTCUT, ('expect', 'table=0 -1 -1'), ('keep', 'songs'),
        ('do', GUEST), ask(3), pick(1), ask(2), pick(2), PAGED, FREE, ('expect', 'friend0~habit 2 close 1'),
        ('do', GUEST), ask(3), pick(1), ask(2), pick(1),
        ('expect', 'jukebox~row 1 of 1'), ('do', 'wait 40; press A; wait 80'), ('expect', 'requestsong=20 playing 1'),
        ('do', 'press R; wait 200'), ('expect', "place=Lan's HP"), ('same', 'songs'),
        ('do', 'hold UP+RIGHT 35; wait 200'), ('expect', 'requestsong=20 playing 1'), ('same', 'songs'),
    ])
MANY['club-promise'] = dict(
    GUARDS="Keep a private plan across visits. Dex lets Lan change how to involve the newcomer. GutsMan saves the next seat.",
    START=HOME, STEPS=ENTER + [
        ('do', GUEST), ask(3), pick(1), ask(2), pick(1), PAGED, FREE, ('expect', 'friend1~habit 1 close 1'),
        ('do', GUEST), ask(3), pick(3), ask(3), pick(2), PAGED, FREE, ('expect', 'friends~next 2'),
        ('restart', HOME),
    ] + ARRIVED + [
        SHORTCUT, ('expect', 'friend1~habit 1 close 2'), ('do', GUEST), ask(3), pick(1), ask(2), pick(1), PAGED, FREE,
        ('expect', 'friend1~habit 1 close 3'), ('restart', FLAG + 'room'),
    ] + WALK[:6] + SCHOOL + [
        DESK, ask(2), pick(2), PAGED, FREE, ('expect', 'friends~next 2'), ('restart', HOME),
    ] + ARRIVED + [
        SHORTCUT, ('expect', 'friends~seat 2 next 0'), ('expect', 'friend1~habit 2 close 4'),
    ])
MANY['company'] = dict(
    GUARDS="A real loss opens the walk. After the reunion GutsMan waits for permission, then offers the Lab's copy. L leaves without paying out.",
    START=FLAG + 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev fragile,quiet',
    STEPS=[
        ('until', 'battle=guardian', 4000), ('until', 'scene=title', 8000), ('expect', 'ended=deleted'),
        ('restart', FLAG + 'room'), ('expect', 'friends~walk 0'), ('expect', 'mail=1 unread 1'),
        ('restart', FLAG + 'room --dev friends=3,lab'),
    ] + WALK[:6] + [
        ('do', 'place 120 -98 7; wait 14; press A; wait 60'), ask(2), pick(1), PAGED, FREE, ('expect', 'friends~party 1'),
    ] + GO_HOME + [
        ('keep', 'chips folder hp zenny'), ('do', GUEST), ask(3), pick(3), ask(3), pick(3), ask(2), pick(1),
        ask(2), pick(1), ('until', 'turn=1', 900), ('do', 'wait 60; press L; wait 60'),
        ('repeat', 'press A; wait 40', 'held=none', 30), ('expect', 'place=NetCafe'), ('same', 'chips folder hp zenny'),
    ])
