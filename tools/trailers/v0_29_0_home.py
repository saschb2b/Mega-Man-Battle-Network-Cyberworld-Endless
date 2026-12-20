"""The boardwalk and the Virus Den, whole game frames for 0.29.0.

Each 'shot' marks the first game frame to keep. MARKS uses the trailer's
30 fps samples, counting from that point. Each trip starts with a fresh
profile. See tests/scenarios/home_hp.py and tests/scenarios/virus_partner.py.
"""
import build


def take(commands, families='1', scene='home', depth=7, dev=''):
    args = ['--scene', scene, '--seed', '3', '--run-depth', str(depth), '--pad', 'xbox',
            '--dev', 'viruses=' + families + dev]
    script, (first, last) = build.n24_script(commands + '; shot')
    return args, {}, script, first, last


# The crossings lead to Requests and the Archive, then the Lab and
# the white Online Gate, then practice and the way into the meadow.
HOME = 'wait 590; ' + 'press A; wait 18; ' * 20 + 'wait 60; '
LANDING = 'place 176 118 3; '
GUIDE = LANDING + 'wait 30; press A; wait 175; '
DEN = HOME + GUIDE
FULL = '0x3ffffffe'
SKY = 'hold UP+RIGHT 272; hold UP+LEFT 126; hold UP+RIGHT 128; hold DOWN+RIGHT 128'
MEADOW = 'press A; wait 18; press A; wait 130; hold RIGHT 165; wait 30'
CABINET = 'place -43 -85 1; wait 30; press A; wait 90; press A; wait 255'
FIND = ('wait 150; mash A 300; wait 20; press A; wait 60; press A; wait 60; '
        'by green; wait 10; press A; wait 40; mash A 90; ')
RECORD = FIND + 'wait 165; home; wait 235; mash A 440; wait 60; '
# The BtlrCard's window as viewed after a Rare Piranha, back on the Net.
RARE = ('wait 150; mash A 360; wait 50; foes B@52; wait 316; press START; wait 10; press A; wait 250; '
        'hold SELECT 4; hold SELECT+R 4; wait 6; press DOWN; press DOWN; press DOWN; press DOWN; '
        'press A; wait 90; mash A 276; shot; hold UP+RIGHT 87; wait 90')
PAD = ('place 144 16 3; wait 20; shot; hold DOWN+RIGHT 80; wait 142; hold UP+RIGHT 16; wait 29; '
       'hold DOWN+LEFT 12; wait 25; hold DOWN+LEFT 41; wait 138; hold UP+LEFT 76; wait 8')

# A partner earns its feat with its own attack. The deal is fixed, the
# field, knockout and evolution are the same ones a player sees.
CARD = 'press L; wait 30; '
CHOOSE = 'press A; wait 36; press A; wait 66; press B; wait 20; '
TEAM = CARD + CHOOSE
NEXT = CARD + 'press RIGHT; wait 12; ' + CHOOSE
BACK = 'press R; wait 150; '
LEAVE = 'place 267 0 1; wait 10; hold UP+RIGHT 25; wait 60; press A; wait 250; '
LAYER = LEAVE + 'mash A 540; wait 60; '
CALL = 'chip {} A 30; foes 01@52; wait 236; press A; wait 40; press START; wait 10; press A; wait 258; '
WIN = 'mash A 30; wait 292; mash A 360; wait 100; '
RETURN = 'home; wait 265; mash A 300; wait 60; ' + GUIDE


def grow(chips):
    # Mettaur's two favourites fill the same gauge as four ordinary chips.
    return ('press A; wait 18; press A; wait 130; ' + 'chip 131 A 1; ' * chips +
            'wait 5; press L; wait 25; press DOWN; wait 8; press DOWN; wait 8; '
            'press A; wait 12; press DOWN; wait 8; press A; wait 12; ' +
            'press A; wait 12; ' * (chips * 2 - 1) + 'press A; wait 60; press A; wait 298')


def evolve(chip, families):
    trip = DEN + NEXT + BACK + LAYER + CALL.format(chip) + WIN + RETURN
    return take(trip + 'shot; ' + grow(4), families, dev=',onehit,god')


# Match the last frame of the evolution to this same Mettaur in a
# second battle. Return to normal enemy HP before filming the call.
RAISE = DEN + TEAM + BACK + LAYER + CALL.format(768) + WIN + RETURN
CLOSE = 'press A; wait 22; press B; wait 35; '
NORMAL = 'hold SELECT 4; hold SELECT+R 4; wait 6; press A; press DOWN; press A; press B; wait 25; '
# Page the longer second visit within the 512 input step limit.
REJOIN = LEAVE + 'hold A 5; wait 34; ' * 22 + 'wait 60; '
SECOND = (RAISE + grow(2) + '; ' + CLOSE + BACK + REJOIN + NORMAL +
          'chip 769 A 30; foes 01@52; wait 236; press A; wait 40; press START; wait 10; press A; '
          'wait 125; shot; wait 18; press A; wait 258')
ARCHIVE = 'chip 1 B 1; chip 2 R 1; chip 3 E 1; wait 150; place -144 84 3; wait 20; '
GAME = 'press L; wait 22; press RIGHT; wait 13; press UP; wait 13; press A; wait 81; '
DIG = ('press SELECT; wait 85; press A; wait 52; press A; wait 64; press A; wait 74; '
       'press A; wait 74; press A; wait 74; press A; wait 70')
RALLY = ('press UP; wait 64; hold A 4; wait 24; press DOWN; wait 18; press DOWN; wait 31; '
         'press A; wait 38; press UP; wait 10; press A; wait 45')
MANOR = ('press A; wait 63; press RIGHT; press RIGHT; press A; wait 60; '
         'press LEFT; press DOWN; press DOWN; press A; wait 85')
CASTLE = 'press UP; wait 55; press RIGHT; wait 55; ' * 2 + 'press UP; wait 55; press UP; wait 55; press RIGHT; wait 65'
SCHOOL = ('press A; wait 97; press DOWN; wait 9; press LEFT; wait 186; '
          'press DOWN; wait 12; press LEFT; wait 12; press RIGHT; wait 60')

# Card after card from one visit, six display samples per page.
CARDS = 'press L; wait 18; shot; wait 12; ' + 'press RIGHT; ' * 26 + 'wait 24'
FAMILY_SAMPLES = tuple(range(2, 27 * 6, 6))

# The flippers, stove and aquarium follow tests/scenarios/den_trips.py.
TRIP = DEN + 'press L; wait 22; press RIGHT; wait 13; press UP; wait 13; hold A 85; wait 8; '
TREE = 'wait 76; shot; hold A 2; wait 90; hold R 2; wait 60; hold L 3; wait 80'
LUNCH = ('shot; hold A 2; wait 36; hold A 2; wait 6; hold A 2; wait 8; '
         + 'hold A 2; wait 22; ' * 6 + 'hold A 2; wait 75')
HOP = ('shot; press A; wait 7; hold LEFT 20; wait 40; wait 41; hold RIGHT 40; wait 20; '
       'wait 41; hold LEFT 40; wait 20')

SCENES = {
    'den-cards': take(DEN + CARDS, FULL),
    'hp-walk': take(HOME + 'shot; ' + SKY, FULL, dev=',lab,archive=30,job=2,jobstate=2'),
    'hp-den': take(HOME + LANDING + 'wait 15; shot; wait 65; press A; wait 260', FULL),
    'hp-pad': take(HOME + PAD, FULL),
    'hp-files': take(HOME + ARCHIVE + 'shot; ' + 'press A; wait 80; ' * 6),
    'den-fetch': take(DEN + 'shot; ' + MEADOW),
    'den-full': take(DEN + 'shot; hold RIGHT 205; hold DOWN 69; hold LEFT 145', FULL),
    'den-rare': take(RARE, '0x2', 'emu', 4, ',quiet'),
    'den-song': take(FIND + 'shot; wait 33; hold UP+RIGHT 85; wait 70', FULL, 'emu', 2, ',quiet'),
    'den-dance': take(RECORD + GUIDE + 'shot; ' + CABINET, FULL, 'emu', 2, ',quiet'),
    'den-team': take(DEN + 'shot; ' + TEAM),
    'den-hand': take(DEN + TEAM + BACK + LAYER + 'foes 01@52; wait 197; shot; wait 13; '
                     + 'press RIGHT; wait 16; ' * 4 + 'wait 106'),
    'den-call': take(DEN + TEAM + BACK + LAYER + 'shot; ' + CALL.format(768) + WIN, dev=',onehit,god'),
    'den-evolve': take(RAISE + 'shot; ' + grow(2), dev=',onehit,god'),
    'den-gunner': evolve(900, '1'),
    'den-swordy': evolve(786, '0x12'),
    'den-power': take(SECOND, dev=',onehit,god'),
    'den-dig': take(DEN + 'shot; ' + DIG),
    'den-rally': take(DEN + GAME + 'shot; ' + RALLY),
    'den-manor': take(DEN + GAME + 'shot; ' + MANOR, '0x1002'),
    'den-castle': take(DEN + GAME + 'shot; ' + CASTLE, '0x12'),
    'den-school': take(DEN + GAME + 'shot; ' + SCHOOL, '0x06'),
    'den-tree': take(TRIP.replace('press RIGHT', 'press LEFT') + TREE, '0x8000002'),
    'den-lunch': take(TRIP + LUNCH, '0x802'),
    'den-hop': take(TRIP + HOP, '0x42'),
}
BN6_ONLY = tuple(SCENES)

# Sync the three reveals at the white flash, then let the nameplates land.
MARKS = {
    'hp-walk': {8: 'out onto the boardwalk', 70: 'the first crossing', 153: 'up the stairs',
                196: 'Battle Lab', 223: 'over the bridge', 260: 'practice ring'},
    'hp-den': {0: 'the guide at the end of the walk', 60: 'beam in the meadow', 90: 'hearts'},
    'hp-pad': {6: 'turn for the Den', 34: 'step on the blue ring', 66: 'beam on the other side',
               84: 'beside Mettaur', 135: 'walk back to the ring', 204: 'home again'},
    'hp-files': {0: 'Chip Archive', 51: 'Mr.Prog greets MegaMan', 136: 'how to file a chip',
                 187: 'the next reward', 272: 'the three choices'},
    'den-rare': {5: 'Piranha on the BtlrCard', 30: 'beam', 45: 'Piranha arrives in the Den'},
    'den-full': {26: 'past the pond', 121: 'the crowd', 149: 'through the flowers'},
    'den-cards': {sample: f'family {n} of 27' for n, sample in enumerate(FAMILY_SAMPLES, 1)},
    'den-fetch': {0: 'toss', 22: 'Mettaur runs out', 33: 'heart', 121: 'past the pond together'},
    'den-song': {0: 'Green Town found', 20: 'past the crossing', 55: 'towards the purple flame'},
    'den-dance': {12: 'at the Jukebox', 24: 'Green Town selected', 72: 'music starts',
                  104: 'Mettaur hops', 156: 'hearts and notes'},
    'den-team': {6: 'Team', 24: 'the Virus Pet Chip', 48: 'Mettaur A', 60: 'flash', 72: 'together'},
    'den-hand': {7: 'Cannon', 14: 'Sword', 28: 'MiniBomb', 42: 'Cannon B', 56: 'Mettaur A in hand'},
    'den-call': {296: 'beam', 314: 'Mettaur joins the fight', 344: 'pick raised',
                 356: 'wave', 368: 'counter', 386: 'enemy deleted'},
    'den-evolve': {146: 'favourite chip', 168: 'feed', 216: 'ready', 244: 'yellow helmet',
                   276: 'ribbons', 298: 'flash', 324: 'red helmet', 340: 'Mettaur V2'},
    'den-gunner': {108: 'first KO in the diary', 270: 'ready', 292: 'green armour',
                   324: 'ribbons', 346: 'flash', 372: 'red armour', 388: 'Gunner V2'},
    'den-swordy': {108: 'first KO in the diary', 270: 'ready', 292: 'purple blade',
                   324: 'ribbons', 346: 'flash', 372: 'golden armour', 388: 'Swordy V2'},
    'den-power': {0: 'chip ready', 18: 'beam', 36: 'red Mettaur', 68: 'pick raised',
                  84: 'counter', 104: 'stunned foe', 128: 'second wave', 135: 'double delete'},
    'den-dig': {54: 'first strike', 126: 'underground', 228: 'last swing', 252: '40 metres'},
    'den-rally': {88: 'single target', 117: 'a linked pair', 126: 'Gunner fires', 135: 'both pop'},
    'den-manor': {63: 'twelve windows lit', 85: 'move the square', 117: 'all sixteen lit'},
    'den-castle': {75: 'vertical sweep', 164: 'line up two cuts', 210: 'horizontal sweep'},
    'den-school': {42: 'first echo', 70: 'in sync', 159: 'second echo', 196: 'three in a row'},
    'den-tree': {17: 'lower bumpers', 54: 'off the right wall'},
    'den-lunch': {76: 'line up the egg', 108: 'perfect'},
    'den-hop': {54: 'between buoys', 90: 'twenty points'},
}
