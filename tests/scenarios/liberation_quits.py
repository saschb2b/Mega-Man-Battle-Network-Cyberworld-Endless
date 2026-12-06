"""A quit at each kind of step a dark layer's board takes, then CONTINUE
(docs/game/liberation/building/polish.md, the polish pass's quits): the
Darkloids' phase, a BonusPanel's roulette, Major Hit before its blow, the
team's pick, a liberation's battle, a teammate in play, the board won (its SUCCESS! and its prize).
What the board keeps (`run.lib`, liberation_save.c) comes back, and play
goes on from it to the next move. With BN5's ROM beside BN6's, as a player
with both meets a board: BN5's own look, pieces and team."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from liberation_board import BRIEFED, KEPT, RESULT, Course  # noqa: E402

MANY = {}

# (seed 5's act 2 board with BN5's: two DarkHoles, a BigBrute each, ShadeMan, par 9)
BOARD = '--scene emu --seed 5 --run-depth 5 --dev dark'
# The game quit as a player quits it, then CONTINUE from the title
QUIT = [
    ('restart', '--scene title'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
]


def scene(name, guards, start, steps):
    MANY[name] = dict(GUARDS=' '.join(guards.split()), START=start, STEPS=list(steps), NEEDS=('bn5',))


# ---- the Darkloids' phase ----

c = Course()
c.passed('dark').add(('do', 'wait 30'), ('expect', 'side=darkloids'), ('keep', KEPT))
scene('darkloids', """A quit in the Darkloids' phase, under its banner or the Darkloid's entrance: CONTINUE brings the board back
      as kept, the phase played to its end, and the next phase begins with MegaMan's move.""",
      BOARD, c.steps + QUIT + [('repeat', 'press A; wait 20', 'board=move', 120), ('expect', 'boardphase=2'), ('expect', 'side=player'),
                               ('expect', 'inplay=MegaMan')])

# ---- a BonusPanel's roulette ----

c = Course(('keep', 'bonuspanels orderpoints hp'))
c.command('bonus').add(('expect', 'takes=yes'), ('do', 'press A; wait 10'), ('repeat', 'press A; wait 20', 'board=bonus', 20),
                       ('repeat', 'wait 4', 'roulette~', 200))
scene('roulette', """A quit while a BonusPanel's roulette spins: CONTINUE brings the board back with the BonusPanel still to be
      taken (its gift not given, nothing spent), and MegaMan's move.""",
      BOARD, c.steps + QUIT + [('until', 'board=move', 2400), ('same', 'bonuspanels orderpoints'), ('expect', 'boardphase=1'),
                               ('expect', 'mate0~inplay')])

# ---- Major Hit, stopped on and not yet struck ----

c = Course(('keep', 'bonuspanels orderpoints guardians'))
c.command('bonus').add(('expect', 'takes=yes'), ('do', 'press A; wait 10'), ('repeat', 'press A; wait 20', 'board=bonus', 20),
                       ('until', 'roulette~', 600), ('repeat', 'wait 1', 'roulette=hit', 40),
                       ('do', 'press A'), ('until', 'bonus=hit', 300), ('expect', 'guardians=2'))
scene('major-hit', """A quit between the roulette stopping on Major Hit and its blow (MegaMan's line of it, the camera on its way
      to the guardian): CONTINUE brings the board back with the blow struck, the nearest guardian deleted and the
      BonusPanel spent (the blow was lost: the panel spent and the guardian standing).""",
      BOARD, c.steps + QUIT + [('until', 'board=move', 2400), ('moved', 'bonuspanels', -1), ('same', 'orderpoints'),
                               ('moved', 'guardians', -1), ('expect', 'boardphase=1')])

# ---- the team's pick ----

scene('pick', """A quit at the team's pick on arrival: CONTINUE asks it again, and the board begins with the team picked.""",
      BOARD + ',souls=3', [('until', 'board=pick', 1500), ('do', 'press UP; press UP; press A'), ('expect', 'teampick=Colonel')] + QUIT + [
          ('until', 'board=pick', 2400), ('do', 'press START; wait 10')] + BRIEFED + [('expect', 'mate1~'), ('expect', 'boardphase=1')])

# ---- a liberation's battle ----

c = Course(('keep', 'freed darkpanels orderpoints'))
c.command('dark').take().add(('do', 'wait 60'), ('expect', 'screen=battle'))
scene('battle', """A quit in a liberation's battle: CONTINUE brings the board back on MegaMan's move in the same phase, the panel
      still dark (the battle not fought), nothing taken.""",
      BOARD, c.steps + QUIT + [('repeat', 'press A; wait 20', 'board=move', 120), ('same', 'freed darkpanels orderpoints'),
                               ('expect', 'boardphase=1')])

# ---- a teammate in play ----

c = Course(('expect', 'mate1~Colonel'), ('do', 'press R; wait 10'), ('repeat', 'press A; wait 20', 'inplay=Colonel', 40),
           ('repeat', 'press A; wait 20', 'board=move', 40), ('do', 'board dark; wait 4'), ('keep', KEPT))
scene('teammate', """A quit with Colonel in play: CONTINUE brings him back in play where he stood, MegaMan's turn as it was.""",
      BOARD + ',souls=1', c.steps + QUIT + [('until', 'board=move', 2400), ('same', KEPT), ('expect', 'inplay=Colonel'),
                                            ('expect', 'mate1~inplay')])

# ---- the board won ----


c = Course()
c.bonus()
for _ in range(6):
    c.command('next').take().win(1).paged()
c.command('next', 'ring').take().win(1).paged()
c.command('darkloid').take().win(1).add(RESULT, ('until', 'board=clear|board=talk|board=prize', 600), ('keep', 'zenny'))
scene('cleared', """A quit as the board is won, under its SUCCESS! or the tally: CONTINUE brings the board back won, the prize given
      once and the exit open.""",
      BOARD + ',god', c.steps + QUIT + [('repeat', 'press A; wait 20', 'board=done', 80), ('expect', 'boardexit=open'),
                                        ('expect', 'darkloid~deleted')])
