"""No installer writes over another's bytes, whichever games' ROMs are
read: the core's start with BN6's ROM alone, with BN5's, with BN4's and
with both, then a battle, counts no write or hook of one installer over
another's (src/emu/claims.c, the state's `claims`). With all three the
claims kept past 2048 ranges went unlooked at until 0.26.0's work, and
five were told: the Souls' entries in the Navis' grown overlay tables
claimed as the families' and as BN4's Souls' companions', where those
tables are the Navis' room's, and MeddySoul's hook on the Souls' moved
code claimed as the capsules' own (docs/engine/emulation/free-space.md,
An overrun is told)."""

# (the release's boot check: a dark layer's board, BN5's Souls and BN4's, MegaMan unhurt; the layer's next battle)
START = '--scene emu --seed 5 --run-depth 5 --dev dark,souls=64,god'
STEPS = [
    ('until', 'where=layer', 3000),
    ('expect', 'claims=0'),
    ('do', 'battle'),
    ('until', 'screen=battle', 3000),
    ('expect', 'claims=0'),
]

MANY = {
    'bn6-alone': dict(START=START, GUARDS="BN6's ROM alone: no installer's write or hook over another's", STEPS=STEPS),
    'bn5': dict(START=START, NEEDS=('bn5',), GUARDS="BN5's ROM beside BN6's: no installer's write or hook over another's", STEPS=STEPS),
    'bn4': dict(START=START, NEEDS=('bn4',), GUARDS="BN4's ROM beside BN6's: no installer's write or hook over another's", STEPS=STEPS),
    'all': dict(START=START, NEEDS=('bn5', 'bn4'),
                GUARDS="BN6's, BN5's and BN4's ROMs: every claim kept and looked at, none over another's (the Souls' overlay kinds, "
                       "MeddySoul's hook on the moved code)",
                STEPS=STEPS),
}
