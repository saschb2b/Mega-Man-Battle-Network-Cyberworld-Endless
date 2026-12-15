"""An act's end and the way on: its guardian's Guardian Data taken, the
exit pad home to Lan's HP, and from its portal the next act's first
layer. HP rises at home and carries to the new act. Zenny and the
Navi count stay the same from the moment the pad opens."""

START = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet'

STEPS = [
    ('keep', 'area'),
    ('until', 'exitpad=open', 9000),          # act 1's guardian, his data taken
    ('expect', 'hp=100/200'),
    ('keep', 'hp zenny navis'),
    ('until', 'where=town', 1200),            # his pad: home
    ('until', "place=Lan's HP", 600),
    ('same', 'hp zenny'),                     # the warp carries the HP left at the crystal
    ('until', 'hp=200/200', 900),             # recovered at Lan's HP before the next dive
    ('until', 'where=layer', 3000),           # a portal: the next act
    ('expect', 'layer=4'),
    ('repeat', 'wait 10', 'card=area', 60),
    ('expect', 'cardsays~Act 2'),
    ('expect', 'hp=200/200'),
    ('same', 'zenny navis'),
    ('expect', 'battles=0'),
    ('expect', 'lastbattle=won'),
]
