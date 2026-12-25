"""Where MegaMan begins a battle (docs/game/progression/encounter-groups.md,
MegaMan's panel). A group's battle takes a field of its area's, and BN6's own
battles have him at column 1 where that field has a hole, poison or a
conveyor at column 2, row 2: a player began over the hole and on the poison.
A layer's first battle by its seed, one on each. And the race without a hit,
whose squad was a WuNote on ice in two layers of five of BN5's Undernet: a
step slid MegaMan into its bushes, and the race was lost."""

NEEDS = ('bn5', 'bn4')


def first(seed, depth, guards, area=''):
    """The layer's first battle, on a field whose column 2, row 2 is not to stand on."""
    return dict(GUARDS=guards, NEEDS=NEEDS,
                START=f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed {seed} --run-depth {depth} {area}--dev quiet', STEPS=[
        ('do', 'battle'),
        ('until', 'phase=custom', 2500),
        ('expect', 'battle=random'),
        ('expect', 'megaman=stands column 1 row 2'),     # (column 2 again: the seed's battle is another, or the bug)
        ('expect', 'megamanpanel=plain'),
    ])


def race(seed):
    return f'--scene emu --seed {seed} --run-depth 14 --net-biome x5 --dev quiet,duels=1'


# (every WuNote of this layer's records stands on ice: family 52, BN5's AI 26. These four seeds' first squads held one)
SQUAD = [('do', 'wait 5'), ('expect', 'duel=waiting'), ('expect', 'rung=1'), ('expect', 'duelsquad!~52/')]

MANY = {
    'hole': first(18, 2, 'A field with a hole at column 2, row 2 (BN6\'s 0x1B): MegaMan begins beside it.'),
    'poison': first(10, 5, 'A field with poison there (0x80): MegaMan begins beside it.', area='--net-biome 10 '),
    'conveyor': first(6, 2, 'A field with a conveyor there (0x92): MegaMan begins beside it.'),
    'no-hit-race': dict(
        GUARDS="ProtoMan's race without a hit never has a WuNote beside ice, whose bushes MegaMan slides into.",
        NEEDS=NEEDS, START=race(3), STEPS=SQUAD + [step for seed in (5, 7, 8) for step in [('restart', race(seed)), *SQUAD]]),
}
