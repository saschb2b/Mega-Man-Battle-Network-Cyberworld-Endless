"""MegaMan walked by the pad in straight lines, wherever a tool walks him: a
turn taken back within a fifth of a second is a wiggle, and in a recording
he slides and shakes (the owner, 25 December 2026: "gone for good and for
future"). The state counts them (docs/devtools/headless-shot.md, A walk
recorded)."""

STRAIGHT = ('expect', 'wiggles=0')


def layer(biome, seed, says, needs=(), flags=''):
    """A layer's floor walked to its exit and onto the next, no random
    battle on the way."""
    return dict(
        START=f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed {seed} --net-biome {biome} --dev quiet{flags}',
        NEEDS=needs,
        GUARDS=f'{says}: walked to its exit by the autopilot without a wiggle.',
        STEPS=[('until', 'layer>=2', 20000), ('until', 'screen=map', 1200), STRAIGHT])


MANY = {
    # the opening of 0.30.0's trailer: a wide floor, whose path went down it in stairs
    'layer/bn5-acdc': layer('x0', 8, "BN5's ACDC Area, wide floors", ('bn5',)),
    'layer/bn4-act5': layer('x22', 5, "BN4's Black Earth", ('bn4',)),
    'layer/central': layer('0', 1, 'Central Area, narrow paths'),
    'layer/sky': layer('2', 2, 'Sky Area, ramps and talkers'),
    # as the docs' clips are walked
    'layer/weak': dict(layer('14', 3, 'The Weather Comp, by the weak autopilot of the clips'),
                       START='CYBERWORLD_AUTOPILOT=weak --scene emu --seed 3 --net-biome 14 --dev quiet'),
    # up to the guardian: the arena's door, and the staging's own steps
    'guardian': dict(
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev quiet,onehit',
        GUARDS="An act's guardian: the way to his arena and the staging's steps up to him without a wiggle.",
        STEPS=[('until', 'screen=battle', 20000), STRAIGHT]),
    # Lan, on the ground of the house and the town, and MegaMan in his HP
    'home': dict(
        START='CYBERWORLD_AUTOPILOT=1 --scene title',
        GUARDS="Lan from his bed to the PC, and MegaMan through his HP to the first way's portal without a wiggle.",
        STEPS=[('repeat', 'press START; wait 40', 'title=menu'), ('repeat', 'press A; wait 40', 'title=setup|title=leaving|scene=emu'),
               ('repeat', 'press START; wait 60', 'scene=emu'), ('until', 'where=layer', 20000), STRAIGHT]),
    'town': dict(
        START='CYBERWORLD_AUTOPILOT=1 --scene town --seed 3 --run-depth 3',
        GUARDS="Lan through a town's streets to its jack-in without a wiggle.",
        STEPS=[('until', 'where=layer', 20000), STRAIGHT]),
    'board': dict(
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 5 --run-depth 5 --dev dark,god,onehit',
        GUARDS="A dark layer's board, from panel to panel and up to the Darkloids, without a wiggle.",
        STEPS=[('until', 'board=move', 4000), ('until', 'layer>=6', 60000), STRAIGHT]),
}

# (a failing one's log names the frame, the place and the way of each wiggle)
for _walk in MANY.values():
    _walk['START'] = 'CYBERWORLD_EMU_DEBUG=1 ' + _walk['START']
