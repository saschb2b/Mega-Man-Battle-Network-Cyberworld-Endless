"""The busting level by BN6's own times: a boss's (30, 40 and 50 seconds)
for a Navi, a virus battle's (5, 12 and 36) for viruses. Every guardian was
judged by a virus's: HeatMan deleted in 21 seconds without a hit was a 7,
and an S out of reach (three players on Discord, 23 December 2026). The
foes are held in place, MegaMan stands still and is never hit, uses no
Cross and counters nothing: the time alone moves the level."""

# (quiet: no random battle on the way; the older nets' areas off: BN6's own HeatMan, and Mettaur)
GUARDIAN = '--scene emu --seed 3 --run-depth 3 --net-biome 0 --guardian 1 --dev quiet'
LAYER = 'layer --seed 15 --net-biome 0 --dev quiet'

DOOR = [
    ('do', 'wait 150; mash A 300; by arena; wait 60; mash A 120; by arena; wait 5; hold AHEAD 90; wait 30'),
    ('repeat', 'press A; wait 10', 'phase=custom', 200),
    ('expect', 'battle=guardian'),
]


def foes(spec):
    return [('do', f'foes {spec}'), ('until', 'phase=custom', 900)]


def won_in(seconds, by, level):
    """No chip picked, the foes held, deleted as the battle's own clock nears `seconds` (a Navi's deletion runs it on
    for a second and a half, a virus's for half a second)."""
    end = 95 if by == 'boss' else 37
    return [
        ('expect', f'bustingby={by}'),
        ('do', 'wait 40'),
        ('repeat', 'press START; wait 12; press A; wait 30', 'phase=fight'),
        ('do', f'status paralysis 4000; wait {seconds * 60 - end - 60}'),
        ('do', 'wipe'),
        ('until', 'phase=results', 600),
        ('expect', 'result=won'),
        ('expect', f'busting={level}'),
    ]


MANY = {
    'guardian': dict(
        START=GUARDIAN, STEPS=DOOR + won_in(20, 'boss', 11),
        GUARDS='A guardian deleted cleanly in 20 seconds: Busting LV. S (11), by a boss\'s times.'),
    'guardian-slow': dict(
        START=GUARDIAN, STEPS=DOOR + won_in(45, 'boss', 9),
        GUARDS='The same guardian in 45 seconds: a 9, past a boss\'s first two times.'),
    'navi': dict(
        START=LAYER, STEPS=foes('103@52') + won_in(20, 'boss', 11),
        GUARDS='A Navi met outside an arena, as a Server\'s SP Navi is (HeatMan SP): S in 20 seconds too.'),
    'virus': dict(
        START=LAYER, STEPS=foes('01@52') + won_in(20, 'virus', 7),
        GUARDS='A Mettaur in 20 seconds: a 7, by a virus battle\'s times, as ever.'),
}
