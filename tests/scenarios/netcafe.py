"""By the Ducks (docs/game/netcafe.md). The optional visit starts in
town. It's safe to play, decline, return through the ring, or CONTINUE
among the same friends without spending a dive or a chip."""

FLAG = 'CYBERWORLD_FRIENDS=1 '
HOME = FLAG + 'CYBERWORLD_STATE_POS=1 --scene home --run-depth 7 --seed 3 --dev friends=3,viruses=1,lab'
FREE = ('until', 'held=none', 600)
PAGED = ('repeat', 'press A; wait 20', 'chat=closed', 40)
HEARD = ('repeat', 'press B; wait 20', 'chat=closed', 60)  # to the end of a chat, and no to whatever it asks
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


# Every game plays a song of its own, the cartridge and the number there.
def song(number):
    return ('expect', f'cafemusic={number}')


def play(at, expect, number):
    return [('do', at), ask(3), pick(2), ask(2), pick(1), ('expect', expect), song(number)]


TAG = [SHORTCUT, ('keep', 'chips folder friend0'), song('room')] + play(GUEST, 'tag~guard', 'bn4-12')
QUAKE = ENTER + play(GUEST, 'quake~ready blow 0 lane 1 safe 0 hits 0', 'bn4-17')
PATROL = ENTER + play(LOUNGE, 'wind~lane 1 tanks 2 3 4', 'bn6-07')
CREW = ENTER + play(READING, 'crew~at 0 1 fire 16520', 'bn6-10')
TICKET = ('repeat', 'press A; wait 40', 'brew~step 0 cup ----', 12)
SHIFT = ENTER + [('do', COUNTER), ask(3), pick(3), ask(2), pick(1), TICKET, song('bn4-03')]
WASH = ENTER + [
    ('keep', 'table zenny friends'),
    ('do', 'hold UP+RIGHT 200; wait 6; hold UP+LEFT 56; wait 12'), ('expect', 'bay=To Washroom'),
    ('do', 'press A; wait 210'), ('expect', 'place=Washroom'), FREE,
]
TAB_MENU = [('do', LOUNGE), ask(3), pick(2), ask(3)]
WITH_TAB = ARRIVED + [('restart', HOME)] + ARRIVED + [
    SHORTCUT, ('expect', 'table=3 2 4'), ('keep', 'friend4 chips folder'),
] + TAB_MENU
RUSH = [pick(1), ('expect', 'packgame~cover 0 packed 0'), song('bn4-04')]
CONVERT = [pick(2), ask(2)]
SHOP = WITH_TAB + RUSH
ARCADE = WITH_TAB + CONVERT + [pick(1), ('expect', 'convert~ready at 2 1 hp 30 score 0 best 0 smash 0 chain 0'), song('bn5-25')]
PAIR = ('do', 'press A; press RIGHT; press RIGHT; press A; wait 20')
BROWSE = ENTER + [
    ('do', 'hold UP+RIGHT 248; wait 6; hold UP+LEFT 32; wait 12'),
    ('expect', 'bay=Cafe Guide'), ('keep', 'table friends'),
]
OPEN_BOOKS = [('do', 'press A; wait 96'), ('expect', 'choice=1/3')]
BACK_SHELF = [('do', 'wait 60; press B; wait 96'), ('expect', 'choice=1/3'), ('do', 'press B; wait 96'), FREE]

LEAVE = [('do', 'press B; wait 36'), ('expect', 'chat=closed'), FREE, song('room'), ('same', 'chips folder')]
# The song's next bar line is 67 frames away. A bar is 103, the step half way through it.
DODGE = ('do', 'hold A 1; wait 117; hold LEFT 1; wait 102; hold RIGHT 1; wait 102; '
              'hold RIGHT 1; wait 102; hold LEFT 1; wait 102; hold LEFT 1; wait 30')

MANY = {
    'books': dict(
        GUARDS="Walk all four shelves, read the receipt and Mirror Book and return to the title selected, then close both menus.",
        START=HOME, STEPS=BROWSE + OPEN_BOOKS + OPEN_BOOKS + [
            pick(3), ('expect', 'chat=open'), ('repeat', 'press A; wait 96', 'choice=3/3', 10),
        ] + BACK_SHELF + [
            ('do', 'hold DOWN+RIGHT 32; wait 6'), ('expect', 'bay=Class 6-1'),
        ] + OPEN_BOOKS + [
            ('do', 'press B; wait 40; hold DOWN+RIGHT 24; wait 6'), ('expect', 'bay=Joke Books'),
        ] + OPEN_BOOKS + [
            ('do', 'press B; wait 40; hold DOWN+RIGHT 24; wait 6'), ('expect', 'bay=Odd Books'),
        ] + OPEN_BOOKS + OPEN_BOOKS + [
            pick(1), ('expect', 'chat=open'), ('repeat', 'press A; wait 96', 'choice=1/3', 10),
        ] + BACK_SHELF + [('same', 'friends table chips folder')]),
    'arcade': dict(
        GUARDS="Tab also brought an arcade game. Chain four hits, knock out a 30 HP virus, overflow and replay with the best score intact.",
        START=HOME, STEPS=ARCADE + [
            PAIR, ('expect', 'convert~chain 1'), ('do', 'wait 206'), ('expect', 'convert~smash 0 chain 4'),
            ('do', 'wait 145'), ('expect', 'convert~hp 50 score 196 best 196 smash 1'),
            ('until', 'convert~over', 50000), ('do', 'wait 48; press A; wait 45'), ask(2), pick(1),
            ('expect', 'convert~ready at 2 1 hp 30 score 0'), ('same', 'friend4 chips folder'),
        ] + LEAVE),
    'last-smash': dict(
        GUARDS="Overflow while the fourth virus is disappearing. The final pair cannot knock it out again.",
        # Start on BN6 frame 2928. The next clear and overflow fall within the knockout's 32 frames.
        START=HOME, STEPS=WITH_TAB + CONVERT + [
            ('do', 'wait 458'), pick(1), PAIR, ('do', 'wait 9880'),
            ('expect', 'convert~hp 0 score 1131 best 1131 smash 4'),
            ('do', 'wait 21'), ('expect', 'convert~over'), ('expect', 'convert~smash 4'),
            ('same', 'friend4 chips folder'),
        ] + LEAVE),
    'wash': dict(
        GUARDS="Walk to the WC and use both scanners. Nothing but cache gets flushed. The return mat leads to the same table.",
        START=HOME, STEPS=WASH + [
            ('do', 'hold UP+LEFT 30; wait 6; hold DOWN+LEFT 32; wait 6; press A; wait 60'),
            ('expect', 'bay=Cache Flush'), ('expect', 'chat=open'), PAGED, FREE,
            ('do', 'wait 30; hold UP+RIGHT 64; wait 6; press A; wait 60'),
            ('expect', 'bay=Hand Dryer'), ('expect', 'chat=open'), PAGED, FREE, ('expect', 'emblems=[Both hands]'),
            ('do', 'wait 30; hold DOWN+LEFT 32; wait 6; hold DOWN+RIGHT 76; wait 200'),
            ('expect', 'place=NetCafe'), FREE, ('same', 'friends table chips folder zenny'),
            ('do', 'press R; wait 200'), ('expect', "place=Lan's HP"),
        ]),
    'break': dict(
        GUARDS="Mr.Prog still serves a drink and knows the regulars even when MegaMan can run the counter.",
        START=HOME, STEPS=ENTER + [
            ('do', COUNTER), ask(3), pick(1), ask(2), pick(1), ('expect', 'chat=open'), PAGED, FREE,
            ('do', COUNTER), ask(3), pick(1), ask(2), pick(2), ('expect', 'chat=open'), PAGED, FREE,
            ('same', 'chips folder'),
        ]),
    'shift-leave': dict(
        GUARDS="Walking away from an unfinished drink keeps GutsMan's first order. Holding A through the introduction never pours.",
        START=HOME, STEPS=SHIFT + [
            ('do', 'press A; wait 26; press B; wait 40'), FREE,
            ('do', COUNTER), ask(3), pick(3), ask(2), pick(1),
            ('do', 'wait 60; press A; wait 90; hold A 100'), ('expect', 'brew~step 0 cup ---- want 0000'), ('expect', 'brew~customer 1 refill 0'),
        ] + LEAVE),
    'shift': dict(
        GUARDS="GutsMan ordered black. Correct just the base, let him take his first sip, then leave the next ticket without spending anything.",
        START=HOME, STEPS=SHIFT + [
            ('expect', 'brew~step 0 cup ---- want 0000'), ('keep', 'hp zenny table friend1'),
            ('do', 'press RIGHT; press A; wait 26; press A; wait 26; press A; wait 26; press A; wait 26; press A; wait 22'),
            ('expect', 'brew~step 0 cup 1000 want 0000 choice 1 fix 1'),
            ('do', 'press LEFT; press A; wait 26'), ('expect', 'brew~step 4 cup 0000'),
            ('do', 'press A; wait 100'), ('expect', 'chat=open'), ask(2), pick(1), TICKET,
            ('expect', 'emblems=[On the house]'), ('do', 'press B; wait 40'), FREE, ('same', 'hp zenny table friend1 chips folder'),
        ]),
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
        GUARDS="Dodge all five on the beat to GutsMan's own song, hear the Fanfare, replay with the opposite opener and leave freely.",
        START=HOME, NEEDS=('bn4',), STEPS=QUAKE + [
            ('keep', 'friend1 hp zenny'), DODGE, ('expect', 'quake~crash blow 4 lane 0 safe 0 hits 0 dodge'),
            ('do', 'wait 40'), ('expect', 'quake~over'), song('bn4-1e'),
            ask(2), song('room'), pick(1), ('expect', 'quake~ready blow 0 lane 1 safe 2 hits 0'), song('bn4-17'),
            ('same', 'friend1 hp zenny'),
        ] + LEAVE),
    'hammer': dict(
        GUARDS="Moving before the start, holding a direction through the count and drumming ahead of the beat cannot dodge.",
        START=HOME, NEEDS=('bn4',), STEPS=QUAKE + [
            ('do', 'press LEFT'), ('expect', 'quake~ready blow 0 lane 1'),
            ('do', 'hold LEFT+A 132'), ('expect', 'quake~crash blow 0 lane 1 safe 0 hits 1 late'),
            ('do', 'wait 58; hold LEFT 1; wait 9; hold LEFT 1'), ('expect', 'quake~blow 1 lane 1 safe 0 hits 2 early'),
            ('do', 'wait 16; hold LEFT 1'), ('expect', 'quake~step blow 1 lane 1 safe 0 hits 2 early'),
        ] + LEAVE),
    'quake-window': dict(
        GUARDS="Nine frames either side of the beat count. A wrong direction, two directions or a late step miss. A miss still leaves a one-step escape.",
        START=HOME, NEEDS=('bn4',), STEPS=QUAKE + [
            ('do', 'hold A 1; wait 110; hold LEFT 1'), ('expect', 'quake~step blow 0 lane 0 safe 0 hits 0 dodge time 43'),
            ('do', 'wait 119; hold RIGHT 1'), ('expect', 'quake~step blow 1 lane 1 safe 1 hits 0 dodge time 60'),
            ('do', 'wait 92; hold LEFT 1'), ('expect', 'quake~step blow 2 lane 1 safe 2 hits 1 wrong'),
            ('do', 'wait 102; hold LEFT+RIGHT 1'), ('expect', 'quake~step blow 3 lane 1 safe 2 hits 2 wrong'),
            ('do', 'wait 113; hold LEFT 1'), ('expect', 'quake~crash blow 4 lane 1 safe 0 hits 3 late'),
        ] + LEAVE),
    'patrol': dict(
        GUARDS="One gust moves all three Catacks. Remove the last one and try a fresh puzzle with Glide. Two wins are one friend's in the Navi Log.",
        START=HOME, STEPS=PATROL + [
            ('do', 'press UP; press A; wait 20'), ('expect', 'wind~tanks 5 2 3'),
            ('do', 'press DOWN; press DOWN; press A; wait 20; press UP; press A; wait 20; press UP; press A; wait 20'),
            ('expect', 'wind~tanks 6 3 6'), ('do', 'press DOWN; press A; wait 80'), ask(2), pick(1),
            ('expect', 'wind~tanks 3 4 2'),
            ('do', 'press A; wait 20; press UP; press A; wait 18'), ('expect', 'wind~tanks 5 7 0'),
            ('do', 'wait 80'), ask(2), pick(1), ('expect', 'wind~tanks 4 2 3'),
        ] + LEAVE + [
            ('do', 'press START; wait 40; press RIGHT; wait 12; press A; wait 30; press L; wait 8; press L; wait 8; press LEFT; wait 8'),
            ('expect', 'award=Game night'), ('expect', 'progress=1/5'),
        ]),
    'options': dict(
        GUARDS="Open Options from the touch menu in the middle of a game. The press that closes them doesn't walk away from it.",
        START=HOME + ' --touch --size 960x540 --dpi 160 --taps 3000:770,122;3040:480,310', STEPS=PATROL + [
            ('do', 'press UP; press A; wait 30'), ('expect', 'wind~lane 0 tanks 5 2 3'),
            ('until', 'screen=options-display', 1500), ('do', 'wait 30; press B; wait 40'),
            ('expect', 'screen=game'), ('expect', 'wind~lane 0 tanks 5 2 3'), song('bn6-07'),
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
        GUARDS="Pack Tab's order from memory. Mick's Navi is next. A mistake returns the chip and leaves the folder alone.",
        START=HOME, STEPS=SHOP + [
            ('do', 'press RIGHT; wait 20'), ('expect', 'packgame~cover 0 packed 0 choice 0 customer 4'),
            ('do', 'press A; press RIGHT; press RIGHT; press A; wait 15'), ('expect', 'packgame~cover 1 packed 1 choice 2'),
            ('do', 'press LEFT; press LEFT; press A; wait 15; press RIGHT; press A; wait 15'), ('expect', 'packgame~packed 3'),
            ('do', 'wait 80'), ask(2), pick(1), ('expect', 'packgame~customer 3'),
            ('do', 'press A; press RIGHT; press A; wait 80'), ask(2), pick(2),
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
    'wash-save': dict(
        GUARDS="Rebuild the washroom on CONTINUE. The same save leads home when the preview is off.",
        START=HOME, STEPS=WASH + SAVE + [
            ('restart', FLAG + 'CYBERWORLD_STATE_POS=1 --scene title'),
        ] + RESUME + [
            ('until', 'place=Washroom', 1200), ('do', 'wait 120'), FREE, ('same', 'friends table chips folder zenny'),
            ('do', 'press R; wait 200'), ('expect', 'place=NetCafe'), FREE, ('same', 'table'),
            ('restart', 'CYBERWORLD_FRIENDS=0 CYBERWORLD_STATE_POS=1 --scene title'),
        ] + RESUME + [
            ('until', "place=Lan's HP", 1200), ('do', 'wait 120'), FREE,
            ('expect', 'mail=0 unread 0'), ('same', 'chips folder zenny'),
        ]),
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

REQUEST = [
    ('keep', 'songs'),
    ('do', GUEST), ask(3), pick(1), ask(2), pick(2), PAGED, FREE, ('expect', 'friend0~habit 2 close 1'),
    ('do', GUEST), ask(3), pick(1), ask(2), pick(1),
    ('expect', 'jukebox~row 1 of 1'), ('do', 'wait 40; press A; wait 80'), ('expect', 'requestsong=20 playing 1'),
]
MANY['roll-radio'] = dict(
    GUARDS="Even without an album Roll can play the room's song. She remembers the request, and the PET gains no recording.",
    START=FLAG + 'hp --dev friends=2', STEPS=[SHORTCUT, ('expect', 'table=0 -1 -1')] + REQUEST + [
        ('do', 'press R; wait 200'), ('expect', "place=Lan's HP"), ('same', 'songs'),
        ('do', 'hold UP+RIGHT 35; wait 200'), ('expect', 'requestsong=20 playing 1'), ('same', 'songs'),
    ])
# After school, Roll and GutsMan sit at the same table.
RINGSIDE = play(READING, 'quake~ready blow 0', 'bn4-17') + [('expect', 'requestsong=20 playing 0')]
MANY['quake-radio'] = dict(
    GUARDS="Roll leaves the stage to GutsMan's song. Her request comes back after walking away or finishing the bout.",
    START=MANY['school-first']['START'], NEEDS=('bn4',), STEPS=MANY['school-first']['STEPS'] + REQUEST + RINGSIDE + [
        ('do', 'hold A 1; wait 90'), ('expect', 'quake~guts blow 0'), ('do', 'press B; wait 60'), FREE,
        ('expect', 'requestsong=20 playing 1'), song('request'), ('same', 'songs'),
    ] + RINGSIDE + [
        ('do', 'press A; wait 680'), ask(2), pick(2), FREE, ('expect', 'requestsong=20 playing 1'), song('request'), ('same', 'songs'),
    ])
CLUB_INVITE = ENTER + [
        ('do', GUEST), ask(3), pick(1), ask(2), pick(1), PAGED, FREE, ('expect', 'friend1~habit 1 close 1'),
        ('do', GUEST), ask(3), pick(3), ask(3), pick(2), PAGED, FREE, ('expect', 'friends~next 2'),
        ('restart', HOME),
    ] + ARRIVED + [
        SHORTCUT, ('expect', 'friend1~habit 1 close 2'), ('do', GUEST), ask(3), pick(1), ask(2), pick(1), PAGED, FREE,
        ('expect', 'friend1~habit 1 close 3'), ('expect', 'mail=2 unread 2'),
    ]
MANY['club-promise'] = dict(
    GUARDS="Read Dex's invitation. Lan can change his mind at school. GutsMan remembers the chair even after the next change of plans.",
    START=HOME, STEPS=CLUB_INVITE + [
        ('do', 'press START; wait 40; ' + 'press DOWN; ' * 7 + 'press A; wait 60'), ('expect', 'doing=menu'),
        ('repeat', 'press A; wait 40', 'mail=2 unread 1', 18),
        ('repeat', 'press B; wait 40', 'held=none', 20), FREE,
        ('do', GUEST), ask(3), pick(1), PAGED, FREE, ('expect', 'mail=2 unread 1'), ('expect', 'club=3'),
        ('restart', FLAG + 'room'),
    ] + WALK[:6] + SCHOOL + [
        DESK, ask(2), pick(2), PAGED, FREE, ('expect', 'friends~next 2'), ('restart', HOME),
    ] + ARRIVED + [
        SHORTCUT, ('expect', 'friends~seat 2 next 0'), ('expect', 'friend1~habit 2 close 4'),
        ('expect', 'club=2'), ('do', GUEST), ask(3), pick(3), ask(3), pick(1), ask(2), pick(1), PAGED, FREE,
        ('expect', 'friend1~habit 1 close 4'), ('expect', 'club=2'),
    ])
MANY['club-letter'] = dict(
    GUARDS="Dex waits even if Lan leaves the letter unread. The answer is at the desks. A save without the flag restores neither preview letter.",
    START=HOME, STEPS=CLUB_INVITE + SAVE + [
        ('restart', 'CYBERWORLD_FRIENDS=0 CYBERWORLD_STATE_POS=1 --scene title'),
    ] + RESUME + [
        ('until', "place=Lan's HP", 1200), ('do', 'wait 120'), FREE, ('expect', 'mail=0 unread 0'),
        ('restart', FLAG + 'room'),
    ] + WALK[:6] + SCHOOL + [
        DESK, ask(2), pick(1), PAGED, FREE, ('restart', HOME),
    ] + ARRIVED + [
        SHORTCUT, ('expect', 'friend1~habit 1 close 4'), ('expect', 'club=1'),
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

# Dad calls after Lan answers Dex in person. The second fixture enters
# directly at the drill so either flank and a loss can be played alone.
DIVE = FLAG + 'CYBERWORLD_STATE_POS=1 --scene emu --seed 2 --run-depth 1 --dev quiet,onehit'
DRILL = DIVE + ',friends=4'
# (B closes whatever the arrival has to say. A would talk to whoever stands there.)
MEET = [('do', 'wait 190; mash B 400; wait 60'), ('repeat', 'mash B 65; wait 40', 'held=none', 30), FREE]
GEAR = 'hp zenny bugfrags folder chips battles viruses'
HELLO = ('do', 'by patrol; wait 22; press A; wait 80')
TEAM = [('expect', 'patrol~waiting'), ('keep', GEAR), HELLO, ('repeat', 'press A; wait 75', 'choice=1/3', 25)]
START_DRILL = [('do', 'wait 60; press A; wait 20'), ('expect', 'patrol~linking'),
               ('do', 'wait 235'), ('until', 'turn=1', 600)]
SWING = [('do', 'press START; wait 10; press A; wait 174'), ('expect', 'enemyhp=2')]
RESULT = ('repeat', 'press A; wait 40', 'patrol~count', 25)
MANY['club-promise']['STEPS'] += [('restart', DIVE)] + MEET + [('expect', 'patrol~waiting')]
MANY['club-letter']['STEPS'] += [('expect', 'mail=3 unread 2')]
MANY['rescue-mail'] = dict(
    GUARDS="Dad sends the assignment once. Reading it leaves Mayl's invitation alone and survives a restart.",
    START=FLAG + 'hp --dev friends=4',
    STEPS=[('do', 'wait 140'), ('expect', 'mail=3 unread 2'),
           ('do', 'press START; wait 45; ' + 'press DOWN; ' * 7 + 'press A; wait 90'),
           ('repeat', 'press A; wait 80', 'mail=3 unread 1', 12),
           ('repeat', 'press B; wait 40', 'held=none', 20), FREE,
           ('restart', FLAG + 'hp'), ('do', 'wait 160'), ('expect', 'mail=3 unread 1')])
MANY['rescue-front'] = dict(
    GUARDS="GutsMan takes the Gunner. He waits for MegaMan on the guardian floor and finds somebody cornered on layer 7.",
    START=DRILL, NEEDS=('bn4',), STEPS=MEET + TEAM + START_DRILL + [
        ('expect', 'enemypanels=52+12+62'), ('expect', 'enemyhp=3'),
    ] + SWING + [
        ('expect', 'hammer~hit target 133'), ('expect', 'patrolface=right'),
        ('do', 'mash B 208; wait 45'), RESULT, ('expect', 'patrol~side 0 club 4'), PAGED, FREE, ('same', GEAR),
        ('expect', 'emblems~[Back to back]'),
        ('restart', DIVE.replace('depth 1', 'depth 3')),
    ] + MEET + [
        ('expect', 'patrol~bend'), HELLO, ('expect', 'patrol~together'), ('expect', 'patrol~club 6'),
        PAGED, FREE, ('do', 'hold UP+LEFT 23; wait 20'), FREE,
        ('restart', DIVE.replace('depth 1', 'depth 7')),
    ] + MEET + [('until', 'patrol~trapped', 600), ('expect', 'passenger=0'), ('expect', 'brought=0')])
MANY['rescue-rear'] = dict(
    GUARDS="The mirrored field starts with MegaMan facing the two Gunners. GutsMan clears only the Mettaur.",
    START=DRILL, NEEDS=('bn4',), STEPS=MEET + TEAM + [('do', 'press DOWN; wait 30')] + START_DRILL + [
        ('expect', 'enemypanels=21+62+13'), ('expect', 'enemyhp=3'),
    ] + SWING + [
        ('expect', 'hammer~hit target 1 tick'), ('expect', 'patrolface=left'),
        ('do', 'wait 25; press UP; wait 10; mash B 80; press DOWN; wait 12; press DOWN; wait 10; mash B 90'),
        RESULT, ('expect', 'patrol~side 1 club 5'), PAGED, FREE, ('same', GEAR),
    ])
MANY['rescue-practice'] = dict(
    GUARDS="Pass on the exercise, try it and lose. The club stays for a retry without charging the run.",
    START=DRILL.replace('onehit', 'fragile'), NEEDS=('bn4',), STEPS=MEET + TEAM + [
        ('do', 'wait 60; press B; wait 60'), FREE, ('expect', 'patrol~waiting'), ('same', GEAR),
        HELLO, ask(3),
    ] + START_DRILL + [
        ('do', 'press START; wait 10; press A; wait 60'), ('until', 'patrol~count', 3000),
        ('expect', 'patrol~club 0'), PAGED, FREE, ('expect', 'patrol~waiting'), ('same', GEAR),
    ])

MANY['rescue-gauge'] = dict(
    GUARDS="L and R turn MegaMan between two flanks, so a full gauge opens the Custom screen by itself.",
    START=DRILL, NEEDS=('bn4',), STEPS=MEET + TEAM + START_DRILL + SWING + [
        ('until', 'turn=2', 1500), ('expect', 'enemyhp=2'),
    ])

# The real thing on the first floors of the third and the sixth act: the
# run's own HP and a chip. Every new dive finds somebody else to help.
def rescue(seed, depth, dev='onehit,hp=900/900'):
    return f'{FLAG}CYBERWORLD_STATE_POS=1 --scene emu --seed {seed} --run-depth {depth} --dev quiet,{dev}'


FOUND = MEET + [('until', 'patrol~trapped', 600)]
ALARM = [('do', 'by patrol; wait 40; press A; wait 90'), ('repeat', 'press A; wait 75', 'choice=1/3', 14)]
AIM = 'press UP; wait 12; mash B 50; press DOWN; wait 12; mash B 50; press DOWN; wait 12; mash B 50; press UP; wait 12'


def fight(side):
    return [pick(side), ('until', 'battle=rescue', 600), ('expect', f'patrol~side {side - 1}'), ('until', 'phase=custom', 900), ('do', 'wait 60')]


def win(side):
    return fight(side) + [
        ('do', 'press START; wait 10; press A; wait 110'), ('repeat', AIM, 'phase=results', 6),
        ('repeat', 'press A; wait 45', 'patrol~freed', 25), ('repeat', 'press A; wait 60', 'pick~friend', 25),
        ('do', 'wait 60'), ('keep', 'chips'),
    ]


TAKEN = [('do', 'press A; wait 60'), ('repeat', 'press A; wait 60', 'patrol~gone', 25), FREE, ('moved', 'chips', 1)]
CONTINUE = [('restart', FLAG + 'CYBERWORLD_STATE_POS=1 --scene title --dev quiet')] + RESUME
MANY['rescue-win'] = dict(
    GUARDS="Quit on the card, CONTINUE and take GutsMan's punch once. The next dive finds another Navi, and he offers himself as well.",
    START=rescue(4, 7) + ',friends=6', NEEDS=('bn4',), STEPS=FOUND + [
        ('expect', 'brought=0'), ('expect', 'gifts=669G'),
    ] + ALARM + win(1) + CONTINUE + [
        ('until', 'patrol~freed', 1200), ('repeat', 'press A; wait 60', 'pick~friend', 25), ('do', 'wait 60'), ('same', 'chips'),
    ] + TAKEN + [('expect', 'brought=1'), ('expect', 'emblems~[Nobody left behind]'), ('keep', 'chips folder')] + SAVE + CONTINUE + [
        ('until', 'patrol~gone', 1200), ('do', 'wait 200'), FREE, ('expect', 'patrol~gone'), ('same', 'chips folder'),
        ('restart', rescue(4, 16)),
    ] + FOUND + [('expect', 'passenger=1'), ('expect', 'lasttrip=1')] + ALARM + win(2) + [
        ('expect', 'gifts=670M 536G'), ('do', 'press DOWN; wait 40'),
    ] + TAKEN + [('expect', 'brought=2')])

MANY['rescue-ran'] = dict(
    GUARDS="Running away leaves the viruses where they are. GutsMan calls MegaMan back in, and not now is fine, too.",
    START=rescue(4, 7) + ',friends=6', NEEDS=('bn4',), STEPS=FOUND + [('keep', 'flanks chips hp')] + ALARM + fight(1) + [
        ('do', 'press L; wait 60'), ('repeat', 'press A; wait 60', 'patrol~trapped', 12), FREE, ('same', 'flanks chips hp'),
        ('do', 'wait 60; press A; wait 90'), ('repeat', 'press A; wait 75', 'choice=1/3', 14),
        ('do', 'wait 60; press B; wait 60'), FREE, ('expect', 'patrol~trapped'), ('expect', 'brought=0'),
    ])
MANY['rescue-lost'] = dict(
    GUARDS="Deleted beside GutsMan. On the next dive the last run calls first. Then he comes out, glad to see MegaMan.",
    START=rescue(2, 7, 'hp=20/100') + ',friends=6', NEEDS=('bn4',), STEPS=FOUND + [('expect', 'passenger=0')] + ALARM + fight(1) + [
        ('repeat', 'press START; wait 10; press A; wait 240', 'scene=title', 30), ('expect', 'ended=deleted'),
        ('restart', rescue(5, 7)), ('repeat', 'press A; wait 60', 'choice~/2', 30), ('expect', 'patrol~arriving'),
        ('repeat', 'press RIGHT; wait 12', 'choice=2/2', 4), ('do', 'press A; wait 60'), ('repeat', 'press A; wait 60', 'chat=closed', 12),
        ('until', 'patrol~trapped', 900), ('expect', 'lasttrip=2'), ('expect', 'passenger=1'),
    ] + ALARM)
MANY['rescue-past'] = dict(
    GUARDS="Walk by without a word. GutsMan remembers it on the next dive.",
    START=rescue(2, 7) + ',friends=6', NEEDS=('bn4',), STEPS=FOUND + [
        ('expect', 'lasttrip=0'), ('expect', 'passenger=0'), ('do', 'by exit; wait 60'), ('repeat', 'press A; wait 18', 'layer~8', 60),
        ('restart', rescue(5, 7)),
    ] + FOUND + [('expect', 'lasttrip=3'), ('expect', 'passenger=1')] + ALARM)
MANY['rescue-bare'] = dict(
    GUARDS="A test set without BN4 has no chip of his to give. He only brings somebody by.",
    START=rescue(2, 7) + ',friends=6', STEPS=MEET + [
        ('until', 'patrol~escort', 600), ('keep', GEAR), HELLO, ('expect', 'patrol~leaving'), PAGED, FREE, ('do', 'wait 96'), ('same', GEAR),
    ])

MANY['rescue-off'] = dict(
    GUARDS="A checkpoint with all three letters restores an ordinary inbox with the friendship preview disabled.",
    START=HOME.replace('friends=3', 'friends=4'), STEPS=ARRIVED + [
        ('expect', 'mail=3 unread 2'), ('keep', 'chips folder'),
    ] + SAVE + [
        ('restart', 'CYBERWORLD_FRIENDS=0 CYBERWORLD_STATE_POS=1 --scene title'),
    ] + RESUME + [
        ('until', "place=Lan's HP", 1200), ('do', 'wait 120'), FREE,
        ('expect', 'mail=0 unread 0'), ('same', 'chips folder'),
    ])

MANY['rescue-leave'] = dict(
    GUARDS="Leaving from the first Custom screen cancels the hammer and leaves the exercise open.",
    START=DRILL, NEEDS=('bn4',), STEPS=MEET + TEAM + START_DRILL + [
        ('do', 'wait 60; press L; wait 60'), RESULT, ('expect', 'hammer~ready target 133 tick 0'),
        PAGED, FREE, ('expect', 'patrol~waiting'), ('same', GEAR),
    ])

# The first trip mixes replies. The next one must not overwrite
# either earlier job or make a visit to the cafe a requirement.
JOBS = DIVE + ',friends=5'
CAFE = FLAG + 'CYBERWORLD_STATE_POS=1 hp --dev friends=5'


def shifts(reply):
    steps = []
    memories = {}
    for who, name, depth in [(0, 'Roll', 1), (2, 'Glide', 4), (3, "Mick's Navi", 1), (4, "Tab's Navi", 4)]:
        if steps:
            steps += [('restart', DIVE.replace('depth 1', f'depth {depth}'))]
        steps += MEET + [
            ('expect', f'duty={name} project 0'), ('keep', GEAR), HELLO, ask(2),
            pick(reply), PAGED, FREE, ('same', GEAR),
            ('restart', DIVE.replace('depth 1', f'depth {depth + 9}')),
        ] + MEET + [
            ('expect', f'duty={name} project {2 + reply}'), ('keep', GEAR), HELLO,
            ('expect', 'patrol~conversation'), HEARD, FREE, ('same', GEAR),
        ]
        memories[who] = 4 + reply
        reply = 3 - reply
    steps += [('restart', CAFE), SHORTCUT, ('expect', 'table=1 3 2')]
    for who, stage in memories.items():
        steps.append(('expect', f'friend{who}~close 4 project {stage}'))
    for who, seat in [(3, READING), (2, LOUNGE), (4, LOUNGE), (0, LOUNGE)]:
        if who in (4, 0):
            steps += [('restart', CAFE), SHORTCUT]
        steps += [('do', seat), ask(3), ('do', 'press B; wait 45'), FREE,
                  ('expect', f'friend{who}~project {memories[who] + 2}')]
    return steps + [('restart', DIVE.replace('depth 1', 'depth 10'))] + MEET + [
        ('expect', f'duty=Roll project {memories[0] + 2}'), HELLO, HEARD, FREE,
    ]


for choice in (1, 2):
    MANY[f'duty-{choice}'] = dict(
        GUARDS="Each pair remembers its own reply at depth, across restarts and at its table. The two later shifts get their turn.",
        START=JOBS, NEEDS=('bn4', 'bn5'), STEPS=shifts(choice))

MANY['duty-decline'] = dict(
    GUARDS="Walk past Roll, come back, cancel on the question and talk again. Neither attempt spends the choice.",
    START=JOBS, STEPS=MEET + [('expect', 'duty=Roll project 0'), ('restart', JOBS)] + MEET + [
        ('keep', GEAR), HELLO, ask(2), ('do', 'wait 60; press B; wait 75'), FREE,
        ('expect', 'patrol~duty'), ('expect', 'duty=Roll project 0'), ('same', GEAR),
        ('do', 'press A; wait 80'), ask(2), pick(2), PAGED, FREE,
        ('restart', DIVE.replace('depth 1', 'depth 10')),
    ] + MEET + [('expect', 'duty=Roll project 4')])

# Play the actual confidence, then meet the operator. Nobody with
# the same schoolroom or shop gets the call on their friend's behalf.
def call(who, first, second, town, depth, name):
    retry = []
    if who == 0:
        retry = [('expect', 'chat=open'), ('expect', 'friends~next 0'), ('restart', FLAG + 'room')] + WALK[:6] + town
    return dict(
        GUARDS=f"Lan follows up in person. Dad calls the right pair and {name} has a job on the next dive.",
        START=ROLL if who == 0 else FLAG + 'hp --dev friends=3',
        STEPS=([('restart', FLAG + 'hp')] if who == 4 else []) + [
            SHORTCUT, ('do', first), ask(3), pick(1), ask(2), pick(1), PAGED, FREE, ('expect', f'friend{who}~close 1'),
            ('restart', FLAG + 'hp'), SHORTCUT, ('do', second), ask(3), pick(1), ask(2), pick(1), PAGED, FREE,
            ('expect', f'friend{who}~close 3'), ('restart', FLAG + 'room'),
        ] + WALK[:6] + town + retry + [
            ('expect', 'chat=open'), PAGED, FREE, ('expect', f'friends~next {who + 1}'),
            ('restart', DIVE.replace('depth 1', f'depth {depth}')),
        ] + MEET + [('expect', f'duty={name} project 2')])


MANY['call-roll'] = call(0, GUEST, GUEST, [WALK[6]], 1, 'Roll')
MANY['call-glide'] = call(2, LOUNGE, READING, YAI, 4, 'Glide')
MANY['call-mick'] = call(3, READING, GUEST, SCHOOL + [DESK], 1, "Mick's Navi")
MANY['call-tab'] = call(4, LOUNGE, READING, YAI, 4, "Tab's Navi")


MANY['duty-rotate'] = dict(
    GUARDS="Roll can wait without blocking Mick. Another dive can start his lesson while her answer is still pending.",
    START=JOBS, STEPS=MEET + [
        ('expect', 'duty=Roll project 0'), HELLO, ask(2), pick(1), PAGED, FREE,
        ('restart', DIVE.replace('seed 2', 'seed 3')),
    ] + MEET + [
        ('expect', "duty=Mick's Navi project 0"), HELLO, ask(2), pick(2), PAGED, FREE,
        ('restart', DIVE.replace('depth 1', 'depth 10')),
    ] + MEET + [('expect', 'duty=Roll project 3'), HELLO, HEARD, FREE,
                ('restart', DIVE.replace('depth 1', 'depth 10').replace('seed 2', 'seed 3'))] + MEET + [
        ('expect', "duty=Mick's Navi project 4"), HELLO, HEARD, FREE, ('restart', CAFE), SHORTCUT,
        ('do', READING), ('expect', 'chat=open'), ('restart', CAFE), SHORTCUT,
        ('expect', 'friend3~project 6'), ('do', GUEST), ask(3), ('do', 'press B; wait 45'), FREE,
        ('expect', 'friend3~project 8'),
    ])
