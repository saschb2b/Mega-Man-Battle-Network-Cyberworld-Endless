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


FORCED = 'press RIGHT; wait 10; press RIGHT; wait 10; '     # a part of it past the board's edge


def start(program, dev='quiet', depth=2, seed=3):
    return f'CYBERWORLD_STATE_POS=1 --scene emu --seed {seed} --run-depth {depth} --dev {dev},program={program}'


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


def walk(moves, bugs, end):
    """Fish on the board; then 0x90 walked at most, and the layer after it.
    BN6's odds are 0 there for every class a layer's map has, and the
    battle floor waits for 0x100: a battle is the encounter bug's alone."""
    return dict(START=start(18, 'god'), STEPS=[*ARRIVE, *board(moves), ('expect', f'ncpbugs{bugs}'), ('do', 'wait 37; ' + 'hold RIGHT 12; hold LEFT 12; ' * 6), ('expect', end)])


MANY = {
    'humor': dict(START=start(23), STEPS=[*ARRIVE, *board(), ('expect', 'ncpbugs=none'), *said(0), *said(1), *said(1), *said(2), ('do', 'wait 620'), *said(3)]),
    'poem': dict(START=start(24), STEPS=[*ARRIVE, *board(), ('expect', 'ncpbugs=none'), *said(0), *said(1)]),
    # Its words still said, and the emotion window's bug in a battle
    'forced': dict(START=start(23, 'quiet,god'), STEPS=[
        *ARRIVE, *board(FORCED), ('expect', 'ncpbugs~emotion'), *said(0), *said(1),
        ('do', 'battle'), ('until', 'phase=custom', 1200), ('expect', 'emotion=calm'),
        ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
        ('repeat', 'wait 20', 'emotion=angry', 90), ('repeat', 'wait 20', 'emotion=synchro', 90), ('repeat', 'wait 20', 'emotion=worried', 90),
    ]),
    'fish': dict(START=start(18), STEPS=[
        *ARRIVE, ('expect', 'lure=none'), ('expect', 'nextelements!~aqua'), *board(), ('expect', 'lure=aqua'), ('expect', 'nextelements~aqua'),
        ('do', 'battle'), ('until', 'phase=custom', 1200), ('expect', 'battle=random'), ('expect', 'enemynames~Piranha'),
    ]),
    'encounter-bug': walk(FORCED, '~encounter', 'screen=battle'),
    'encounter-none': walk('', '=none', 'screen=map'),
    'millions': dict(START=start(22), STEPS=[
        *ARRIVE, ('expect', 'greenzenny~/'), *board(), ('expect', 'greenzenny=2/2'), ('keep', 'chips zenny'),
        ('do', 'by green; press A; wait 30'), ('repeat', 'mash A 60; wait 20', 'held=none', 30), ('expect', 'greentaken=1'),
        ('same', 'chips'), ('moved', 'zenny', 125),
    ]),
}
