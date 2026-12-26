"""Three verified ROMs before PLAY. Selections may arrive in any order,
or together. A partial set stays in the launcher or stops at the error
screen on a system without a picker."""

# (HOME the game's own folder: with no ROM the screen looks where downloads
# and front ends keep theirs, and would find this machine's)
LAUNCHER = 'HOME={dir} --scene launcher'
TITLE = 'CYBERWORLD_TEST_ROMS=strict HOME={dir} --scene title'
ALL = ('bn5', 'bn4')
PLAY = [   # PLAY: the game begins on its title
    ('expect', 'romfocus=play'),
    ('do', 'press A; wait 10'),
    ('until', 'screen=title', 600),
    ('expect', 'title=start|title=summary'),
]

HINT = [   # BN5's open spot, its GBA version found: what is needed, then what that one is for
    ('expect', 'romfocus=bn5'),
    ('expect', 'romnotekind=info'),
    ('expect', 'romnote~BN5 Double Team DS (USA) or Twin Leaders DS (Japan)'),
    ('expect', 'romnote~Your GBA version only adds music'),
]


def beside(game):
    missing = 'bn5' if game == 'bn4' else 'bn4'
    return dict(START=LAUNCHER, NEEDS=(game,), STEPS=[
        ('expect', f'roms=bn6 {game}'),
        ('expect', f'romfocus={missing}'),
        ('do', 'press START; wait 20'),
        ('expect', 'screen=launcher'),
    ])


def dropped(game):
    other = 'bn5' if game == 'bn4' else 'bn4'
    return dict(START=LAUNCHER, NEEDS=ALL, ROMS=('bn6', other), STEPS=[
        ('expect', f'romfocus={game}'),
        ('do', 'drop {%s}; wait 30' % game),
        ('until', 'roms=bn6 bn5 bn4', 600),
        ('expect', 'romnotekind=good'),
        *PLAY,
        ('restart', TITLE),
        ('expect', 'screen=title'),
        ('expect', 'roms=bn6 bn5 bn4'),
    ])


MANY = {
    'bn6-alone': dict(START=LAUNCHER, STEPS=[
        ('expect', 'screen=launcher'),
        ('expect', 'roms=bn6'),
        ('expect', 'cartridges=bn6 bn5 bn4'),     # the other games' spots stand open
        ('expect', 'romfocus=bn5'),
        ('expect', 'romnote~Double Team DS'),
        ('do', 'press START; wait 20'),
        ('expect', 'screen=launcher'),
    ]),
    # START plays from any place on the screen with a complete set.
    'start-plays': dict(START=LAUNCHER, NEEDS=ALL, STEPS=[
        ('do', 'wait 20; press UP; wait 6'),
        ('expect', 'romfocus!=play'),
        ('do', 'press START; wait 10'),
        ('until', 'screen=title', 600),
    ]),
    # the cursor walks the cartridges and the buttons; an empty spot with no chooser says where to put the ROM
    'the-cursor-walks': dict(START=LAUNCHER, NEEDS=ALL, STEPS=[
        ('expect', 'romfocus=play'),
        ('do', 'press UP; wait 6'),
        ('expect', 'romfocus=bn4'),               # over PLAY: the last cartridge
        ('do', 'press LEFT; wait 6'),
        ('expect', 'romfocus=bn5'),
        ('do', 'press LEFT; wait 6'),
        ('expect', 'romfocus=bn6'),
        ('do', 'press RIGHT; wait 6; press DOWN; wait 6'),
        ('expect', 'romfocus=play'),
    ]),
    'no-rom': dict(START='GAMESCOPE_WAYLAND_DISPLAY=1 ' + LAUNCHER, ROMS=(), STEPS=[
        ('expect', 'screen=launcher'),
        ('expect', 'roms=none'),
        ('expect', 'romfocus=bn6'),               # the cursor on the cartridge that is needed
        ('do', 'press START; wait 20'),           # START plays nothing yet
        ('expect', 'screen=launcher'),
        ('repeat', 'press DOWN; wait 6; press RIGHT; wait 6', 'romfocus=play', 3),
        ('expect', 'romnote~Downloads'),           # without a chooser, the main button scans again
        ('do', 'press A; wait 20'),
        ('expect', 'screen=launcher'),
        ('expect', 'romnotekind=bad'),
        ('expect', 'roms=none'),
    ]),
    'a-wrong-file-is-refused': dict(START=LAUNCHER, ROMS=(), STEPS=[
        ('do', 'wait 20; drop {wrong}; wait 20'),
        ('expect', 'romnotekind=bad'),
        ('expect', 'romnote~wrong.gba'),
        ('expect', 'roms=none'),
        ('do', 'drop {zip}; wait 20'),            # an archive: unpack it first
        ('expect', 'romnotekind=bad'),
        ('expect', 'romnote~rom.zip'),
        ('expect', 'romnote~No .gba file'),
        ('expect', 'roms=none'),
        ('expect', 'screen=launcher'),
    ]),
    # BN5 is a DS game here: its GBA edition is told which to bring, a card cut short to bring a whole one
    'bn5-is-a-ds-game': dict(START=LAUNCHER, NEEDS=('bn4',), STEPS=[
        ('do', 'wait 20; drop {gba5}; wait 20'),
        ('expect', 'romnotekind=bad'),
        ('expect', 'romnote~is a GBA game. Use Double Team DS'),
        ('do', 'drop {short5}; wait 20'),
        ('expect', 'romnotekind=bad'),
        ('expect', 'romnote~unmodified copy of BN5 Double Team DS'),
        ('expect', 'roms=bn6 bn4'),
        ('expect', 'romfocus=bn5'),
    ]),
    # Lying in the folder, that GBA edition is a hint on BN5's open spot and no more. The screen looks again every
    # three seconds, and said so in yellow on whichever cartridge the cursor was on.
    'a-gba-bn5-in-the-folder': dict(START='GAMESCOPE_WAYLAND_DISPLAY=1 ' + LAUNCHER, NEEDS=('bn4',), ROMS=('bn6', 'bn4', 'gba5'), STEPS=[
        ('expect', 'roms=bn6 bn4'),
        *HINT, ('do', 'wait 200'), *HINT,
        ('do', 'press LEFT; wait 200'), ('expect', 'romfocus=bn6'), ('expect', 'romnotekind=info'), ('expect', 'romnote~BN6 Cybeast Gregar (USA) verified'),
        ('do', 'press RIGHT; wait 6'), *HINT,
        ('do', 'press RIGHT; wait 200'), ('expect', 'romfocus=bn4'), ('expect', 'romnotekind=info'), ('expect', 'romnote~verified. Adds areas'),
        ('do', 'press DOWN; wait 200'), ('expect', 'romfocus=play'), ('expect', 'romnotekind=info'), ('expect', 'romnote~Your GBA version only adds music'),
        ('do', 'press A; wait 20'), ('expect', 'romnotekind=bad'), ('expect', 'romnote~is a GBA game. Use Double Team DS'),   # SCAN AGAIN, answered once
        ('do', 'press UP; wait 200'), ('expect', 'romfocus=bn4'), ('expect', 'romnotekind=info'),
    ]),
    # ... and a card cut short says so on that spot alone
    'a-cut-ds-card-in-the-folder': dict(START=LAUNCHER, NEEDS=('bn4',), ROMS=('bn6', 'bn4', 'gba5', 'short5'), STEPS=[
        ('do', 'wait 200'), ('expect', 'romfocus=bn5'), ('expect', 'romnotekind=bad'), ('expect', 'romnote~unmodified copy of BN5 Double Team DS'),
        ('do', 'press LEFT; wait 200'), ('expect', 'romfocus=bn6'), ('expect', 'romnotekind=info'),
        ('do', 'press RIGHT; wait 6'), ('expect', 'romnotekind=bad'), ('expect', 'romnote~unmodified copy of BN5 Double Team DS'),
    ]),
    # ... and in the ROM folder at the start it is no ROM either
    'a-wrong-file-in-the-folder': dict(START=LAUNCHER, ROMS=('wrong',), STEPS=[
        ('expect', 'screen=launcher'),
        ('expect', 'roms=none'),
        ('expect', 'romfocus=bn6'),
    ]),
    'one-at-a-time': dict(START=LAUNCHER, NEEDS=ALL, ROMS=(), STEPS=[
        ('do', 'wait 20; drop {bn6}; wait 30'),
        ('expect', 'romfocus=bn5'),
        ('expect', 'romnote~Double Team DS'),
        ('do', 'drop {bn5}; wait 30'),
        ('expect', 'romfocus=bn4'),
        ('expect', 'romnote~Red Sun or Blue Moon'),
        ('do', 'press START; wait 20'),
        ('expect', 'screen=launcher'),
        ('restart', LAUNCHER),
        ('expect', 'romfocus=bn4'),
        ('do', 'drop {bn4}; wait 30'),
        *PLAY,
        ('restart', TITLE),
        ('expect', 'screen=title'),
        ('expect', 'roms=bn6 bn5 bn4'),
    ]),
    # BN6 chosen with another game's ROM beside it: both come
    'bn6-dropped-in-brings-bn5-beside-it': dict(START=LAUNCHER, NEEDS=('bn5',), ROMS=(), STEPS=[
        ('expect', 'roms=none'),
        ('do', 'wait 20; drop {roms}/bn6.gba; wait 30'),
        ('until', 'roms=bn6 bn5', 600),
        ('expect', 'romnotekind=good'),
        ('expect', 'romfocus=bn4'),
    ]),
    # Any cartridge identifies the collection. A drop can be the folder itself.
    'choose-bn4-first': dict(START=LAUNCHER, NEEDS=('bn5', 'bn4'), ROMS=(), STEPS=[
        ('do', 'wait 20; drop {roms}/bn4.gba; wait 30'),
        ('expect', 'roms=bn6 bn5 bn4'),
        ('expect', 'romnotekind=good'),
        *PLAY,
        ('restart', TITLE),
        ('expect', 'roms=bn6 bn5 bn4'),
    ]),
    'drop-a-folder': dict(START=LAUNCHER, NEEDS=('bn5', 'bn4'), ROMS=(), STEPS=[
        ('do', 'wait 20; drop {roms}; wait 30'),
        ('expect', 'roms=bn6 bn5 bn4'),
        ('expect', 'romnotekind=good'),
        *PLAY,
    ]),
    'extras-before-gregar': dict(START=LAUNCHER, NEEDS=('bn5', 'bn4'), ROMS=('bn4',), STEPS=[
        ('expect', 'roms=bn4'),
        ('do', 'wait 20; drop {bn5}; wait 20'),
        ('expect', 'roms=bn5 bn4'),
        ('expect', 'romfocus=bn6'),
        ('expect', 'romnote~Gregar'),
        ('restart', LAUNCHER),
        ('expect', 'roms=bn5 bn4'),
        ('do', 'wait 20; drop {bn6}; wait 20'),
        ('expect', 'roms=bn6 bn5 bn4'),
        *PLAY,
    ]),
    'several-files-together': dict(START=LAUNCHER, NEEDS=('bn5', 'bn4'), ROMS=(), STEPS=[
        ('do', 'wait 20; drop {bn5}; drop {wrong}; drop {bn6}; drop {bn4}; wait 20'),
        ('expect', 'roms=bn6 bn5 bn4'),
        ('expect', 'romnote~wrong.gba'),
        ('expect', 'romnotekind=bad'),
        *PLAY,
    ]),
    'one-game-twice': dict(START=LAUNCHER, NEEDS=('bn5',), ROMS=('bn6',), STEPS=[
        ('do', 'drop {bn5}; wait 30; drop {bn5}; wait 30'),
        ('expect', 'roms=bn6 bn5'),
        ('expect', 'romnote~already'),
        ('expect', 'romfocus=bn4'),
    ]),
    'drop-on-the-title': dict(START=TITLE, NEEDS=ALL, STEPS=[
        ('do', 'wait 40; drop {bn4}; wait 20'),
        ('expect', 'screen=launcher'),
        ('expect', 'roms=bn6 bn5 bn4'),
        ('do', 'press B; wait 30'),
        ('expect', 'screen=title'),
        ('restart', TITLE),
        ('expect', 'roms=bn6 bn5 bn4'),
    ]),
    'bn5-beside-bn6': beside('bn5'),
    'bn4-beside-bn6': beside('bn4'),
    'bn5-dropped-in': dropped('bn5'),
    'bn4-dropped-in': dropped('bn4'),
    # R on the title brings the screen back over the game; B, or PLAY, returns to the title
    'r-on-the-title-brings-it-back': dict(START=TITLE, NEEDS=ALL, STEPS=[
        ('repeat', 'press START; wait 40', 'title=menu'),
        ('do', 'press R; wait 20'),
        ('expect', 'screen=launcher'),
        ('expect', 'roms=bn6 bn5 bn4'),
        ('do', 'press B; wait 20'),
        ('expect', 'screen=title'),
        ('do', 'wait 30; press R; wait 20'),
        ('expect', 'screen=launcher'),
        ('repeat', 'press DOWN; wait 6; press RIGHT; wait 6', 'romfocus=play', 3),
        ('do', 'press A; wait 20'),
        ('expect', 'screen=title'),
    ]),
    **{f'no-launcher-missing-{game}': dict(START=TITLE + ' --launcher off', NEEDS=needs, STEPS=[
        ('expect', 'scene=error'),
    ]) for game, needs in [('bn4', ('bn5',)), ('bn5', ('bn4',)), ('both', ())]},
    # The read-only check can show the other two even with no Gregar.
    'no-launcher-missing-bn6': dict(START=TITLE + ' --launcher off', NEEDS=ALL, ROMS=ALL, STEPS=[
        ('do', 'wait 30'),
        ('expect', 'scene=error'),
        ('expect', 'roms=bn5 bn4'),
    ]),
    # no ROM and no ROMs screen (a handheld's start): the error says so, no game
    'no-rom-and-no-roms-screen': dict(START=TITLE, ROMS=(), STEPS=[
        ('do', 'wait 30'),
        ('expect', 'scene=error'),
        ('expect', 'roms=none'),
    ]),
}
