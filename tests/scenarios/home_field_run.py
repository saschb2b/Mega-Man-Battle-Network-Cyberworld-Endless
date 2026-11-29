"""Options' Run (issue #916): on Always, Lan runs on the field with no
button held, and B held with the pad walks him; on Hold B, BN6's own way,
the pad alone walks and B held runs. Measured in Lan's room after Dad's
call, from where he stands then (x -62): 12 frames walked cover 5 units,
run 10."""

TITLE = '--scene title --dev settings'
# (CYBERWORLD_STATE_POS: the state's `pos` line, Lan's x first)
TOWN = 'CYBERWORLD_STATE_POS=1 --scene town --seed 2 --dev settings'

FREE = [
    ('until', 'chat=open', 600),                    # Dad's call
    ('repeat', 'mash A 60', 'chat=closed'),
    ('until', 'held=none', 600),
    ('expect', 'pos~-62 80 '),
]

MANY = {
    'always-runs-and-b-walks': dict(START=TITLE, STEPS=[
        ('repeat', 'press SELECT; wait 40', 'screen~options', 3),
        ('repeat', 'press R; wait 20', 'screen=options-game', 3),
        ('repeat', 'press DOWN; wait 6', 'line=run', 8),
        ('expect', 'value=Hold B'),
        ('do', 'press RIGHT; wait 6'),
        ('expect', 'value=Always'),
        ('do', 'press B; wait 20'),
        ('restart', TOWN),
        *FREE,
        ('do', 'hold LEFT 12; wait 5'),             # the pad alone: he runs
        ('expect', 'pos<-70'),
        ('do', 'hold RIGHT+B 12; wait 5'),          # B held with it: he walks
        ('expect', 'pos<-64'),
        ('expect', 'pos>-70'),
    ]),
    'hold-b-walks': dict(START=TOWN, STEPS=[
        *FREE,
        ('do', 'hold LEFT 12; wait 5'),             # BN6's way: the pad alone walks
        ('expect', 'pos>-70'),
        ('do', 'hold RIGHT+B 12; wait 5'),          # ... and B held runs
        ('expect', 'pos>-63'),
    ]),
}
