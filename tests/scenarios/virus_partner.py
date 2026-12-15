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


BANK = [('do', 'place 9 -33 1; wait 30'), ('expect', 'pond~bank 1')]
CABINET = [
    ('do', 'place -43 -85 1; wait 30'), ('expect', 'songs~cabinet 1'),
    ('do', 'press A; wait 28'), ('expect', 'screen=jukebox'),
]
FIND = ('do', 'wait 150; mash A 300; wait 20; press A; wait 60; press A; wait 60; '
              'by green; wait 10; press A; wait 40; mash A 90; wait 20')


MANY = {
    'concert': dict(
        GUARDS="An empty cabinet, two finds, then Mettaur and Gunner take turns dancing to their songs.",
        START=HOME,
        STEPS=ENTER + CABINET + [
            ('expect', 'jukebox~row 0 of 0'), ('do', 'press B; wait 16'),
            ('restart', '--scene emu --seed 3 --run-depth 2 --dev quiet,viruses=1'), FIND,
            ('expect', 'recording=0 08'),
            ('restart', '--scene emu --seed 11 --run-depth 2 --dev quiet,viruses=1'), FIND,
            ('expect', 'recording=0 15'), ('restart', HOME),
        ] + ENTER + CABINET + [
            ('do', 'press A; wait 110'), ('expect', 'songs~concert 1 fan 1'), ('expect', 'danced=1 8'),
            ('do', 'press RIGHT; wait 115'), ('expect', 'songs~concert 1 fan 23'), ('expect', 'danced=23 21'),
            ('do', 'press B; wait 36'), ('expect', 'songs~concert 0'),
        ] + BACK,
    ),
    'distant-fan': dict(
        GUARDS="In a full meadow a distant fan reaches the speaker. L by the cabinet opens that dancer's card.",
        START='--scene emu --seed 3 --run-depth 2 --dev quiet,viruses=1',
        STEPS=[
            FIND, ('restart', '--scene emu --seed 48 --run-depth 2 --dev quiet,viruses=1'), FIND,
            ('expect', 'recording=0 0A'), ('restart', HOME.replace('viruses=1', 'viruses=0x3ffffffe')),
        ] + ENTER[:4] + CABINET + [
            ('do', 'press RIGHT; wait 14; press A; wait 160'), ('expect', 'danced=5 10'),
            ('do', 'press B; wait 24; press L; wait 16; press DOWN; wait 18'),
            ('expect', 'den~5 action 2'), ('do', 'press B; wait 26'),
        ] + BACK,
    ),
    'pond': dict(
        GUARDS="A toy left on the pond waits for a real Guardian return, then three skips leave a keepsake across saves.",
        START=HOME,
        STEPS=ENTER + BANK + [
            ('do', 'press A; wait 60'), ('expect', 'pond~1 host 0'),
            ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet,viruses=1'),
            ('until', 'where=town', 10000), ('expect', 'pond~2 host 1'),
            ('restart', HOME),
        ] + ENTER[:4] + BANK + [
            ('do', 'press A; wait 20'), ('expect', 'pond~game 1 hits 0 phase 32'),
            ('do', 'press A; wait 52; press A; wait 52; press A; wait 44'),
            ('expect', 'pond~game 1 hits 3'), ('expect', 'pond~keepsakes 1'),
            ('do', 'wait 72'), ('expect', 'pond~game 0'),
            ('restart', HOME), ('do', 'wait 450'), ('expect', 'pond~keepsakes 1'),
        ],
    ),
    'habitat': dict(
        GUARDS="The same return ring works as the tree line moves. Three expansions reach all families.",
        START=HOME,
        STEPS=ENTER + [('expect', 'habitat=1')] + BACK
        + [('restart', HOME.replace('viruses=1', 'viruses=0x3e'))] + ENTER[:4] + [('expect', 'habitat=2')] + BACK
        + [('restart', HOME.replace('viruses=1', 'viruses=0x1ffe'))] + ENTER[:4] + [('expect', 'habitat=3')] + BACK
        + [('restart', HOME.replace('viruses=1', 'viruses=0x3ffffffe'))] + ENTER[:4] + [('expect', 'habitat=4')] + BACK,
    ),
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
            ('do', 'place -6 58 1; wait 6; press A; wait 200'),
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
