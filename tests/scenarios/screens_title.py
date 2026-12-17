"""The title (src/scenes/scene_title.c): PRESS START, the rows of its menu
with and without a saved run (CONTINUE only with one, the cursor on it),
OPTIONS by its row and by SELECT, and NEW GAME into free space.
"""

FRESH = '--scene title'
# (a run saved on its second layer: its arrival's words paged, then the quit's save)
SAVED = '--scene emu --seed 3 --run-depth 2 --dev quiet'
SAVE = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('keep', 'layer area zenny'),
    ('restart', FRESH),
]
MENU = ('repeat', 'press START; wait 40', 'title=menu')
NEW = [MENU, ('do', 'press UP; wait 6; press A; wait 6'), ('expect', 'title=setup')]
JACK_IN = [
    ('repeat', 'press START; wait 60', 'scene=emu'),
    ('until', 'where=town', 1200),
    ('do', 'wait 40; mash A 460; wait 30'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
]
CHECKPOINT = [
    ('do', 'place -40 -8 7; wait 10; press R; wait 500'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('do', 'place 267 0 1; wait 10; hold UP+RIGHT 25'),
    ('until', 'where=layer', 1200),
    ('do', 'wait 150'),
    ('repeat', 'press A; wait 30', 'screen=reward-pick', 40),
    ('repeat', 'wait 30', 'pickready=yes'),
    ('do', 'press A; wait 30'),
    ('repeat', 'press A; wait 30', 'chat=closed', 20),
    ('until', 'screen=map', 600),
    ('restart', FRESH),
]
TWO = [*SAVE, *NEW, *JACK_IN, *CHECKPOINT, MENU, ('expect', 'slots=2')]
CONTINUE = [
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 1200),
    ('same', 'layer area zenny'),
]

MANY = {
    # no saved run: PRESS START, then NEW GAME and OPTIONS, round; no CONTINUE
    'rows-without-a-save': dict(START=FRESH, STEPS=[
        ('do', 'wait 30'),
        ('expect', 'title=start'),
        ('expect', 'saved=0'),
        ('do', 'press START; wait 6'),
        ('expect', 'title=opening'),              # the prompt is lifting into NEW GAME
        ('until', 'title=menu', 120),
        ('expect', 'cursor=new'),
        ('do', 'press DOWN; wait 6'),
        ('expect', 'cursor=options'),
        ('do', 'press DOWN; wait 6'),
        ('expect', 'cursor=new'),
        ('do', 'press UP; wait 6'),
        ('expect', 'cursor=options'),
        ('do', 'press A; wait 40'),               # OPTIONS, the last row
        ('expect', 'screen=options-display'),
        ('do', 'press B; wait 20'),
        ('expect', 'screen=title'),
        ('expect', 'title=menu'),
        ('expect', 'cursor=options'),
    ]),
    # The band is already on NEW GAME during the lift. The press that
    # opened it cannot take that row, even if held through the last frame.
    'start-held-through-the-lift': dict(START=FRESH + ' --pad xbox', STEPS=[
        ('do', 'wait 30; hold PAD.start 24'),
        ('expect', 'title=opening'),
        ('do', 'hold PAD.start 1'),
        ('expect', 'title=menu'),
        ('do', 'hold PAD.start 30; wait 6'),
        ('expect', 'title=menu'),
        ('expect', 'cursor=new'),
        ('do', 'press PAD.dpdown'),
        ('expect', 'cursor=options'),
    ]),
    # A starts as START does
    'a-is-start': dict(START=FRESH, STEPS=[
        ('repeat', 'press A; wait 40', 'title=menu', 3),
        ('expect', 'cursor=new'),
    ]),
    # SELECT: Options from PRESS START and from the menu, B back to where it was
    'select-is-options': dict(START=FRESH, STEPS=[
        ('do', 'wait 60; press SELECT; wait 40'),
        ('expect', 'screen=options-display'),
        ('do', 'press B; wait 20'),
        ('expect', 'title=start'),
        MENU,
        ('do', 'press SELECT; wait 40'),
        ('expect', 'screen=options-display'),
        ('do', 'press B; wait 20'),
        ('expect', 'title=menu'),
        ('expect', 'cursor=new'),
    ]),
    # a saved run: CONTINUE between NEW GAME and OPTIONS, the cursor on it, its layer known
    'rows-with-a-save': dict(START=SAVED, STEPS=[
        *SAVE,
        ('do', 'wait 30'),
        ('expect', 'saved=2'),
        MENU,
        ('expect', 'cursor=continue'),
        ('do', 'press DOWN; wait 6'),
        ('expect', 'cursor=options'),
        ('do', 'press DOWN; wait 6'),
        ('expect', 'cursor=new'),
        ('do', 'press DOWN; wait 6'),
        ('expect', 'cursor=continue'),
        ('repeat', 'press A; wait 40', 'scene=emu'),
        ('until', 'screen=map', 1200),
        ('same', 'layer area zenny'),
    ]),
    'cancel-setup-keeps-checkpoint': dict(START=SAVED, STEPS=[
        *SAVE, *NEW, ('do', 'press B; wait 6'), ('expect', 'title=menu'),
        ('do', 'press DOWN; wait 6'), *CONTINUE,
    ]),
    'quit-before-checkpoint-keeps-run': dict(START=SAVED, STEPS=[
        *SAVE, *NEW, *JACK_IN, ('restart', FRESH), MENU, ('expect', 'saved=2'), *CONTINUE,
    ]),
    'switch-back-to-parked-run': dict(START=SAVED, STEPS=[
        *TWO, ('do', 'press A; wait 6'), ('expect', 'title=runs'), ('expect', 'slot=2'),
        ('do', 'press UP; wait 6'), ('expect', 'slot=1'), *CONTINUE,
        ('restart', FRESH), MENU, ('do', 'press A; wait 6'), ('expect', 'slot=1'),
        ('do', 'press DOWN; wait 6; press A; wait 60'), ('until', 'screen=map', 1200),
        ('expect', 'layer=1'),
    ]),
    'full-list-and-guarded-abandon': dict(START=SAVED, STEPS=[
        *TWO, ('do', 'press A; wait 6; press DOWN; wait 6; press A; wait 6'),
        ('expect', 'title=setup'), *JACK_IN, *CHECKPOINT, MENU, ('expect', 'slots=3'),
        ('do', 'press UP; wait 6; press A; wait 6'), ('expect', 'title=runs'), ('expect', 'slot=3'),
        ('do', 'press START; wait 6; press DOWN; wait 6; press A; wait 6'), ('expect', 'asks=no'),
        ('do', 'press A; wait 6'), ('expect', 'slots=3'),
        ('do', 'press START; wait 6; press DOWN; wait 6; press A; wait 6; press LEFT; wait 6'),
        ('expect', 'asks=yes'), ('do', 'press B; wait 6'), ('expect', 'slots=3'),
        ('do', 'press START; wait 6; press DOWN; wait 6; press A; wait 6; press LEFT; wait 6; press A; wait 6'),
        ('expect', 'slots=2'), ('expect', 'runs=0'),
        ('restart', FRESH), MENU, ('expect', 'slots=2'),
    ]),
    # Saves and ROMs open from Options' Game page on the title
    'options-opens-saves-and-roms': dict(START=FRESH, STEPS=[
        MENU,
        ('do', 'press DOWN; wait 6; press A; wait 20'),
        ('expect', 'screen=options-display'),
        ('repeat', 'press L; wait 20', 'screen=options-game', 3),
        ('repeat', 'press UP; wait 6', 'line=roms', 4),
        ('do', 'press A; wait 20'),
        ('expect', 'scene=launcher'),
        ('do', 'press B; wait 20'),
        ('expect', 'scene=title'),
        ('do', 'press SELECT; wait 20'),
        ('expect', 'screen=options-game'),
        ('repeat', 'press UP; wait 6', 'line=saves', 4),
        ('do', 'press A; wait 20'),
        ('expect', 'scene=saves'),
        ('do', 'press B; wait 20'),
        ('expect', 'scene=title'),
        ('expect', 'title=menu'),
    ]),
}
