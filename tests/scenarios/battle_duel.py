"""ProtoMan's duel (docs/game/rival.md), taken at his question and fought
to Chaud's verdict, and what the record says after: a race won under his
time (a win in the record, the first clearance), a race won too slowly
(a loss), the no-hit race with passive drain and real hits, the third rung's netbattle with
ProtoMan himself in act 3 (the second clearance), his question
declined, a duel won and then a CONTINUE (fought once, counted once),
and MegaMan deleted in a race (the summary says where, and the record counts the
loss, which the verdict never reached)."""

ARRIVE = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('expect', 'duel=waiting'),
]
GREETING = [
    ('until', 'chat=open', 1200),             # ProtoMan's greeting
    ('repeat', 'press A; wait 30', 'screen=duel', 30),
    ('expect', 'chat=closed'),
    ('expect', 'duelanswer=later'),
]
OFFER = ARRIVE + GREETING
ACCEPT = [
    ('do', 'press LEFT; wait 5'),
    ('expect', 'duelanswer=take'),
    ('do', 'press A; wait 30'),
    ('until', 'battle=duel', 600),
    ('expect', 'duel=on'),
    ('until', 'phase=custom', 600),
]
TAKE = OFFER + ACCEPT
OK = [('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight')]
# (onehit: a buster shot along each row deletes the squad)
SHOOT = 'mash B 40; press UP; mash B 40; press DOWN; mash B 40; press DOWN; mash B 40; press UP'
RESULT = [('repeat', 'press A; wait 20', 'screen=map', 40), ('repeat', 'wait 10', 'duel=fought', 60)]
# The movie has to carry the race even though the verdict comes after RESULT.
SAVE = [
    ('expect', 'clip=ready'),
    ('do', 'press SELECT'),
    ('until', 'clip=saved|clip=retry', 1800),
    ('expect', 'clip=saved'),
]
# Chaud's verdict paged
VERDICT = [
    ('until', 'chat=open', 600), ('until', 'duelcard=result', 60),
    ('expect', 'emblemnotice=off'),
    ('repeat', 'press A; wait 30', 'chat=closed', 40),
]


def start(dev, duels=0, seed=1, depth=2):
    return f'--scene emu --seed {seed} --run-depth {depth} --dev {dev},duels={duels} --talk duel:700'


# Seed 1 has a Gunner above and below MegaMan's row. Put the supplied
# part on the command line, RUN and take the no-hit race.
NCP_START = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 1 --run-depth 2 --dev onehit,duels=1,'
NCP_RACE = [
    *ARRIVE,
    ('do', 'press START; wait 30; press DOWN; press DOWN; press DOWN; press A; wait 40; press A; wait 60'),
    ('expect', 'screen=navicust'),
    ('do', 'press A; wait 20; press DOWN; wait 10; press A; wait 20'),
    ('repeat', 'press A; wait 40', 'screen=status', 20),
    ('repeat', 'press B; wait 40', 'doing=map', 15),
    ('repeat', 'mash A 60; wait 20', 'chat=closed', 15),
    ('do', 'by duel; wait 62; press A; wait 22'),
    *GREETING, *ACCEPT, *OK,
    ('expect', 'rung=1'),
]
BUG_START = NCP_START + 'program=42'           # HP+100 on the line causes the HP bug
BUG_RACE = [
    *NCP_RACE,
    ('repeat', 'wait 10', 'hp=98/200', 25),  # second tick, beyond the first second's grace
    ('expect', 'duelhit=no'),
]
HIT_RESULT = [
    ('expect', 'duelhit=yes'),
    ('repeat', SHOOT, 'phase=results', 30),
    *RESULT,
    ('expect', 'verdict=hit'),                # under his time, and still lost
    ('expect', 'duelswon=1'),
    ('expect', 'duelslost=1'),
]

MANY = {
    'hp-bug': dict(START=BUG_START, STEPS=[
        *BUG_RACE,
        ('repeat', SHOOT, 'phase=results', 30),
        ('expect', 'hp>90'),
        *RESULT,
        ('expect', 'verdict=beat'),
        ('expect', 'duelswon=2'),
        ('expect', 'duelslost=0'),
        ('repeat', 'press A; wait 20', 'duelcard=result', 30),  # page the BugFrag notice
        ('expect', 'duelmark=WIN'),
        ('expect', 'duelprize=Chip Order open'),
        ('expect', 'duelnext=NetBattle'),
    ]),
    'hp-bug-hit': dict(START=BUG_START, STEPS=[
        *BUG_RACE,
        ('do', 'press UP'),                   # step into the top Gunner's line of fire
        ('repeat', 'wait 10', 'hp<90', 25),
        *HIT_RESULT,
    ]),
    'one-hp-hit': dict(START=NCP_START + 'program=13,hp=100/2', STEPS=[
        *NCP_RACE,
        ('do', 'wait 140'),
        ('expect', 'hp=2/100'),
        ('expect', 'duelhit=no'),
        ('do', 'press UP'),
        ('repeat', 'wait 5', 'hp=1/100', 45),  # UnderSht limits the shot to one HP
        *HIT_RESULT,
    ]),
    'poison': dict(START='CYBERWORLD_STATE_POS=1 --scene emu --seed 1 --run-depth 2 --dev duels=1',
                   NEEDS=('bn5',), STEPS=[
        *ARRIVE,
        ('do', 'chip 213 A 30; by duel; wait 62; press A; wait 22'),
        *GREETING, *ACCEPT,
        ('until', 'drawn~213A', 600),          # Geddon3 poisons both sides
        ('repeat', 'press A; wait 10', 'handpicks=1'),
        *OK,
        ('until', 'hand=1', 600),
        ('repeat', 'press A; wait 30', 'hand=0'),
        ('until', 'hp<90', 600),
        ('expect', 'duelhit=no'),
        ('until', 'phase=results', 600),       # both Gunners fall to poison
        ('expect', 'hp<50'),
        *RESULT,
        ('expect', 'verdict=beat'),
    ]),
    'clip-hit': dict(START=start('onehit,hp=900', 1, 2), STEPS=[
        *TAKE, *OK,
        ('repeat', 'wait 30', 'hp<900', 200),
        ('do', 'wait 60; shot'),
        ('repeat', SHOOT, 'phase=results', 30),
        ('do', 'wait 100'),
        ('do', 'press SELECT; wait 3; press B'),  # cancel and rewind
        *SAVE, ('clip', 'win', 'hit'),
        *RESULT, ('expect', 'verdict=hit'),
    ]),
    'clip-netbattle': dict(START=start('onehit,god,hp=900', 2, 1, 8), STEPS=[
        *TAKE, *OK, ('do', 'wait 320'),
        ('repeat', SHOOT, 'phase=results', 30),
        ('do', 'wait 100'),
        *SAVE, ('clip', 'win', 'netbattle'),
        *RESULT, ('expect', 'verdict=beat'),
    ]),
    'clip-deleted': dict(START=start('fragile', 0, 2), STEPS=[
        *TAKE, *OK,
        ('until', 'doing=gameover|scene=title', 6000),
        ('repeat', 'press A; wait 60', 'scene=title', 30),
        ('do', 'wait 30'),
        *SAVE, ('clip', 'loss', 'race'),
        ('expect', 'ended=deleted'),
    ]),
    'won': dict(START=start('onehit,god'), STEPS=[
        ('expect', 'duelswon=0'),
        ('expect', 'clearance=0'),
        *TAKE,
        ('expect', 'rung=0'),
        *OK,
        ('do', 'wait 250'),                   # leave Blink out of this notice batch
        ('repeat', SHOOT, 'phase=results', 30),
        ('expect', 'result=won'),
        *RESULT,
        ('expect', 'verdict=beat'),
        ('expect', 'duelswon=1'),
        ('expect', 'duelslost=0'),
        ('expect', 'clearance=1'),            # his respect's first rung: the TagChip system
        *VERDICT,
        ('expect', 'duel=fought'),            # once a layer
        ('expect', 'duelnext=No-hit race'),
        ('until', 'emblemnotice=Quick draw', 90),
        ('do', 'press CAPSULE; wait 20'),
        ('expect', 'screen=navi-log'),
        ('expect', 'award=Quick draw'),
        ('restart', '--scene title'),
        ('repeat', 'press START; wait 40', 'title=menu'),
        ('repeat', 'press DOWN; wait 6', 'cursor=navi-log', 8),
        ('do', 'press A; wait 20'),
        ('repeat', 'press R; wait 6', 'category=Rivals', 10),
        ('expect', 'award=Quick draw'),
        ('do', 'press A; wait 20'),
        ('expect', 'duellog=1-0 No-hit race'),
        ('expect', 'duelchat~We beat his time!'),
        ('expect', 'clippedgoals=0'),
    ]),
    'slow': dict(START=start('onehit,god'), STEPS=[
        *TAKE,
        *OK,
        ('do', 'wait 3000'),                  # his time runs out first
        ('repeat', SHOOT, 'phase=results', 30),
        ('expect', 'result=won'),
        *RESULT,
        ('expect', 'verdict=slow'),
        ('expect', 'duelswon=0'),
        ('expect', 'duelslost=1'),            # the battle won, the race lost
        ('expect', 'clearance=0'),
        *VERDICT,
    ]),
    'hit': dict(START=start('onehit,hp=900', 1, 2), STEPS=[
        ('expect', 'duelswon=1'),
        *TAKE,
        ('expect', 'rung=1'),                 # the second rung: under his time, and no hit taken
        *OK,
        ('keep', 'hp'),
        ('repeat', 'wait 30', 'hp<900', 200),  # a hit taken
        *HIT_RESULT, *VERDICT,
    ]),
    # (issue #20: a CONTINUE met him again, and each duel won anew counted in the record)
    'won-then-continue': dict(START=start('onehit,god'), STEPS=[
        *TAKE,
        *OK,
        ('repeat', SHOOT, 'phase=results', 30),
        *RESULT,
        *VERDICT,
        ('expect', 'duelswon=1'),
        ('keep', 'duellast'),
        ('restart', '--scene title --dev onehit,god,quiet'),
        ('repeat', 'press START; wait 40', 'title=menu'),
        ('expect', 'cursor=continue'),
        ('repeat', 'press A; wait 40', 'scene=emu'),
        ('until', 'screen=map', 2400),
        ('expect', 'duel=fought'),            # once a layer, across a CONTINUE too
        ('same', 'duellast'),
        ('expect', 'duelswon=1'),
        ('expect', 'clearance=1'),
    ]),
    'declined': dict(START=start('onehit,god'), STEPS=[
        *OFFER,
        ('do', 'press A; wait 120'),
        ('expect', 'screen=map'),
        ('expect', 'duel=waiting'),           # he waits; nothing in the record
        ('expect', 'duelswon=0'),
        ('expect', 'duelslost=0'),
        ('expect', 'verdict=none'),
    ]),
    'netbattle': dict(START='CYBERWORLD_STATE_POS=1 ' + start('onehit,god,hp=900', 2, 1, 8), STEPS=[
        ('expect', 'clearance=1'),
        *TAKE,
        ('expect', 'rung=2'),                 # no race: ProtoMan himself,
        ('expect', 'bustingby=boss'),         # judged by a boss's times
        *OK,
        ('do', 'wait 320'),                   # no Blink in the batch
        ('repeat', SHOOT, 'phase=results', 30),
        *RESULT,
        ('expect', 'verdict=beat'),
        ('expect', 'duelswon=3'),
        ('expect', 'clearance=2'),
        ('until', 'duelcard=result', 600),
        ('expect', 'duelprize=Vault open'),
        ('repeat', 'press A; wait 30', 'lookstold=8', 40),
        ('expect', 'emblemnotice=off'),
        ('repeat', 'press A; wait 30', 'chat=closed', 20),
        ('until', 'emblemnotice=Clearance', 90),
        ('do', 'press CAPSULE; wait 20'),
        ('expect', 'award=Clearance'),
        ('do', 'press A; wait 10'),
        ('expect', 'duelchat~We beat the real'),
        ('expect', 'duellog=3-0 Time trial'),
        ('repeat', 'press B; wait 30', 'screen=map', 6),
        ('do', 'by official; wait 12; press A; wait 65'),
        ('expect', 'pick=official'),
        ('keep', 'chips'), ('keep', 'offers'),
        ('do', 'press B; wait 36'), ('expect', 'chat=closed'),
        ('same', 'chips'),
        ('do', 'press A; wait 60'), ('same', 'offers'),
        ('until', 'pickready=yes', 180),
        ('do', 'press DOWN; press A; wait 60'),
        ('expect', 'chat=open'),
        ('repeat', 'press A; wait 30', 'held=none', 10),
        ('moved', 'chips', 1),
    ]),
    'later-then-take': dict(START='CYBERWORLD_STATE_POS=1 --scene emu --seed 3 --run-depth 2 --dev quiet', STEPS=[
        ('do', 'wait 150; mash A 300; wait 20'),
        ('repeat', 'mash A 60; wait 30', 'chat=closed'),
        ('do', 'by duel; wait 62; press A; wait 22'),
        ('expect', 'chat=open'), ('expect', 'camera=rival'),
        ('do', 'wait 100; press A; wait 135'),  # ProtoMan, then MegaMan
        ('expect', 'chat=open'),
        ('do', 'hold A 24'),                    # close his last line once, keeping the button down
        ('expect', 'chat=closed'),
        ('expect', 'screen=duel'),              # no additional Yes/No, no answer carried into the offer
        ('expect', 'duelanswer=later'),
        ('do', 'wait 6'),
        ('expect', 'camera=megaman'), ('keep', 'duelprize'),
        ('do', 'press LEFT; press B; wait 60'),
        ('expect', 'screen=map'), ('expect', 'duel=waiting'),
        ('do', 'press A; wait 45'),             # no greeting on the second visit
        ('expect', 'screen=duel'), ('expect', 'duelanswer=later'),
        ('same', 'duelprize'),
        ('do', 'press LEFT; press A; wait 30'),
        ('until', 'battle=duel', 600),
    ]),
    'early-win-at-vault': dict(START='CYBERWORLD_STATE_POS=1 ' + start('onehit,god', 0, 1, 8), STEPS=[
        *TAKE, *OK, ('repeat', SHOOT, 'phase=results', 30), *RESULT,
        ('until', 'duelcard=result', 600),
        ('expect', 'clearance=1'),
        ('expect', 'duelprize=First clearance'),
        ('expect', 'duelnext=No-hit race'),
        ('repeat', 'press A; wait 30', 'chat=closed', 40),
        ('do', 'wait 220; by official; wait 12; press A; wait 65'),
        ('expect', 'vaultlock=official'), ('expect', 'chat=closed'),
    ]),
    'stopped': dict(START=start('fragile', 2, 1, 8), STEPS=[
        *TAKE, *OK,
        ('until', 'duelcard=result', 6000),
        ('expect', 'duelmark=LOSS'), ('expect', 'hp=1/100'),
        ('expect', 'duelslost=1'), ('expect', 'duelnext=NetBattle'),
        ('expect', 'clearance=1'),
    ]),
    'deleted': dict(START=start('fragile', 0, 2), STEPS=[
        *TAKE,
        *OK,
        ('until', 'doing=gameover|scene=title', 6000),
        ('repeat', 'press A; wait 60', 'scene=title', 30),
        ('expect', 'ended=deleted'),
        ('expect', "cause=in ProtoMan's duel"),
        ('repeat', 'press A; wait 40', 'page=records'),
        ('repeat', 'press A; wait 40', 'title=start'),
        ('restart', '--scene emu --seed 2 --run-depth 2 --dev quiet'),
        ('expect', 'duelslost=1'),            # the record has it for the next run
        ('expect', 'duelswon=0'),
        ('expect', 'chaud=known'),
    ]),
}
