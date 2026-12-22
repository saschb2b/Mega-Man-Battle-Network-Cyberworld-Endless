"""A run's end on the title (src/scenes/title_summary.c): the RESULT and the
RECORDS of a run MegaMan was deleted in and of a short net won, what the
profile holds after them (its runs, best layer and marks, kept by the next
start), no CONTINUE left, and the way on: NEW GAME, the JACK-IN SETUP with
what the run opened, the next run."""

# (a layer walked by the autopilot; fragile: the first hit deletes MegaMan)
LOST = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 4 --dev fragile'
# (the short net's last layer, the Cybeast's Nest, its foes at 1 HP: its fall wins the run)
WON = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --setup short --run-depth 10 --dev onehit,god,hp=1000'
MENU = ('repeat', 'press START; wait 40', 'title=menu')
ALL_MARKS = ('gregar:6,1,30,23 std:37,4,29,16 mega:67,4,30,16 giga:98,4,29,16 pa:128,4,27,16 '
             'bass:156,4,16,16 protoman:173,2,28,21 s:202,4,31,17')
NEXT = [   # the way on from the title: NEW GAME, the setup (a profile with a run behind it), the next run
    MENU,
    ('expect', 'saved=0'),                        # the run is over: no CONTINUE
    ('expect', 'cursor=new'),
    ('repeat', 'press A; wait 40', 'title=setup', 3),
]

MANY = {
    'deleted': dict(START=LOST, STEPS=[
        ('until', 'title=summary', 12000),
        ('expect', 'page=result'),
        ('expect', 'ended=deleted'),
        ('expect', 'reached>=4'),                 # (on the layer it began on, or the next)
        ('expect', 'newbest=no'),                 # a first run has no record to beat
        ('expect', 'opened=nothing'),
        ('repeat', 'press A; wait 30', 'page=records', 6),     # (no press taken for its first second)
        ('expect', 'title=summary'),
        ('repeat', 'press A; wait 30', 'title=start', 6),
        ('expect', 'runs=1'),
        ('expect', 'best>=4'),
        ('expect', 'marks=000'),
        ('keep', 'runs best'),
        *NEXT,
        ('expect', 'endless=shut'),
        ('expect', 'net=short'),
        ('repeat', 'press START; wait 60', 'scene=emu'),
        ('until', 'where=town', 600),
        ('expect', 'net=short'),
        ('restart', '--scene title'),             # the record is the profile's: the next start has it
        ('do', 'wait 30'),
        ('same', 'runs best'),
    ]),
    # START turns its screens as A does
    'deleted-and-start-turns-the-screens': dict(START=LOST, STEPS=[
        ('until', 'title=summary', 12000),
        ('repeat', 'press START; wait 30', 'page=records', 6),
        ('repeat', 'press START; wait 30', 'title=start', 6),
        ('expect', 'runs=1'),
    ]),
    'won': dict(START=WON, STEPS=[
        ('until', 'title=summary', 20000),
        ('expect', 'page=result'),
        ('expect', 'ended=won'),
        ('expect', 'reached=10'),
        ('expect', 'opened~the endless net'),
        ('expect', 'opened~threat 1'),
        ('repeat', 'press A; wait 30', 'page=records', 6),
        ('do', 'wait 60; press SELECT; wait 20'),
        ('expect', 'screen=navi-log'),
        ('do', 'press B; wait 20'),
        ('expect', 'page=records'),
        ('repeat', 'press A; wait 30', 'title=start', 6),
        ('expect', 'runs=1'),
        ('expect', 'best=10'),
        ('expect', 'marks=080'),                  # the title's mark of a short net won
        *NEXT,
        ('expect', 'endless=open'),               # what the win opened, the cursor on its row
        ('expect', 'row=net'),
        ('expect', 'threatmax=1'),
        ('restart', '--scene title'),
        ('do', 'wait 30'),
        ('expect', 'runs=1'),
        ('expect', 'best=10'),
        ('expect', 'marks=080'),
    ]),
    # the made-up summaries a capture starts on, tab switching (L/R/B), and its marks
    'the-summary-scene-of-a-run-lost': dict(START='--scene summary --run-depth 4', STEPS=[
        ('expect', 'title=summary'),
        ('expect', 'page=result'),
        ('expect', 'ended=deleted'),
        ('expect', 'reached=4'),
        ('expect', 'culprit=HeatManEX'),
        ('expect', 'fightkind=guardian'),
        ('expect', 'culprithp=240/1200'),
        ('do', 'wait 20; press R; wait 20'),
        ('expect', 'page=records'),
        ('do', 'press B; wait 20'),
        ('expect', 'page=result'),
        ('do', 'press R; wait 20'),
        ('expect', 'page=records'),
        ('do', 'press L; wait 20'),
        ('expect', 'page=result'),
    ]),
    'the-summary-scene-of-a-run-won': dict(START='--scene summary --setup short --run-depth 10', STEPS=[
        ('expect', 'title=summary'),
        ('expect', 'ended=won'),
        ('expect', 'reached=10'),
        ('expect', 'fightkind=won'),
        ('expect', 'opened~the endless net'),
    ]),
    # BN6's marks on the title, each whole (where its pixels stand, and their size), in one row above the logo,
    # whose emblem begins at y 25; away while the menu or a notice is up
    'the-marks-option': dict(START='--scene title --marks 1FE', STEPS=[
        ('expect', 'marks=1fe'),
        ('expect', 'markrow=' + ALL_MARKS),
        MENU,
        ('expect', 'markrow=none'),
        ('do', 'press B; wait 10'),
        ('expect', 'markrow=' + ALL_MARKS),
    ]),
    'the-marks-in-the-middle': dict(START='CYBERWORLD_UPDATE_PENDING=0.1.0 --scene title --marks 188', STEPS=[
        ('do', 'wait 60'),
        ('expect', 'markrow=none'),               # (the last update's notice in their row)
        ('do', 'wait 200'),
        ('expect', 'markrow=gregar:73,1,30,23 bass:111,4,16,16 s:135,4,31,17'),
    ]),
}
