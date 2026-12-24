"""AsterLand's clerk's question for a palette (issues #927, #928): while it is
open Lan stays where he stood, a direction held does not walk him, and Yes
or No each leave the counter usable (the Order Service still buys a chip).
Lan's place is read with CYBERWORLD_STATE_POS (the `pos` line), not from the
palette's words: the question held him in BN6's chat box, the talk's hold
let go under it, and he walked off the counter (docs/game/looks-earning.md)."""

# (Lan's room to AsterLand, as looks_shop.py walks it)
FREE = ('until', 'held=none', 600)
PAGED = ('repeat', 'press A; wait 40', 'chat=closed', 40)
ASTER = [
    ('do', 'place -62 80 3; wait 10; hold DOWN 24'),
    ('until', "place=Lan's House", 600), FREE,
    ('do', 'place -78 55 1; wait 10; hold DOWN 30'),
    ('until', 'place=Central Town', 600), FREE,
    ('do', 'place -156 -40 7; wait 10; hold UP+LEFT 62'),
    ('until', 'place=AsterLand', 600), FREE,
]
# (the clerk at his counter; his services, the cursor on the order; down to MegaMan's colors, then A)
CLERK = ('do', 'place 23 -40 7; wait 10')
SERVICES = ('repeat', 'press A; wait 40', 'choice=1/2', 20)
COLORS = [('do', 'wait 20; hold DOWN 6; wait 20'), ('expect', 'choice=2/2'), ('do', 'press A; wait 40'), ('expect', 'choice=1/3')]
# (the first palette's question, Central Town's: its A pressed from the list)
ASK = [('do', 'wait 90'), ('do', 'press A; wait 90'), ('expect', 'choice=1/2'), ('expect', 'talk=director')]   # (the list's three, then the question's Yes and No)
# (the Order Service: its order bought on Yes, the pack's chips up by one)
ORDER = [
    ('repeat', 'press A; wait 40', 'screen=shop', 20),
    ('repeat', 'press A; wait 40', 'choice=1/2', 20),
    ('repeat', 'press A; wait 40', 'order=made', 20),
    ('repeat', 'press B; wait 40', 'screen=town', 20),
]

MANY = {
    'holds-him': dict(
        GUARDS="The palette question open: a direction held a second leaves Lan where he stood, the talk still his (issue #928).",
        START='CYBERWORLD_STATE_POS=1 room --dev zenny=20000',
        STEPS=ASTER + [
            CLERK, SERVICES, *COLORS, *ASK,
            # (a minute on, the question still waiting: talk.c's fallback let the keys go at 3600 frames)
            ('do', 'wait 3700'),
            ('expect', 'chat=open'),
            ('keep', 'pos'),
            ('do', 'hold LEFT 60; wait 30'),
            ('moved', 'pos', 0),
            ('do', 'hold UP 60; wait 30'),
            ('moved', 'pos', 0),
            ('expect', 'talk=director'),
        ]),
    'yes-then-order': dict(
        GUARDS="The palette question on Yes: the zenny taken, the palette owned; the counter then sells a chip as before (issue #928).",
        START='CYBERWORLD_STATE_POS=1 room --dev zenny=20000',
        STEPS=ASTER + [
            CLERK, SERVICES, *COLORS, *ASK,
            ('keep', 'pos chips zenny'),
            ('do', 'hold LEFT 60; wait 30'),
            ('moved', 'pos', 0),
            # (the hold ran over both answers, and which it left off on is a matter of BN6's own count of frames)
            ('repeat', 'press LEFT; wait 20', 'choice=1/2', 3),
            ('repeat', 'press A; wait 40', 'chat=closed', 12),
            FREE,
            ('expect', 'zenny=14000'),
            ('expect', 'looksowned=129'),
            CLERK, SERVICES, *ORDER,
            FREE,
            ('expect', 'zenny=13000'),
            ('moved', 'chips', 1),
        ]),
    'no-then-order': dict(
        GUARDS="The palette question on No: nothing taken, nothing owned, and the counter sells a chip as before (issue #928).",
        START='CYBERWORLD_STATE_POS=1 room --dev zenny=20000',
        STEPS=ASTER + [
            CLERK, SERVICES, *COLORS, *ASK,
            ('keep', 'pos chips zenny'),
            ('do', 'hold LEFT 60; wait 30'),
            ('moved', 'pos', 0),
            ('do', 'press B; wait 20'),          # (B is No: the question's jump to its closing)
            ('repeat', 'press A; wait 40', 'chat=closed', 12),
            FREE,
            ('expect', 'zenny=20000'),
            ('expect', 'looksowned=1'),
            CLERK, SERVICES, *ORDER,
            FREE,
            ('expect', 'zenny=19000'),
            ('moved', 'chips', 1),
        ]),
}
