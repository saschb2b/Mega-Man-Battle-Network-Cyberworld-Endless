"""A new run began as the last run's played game where that run had
traded at a Chip Trader: BN6's own save runs at the trade and writes a
BN6 save into the cart's save RAM, which a checkpoint keeps and the core
holds from one scene to the next. The boot's power-on then found
CONTINUE on BN6's title, and its A loaded that save: the state it kept
was the played game, made again at every start (#688's check refused it
each time, and each power-on read the same save), and every new run and
week's dive began with that MegaMan, his HP, zenny, chips and folder (a
player's dive of week 2970, on 0.27.0). The boot blanks the save RAM
before its power-on (emu_save_blank). Here the run trades once and is
saved, and the next start's boot is given that checkpoint as its kept
state (--dev bootplayed), refused, and made from power-on."""

FREE = ('until', 'held=none', 600)
ARRIVE = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
]

# (a Chip Trader on the layer, layer_trader_save.py's; pack=120 chips to trade and programs=20 held, a played game's the new run must not hold)
START = '--scene emu --seed 19 --run-depth 4 --dev quiet,pack=120,programs=20'

STEPS = ARRIVE + [
    ('do', 'by trader; wait 10'),
    ('repeat', 'press A; wait 30', 'choice=1/2'),
    ('repeat', 'press A; wait 30', 'doing=menu'),           # Yes: BN6's trader screen
    ('do', 'wait 60'),
    ('repeat', 'press A; wait 40', 'choice=1/2'),           # three chips marked, then "Is this OK? > Yes"
    ('do', 'press A; wait 30'),
    ('until', 'doing=map|screen=reward-pick', 900),
    ('do', 'wait 40'),                                       # BN6's own save, into the cart's save RAM
    ('repeat', 'press A; wait 30', 'choice=1/2'),           # the chip named; "Try again?"
    ('repeat', 'press RIGHT; wait 10', 'choice=2/2'),       # ... No
    ('do', 'press A; wait 30'),
    ('repeat', 'press A; wait 30', 'held=none', 30),
    ('expect', 'chips>100'),                                 # the played pack, the trade's save in the save RAM
    ('expect', 'programs=20'),
    # (the quit saves the run; the next start's boot takes its checkpoint, save RAM and all, as its kept state)
    ('restart', '--scene title --dev bootplayed'),
    ('repeat', 'press START; wait 40', 'title=menu', 12),
    ('repeat', 'press UP; wait 10', 'cursor=new', 4),
    ('repeat', 'press A; wait 40', 'title=confirm', 6),      # NEW GAME over the saved run asks
    ('repeat', 'press LEFT; wait 10; press A; wait 40', 'scene=emu', 6),   # Yes
    ('until', "place=Lan's Room", 2000),
    ('do', 'wait 40; mash A 460; wait 30'),                  # Dad's call paged
    FREE,
    ('expect', 'chips=30'),                                  # the bug: the traded run's pack, its played MegaMan
    ('expect', 'zenny=0'),
    ('expect', 'hp=100/100'),
    ('expect', 'programs=0'),
]
