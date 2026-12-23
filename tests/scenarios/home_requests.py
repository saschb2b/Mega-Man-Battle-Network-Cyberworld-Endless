"""The requests (docs/world/home/jobs.md): the visit's three posted on
AsterLand's Request BBS and taken there or from the one who asks, one at a
time; counted in the Net; settled at the next visit by the asker, paid
once (issue #122: a jack-in and out paid the lab's 1000 zenny again) or
not at all where it was not done; or settled in Lan's HP by the courier in
the asker's name, once, either place (issue #841)."""

ROOM = 'room'
FREE = ('until', 'held=none', 600)
PAGED = ('repeat', 'press A; wait 20', 'chat=closed', 40)
# (out of Lan's room and house into the town, and into AsterLand: home_town.py's ways)
OUT = [
    ('do', 'place -62 80 3; wait 10; hold DOWN 24'),               # (the top of the room's stairs, where a run sets Lan down)
    ('until', "place=Lan's House", 600), FREE,
    ('do', 'place -78 55 1; wait 10; hold DOWN 30'),
    ('until', 'place=Central Town', 600), FREE,
]
ASTER = OUT + [
    ('do', 'place -156 -40 7; wait 10; hold UP+LEFT 62'),
    ('until', 'place=AsterLand', 600), FREE,
]
# (... and through the Cyber Academy to class 6-1, where the NetBattle club's member asks)
CLUB = OUT + [step for spot, hold, at in (
    ('92 -232 7', 40, '02:06'), ('24 16 7', 30, '02:04'), ('280 -40 7', 30, '02:05'), ('-208 -40 7', 30, '02:00'),
) for step in (('do', f'place {spot}; wait 10; hold UP+LEFT {hold}'), ('until', f'at={at}', 600), FREE)] + [
    ('do', 'place -148 18 7; wait 10'), ('repeat', 'press A; wait 30', 'chat=open', 4),
]
# (the lab's man walks the east pavement: met at his walk's end, where he turns)
LAB_MAN = [('do', 'place 132 212 7; wait 10'), ('repeat', 'press A; wait 30', 'chat=open', 24)]
# (Lan's HP after an act, its arrival's words paged; R's "MegaMan, jack
# out?" opens on No: Left, A, and Lan stands at his PC)
ARRIVED = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]
JACK_OUT = [
    ('do', 'press R; wait 40'),
    ('repeat', 'press A; wait 30', 'choice=2/2'),
    ('do', 'press LEFT; wait 20'),
    ('repeat', 'press A; wait 40', "place=Lan's Room", 20), FREE,
]
# (the courier in Lan's HP, talked to from below him: home_hp.py's courier-heard)
COURIER = [('do', 'place -112 -98 7; wait 10; press A; wait 30'), ('expect', 'chat=open')]
POSTS = [
    ('do', 'place -112 -98 7; wait 10'),
    ('repeat', 'press A; wait 30', 'screen=requests', 15),
    ('expect', 'accept=browse'), ('expect', 'chat=closed'), ('expect', 'clippedposts=0'),
]
# (... and back: his front door from the pavement, the stairs up, R at his PC)
JACK_IN = [
    ('do', 'place -28 216 7; wait 10; hold UP 40'),
    ('until', "place=Lan's House", 600), FREE,
    ('do', 'place 16 -108 7; wait 10; hold UP+LEFT 40'),
    ('until', "place=Lan's Room", 600), FREE,
    ('do', 'place -40 -8 7; wait 10; press R; wait 40'),
    ('until', "place=Lan's HP", 900),
    ('repeat', 'mash A 60', 'held=none', 20),
]


def home(seed, depth, dev):
    return f'--scene home --seed {seed} --run-depth {depth} --dev {dev}'


MANY = {
    'courier-take-after-pay': dict(
        GUARDS="Settle the lab's old job, then take its new one directly from the third line. The first job stays paid only once.",
        START=home(7, 10, 'job=3,jobstate=2'),
        STEPS=ARRIVED + COURIER + [PAGED, FREE, ('expect', 'zenny=1000')] + POSTS + [
            ('do', 'press UP; wait 10'), ('expect', 'client=2'),
            ('do', 'press A; wait 10'), ('expect', 'accept=no'),
            ('do', 'press LEFT; wait 10; press A; wait 40'),
            FREE, ('expect', 'request~taken'), ('expect', 'request~held 1'), ('expect', 'zenny=1000'),
        ]),
    'emblem-after-pay': dict(
        GUARDS="The client pays once. Reading the emblem and abandoning the only run leave the profile's emblem intact.",
        START=home(7, 10, 'job=3,jobstate=2'),
        STEPS=ARRIVED + COURIER + [
            PAGED, FREE, ('expect', 'zenny=1000'),
            ('restart', '--scene title'),
            ('repeat', 'press START; wait 40', 'title=menu'),
            ('repeat', 'press DOWN; wait 6', 'cursor=navi-log', 5),
            ('do', 'press A; wait 20'), ('expect', 'screen=navi-log'),
            ('expect', 'award=First request'), ('expect', 'awards~new 1'),
            ('do', 'press A; wait 10'), ('expect', 'memory=yes'), ('expect', 'awards~new 0'),
            ('do', 'press A; wait 10'), ('expect', 'memory=no'),
            ('do', 'press B; wait 6; press A; wait 15'), ('expect', 'awards~new 0'),
            ('restart', '--scene title'), ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'slots=1'), ('do', 'press DOWN; wait 6; press A; wait 20'), ('expect', 'title=runs'),
            ('do', 'press START; wait 6; press DOWN; wait 6; press A; wait 6; press LEFT; wait 6; press A; wait 6'),
            ('expect', 'slots=0'), ('restart', '--scene title'), ('repeat', 'press START; wait 40', 'title=menu'),
            ('do', 'press DOWN; wait 6; press A; wait 20'), ('expect', 'screen=navi-log'),
            ('repeat', 'press R; wait 6', 'category=Requests', 7),
            ('expect', 'award=First request'), ('expect', 'progress=1/1'), ('expect', 'awards~new 0'),
        ]),

    'courier-chip-preview': dict(
        GUARDS="Each post names the exact chip and code. Choose the club's panel challenge.",
        START='--scene home --run-depth 7 --seed 44',
        STEPS=ARRIVED + POSTS + [
            ('expect', 'post=1/3 solo'), ('expect', 'pay=SuprVulc V'),
            ('do', 'press UP; wait 6'), ('expect', 'post=3/3 link'), ('expect', 'pay=Navi+20 *'),
            ('do', 'press UP; wait 6'), ('expect', 'post=2/3 lock'), ('expect', 'pay=AreaGrab *'),
            ('do', 'press A; wait 6; press LEFT; wait 6; press A; wait 40'),
            FREE, ('expect', 'request~lock taken'),
        ]),
    'courier-chip-payment': dict(
        GUARDS="The sealed post pays the promised AreaGrab exactly once. Reopening the courier can't pay again.",
        START=home(44, 10, 'job=18,jobstate=2'),
        STEPS=ARRIVED + [('keep', 'chips')] + COURIER + [
            PAGED, FREE, ('moved', 'chips', 1), ('expect', 'spares~163*'), ('keep', 'chips spares'),
        ] + POSTS + [('do', 'press B; wait 12'), FREE, ('same', 'chips spares')]),

    'courier-take': dict(
        GUARDS="Preview a post in Lan's HP, decline it, take the club's instead, and find the same request held in town.",
        START='--scene home --run-depth 7 --seed 63',
        STEPS=ARRIVED + POSTS + [
            ('expect', 'post=1/3 vow'), ('expect', 'pay=2 HPMemory'),
            ('do', 'press A; wait 9'), ('expect', 'accept=no'),
            ('do', 'press A; wait 9'), ('expect', 'accept=browse'),
            ('expect', 'request=none held 0 settled 0'),
            ('do', 'press DOWN; wait 10'), ('expect', 'post=2/3 streak'),
            ('expect', 'terms=Win twice in a row without losing HP'),
            ('do', 'press A; wait 9'), ('expect', 'accept=no'),
            ('do', 'press LEFT; wait 10'), ('expect', 'accept=yes'),
            ('do', 'press A; wait 40'), FREE, ('expect', 'request~streak taken'),
            ('keep', 'request'),
        ] + JACK_OUT + OUT + LAB_MAN + [PAGED, FREE, ('same', 'request')]),

    'bbs-take-one': dict(
        GUARDS="AsterLand's Request BBS at a run's first visit: a post read and taken is the run's request, held; the board takes no second, and the lab's man in town offers none.",
        START=ROOM,
        STEPS=ASTER + [
            ('expect', 'request=none held 0 settled 0'),
            ('do', 'place -72 -36 7; wait 10'),
            ('repeat', 'press A; wait 50', 'choice=1/2', 20),      # the board, a post read out, "Take this request?"
            ('repeat', 'press A; wait 50', 'request~taken', 6),
            ('expect', 'request~held 1 settled 0'),
            ('keep', 'request'),
            ('do', 'press A; wait 50; press A; wait 50; press A; wait 50; press A; wait 50; press A; wait 50'),   # another post: one at a time
            ('same', 'request'),
            ('repeat', 'press B; wait 50', 'screen=town', 20), FREE,
            ('same', 'request'),
            ('do', 'place -4 96 3; wait 10; hold DOWN+RIGHT 40'),
            ('until', 'place=Central Town', 600), FREE,
        ] + LAB_MAN + [PAGED, FREE, ('same', 'request')],
    ),
    'asker-take': dict(
        GUARDS="The lab's man in town offers his request in person: Yes takes it, and it is the run's, held.",
        START=ROOM,
        STEPS=OUT + LAB_MAN + [
            ('repeat', 'press A; wait 30', 'choice=1/2', 20),
            ('do', 'press A; wait 40'),
            PAGED, FREE,
            ('expect', 'request~taken'),
            ('expect', 'request~held 1 settled 0'),
        ]),
    'asker-decline': dict(
        GUARDS="The lab's man's offer declined: no request is held, and he offers it again.",
        START=ROOM,
        STEPS=OUT + LAB_MAN + [
            ('repeat', 'press A; wait 30', 'choice=1/2', 20),
            ('do', 'press RIGHT; wait 20'),
            ('expect', 'choice=2/2'),
            ('do', 'press A; wait 40'),
            PAGED, FREE,
            ('expect', 'request=none held 0 settled 0'),
        ] + LAB_MAN + [
            ('repeat', 'press A; wait 30', 'choice=1/2', 20),
        ]),
    'club-take': dict(
        GUARDS="The NetBattle club's member in class 6-1 offers her request in person: Yes takes it.",
        START=ROOM,
        STEPS=CLUB + [
            ('repeat', 'press A; wait 30', 'choice=1/2', 20),
            ('do', 'press A; wait 40'),
            PAGED, FREE,
            ('expect', 'request~taken got 0'),
            ('expect', 'request~held 1 settled 0'),
        ]),
    'counted-kept-paid': dict(
        GUARDS="A request's whole course: taken, its battles counted in the Net until it is done, home after the act's guardian, kept through a quit and CONTINUE there, and paid by its asker in class 6-1.",
        # Three short fights before the guardian, however few encounters
        # the walk across the layer rolls. The pilot has to win each one,
        # and in one turn: 12 frames on he does, as at any from 3 to 24.
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --dev job=2,god,onehit,quiet',
        STEPS=[
            ('expect', 'request~quick taken got 0 of 3'),
            ('until', 'chat=open', 1200),
            ('until', 'held=none', 1200),
            *[step for win in range(1, 4) for step in (
                ('do', f'wait {12 if win == 3 else 1}; foes 01@52'),
                ('until', f'request~got {win} of 3', 6000),
                *([('until', f'capsulesays=Speed Busting! {win}/3', 900)] if win < 3 else []),   # (the last one is MegaMan's to say)
            )],
            ('expect', 'request~quick done got 3 of 3'),
            ('until', 'where=town', 12000),
            ('until', 'chat=open', 900),                                # Lan's HP's arrival words ...
            ('until', 'held=none', 900),                                # ... paged, MegaMan free: the run saved there
            ('keep', 'request'),
            ('restart', '--scene title'),                               # (no autopilot from here: Lan's own errands)
            ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=continue'),
            ('repeat', 'press A; wait 40', 'scene=emu'),
            ('until', "place=Lan's HP", 1200),
            ('repeat', 'mash A 60', 'held=none', 20),
            ('same', 'request'),
            ('expect', 'bugfrags=0'),
        ] + JACK_OUT + CLUB + [
            PAGED, FREE,
            ('expect', 'bugfrags>0'),
            ('expect', 'request~settled 1'),
        ]),
    'emblem-shortcut': dict(
        GUARDS="The Emblem waits for Request Clear. The capsule's button opens the Navi Log on it, and B returns directly to the field.",
        START=home(7, 10, 'job=3,jobstate=2'),
        STEPS=ARRIVED + COURIER + [
            PAGED, ('repeat', 'wait 4', 'requestfx=clear', 35), ('expect', 'emblemnotice=off'),
            ('until', 'emblemnotice=First request', 180), ('expect', 'requestfx=off'),
            ('expect', 'capsule~news emblem'), ('do', 'press CAPSULE; wait 15'),
            ('expect', 'screen=navi-log'), ('expect', 'award=First request'),
            ('expect', 'category=Requests'), ('expect', 'awards~new 1'),
            ('do', 'press B; wait 40'), ('expect', 'emblemnotice=off'), ('expect', 'screen=town'),
            ('expect', 'zenny=1000'), ('do', 'press START; wait 40'), ('expect', 'screen=pet'),
        ]),
    'emblem-under-the-pet': dict(
        GUARDS="Start during the Emblem's news opens the usual PET at once. Cut short before it was read, it is told again once the PET closes, and is then gone for good.",
        START=home(7, 10, 'job=3,jobstate=2'),
        STEPS=ARRIVED + COURIER + [
            PAGED, ('until', 'emblemnotice=First request', 240), ('do', 'press START; wait 40'),
            ('expect', 'screen=pet'), ('expect', 'petmenu~at ChipFolder'),
            ('do', 'press B; wait 60'), ('expect', 'screen=town'), ('expect', 'capsule~news emblem'),
            ('until', 'emblemnotice=off', 260), ('do', 'press START; wait 40; press B; wait 60'), ('expect', 'emblemnotice=off'),
        ]),
    'clear-ribbon': dict(
        GUARDS="The paid post gets a single clear ribbon. It leaves on its own with no input, extra pay or replay on reload.",
        START=home(7, 10, 'job=3,jobstate=2'),
        STEPS=ARRIVED + COURIER + [
            PAGED, ('repeat', 'wait 4', 'requestfx=clear', 35), ('expect', 'held=none'),
            ('expect', 'clearedpost=Data Readings'), ('expect', 'zenny=1000'),
            ('repeat', 'wait 4', 'requestfx=out', 30), ('until', 'requestfx=off', 30),
            ('expect', 'zenny=1000'), ('expect', 'request=none held 0 settled 1'),
            ('until', 'emblemnotice=First request', 60), ('until', 'emblemnotice=off', 260),
            ('restart', '--scene title'), ('repeat', 'press START; wait 40', 'title=menu'),
            ('do', 'press A; wait 60'), ('until', 'where=town', 1200),
            ('do', 'wait 60'), ('expect', 'requestfx=off'), ('expect', 'emblemnotice=off'),
        ]),
    'paid-once': dict(
        GUARDS="Issue #122: a finished request is settled by its asker at the next visit, its zenny paid; after a jack-in at Lan's PC and a jack-out he pays nothing more.",
        START=home(7, 10, 'job=3,jobstate=2'),
        STEPS=ARRIVED + [
            ('expect', 'request~explore done'),
            ('expect', 'request~held 1 settled 0'),
            ('expect', 'courier=waiting'),
            ('expect', 'zenny=0'),
        ] + JACK_OUT + OUT + LAB_MAN + [
            PAGED, ('repeat', 'wait 4', 'requestfx=clear', 35), FREE,
            ('expect', 'zenny=1000'),
            ('expect', 'request~settled 1'),
        ] + JACK_IN + JACK_OUT + OUT + LAB_MAN + [
            PAGED, FREE,
            ('expect', 'zenny=1000'),
        ]),
    'failed-pays-nothing': dict(
        GUARDS="A request not done is settled with a word and no pay.",
        START=home(7, 10, 'job=3,jobstate=3'),
        STEPS=ARRIVED + [
            ('expect', 'request~explore failed'),
        ] + JACK_OUT + OUT + LAB_MAN + [
            PAGED, FREE,
            ('expect', 'zenny=0'),
            ('expect', 'requestfx=off'), ('expect', 'request~settled 1'),
        ]),
    'courier-pays': dict(
        GUARDS="Issue #841: a finished request's pay is taken in Lan's HP from the courier, in its asker's name; the board opens again, and the asker in town pays nothing more.",
        START=home(7, 10, 'job=3,jobstate=2'),
        STEPS=ARRIVED + [
            ('expect', 'request~explore done'),
            ('expect', 'courier=waiting'),
            ('expect', 'zenny=0'),
        ] + COURIER + [
            PAGED, FREE,
            ('expect', 'zenny=1000'),
            ('expect', 'request=none held 0 settled 1'),
        ] + JACK_OUT + OUT + LAB_MAN + [
            PAGED, FREE,
            ('expect', 'zenny=1000'),
            ('expect', 'request=none held 0 settled 1'),
        ]),
    'courier-not-done': dict(
        GUARDS="Issue #841: a request not done is let go in Lan's HP by the courier, with its asker's word and no pay, and the board takes a new one.",
        START=home(7, 10, 'job=3,jobstate=3'),
        STEPS=ARRIVED + [
            ('expect', 'request~explore failed'),
            ('expect', 'request~held 1 settled 0'),
            ('expect', 'courier=waiting'),
        ] + COURIER + [
            PAGED, FREE,
            ('expect', 'zenny=0'),
            ('expect', 'request=none held 0 settled 1'),
            ('expect', 'courier=waiting'),                          # (his news now: the requests up)
        ] + JACK_OUT + OUT + LAB_MAN + [
            PAGED, FREE,                                            # (his word again, nothing asked)
            ('expect', 'request=none held 0 settled 1'),
            ('do', 'place -156 -40 7; wait 10; hold UP+LEFT 62'),   # (AsterLand: ASTER's last walk)
            ('until', 'place=AsterLand', 600), FREE,
            ('do', 'place -72 -36 7; wait 10'),
            ('repeat', 'press A; wait 50', 'choice=1/2', 20),       # the board takes a new one
            ('repeat', 'press A; wait 50', 'request~taken', 6),
        ]),
    'courier-bring-kept': dict(
        GUARDS="Issue #841: the NetBattler's chip asked for in Lan's HP, none of its element in the Pack: the courier keeps the request on No, and lets it go on Yes.",
        START=home(7, 10, 'job=4'),
        STEPS=ARRIVED + [
            ('expect', 'request~bring taken'),
            ('expect', 'courier=waiting'),
        ] + COURIER + [
            ('repeat', 'press A; wait 40', 'choice=1/2|choice=2/2', 30),
            ('until', 'choice=2/2', 120),                           # (on No: a request given up costs the pay)
            ('do', 'press A; wait 40'),
            PAGED, FREE,
            ('expect', 'request~bring taken'),
            ('expect', 'request~held 1 settled 0'),
        ] + COURIER + [
            ('repeat', 'press A; wait 40', 'choice=1/2|choice=2/2', 30),
            ('until', 'choice=2/2', 120),
            ('do', 'press LEFT; wait 20'),
            ('expect', 'choice=1/2'),
            ('do', 'press A; wait 40'),
            PAGED, FREE,
            ('expect', 'request=none held 0 settled 1'),
        ]),
    'courier-bring-handed': dict(
        GUARDS="Issue #841: a Wood chip in the Pack, the NetBattler's request settled in Lan's HP: the chip goes through the courier, the NetBattler's trade comes back, and the board opens.",
        START=home(7, 10, 'job=4,pack=37'),                     # (a chip of each of the first 37 in the Pack: one Wood kind, RiskyHoney1 B, 37, handed over with no pick; two or more open the Chip Trader's screen, home_bring_choice.py)
        STEPS=ARRIVED + [
            ('expect', 'request~bring taken'),
        ] + COURIER + [
            PAGED, FREE,
            ('expect', 'request=none held 0 settled 1'),
            ('expect', 'courier=waiting'),                          # (his news now: the requests up)
        ]),
}
