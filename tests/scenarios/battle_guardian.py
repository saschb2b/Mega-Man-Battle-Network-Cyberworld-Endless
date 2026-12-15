"""A guardian from his arena's door to the way on, by the autopilot: the
run saved at the door, his title card naming him, his words, the fight,
his last word and log-out, his Guardian Data (five HPMemory and the program
draft), the exit pad opening only once it is taken, and the full heal when
he gets home to Lan's HP after the act."""

# (onehit: a short fight; quiet: no random battle on the way to his arena)
START = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet'

STEPS = [
    ('expect', 'guardian=??? waiting'),       # a first profile: a strong signal, no name
    ('expect', 'known=no'),
    ('expect', 'exitpad=shut'),
    ('expect', 'barrier=shut'),
    ('until', 'staging=approach', 3000),
    ('repeat', 'wait 4', 'camera=arena', 12),
    ('until', 'card=title', 300),            # in his arena: his card
    ('expect', 'cardsays~HeatMan'),
    ('expect', 'staging=pose'),
    ('expect', 'vignette=clear'),
    ('expect', 'camera=arena'),
    ('expect', 'barrier=shut'),
    ('expect', 'guardian=HeatMan waiting'),
    ('until', 'chat=open', 600),              # his words before the battle
    ('expect', 'camera=megaman'),
    ('until', 'battle=guardian', 1200),
    ('expect', 'guardian=HeatMan fighting'),
    ('until', 'guardian=HeatMan beaten', 4000),
    ('expect', 'navis=1'),
    ('expect', 'viruses=0'),                  # a Navi is no virus of the tally
    ('expect', 'known=yes'),                  # battle data on him, from here on
    ('expect', 'data=hidden'),
    ('repeat', 'wait 5', 'chat=open', 120),   # the pilot can page his last word between two 60-frame reads
    ('repeat', 'wait 4', 'staging=logout', 120),
    ('expect', 'camera=arena'),
    ('repeat', 'wait 4', 'staging=crystal', 20),
    ('expect', 'barrier=shut'),
    ('until', 'data=fresh|data=waiting', 600),
    ('expect', 'camera=megaman'),
    ('expect', 'exitpad=shut'),               # not before his data is taken
    ('until', 'screen=reward-pick', 2000),
    ('expect', 'pick=draft'),
    ('expect', 'hp=100/200'),                 # the Prog patched him to 100. Only his max rises here
    ('repeat', 'wait 6', 'staging=opening', 200),
    ('expect', 'data=taken'),
    ('expect', 'exitpad=shut'),
    ('expect', 'barrier=shut'),
    ('repeat', 'wait 5', 'exitpad=open', 20),
    ('expect', 'barrier=open'),
    ('expect', 'vignette=clear'),
    ('expect', 'camera=arena'),
    ('expect', 'chat=closed'),                # Dad's mail waits for the opening
    ('until', 'staging=off', 120),
    ('expect', 'camera=megaman'),
    ('expect', 'guardian=HeatMan done'),
    ('until', 'where=town', 1200),            # the act's end: home
    ('until', "place=Lan's HP", 600),
    ('expect', 'hp=100/200'),
    ('until', 'talk=director', 600),
    ('until', 'hp=200/200', 600),             # the full heal as the greeting ends
    ('expect', 'talk=none'),
]
