"""A Bring request's chip chosen by the player (issue 842,
docs/world/home/jobs.md, The chip given): with two kinds of the request's
element in the Pack, the NetBattler at AsterLand opens BN6's own Chip
Trader screen for one over those alone; the second put in and Yes, he
takes that one and pays, the first still in the Pack. Left by B, nothing
is taken and the request stays held. The courier in Lan's HP (issue 841)
offers the same. Seed 7's request at layer 10 asks a
Wood chip; --dev pack=38 puts RiskyHoney1 B (37) and RiskyHoney2 C (38)
in the Pack, one of each."""

START = '--scene home --seed 7 --run-depth 10 --dev job=4,jobstate=2,pack=38'
FREE = ('until', 'held=none', 600)
BOTH = 'bringpack=37:B:1 38:C:1'
# (Lan's HP's arrival paged, jacked out, through the house and the town
# into AsterLand: home_requests.py's ways)
TO_ASTER = [
    ('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE,
    ('do', 'press R; wait 40'),
    ('repeat', 'press A; wait 30', 'choice=2/2'),
    ('do', 'press LEFT; wait 20'),
    ('repeat', 'press A; wait 40', "place=Lan's Room", 20), FREE,
    ('do', 'place -62 80 3; wait 10; hold DOWN 24'),
    ('until', "place=Lan's House", 600), FREE,
    ('do', 'place -78 55 1; wait 10; hold DOWN 30'),
    ('until', 'place=Central Town', 600), FREE,
    ('do', 'place -156 -40 7; wait 10; hold UP+LEFT 62'),
    ('until', 'place=AsterLand', 600), FREE,
    ('expect', 'request~bring done'),
    ('expect', BOTH),
]
# (the NetBattler by the board: his two boxes paged, and BN6's Chip
# Trader screen open, its list taking keys)
TO_SCREEN = TO_ASTER + [
    ('do', 'place -92 -24 7; wait 10; press A; wait 40'),
    ('repeat', 'press A; wait 40', 'doing=menu', 6),
    ('do', 'wait 60'),
]

MANY = {
    'bring-choice-pick': dict(
        GUARDS="Two kinds of the asked element in the Pack: the second chosen on BN6's Chip Trader screen is the one handed over, the first stays, and the request is paid.",
        START=START,
        STEPS=TO_SCREEN + [
            ('do', 'press DOWN; wait 10; press A; wait 60'),      # the second put in: MegaMan's question
            ('until', 'choice=1/2', 120),
            ('repeat', 'press A 10; wait 60', 'doing=map', 4),    # Yes
            ('until', 'chat=open', 600),                          # "Lan handed over:" ...
            ('repeat', 'press A; wait 40', 'chat=closed', 30), FREE,
            ('expect', 'request~settled 1'),
            ('expect', 'bringpack=37:B:1'),
        ]),
    'bring-choice-keep': dict(
        GUARDS="B out of the Chip Trader screen takes nothing: the request stays held, both chips in the Pack.",
        START=START,
        STEPS=TO_SCREEN + [
            ('repeat', 'press B; wait 60', 'doing=map', 4),
            ('until', 'chat=open', 600),                          # "I'll wait,then!"
            ('repeat', 'press A; wait 40', 'chat=closed', 10), FREE,
            ('expect', 'request~bring done'),
            ('expect', 'request~held 1 settled 0'),
            ('expect', BOTH),
        ]),
    'bring-one-kind': dict(
        GUARDS="One kind of the asked element in the Pack goes as before, with no screen: handed over and paid.",
        START=START.replace('pack=38', 'pack=37'),
        STEPS=[step if step != ('expect', BOTH) else ('expect', 'bringpack=37:B:1') for step in TO_ASTER] + [
            ('do', 'place -92 -24 7; wait 10; press A; wait 40'),
            ('repeat', 'press A; wait 40', 'chat=closed', 30), FREE,
            ('expect', 'doing=map'),
            ('expect', 'request~settled 1'),
            ('expect', 'bringpack=none'),
        ]),
    'courier-pick': dict(
        GUARDS="Issue 841's courier in Lan's HP offers the same choice: the second chosen on BN6's Chip Trader screen is taken to the NetBattler, the first stays, and the request is paid there.",
        START=START,
        STEPS=[
            ('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE,
            ('expect', BOTH),
            ('do', 'place -112 -98 7; wait 10; press A; wait 30'),     # the courier, from below him
            ('repeat', 'press A; wait 40', 'doing=menu', 8),
            ('do', 'wait 60'),
            ('do', 'press DOWN; wait 10; press A; wait 60'),
            ('until', 'choice=1/2', 120),
            ('repeat', 'press A 10; wait 60', 'doing=map', 4),
            ('until', 'chat=open', 600),
            ('repeat', 'press A; wait 40', 'held=none', 30),
            ('expect', "place=Lan's HP"),
            ('expect', 'request~settled 1'),
            ('expect', 'bringpack=37:B:1'),
        ]),
    'bring-ordered': dict(
        GUARDS="Issue #1097: a chip ordered from AsterLand's Order Service during the same visit settles the NetBattler's Bring request.",
        START='CYBERWORLD_STATE_POS=1 --scene emu --seed 7 --run-depth 9 --dev job=4,jobstate=2,zenny=20000,quiet',
        STEPS=[
            ('until', 'held=none', 900),
            # (obtain RiskyHoney1 B on layer 9 so BN6's Library and Order Service marks hold it, then go home)
            ('do', 'chip 37 B; wait 10; home; wait 30'),
            ('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE,
            ('expect', 'bringpack=37:B:2'),
            # (archive the spare RiskyHoney1 B at the Chip Archive Prog in Lan's HP, leaving none in the Pack)
            ('do', 'place -144 84 3; wait 10'),
            ('do', 'press A; wait 65'), ('expect', 'terminal~ready'),
            ('do', 'press A; wait 10; press RIGHT; wait 10; press A; wait 12'),
            ('expect', 'bringpack=37:B:1'), ('do', 'press B; wait 30'), FREE,
            ('do', 'press R; wait 40'),
            ('repeat', 'press A; wait 30', 'choice=2/2'),
            ('do', 'press LEFT; wait 20'),
            ('repeat', 'press A; wait 40', "place=Lan's Room", 20), FREE,
            ('do', 'place -62 80 3; wait 10; hold DOWN 24'),
            ('until', "place=Lan's House", 600), FREE,
            ('do', 'place -78 55 1; wait 10; hold DOWN 30'),
            ('until', 'place=Central Town', 600), FREE,
            ('do', 'place -156 -40 7; wait 10; hold UP+LEFT 62'),
            ('until', 'place=AsterLand', 600), FREE,
            ('expect', 'request~bring done'),
            ('expect', 'bringpack=37:B:1'),
            # (only RiskyHoney1 (37, Wood) left in the Order Service's list: 0x1E45; its code there is S, not B)
            ('do', 'flags 0x1E21 0x1F5F 0; flags 0x2021 0x215F 0; flags 0x2221 0x235F 0; flags 0x1E45 0x1E45 1; wait 20'),
            ('expect', 'orderable>0'),
            ('do', 'place 23 -40 7; wait 10'),
            ('repeat', 'press A; wait 40', 'choice=1/2', 20),
            ('repeat', 'press A; wait 40', 'screen=shop', 20),
            ('do', 'wait 100'),
            ('expect', 'shoprows>=1'),
            ('repeat', 'press A; wait 40', 'choice=1/2', 20),
            ('repeat', 'press A; wait 40', 'order=made', 20),
            ('repeat', 'press B; wait 40', 'screen=town', 20),
            ('repeat', 'press A; wait 40', 'chat=closed', 40),
            FREE,
            ('expect', 'bringpack~37:S:1'),
            ('do', 'place -92 -24 7; wait 10; press A; wait 40'),
            ('repeat', 'press A; wait 40', 'chat=closed', 30),
            FREE,
            ('expect', 'request~settled 1'),
            ('expect', 'bringpack=37:B:1'),
        ]),
}
