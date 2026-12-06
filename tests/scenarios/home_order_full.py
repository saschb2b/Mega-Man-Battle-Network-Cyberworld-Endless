"""AsterLand's Order Service with every chip in the Library (issue #933: a
New 3DS froze buying chips at the counter): the counter's choice, the
order's list of all BN6's order chips sorted through BN6's seven keys
and turned round, a chip ordered and the town again, with the core on its
own thread as the New 3DS runs it and without. A freeze is a step that
never comes (the shop's screen, the order, the town)."""

FREE = ('until', 'held=none', 600)
ASTER = [
    ('do', 'place -62 80 3; wait 10; hold DOWN 24'),
    ('until', "place=Lan's House", 600), FREE,
    ('do', 'place -78 55 1; wait 10; hold DOWN 30'),
    ('until', 'place=Central Town', 600), FREE,
    ('do', 'place -156 -40 7; wait 10; hold UP+LEFT 62'),
    ('until', 'place=AsterLand', 600), FREE,
]
# (the clerk; his two services, the cursor on the order; its list open)
COUNTER = [
    ('do', 'place 23 -40 7; wait 10'),
    ('repeat', 'press A; wait 40', 'choice=1/2', 20),
    ('repeat', 'press A; wait 40', 'screen=shop', 20),
    ('do', 'wait 100'),
    ('expect', 'shoprows>=200'),
]
# (START through the seven keys, back to ID, then SELECT: each sort the list made again)
SORTS = [('do', 'press START; wait 40')] * 7 + [('do', 'press SELECT; wait 40'), ('expect', 'screen=shop'), ('expect', 'shoprows>=200')]
# (the top row ordered on Yes, the pack's chips up by one, the town again)
ORDER = [
    ('keep', 'chips zenny'),
    ('repeat', 'press A; wait 40', 'choice=1/2', 20),
    ('repeat', 'press A; wait 40', 'order=made', 20),
    ('repeat', 'press B; wait 40', 'screen=town', 20),
    ('repeat', 'press A; wait 40', 'chat=closed', 40),
    FREE,
    ('moved', 'chips', 1),
    ('expect', 'zenny<20000'),
]

START = 'CYBERWORLD_STATE_POS=1 room --dev zenny=20000,library=1'
MANY = {
    'full-library': dict(START=START, STEPS=ASTER + COUNTER + SORTS + ORDER),
    'full-library-threaded': dict(START='CYBERWORLD_EMU_THREAD=1 ' + START, STEPS=ASTER + COUNTER + SORTS + ORDER),
}
