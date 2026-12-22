"""The capsule at the picture's top (docs/design/parts/data-capsule.md): its button
opens the run's song's player over the held game, a song and a mode picked
there are kept, Stop gives the layer its own back, a song tried at home is
heard only while it is open; news with a button of their own; a finger's
tap instead of the button; and no key held at its closing reaches the game."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from home_pet import ARRIVE, CONTINUE, FIND, left_on, recording_layer  # noqa: E402

LAYER = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 15 --run-depth 2 --dev quiet,recordings'
HOME = '--scene home --seed 7 --run-depth 10 --dev quiet,recordings'
OPEN = [('do', 'press CAPSULE; wait 24'), ('expect', 'capsule~open')]
# (where a finger lands on a 960x540 screen, the picture at 2x between the
# touch controls: the capsule at rest, its Next and a place under it)
REST, NEXT, BESIDE = '480,128', '532,198', '480,330'

MANY = {
    'player': dict(
        GUARDS="The capsule's button opens the player over the held layer: Next plays another song at once, Left and Right move the focus, START turns the mode, its button closes it; the song and the mode are the run's after a CONTINUE too.",
        START=LAYER,
        FILES=left_on('0 13'),
        STEPS=[
            ('do', ARRIVE), ('expect', 'capsule~song title'), ('expect', 'runmusic=bn6:13 plays'),
            ('do', 'wait 200'), ('expect', 'capsule~song -'),
            ('keep', 'pos'), *OPEN, ('expect', 'player=at next mode repeat heard 1'),
            ('do', 'press A; wait 20'), ('expect', 'runmusic=bn6:10 plays'),
            ('do', 'press LEFT; press LEFT; hold UP 40; wait 6'), ('expect', 'player~at back'), ('do', 'press A; wait 20'), ('expect', 'runmusic=bn6:13 plays'),
            ('do', 'press R; wait 20'), ('expect', 'runmusic=bn6:10 plays'),
            ('do', 'press START; press START; wait 6'), ('expect', 'player~mode shuffle'), ('expect', 'screen=map'),
            ('do', 'press CAPSULE; wait 30'), ('expect', 'capsule~song -'), ('expect', 'runmusic=bn6:10 plays'),
            ('expect', 'screen=map'), ('same', 'pos'),                  # (the game stood still under it)
            ('do', 'press L; wait 60'), ('expect', 'chat=open'), ('expect', 'capsule~song -'),   # (his words, and L's counts beside it)
            ('restart', '--scene title --dev quiet,recordings'), *CONTINUE,
            ('until', 'runmusic=bn6:10 plays', 600), ('repeat', 'press B; wait 30', 'capsule~song title', 30),
            *OPEN, ('expect', 'player~mode shuffle heard 1'),
        ]),
    'stop-and-list': dict(
        GUARDS="Stop on the capsule gives the layer its own song back, Play the chosen one again, and the list opens the whole Jukebox over the map, B back to it; a button held as the capsule closes is not the game's.",
        START=LAYER,
        FILES=left_on('0 13'),
        STEPS=[
            ('do', ARRIVE + '; wait 200'), *OPEN,
            ('do', 'press LEFT; press A; wait 10'), ('expect', 'player~at play mode repeat heard 0'), ('expect', 'runmusic=none'),
            ('do', 'press A; wait 10'), ('expect', 'player~at play mode repeat heard 1'), ('expect', 'runmusic~plays'),
            ('do', 'press RIGHT; press RIGHT; press A; wait 40'), ('expect', 'screen=jukebox'), ('expect', 'capsule~off'),
            ('do', 'press B; wait 40'), ('expect', 'screen=map'), ('expect', 'runmusic~plays'),
            *OPEN, ('do', 'press LEFT; press A; wait 6; hold START 4; hold START+CAPSULE 4; hold START 20; wait 30'),
            ('expect', 'capsule~off'), ('expect', 'screen=map'), ('expect', 'runmusic=none'),
            ('do', 'press START; wait 40'), ('expect', 'screen=pet'),
        ]),
    'at-home': dict(
        GUARDS="At home the capsule picks the next run's song: heard while it is open, quiet for the place's own once it closes.",
        START=HOME,
        FILES=left_on('0 13'),
        STEPS=[
            ('until', 'chat=open', 900), ('repeat', 'mash A 30', 'capsule~news saved', 20), ('expect', 'capsulesays=Run saved'),
            ('until', 'capsule~off', 400), ('expect', 'held=none'), ('expect', 'runmusic=bn6:13 held'),
            *OPEN, ('expect', 'player=at play mode repeat heard 0'),
            ('do', 'press R; wait 30'), ('expect', 'runmusic=bn6:10 tried'), ('expect', 'player~heard 1'),
            ('do', 'press B; wait 30'), ('expect', 'runmusic=bn6:10 held'), ('expect', 'capsule~off'), ('expect', 'screen=town'),
        ]),
    'new-song': dict(
        GUARDS="A song found on a layer comes up on the capsule, and its button plays it there: no way through the PET.",
        START=recording_layer(15),
        STEPS=[
            FIND, ('expect', 'recording=0 03'), ('expect', 'capsule~news recording'),
            ('do', 'press CAPSULE; wait 30'), ('expect', 'runmusic=bn6:03 plays'), ('expect', 'capsule~song title'), ('expect', 'screen=map'),
        ]),
    'no-songs': dict(
        GUARDS="With no song found the capsule opens on its list, and the empty Jukebox behind it plays nothing.",
        START=recording_layer(15),
        STEPS=[
            ('do', ARRIVE), ('expect', 'capsule~off'), *OPEN, ('expect', 'player~at list'),
            ('do', 'press R; press L; wait 6'), ('expect', 'runmusic=none'),
            ('do', 'press A; wait 40'), ('expect', 'jukebox~row 0 of 0'),
            ('do', 'press B; wait 40'), ('expect', 'screen=map'),
        ]),
    'touch': dict(
        GUARDS="A tap opens the capsule, one on Next plays the next song, and one beside it closes it, each the capsule's alone.",
        START=LAYER + f' --touch --size 960x540 --dpi 230 --taps 800:{REST};860:{NEXT};920:{BESIDE}',
        FILES=left_on('0 13'),
        STEPS=[
            ('do', ARRIVE), ('until', 'frame>=790', 400), ('expect', 'capsule~song'), ('keep', 'pos'),
            ('until', 'capsule~open', 40), ('expect', 'player~at none'),
            ('until', 'runmusic=bn6:10 plays', 90),
            ('until', 'capsule~song', 90), ('do', 'wait 30'), ('expect', 'screen=map'), ('same', 'pos'),
        ]),
}
