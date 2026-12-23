"""BN6's programs that work on the net, on a run's layer
(docs/game/navicust.md, 12): Humor's and Poem's words at L, the element
that OilBody, Fish, Battery and Jungle bring, Millions' zenny, and their
bugs where one is forced. Each is put on the board in the PET's NaviCust
and RUN, as a player does."""

ARRIVE = [
    ('do', 'wait 150; mash A 300; wait 20'),        # the arrival's words paged
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('expect', 'held=none'),
]


def start(program, more='', depth=2, seed=3):
    return f'CYBERWORLD_STATE_POS=1 --scene emu --seed {seed} --run-depth {depth} --dev quiet,program={program}{more}'


def board(moves=''):
    """The PET's MegaMan, his NaviCust, the one program there picked up, moved by `moves`, set down, RUN, and out."""
    return [
        ('do', 'press START; wait 30; press DOWN; press DOWN; press DOWN; press A; wait 40; press A; wait 60'),
        ('expect', 'screen=navicust'),
        ('do', f'press A; wait 20; {moves}press A; wait 20'),
        ('repeat', 'press A; wait 40', 'screen=status', 20),
        ('repeat', 'press B; wait 40', 'doing=map', 15),
        ('repeat', 'mash A 60; wait 20', 'chat=closed', 15),      # (MegaMan's word on a bug)
    ]


def said(n):
    """L's answer paged to its end, `n` of the program's own said by now."""
    return [
        ('do', 'press L; wait 30'),
        ('expect', 'chat=open'),
        ('expect', f'lwords={n}'),
        ('repeat', 'mash A 60; wait 20', 'held=none', 30),
    ]


MANY = {
    'humor': dict(START=start(23), STEPS=[*ARRIVE, *board(), ('expect', 'ncpbugs=none'), *said(0), *said(1), *said(1), *said(2), ('do', 'wait 620'), *said(3)]),
    'poem': dict(START=start(24), STEPS=[*ARRIVE, *board(), ('expect', 'ncpbugs=none'), *said(0), *said(1)]),
    'forced': dict(START=start(23), STEPS=[*ARRIVE, *board('press RIGHT; wait 10; press RIGHT; wait 10; '), ('expect', 'ncpbugs~emotion'), *said(0), *said(1)]),
    'fish': dict(START=start(18), STEPS=[*ARRIVE, ('expect', 'lure=none'), *board(), ('expect', 'lure=aqua'), ('expect', 'nextelements~aqua')]),
    'millions': dict(START=start(22), STEPS=[*ARRIVE, ('expect', 'greenzenny~/'), *board(), ('expect', 'greenzenny=2/2')]),
}
