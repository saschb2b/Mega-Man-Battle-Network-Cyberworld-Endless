"""Issue #897: nothing drawn reads the game. With the GBA core on a thread
of its own (the New 3DS, the Vita; here CYBERWORLD_EMU_THREAD=1) the frame
done is drawn while the next one runs, and a read of the game made while
drawing waits for that next frame: the drawing then stands behind the GBA
where it ran beside it, a frame's worth of the system's time lost each
time. 0.24.0 read the game's mode for the PET menu's picture on every frame
drawn, and the 3DS ran slower than before 0.22.0.

The state's `drawwaits` counts those waits since the start. Each course
walks a part of the game with what is drawn over it up (SELECT's map left
open, the PET's menu, a battle, the town) and holds the count at 0
(docs/engine/emulation/thread.md, Nothing drawn reads the game). The PET's
menu stands on the map's picture, kept as START goes down now where it was
copied every other frame: `petfield kept` says it was. And once the menu
stands still, the game's frames run without BN6's own picture of it
(`petpicture kept`), drawn again while the cursor is on EXIT."""
import cw_routes

THREAD = 'CYBERWORLD_EMU_THREAD=1 '
LAYER = THREAD + '--scene emu --dev quiet --seed 3 --run-depth 2'
TOWN = THREAD + '--scene town --seed 2'

PAGED = ('repeat', 'press A; wait 30', 'held=none', 30)         # a chat's boxes to its end, MegaMan free again
ARRIVE = [('do', 'wait 240'), PAGED, ('do', 'wait 30'), PAGED, ('expect', 'screen=map')]
NONE = ('expect', 'drawwaits=0')

MANY = {
    # a layer walked: the picture, the counters, the dive's band's place
    'layer': dict(START=LAYER, STEPS=ARRIVE + [
        ('do', 'hold RIGHT 40; wait 20; hold LEFT 40; wait 60'),
        NONE,
    ]),
    # SELECT's map left open while MegaMan walks under it, and its way worked out
    'map-open': dict(START=LAYER, STEPS=ARRIVE + [
        ('do', 'press SELECT; wait 60'),
        ('expect', 'map=open'),
        ('do', 'hold RIGHT 40; wait 60'),
        ('expect', 'map=open'),
        NONE,
    ]),
    # the PET's menu of ours over BN6's, opened from the layer and closed again
    'pet-menu': dict(START=LAYER, STEPS=ARRIVE + [
        ('repeat', 'press START; wait 40', 'screen=pet', 6),
        ('expect', 'petmenu=at ChipFolder'),
        ('expect', 'petfield=kept'),                            # the map's picture behind it, kept as START went down
        ('do', 'wait 120'),                                     # BN6's panel slid in, PLACE's name typed
        ('expect', 'petpicture=kept'),                          # ... and its picture kept: the game's frames run without it
        ('do', 'press RIGHT; wait 10; press RIGHT; wait 30'),
        ('expect', 'petmenu=at EXIT'),
        ('expect', 'petpicture=live'),                          # EXIT pulses under the cursor: drawn again
        ('do', 'press LEFT; wait 30'),
        ('expect', 'petpicture=kept'),
        ('do', 'press DOWN; wait 30; press RIGHT; wait 30'),
        ('repeat', 'press B; wait 40', 'screen=map', 8),
        ('do', 'wait 30'),
        NONE,
    ]),
    # ... and with the core between the frames' drawing, as on most systems
    'pet-menu-field': dict(START=LAYER.replace(THREAD, ''), STEPS=ARRIVE + [
        ('do', 'hold FAST+START 1; wait 46'),
        ('expect', 'screen=pet'),
        ('expect', 'petfield=kept'),
        ('do', 'press A; wait 65'),
        ('expect', 'screen=folders'),
        ('do', 'press B; wait 50'),
        ('expect', 'screen=pet'),
        ('expect', 'petfield=kept'),
    ]),
    # a battle from its start
    'battle': dict(START=LAYER, STEPS=ARRIVE + [
        ('do', 'battle'),
        ('until', 'screen=battle', 1200),
        ('do', 'wait 300'),
        NONE,
    ]),
    # The Relay's operator HUD used to wait for the next frame even to
    # decide whether to draw. Spend charge on both a cycle and a chip.
    # (seed 1: seed 4's layer 4 holds a Virus Battler, whose layer the
    # Relay keeps off, --dev relay or not)
    'real-op': dict(
        GUARDS="Issue #1130: the live chip dock and column orders never wait for the next GBA frame.",
        START=THREAD + '--scene emu --seed 1 --run-depth 4 --dev relay,relayyes,quiet,god,folder=301/15',
        STEPS=[
            ('do', 'wait 150; mash A 300; wait 30'),
            ('until', 'opbattle=active', 900),
            ('do', 'press RIGHT; press R; wait 60'),
            ('until', 'custom=gauge 100%', 900),
            ('do', 'press B; wait 15'),
            ('expect', 'custom!=gauge 100%'),
            ('until', 'custom=gauge 100%', 600),
            ('do', 'press LEFT; press L; press A; wait 30'),
            ('expect', 'custom!=gauge 100%'),
            ('until', 'custom=gauge 100%', 900),
            ('expect', 'opbattle=active'),
            NONE,
        ],
    ),
    'archive': dict(
        GUARDS="The Archiver's spare count follows the camera without waiting for the next GBA frame.",
        START=THREAD + '--scene home --run-depth 7 --seed 3',
        STEPS=[
            ('do', 'wait 590; mash A 600; wait 60; chip 1 B 1; wait 150; place -144 84 3; wait 60'),
            ('expect', 'desktag=SEND 2'), NONE,
            ('do', 'press A; wait 65'), ('expect', 'screen=archive'), NONE,
            ('do', 'press B; wait 50'), ('expect', 'chat=closed'), NONE,
        ],
    ),
    'den': dict(
        GUARDS="The garden draws its residents from the camera already read during the update.",
        START=THREAD + '--scene home --run-depth 7 --seed 3 --dev viruses=1',
        STEPS=[
            ('do', 'wait 590; mash A 600; wait 60; place 176 118 3; wait 30; press A; wait 175'),
            ('expect', 'place=Virus Den'), ('do', 'press A; wait 32; hold RIGHT 72; wait 30'),
            NONE,
            ('do', 'press L; wait 30'), ('expect', 'screen=den'), NONE,
        ],
    ),
    # the town, Lan walking, and the PET's menu there
    'town': dict(START=TOWN, STEPS=[
        ('do', cw_routes.ROOM),
        ('do', 'hold DOWN 30; wait 60'),
        ('repeat', 'press START; wait 40', 'screen=pet', 6),
        ('do', 'wait 60'),
        NONE,
    ]),
}
