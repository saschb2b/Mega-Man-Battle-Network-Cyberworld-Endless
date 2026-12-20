"""The chip archive (docs/game/meta/archive.md, issues #918 and #1015).
A Guardian return or Send all files one spare per missing code after
reserving the partner's next meal. The player can still pick one chip.
Enough kinds open the first layer's gift pack."""

HOME = '--scene home --run-depth 7 --seed 3'
FREE = ('until', 'held=none', 600)
ARRIVED = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]
# (a Cannon B in the folder's first slot over its Cannon A, and one more in
# the pack: Cannon A and Cannon B both spares; the Prog's list looked at
# again within 120 frames)
SPARES = [('do', 'chip 1 B 1; wait 150'), ('expect', 'archive=prog kinds 0 pack 0 offers 2 1A 1B')]
OPEN = [('do', 'place -144 84 3; wait 20; press A; wait 65'), ('expect', 'screen=archive')]
READ = [('do', 'press B; wait 30'), FREE]
YES = 'press RIGHT; wait 5; press A; wait 10'


def send(left):
    return OPEN + [
        ('expect', 'terminal~ready'), ('do', 'press A; wait 8'), ('expect', 'terminal~confirm 1 yes 0'),
        ('do', YES), ('expect', f'chips={left}'), ('expect', 'terminal~notice 1'),
    ] + READ


# (the first layer's gift talk paged to its pick screen, as layer_first.py's)
GIFT = [('until', 'talk=director', 600), ('repeat', 'press A; wait 20', 'pickat=1/3', 40), ('expect', 'screen=reward-pick')]


MANY = {
    'sends-a-spare': dict(
        GUARDS="A spare Cannon A sent: one copy fewer in the Pack, the folder as it was, the list down to Cannon B; then Cannon B too, and none left.",
        START=HOME,
        STEPS=ARRIVED + SPARES + [('keep', 'folder')] + send(31) + [
            ('expect', 'archive=prog kinds 0 pack 0 offers 1 1B'),
            ('same', 'folder'),
        ] + send(30) + [
            ('expect', 'archive=prog kinds 0 pack 0 offers 0'),
            ('same', 'folder'),
        ]),
    'no-spare-nothing-listed': dict(
        GUARDS="With every chip of the Pack in a folder, the Prog lists nothing to send.",
        START=HOME,
        STEPS=ARRIVED + [('expect', 'archive=prog kinds 0 pack 0 offers 0')],
    ),
    'gift-pack': dict(
        GUARDS="Thirty kinds archived: the first layer's gift offers a pack of two chips, and taking it gives both.",
        START='--scene emu --dev quiet,archive=30',
        STEPS=GIFT + [
            ('expect', 'chips=30'),
            ('repeat', 'press DOWN; wait 10', 'pickof=chip', 4),
            ('until', 'pickready=yes', 300),
            ('do', 'press A; wait 30'),
            ('until', 'chat=open', 300),
            ('repeat', 'press A; wait 30', 'held=none'),
            ('expect', 'chips=32'),
        ]),
}


# A real trip through HeatMan with Mettaur in the folder. Rflectr1 A is
# worth two food points. Two spares feed the next form, a third can go.
WITH_PET = '--scene home --run-depth 3 --guardian 1 --seed 3 --dev hp=1000,onehit,quiet,viruses=1'
PARTNER = [
    ('do', 'wait 590; mash A 600; wait 60; place 176 118 3; wait 30; press A; wait 175'),
    ('expect', 'place=Virus Den'),
    ('do', 'press L; wait 30; press A; wait 12; press A; wait 50; press B; wait 20'),
    ('expect', 'partner~1 chip 768 A hp 40 form V1'),
]
BACK = [('do', 'press R; wait 150'), ('expect', "place=Lan's HP")]
STOCK = 'chip 1 B 1; chip 1 C 1; chip 1 * 1; chip 2 R 1; chip 3 E 1; chip 4 A 1; chip 5 A 1; chip 6 A 1; chip 7 A 1; chip 131 A 1; chip 131 A 1'
CONTINUE = [
    ('restart', '--scene title'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', "place=Lan's HP", 1200),
    ('repeat', 'mash A 60', 'held=none', 20),
    ('do', 'wait 150'),
]
ALL = OPEN + [
    ('do', 'press START; wait 12'), ('expect', 'terminal~confirm 3 yes 0'),
    ('do', 'press RIGHT; wait 12'), ('expect', 'terminal~confirm 3 yes 1'),
]


MANY['browse'] = dict(
    GUARDS="Partial progress and complete kinds are visible even when the Pack has no spare left.",
    START=HOME + ' --dev archive=9',
    STEPS=ARRIVED + OPEN + [
        ('expect', 'terminal~complete 9'), ('expect', 'terminal~menu'),
        ('do', 'press L; wait 6'), ('expect', 'terminal~done rows 9'),
        ('do', 'press R; wait 6'), ('expect', 'terminal~menu'),
        ('do', 'press R; wait 6'), ('expect', 'terminal~ready rows 0'),
        ('do', 'press R; wait 6'), ('expect', 'terminal~need'),
    ] + READ)

MANY['meet'] = dict(
    GUARDS="The camera follows the first jack-in greeting to Mr.Prog, stays while he talks and returns to MegaMan. "
           "A later jack-in has the familiar single greeting.",
    START='room',
    STEPS=[
        ('do', 'place -40 -8 7; wait 10; press R; wait 665'),
        ('expect', 'filehint=heard track 0'), ('expect', 'camera=megaman'),
        ('do', 'press A; wait 140'), ('expect', 'camera=archive'), ('expect', 'chat=open'),
        ('do', 'wait 185'), ('expect', 'camera=archive'),
        ('do', 'press A; wait 140'), ('expect', 'camera=megaman'),
        ('expect', 'chat=open'), ('do', 'press A; wait 50'), ('expect', 'chat=closed'),
        ('restart', 'room'),
        ('do', 'place -40 -8 7; wait 10; press R; wait 665'),
        ('expect', 'chat=open'), ('expect', 'filehint=heard track 0'),
        ('do', 'press A; wait 70'), ('expect', 'chat=closed'),
    ])

TRACK = ARRIVED + SPARES + OPEN + [
    ('do', 'press A; wait 6; ' + YES + '; press R; wait 6'), ('expect', 'terminal~need'),
    ('do', 'press A; wait 8'), ('expect', 'desktag=Cannon 1/4'),
]
MANY['track'] = dict(
    GUARDS="Follow Cannon from Missing. CONTINUE remembers the choice, and tracking or clearing it "
           "spends no chips and takes no checkpoint. A manual batch finishes the goal.",
    START=HOME,
    STEPS=TRACK + READ + CONTINUE + [('expect', 'desktag=Cannon 1/4'), ('keep', 'chips saves')] + OPEN + [
        ('do', 'press R; wait 6; press A; wait 6'), ('expect', 'filehint=unseen track 0'),
        ('do', 'press A; wait 6'), ('expect', 'desktag=Cannon 1/4'), ('same', 'chips saves'),
    ] + READ + [('do', 'chip 1 C 1; chip 1 * 1; wait 150')] + ALL + [
        ('do', 'press A; wait 10'), ('expect', 'terminal~complete 1'), ('expect', 'filehint=unseen track 0'),
    ])

GUARDIAN = 'CYBERWORLD_AUTOPILOT=weak --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet'
ACT = [('restart', GUARDIAN), ('until', 'exitpad=open', 9000)]
HOME_AGAIN = [('until', "place=Lan's HP", 1200), ('until', 'hp=200/200', 900), ('do', 'wait 20')]

MANY['first-return'] = dict(
    GUARDS="Filing leaves the field free. Mr.Prog keeps his count at the desk until it is read. "
           "He opens on Missing so the player can track a chip.",
    START=GUARDIAN,
    STEPS=[('until', 'exitpad=open', 9000)] + HOME_AGAIN + [
        ('expect', 'desktag=FILED +1'), ('expect', 'chat=closed'),
    ] + CONTINUE + [('expect', 'desktag=FILED +1')] + OPEN + [
        ('expect', 'terminal~need'), ('expect', 'desktag=off'),
    ])

MANY['track-return'] = dict(
    GUARDS="Auto completes the tracked chip during a real Guardian return. Its tag waits through CONTINUE "
           "and the next visit to the desk opens on the completed chip.",
    START=HOME,
    STEPS=TRACK + READ + ACT + [('do', 'chip 1 B 1; chip 1 C 1; chip 1 * 1')] + HOME_AGAIN + [
        ('expect', 'desktag=Cannon DONE'), ('keep', 'chips filing'),
    ] + CONTINUE + [('expect', 'desktag=Cannon DONE'), ('same', 'chips filing')] + OPEN + [
        ('expect', 'terminal~done'), ('expect', 'terminal~finished 1'), ('expect', 'desktag=off'),
    ])

OPEN_ARENA = [
    ('do', 'press L; wait 6; press UP; wait 6; press A; wait 10'), ('expect', 'terminal~arena'),
]
EDIT = [('do', 'press A; wait 100'), ('expect', 'terminal~editing')]
SWAP = 'press A; wait 30; press RIGHT; wait 30; press A; wait 40'
LEAVE_EDITOR = '; press B; wait 60'


MANY['arena-folder'] = dict(
    GUARDS="Filing Cannon A makes extra copies available immediately. Save an extra A over the first B. "
           "CONTINUE keeps the Arena folder separate from the run.",
    START=HOME,
    STEPS=ARRIVED + SPARES + OPEN + [
        ('do', 'press A; wait 6; ' + YES), ('expect', 'terminal~codes 1 complete 0'),
        ('keep', 'chips folder spares'),
    ] + OPEN_ARENA + EDIT + [
        ('do', 'press DOWN; wait 16; press DOWN; wait 16; ' + SWAP + LEAVE_EDITOR),
        ('expect', 'terminal~notice 3'), ('expect', 'archivefolder~invalid -1 saved 0001 third 0001'),
        ('do', 'press B; wait 10'), ('expect', 'terminal~menu'),
    ] + READ + [('same', 'chips folder spares')] + CONTINUE + [('same', 'chips folder spares')]
    + OPEN + OPEN_ARENA + [('expect', 'archivefolder~invalid -1 saved 0001 third 0001')])

MANY['arena-limit'] = dict(
    GUARDS="A Library entry lets you choose Cannon C. Adding an unfiled * as well needs repair. "
           "Discard restores the last save without spending either chip.",
    START=HOME,
    STEPS=ARRIVED + SPARES + [('keep', 'chips folder spares')] + OPEN + OPEN_ARENA + EDIT + [
        ('do', SWAP + '; press DOWN; wait 16; press A; wait 25; press LEFT; wait 24; '
               'press DOWN; wait 18; press A; wait 28' + LEAVE_EDITOR),
        ('expect', 'archivefolder~first 0801 invalid 1 saved 0000'),
        ('do', 'press B; wait 8'), ('expect', 'terminal~confirm 5 yes 0'),
        ('do', YES), ('expect', 'terminal~menu'),
    ] + READ + [('same', 'chips folder spares')])


MANY['auto-at-guardian'] = dict(
    GUARDS="Thirteen new codes, three kinds and two Rflectr1 left for Mettaur. One home save. "
           "CONTINUE keeps the report and the Pack. Reading it never sends another copy.",
    START=WITH_PET,
    STEPS=PARTNER + BACK + [
        ('do', 'place 267 0 1; wait 10; hold UP+RIGHT 25; wait 60; press A; wait 250; mash A 540; wait 60'),
        ('do', 'by arena; wait 60; mash A 240; wait 40; by arena; wait 20; hold AHEAD+B 70'),
        ('repeat', 'mash A 60', 'phase=custom', 20), ('do', 'wait 75'),
        ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight', 12),
        ('repeat', 'mash B 40; press UP; mash B 40; press DOWN; mash B 40; press DOWN; mash B 40; press UP', 'phase=results', 18),
        ('repeat', 'press A; wait 20', 'screen=map', 40),
        ('repeat', 'press A; wait 30', 'data=waiting', 40),
        ('repeat', 'press A; wait 30', 'screen=reward-pick', 40),
        ('repeat', 'press A; wait 30', 'exitpad=open', 30),
        ('do', 'mash A 180; wait 35; ' + STOCK + '; wait 25'),
        ('expect', 'spares~131Ax3'), ('keep', 'chips folder saves'),
        ('do', 'by exit; wait 190; wait 130; mash A 500; wait 170'),
        ('expect', "place=Lan's HP"), ('same', 'folder'), ('moved', 'chips', -13), ('moved', 'saves', 1),
        ('expect', 'archive=prog kinds 3 pack 0 offers 0'),
        ('expect', 'filing=on send 0 food 2 news 13 filled 3'), ('expect', 'spares~131Ax2'),
        ('keep', 'chips folder spares'),
    ] + CONTINUE + [
        ('same', 'chips folder spares'), ('expect', 'filing=on send 0 food 2 news 13 filled 3'),
        ('keep', 'saves'),
    ] + OPEN + [('expect', 'terminal~codes 13 complete 3')] + READ + [
        ('expect', 'filing=on send 0 food 2 news 0 filled 0'), ('same', 'chips folder spares saves'),
    ] + CONTINUE + [('same', 'chips folder spares'), ('expect', 'filing=on send 0 food 2 news 0 filled 0')])

MANY['send-all'] = dict(
    GUARDS="Cancel a manual batch, then send all twelve codes from the full list. "
           "Even with three favorite spares only one goes to the lab. Keep the others and save once.",
    START=WITH_PET,
    STEPS=PARTNER + BACK + [
        ('do', STOCK + '; wait 150'), ('expect', 'archive~offers 12'), ('expect', 'filing=on send 12 food 2 news 0 filled 0'),
        ('keep', 'folder chips saves'),
    ] + ALL + [
        ('do', 'press B; wait 10'), ('expect', 'terminal~ready rows 12'), ('same', 'folder chips saves'),
        ('do', 'press RIGHT; wait 10'), ('expect', 'terminal~item 3'),
        ('do', 'press START; wait 8; ' + YES), ('expect', 'terminal~notice 1'), ('moved', 'chips', -12),
    ] + READ + [
        ('same', 'folder'), ('moved', 'saves', 1), ('expect', 'spares~131Ax2'),
        ('expect', 'filing=on send 0 food 2 news 0 filled 0'),
        ('keep', 'chips folder spares'),
    ] + CONTINUE + [('same', 'chips folder spares'), ('expect', 'archive=prog kinds 3 pack 0 offers 0')])

MANY['first-pack'] = dict(
    GUARDS="A batch can open the lab's first gift. The old codes stay in the Pack.",
    START=WITH_PET + ',archive=9',
    STEPS=PARTNER + BACK + [
        ('do', 'chip 131 A 1; chip 131 A 1; wait 150'), ('expect', 'archive~kinds 9 pack 0'),
        ('expect', 'filing~send 2 food 2'), ('keep', 'folder chips'),
    ] + ALL + [('do', 'press A; wait 60')] + READ + [
        ('same', 'folder'), ('moved', 'chips', -2), ('expect', 'archive~kinds 10 pack 1'),
        ('expect', 'spares=2: 1A 131Ax2'),
    ])

MANY['reserve-one'] = dict(
    GUARDS="The single spare is needed as ordinary food. A personal pick defaults to keeping it. "
           "Confirm an override explicitly and only then take it.",
    START=WITH_PET,
    STEPS=PARTNER + BACK + [
        ('expect', 'filing=on send 0 food 1 news 0 filled 0'), ('keep', 'folder chips'),
    ] + OPEN + [
        ('expect', 'terminal~ready rows 1'), ('do', 'press A; wait 8'),
        ('expect', 'terminal~confirm 2 yes 0'), ('same', 'folder chips'),
        ('do', 'press DOWN; wait 15; press A; wait 55'), ('moved', 'chips', -1),
    ] + READ + [('same', 'folder'), ('expect', 'filing=on send 0 food 0 news 0 filled 0')])

MANY['favorite-first'] = dict(
    GUARDS="Two preferred chips and three ordinary spares. Protect both preferred copies, even though "
           "sending one and keeping ordinary chips would fill the same meter.",
    START=WITH_PET,
    STEPS=PARTNER + BACK + [
        ('do', 'chip 131 A 1; chip 1 B 1; wait 150'), ('expect', 'filing=on send 3 food 2 news 0 filled 0'),
        ('keep', 'folder chips'),
    ] + ALL + [('do', 'press A; wait 60')] + READ + [
        ('same', 'folder'), ('moved', 'chips', -3), ('expect', 'spares=1: 131Ax2'),
    ])

MANY['ordinary-food'] = dict(
    GUARDS="With no favorite in the Pack, hold four ordinary copies. Surplus copies count first.",
    START=WITH_PET,
    STEPS=PARTNER + BACK + [
        ('do', 'chip 1 B 1; chip 1 C 1; chip 1 * 1; chip 4 A 1; wait 150'),
        ('expect', 'filing=on send 6 food 4 news 0 filled 0'), ('keep', 'folder chips'),
    ] + ALL + [('do', 'press A; wait 60')] + READ + [
        ('same', 'folder'), ('moved', 'chips', -6), ('expect', 'filing=on send 0 food 4 news 0 filled 0'),
    ])

MANY['meal-started'] = dict(
    GUARDS="Feeding one Rflectr1 in the garden already filled two points. Hold one more, even though changing "
           "the folder left extra Standard chips in other codes.",
    START=WITH_PET,
    STEPS=PARTNER + [
        ('do', 'chip 131 A 1; chip 131 A 1; wait 12; press L; wait 25'),
        ('do', 'press DOWN; wait 8; press DOWN; wait 8; press A; wait 12'),
        ('do', 'press DOWN; wait 8; press A; wait 12'), ('expect', 'feed~id 131 code 0'),
        ('do', 'press A; wait 12; press A; wait 12'), ('expect', 'growth~food 2'),
        ('do', 'press B; wait 18; press B; wait 18; press B; wait 18'),
    ] + BACK + [('do', 'wait 145'), ('expect', 'filing=on send 3 food 1 news 0 filled 0'),
                ('expect', 'spares~131Ax2')])

MANY['auto-off'] = dict(
    GUARDS="Even with no offers the player can turn auto off. A real act clear in the next run keeps every spare.",
    START=HOME,
    STEPS=ARRIVED + OPEN + [
        ('expect', 'terminal~menu rows 3 item 0'), ('do', 'press A; wait 8'), ('expect', 'filing~off send'),
    ] + READ + ACT + [('keep', 'folder chips spares')] + HOME_AGAIN + [
        ('expect', 'desktag=SEND 1'),
        ('same', 'folder chips spares'), ('expect', 'filing=off send 1 food 0 news 0 filled 0'),
    ])
