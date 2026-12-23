"""The PET's entries in a run, each by what the player ends up with
(docs/game/pet.md): a chip swapped into the folder, the Library's pages
turned, a NaviCust program placed and run, a mail read, a song played on
the Jukebox and its mode kept, and left on there for a run's layers,
Options left back to the PET."""
import cw_routes

# (the PET's menu in Lan's room, a new run, and on its first layer)
PET = cw_routes.PET
ROW = {name: row for row, name in enumerate(cw_routes.PET_ROWS)}


def entry(name):
    return ''.join('press DOWN; ' for _ in range(ROW[name])) + 'press A; wait 60'


def town(dev=''):
    return '--scene town --seed 2' + (f' --dev {dev}' if dev else '')


def recording_layer(seed):
    return f'--scene emu --seed {seed} --run-depth 2 --dev quiet'


ARRIVE = 'wait 150; mash A 300; wait 20; press A; wait 60; press A; wait 60'
FIND = ('do', ARRIVE + '; by green; wait 10; press A; wait 40; mash A 90; wait 20')
# (the dev menu's "Win this battle", its fifth row; BN6's RESULT paged to the map)
WIN = 'hold SELECT 4; hold SELECT+R 4; wait 6; press DOWN; press DOWN; press DOWN; press DOWN; press A; wait 60'
CONTINUE = [('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'),
            ('repeat', 'press A; wait 40', 'scene=emu'), ('until', 'screen=map', 2400)]


def left_on(song, mode=0):
    """The Jukebox's file with a song left on: its cartridge and number."""
    return {'jukebox.ini': f'song = {song}\nrun = {song}\nmode = {mode}\n'}


MANY = {
    # Folder: EDIT, the first chip held, the Pack's second put in its place
    'folder-swap': dict(
        GUARDS="The PET's Folder: a chip of the Pack swapped in is the folder MegaMan holds, back on the map and after the PET is opened again.",
        START=town('pack=12'),
        STEPS=[
            ('do', PET),
            ('expect', 'screen=pet'),
            ('expect', 'folder~first Cannon A'),
            ('keep', 'folder'),
            ('do', entry('folder')),
            ('expect', 'screen=folders'),
            ('repeat', 'press A; wait 40', 'screen=folder-edit'),
            ('do', 'press A; wait 30; press RIGHT; wait 30; press DOWN; press A; wait 30'),
            ('repeat', 'press B; wait 40', 'screen=town'),          # (BN6 writes the folder as its editor is left)
            ('expect', 'folder~first HiCannon L'),
            ('keep', 'folder'),
            ('do', 'press START; wait 40; press B; wait 40'),       # the PET again: nothing of it puts the old folder back
            ('until', 'screen=town', 300),
            ('same', 'folder'),
        ]),
    'folder-into-the-net': dict(
        GUARDS="A chip swapped into the folder in Lan's room is in the folder on the run's first layer: the jack-in, Lan's HP and the layer's start leave it as edited.",
        START=town('pack=12'),
        STEPS=[
            ('do', PET + '; ' + entry('folder')),
            ('repeat', 'press A; wait 40', 'screen=folder-edit'),
            ('do', 'press A; wait 30; press RIGHT; wait 30; press DOWN; press A; wait 30'),
            ('repeat', 'press B; wait 40', 'screen=town'),
            ('expect', 'folder~first HiCannon L'),
            ('keep', 'folder'),
            ('do', 'place -40 -8 7; wait 10; press R; wait 40'),       # his PC: Lan's HP
            ('until', "place=Lan's HP", 900),
            ('repeat', 'mash A 60', 'held=none', 20),
            ('do', 'place 267 0 1; wait 10; hold UP+RIGHT 25'),         # its pink pad: the first layer
            ('until', 'layer=1', 900),
            ('repeat', 'mash A 60', 'held=none', 30),
            ('same', 'folder'),
        ]),
    'subchip': dict(
        GUARDS="The PET's SubChip: its screen opens and B goes back to the PET's menu, then to the room, Lan free.",
        START=town(),
        STEPS=[
            ('do', PET + '; ' + entry('subchip')),
            ('expect', 'screen=subchip'),
            ('repeat', 'press B; wait 40', 'screen=pet'),
            ('repeat', 'press B; wait 40', 'screen=town'),
        ]),
    'library-pages': dict(
        GUARDS="The PET's Library: BN6's page first, Right and Left turn its classes, a full Library lists every chip, B goes back to the PET.",
        START=town('library=1'),
        STEPS=[
            ('do', PET + '; ' + entry('library')),
            ('expect', 'screen=library'),
            ('expect', 'library~page bn6 standard row 1'),
            ('expect', 'library~held 200 of 200'),
            ('do', 'press RIGHT; wait 20'),
            ('expect', 'library~page bn6 mega row 1'),
            ('do', 'press RIGHT; wait 20'),
            ('expect', 'library~page bn6 giga'),
            ('do', 'press LEFT; wait 20; press LEFT; wait 20'),
            ('expect', 'library~page bn6 standard'),
            ('do', 'press DOWN; wait 10; press DOWN; wait 10'),
            ('expect', 'library~row 3 of'),
            ('do', 'press B; wait 40'),
            ('expect', 'screen=pet'),
            ('do', 'wait 60'),                                      # ... and stays there: B fell through no further
            ('expect', 'screen=pet'),
        ]),
    'library-new-profile': dict(
        GUARDS="The PET's Library in a first run: the chips of the starting folder alone, the Mega page empty.",
        START=town(),
        STEPS=[
            ('do', PET + '; ' + entry('library')),
            ('expect', 'screen=library'),
            ('expect', 'library~of 200'),
            ('expect', 'library<200'),
            ('do', 'press RIGHT; wait 20'),
            ('expect', 'library~page bn6 mega row 0 of 0'),
        ]),
    'navicust-run': dict(
        GUARDS="The PET's MegaMan: his status, then the NaviCust, where HP+50 placed and RUN makes his HP 150 of 150, on the map too.",
        START=town('program=41'),
        STEPS=[
            ('do', PET),
            ('expect', 'hp=100/100'),
            ('do', entry('megaman')),
            ('expect', 'screen=status'),
            ('repeat', 'press A; wait 60', 'screen=navicust'),
            ('repeat', 'press A; wait 40', 'hp=150/150'),           # the program picked, set down, RUN
            ('repeat', 'press A; wait 40', 'screen=status', 20),    # "RUN complete!", and his status again
            ('expect', 'hp=150/150'),
            ('repeat', 'press B; wait 40', 'screen=town'),
            ('expect', 'hp=150/150'),
        ]),
    'mail-read': dict(
        GUARDS="The PET's E-Mail on a run's first layer: the lab's three mails, one read is unread no more.",
        START='layer',
        STEPS=[
            ('expect', 'mail=3 unread 3'),
            ('do', 'press START; wait 40; ' + entry('mail')),
            ('expect', 'screen=mail'),
            ('repeat', 'press A; wait 30', 'mail=3 unread 2', 40),
            ('repeat', 'press B; wait 40', 'screen=map', 20),
            ('expect', 'mail=3 unread 2'),
        ]),
    'keyitem': dict(
        GUARDS="The PET's KeyItem: its screen opens and B goes back to the PET's menu.",
        START=town(),
        STEPS=[
            ('do', PET + '; ' + entry('keyitem')),
            ('expect', 'screen=keyitem'),
            ('repeat', 'press B; wait 40', 'screen=pet'),
        ]),
    'jukebox-empty': dict(
        GUARDS="An empty collection opens with a hint. Even A, the page keys and START cannot play a missing song.",
        START='jukebox',
        STEPS=[
            ('expect', 'songs~0 of 37'),
            ('do', 'press A; press RIGHT; press START; press R; wait 30'),
            ('expect', 'jukebox~row 0 of 0 playing none mode repeat'),
            ('do', 'press B; wait 32'), ('expect', 'screen=keyitem'),
        ]),
    'jukebox-on-a-layer': dict(
        GUARDS="Play a new song through KeyItem during a dive, with no BtlrCard, then return to the same spot.",
        START='CYBERWORLD_STATE_POS=1 ' + recording_layer(15),
        STEPS=[
            FIND, ('expect', 'recording=0 03'), ('keep', 'pos'),
            ('do', 'wait 180; press START; wait 45; ' + entry('keyitem')),
            ('expect', 'screen=keyitem'), ('do', 'press DOWN; wait 16; press A; wait 35'),
            ('expect', 'screen=jukebox'), ('expect', 'where=layer'),
            ('do', 'press A; wait 66'), ('expect', 'jukebox~playing bn6:03 mode repeat'),
            ('expect', 'juketime=1'),
            ('do', 'press START; wait 33'), ('expect', 'jukebox~mode order'),
            ('do', 'press B; wait 36'), ('expect', 'screen=keyitem'),
            ('do', 'press B; wait 45; press B; wait 54'),
            ('expect', 'where=layer'), ('expect', 'screen=map'), ('same', 'pos'),
            ('expect', 'runmusic~bn6:03 plays'),
        ]),
    'jukebox-run-song': dict(
        GUARDS="A song left on in the Jukebox plays on the layer in place of the layer's own: held under a battle and on again after it, on after a CONTINUE, and off by A on its row, where the layer's own song comes back.",
        START='--scene emu --seed 15 --run-depth 2 --dev quiet,recordings',
        STEPS=[
            ('do', ARRIVE), ('expect', 'runmusic=none'),
            ('do', 'press START; wait 45; ' + entry('keyitem') + '; press DOWN; wait 16; press A; wait 35'),
            ('do', 'press RIGHT; press A; wait 70'),
            ('expect', 'jukebox~playing bn6:13'), ('expect', 'juketime=1'),
            ('do', 'press B; wait 36; press B; wait 45; press B; wait 90'),
            ('expect', 'screen=map'), ('expect', 'runmusic=bn6:13 plays'), ('expect', 'capsule~song title'),
            ('do', 'wait 200'), ('expect', 'capsule~song -'),
            ('do', 'battle'), ('until', 'turn>=1', 1200), ('expect', 'runmusic~bn6:13 held'),
            ('do', 'wait 90; press START; wait 10; press A'), ('until', 'custom>0', 600), ('do', WIN),
            ('expect', 'runmusic~bn6:13 held'),                      # (the win's jingle is BN6's)
            ('repeat', 'mash A 45; wait 35', 'screen=map', 16), ('do', 'wait 60'),
            ('expect', 'runmusic=bn6:13 plays'), ('until', 'capsule!~news', 400), ('expect', 'capsule~song -'),   # (an Emblem first; the song named once)
            ('restart', '--scene title --dev quiet,recordings'), *CONTINUE,
            ('until', 'runmusic~bn6:13 plays', 600),
            ('repeat', 'press B; wait 30', 'held=none', 20),
            ('do', 'press START; wait 45; ' + entry('keyitem') + '; press DOWN; wait 16; press A; wait 35'),
            ('expect', 'jukebox~row 1 of 10 playing bn6:13 mode repeat'),
            ('do', 'press A; wait 10'), ('expect', 'jukebox~row 1 of 10 playing none'),
            ('do', 'press B; wait 36; press B; wait 45; press B; wait 60'),
            ('expect', 'screen=map'), ('expect', 'runmusic=none'), ('expect', 'capsule~off'),
        ]),
    'jukebox-run-song-act': dict(
        GUARDS="An act with a song left on: it plays on into the next layer, waits for the guardian's prelude and battle, goes on over his arena, and is held at home until the next layer.",
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 15 --run-depth 2 --dev onehit,quiet,recordings',
        FILES=left_on('0 13'),
        STEPS=[
            ('until', 'runmusic~bn6:13 plays', 600),
            ('until', 'layer=3', 6000), ('until', 'held=none', 600), ('expect', 'runmusic~bn6:13 plays'),
            ('until', 'staging=approach', 6000), ('until', 'chat=open', 1200), ('expect', 'runmusic~bn6:13 held'),
            ('until', 'battle=guardian', 1200), ('expect', 'runmusic~bn6:13 held'),
            ('until', 'guardian~beaten', 4000),
            ('until', 'screen=reward-pick', 4000), ('expect', 'runmusic~bn6:13 plays'),
            ('until', 'screen=town', 9000), ('until', 'held=none', 1200), ('expect', 'runmusic~bn6:13 held'),
            ('until', 'layer=4', 9000), ('until', 'held=none', 1200), ('expect', 'runmusic~bn6:13 plays'),
        ]),
    'jukebox-run-song-kept-out': dict(
        GUARDS="The two layers that keep their own sound under a song left on: a Crosstalk layer its radio, Bass's his theme.",
        START='--scene emu --seed 4 --run-depth 5 --setup endless,0,0,0,0,5 --dev side=5,crosstalk=2,quiet,recordings',
        FILES=left_on('0 13'),
        STEPS=[
            ('until', 'held=none', 900), ('do', 'wait 60'),
            ('expect', 'sidelayer=crosstalk'), ('expect', 'runmusic=bn6:13 held'), ('expect', 'capsule~off'),
            ('restart', '--scene emu --seed 3 --run-depth 8 --marks 08 --dev side=2,quiet,recordings'),
            ('until', 'held=none', 900), ('do', 'wait 60'),
            ('expect', 'bassfield=full'), ('expect', 'bassmusic=9'), ('expect', 'runmusic=bn6:13 held'), ('expect', 'capsule~off'),
        ]),
    'jukebox-pictures': dict(
        GUARDS="A release picture can play all three cartridges. A normal restart still has the empty album.",
        START='jukebox --dev recordings', NEEDS=('bn5', 'bn4'),
        STEPS=[
            ('expect', 'jukebox~section 1 of 15'), ('expect', 'songs~0 of 111'),
            ('do', 'press LEFT; press LEFT; press LEFT; press LEFT; wait 20'),
            ('expect', 'jukebox~section 12 of 15'),
            ('do', 'press DOWN; press DOWN; press DOWN; press A; wait 45'),
            ('expect', 'jukebox~playing bn4:10'), ('do', 'press B; wait 20'),
            ('restart', 'jukebox'), ('expect', 'jukebox~row 0 of 0'),
        ]),
    'jukebox-music-only': dict(
        GUARDS="No sound-test pages on an empty profile. A saved voice choice is ignored, the mode and the song left on survive and BN5 music turns straight to BN4.",
        START='jukebox', NEEDS=('bn5', 'bn4'),
        FILES={'jukebox.ini': 'clip = 242\nmode = 1\n'},
        STEPS=[
            ('expect', 'songs~0 of 111'),
            ('do', 'press RIGHT; press A; press R; press A; wait 20'),
            ('expect', 'jukebox~section 0 of 0 row 0 of 0 playing none mode order'),
            ('restart', 'jukebox --dev recordings'),
            ('expect', 'jukebox~section 1 of 15 row 1'),
            ('do', 'press R; ' * 9 + 'press A; wait 15'),
            ('expect', 'jukebox~section 10 of 15'), ('expect', 'jukebox~playing bn5:'),
            ('do', 'press RIGHT; press A; wait 15'),
            ('expect', 'jukebox~section 11 of 15'), ('expect', 'jukebox~playing bn4:'),
            ('do', 'press B; wait 30'),
            ('restart', 'jukebox --dev recordings'),
            ('expect', 'jukebox~section 11 of 15 row 1'), ('expect', 'jukebox~playing bn4:'), ('expect', 'jukebox~mode order'),
            ('restart', 'jukebox'), ('expect', 'jukebox~row 0 of 0 playing none mode order'),   # (an album without it: nothing to play)
        ]),
    'jukebox-ds-battles': dict(
        GUARDS="Double Team DS adds five alternate battle recordings. The four original battle rows stay in place.",
        START='jukebox --dev recordings', NEEDS=('bn5', 'bn4'),
        STEPS=[
            ('do', 'press RIGHT; ' * 7 + 'wait 20'),
            ('expect', 'jukebox~section 8 of 15 row 1 of 9'),
            ('do', 'press DOWN; ' * 3 + 'press A; wait 20'),
            ('expect', 'jukebox~playing bn5:17'),
            *[step for song in range(0x25, 0x2a) for step in (
                ('do', 'press DOWN; press A; wait 45'),
                ('expect', f'jukebox~playing bn5:{song:02X}'))],
        ]),
    'jukebox-plays': dict(
        GUARDS="The Jukebox, KeyItem's: A plays the song under the cursor, another row another song, START turns the mode, B closes it back to KeyItem, it opens again on the song left on and its mode, and A on that song stops it.",
        START=recording_layer(15),
        STEPS=[
            FIND, ('expect', 'recording=0 03'),
            ('restart', recording_layer(15)), FIND, ('expect', 'songs~1 of 37'),
            ('restart', recording_layer(4)), FIND, ('expect', 'songs~2 of 37'),
            ('restart', 'jukebox'), ('expect', 'screen=jukebox'),
            ('expect', 'jukebox~playing none mode repeat'),
            ('do', 'press A; wait 30'),
            ('expect', 'jukebox~row 1 of 2 playing bn6:03'),
            ('do', 'press DOWN; wait 10; press A; wait 30'),
            ('expect', 'jukebox~row 2 of 2 playing bn6:'),
            ('keep', 'jukebox'),
            ('do', 'press START; wait 20'),
            ('expect', 'jukebox~mode order'),
            ('do', 'press B; wait 40'),
            ('expect', 'screen=keyitem'),
            ('do', 'wait 60'),
            ('expect', 'screen=keyitem'),
            ('do', 'press A; wait 40'),                             # opened again: the song on, the row and the mode kept
            ('expect', 'jukebox~row 2 of 2 playing bn6:'), ('expect', 'jukebox~mode order'),
            ('do', 'press A; wait 10'),
            ('expect', 'jukebox~row 2 of 2 playing none mode order'),
        ]),
    'options-back': dict(
        GUARDS="The PET's Options in a run: Options' Display page, and B goes back to the PET's menu, not through it to the room.",
        START=town(),
        STEPS=[
            ('do', PET + '; ' + entry('options')),
            ('expect', 'screen=options-display'),
            ('do', 'press B; wait 40'),
            ('expect', 'screen=pet'),
            ('do', 'wait 60'),
            ('expect', 'screen=pet'),
        ]),
}
