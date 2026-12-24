"""BN5's songs from its GBA version, for the player who adds that ROM
(docs/multirom/music.md, BN5's music from the GBA): BN6's music player holds
the GBA's own song and nothing of the DS's sounds, Options turns it while
a song plays, and the ROMs screen takes the file without a word of it to
anybody who has none."""

AREA = '--net-biome x0 --dev quiet'
LAYER = '--scene emu --seed 2 ' + AREA
ARRIVE = [('do', 'wait 150; mash A 300; wait 20; press A; wait 60; press A; wait 60'), ('expect', 'held=none')]
SETS = ('bn5', 'bn4')
ALL = (*SETS, 'bn5gba')
TITLE = 'HOME={dir} --scene title --dev settings'
LAUNCHER = 'HOME={dir} --scene launcher --dev settings'
GBA, DS = ('expect', 'bn5music=gba 13'), ('expect', 'bn5music=ds 13')


def audio(line, select='press SELECT; wait 40'):
    """Options' Audio page open, the cursor on a line."""
    return [
        ('repeat', select, 'screen~options', 3),
        ('repeat', 'press R; wait 20', 'screen=options-audio', 3),
        ('repeat', 'press DOWN; wait 6', f'line={line}', 8),
    ]


PLAY = [('repeat', 'press DOWN; wait 6; press RIGHT; wait 6', 'romfocus=play', 3), ('do', 'press A; wait 10'), ('until', 'screen=title', 600)]

MANY = {
    'battle': dict(
        GUARDS="The GBA's songs on a layer, under the PET, in a battle and at the win, each held by BN6's music player, with none of the DS's sounding.",
        START=LAYER + ' --bn5-music gba', NEEDS=ALL,
        STEPS=ARRIVE + [
            GBA, ('expect', 'dsmusic=none'),
            ('do', 'press START; wait 45'), ('expect', 'screen=pet'), GBA,
            ('do', 'press B; wait 60'), ('expect', 'screen=map'), GBA,
            ('do', 'battle'), ('until', 'phase=custom', 1200),
            ('until', 'bn5music=gba 15', 120), ('expect', 'dsmusic=none'),
            ('do', 'wait 90; press START; wait 10; press A'), ('until', 'custom>0', 900),
            ('do', 'wipe'), ('until', 'bn5music=gba 19', 600),
            ('repeat', 'mash A 45; wait 35', 'screen=map', 16),
            ('until', 'bn5music=gba 13', 600), ('expect', 'dsmusic=none'),
        ]),
    'turned-in-a-run': dict(
        GUARDS="BN5 music turned in the PET's Options while a layer's song plays: the same song goes on from the other version at once, both ways, and a battle after it has that version's.",
        START=LAYER, NEEDS=ALL,
        STEPS=ARRIVE + [
            ('do', 'press START; wait 45'), ('expect', 'screen=pet'),
            ('repeat', 'press DOWN; wait 14', 'petmenu~Options', 12),
            *audio('bn5music', 'press A; wait 40'),
            ('expect', 'value=DS'), DS, ('expect', 'dsmusic~13 plays'),
            ('do', 'press RIGHT; wait 20'), ('expect', 'value=GBA'), GBA, ('expect', 'dsmusic=none'),
            ('do', 'press RIGHT; wait 20'), ('expect', 'value=DS'), DS, ('expect', 'dsmusic~13 plays'),
            ('do', 'press LEFT; wait 20'), GBA,
            ('repeat', 'press B; wait 40', 'screen=map', 4), GBA,
            ('do', 'battle'), ('until', 'phase=custom', 1200),
            ('until', 'bn5music=gba 15', 120), ('expect', 'dsmusic=none'),
        ]),
    'continue-from-the-ds': dict(
        GUARDS="A run saved with the DS's songs and gone on with the GBA's: the state's song is the other version's, and the layer's plays from the GBA.",
        START=LAYER, NEEDS=ALL,
        STEPS=ARRIVE + [
            DS, ('do', 'wait 900'),
            ('restart', f'--scene title {AREA} --bn5-music gba'),
            ('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'),
            ('repeat', 'press A; wait 40', 'scene=emu'), ('until', 'screen=map', 2400),
            ('until', 'bn5music=gba 13', 600), ('expect', 'dsmusic=none'),
            ('repeat', 'press B; wait 30', 'held=none', 20),
        ]),
    'continue-without-the-file': dict(
        GUARDS="A run saved with the GBA's songs and gone on where that ROM is no longer there, whatever settings.ini says: the DS's play.",
        START=LAYER + ' --bn5-music gba', NEEDS=ALL,
        STEPS=ARRIVE + [
            GBA, ('do', 'wait 900'),
            ('restart', f'--scene title {AREA} --bn5-music ds'),
            ('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'),
            ('repeat', 'press A; wait 40', 'scene=emu'), ('until', 'screen=map', 2400),
            ('until', 'bn5music=ds 13', 600), ('expect', 'dsmusic~13 plays'),
            ('repeat', 'press B; wait 30', 'held=none', 20),
        ]),
    'kept-in-options': dict(
        GUARDS="Options' BN5 music comes on the DS's songs, is kept over a restart, and START's question puts it back.",
        START=TITLE, NEEDS=ALL,
        STEPS=[
            *audio('bn5music'), ('expect', 'value=DS'),
            ('do', 'press RIGHT; wait 6'), ('expect', 'value=GBA'), ('do', 'press B; wait 20'),
            ('restart', TITLE),
            *audio('bn5music'), ('expect', 'value=GBA'),
            ('do', 'press START; wait 6; press LEFT; wait 6; press A; wait 6'), ('expect', 'value=DS'),
            ('do', 'press B; wait 20'),
            ('restart', TITLE),
            *audio('bn5music'), ('expect', 'value=DS'),
        ]),
    'nobody-else-reads-of-it': dict(
        GUARDS="Without the ROM Options has no BN5 music, even where settings.ini asks for the GBA's, and the ROMs screen says nothing until BN5's own cartridge is pressed.",
        START=TITLE, NEEDS=SETS, FILES={'settings.ini': 'bn5_music = gba\n'},
        STEPS=[
            *audio('sound'),
            *[('do', 'press DOWN; wait 6'), ('expect', 'line!=bn5music')] * 4,
            ('do', 'press B; wait 20'),
            ('restart', 'GAMESCOPE_WAYLAND_DISPLAY=1 ' + LAUNCHER),   # (no chooser: a press never opens this machine's)
            ('expect', 'romnote!~GBA'),
            ('do', 'press UP; wait 6'), ('expect', 'romnote!~GBA'),
            ('do', 'press LEFT; wait 6'), ('expect', 'romfocus=bn5'), ('expect', 'romnote!~GBA'),
            ('do', 'press A; wait 6'), ('expect', "romnote~Prefer BN5's GBA music? Put Team Colonel or ProtoMan in"),
            ('do', 'press LEFT; wait 6; press RIGHT; wait 6'), ('expect', 'romnote!~GBA'),
        ]),
    'dropped-in': dict(
        GUARDS="The file dropped on the ROMs screen beside the three: its music is on, in the run and in Options, and still after a restart, from the copy kept.",
        START=LAUNCHER, NEEDS=ALL, ROMS=('bn6', *SETS),
        STEPS=[
            ('do', 'wait 20; drop {bn5gba}; wait 30'),
            ('expect', "romnote~BN5 now plays its GBA music"), ('expect', 'romnotekind=good'), ('expect', 'roms=bn6 bn5 bn4'),
            *PLAY, *audio('bn5music'), ('expect', 'value=GBA'), ('do', 'press B; wait 20'),
            ('restart', LAYER + ' --dev quiet,settings'), *ARRIVE, GBA,
            ('restart', 'GAMESCOPE_WAYLAND_DISPLAY=1 ' + LAUNCHER),
            ('do', 'press UP; wait 6; press LEFT; wait 6; press A; wait 6'), ('expect', "romnote~BN5's GBA version is in"),
        ]),
    'before-the-ds-one': dict(
        GUARDS="With BN5's DS ROM still missing the GBA version is told as a game that fills no slot, and is taken once the DS one is in.",
        START=LAUNCHER, NEEDS=ALL, ROMS=('bn6', 'bn4'),
        STEPS=[
            ('do', 'wait 20; drop {bn5gba}; wait 30'),
            ('expect', 'romnotekind=bad'), ('expect', 'romnote~is a GBA game. Use Double Team DS'), ('expect', 'roms=bn6 bn4'),
            ('do', 'drop {bn5}; wait 30'), ('expect', 'roms=bn6 bn5 bn4'), ('expect', 'romnote!~GBA music'),
            ('do', 'drop {bn5gba}; wait 30'), ('expect', "romnote~BN5 now plays its GBA music"),
        ]),
    'all-at-once': dict(
        GUARDS="All four files in one drop, BN5's GBA version first: the three fill their slots and its music is on.",
        START=LAUNCHER, NEEDS=ALL, ROMS=(),
        STEPS=[
            ('do', 'wait 20; drop {bn5gba}; drop {bn5}; drop {bn6}; drop {bn4}; wait 30'),
            ('expect', 'roms=bn6 bn5 bn4'), ('expect', "romnote~BN5 now plays its GBA music. BN6, BN5 and BN4 added"), ('expect', 'romnotekind=good'),
            *PLAY, *audio('bn5music'), ('expect', 'value=GBA'),
        ]),
}
