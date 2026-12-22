"""The rescue pack (docs/game/friend-duties/rescue-pack.md). Tab's Navi
sends a pack down to somebody too tired to walk home. What's packed
decides how far they get and what comes back up with it. MegaMan buys one
of the finds, once, whenever he quits in between."""

FLAG = 'CYBERWORLD_FRIENDS=1 CYBERWORLD_STATE_POS=1 '
DIVE = FLAG + '--scene emu --seed 2 --run-depth 4 --dev quiet,friends=10'
RICH = DIVE + ',zenny=5000'
GEAR = 'hp zenny bugfrags folder chips'
FREE = ('until', 'held=none', 600)
MEET = [('do', 'wait 190; mash B 400; wait 60'), ('repeat', 'mash B 65; wait 40', 'held=none', 30), FREE,
        ('expect', "duty~Tab's Navi"), ('keep', GEAR)]
ASKED = [('do', 'by patrol; wait 22; press A; wait 60'), ('repeat', 'press A; wait 40', 'choice=1/2', 14)]
YES = [('do', 'wait 30; press A; wait 30'), ('until', 'rescuepack~pack', 200), ('do', 'wait 20')]
# The first one lost walks in circles: stairs, wind, dark, a gap. On the
# shelf blanket, lamp, cake, rope over umbrella, radio, yarn.
ON = 'press A; wait 12; press A; wait 12'          # into the first place it fits
LIGHT = [('do', 'press DOWN; wait 8; ' + ON + '; ' + ON), ('expect', 'rescuepad~packed 2 free 3 worst 4')]
SEND = [('do', 'press START; wait 30'), ('expect', 'rescuepad~zone 2'), ('do', 'press A; wait 10'), ('until', 'rescuepack~walk', 400)]
OVER = [('until', 'dutystage=0', 2400), ('until', 'chat=open', 200)]
PICK = ('repeat', 'press A; wait 60', 'pick~friend', 25)
TAKEN = [('do', 'wait 30; press A; wait 60'), ('repeat', 'press A; wait 60', 'patrol~away', 25), FREE,
         ('moved', 'chips', 1), ('moved', 'zenny', -1300)]
SAVE = [('do', 'press START; wait 40; press UP; wait 10; press A; wait 60'), ('expect', 'chat=open'),
        ('repeat', 'press A; wait 20', 'chat=closed', 40), FREE]
CONTINUE = [('restart', FLAG + '--scene title --dev quiet'), ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=continue'), ('repeat', 'press A; wait 40', 'scene=emu')]
WIN = MEET + ASKED + YES + LIGHT + SEND + [('expect', 'rescueway~sits 0 finds 3 home 1')] + OVER

MANY = {
    'win': dict(
        GUARDS="Two things good for two places each, and three squares left for three finds. Quit on the card, CONTINUE, buy one of the same three, once.",
        START=RICH, STEPS=WIN + [PICK, ('keep', 'rescueprize'), ('same', 'chips zenny')] + CONTINUE + [
            ('until', 'chat=open', 1200), PICK, ('same', 'rescueprize chips zenny'),
        ] + TAKEN + [('expect', 'dutytimes~1 last 1'), ('keep', 'chips zenny')] + SAVE + CONTINUE + [
            ('until', 'patrol~away', 1200), ('do', 'wait 200'), FREE, ('expect', 'patrol~away'), ('same', 'chips zenny'),
        ]),
    'full': dict(
        GUARDS="Packed to the last square there's no room for the first find. Once the cake is eaten there's room for two.",
        START=RICH, STEPS=MEET + ASKED + YES + [
            ('do', 'press DOWN; wait 8; ' + ON + '; press UP; wait 8; press LEFT; wait 8; ' + ON + '; ' + ON + '; press DOWN; wait 8; ' + ON),
            ('expect', 'rescuepad~packed 4 free 0 worst 4'),
        ] + SEND + [('expect', 'rescueway~sits 0 finds 2 home 1')] + OVER + [('expect', 'rescueprize~2 chips'), ('expect', 'dutytimes~1 last 1')]),
    'short': dict(
        GUARDS="A ball of yarn is no lunch. They sit down three times, GutsMan gets them, and a BugFrag is all there is.",
        START=RICH, STEPS=MEET + ASKED + YES + [
            ('do', 'press DOWN; wait 8; press RIGHT; wait 8; press RIGHT; wait 8; ' + ON), ('expect', 'rescuepad~packed 1'),
        ] + SEND + [('expect', 'rescueway~sits 3'), ('expect', 'rescueway~home 0')] + OVER + [
            ('repeat', 'press A; wait 60', 'patrol~away', 25), FREE, ('same', 'chips zenny'), ('moved', 'bugfrags', 1),
            ('expect', 'dutytimes~0 last 2'),
        ]),
    'decline': dict(
        GUARDS="B at the question, and B on the empty pack. They can be asked again each time and nothing is spent.",
        START=RICH, STEPS=MEET + ASKED + [('do', 'wait 30; press B; wait 75'), FREE, ('expect', 'patrol~duty')] + ASKED + YES + [
            ('do', ON + '; press B; wait 12'), ('expect', 'rescuepad~packed 0'),
            ('do', 'press B; wait 20; press B; wait 40'), ('expect', 'dutystage=0'), FREE, ('expect', 'patrol~duty'),
        ] + ASKED + YES + LIGHT + [('same', GEAR)]),
    'kept': dict(
        GUARDS="B on the finds leaves them with Tab's Navi. They're still there when he asks again, and he pays once.",
        START=RICH, STEPS=WIN + [PICK, ('do', 'wait 30; press B; wait 60'), FREE, ('expect', 'patrol~duty'), ('same', 'chips zenny'),
            ('do', 'by patrol; wait 22; press A; wait 60'), PICK] + TAKEN),
    'poor': dict(
        GUARDS="A purse too light still sees the walk and keeps its Zenny. The finds wait, and so does the pick.",
        START=DIVE + ',zenny=1200', STEPS=WIN + [
            ('repeat', 'press A; wait 60', 'chat=closed', 25), FREE, ('expect', 'patrol~duty'), ('same', GEAR),
            ('do', 'by patrol; wait 22; press A; wait 60'), ('expect', 'chat=open'), ('repeat', 'press A; wait 60', 'chat=closed', 25),
            FREE, ('expect', 'patrol~duty'), ('same', GEAR),
        ]),
}
