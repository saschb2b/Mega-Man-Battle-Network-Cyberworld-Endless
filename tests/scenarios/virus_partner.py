"""One partner chip, the den's own field and the two branches of growth.
The calls run on the game's own battle field (docs/game/virus-partner.md)."""

HOME = '--scene home --run-depth 7 --seed 3 --dev god,onehit,viruses=1'
ENTER = [
    ('do', 'wait 590; mash A 600; wait 60; place 160 78 3; wait 30'),
    ('expect', "place=Lan's HP"),
    ('do', 'press A; wait 175'),
    ('expect', 'place=Virus Den'), ('expect', 'garden=near 1'),
]
TEAM = [
    ('do', 'press L; wait 30'), ('expect', 'screen=den'),
    ('do', 'press A; wait 12; press A; wait 12'),
    ('expect', 'partner~1 chip 768 A hp 40 form V1'),
    ('do', 'press B; wait 20'),
]
BACK = [('do', 'press R; wait 150'), ('expect', "place=Lan's HP")]
LAYER = [
    ('do', 'place 267 0 1; wait 10; hold UP+RIGHT 25; wait 60'),
    ('do', 'press A; wait 250; mash A 540; wait 60'), ('expect', 'where=layer'),
]


def call(chip, after):
    # Force the deal only. The first call's own wave lands the finish.
    return [
        ('do', f'chip {chip} A 30; foes 01@52'), ('until', f'drawn~{chip}A', 900),
        ('repeat', 'press A; wait 10', 'handpicks=1'), ('do', 'press START; wait 10; press A'),
        ('until', 'hand=1', 600), ('expect', f'nextchip={chip}'), ('until', 'custom>=20', 900),
        ('do', 'mash A 30; wait 292; mash A 118; mash A 250; wait 100'),
        ('expect', 'partner~' + after),
    ]


MANY = {
    'setup': dict(
        GUARDS="The BtlrCard adds the partner choice. A letter picked there makes it into the run.",
        START='--scene setup --seed 3 --dev viruses=1',
        STEPS=[
            ('do', 'wait 60; press UP; wait 6; press UP; wait 6; press UP; wait 6; press RIGHT; wait 20'),
            ('expect', 'row=partner'), ('expect', 'startpartner=1 A'),
            ('do', 'press A; wait 8; press RIGHT; wait 10'), ('expect', 'startpartner=1 B'),
            ('do', 'press A; wait 10; press START; wait 550'),
            ('expect', 'partner~1 chip 768 B hp 40 form V1'),
        ],
    ),
    'play': dict(
        GUARDS="Pet and play fetch on the grass, then whistle the residents over. Change the active partner, "
               "keep a single chip, check the tree and walk back through the blue pad.",
        START=HOME,
        STEPS=ENTER + TEAM + [
            ('do', 'press A; wait 18'), ('expect', 'garden=near 0'),
            ('do', 'wait 100'), ('expect', 'garden=near 1'),
            ('do', 'place 104 48 1; wait 6; press A; wait 200'),
            ('expect', 'place=Virus Den'), ('do', 'press L; wait 25'),
            ('repeat', 'press RIGHT; wait 10', 'den~23 action 1', 3),
            ('do', 'press A; wait 10; press RIGHT; wait 8; press A; wait 12'),
            ('expect', 'partner~23 chip 900 B hp 60 form V1'), ('expect', 'chips=31'),
            ('do', 'press DOWN; wait 10'), ('expect', 'den~23 action 2'),
            ('do', 'press B; wait 10; place -128 -80 1; wait 160'),
            ('expect', "place=Lan's HP"),
        ],
    ),
    'continue': dict(
        GUARDS="Save by the pool. CONTINUE puts the partner, its chip and the den back, with an exit to the HP.",
        START=HOME,
        STEPS=ENTER + TEAM + [
            ('do', 'place 20 -20 1; wait 30; press START; wait 40; press UP; wait 10; press A; wait 60'),
            ('expect', 'chat=open'), ('repeat', 'press A; wait 20', 'chat=closed', 40),
            ('until', 'held=none', 600), ('restart', '--scene title'),
            ('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'),
            ('repeat', 'press A; wait 40', 'scene=emu'), ('until', 'place=Virus Den', 1200),
            ('do', 'wait 120'), ('expect', 'partner~1 chip 768 A hp 40 form V1'),
        ] + BACK,
    ),
    'growth': dict(
        GUARDS="Four battles. Only the Mettaur's own finishes at V2 count toward Rare.",
        START=HOME,
        STEPS=ENTER + TEAM + BACK + LAYER
        + call(768, 'form V1 battles 1 calls 1 finishes 1')
        + call(768, 'form V2 battles 2 calls 2 finishes 2')
        + call(769, 'form V2 battles 3 calls 3 finishes 3')
        + call(769, 'form Rare battles 4 calls 4 finishes 4'),
    ),
}
