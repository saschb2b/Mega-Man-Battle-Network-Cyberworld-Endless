"""The Virus Pet's call in a battle (docs/game/virus-partner-call.md): its
strike lands, once, for the power its chip shows, however long its family
takes about it in BN6. Two players' reports (Discord, December 2026:
"Swordy V3 is basically useless"): the call was a virus left to its own AI
for four seconds, and a Swordy V3 hops and warps for longer than that
before it cuts. A BigHat threw past its foe, a Cragger's fist was nobody's
and a Gunner fired twice what one volley is. The families here are one of
each way a strike comes."""

# (a run's first layer, MegaMan free on it; no battle but the step's, and HP enough to stand the foes meanwhile)
START = 'layer --seed 15 --net-biome 0 --dev god,quiet,hp=2000'

# (the foe that is struck: BN6's Sniper, Gunner at V3, which keeps to its panel; no element that would double a hit)
SNIPER, SNIPER_HP = '87', 220

# (chip: the family's form, its HP, its power, the panel its foe stands on: MegaMan's row is the second, and what it shows)
STRIKES = {
    'swordy-v3': (788, 160, 150, '61', "Swordy V3 warps to a foe in another row and cuts it"),
    'gunner-v3': (902, 220, 150, '62', "Gunner V3's three shots share its power"),
    'bighat-v1': (876, 100, 100, '53', "BigHat's bomb falls where the foe stands as it is thrown"),
    'cragger-v2': (931, 160, 110, '41', "Cragger's fist from above is the call's own hit"),
    'starfish-v1': (852, 60, 105, '52', "StarFish's three bubbles share its power, though the first holds the foe in one"),
    'fgtrplne-v1': (906, 140, 90, '62', "FgtrPlne's own body is its blow, and running into the foe costs it no HP"),
}


def called(chip, foes):
    """The call alone in the folder, dealt, picked and used, each foe held on its panel from the fight's first frames."""
    return [
        ('do', f'chip {chip} A 30; foes {foes}'),
        ('until', f'drawn~{chip}A', 900),
        ('repeat', 'press A; wait 10', 'handpicks=1'),
        ('do', 'press START; wait 10; press A'),
        ('until', 'hand=1', 600), ('expect', f'nextchip={chip}'),
        ('until', 'custom>=2', 900),
        ('do', 'status paralysis 900'),
        ('repeat', 'press A; wait 20', 'hand=0'),
    ]


def strikes(chip, hp, power, at, guards):
    left = SNIPER_HP - power
    return dict(
        START=START, GUARDS=guards,
        STEPS=called(chip, f'{SNIPER}@{at}') + [
            ('repeat', 'wait 20', f'enemyhp={left}', 15),      # struck, all of it, within five seconds
            ('repeat', 'wait 20', f'called~{chip} home', 10),
            ('do', 'wait 100'), ('expect', f'enemyhp={left}'), ('expect', f'called~home hp {hp} finishes 0'),
        ])


MANY = {name: strikes(*s) for name, s in STRIKES.items()}
MANY['off-its-row'] = dict(
    GUARDS="Mettaur's wave runs along its row: with its foe in another it stands five seconds, swings and goes home whole.",
    START=START,
    STEPS=called(768, f'{SNIPER}@61') + [
        ('do', 'wait 200'), ('expect', 'called~768 out hp 40'),
        ('repeat', 'wait 20', 'called~768 home', 20), ('expect', f'enemyhp={SNIPER_HP}'), ('expect', 'called~hp 40 finishes 0'),
    ])
MANY['one-more'] = dict(
    GUARDS="Its first deletion earns a call one more strike, and one alone: of three weak foes the third stands.",
    START=START,
    STEPS=called(930, '01@41 01@52 01@63') + [
        ('repeat', 'wait 20', 'called~930 home', 30), ('expect', 'called~finishes 2'), ('expect', 'enemyhp=40'),
    ])
MANY['wind'] = dict(
    GUARDS="WindBox's wind takes no HP: a foe MegaMan deletes in it is its KO all the same.",
    START=START.replace('quiet', 'quiet,onehit'),
    STEPS=called(816, f'01@52 {SNIPER}@61') + [
        ('expect', 'called~816 out'), ('expect', 'called~finishes 0'),
        ('repeat', 'press B; wait 12', 'called~finishes 1', 12), ('expect', 'called~816 out'),
    ])
MANY['wind-pulls'] = dict(
    GUARDS="WindBox V2's wind pulls a foe to the front column and holds it there for eight seconds, as its chip says, at no HP.",
    START=START,
    STEPS=called(817, f'{SNIPER}@62') + [
        ('repeat', 'press B; wait 20', 'foeshurt=4', 6), ('keep', 'enemyhp'),       # (a foe's column shows once it is hurt)
        ('do', 'wait 280'), ('expect', 'called~817 out hp 130'), ('expect', 'foeshurt=4'),
        ('repeat', 'wait 20', 'called~817 home', 12), ('same', 'enemyhp'),
    ])
MANY['headya-near'] = dict(
    GUARDS="A HeadyA's face strikes from the foe's back column: against a foe of the front column it goes home with its face still out there, "
           "and takes the strike off the panel with it. Left behind it hit whoever stood there with the next thing to hold its place, unseen.",
    START=START,
    STEPS=called(780, f'{SNIPER}@42') + [
        ('repeat', 'wait 20', 'called~780 home', 30), ('expect', 'called~finishes 0'), ('expect', 'strays=0'),
        ('do', 'wait 200'), ('expect', 'strays=0'),
    ])
