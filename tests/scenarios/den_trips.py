"""Three more residents. Play the actual inputs, including flipper returns,
the cooling time between dishes and steering during a jump."""

HOME = 'CYBERWORLD_STATE_POS=1 --scene home --run-depth 7 --seed 3 --dev god,onehit,viruses='
TREE, LUNCH, TANK = (HOME + hex(2 | 1 << ai) for ai in (27, 11, 6))
BACK = [('do', 'press B; wait 28'), ('expect', 'pond~game 0'), ('same', 'pos'), ('same', 'folder')]


def enter(ai):
    turn = 'LEFT' if ai == 27 else 'RIGHT'  # Gunner is also home.
    return [
        ('do', 'wait 590; mash A 600; wait 60; place 176 118 3; wait 30; press A; wait 175'),
        ('expect', 'place=Virus Den'), ('keep', 'pos'), ('keep', 'folder'),
        ('do', f'press L; wait 22; press {turn}; wait 13; press UP; wait 13'),
        ('expect', f'den~{ai} action 0'), ('do', 'hold A 85; wait 8'),
        ('expect', f'play~{ai} window 0'),
    ]


def record(ai, start, score, bit):
    return [
        ('expect', f'story~{score} best {score} round 0 care 1'),
        ('expect', f'pond~keepsakes {bit}'), ('expect', 'play~replay 1'),
        ('do', 'hold A 90; wait 6'), ('expect', f'story~0 best {score} round 1 care 1'),
    ] + BACK + [('restart', start)] + enter(ai) + [
        ('expect', f'story~0 best {score} round 1 care 1'), ('expect', f'pond~keepsakes {bit}'),
    ] + BACK


def taps(*times):
    # Frames from the start of cooking. The first tap opens the stove 30 frames earlier.
    return '; '.join(f'hold A 2; wait {b - a - 2}' for a, b in zip(times, times[1:]))


GRILL = taps(0, 8, 16, 24, 32, 40, 61, 85, 109, 133, 157, 222)


def hop(ticks):
    turn = 'LEFT' if ticks < 0 else 'RIGHT'
    return ('do', f'wait 41; hold {turn} {abs(ticks)}; wait {60 - abs(ticks)}')


MANY = {
    'tree-pinball': dict(
        GUARDS="Hit the switches off both bats, shoot through all four gates and keep the result.",
        START=TREE + ' --pad xbox',
        STEPS=enter(27) + [
            ('expect', 'pinball~0 balls 3 lit 0'), ('expect', 'pinball~scroll 116'),
            ('do', 'wait 76; hold A 2; wait 26'), ('expect', 'pinball~2 balls 3 lit 0'),
            ('expect', 'story~0 best 0'), ('do', 'wait 22'), ('expect', 'pinball~lit 10 gates 0'),
            ('expect', 'pinball~scroll 0'), ('do', 'wait 24'), ('expect', 'pinball~lit 14 gates 0'),
            ('do', 'wait 18'), ('expect', 'pinball~scroll 116'), ('do', 'hold R 2'),
            ('expect', 'pinball~lit 14 gates 0 flip 0 2'), ('do', 'wait 60; hold L 3'),
            ('expect', 'pinball~lit 15 gates 0 flip 3 0'), ('expect', 'story~210 best 0'),
            ('do', 'wait 36'), ('expect', 'pinball~4 balls 3 lit 15 gates 1'), ('expect', 'pinball~scroll 0'),
            ('expect', 'story~410 best 0 round 0 care 0'),
            ('do', 'wait 78; hold A 2; wait 134; hold L 2; wait 13; hold R 2; wait 39; hold R 3; wait 37'),
            ('expect', 'pinball~lit 15 gates 2'), ('expect', 'story~820 best 0'),
            ('do', 'wait 66; hold A 2; wait 93; hold L 2; wait 63; hold L 2; wait 42'),
            ('expect', 'pinball~lit 15 gates 3'), ('expect', 'story~1240 best 0'),
            ('do', 'wait 89; hold A 2; wait 46; hold R 1; wait 62; hold R 1; wait 210'),
            ('expect', 'pinball~lit 15 gates 4'),
        ] + record(27, TREE, 1660, 32),
    ),
    'drain': dict(
        GUARDS="A held bat rises once. A straight shot drains. Holding launch cannot spend the next ball.",
        START=TREE,
        STEPS=enter(27) + [
            ('do', 'hold L 30'), ('expect', 'pinball~flip 6 0'), ('do', 'wait 19; hold A 200'),
            ('expect', 'pinball~0 balls 2 lit 0'), ('do', 'wait 28; press A; wait 152'),
            ('expect', 'pinball~0 balls 1 lit 0'), ('do', 'wait 64; hold A 229'),
            ('expect', 'story~0 best 0 round 0 care 1'), ('expect', 'play~replay 1'),
        ] + BACK,
    ),
    'visit': dict(
        GUARDS="Call Mettaur, play a round with Quaker, and keep the same call chip.",
        START=TANK,
        STEPS=enter(6)[:2] + [
            ('do', 'press L; wait 30; press A; wait 12; press A; wait 12; press B; wait 20'),
            ('expect', 'partner~1 chip 768 A hp 40 form V1'), ('keep', 'partner'),
        ] + enter(6)[2:] + [
            ('keep', 'resident6'), ('do', 'press A; wait 150; press A; wait 180'),
            ('expect', 'story~0 best 0 round 0 care 1'), ('same', 'resident6'),
        ] + BACK + [('same', 'partner')],
    ),
    'lunch-rush': dict(
        GUARDS="Serve five three-star lunches. Carry heat to the next pan and wait before feeding a cooler one.",
        START=LUNCH,
        STEPS=enter(11) + [
            ('expect', 'lunch~0 tick 0 heat 0'),
            ('do', taps(-30, 8, 16, 26, 50, 74, 98, 122, 146, 170, 179)),
            ('expect', 'story~0 best 0'), ('do', 'wait 1'), ('expect', 'story~224 best 0'),
            ('expect', 'lunch~good 164 grade 3'), ('do', 'wait 42'), ('expect', 'lunch~1 tick 0 heat 18 goal 29'),
            ('do', taps(0, 21, 45, 69, 93, 117, 141, 165, 222)), ('expect', 'story~464 best 0'),
            ('do', GRILL), ('expect', 'story~668 best 0'), ('expect', 'lunch~3 tick 0 heat 42 goal 29'),
            ('do', 'wait 21; ' + taps(21, 45, 69, 93, 117, 141, 165, 222)),
            ('expect', 'story~908 best 0'), ('do', GRILL + '; wait 52'), ('expect', 'pond~hits 5'),
        ] + record(11, LUNCH, 1110, 64),
    ),
    'cold-lunch': dict(
        GUARDS="The stove opens before heat arrives. Holding the key does not stoke it again.",
        START=LUNCH,
        STEPS=enter(11) + [
            ('do', 'hold A 30'), ('expect', 'lunch~tick 0 heat 0'), ('do', 'hold A 8'),
            ('expect', 'lunch~tick 8 heat 16'), ('do', 'hold A 1200'),
            ('expect', 'story~0 best 0 round 0 care 1'), ('expect', 'play~replay 1'),
            ('do', 'wait 6; hold A 85; wait 6; hold A 275'), ('expect', 'lunch~1 tick 23 heat 0 goal 91'),
            ('do', 'wait 940'), ('expect', 'story~0 best 0 round 1 care 1'), ('expect', 'play~replay 1'),
        ] + BACK,
    ),
    'buoy-hop': dict(
        GUARDS="Steer in flight. The centre pays on landing, including a drifting float. Reach the surface.",
        START=TANK,
        STEPS=enter(6) + [
            ('expect', 'bounce~0 tick 0 x 120 target 60'), ('do', 'press A; wait 7; hold LEFT 20; wait 39'),
            ('expect', 'bounce~2 tick 59 x 60'), ('expect', 'story~0 best 0'), ('do', 'wait 1'),
            ('expect', 'bounce~lives 2 chain 1 gain 15'),
            *[hop(n) for n in (40, -40, 29, -27, 40, -40, 29, 13, -13, -13, 13)],
            ('expect', 'bounce~lives 2 chain 12 gain 70'), ('do', 'wait 69'),
        ] + record(6, TANK, 510, 128),
    ),
    'splash': dict(
        GUARDS="After a fall wait for another deliberate jump. Two falls earn care at zero.",
        START=TANK,
        STEPS=enter(6) + [
            ('do', 'hold A 260'), ('expect', 'bounce~0 tick 0 x 120 target 60 lives 1'),
            ('do', 'wait 6; press A; wait 180'), ('expect', 'story~0 best 0 round 0 care 1'),
            ('expect', 'pond~keepsakes 128'),
        ] + BACK,
    ),
    **{
        f'leave-{ai}': dict(
            GUARDS="Quitting mid-action keeps the same deal, folder, position and care.",
            START=start,
            STEPS=enter(ai) + [('do', 'press A; wait 23')] + BACK + [
                ('expect', 'pond~keepsakes 0'), ('restart', start),
            ] + enter(ai) + [('expect', 'story~0 best 0 round 0 care 0')] + BACK,
        ) for ai, start in ((27, TREE), (11, LUNCH), (6, TANK))
    },
}
