"""BN6's programs that work on the net, on a run's layer
(docs/game/navicust.md, 12): Humor's and Poem's words at L, the element
OilBody, Fish, Battery and Jungle bring, Millions' zenny. Each is put on the
board in the PET's NaviCust and RUN, as a player does."""
import cw_routes

LAYER = '--scene emu --seed 5 --run-depth 2 --dev quiet,god,'


def start(program, dev='', depth=2, seed=5):
    return f'CYBERWORLD_STATE_POS=1 --scene emu --seed {seed} --run-depth {depth} --dev quiet,god,program={program}{dev}'


# the layer's arrival; then the PET's MegaMan, his NaviCust, the program set down where it is picked up, RUN, and out
ARRIVE = [('do', cw_routes.ROUTES['layer'].steps)] if hasattr(cw_routes, 'ROUTES') and hasattr(cw_routes.ROUTES.get('layer', None), 'steps') else [('do', 'wait 150')]


def board(place='press A; wait 20'):
    return [
        ('do', 'press START; wait 30; press DOWN; press DOWN; press DOWN; press A; wait 40; press A; wait 60'),
        ('expect', 'screen=navicust'),
        ('do', 'press A; wait 20; ' + place),
        ('repeat', 'press A; wait 40', 'screen=status', 20),
        ('repeat', 'press B; wait 40', 'doing=map', 15),
    ]


MANY = {
    'humor': dict(START=start(23), STEPS=[*ARRIVE, *board(), ('expect', 'lwords=0')]),
}
