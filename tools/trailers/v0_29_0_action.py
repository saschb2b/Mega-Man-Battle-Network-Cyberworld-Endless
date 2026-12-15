"""The way out of the Den, the broken circuit and the guardians for 0.29.0.

Every shot runs the game on a fresh profile. MARKS counts video frames
at 30 fps from the first captured game frame, as tools/trailer.py does.
See docs/game/bosses/sequence.md and tests/scenarios/boss_bodies.py.
"""
import build


def take(options, first, last, steps=None):
    """The pilot walks ordinary layers. On a legend's layer, start the
    walk at the door so each giant gets the full length of its entrance."""
    if steps:
        script = build.n24_script(steps)[0]
        return options.split(), {}, script, first, last
    return options.split(), {'CYBERWORLD_AUTOPILOT': '1'}, None, first, last


def arena(layer, seed, legend=None):
    args = f'--scene emu --seed {seed} --run-depth {layer} --dev quiet,hp=1000'
    return args + (f',legend={legend}' if legend else '')


# The striped barrier, the blast, the crystal and the open path all
# belong to one meeting on one layer. Keep its cuts in game order.
HEAT = '--scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet,god'
NEST = arena(19, 6)
DUO = arena(37, 3, 58)
ENTER = build.N26A_ARENA + 'wait 550; '
FIGHT = ENTER + build.N26A_FIGHT + 'wait 12; press UP; press RIGHT; wait 18; press B; wait 190'
FRACTURE = ('wait 150; mash A 300; wait 130; hold DOWN+LEFT 110; hold UP+RIGHT 85; '
            'by copy; wait 340')
# Walk out through Lan's front door, page the first visit, then cross the plaza.
WINTER = (build.N24_ROOM + 'place -62 80 3; wait 10; hold DOWN 24; wait 300; '
          'place -78 55 1; wait 10; hold DOWN 30; wait 200; mash A 480; wait 20; '
          'place 44 -50 3; wait 12; hold UP+RIGHT 60; hold DOWN+RIGHT 70; wait 60')

SCENES = {
    'boardwalk': take('--scene emu --seed 5 --run-depth 1 --net-biome 1 --dev quiet', 224, 514),
    'green-run': take('--scene emu --seed 3 --run-depth 2 --net-biome 3 --dev quiet', 600, 1060),
    'weather-run': take('--scene emu --seed 3 --run-depth 2 --net-biome 14 --dev quiet', 560, 850),
    'fracture': take('--scene emu --seed 3 --run-depth 4 --dev quiet,glitch,side=4,glitchstage=5',
                     560, 1100, FRACTURE),
    'snow-tracks': take('--scene town --seed 2 --dev season=1', 1608, 1770, WINTER),
    'bass-cloak': take(arena(15, 5, 47), 848, 1140, ENTER),
    'duo-gold': take(DUO, 860, 1170, ENTER),
    'grey-rise': take(arena(18, 2, 22), 860, 1190, ENTER),
    'beast-roar': take(NEST, 896, 1236, ENTER),
    'beast-fire': take(NEST, 2100, 2450, FIGHT),
    'seal': take(HEAT, 930, 1330),
    'burst': take(HEAT, 2530, 2690),
    'unlock': take(HEAT, 3030, 3590),
}
BN6_ONLY = tuple(name for name in SCENES if name not in ('bass-cloak', 'duo-gold', 'grey-rise', 'fracture'))

MARKS = {
    'boardwalk': {5: 'past Mr.Prog', 27: 'yellow lanes', 59: 'the crossing onto blue',
                  88: 'out on the platform', 121: 'green Mystery Data'},
    'green-run': {0: 'pink bench in the green hub', 88: 'past the dark Navi',
                  121: 'the narrow lane', 190: 'purple flame ahead'},
    'weather-run': {49: 'purple circuit over yellow', 83: 'red Navi on the lower path',
                    104: 'the exit appears on the right', 141: 'beside the exit'},
    'fracture': {16: 'violet panels', 38: 'a second area tears through', 90: 'the floor settles',
                 112: 'copy on the raised platform', 121: 'cyan silhouette', 140: 'body breaks up',
                 158: 'green copy in the beam between two tears', 177: 'a new body takes shape',
                 186: 'dark blue copy', 205: 'cyan again', 233: 'platform pulses'},
    'snow-tracks': {5: 'Lan at the snowy pavement', 28: 'footprints by the plaza',
                    52: 'crossing the road', 67: 'by the shop'},
    'bass-cloak': {32: 'beam', 40: 'the cloak appears', 51: 'Bass faces MegaMan',
                   65: 'nameplate', 116: 'The Cloaked Wanderer'},
    'duo-gold': {21: 'flash', 27: 'beam', 32: 'fist from above', 37: 'fall',
                 53: 'Duo SP lands', 75: 'nameplate', 138: 'The Judging Comet'},
    'grey-rise': {24: 'field darkens', 28: 'beam', 34: 'violet flame', 40: 'the flame spreads',
                  57: 'NebulaGrey V2 over the blue core', 80: 'nameplate', 113: 'The darkness itself'},
    'beast-roar': {23: 'white flash to 41', 47: 'flash clearing', 51: 'crouch',
                   64: 'Gregar rears up', 82: 'nameplate', 129: 'The Cybeast', 161: 'It copies everything'},
    'beast-fire': {0: 'clash', 24: 'jump', 42: 'rock hit', 89: 'Gregar lands',
                   97: 'yellow warning', 109: 'flames', 121: 'all three rows burn', 169: 'clear'},
    'seal': {34: 'approach the gate', 80: 'letterbox', 86: 'Run saved in the lower bar',
             97: 'striped barrier', 111: 'notice gone', 118: 'HeatMan appears', 124: 'first pose',
             139: 'nameplate', 165: 'arms up', 200: 'fade'},
    'burst': {0: 'battle start banner', 19: 'MegaMan moves', 29: 'hit on HeatMan',
              39: 'explosions', 75: 'deletion'},
    'unlock': {9: 'logout', 12: 'beam', 22: 'blue crystal', 36: 'camera returns',
               68: 'dialogue', 106: 'program choice', 164: 'clear view of the road',
               172: 'striped barrier', 181: 'barrier drops', 184: 'path open', 212: 'mail',
               222: 'walk', 270: 'approach the pad', 280: 'fade'},
}
