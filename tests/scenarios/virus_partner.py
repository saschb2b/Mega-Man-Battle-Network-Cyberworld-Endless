"""One partner chip, the den's own field and the two branches of growth.
The calls run on the game's own battle field (docs/game/virus-partner.md)."""

HOME = '--scene home --run-depth 7 --seed 3 --dev god,onehit,viruses=1'
ENTER = [
    ('do', 'wait 590; mash A 600; wait 60; place 176 118 3; wait 30'),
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
MENU = ('repeat', 'press START; wait 40', 'title=menu')
RESUME = [MENU, ('expect', 'cursor=continue'), ('repeat', 'press A; wait 40', 'scene=emu')]
# A layer of act 2 with a Virus Battler on it, no card given by hand.
BATTLER = '--scene emu --seed 3 --run-depth 4 --dev quiet,battler=1'
HELLO = [('do', 'wait 150; mash A 300; wait 20'), ('repeat', 'mash A 60; wait 30', 'chat=closed')]
BACK = [('do', 'press R; wait 150'), ('expect', "place=Lan's HP")]
LAYER = [
    ('do', 'place 267 0 1; wait 10; hold UP+RIGHT 25; wait 60'),
    ('do', 'press A; wait 250; mash A 540; wait 60'), ('expect', 'where=layer'),
]


def call(chip, after, told):
    """The chip dealt and used on a Mettaur, which its own wave deletes. `told`: a new feat, which MegaMan and Lan speak of on the map."""
    return [
        ('do', f'chip {chip} A 30; foes 01@52'), ('until', f'drawn~{chip}A', 900),
        ('repeat', 'press A; wait 10', 'handpicks=1'), ('do', 'press START; wait 10; press A'),
        ('until', 'hand=1', 600), ('expect', f'nextchip={chip}'), ('until', 'custom>=20', 900),
        ('repeat', 'press A; wait 30', 'called~finishes 1'),
        ('repeat', 'press A; wait 30', 'screen=map', 40), ('do', 'wait 60'),
        ('expect', 'talk=' + ('director' if told else 'none')), ('repeat', 'press A; wait 30', 'talk=none'),
        ('expect', 'partner~' + after),
    ]


# Like the game's five version marks, VP travels as one byte (6) in a name.
EDIT = ('do', 'press START; wait 48; press A; wait 68; press A; wait 48; press A; wait 60')
CLOSE = ('do', 'press B; wait 52; press B; wait 52; press B; wait 45')
BANK = [('do', 'place 9 -33 1; wait 30'), ('expect', 'pond~bank 1')]
CABINET = [
    ('do', 'place -43 -85 1; wait 30'), ('expect', 'songs~cabinet 1'),
    ('do', 'press A; wait 28'), ('expect', 'screen=jukebox'),
]
FIND = ('do', 'wait 150; mash A 300; wait 20; press A; wait 60; press A; wait 60; '
              'by green; wait 10; press A; wait 40; mash A 90; wait 20')


MANY = {
    'quiet-lawn': dict(
        GUARDS="Walking beside the pond in the Virus Den is safe. Random encounters resume on the next layer.",
        NEEDS=('bn5', 'bn4'), START=HOME,
        STEPS=ENTER + [
            ('do', 'place 9 -33 1; wait 20'),
            ('do', 'hold LEFT 30; hold RIGHT 30; ' * 34 + 'wait 60'),
            ('expect', 'doing=map'), ('expect', 'place=Virus Den'),
        ] + BACK + LAYER + [
            ('do', 'hold LEFT 30; hold RIGHT 30; ' * 21 + 'wait 55'),
            ('expect', 'battle=random'),
        ],
    ),
    'team-chip': dict(
        GUARDS="Team previews the actual last unmarked chip, counts the other matching letters, "
               "and cancels without writing. Swapping families replaces that one slot.",
        START=HOME,
        STEPS=ENTER + [
            ('expect', 'denmusic=map'), ('keep', 'folder'), ('keep', 'chips'),
            ('do', 'press L; wait 20; press A; wait 12'),
            ('expect', 'team=preview slot 29 equipped 1 entry 26808 matches 4'),
            ('do', 'press RIGHT; wait 6; press RIGHT; wait 6'),
            ('expect', 'team~matches 0'), ('expect', 'den~code C edit 1'),
            ('do', 'press B; wait 8'), ('expect', 'den~code A edit 0'), ('same', 'folder'), ('same', 'chips'),
            ('do', 'press A; wait 8; press RIGHT; wait 6; press A; wait 12'),
            ('expect', 'team~joined slot 29 equipped 1 entry 1792'),
            ('expect', 'partner~1 chip 768 B'), ('expect', 'chips=31'),
            ('do', 'press RIGHT; wait 10; press A; wait 8'), ('expect', 'team~preview slot 29 equipped 1 entry 1792'),
            ('do', 'press RIGHT; wait 6; press A; wait 65'),
            ('expect', 'team~joined slot 29 equipped 1 entry 2948'), ('expect', 'partner~23 chip 900 C'),
            ('expect', 'chips=31'), ('do', 'press B; wait 20'), ('expect', 'place=Virus Den'),
        ] + BACK,
    ),
    'team-editor': dict(
        GUARDS="ChipFolder moves the VP chip to the Pack and back to the top of the folder. "
               "Swapping to Gunner in the den keeps that position and the native name has its VP suffix.",
        START=HOME,
        STEPS=ENTER + [
            ('do', 'press L; wait 22; press A; wait 12; press RIGHT; wait 10; press A; wait 35; press B; wait 26'),
            ('expect', 'chips=31'), EDIT,
            ('do', 'hold DOWN 185; wait 15; press A; wait 24; press RIGHT; wait 40; press A; wait 42; press LEFT; wait 28'),
            CLOSE, ('do', 'press L; wait 35'), ('expect', 'team~card slot -1 equipped 0'),
            ('do', 'press B; wait 30'), EDIT,
            ('do', 'press A; wait 20; press RIGHT; wait 38; press A; wait 28; press LEFT; wait 36'),
            CLOSE, ('expect', 'folder~first Mettaur\x06 B'),
            ('do', 'press L; wait 29'), ('expect', 'team~card slot 0 equipped 1 entry 1792'),
            ('do', 'press RIGHT; wait 12; press A; wait 17; press RIGHT; wait 10; press A; wait 85'),
            ('expect', 'folder~first Gunner\x06 C'), ('expect', 'chips=31'),
        ],
    ),
    'team-pack': dict(
        GUARDS="With five Megas in the folder, the preview and both assignments all say Pack. "
               "Freeing space later leaves that placement alone.",
        START=HOME,
        STEPS=ENTER + [
            ('do', 'chip 221 R 5; wait 5'), ('keep', 'folder'),
            ('do', 'press L; wait 20; press A; wait 10'), ('expect', 'team~preview slot -1 equipped 0'),
            ('do', 'press A; wait 70'), ('expect', 'team~joined slot -1 equipped 0'),
            ('expect', 'partner~1 chip 768 A'), ('same', 'folder'),
            ('do', 'press B; wait 16; chip 1 A 5; wait 12'), ('keep', 'folder'),
            ('do', 'press L; wait 20; press RIGHT; wait 10; press A; wait 10'),
            ('expect', 'team~preview slot -1 equipped 0'), ('do', 'press A; wait 80'),
            ('expect', 'team~joined slot -1 equipped 0'), ('expect', 'partner~23 chip 900 A'), ('same', 'folder'),
        ],
    ),
    'team-star': dict(
        GUARDS="All * wins in the actual slot. B remains the chosen letter for a future run.",
        START=HOME + ' --setup short,0,0,8,0',
        STEPS=ENTER + [
            ('do', 'press L; wait 20; press A; wait 10; press RIGHT; wait 8; press A; wait 60'),
            ('expect', 'partner~1 chip 768 B'), ('expect', 'team~joined slot 29 equipped 1 entry 27392'),
            ('restart', '--scene setup --seed 3 --dev viruses=1'),
            ('do', 'wait 60'), ('expect', 'startpartner=1 B'),
        ],
    ),
    'beach-day': dict(
        GUARDS="With BN5 installed the den plays Beach Day even with no recordings. The minigame "
               "keeps the theme. Only an explicit cabinet choice starts a dance.",
        NEEDS=('bn5',), START=HOME,
        STEPS=ENTER + [
            ('expect', 'denmusic=bn5-06'), ('expect', 'songs~0 of'), ('expect', 'songs~concert 0'),
            ('do', 'press L; wait 30'), ('expect', 'growth~1 care 0'), ('expect', 'denmusic=bn5-06'),
            ('do', 'press UP; wait 8; press A; wait 90'), ('expect', 'pond~game 1'), ('expect', 'denmusic=bn5-06'),
            ('do', 'press B; wait 35'), ('expect', 'songs~0 of'),
            ('restart', '--scene emu --seed 3 --run-depth 2 --dev quiet,viruses=1'), FIND,
            ('restart', HOME),
        ] + ENTER + CABINET + [
            ('do', 'press A; wait 55'), ('expect', 'denmusic=dance'), ('expect', 'songs~concert 1'),
            ('do', 'press B; wait 40'), ('expect', 'denmusic=bn5-06'), ('expect', 'songs~concert 0'),
        ] + BACK,
    ),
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
            ('do', 'press L; wait 20'), ('expect', 'growth~23 care 4'), ('do', 'press B; wait 20'),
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
        GUARDS="A toy left on the pond waits for a real Guardian return, then a rare dig and a record survive a restart.",
        START=HOME,
        STEPS=ENTER + BANK + [
            ('do', 'press A; wait 60'), ('expect', 'pond~1 host 0'),
            ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet,viruses=1'),
            ('until', 'where=town', 10000), ('expect', 'pond~2 host 1'),
            ('restart', HOME),
        ] + ENTER[:4] + BANK + [
            ('do', 'press A; wait 69'), ('expect', 'pond~game 1 hits 0 phase 16'), ('expect', 'pond~pose 1 frame 6'),
            ('do', 'wait 16'), ('expect', 'pond~game 1 hits 0 phase 32'), ('expect', 'pond~pose 1 frame 11'),
            ('do', 'press A; wait 52; press A; wait 64; press A; wait 74; press A; wait 74; press A; wait 74; press A; wait 70'),
            ('expect', 'dig~40 swings 6 rare 1 best 40'),
            ('expect', 'pond~game 1 hits 6'), ('expect', 'pond~keepsakes 1'),
            ('expect', 'play~replay 1'), ('do', 'press B; wait 32'),
            ('expect', 'pond~game 0'), ('expect', 'pond~pose 0 frame 0'),
            ('restart', HOME),
        ] + ENTER[:4] + BANK + [
            ('expect', 'pond~keepsakes 1'), ('do', 'press A; wait 96'), ('expect', 'dig~0 swings 0 rare 0 best 40'),
        ],
    ),
    'gem-dig': dict(
        GUARDS="One early tap commits a swing. Even a scoreless round earns care on completion. Replay "
               "and leave the folder and the player exactly where they were.",
        START='CYBERWORLD_STATE_POS=1 ' + HOME,
        STEPS=ENTER + [
            ('keep', 'pos'), ('keep', 'folder'), ('do', 'press SELECT; wait 69'),
            ('expect', 'pond~0 host 0 bank 0 game 1 hits 0 phase 16'),
            ('do', 'hold A 16'), ('expect', 'pond~hits 0 phase 32'), ('expect', 'play~1 window 0'),
            ('do', 'wait 400'), ('expect', 'dig~0 swings 6 rare 0 best 0'),
            ('expect', 'pond~hits 0'), ('expect', 'play~replay 1'), ('same', 'pos'),
            ('do', 'press A; wait 30'), ('expect', 'pond~game 1 hits 0'),
            ('do', 'press B; wait 24'), ('expect', 'pond~game 0'), ('expect', 'place=Virus Den'),
            ('same', 'folder'), ('do', 'press L; wait 26'), ('expect', 'growth~1 care 8'),
        ],
    ),
    'early-exit': dict(
        GUARDS="Leaving after a precise strike keeps the pond, personal best and care record untouched.",
        START=HOME,
        STEPS=ENTER + [
            ('do', 'press SELECT; wait 85; press A; wait 32'), ('expect', 'dig~5 swings 1 rare 0 best 0'),
            ('do', 'press B; wait 24'), ('expect', 'pond~game 0'), ('expect', 'pond~keepsakes 0'),
            ('do', 'press L; wait 26'), ('expect', 'growth~1 care 0'),
        ],
    ),
    'pond-rally': dict(
        GUARDS="Pick Gunner on the card. Aiming buys time. Shots score on impact, a pair counts double, "
               "a miss breaks the streak. The clock ends play and leaves the active partner alone.",
        START=HOME,
        STEPS=ENTER + TEAM + [
            ('do', 'press L; wait 24; press RIGHT; wait 8; press UP; wait 8'),
            ('expect', 'den~23 action 0'), ('do', 'press A; wait 145'),
            ('expect', 'pond~game 1 hits 0'), ('expect', 'play~lane 1 up 1 down 1 fire 0'),
            ('do', 'press UP; wait 200'), ('expect', 'play~lane 0 up 0 down 1 fire 1 shot 0'),
            ('expect', 'rally~0 clock 0'), ('do', 'hold A 4'), ('expect', 'pond~pose 2'),
            ('expect', 'pond~hits 0'), ('expect', 'play~up 0 down 0 fire 0 shot 4'),
            ('do', 'wait 24'), ('expect', 'pond~hits 1'), ('expect', 'rally~10 clock 28 chain 1'),
            ('do', 'press DOWN; wait 18; press DOWN; wait 31'), ('expect', 'play~lane 2 up 1 down 0 fire 1'),
            ('do', 'press A; wait 38; press UP; wait 10; press A; wait 25'), ('expect', 'pond~hits 3'),
            ('expect', 'rally~40 clock 210 chain 3 best 0'), ('expect', 'play~replay 0'),
            ('do', 'wait 996'), ('expect', 'rally~40 clock 1080 chain 0 best 40'), ('expect', 'play~replay 1'),
            ('expect', 'play~up 0 down 0'), ('expect', 'pond~keepsakes 2'),
            ('do', 'press A; wait 9'), ('expect', 'play~lane 1 up 1 down 1 fire 0'),
            ('expect', 'rally~0 clock 0 chain 0 best 40'), ('do', 'press B; wait 18'),
            ('expect', 'pond~game 0'), ('expect', 'partner~1 chip 768 A hp 40 form V1'),
        ],
    ),
    'first-shore': dict(
        GUARDS="Piranha opens a way around the Jukebox on its own. The far shore belongs to "
               "the resident, without the near bank's toy prompt.",
        START=HOME.replace('viruses=1', 'viruses=4'),
        STEPS=ENTER + [
            ('expect', 'habitat=3'),
            ('do', 'wait 19; hold UP+LEFT 36; hold UP 72; hold UP+RIGHT 61; wait 24'),
            ('expect', 'bay=Tide Pools'), ('expect', 'pond~bank 0'), ('expect', 'garden=near 2'),
            ('do', 'press L; wait 20'), ('expect', 'den~2 action'), ('do', 'press B; wait 18'),
        ] + BACK,
    ),
    'first-quarry': dict(
        GUARDS="The same number of families with Cragger instead of Piranha opens the quarry.",
        START=HOME.replace('viruses=1', 'viruses=0x10000000'),
        STEPS=ENTER + [
            ('expect', 'habitat=3'), ('do', 'place -48 -188 1; wait 15'),
            ('expect', 'bay=Quarry'), ('expect', 'garden=near 28'),
        ] + BACK,
    ),
    'gaits': dict(
        GUARDS="Quaker leaves the ground as Armadill rolls and Piranha dips in the shallows. "
               "Gunner keeps watch. Opening the card freezes the jump until the lawn returns.",
        START=HOME.replace('viruses=1', 'viruses=0x8000044'),
        STEPS=ENTER + [
            ('repeat', 'wait 3', 'resident6~pose 1', 42), ('do', 'wait 22'),
            ('expect', 'resident6~pose 1'), ('expect', 'resident6!~lift 0'),
            ('expect', 'resident23~at -81 46'), ('keep', 'resident6'),
            ('do', 'press L; wait 60'), ('expect', 'screen=den'), ('same', 'resident6'),
            ('do', 'press B; wait 3'), ('repeat', 'wait 3', 'resident6~pose 2', 16),
            ('repeat', 'wait 2', 'resident6~lift 0', 12), ('expect', 'resident6~pose 2'),
            ('repeat', 'wait 6', 'resident2~swim 1', 32),
            ('repeat', 'wait 5', 'resident27~pose 3', 64),
            ('repeat', 'wait 4', 'resident27~pose 5', 12), ('expect', 'resident23~at -81 46'),
        ],
    ),
    'parts': dict(
        GUARDS="Heady, Swordy, ErthDrgn and DarkMech bring their second sprites to the lawn. "
               "Swordy's blade follows the lift when petted.",
        START=HOME.replace('viruses=1', 'viruses=0x2010018'),
        STEPS=ENTER + [
            ('expect', 'resident3~part 3'), ('expect', 'resident4~part 7'),
            ('expect', 'resident16~part 8'), ('expect', 'resident25~part 6'),
            ('do', 'place -126 160 1; wait 3'), ('expect', 'garden=near 4'),
            ('do', 'press A; wait 9'), ('expect', 'resident4~pose 5'), ('expect', 'resident4~part 12'),
            ('do', 'wait 48'), ('expect', 'resident4~pose 0'), ('expect', 'resident4~part 7'),
        ],
    ),
    'swim': dict(
        GUARDS="Piranha crosses the pond, returns to petting range on the bank, then fetches the toy.",
        START=HOME.replace('viruses=1', 'viruses=0x4'),
        STEPS=ENTER + [
            ('repeat', 'wait 5', 'resident2~swim 1', 52),
            ('repeat', 'wait 2', 'resident2~right pose 2', 50),
            ('repeat', 'wait 5', 'resident2~left', 36),
            ('repeat', 'wait 6', 'resident2~at -110 -112', 32), ('expect', 'resident2~swim 0'),
            ('do', 'place 64 -184 1; wait 3'), ('expect', 'garden=near 2'),
            ('do', 'press A; wait 36; press A; wait 146; press L; wait 24'),
            ('expect', 'growth~2 care 3'),
        ],
    ),
    'swim-bank': dict(
        GUARDS="Standing on the bank cannot pin Piranha in the pond when it tries to make room.",
        START=HOME.replace('viruses=1', 'viruses=0x4'),
        STEPS=ENTER + [
            ('until', 'resident2~swim 1', 260), ('do', 'place 57 -167 1; wait 12'),
            ('repeat', 'wait 6', 'resident2~swim 0', 55), ('do', 'wait 18'), ('expect', 'resident2~swim 0'),
            ('expect', 'garden=near 2'),
        ],
    ),
    'habitat': dict(
        GUARDS="The same return ring works across visits as the card fills. The full garden opens on all sides.",
        START=HOME,
        STEPS=ENTER + [('expect', 'habitat=2')] + BACK
        + [('restart', HOME.replace('viruses=1', 'viruses=0x3e'))] + ENTER[:4] + [('expect', 'habitat=6')] + BACK
        + [('restart', HOME.replace('viruses=1', 'viruses=0x1ffe'))] + ENTER[:4] + [('expect', 'habitat=12')] + BACK
        + [('restart', HOME.replace('viruses=1', 'viruses=0x3ffffffe'))] + ENTER[:4] + [
            ('expect', 'habitat=27'), ('do', 'place 200 -80 1; wait 14'), ('expect', 'bay=Wind Ridge'),
            ('do', 'place 74 168 1; wait 14'), ('expect', 'bay=Night Grove'),
            ('do', 'place -158 112 1; wait 14'), ('expect', 'bay=Ember Vale'),
            ('do', 'place -204 -60 1; wait 14'), ('expect', 'bay=Orchard'),
        ] + BACK,
    ),
    'setup': dict(
        GUARDS="The BtlrCard adds the partner choice, and the setup starts on it while it is news. A letter picked there makes it into the run.",
        START='--scene setup --seed 3 --dev viruses=1',
        STEPS=[
            ('do', 'wait 60'), ('expect', 'row=partner'),
            ('do', 'press RIGHT; wait 20'), ('expect', 'startpartner=1 A'),
            ('do', 'press A; wait 8; press RIGHT; wait 10'), ('expect', 'startpartner=1 B'),
            ('do', 'press B; wait 10'), ('expect', 'startpartner=1 A'),
            ('do', 'press A; wait 6; press RIGHT; wait 6; press A; wait 10; press START; wait 550'),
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
    'recovery': dict(
        GUARDS="Gunner knocks out Mettaur. The home warp restores the call immediately. Its one recovery "
               "cue waits for the greeting, then expires. A second arrival at full HP stays quiet.",
        START=HOME.replace('god', 'hp=1000,quiet'),
        STEPS=ENTER + TEAM + BACK + LAYER + [
            ('do', 'chip 768 A 30; foes 88@52'), ('until', 'drawn~768A', 900),
            ('repeat', 'press A; wait 10', 'handpicks=1'), ('do', 'press START; wait 10; press A'),
            ('until', 'hand=1', 600), ('until', 'custom>=1', 900),
            ('do', 'mash A 30; wait 340; mash B 175; mash A 520; wait 45'),
            ('expect', 'partner~1 chip 768 A hp 0 form V1 battles 1 calls 1'), ('expect', 'talk=none'),
            ('expect', 'emblems~[Backup]'), ('expect', 'emblems!~[Growing up]'),
            ('keep', 'hp'), ('do', 'home; wait 160'), ('expect', "place=Lan's HP"), ('expect', 'talk=director'),
            ('expect', 'partner~1 chip 768 A hp 40'), ('expect', 'healing=1 tick 0'),
            ('repeat', 'press A; wait 10', 'talk=none'), ('do', 'wait 26'), ('expect', 'healing~1 tick'),
            ('do', 'wait 85'), ('expect', 'healing=0 tick 0'),
            ('same', 'hp'),  # no Guardian clear on a plain trip home
        ] + LAYER + [
            ('do', 'home; wait 160'), ('expect', "place=Lan's HP"), ('expect', 'talk=director'),
            ('expect', 'healing=0 tick 0'), ('do', 'mash A 180'), ('expect', 'healing=0 tick 0'),
        ],
    ),
    'growth': dict(
        GUARDS="The first finish is a feat MegaMan and Lan speak of, the second none, and both alone change nothing. Pet and play fetch, give two favorite chips, then evolve "
               "at home. CONTINUE keeps the new call, and a fresh run starts with it at full strength.",
        START=HOME,
        STEPS=ENTER + TEAM + BACK + LAYER
        + call(768, 'form V1 battles 1 calls 1 finishes 1', True)
        + call(768, 'form V1 battles 2 calls 2 finishes 2', False)
        + [('restart', HOME.replace('seed 3', 'seed 5'))] + ENTER + [
            ('do', 'press A; wait 18; press A; wait 130'),
            ('do', 'chip 131 A 1; chip 131 A 1; wait 5; press L; wait 25'),
            ('expect', 'growth~1 care 3 food 0 feats 2'),
            ('do', 'press A; wait 12; press A; wait 15'), ('expect', 'partner~1 chip 768 A'),
            ('do', 'press DOWN; wait 8; press DOWN; wait 8; press A; wait 12'),
            ('do', 'press DOWN; wait 8; press A; wait 12'), ('expect', 'feed~id 131 code 0'),
            ('keep', 'chips'), ('keep', 'folder'), ('do', 'press A; wait 12; press B; wait 12'),
            ('same', 'chips'), ('do', 'press A; wait 12; press A; wait 12'),
            ('same', 'folder'), ('expect', 'growth~1 care 3 food 2 feats 2'),
            ('do', 'press A; wait 12; press A; wait 12'), ('same', 'folder'),
            ('expect', 'growth~1 care 3 food 4 feats 2 rare 0 page 1 goal V2 row 3'),
            ('do', 'press A; wait 110'), ('expect', 'growth~page 4 goal V2'),
            ('expect', 'partner~1 chip 769 A hp 80 form V2'), ('do', 'wait 180'),
            ('expect', 'growth~scene 245'), ('do', 'press A; wait 16'),
            ('expect', 'growth~1 care 0 food 0'), ('expect', 'den~1 action 2'), ('expect', 'emblems~[Growing up]'),
            ('do', 'press DOWN; wait 8; press A; wait 12'), ('expect', 'growth~goal V3 row 0'),
            ('do', 'press UP; wait 8; press RIGHT; wait 8'), ('expect', 'growth~goal Rare row 3'),    # (the row stays, to weigh the two)
            ('restart', '--scene title'), ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=continue'), ('repeat', 'press A; wait 40', 'scene=emu'),
            ('until', 'place=Virus Den', 1200), ('do', 'wait 120'), ('expect', 'partner~1 chip 769 A hp 80 form V2'),
            ('restart', '--scene setup --seed 13 --dev viruses=1'),
            ('do', 'wait 60; press START; wait 150; mash A 480; wait 30'),
            ('expect', 'partner~1 chip 769 A hp 80 form V2'),
        ],
    ),
    'kept-across-runs': dict(
        GUARDS="The BtlrCard won in a run, the Rare that joined it and the care given at home are there in the next run, after a "
               "deletion. RECORDS names the partner it opened and the setup starts on that row, marked NEW, once.",
        START=BATTLER,
        STEPS=HELLO + [
            ('expect', 'btlrcard=none'),
            ('do', 'by battler; wait 10'), ('repeat', 'press A; wait 30', 'btlrcard=held', 60),
            ('repeat', 'press B; wait 30', 'chat=closed', 60), ('do', 'wait 30'), ('expect', 'virusdata=2'),
            ('do', 'foes B@52'), ('until', 'turn>=1', 1200),        # a Rare Piranha, deleted by the dev menu's "Win this battle"
            ('do', 'wait 90; press START; wait 10; press A'), ('until', 'custom>0', 600),
            ('do', 'hold SELECT 4; hold SELECT+R 4; wait 6; ' + 'press DOWN; ' * 4 + 'press A; wait 60'),
            ('repeat', 'press A; wait 10', 'doing=map', 60), ('expect', 'virusdata=3'),
            ('do', 'home; wait 200; mash A 500; wait 140; place 176 118 3; wait 30'), ('expect', "place=Lan's HP"),
            ('do', 'press A; wait 175'), ('expect', 'place=Virus Den'),
            ('do', 'press A; wait 18; press A; wait 130; press L; wait 25'), ('expect', 'growth~1 care 3 food 0'),   # petted, and fetch
            ('do', 'press B; wait 20'),
            *BACK, *LAYER, ('expect', 'btlrcard=held'),
            ('restart', '--scene title --dev fragile'), *RESUME, ('until', 'where=layer', 1200), ('until', 'screen=map', 2400), ('do', 'wait 60'),
            ('repeat', 'mash A 60; wait 30', 'chat=closed'),
            ('do', 'foes 01@52 01@41 01@63'), ('until', 'phase=custom', 1200),
            ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
            ('until', 'doing=gameover|scene=title', 3000), ('repeat', 'press A; wait 60', 'title=summary', 30),
            ('expect', 'ended=deleted'), ('expect', 'opened~a virus partner'),
            ('repeat', 'press A; wait 30', 'page=records', 6), ('repeat', 'press A; wait 30', 'title=start', 6),
            MENU, ('expect', 'cursor=new'), ('repeat', 'press A; wait 40', 'title=setup', 3),
            ('expect', 'row=partner'), ('do', 'press RIGHT; wait 12'), ('expect', 'startpartner=1 A'),
            ('do', 'press START; wait 60'), ('repeat', 'wait 30', 'scene=emu'), ('expect', 'partner~1 chip 768 A hp 40 form V1'),
            ('restart', HOME.replace(',viruses=1', '')), *ENTER,       # another run of the same player, at home: no card given by hand
            ('do', 'press L; wait 25'), ('expect', 'growth~1 care 3 food 0'), ('expect', 'den~1 '),
            ('restart', '--scene setup'), ('do', 'wait 60'), ('expect', 'title=setup'), ('expect', 'row=foot'),
        ],
    ),
    'spare': dict(
        GUARDS="None of the folder is food. One ordinary spare gives one point, even across a reload.",
        START=HOME,
        STEPS=ENTER + [
            ('do', 'press L; wait 20; press DOWN; wait 10; press DOWN; wait 10; press A; wait 10'),
            ('do', 'press DOWN; wait 10; press A; wait 10'), ('expect', 'feed~of 0'),
            ('do', 'press B; wait 12; press B; wait 12; press B; wait 15; chip 1 B 1; wait 12'),
            ('do', 'press L; wait 20; press DOWN; wait 10; press DOWN; wait 10; press A; wait 10'),
            ('do', 'press DOWN; wait 10; press A; wait 10'), ('expect', 'feed~of 2 id 1 code 0'),
            ('keep', 'folder'), ('do', 'press A; wait 8; press A; wait 20'),
            ('same', 'folder'), ('expect', 'growth~1 care 0 food 1 feats 0'), ('expect', 'chips=31'),
            ('restart', '--scene title'), ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=continue'), ('repeat', 'press A; wait 40', 'scene=emu'),
            ('until', 'place=Virus Den', 1200), ('do', 'wait 120; press L; wait 20'),
            ('expect', 'growth~1 care 0 food 1 feats 0'), ('expect', 'chips=31'), ('same', 'folder'),
        ],
    ),
}
