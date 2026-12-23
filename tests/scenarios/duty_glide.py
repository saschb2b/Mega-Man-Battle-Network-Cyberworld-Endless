"""Yai and Glide's way home (docs/game/friend-duties/the-way-home.md).
MegaMan puts Glide's signs up at the forks of Yai's map and a group of
lost Navis walks home by them. A quit before they are home is a fresh
try. After it a CONTINUE picks up at their words, and Yai's marks and the
player's own signs are there once and for this act alone."""

FLAG = 'CYBERWORLD_FRIENDS=1 CYBERWORLD_STATE_POS=1 '
# (every player has the three games, and the layer they make together)
ALL = ('bn4', 'bn5')
FREE = ('until', 'held=none', 600)
PAGED = ('repeat', 'press A; wait 20', 'chat=closed', 60)
# (B closes whatever the arrival has to say. A would talk to whoever stands there.)
MEET = [('do', 'wait 190; mash B 400; wait 60'), ('repeat', 'mash B 65; wait 40', 'held=none', 30), FREE]
RESUME = [
    ('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
]
CONTINUE = [('restart', FLAG + '--scene title --dev quiet')] + RESUME
GEAR = 'hp zenny bugfrags folder chips battles viruses'


def dive(seed, depth=4):
    return f'{FLAG}--scene emu --seed {seed} --run-depth {depth} --dev quiet,friends=8'


ASKED = [('do', 'by patrol; wait 22; press A; wait 40'), ('repeat', 'press A; wait 40', 'choice=1/2', 25)]
YES = [('do', 'wait 40; press A; wait 10'), ('until', 'dutystage=1', 300), ('do', 'wait 60')]
OPEN = MEET + [('expect', 'duty=Glide project 7'), ('keep', GEAR)] + ASKED + YES
# Seed 4's layer has two forks, and the brothers always turn right: a sign on each.
FIRST, SECOND = 'press A; wait 30', 'press DOWN; wait 14; press A; wait 30'
GO = [('do', 'press START; wait 20'), ('expect', 'wayhome~phase 1')]
HOME = [('until', 'wayhome~phase 4', 1500)]
STUCK = [('until', 'wayhome~phase 2', 1500), ('until', 'wayhome~phase 0', 600), ('do', 'wait 40')]
# START twice: Glide still has a sign in his hands and says so first.
ANYWAY = [('do', 'press START; wait 20'), ('expect', 'wayhome~phase 0'), ('do', 'press START; wait 20'), ('expect', 'wayhome~phase 1')]
THANKED = [('until', 'dutystage=0', 600), ('until', 'chat=open', 300), PAGED, ('until', 'patrol~away', 600), FREE]
MARKED = [('expect', 'wayafter~marked 1 opened 1'), ('expect', 'wayafter~signs 2')]

MANY = {
    'home': dict(
        GUARDS="Everybody home on the first walk: Yai marks this layer and tells what is inside, once. "
               "A quit before the walk is a fresh try, after it CONTINUE is there for the thanks.",
        START=dive(4), NEEDS=ALL, STEPS=OPEN + [
            ('expect', 'wayhome~group 1 signs 2 left 2 walks 0'), ('expect', 'wayafter~marked 0'),
            ('do', FIRST), ('expect', 'wayhome~left 1'),
        ] + CONTINUE + [('until', 'patrol~duty', 1200), FREE, ('same', GEAR), ('expect', 'wayafter~marked 0')] + ASKED + YES + [
            ('expect', 'wayhome~left 2 walks 0'), ('do', FIRST + '; ' + SECOND), ('expect', 'wayhome~left 0'),
        ] + GO + HOME + [
            ('expect', 'wayhome~end 0 in 2 of 2'), ('until', 'dutystage=0', 600), ('expect', 'emblems~[First try]'), ('until', 'chat=open', 300),
        ] + CONTINUE + [
            ('until', 'chat=open', 1200), PAGED, ('until', 'patrol~away', 600), FREE,
            ('expect', 'dutytimes=1 last 1 news 1'), ('same', GEAR),
        ] + MARKED + CONTINUE + [('until', 'patrol~away', 1200), FREE, ('expect', 'dutytimes=1 last 1 news 1'), ('same', GEAR)] + MARKED),
    'short': dict(
        GUARDS="Three walks and nobody home: GutsMan fetches them, and Yai marks this one layer without a word about what is inside.",
        START=dive(4), NEEDS=ALL, STEPS=OPEN + ANYWAY + STUCK + [('expect', 'wayhome~walks 1')] + ANYWAY + STUCK + [('expect', 'wayhome~walks 2')] + ANYWAY + [
            ('until', 'wayhome~phase 5', 1500),
        ] + THANKED + [
            ('expect', 'dutytimes=0 last 2 news 2'), ('same', GEAR), ('expect', 'wayafter~marked 1 opened 0'), ('expect', 'wayafter~signs 0'),
        ]),
    'later': dict(
        GUARDS="B at the question and B twice over the map leave everything as it was. The signs he had up are still there when he asks again.",
        START=dive(4), NEEDS=ALL, STEPS=MEET + [('keep', GEAR)] + ASKED + [('do', 'wait 40; press B; wait 60'), FREE, ('expect', 'patrol~duty'), ('same', GEAR)]
        + ASKED + YES + [
            ('do', FIRST), ('expect', 'wayhome~left 1'), ('do', 'press DOWN; wait 14; press B; wait 20'), ('expect', 'dutystage=1'),
            ('do', 'press B; wait 20'), ('until', 'dutystage=0', 300), ('do', 'wait 30'), FREE, ('same', GEAR), ('expect', 'patrol~duty'),
        ] + ASKED + YES + [('expect', 'wayhome~left 1 walks 0'), ('do', FIRST)] + GO + HOME),
    'rules': dict(
        GUARDS="Everybody walks the way the puzzle was made for: one sign short they miss it, with the second one they are home.",
        START=dive(4), NEEDS=ALL, STEPS=OPEN + [('do', FIRST)] + ANYWAY + [('until', 'wayhome~phase 2', 1500), ('expect', 'wayhome~in 0 of 2')]
        + [('until', 'wayhome~phase 0', 600), ('do', 'wait 40; ' + SECOND)] + GO + HOME + [('expect', 'wayhome~walks 1 end 0 in 2 of 2')]
        + THANKED + [('expect', 'emblems!~[First try]'), ('expect', 'wayafter~marked 1 opened 0'), ('expect', 'wayafter~signs 2')]),
}
