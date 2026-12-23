"""The rescue pack (docs/game/friend-duties/rescue-pack.md). Somebody is
too tired to walk home and Tab's Navi sends them a box. Everything has to
go in, no sticker broken, and Lan's Beat flies it over. Up to three calls
come in. MegaMan buys one of the chips Beat brings back, once, whenever he
quits in between."""

FLAG = 'CYBERWORLD_FRIENDS=1 CYBERWORLD_STATE_POS=1 '
DIVE = FLAG + '--scene emu --seed 2 --run-depth 4 --dev quiet,friends='
# (11: Tab's Navi has his ideas at once, and SELECT packs the box)
RICH, HELPED = DIVE + '10,zenny=9000', DIVE + '11,zenny=9000'
GEAR = 'hp zenny bugfrags folder chips'
FREE = ('until', 'held=none', 600)
MEET = [('do', 'wait 190; mash B 400; wait 60'), ('repeat', 'mash B 65; wait 40', 'held=none', 30), FREE,
        ('expect', "duty~Tab's Navi"), ('keep', GEAR)]
ASKED = [('do', 'by patrol; wait 22; press A; wait 60'), ('repeat', 'press A; wait 40', 'choice=1/2', 14)]
YES = [('do', 'wait 30; press A; wait 30'), ('until', 'rescuepack~pack', 400)]


def pad(keys):
    return ('do', '; '.join(f'press {key}; wait 12' for key in keys.split()) + '; wait 12')


# The first one lost walks in circles. In their box a sign that stays
# upright, a teddy, and tea that can't lie beside the ice pop.
FIRST = ('expect', 'rescuebox~4 by 3 socket 12 things 4')
BY_HAND = [FIRST, pad('A RIGHT UP A LEFT A R LEFT LEFT UP A LEFT A A A A'), ('expect', 'rescuepack~ready')]
IDEAS = ('repeat', 'press SELECT; wait 30', 'rescuepack~ready', 12)
# Lan jacks Beat in, the box flies, and Beat is back with a chip.
FLOWN = [('do', 'wait 30; press A; wait 10'), ('until', 'rescuepack~there', 600), ('repeat', 'wait 70; press A', 'rescuepack~back', 6)]
RINGS = ('until', 'rescuepack~ring', 300)
NEXT = [RINGS, ('do', 'wait 30; press A; wait 60; press A; wait 30'), ('until', 'rescuepack~pack', 400)]
OVER = [('until', 'dutystage=0', 900), ('until', 'chat=open', 300)]
PICK = ('repeat', 'press A; wait 60', 'pick~friend', 25)
SAVE = [('do', 'press START; wait 40; press UP; wait 10; press A; wait 60'), ('expect', 'chat=open'),
        ('repeat', 'press A; wait 20', 'chat=closed', 40), FREE]
CONTINUE = [('restart', FLAG + '--scene title --dev quiet'), ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=continue'), ('repeat', 'press A; wait 40', 'scene=emu')]
ONE = MEET + ASKED + YES + BY_HAND + FLOWN + [RINGS, ('expect', 'rescuepack~call 2 of 3 sent 1'), ('do', 'wait 30; press B; wait 20')] + OVER


def taken(price):
    return [('do', 'wait 30; press A; wait 60'), ('repeat', 'press A; wait 60', 'patrol~away', 25), FREE,
            ('moved', 'chips', 1), ('moved', 'zenny', -price)]


MANY = {
    'win': dict(
        GUARDS="Three boxes with Tab's Navi's ideas: three chips to choose from, a third off. Quit on the card, CONTINUE, buy one of the same three, once.",
        START=HELPED, STEPS=MEET + ASKED + YES + [FIRST, IDEAS] + FLOWN + NEXT + [IDEAS] + FLOWN + NEXT + [IDEAS] + FLOWN + OVER + [
            ('expect', 'rescueprize~3 chips'), ('expect', 'emblems~[Express delivery]'), PICK, ('keep', 'rescueprize'), ('same', 'chips zenny'),
        ] + CONTINUE + [('until', 'chat=open', 1200), PICK, ('same', 'rescueprize chips zenny')] + taken(1300) + [
            ('expect', 'dutytimes~1 last 1'), ('keep', 'chips zenny'),
        ] + SAVE + CONTINUE + [('until', 'patrol~away', 1200), ('do', 'wait 200'), FREE, ('expect', 'patrol~away'), ('same', 'chips zenny')]),
    'one-box': dict(
        GUARDS="Packed by hand without an idea, then B as the phone rings again: one chip at a dealer's price.",
        START=RICH, STEPS=ONE + [('expect', 'rescueprize~1 chips'), ('expect', 'emblems!~[Express delivery]'), PICK] + taken(2000) + [('expect', 'dutytimes~1 last 1')]),
    'minds': dict(
        GUARDS="Hot beside cold is one mark and the box stays open. The sign won't turn, what's in the way hops back, and then it all fits.",
        START=RICH, STEPS=MEET + ASKED + YES + [
            pad('RIGHT A A LEFT LEFT A A A L A A R A'), ('expect', 'rescuepad~in 4 clashes 1'), ('expect', 'rescuepack~pack'), ('expect', 'rescuesays~MELTING'),
            pad('RIGHT L'), ('expect', 'rescuething~0 is 23 turn 0 lies 2'), ('expect', 'rescuesays~UP! UP'), pad('A'), ('expect', 'rescuepad~in 4 clashes 1'),
            pad('LEFT UP A RIGHT RIGHT A'), ('expect', 'rescuepad~in 3 clashes 0'), pad('A A'), ('expect', 'rescuepack~ready'),
        ]),
    'decline': dict(
        GUARDS="B at the question, and B over a box he never sent. They can be asked again each time, the same box is there and nothing is spent.",
        START=RICH, STEPS=MEET + ASKED + [('do', 'wait 30; press B; wait 75'), FREE, ('expect', 'patrol~duty')] + ASKED + YES + [
            pad('A A'), ('expect', 'rescuepad~in 1'), ('do', 'press B; wait 20'), ('expect', 'dutystage=1'), ('do', 'press B; wait 60'),
            ('expect', 'dutystage=0'), FREE, ('expect', 'patrol~duty'),
        ] + ASKED + YES + BY_HAND + [('same', GEAR)]),
    'quit': dict(
        GUARDS="A quit over an open box: after CONTINUE they ask again, and it's the same box with nothing in it.",
        START=RICH, STEPS=MEET + ASKED + YES + [pad('A A'), ('expect', 'rescuepad~in 1'), ('keep', 'rescuebox')] + CONTINUE + [
            ('until', 'patrol~duty', 1200), FREE,
        ] + ASKED + YES + [('same', 'rescuebox'), ('expect', 'rescuepad~in 0')] + BY_HAND + [('same', GEAR)]),
    'kept': dict(
        GUARDS="B on the chips leaves them with Tab's Navi. They're still there when he asks again, and he pays once.",
        START=RICH, STEPS=ONE + [PICK, ('do', 'wait 30; press B; wait 60'), FREE, ('expect', 'patrol~duty'), ('same', 'chips zenny'),
            ('do', 'by patrol; wait 22; press A; wait 60'), PICK] + taken(2000)),
    'poor': dict(
        GUARDS="A purse too light still sends the box and keeps its Zenny. The chip waits, and so does the pick.",
        START=DIVE + '10,zenny=1200', STEPS=ONE + [
            ('repeat', 'press A; wait 60', 'chat=closed', 25), FREE, ('expect', 'patrol~duty'), ('same', GEAR),
            ('do', 'by patrol; wait 22; press A; wait 60'), ('expect', 'chat=open'), ('repeat', 'press A; wait 60', 'chat=closed', 25),
            FREE, ('expect', 'patrol~duty'), ('same', GEAR),
        ]),
}
