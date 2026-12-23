"""The title (src/scenes/scene_title.c): PRESS START, the rows of its menu
with and without a saved run (CONTINUE only with one, the cursor on it),
RUNS just below CONTINUE, OPTIONS by its row and by SELECT, and NEW GAME into free space.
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
RUNS = [('do', 'press DOWN; wait 6'), ('expect', 'cursor=runs'),
        ('do', 'press A; wait 20'), ('expect', 'title=runs')]
NEW = [MENU, ('do', 'press UP; wait 6; press A; wait 6'), ('expect', 'title=setup')]
JACK_IN = [
    ('repeat', 'press START; wait 60', 'scene=emu'),
    ('until', 'where=town', 1200),
    ('repeat', 'press START; wait 120', 'camp=0', 5),   # (all three games there: START through the story's opening, base_camp.py)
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
RESUME = [
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 1200),
    ('same', 'layer area zenny'),
]

CONTINUE = [('expect', 'cursor=continue'), *RESUME]

NAVI_LOG = [MENU, ('do', 'press DOWN; wait 6; press A; wait 20'), ('expect', 'screen=navi-log')]

MANY = {
    # The R key is Select. A controller's R shoulder remains a page turn.
    'navi-log-replays': dict(START=FRESH + ' --size 240x160 --pad xbox', STEPS=[
        *NAVI_LOG, ('do', 'press PAD.rightshoulder; wait 6; press PAD.dpdown; press PAD.dpright; shot'),
        ('expect', 'category=Battle'), ('expect', 'award=In sync'),
        ('do', 'press PAD.back; wait 8; shot'), ('expect', 'category=Replays'), ('expect', 'replays=0'),
        ('do', 'press PAD.leftshoulder; press PAD.rightshoulder; press A; press START'),
        ('expect', 'category=Replays'), ('do', 'press KEY.R; wait 8; shot'),
        ('expect', 'category=Battle'), ('expect', 'award=In sync'),
        ('do', 'press PAD.leftshoulder; wait 8'), ('expect', 'award=Home in time'),
        ('do', 'press B; wait 10'), ('expect', 'cursor=navi-log'),
    ]),
    'navi-log-density': dict(START=FRESH + ' --size 720x480', STEPS=[
        *NAVI_LOG, ('expect', 'uidensity=3'), ('expect', 'clippedgoals=0'),
        ('do', 'press R; wait 6; press A; wait 10'), ('expect', 'pinned=yes'),
        ('do', 'press B; wait 10'), ('expect', 'uidensity=1'),
        ('restart', FRESH + ' --size 240x160'), *NAVI_LOG,
        ('expect', 'uidensity=1'), ('expect', 'award=Top marks'), ('expect', 'pinned=yes'),
        ('restart', FRESH + ' --size 640x480'), *NAVI_LOG,
        ('expect', 'uidensity=3'), ('expect', 'award=Top marks'), ('expect', 'pinned=yes'),
    ]),
    'navi-log-pin': dict(START=FRESH, STEPS=[
        *NAVI_LOG, ('expect', 'award=Home in time'), ('expect', 'awards~0/98'), ('expect', 'clippedgoals=0'),
        ('do', 'press R; wait 6; press DOWN; wait 6; press RIGHT; wait 6; press A; wait 10'),
        ('expect', 'award=In sync'), ('expect', 'pinned=yes'),
        ('do', 'press B; wait 10'), ('expect', 'cursor=navi-log'),
        ('restart', FRESH), *NAVI_LOG, ('expect', 'award=In sync'), ('expect', 'pinned=yes'),
        ('do', 'press A; wait 6'), ('expect', 'pinned=no'),
        # (over the front page and the friends' two at the end)
        ('do', 'press L; wait 6; press L; wait 6; press L; wait 6; press L; wait 6; press LEFT; wait 6'),
        ('expect', 'award=Brush fire'), ('expect', 'grade=MEGA'),
        ('do', 'press DOWN; wait 6'), ('expect', 'award=Change of plan'), ('expect', 'grade=GIGA'),
        ('do', 'press LEFT; wait 6'), ('expect', 'award=Fault line'),
        ('do', 'press UP; wait 6; press L; wait 6'), ('expect', 'award=Old faithful'), ('expect', 'grade=STANDARD'),
    ]),
    'navi-log-pages': dict(
        GUARDS="A tap on a page's mark opens it. L and R held go on turning. Emblems earned show on their pages, the first unread one opens the log.",
        # (its finger on the seventh mark, Requests, then on the last one, On duty)
        START=FRESH + ' --size 720x480 --taps 700:481,267;900:615,267', STEPS=[
            *NAVI_LOG, ('expect', 'category=The Net'),
            ('until', 'category=Requests', 700), ('expect', 'award=First request'),
            ('until', 'category=On duty', 300),
            ('do', 'hold R 60; wait 6'), ('expect', 'category!=The Net'), ('do', 'hold L 60; wait 6'), ('expect', 'category=On duty'),
            ('restart', FRESH + ' --dev emblems=59'), *NAVI_LOG,
            ('expect', 'awards=59/98 new 2'), ('expect', 'award=Factory spec'),
            ('do', 'press A; wait 6; press A; wait 6'), ('expect', 'award=Second lap'), ('expect', 'awards~new 1'),
        ]),
    'navi-log-friends': dict(
        GUARDS="The friends' two pages stand at the log's end. A goal of theirs pinned there is still pinned at the next start.",
        START=FRESH, STEPS=[
            *NAVI_LOG, ('expect', 'award=Home in time'), ('expect', 'awards~0/98'), ('expect', 'clippedgoals=0'),
            ('do', 'press L; wait 6'), ('expect', 'category=On duty'), ('expect', 'award=Back to back'),
            ('do', 'press L; wait 6; press A; wait 10'), ('expect', 'award=By the ducks'), ('expect', 'pinned=yes'),
            ('restart', FRESH), *NAVI_LOG, ('expect', 'award=By the ducks'), ('expect', 'pinned=yes'),
        ]),
    # no saved run: PRESS START, then NEW GAME, NAVI LOG and OPTIONS, round; no CONTINUE
    'rows-without-a-save': dict(START=FRESH, STEPS=[
        ('do', 'wait 30'),
        ('expect', 'title=start'),
        ('expect', 'saved=0'),
        ('do', 'press START; wait 6'),
        ('expect', 'title=opening'),              # the prompt is lifting into NEW GAME
        ('until', 'title=menu', 120),
        ('expect', 'cursor=new'),
        ('do', 'press DOWN; wait 6'),
        ('expect', 'cursor=navi-log'),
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
        ('expect', 'cursor=navi-log'),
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
    # a saved run: CONTINUE between NEW GAME and RUNS, the cursor on it, its layer known
    'rows-with-a-save': dict(START=SAVED, STEPS=[
        *SAVE,
        ('do', 'wait 30'),
        ('expect', 'saved=2'),
        MENU,
        ('expect', 'cursor=continue'), *RUNS, ('expect', 'slot=1'),
        ('do', 'press B; wait 6'), ('expect', 'cursor=runs'),
        ('do', 'press DOWN; wait 6'),
        ('expect', 'cursor=navi-log'),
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
    'back-to-start': dict(START=SAVED, STEPS=[
        *SAVE, MENU, *RUNS, ('do', 'press B; wait 6'), ('expect', 'cursor=runs'),
        ('do', 'press B; wait 20'), ('expect', 'title=start'), ('expect', 'slots=1'),
        MENU, *CONTINUE,
    ]),
    'cancel-setup-keeps-checkpoint': dict(START=SAVED, STEPS=[
        *SAVE, *NEW, ('do', 'press B; wait 6'), ('expect', 'title=menu'),
        ('do', 'press DOWN; wait 6'), *CONTINUE,
    ]),
    'quit-before-checkpoint-keeps-run': dict(START=SAVED, STEPS=[
        *SAVE, *NEW, *JACK_IN, ('restart', FRESH), MENU, ('expect', 'saved=2'), *CONTINUE,
    ]),
    'switch-back-to-parked-run': dict(START=SAVED, STEPS=[
        *TWO, *RUNS, ('expect', 'slot=2'),
        ('do', 'press UP; wait 6'), ('expect', 'slot=1'), *RESUME,
        ('restart', FRESH), MENU, *RUNS, ('expect', 'slot=1'),
        ('do', 'press DOWN; wait 6; press A; wait 60'), ('until', 'screen=map', 1200),
        ('expect', 'layer=1'),
    ]),
    'continue-last-of-two': dict(START=SAVED, STEPS=[
        *TWO, ('expect', 'cursor=continue'), ('do', 'press A; wait 60'),
        ('until', 'screen=map', 1200), ('expect', 'layer=1'),
    ]),
    'full-list-and-guarded-abandon': dict(START=SAVED, STEPS=[
        *TWO, *RUNS, ('do', 'press DOWN; wait 6; press A; wait 6'), ('expect', 'title=setup'),
        ('do', 'press B; wait 6'), ('expect', 'title=runs'), ('expect', 'slot=3'),
        ('do', 'press A; wait 6'),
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
    'switch-via-return-to-title': dict(START=SAVED, STEPS=[
        *TWO, *RUNS, ('do', 'press UP; wait 6'), *RESUME,
        ('do', 'wait 60; press START; wait 40; press UP; press UP; press A; wait 60'),
        ('expect', 'screen=options-display'), ('do', 'press L; wait 20; press UP; wait 12'),
        ('expect', 'line=title'), ('do', 'press A; wait 12; press LEFT; wait 6; press A; wait 60'),
        ('expect', 'title=menu'), ('expect', 'cursor=continue'), ('expect', 'slots=2'),
        *RUNS, ('expect', 'slot=1'),
        ('do', 'press DOWN; wait 6; press A; wait 60'), ('until', 'screen=map', 1200),
        ('expect', 'layer=1'),
    ]),
    'defeat-closes-only-that-run': dict(START=SAVED, STEPS=[
        *TWO, ('restart', FRESH + ' --dev onehit,fragile'), MENU,
        ('do', 'press A; wait 60'), ('until', 'screen=map', 1200),
        ('expect', 'layer=1'), ('do', 'foes 01@52 01@41 01@63'),
        ('until', 'phase=custom', 1200),
        ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
        ('repeat', 'mash B 30', 'down>=1'),
        ('until', 'doing=gameover|scene=title', 3000),
        ('repeat', 'press A; wait 60', 'scene=title', 30),
        ('expect', 'title=summary'), ('expect', 'ended=deleted'),
        ('repeat', 'press A; wait 40', 'title=start'),
        ('expect', 'runs=1'), ('expect', 'slots=1'), ('expect', 'saved=2'), MENU, *CONTINUE,
    ]),
    'one-run-from-title': dict(START=SAVED, STEPS=[
        *SAVE, MENU, *RUNS, ('expect', 'slot=1'),
        ('do', 'press START; wait 6; press DOWN; wait 6; press A; wait 6'),
        ('expect', 'asks=no'), ('do', 'press LEFT; wait 6; press A; wait 6'),
        ('expect', 'slots=0'), ('do', 'press B; wait 6'), ('expect', 'cursor=new'),
        ('restart', FRESH), MENU, ('expect', 'saved=0'), ('expect', 'runs=0'),
    ]),
    'unreadable-slot-stays-reserved': dict(START=SAVED, STEPS=[
        *SAVE, ('damage', 'run.sav'), ('restart', FRESH), MENU,
        ('do', 'press A; wait 20'), ('expect', 'title=runs'), ('expect', 'slotdepth=-1'),
        ('do', 'press A; wait 30'), ('expect', 'title=runs'),
        ('do', 'press DOWN; wait 6; press A; wait 6'), *JACK_IN, *CHECKPOINT, MENU,
        ('expect', 'slots=2'), ('untouched', 'run.sav'),
        *RUNS, ('expect', 'slot=2'), ('expect', 'slotdepth=1'),
    ]),
    'same-seed-separate-runs': dict(START=SAVED, STEPS=[
        *SAVE, *NEW,
        ('do', 'press UP; wait 6; press A; wait 6;' + ' press RIGHT; wait 4;' * 7 +
               ' press UP; wait 4; press UP; wait 4; press UP; wait 4; press A; wait 6'),
        ('expect', 'seed=00000003'), *JACK_IN, *CHECKPOINT, MENU,
        *RUNS, ('expect', 'slotseeded=yes'), ('keep', 'slotframes'),
        ('do', 'press UP; wait 6'), ('expect', 'slotseeded=no'), *RESUME,
        ('restart', FRESH), MENU, *RUNS, ('do', 'press DOWN; wait 6'),
        ('expect', 'slotseeded=yes'), ('same', 'slotframes'),
        ('do', 'press UP; wait 6; press START; wait 6; press DOWN; wait 6; press A; wait 6'),
        ('do', 'press LEFT; wait 6; press A; wait 6'), ('expect', 'slots=1'),
        ('restart', FRESH), MENU, ('expect', 'saved=1'),
        ('do', 'press A; wait 60'), ('until', 'screen=map', 1200), ('expect', 'layer=1'),
    ]),
    # Saves and ROMs open from Options' Game page on the title
    'options-opens-saves-and-roms': dict(START=FRESH, STEPS=[
        MENU,
        ('do', 'press DOWN; wait 6; press DOWN; wait 6; press A; wait 20'),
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
