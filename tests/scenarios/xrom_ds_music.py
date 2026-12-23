"""Double Team DS's songs on the DS's own sound driver in a run
(docs/multirom/music.md, The DS's own sound): BN6's music player holds a
muted copy of each and the DS's follows what BN6 does with it."""

AREA = '--net-biome x0 --dev quiet'
LAYER = '--scene emu --seed 2 ' + AREA
ARRIVE = [('do', 'wait 150; mash A 300; wait 20; press A; wait 60; press A; wait 60'), ('expect', 'held=none')]

MANY = {
    'battle': dict(
        GUARDS="A layer's song on the DS's driver through the PET, a battle, a DarkChip under the cursor (BN6 turns its music down to half) and the win, each with the DS's own.",
        START=LAYER, NEEDS=('bn5', 'bn4'),
        STEPS=ARRIVE + [
            ('expect', 'dsmusic=13 plays level 256 tempo 256 pitch 0'),
            ('do', 'press START; wait 45'), ('expect', 'screen=pet'), ('expect', 'dsmusic~13 plays'),
            ('do', 'press B; wait 60'), ('expect', 'screen=map'), ('expect', 'dsmusic~13 plays'),
            ('do', 'chip 695 A 30; battle'), ('until', 'phase=custom', 1200),
            ('until', 'dsmusic=15 plays level 128 tempo 256 pitch 0', 120),
            ('do', 'press RIGHT; wait 10; ' * 5),                 # (to OK, off the chips)
            ('expect', 'dsmusic=15 plays level 256 tempo 256 pitch 0'),
            ('do', 'press A; wait 10'), ('until', 'custom>0', 900),
            ('do', 'press START; wait 60'), ('expect', 'dsmusic~15 plays'),   # (BN6's pause leaves its music on)
            ('do', 'press START; wait 30; wipe'),
            ('until', 'dsmusic~19 plays', 600),
            ('repeat', 'mash A 45; wait 35', 'screen=map', 16),
            ('until', 'dsmusic~13 plays', 600),
        ]),
    'continue': dict(
        GUARDS="A CONTINUE in the middle of a layer's song: it is on the DS's driver again.",
        START=LAYER + ',recordings', NEEDS=('bn5',),
        STEPS=ARRIVE + [
            ('expect', 'dsmusic~13 plays'), ('do', 'wait 900'),
            ('restart', f'--scene title {AREA},recordings'),
            ('repeat', 'press START; wait 40', 'title=menu'), ('expect', 'cursor=continue'),
            ('repeat', 'press A; wait 40', 'scene=emu'), ('until', 'screen=map', 2400),
            ('until', 'dsmusic~13 plays', 600),
            ('repeat', 'press B; wait 30', 'held=none', 20),
        ]),
    'run-song': dict(
        GUARDS="A song of Double Team DS left on in the Jukebox takes the layer's place on the PET's own player, held under a battle.",
        START=LAYER + ',recordings', NEEDS=('bn5',), FILES={'jukebox.ini': 'song = 1 14\nrun = 1 14\nmode = 0\n'},
        STEPS=ARRIVE + [
            ('until', 'runmusic~bn5:14 plays', 600), ('expect', 'dsmusic=none'),
            ('do', 'battle'), ('until', 'phase=custom', 1200),
            ('expect', 'runmusic~bn5:14 held'), ('expect', 'dsmusic~15 plays'),
            ('do', 'wait 90; press START; wait 10; press A'), ('until', 'custom>0', 900),
            ('do', 'wipe'), ('until', 'dsmusic~19 plays', 600),
            ('repeat', 'mash A 45; wait 35', 'screen=map', 16),
            ('until', 'runmusic~bn5:14 plays', 600), ('expect', 'dsmusic=none'),
        ]),
    'capsule': dict(
        GUARDS="The capsule over a layer whose song the DS's driver plays: that goes on under it, is held while the one left on in the Jukebox is played there, and is back once that is stopped.",
        START=LAYER + ',recordings', NEEDS=('bn5',), FILES={'jukebox.ini': 'song = 1 14\nmode = 0\n'},
        STEPS=ARRIVE + [
            ('expect', 'runmusic=none'), ('expect', 'dsmusic~13 plays'),
            ('do', 'press CAPSULE; wait 24'), ('expect', 'capsule~open'), ('expect', 'player~at play'), ('expect', 'dsmusic~13 plays'),
            ('do', 'press A; wait 20'), ('expect', 'runmusic~bn5:14 plays'), ('expect', 'dsmusic~13 held'),
            ('do', 'press A; wait 20'), ('expect', 'runmusic=none'), ('expect', 'dsmusic~13 plays'),
            ('do', 'press A; wait 20; press CAPSULE; wait 30'), ('expect', 'capsule~song'),
            ('expect', 'runmusic~bn5:14 plays'), ('expect', 'dsmusic=none'),
        ]),
}
