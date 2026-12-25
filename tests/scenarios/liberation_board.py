"""A dark layer's board with BN6's ROM alone (docs/game/liberation/): its
opening, each command and what it leaves on the board, the Darkloids'
phase, the board cleared and its prize, a CONTINUE on it, its special
route. MegaMan is stood beside a panel by the `board` dev step (the
nearest of a kind his walk reaches) and takes his command by the pad; a
battle is ended from the dev menu's "Win this battle", so BN6's own loop
ends it in the turn the scenario names (docs/devtools/scenarios.md, A dark
layer's board)."""

# (seed 5's act 2 board: 2 DarkHoles, a BigBrute on each, two BonusPanels on
# the way, par 20)
DARK = '--scene emu --seed 5 --run-depth 5 --dev dark'
# (seed 14's act 2 board: a guardian beside a clean panel, where seed 5's both stand in the dark round their DarkHoles)
GUARDED = '--scene emu --seed 14 --run-depth 5 --dev dark'
# (seed 9's act 2 board: two clean panels that meet at a corner alone, both panels beside it dark)
CORNERED = '--scene emu --seed 9 --run-depth 5 --dev dark'
# (seed 7's act 2 offers a dark layer by its seed; a run begun on its second layer stands on it by the dev switch)
OWN = '--scene emu --seed 7 --run-depth 5 --dev dark'
# (... and begun on its first layer it is chosen there, the exit pad's second row: docs/game/ways-on.md)
CHOSEN = '--scene emu --seed 7 --run-depth 4 --dev quiet'
# (seed 1's act 5 board: trap panels, from act 5)
ACT5 = '--scene emu --seed 1 --run-depth 14 --dev dark'
# (seed 4's act 5 board: a Bladia whose first step darkens a clean panel beside one MegaMan walks)
BLADIA = '--scene emu --seed 4 --run-depth 14 --dev dark,god'
# (seed 2's act 3 board: a sealed region, its key and its route.
# CYBERWORLD_AUTOPILOT_ROUTE: `board next` goes for the key, then the route)
ACT3 = 'CYBERWORLD_AUTOPILOT_ROUTE=1 --scene emu --seed 2 --run-depth 8 --dev dark,god'

# The briefing paged, to MegaMan's first move
BRIEFED = [
    ('until', 'board=talk', 1200),
    ('repeat', 'press A; wait 20', 'board=move', 40),
]
# The Custom screen left by OK with no chip chosen (START goes to OK; in
# the fight START pauses and the next one goes on, so it is pressed until
# the gauge runs)
OK = ('repeat', 'press START; wait 10; press A; wait 50', 'custom>0', 10)
# A battle's end paged (its banner, RESULT), to the board
RESULT = ('repeat', 'mash A 60', 'screen=map', 40)
# ... then the board's words and the Darkloids' phase, to the next move
PAGED = [RESULT, ('repeat', 'press A; wait 20', 'board=move|board=done', 60)]
# The Darkloids' phase paged, to the next move
PHASED = ('repeat', 'press A; wait 20', 'board=move', 60)
# The prize given and the exit's word said
PRIZED = ('repeat', 'press A; wait 20', 'board=done', 60)
# ... or act 3's layer already left for the next (seed 2's board as now made leaves it before the words' end is seen)
LEFT = ('repeat', 'press A; wait 20', 'board=done|layer=9', 60)
# What a CONTINUE must bring back of a board
KEPT = 'layer area boardphase par orderpoints darkpanels freed items bonuspanels darkholes guardians unit1 unit2 darkloidhp hp zenny'
CONTINUED = [
    ('restart', '--scene title'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'board=move', 2400),
    ('same', KEPT),
]


class Course:
    """A scenario's steps, built: the dev menu's cursor stays on the row it
    last took, so the first win walks it there and the next only press A."""

    def __init__(self, *steps):
        self.steps = list(BRIEFED) + list(steps)
        self.won = False

    def add(self, *steps):
        self.steps += steps
        return self

    def command(self, kind, faces=None, down=0):
        """The Navi in play beside the nearest panel of `kind` (facing
        `faces`, where the kind's name is not what he faces), his window
        opened on it, the cursor `down` rows down."""
        faced = f'faces={faces or kind}' if faces or kind != 'next' else 'faces!=clean'
        self.add(('do', f'board {kind}; wait 4'), ('expect', faced), ('repeat', 'press A; wait 10', 'board=menu', 4))
        if down:
            self.add(('do', '; '.join(['press DOWN'] * down)))
        return self

    def bonus(self):
        """The nearest BonusPanel freed (no battle, no action spent), its gift paged."""
        return self.command('bonus').add(('expect', 'takes=yes'), ('do', 'press A; wait 10'), ('repeat', 'press A; wait 20', 'board=move', 40))

    def take(self):
        """The command under the cursor taken, to its battle's first Custom screen."""
        return self.add(('expect', 'takes=yes'), ('do', 'press A; wait 10'), ('until', 'turn>=1', 900), ('expect', 'rules=liberation'))

    def win(self, turn=1, first=()):
        """The battle won in turn `turn`: the Custom screens before it left
        by OK (`first`: steps once the first turn's fight runs), then the
        enemies deleted."""
        for t in range(1, turn + 1):
            self.add(('until', f'turn={t}', 1500), OK, *(first if t == 1 else ()))
        walk = '' if self.won else 'press DOWN; press DOWN; press DOWN; press DOWN; '
        self.won = True
        return self.add(('do', f'hold SELECT 4; hold SELECT+R 4; wait 6; {walk}press A; wait 6'), ('expect', 'screen=battle'))

    def time_up(self, each=()):
        """The battle left to its third turn's end (`each`: steps in each turn's fight)."""
        for t in (1, 2, 3):
            self.add(('until', f'turn={t}', 1500), OK, *each)
        return self

    def paged(self):
        return self.add(*PAGED)

    def passed(self, kind):
        """Pass taken beside the nearest `kind` (the window opens where a
        command can be taken), to the Darkloids' phase."""
        return self.command(kind, down=2).add(('expect', 'command=Pass'), ('expect', 'takes=yes'), ('do', 'press A; wait 10'),
                                              ('until', 'side=darkloids', 600))


MANY = {}


def scene(name, guards, start, steps):
    MANY[name] = dict(GUARDS=' '.join(guards.split()), START=start, STEPS=list(steps))


# ---- the board begun ----

scene('opens', """A dark layer entered: Lan's briefing, then the board under way: MegaMan's phase 1, three Order Points,
      every DarkHole, guardian and the Darkloid standing, the exit shut, and no random battle on its floor.""", DARK, [
    ('expect', 'layer=5'),
    ('expect', 'board=opening'),
    ('until', 'board=talk', 1200),
    ('expect', 'chat=open'),
    ('expect', 'boardexit=shut'),
    ('repeat', 'press A; wait 20', 'board=move', 40),
    ('expect', 'side=player'), ('expect', 'boardphase=1'), ('expect', 'orderpoints=3'),
    ('expect', 'freed=0'), ('expect', 'darkholes=2'), ('expect', 'guardians=2'),
    # (no item panel the only way on: issue #1023, docs/game/liberation/generator.md, Guarantees)
    ('expect', 'onlyway=0'),
    ('expect', 'darkloid~standing'), ('expect', 'prize=pending'), ('expect', 'boardexit=shut'),
    ('expect', 'inplay=MegaMan'), ('expect', 'lastfight=none'),
    # (a walk up and down its first way)
    ('do', 'hold DOWN+RIGHT 120; hold UP+LEFT 120; hold DOWN+RIGHT 120; hold UP+LEFT 120'),
    ('expect', 'screen=map'), ('expect', 'board=move'), ('expect', 'boardphase=1'),
])

scene('own-seed', """A dark layer by the run's own seed, no dev switch for it: seed 7's act 2 offers one, its row is taken at
      the act's first exit pad, and its board begins.""", CHOSEN, [
    ('do', 'wait 150; mash A 400; wait 30; by exit; wait 2'), ('until', 'ways=up', 300), ('expect', 'waykinds=line dark'),
    ('do', 'press DOWN; wait 10'), ('until', 'wayready=yes', 200), ('repeat', 'press A; wait 30', 'ways=none', 10),
    ('until', 'layer=5', 900),
] + BRIEFED + [('expect', 'layer=5'), ('expect', 'boardphase=1'), ('expect', 'darkholes>0')])

scene('switched-off', """Liberation switched off in the run's setup (EXTRAS; --setup's OFF bit 1): the act offers no dark layer,
      the Undernet's row in its place.""", CHOSEN + ' --setup endless,0,0,0,0,1', [
    ('do', 'wait 150; mash A 400; wait 30; by exit; wait 2'), ('until', 'ways=up', 300), ('expect', 'waykinds=line undernet'),
])
scene('switched-off/dev-dark', """Liberation switched off in the run's setup: --dev dark makes no dark layer either.""",
      DARK + ' --setup endless,0,0,0,0,1', [('expect', 'layer=5'), ('expect', 'board=none')])

scene('fence', """The dark panels are fenced: MegaMan beside one, the pad held each way in turn, gets no further than
      its rim.""", DARK, BRIEFED + [
    step for way in ('DOWN+RIGHT', 'DOWN+LEFT', 'UP+LEFT', 'UP+RIGHT')
    for step in (('do', f'board dark; wait 4; hold {way} 60'), ('expect', 'under=clean|under=bonus|under=rim'), ('expect', 'board=move'))
])

scene('fence/corner', """Two clean panels that meet at a corner alone, the panels beside it dark, are no way from the one to the
      other, as in BN5: MegaMan on the one, the pad held at the other, on foot and running, stays on his panel (he slid
      round the dark panels' corners and past them).""", CORNERED, BRIEFED + [
    ('do', 'board corner; wait 4'), ('expect', 'corner!=none'), ('keep', 'stands'),
    ('do', 'hold AHEAD 60'), ('same', 'stands'), ('expect', 'under=clean|under=rim'),
    ('do', 'board corner; wait 4; hold AHEAD+B 60'), ('same', 'stands'), ('expect', 'under=clean|under=rim'),
])

scene('fence/bladia', """A clean panel a Bladia darkens, stepping onto it, is fenced from then on: MegaMan beside it, the pad held at
      it, stops at its edge (no wall stood round a panel that was clean as the board was made, and he walked over it,
      the Bladia on it).""", BLADIA, Course().passed('dark').add(
    PHASED, ('do', 'board guardian; wait 4'), ('expect', 'faces=guardian'), ('do', 'hold AHEAD 40'), ('expect', 'under=clean|under=rim'),
    ('do', 'board guardian; wait 4; hold AHEAD+B 20'), ('expect', 'under=clean|under=rim')).steps)

# (seed 4's act 2 board with ChargeMan, BombLiberation's flier on BN6's ROM alone: a BigBrute whose one walked side is its
# right, where BN6's walls, 8 units a cell on panels of 32, let him 4 into the guardian's panel; its DarkHole behind it)
BOMBER = '--scene emu --seed 4 --run-depth 5 --dev dark,god --setup endless,0,0,0,5,0'
scene('fence/guardian', """A flier pressed into a guardian stands on his own panel still and faces the guardian: Liberation takes
      it, BombLiberation is not to be had (he was taken for standing on the guardian's panel, bombed it lit from under
      it, and the guardian stood in the way for good: no Navi pressed into it faced it, and it had no dark panel to
      step to; before that Liberation took the DarkHole behind its back).""", BOMBER, Course(
    ('do', 'press R; wait 10'), ('repeat', 'press A; wait 20', 'inplay=ChargeMan', 40), ('repeat', 'press A; wait 20', 'board=move', 40),
    ('do', 'board guardian; wait 4'), ('expect', 'faces=guardian'), ('keep', 'stands freed orderpoints guardians'),
    ('do', 'hold AHEAD 40; wait 4'), ('expect', 'under=rim'), ('same', 'stands'), ('expect', 'faces=guardian'),
    ('do', 'press A; wait 10'), ('expect', 'command=Liberation'), ('expect', 'takes=yes'),
    ('do', 'press DOWN; wait 4'), ('expect', 'command=BombLiberation'), ('expect', 'takes=no'),
    ('do', 'press A; wait 30'), ('same', 'freed orderpoints guardians')).steps)

for side, seed in (('right', 1), ('above', 5)):
    scene(f'fence/bonus-{side}', f"""A BonusPanel walked up to from its {side}, the pad held at it: MegaMan stands before it still, and A opens
          the window on it (he was taken for standing on it, facing past it, and A did nothing).""",
          f'--scene emu --seed {seed} --run-depth 5 --dev dark', BRIEFED + [
              ('do', 'board bonus; wait 4'), ('expect', 'faces=bonus'), ('keep', 'stands'),
              ('do', 'hold AHEAD 40; wait 4'), ('same', 'stands'), ('expect', 'faces=bonus'), ('expect', 'under=rim'),
              ('do', 'press A; wait 10'), ('expect', 'command=Liberation'), ('expect', 'takes=yes')])

for side, seed, slide, back, faced in (('right', 16, 'LEFT', 'UP+LEFT', 'item'), ('above', 7, 'DOWN', 'DOWN+LEFT', 'dark')):
    scene(f'fence/slid-{side}', f"""MegaMan pressed into the dark from its {side}, slid along it to the next clean panel: he stands on that one,
          and A opens the window on the panel before him (he was still taken for standing where he had pressed in, faced
          nothing, and A did nothing).""",
          f'--scene emu --seed {seed} --run-depth 5 --dev dark', BRIEFED + [
              ('do', f'board dark; wait 4; hold AHEAD 24; wait 2; hold {slide} 34; wait 2; hold {back} 2; wait 4'),
              ('expect', f'faces={faced}'), ('expect', 'under=rim'),
              ('do', 'press A; wait 10'), ('expect', 'command=Liberation'), ('expect', 'takes=yes')])

scene('shown', """With BN6's ROM alone the board shows: its dark panels the floor recoloured, the panel MegaMan faces lit
      (the recolouring read BN6's scroll as wrapping at 512, and drew eight layers of nine 256 pixels off or not at
      all); every box of words it draws holds its longest words clear of its frame (the stakes' third line
      once stood on the frame).""", DARK, BRIEFED + [
    ('do', 'board dark; wait 4'), ('expect', 'faces=dark'), ('expect', 'darkshown>1000'), ('expect', 'facedshown>500'),
    ('expect', 'boxes=ok'),
])


# ---- Liberation ----

def liberate(turn, *after, start=DARK):
    c = Course(('keep', 'freed boardphase darkpanels zenny'))
    c.command('dark').add(('expect', 'command=Liberation')).take().add(('expect', 'fights=panel'))
    if turn:
        c.win(turn)
    else:
        c.time_up()
    return start, c.paged().add(*after).steps


scene('liberate/won', """Liberation on a dark panel, its battle won in the second turn: that panel freed and no other, the
      Darkloids' phase, then phase 2.""", *liberate(
    2, ('expect', 'lastfight=won'), ('moved', 'freed', 1), ('moved', 'darkpanels', -1), ('moved', 'boardphase', 1), ('expect', 'side=player')))
scene('liberate/one-turn', """Liberation won in its first turn (1 TURN LIBERATE!): the dark panels round it are swept
      too.""", *liberate(1, ('expect', 'lastfight=oneturn'), ('expect', 'freed>1'), ('moved', 'boardphase', 1)))
scene('liberate/time-up', """Liberation not won by its third turn's end (TIME UP!, LIBERATE FAILED!): the panel dark still,
      no reward, the phase spent; and the fight stood still under both banners (issue #794: it ran on, its foes
      moving and hitting, for the 120 frames they show).""", *liberate(
    0, ('expect', 'lastfight=timeup'), ('expect', 'foughton=0'), ('moved', 'freed', 0), ('moved', 'darkpanels', 0), ('moved', 'zenny', 0), ('moved', 'boardphase', 1),
    start=DARK + ',god'))

c = Course(('keep', 'guardians deleted freed'))
c.command('guardian').take().add(('expect', 'fights=guardian')).win(2)
c.add(RESULT, ('until', 'side=darkloids', 600), ('moved', 'guardians', -1), ('moved', 'deleted', 1), ('moved', 'freed', 1),
      PHASED, ('moved', 'guardians', 0), ('expect', 'darkholes=2'))
scene('guardian', """A DarkHole's guardian fought and deleted: his panel freed; his DarkHole standing, he is back beside it at
      the Darkloids' phase's end.""", GUARDED + ',god', c.steps)

c = Course()
c.bonus()
c.bonus()
c.command('next').take().win(1).paged()
c.add(('keep', 'darkholes closed guardians freed'))
c.command('darkhole').take().add(('expect', 'fights=darkhole')).win(2).paged()
c.add(('moved', 'darkholes', -1), ('moved', 'closed', 1), ('moved', 'guardians', -1), ('expect', 'lastfight=won'))
scene('darkhole', """A DarkHole closed: the way to it opened by a one-turn win (the board's two BonusPanels first, then
      the autopilot's panel), then its own battle: the hole gone and its guardian with it.""", DARK + ',god', c.steps)

c = Course(('keep', 'bonuspanels boardphase'))
c.bonus().add(('expect', 'screen=map'), ('moved', 'bonuspanels', -1), ('moved', 'boardphase', 0),
              ('expect', 'bonus!=none'), ('expect', 'mate0~inplay'), ('expect', 'lastfight=none'))
c.command('dark').add(('expect', 'takes=yes'))
scene('bonus', """A BonusPanel: Liberation on it frees it with no battle and gives its gift, and MegaMan's command is still his
      to take this phase.""", DARK, c.steps)

c = Course(('keep', 'orderpoints items'))
c.command('orderpoints', 'item').take().win(2).paged()
c.add(('expect', 'orderpoints>3'), ('expect', 'orderpoints<=8'), ('moved', 'items', -1))
scene('item/order-points', """An item panel of Order Points liberated: the points are his, 8 at most.""", DARK + ',god', c.steps)

c = Course()
c.command('dark').take().win(2, first=[('do', 'mash B 240')]).paged()
c.add(('expect', 'hp<71'), ('keep', 'hp'))
c.command('heart', 'item').take().win(1)
c.add(RESULT, ('until', 'side=darkloids', 600), ('moved', 'hp', 30), ('expect', 'freed>0'))
scene('item/heart', """An item panel's heart: three tenths of his HP back (after a battle's first turn hurt him), seed 2's
      board, a heart within his walk's reach.""", DARK.replace('--seed 5', '--seed 2'), c.steps)

c = Course(('expect', 'traps=4'), ('expect', 'onlyway=0'), ('keep', 'hp traps'))
c.command('trap').take().win(1)
c.add(RESULT, ('until', 'side=darkloids', 600), ('moved', 'traps', -1), ('moved', 'hp', -50), ('expect', 'lastfight=oneturn'))
scene('trap', """A trap panel (from act 5), shown as one: liberated, its toll of 50 is off his HP.""", ACT5, c.steps)


# ---- the other commands, the phases ----

c = Course(('keep', 'orderpoints freed'))
c.command('pair', 'dark', down=1).add(('expect', 'command=LongSwrd')).take().win(2).paged()
c.add(('moved', 'orderpoints', -1), ('moved', 'freed', 2))
scene('longswrd', """LongSwrd: an Order Point pays for two panels in a line freed by one battle.""", DARK + ',god', c.steps)

c = Course()
c.passed('guardian').add(('expect', 'hp=100/100'), PHASED, ('expect', 'boardphase=2'), ('expect', 'hp<100'), ('expect', 'hp>0'), ('keep', 'hp'))
c.passed('guardian').add(('moved', 'hp', 20), PHASED, ('expect', 'boardphase=3'))
scene('pass', """The Darkloids' phase: a guardian strikes MegaMan beside it. Then Pass: a fifth of his HP back.""", GUARDED, c.steps)

c = Course(('expect', 'darkloidhp=50/500'))
c.passed('dark').add(PHASED, ('expect', 'boardphase=2'), ('expect', 'darkloidhp=450/500'))
c.passed('dark').add(PHASED, ('expect', 'darkloidhp=500/500'))
scene('darkloid/heals', """The Darkloid's HP is the board's (--dev libhp=50 begins him at 50 of 500, act 2's held under BN5's
      400-700): in his phase he heals a tenth of his max for each dark panel round him, eight of them, then to his
      max.""", DARK + ',libhp=50', c.steps)


# ---- the board cleared ----

def to_darkloid():
    """Seed 5's board played to the Darkloid in seven phases, each battle
    won in its first turn (its two BonusPanels first, then the autopilot's
    choice of panel, `board next`): both DarkHoles, an item panel and the
    dark on the way to him, then his battle's first Custom screen (his
    ring still dark: the autopilot fights him through it)."""
    c = Course()
    c.bonus()
    c.bonus()
    for phase in range(1, 5):
        c.command('next').take().win(1).paged().add(('expect', f'boardphase={phase + 1}'))
    c.add(('expect', 'darkholes=0'), ('expect', 'closed=2'), ('expect', 'prize=pending'), ('expect', 'boardexit=shut'))
    c.command('next', 'item').take().win(1).paged()
    c.command('next', 'dark').take().win(1).paged()
    return c.command('darkloid').take().add(('expect', 'fights=darkloid'), ('expect', 'foehp=500'))


def cleared(*after):
    c = to_darkloid().win(1)
    return c.add(RESULT, ('expect', 'darkloid~deleted'), ('expect', 'boardphase=7'), ('keep', 'zenny'), *after).steps


scene('cleared/under-par', """The board cleared two phases under its par or better (phase 7, par 20): the best prize, a chip; the
      exit open where the Darkloid stood, and the next layer a plain one.""", DARK + ',god', cleared(
    ('expect', 'par=20'), ('expect', 'prize=under'), ('expect', 'emblems~[Lights on]'), ('expect', 'emblems~[Ahead of time]'), PRIZED, ('expect', 'boardexit=open'), ('moved', 'zenny', 0),
    # (MegaMan stands beside the exit)
    ('do', 'hold DOWN+RIGHT 60'), ('until', 'layer=6', 1200), ('until', 'board=none', 1200)))
scene('cleared/at-par', """The board cleared at its par or a phase under (--dev libpar=7): the second prize, a chip.""",
      DARK + ',god,libpar=7', cleared(('expect', 'par=7'), ('expect', 'prize=par'),
      ('expect', 'emblems~[Lights on]'), ('expect', 'emblems!~[Ahead of time]'), PRIZED, ('expect', 'boardexit=open'), ('moved', 'zenny', 0)))
scene('cleared/over-par', """The board cleared over its par (--dev libpar=5): zenny, BN5's 1000 at the second act by the economy's
      zenny curve (653: docs/game/liberation/building/par-prize.md).""",
      DARK + ',god,libpar=5', cleared(('expect', 'par=5'), ('expect', 'prize=over'), PRIZED, ('expect', 'boardexit=open'), ('moved', 'zenny', 653)))

c = to_darkloid().time_up(each=[('do', 'mash B 240')])
c.add(RESULT, ('until', 'side=darkloids', 600), ('expect', 'lastfight=timeup'), ('expect', 'foughton=0'), ('expect', 'darkloid~standing'),
      ('expect', 'darkloidhp<500'), ('expect', 'darkloidhp>0'), ('expect', 'prize=pending'), ('expect', 'boardexit=shut'))
scene('darkloid/not-won', """The Darkloid fought from the board's 500 HP and not deleted by his battle's third turn: the HP the
      battle left him is his on the board, he stands, and the exit stays shut.""", DARK + ',god', c.steps)


# ---- a quit, then CONTINUE ----

c = Course()
c.command('dark').take().win(1).paged()
c.add(('keep', 'orderpoints'))
c.command('dark', down=1).add(('expect', 'command=LongSwrd')).take().win(1).paged()
c.add(('expect', 'boardphase=3'), ('expect', 'orderpoints>1'), ('expect', 'freed>2'), ('keep', KEPT))
scene('continue', """A quit on the board in its third phase, then CONTINUE: the same board, its panels freed, its phase, Order
      Points, units and the Darkloid's HP as they were.""", OWN, c.steps + CONTINUED)

c = Course()
c.command('dark').take().win(1).paged()
c.command('dark').add(('expect', 'board=menu'), ('keep', KEPT))
scene('continue/window-open', """A quit with MegaMan's command window open, then CONTINUE: the board as it was, the window
      closed and his command still his to take.""", OWN, c.steps + CONTINUED + [('expect', 'mate0~inplay'), ('expect', 'boardphase=2')])

c = Course()
c.command('dark').take().win(1)
# (RESULT paged a press at a time, to his words of the one-turn win and no further)
c.add(('repeat', 'press A; wait 8', 'talk=director', 300),
      ('expect', 'board=talk'), ('expect', 'lastfight=oneturn'), ('expect', 'freed>1'), ('keep', 'layer area freed darkpanels zenny'),
      ('restart', '--scene title'),
      ('repeat', 'press START; wait 40', 'title=menu'),
      ('expect', 'cursor=continue'),
      ('repeat', 'press A; wait 40', 'scene=emu'),
      ('repeat', 'press A; wait 20', 'board=move', 80),
      ('same', 'layer area freed darkpanels zenny'), ('expect', 'boardphase=2'))
scene('continue/under-the-words', """A quit under MegaMan's words after a won battle, then CONTINUE: the battle stays won, its panel
      freed and its zenny kept (the words began while BN6 still held him, with no save before them, and the run went
      back to its last checkpoint; found by the fuzz of quits, --fuzz 3/12).""", OWN, c.steps)

# ---- the special route (docs/game/liberation/special-routes.md) ----

c = Course(('expect', 'sealed=shut'), ('expect', 'sealedroute=hidden'), ('expect', 'barriers=1'), ('expect', 'onlyway=0'))
c.bonus()
c.bonus()
c.command('next').take().win(1).paged()
c.command('next').take().win(1).paged()
c.command('key', 'item').take().win(1).paged().add(('expect', 'barriers=0'), ('expect', 'sealed=open'), ('expect', 'sealedroute=hidden'))
c.command('next').take().win(1).paged()
c.command('next').take().win(1).paged().add(('expect', 'sealedroute=found'), ('expect', 'route~found'))
scene('route/found', """From act 3 a board holds a sealed region: its key liberated opens its barrier, and the route behind it,
      liberated, is found.""", ACT3, c.steps)

for _ in range(4):
    c.command('next').take().win(1).paged()
c.command('darkloid').take().win(1).add(RESULT, LEFT)
c.add(('do', 'hold DOWN+RIGHT 60'), ('until', 'layer=9', 1200), ('until', 'board=none', 1200), ('expect', 'route~kept from act 3'))
scene('route/kept', """A route found, the board then cleared and left by its exit: the route is kept for the run's next
      fork.""", ACT3, c.steps)

# (the same board with no eye for its key: `board next` goes for the Darkloid)
PLAIN3 = '--scene emu --seed 2 --run-depth 8 --dev dark,god'
NEXTS = 6   # (its panels to the Darkloid's side, one a win)
c = Course(('expect', 'sealedroute=hidden'))
c.bonus()
c.bonus()
for _ in range(NEXTS):
    c.command('next').take().win(1).paged()
c.command('darkloid').take().win(1).add(RESULT, LEFT)
c.add(('do', 'hold DOWN+RIGHT 60'), ('until', 'layer=9', 1200), ('until', 'board=none', 1200), ('expect', 'route~missed'))
scene('route/missed', """A board cleared and left with its sealed route unfound: the run marks it, for the ROUTE panel's faded
      row at home (docs/game/ways-on.md, The teases).""", PLAIN3, c.steps)


# ---- the team on BN6's ROM alone ----

# (HeatCross brought, BN6's ROM alone: HeatMan joins the board, decision 9's Cross Navi, his HP the
# stage's derived one, liberation_team.c's cross_hp; seed 1's act 2 board has his Napalm from the first phase)
CROSS = '--scene emu --seed 1 --run-depth 5 --dev dark,god --setup endless,0,0,0,1,0'
c = Course(('expect', 'mate1=HeatMan 300/300 ready'), ('expect', 'inplay=MegaMan'),
           ('keep', 'orderpoints freed darkpanels items boardphase guardians'),
           ('do', 'press R; wait 10'), ('repeat', 'press A; wait 20', 'inplay=HeatMan', 40), ('repeat', 'press A; wait 20', 'board=move', 40),
           ('do', 'board dark; wait 4'), ('expect', 'faces=dark'), ('repeat', 'press A; wait 10', 'board=menu', 4),
           ('repeat', 'press DOWN; wait 2', 'command=Napalm', 3))
c.take().win(2, first=[('until', 'cross=1', 900), ('expect', 'hp!=100/100')]).paged()
c.add(('expect', 'lastfight=won'), ('expect', 'freed>0'), ('moved', 'orderpoints', -1), ('expect', 'inplay=MegaMan'),
      ('expect', 'mate1~acted'), ('expect', 'mate0~MegaMan 100/100 inplay'), ('moved', 'boardphase', 0))
scene('cross-team', """BN6's ROM alone, HeatCross brought: HeatMan joins the board as a teammate (the owner's decision 9, which
      needed BN5's ROM till December 2026), on the stage's 300 HP; his Napalm takes more panels by one battle,
      fought as MegaMan in HeatCross on his HP, and play passes back to MegaMan.""", CROSS, c.steps)
