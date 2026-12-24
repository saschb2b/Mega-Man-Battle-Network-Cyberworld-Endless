"""The tournament (docs/game/tournament.md): a rare event off the way on an
act's first layer, run by a Mr.Prog. His terms, then the question with the
cursor on No; a No leaves him standing. A Yes is one try: BN4's bracket and
three rounds in a row, MegaMan's HP carried and nothing paid on the way,
the prize its champion's alone. A round lost is not the run's end: the
blow that would delete MegaMan is taken short, and he is out without a
prize. It evolves by the tournaments a run has won: the next one a rank
up, the Navi the last ended on back in its second round. And none with the
setup's switch off, without BN4's ROM, on the layer of the run's Glitch
warp, or in a guardian's arena, which holds its guardian as ever. On its
ring stand BN4's hologram projector, its venue's by the tournament's rank,
with the first round's Navi in cyan over it: checked, it opens BN4's
bracket to study."""

# (a layer's arrival: its words paged)
ARRIVE = [('do', 'wait 150; mash A 300; wait 20'), ('repeat', 'mash A 60; wait 30', 'chat=closed')]
# (act 3's first layer, the short net's, a tournament on it whatever the
# seed's coin; the older nets off: BN6's Navis alone, whatever BN4 would
# dress)
LAYER = '--scene emu --seed 6 --run-depth 7 --setup short,0,0,0,0,32 --dev quiet,tourney'
# (... its Mr.Prog talked to once the arrival's words are read)
TALK = LAYER + ' --talk tourney:500'
# (... entered unasked and played by the autopilot, whose A would say No,
# every hit a win; hp=900: a Navi's hit past MegaMan's max HP would end a
# round, god or not)
PLAYED = 'CYBERWORLD_AUTOPILOT=1 ' + LAYER + ',tourneyyes,god,onehit,hp=900'
BN4 = ('bn4',)
# (his welcome and terms read to the question, the cursor on No)
ASKED = [
    ('do', 'wait 150; mash A 250; wait 20'),          # the arrival's words paged, before his talk opens
    ('until', 'chat=open', 600),                       # his welcome
    ('repeat', 'press A; wait 30', 'bracket=asking', 6),
    ('repeat', 'press A; wait 30', 'choice=2/2', 20),
]
NO = ('repeat', 'press A; wait 30', 'bracket=waiting', 6)
YES = ('repeat', 'press LEFT; press A; wait 20', 'bracket=entered|bracket=screen|bracket=round', 6)
# (the game quit as a player's system quits it, and CONTINUE from the title)
def CONTINUE(start='--scene title --dev quiet,tourney'):
    return [
        ('restart', start),
        ('repeat', 'press START; wait 40', 'title=menu'),
        ('expect', 'cursor=continue'),
        ('repeat', 'press A; wait 40', 'scene=emu'),
        ('repeat', 'wait 10', 'screen=map', 300),
    ]


def prize_round(foe, first=False, dark=False):
    # Pick DrkCanon every time. Fire it only in the selected round.
    # The dev menu remembers its fifth row after the first win.
    win = 'hold SELECT 4; hold SELECT+R 4; wait 6; ' + ('press DOWN; ' * 4 if first else '') + 'press A; wait 60'
    return [
        ('repeat', 'mash A 30; wait 10', 'battle=tourney', 150),
        ('expect', f'roundfoe={foe}'),
        ('repeat', 'press A; wait 6', 'turn>=1', 180),
        ('expect', 'bustingby=boss'),
        ('do', 'wait 90; press A; wait 20; press START; wait 10; press A'),
        ('until', 'custom>0', 600),
        ('expect', 'nextchip=695'),
        ('do', 'wait 20; press A; wait 100' if dark else 'wait 35'),
        ('do', win),
        ('repeat', 'press A; wait 40', 'doing=map', 90),
        ('expect', 'chips=30'),
    ]


def dark_prize(seed, foes, dark, pack):
    """A tournament of rank 2 won, DrkCanon fired in the round against foes[dark] alone; `pack` the champion's chips."""
    return dict(
        NEEDS=('bn4', 'bn5'),
        GUARDS="Only the round won with dark power pays DS. Holding DrkCanon through another win keeps the usual prize.",
        START=f'--scene emu --seed {seed} --run-depth 7 --dev quiet,tourney,tourneyyes,tourneyrank=2,onehit,god,folder=695',
        STEPS=[
            *(s for k, foe in enumerate(foes) for s in prize_round(foe, first=k == 0, dark=k == dark)),
            ('expect', 'basehp=80'),
            ('repeat', 'mash A 25; wait 15', 'bracket=won', 150),
            ('repeat', 'mash A 25; wait 10', 'chips=33', 120),
            ('expect', pack),
        ])


BN4_ROUNDS = 'SparkMan', 'ChargeMan', 'FireMan'
BN5_ROUNDS = 'NumberMan', 'VideoMan', 'Colonel'


MANY = {
    'dark-first': dark_prize(8, BN4_ROUNDS, 0, 'packbn4=544 717'),
    'dark-final': dark_prize(8, BN4_ROUNDS, 2, 'packbn4=546 715'),
    'dark-bn5': dark_prize(6, BN5_ROUNDS, 0, 'packbn5~491'),
    'won': dict(
        NEEDS=BN4,
        GUARDS="A tournament won: BN4's screen, three rounds one after another with nothing paid on the way, then the "
               "champion's prize, The Den Battle Tournament's one Navi chip, and the run's record a rank up.",
        START=PLAYED,
        STEPS=[
            ('until', 'bracket=screen', 900),               # entered: every entrant on BN4's screen
            ('expect', 'round=1'),
            ('expect', 'rank=0'),
            ('expect', 'chips=30'),
            ('until', 'bracket=round', 1200),
            ('until', 'round=2', 12000),                    # round 1 won
            ('expect', 'chips=30'),
            ('until', 'round=3', 12000),                    # round 2 won
            ('until', 'bracket=won', 12000),                # the final
            ('until', 'tourneyswon=1', 3000),               # the prize given
            ('expect', 'chips=31'),
            ('expect', 'zenny=0'),                          # no round's RESULT paid
            ('expect', 'layer=7'),
        ]),
    'hp-carried': dict(
        NEEDS=BN4,
        GUARDS="No heal between the rounds: round 2 begins with the HP round 1 left MegaMan.",
        START='CYBERWORLD_AUTOPILOT=1 ' + LAYER + ',tourneyyes,onehit,hp=500',
        STEPS=[
            ('until', 'round=2', 12000),
            ('expect', 'hp!=500/500'),                      # hit in round 1
            ('keep', 'hp'),
            ('repeat', 'wait 10', 'doing=battle', 600),     # round 2's battle begun
            ('same', 'hp'),
        ]),
    'lost': dict(
        NEEDS=BN4,
        GUARDS="A round lost is not the run's end: the deleting blow leaves MegaMan 1 HP on the layer, out of the tournament, "
               "no prize; and a quit after it comes back to a tournament that is over.",
        START='CYBERWORLD_AUTOPILOT=1 ' + LAYER + ',tourneyyes,fragile',
        STEPS=[
            ('until', 'bracket=round', 3000),
            ('until', 'bracket=lost', 12000),
            ('expect', 'scene=emu'),
            ('repeat', 'wait 30', 'doing=map', 40),
            ('repeat', 'mash A 40; wait 30', 'chat=closed', 20),   # Lan's and MegaMan's words
            ('expect', 'hp~1/'),
            ('expect', 'chips=30'),
            ('expect', 'tourneyswon=0'),
            ('expect', 'layer=7'),
            *CONTINUE(),
            ('expect', 'layer=7'),
            ('expect', 'bracket=lost'),
        ]),
    'no': dict(
        NEEDS=BN4,
        GUARDS="The question's No, where its cursor starts: nothing lost, the Mr.Prog still standing; a second talk is a box and "
               "the question, and its Yes enters.",
        START=LAYER + ' --talk tourney:500,tourney:1500',
        STEPS=[
            *ASKED,
            ('keep', 'hp zenny'),
            NO,
            ('same', 'hp zenny'),
            ('until', 'chat=open', 1500),                   # talked to again: his welcome
            ('repeat', 'press A; wait 30', 'bracket=asking', 6),
            ('repeat', 'press A; wait 30', 'choice=2/2', 6),   # ... a short way to the question
            YES,
            ('until', 'bracket=screen', 600),
        ]),
    'yes': dict(
        NEEDS=BN4,
        GUARDS="The question's Yes: the run saved, BN4's screen with every entrant, then round 1's card and battle, no word "
               "between.",
        START=TALK,
        STEPS=[
            *ASKED,
            YES,
            ('until', 'bracket=screen', 600),
            ('expect', 'round=1'),
            ('repeat', 'press A; wait 60', 'card=title', 40),   # BN4's screen left with A
            ('expect', 'cardsays~Round 1'),
            ('until', 'screen=battle', 600),
            ('repeat', 'wait 10', 'battle=tourney', 30),
        ]),
    'reentered': dict(
        NEEDS=BN4,
        GUARDS="A quit after a round won comes back into the tournament, not before it: its bracket and round 1 again with the "
               "HP walked in with, no question asked (the restart has no Yes of the dev's).",
        START=PLAYED,
        STEPS=[
            ('until', 'bracket=screen', 900),
            ('keep', 'roundfoe'),
            ('until', 'round=2', 12000),
            *CONTINUE('CYBERWORLD_AUTOPILOT=1 --scene title --dev quiet,tourney,god,onehit'),
            ('expect', 'layer=7'),
            ('until', 'bracket=screen|bracket=round', 900),
            ('expect', 'round=1'),
            ('same', 'roundfoe'),
            ('expect', 'chips=30'),
            ('until', 'round=2', 12000),                    # ... and fought on
        ]),
    'projector': dict(
        NEEDS=BN4,
        GUARDS="BN4's hologram projector on the ring, checked: MegaMan's word, then BN4's bracket to study, and back on the layer "
               "with nothing entered and nothing lost; the Mr.Prog still asks after it.",
        START=LAYER,
        STEPS=[
            *ARRIVE,
            ('keep', 'hp zenny'),
            ('do', 'by tourney3; wait 30'),                 # the layer's third of the tournament's: its projector
            ('repeat', 'press A; wait 30', 'bracket=study', 8),
            ('repeat', 'press A; wait 60', 'bracket=waiting', 12),   # BN4's screen left with A
            ('repeat', 'wait 10', 'screen=map', 60),
            ('same', 'hp zenny'),
            ('expect', 'layer=7'),
            ('do', 'by tourney; wait 30'),                  # ... and on to the Mr.Prog
            ('repeat', 'press A; wait 30', 'bracket=asking', 8),
        ]),
    'asked-again': dict(
        NEEDS=BN4,
        GUARDS="A quit with the question open keeps the run as it stood before the talk: the Mr.Prog waiting, the tournament "
               "not entered.",
        START=TALK,
        STEPS=[
            *ASKED,
            *CONTINUE(),
            ('expect', 'layer=7'),
            ('expect', 'bracket=waiting'),
        ]),
    'ranks': dict(
        NEEDS=BN4,
        GUARDS="The Red Sun Tournament, a run's third: its champion takes all three Navi chips.",
        START=PLAYED + ',tourneyrank=2',
        STEPS=[
            ('until', 'bracket=screen', 900),
            ('expect', 'rank=2'),
            ('until', 'bracket=won', 30000),
            ('repeat', 'wait 30', 'chips=33', 60),
        ]),
    'free-study': dict(
        NEEDS=BN4,
        GUARDS="The Free Tournament, a run's fourth, studied at its projector: BN4's screen under its own title, and A leaves it "
               "as it leaves the other three (BN4's screen skipped its keys for that tournament, whose own mode reads them: the "
               "screen stood with no way out).",
        START=LAYER + ',tourneyrank=3',
        STEPS=[
            *ARRIVE,
            ('expect', 'rank=3'),
            ('do', 'by tourney3; wait 30'),
            ('repeat', 'press A; wait 30', 'bracket=study', 8),
            ('repeat', 'press A; wait 60', 'bracket=waiting', 12),   # BN4's screen left with A
            ('repeat', 'wait 10', 'screen=map', 60),
            ('expect', 'layer=7'),
        ]),
    'free-won': dict(
        NEEDS=BN4,
        GUARDS="The Free Tournament fought to its champion: its bracket left after each round, the three rounds, all three "
               "Navi chips paid.",
        START=PLAYED + ',tourneyrank=3',
        STEPS=[
            ('until', 'bracket=screen', 900),
            ('expect', 'rank=3'),
            ('until', 'bracket=round', 1200),              # BN4's screen left
            ('until', 'round=2', 12000),
            ('until', 'round=3', 12000),
            ('until', 'bracket=won', 12000),
            ('repeat', 'wait 30', 'chips=33', 100),
            ('expect', 'layer=7'),
        ]),
    'free-reentered': dict(
        NEEDS=BN4,
        GUARDS="A quit in the Free Tournament after a round won comes back into it: its bracket, round 1 again, and on.",
        START=PLAYED + ',tourneyrank=3',
        STEPS=[
            ('until', 'bracket=screen', 900),
            ('keep', 'roundfoe'),
            ('until', 'round=2', 12000),
            *CONTINUE('CYBERWORLD_AUTOPILOT=1 --scene title --dev quiet,tourney,tourneyrank=3,god,onehit'),
            ('expect', 'layer=7'),
            ('until', 'bracket=screen|bracket=round', 900),
            ('expect', 'round=1'),
            ('expect', 'rank=3'),
            ('same', 'roundfoe'),
            ('until', 'round=2', 12000),                    # ... and fought on
        ]),
    'evolves': dict(
        NEEDS=BN4,
        GUARDS="A run's second tournament is a rank up, and the Navi its first ended on is back in the second round: won on act "
               "2's first layer, the run played on through the act's guardian and home to act 3's.",
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 6 --run-depth 4 --setup short,0,0,0,0,32 --dev quiet,tourney,tourneyyes,god,onehit,hp=900',
        STEPS=[
            ('until', 'bracket=screen', 900),
            ('expect', 'rank=0'),
            ('until', 'tourneyswon=1', 30000),
            ('keep', 'roundfoe'),                           # the final's Navi
            ('until', 'layer=7', 60000),
            ('until', 'bracket=screen', 3000),
            ('expect', 'rank=1'),
            ('until', 'round=2', 12000),
            ('same', 'roundfoe'),                           # ... back for a rematch
        ]),
    'fourth': dict(
        NEEDS=BN4,
        GUARDS="A run's fourth tournament, won three before it, is the Free Tournament with the last final's Navi back: its "
               "bracket shown and left, fought to its champion.",
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 6 --run-depth 4 --dev quiet,tourney,tourneyyes,god,onehit,hp=900',
        STEPS=[
            ('until', 'tourneyswon=3', 60000),             # the Den, the Eagle and the Red Sun won (layers 4, 7, 10)
            ('keep', 'roundfoe'),                           # the Red Sun's final's Navi
            ('until', 'layer=13', 30000),
            ('until', 'bracket=screen', 3000),
            ('expect', 'rank=3'),
            ('until', 'bracket=round', 1200),              # BN4's screen left
            ('until', 'round=2', 12000),
            ('same', 'roundfoe'),                           # ... back for a rematch
            ('until', 'bracket=won', 30000),
            ('expect', 'layer=13'),
        ]),
    'off': dict(
        NEEDS=BN4,
        GUARDS="The setup's Tournament switched off: no tournament on the layer, the dev switch's included.",
        START='--scene emu --seed 6 --run-depth 7 --setup short,0,0,0,0,34 --dev quiet,tourney',
        STEPS=[
            *ARRIVE,
            ('expect', 'layer=7'),
            ('expect', 'bracket=none'),
        ]),
    'without-bn4': dict(
        GUARDS="Without BN4's ROM no tournament stands, as its screen shows every bracket.",
        START=LAYER,
        STEPS=[
            *ARRIVE,
            ('expect', 'bracket=none'),
        ]),
    'glitch-layer': dict(
        NEEDS=BN4,
        GUARDS="The layer of the run's Glitch warp holds no tournament: one rare thing a layer.",
        START='--scene emu --seed 2 --run-depth 7 --setup short,0,0,0,0,32 --dev quiet,tourney',
        STEPS=[
            *ARRIVE,
            ('expect', 'glitchwarp=here'),
            ('expect', 'bracket=none'),
        ]),
    'arena': dict(
        NEEDS=BN4,
        GUARDS="A guardian's arena is the guardian's alone: no tournament on its layer, no question at its door.",
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 6 --run-depth 9 --setup short,0,0,0,0,32 --dev quiet,tourney,tourneyyes,god,onehit,hp=900',
        STEPS=[
            ('expect', 'bracket=none'),
            ('until', 'guardian~done', 12000),
            ('expect', 'bracket=none'),
        ]),
}
