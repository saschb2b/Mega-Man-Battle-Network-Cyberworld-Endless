"""The Tournament (docs/game/tournament.md): act 3's arena offering a
bracket of three Navis at its door, MegaMan's question starting on No. No:
the act's guardian alone, as in any act. Yes: BN4's screen, the rounds won
one after another, each paying its Navi chip, the final's Guardian Data
and the way home; a round lost ending the run; a quit in it back at the
arena's door with the answer given, never the question again. And none
offered with the setup's switch off, without BN4's ROM, in the act of the
run's Glitch layer, or to a profile that has not reached the Nest."""

# (a layer's arrival: its words paged)
ARRIVE = [('do', 'wait 150; mash A 300; wait 20'), ('repeat', 'mash A 60; wait 30', 'chat=closed')]
# (act 3's arena, the short net's, the tournament offered there whatever
# the profile; the older nets off: BN6's Navis alone, whatever BN4 would
# dress)
ARENA = '--scene emu --seed 6 --run-depth 9 --setup short,0,0,0,0,32 --dev quiet,tourney'
# (... its question answered Yes unasked and played by the autopilot,
# whose A would say No, every hit a win)
PLAYED = 'CYBERWORLD_AUTOPILOT=1 ' + ARENA + ',tourneyyes,god,onehit'
BN4 = ('bn4',)
# (the walk to the arena's door by hand: MegaMan's last words on his way
# in paged, the step in, his question read to its choice, the cursor on No)
DOOR = [
    *ARRIVE,
    ('expect', 'bracket=ahead'),
    ('do', 'by arena; wait 60'),
    ('repeat', 'press A; wait 40', 'chat=closed'),
    ('do', 'by arena; wait 5; hold AHEAD 70'),
    ('until', 'bracket=asking', 300),
    ('repeat', 'press A; wait 30', 'choice=2/2', 20),
]
NO = ('repeat', 'press A; wait 30', 'bracket=declined', 6)
YES = ('repeat', 'press LEFT; press A; wait 20', 'bracket=door|bracket=screen|bracket=round', 6)
# (the game quit as a player's system quits it, and CONTINUE from the title)
CONTINUE = [
    ('restart', '--scene title --dev quiet,tourney'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('repeat', 'wait 10', 'screen=map', 300),
    ('expect', 'layer=9'),
]

MANY = {
    'won': dict(
        NEEDS=BN4,
        GUARDS="A bracket won: BN4's screen, round 1 and round 2 each paying zenny and its Navi chip, the final as the act's "
               "guardian, his Guardian Data, and the exit home.",
        START=PLAYED,
        STEPS=[
            ('expect', 'bracket=ahead'),
            ('expect', 'roundchips=0'),
            ('repeat', 'wait 20', 'bracket=screen', 300),   # MegaMan stepped in: every entrant on BN4's screen
            ('expect', 'round=1'),
            ('keep', 'roundfoe'),
            ('until', 'bracket=round', 1200),
            ('same', 'roundfoe'),
            ('until', 'round=2', 12000),                    # round 1 won
            ('expect', 'roundchips=1'),
            ('expect', 'zenny>0'),
            ('until', 'round=3', 12000),                    # round 2 won
            ('expect', 'roundchips=2'),
            ('until', 'bracket=won', 12000),                # the final
            ('until', 'guardian~done', 6000),               # his Guardian Data taken
            ('until', 'where=town', 12000),                 # the act's exit: home
        ]),
    'hp-carried': dict(
        NEEDS=BN4,
        GUARDS="No heal between the rounds: round 2 begins with the HP round 1 left MegaMan.",
        START='CYBERWORLD_AUTOPILOT=1 ' + ARENA + ',tourneyyes,onehit,hp=500',
        STEPS=[
            ('until', 'round=2', 12000),
            ('expect', 'hp!=500/500'),                      # hit in round 1
            ('keep', 'hp'),
            ('repeat', 'wait 10', 'doing=battle', 600),     # round 2's battle begun
            ('same', 'hp'),
        ]),
    'lost': dict(
        NEEDS=BN4,
        GUARDS="A round lost ends the run, as a guardian lost does.",
        START='CYBERWORLD_AUTOPILOT=1 ' + ARENA + ',tourneyyes,fragile',
        STEPS=[
            ('expect', 'bracket=ahead'),
            ('until', 'bracket=round', 6000),
            ('until', 'scene=title', 12000),
            ('expect', 'title=summary'),
        ]),
    'door': dict(
        NEEDS=BN4,
        GUARDS="A quit after a round won comes back at the arena's door: the tournament still entered, its question not asked "
               "again (the restart has no Yes of the dev's), round 1 again, the round's chip and zenny not kept.",
        START=PLAYED,
        STEPS=[
            ('repeat', 'wait 20', 'bracket=screen', 300),
            ('keep', 'roundfoe'),
            ('until', 'round=2', 12000),
            ('expect', 'roundchips=1'),
            ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene title --dev quiet,tourney,god,onehit'),
            ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=continue'),
            ('repeat', 'press A; wait 40', 'scene=emu'),
            ('repeat', 'wait 10', 'screen=map', 300),
            ('expect', 'layer=9'),
            ('expect', 'bracket=door|bracket=screen'),      # in the arena and entered, not asked again (ahead, asking)
            ('expect', 'round=1'),
            ('same', 'roundfoe'),
            ('expect', 'roundchips=0'),
            ('expect', 'zenny=0'),
            ('repeat', 'wait 10', 'card=area', 100),        # the act's card again: the bracket in the guardian's place, the Navis met by then named
            ('expect', 'cardsays~1: DiveMan   2: TenguMan'),
            ('expect', 'cardsays~Final: ???'),
            ('until', 'bracket=round', 1200),               # ... and round 1 once more
            ('expect', 'round=1'),
        ]),
    'no': dict(
        NEEDS=BN4,
        GUARDS="The question's No, where its cursor starts: the run saved at the door, the act's guardian alone on his title card "
               "and in his battle, nothing lost for it.",
        START=ARENA,
        STEPS=[
            *DOOR,
            ('keep', 'hp zenny'),
            NO,
            ('expect', 'round=3'),                          # the guardian, not a round's Navi
            ('until', 'card=title', 600),
            ('expect', 'cardsays~Guardian of'),
            ('until', 'chat=open', 600),                    # his words before the battle, as any guardian's
            ('repeat', 'press A; wait 30', 'screen=battle', 40),
            ('expect', 'bracket=declined'),
            ('expect', 'guardian~GroundMan'),
            ('same', 'hp zenny'),
        ]),
    'yes': dict(
        NEEDS=BN4,
        GUARDS="The question's Yes: BN4's screen with every entrant, then round 1's card and battle, no word between.",
        START=ARENA,
        STEPS=[
            *DOOR,
            YES,
            ('until', 'bracket=screen', 600),
            ('expect', 'round=1'),
            ('repeat', 'press A; wait 60', 'card=title', 40),   # BN4's screen left with A
            ('expect', 'cardsays~Round 1'),
            ('until', 'screen=battle', 600),
            ('expect', 'bracket=round'),
        ]),
    'no-kept': dict(
        NEEDS=BN4,
        GUARDS="A quit after a No comes back at the arena's door to the guardian alone: the question is not asked again, and the "
               "act's card names him without the tournament.",
        START=ARENA,
        STEPS=[
            *DOOR,
            NO,
            ('until', 'card=title', 600),
            *CONTINUE,
            ('expect', 'bracket=declined'),
            ('repeat', 'wait 10', 'card=area', 100),
            ('expect', 'cardsays~Guardian: '),
            ('until', 'card=title', 1200),                  # the staging again, no question before it
            ('expect', 'cardsays~Guardian of'),
            ('expect', 'bracket=declined'),
        ]),
    'yes-kept': dict(
        NEEDS=BN4,
        GUARDS="A quit after a Yes, on round 1's card, comes back at the arena's door with the tournament entered: no question, "
               "BN4's screen and round 1.",
        START=ARENA,
        STEPS=[
            *DOOR,
            YES,
            ('repeat', 'press A; wait 60', 'card=title', 40),   # BN4's screen left with A: round 1's card
            ('keep', 'roundfoe'),
            *CONTINUE,
            ('expect', 'bracket=door|bracket=screen'),
            ('repeat', 'press A; wait 60', 'card=title', 40),
            ('expect', 'cardsays~Round 1'),
            ('same', 'roundfoe'),
        ]),
    'asked-again': dict(
        NEEDS=BN4,
        GUARDS="A quit with the question open keeps the run as it stood before it: MegaMan on the step in, and the question asked "
               "again, its cursor on No.",
        START=ARENA,
        STEPS=[
            *DOOR,
            *CONTINUE,
            ('until', 'bracket=asking', 600),
            ('repeat', 'press A; wait 30', 'choice=2/2', 20),
            YES,
            ('until', 'bracket=screen', 600),
        ]),
    'autopilot': dict(
        NEEDS=BN4,
        GUARDS="The autopilot's A answers No: the guardian alone beaten, his Guardian Data taken, no round's chip.",
        # (hp=900: a guardian's hit past MegaMan's max HP deletes him, god or not)
        START='CYBERWORLD_AUTOPILOT=1 ' + ARENA + ',god,onehit,hp=900',
        STEPS=[
            ('until', 'bracket=declined', 3000),
            ('until', 'guardian~done', 12000),
            ('expect', 'bracket=declined'),
            ('expect', 'roundchips=0'),
        ]),
    'unreached': dict(
        NEEDS=BN4,
        GUARDS="A profile that has not reached the Nest is offered none: act 3's arena holds its guardian.",
        START='--scene emu --seed 6 --run-depth 9 --setup short,0,0,0,0,32 --dev quiet',
        STEPS=[
            *ARRIVE,
            ('expect', 'bracket=none'),
            ('expect', 'guardian~waiting'),
        ]),
    'card': dict(
        NEEDS=BN4,
        GUARDS="The act's card on its first layer names the guardian as in any act and, under him, the tournament's two rounds' "
               'Navis, ??? for a Navi never met.',
        START='--scene emu --seed 6 --run-depth 7 --setup short,0,0,0,0,32 --dev quiet,tourney',
        STEPS=[
            ('repeat', 'wait 10', 'card=area', 100),
            ('expect', 'cardsays~Guardian: ???'),
            ('expect', 'cardsays~Tournament: ???, ???'),
            ('expect', 'bracket=none'),                     # the arena's layer holds it, not this one
        ]),
    'off': dict(
        NEEDS=BN4,
        GUARDS="The setup's Tournament switched off: act 3's arena offers none, the dev switch's offer included.",
        START='--scene emu --seed 6 --run-depth 9 --setup short,0,0,0,0,34 --dev quiet,tourney',
        STEPS=[
            *ARRIVE,
            ('expect', 'layer=9'),
            ('expect', 'bracket=none'),
            ('expect', 'guardian~waiting'),
        ]),
    'without-bn4': dict(
        GUARDS="Without BN4's ROM no tournament is offered, as its screen shows every bracket: the arena holds its guardian.",
        START=ARENA,
        STEPS=[
            *ARRIVE,
            ('expect', 'bracket=none'),
            ('expect', 'guardian~waiting'),
        ]),
    'glitch-act': dict(
        NEEDS=BN4,
        GUARDS="The act of the run's Glitch layer keeps its single guardian: no tournament offered there.",
        START='--scene emu --seed 2 --run-depth 9 --setup short,0,0,0,0,32 --dev quiet,tourney',
        STEPS=[
            *ARRIVE,
            ('expect', 'bracket=none'),
            ('expect', 'guardian~waiting'),
        ]),
}
