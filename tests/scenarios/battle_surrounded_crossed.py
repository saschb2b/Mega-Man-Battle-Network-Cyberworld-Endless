"""A foe that crosses a Surrounded field (issue #987, reported on Discord by
unprimed_hunter, 30 November 2026: "The game seems to crash when one of
them from the right side teleports to the left side"). A liberation's
battle from level 3 sets MegaMan between the enemy's columns 1-2 and 5-6.
BN6's Shrubby moves anywhere on its side, and one that went from the right
pair to column 1 kept facing left: its attack's walk along its row began at
column 0 and never ended, and the game stood still, BN6's own frame count
stopped. BN5 turns a foe that moved to face MegaMan there; now BN6's
engine does too (docs/rom/liberation.md, A foe's facing after a move;
src/emu/moved_facing.h), and the battle can be won. The whole sweep of
families and fields is tools/field_check.py (docs/devtools/field-check.md)."""

# (the autopilot through the Custom screen and buster; MegaMan unable to fall while the Shrubbies move and attack)
START = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 1 --net-biome 0 --dev god,quiet'

# (Shrubby2 and Shrubby3, BN6's AI 21, which hold AreaGrab: two on the right pair, one on the left, MegaMan at column 3)
FOES = '7A@52 7B@12 7A@23 sides@33 mm@32'

STEPS = [
    ('do', 'wait 300'),
    ('do', f'foes {FOES}'),
    ('until', 'phase=fight', 900),
    ('expect', 'enemynames~Shrubby'),
    # (by frame ~900 of the battle one from the right had crossed and stood the game still)
    ('do', 'wait 2400'),
    ('expect', 'doing=battle'),
    ('do', 'wipe'),                            # every foe's HP 0: the battle won, if the game still runs
    ('until', 'screen=map', 1500),
    ('expect', 'battles=1'),
]
