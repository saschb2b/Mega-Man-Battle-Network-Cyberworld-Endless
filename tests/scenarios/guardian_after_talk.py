"""Beating NebulaGrey with a bugged NaviCust and a DarkChip used in the
fight: neither the BugFrag-shedding line nor the DarkChip price line may
cut into the guardian's defeat or logout staging (whose own chat scripts
otherwise overwrite the talk slot before its box opens and leave talk's
player lock stuck with no box on screen, freezing movement, L, R and PET
Save after the Guardian Data appears). And reloading the save taken at
the arena's door keeps laststop told so MegaMan does not repeat his
"just ahead" line."""

AFTER_START = '--scene emu --run-depth 37 --seed 2 --dev legend=22,quiet,hp=1000,god,onehit,programs=6,darkchips=0x8,folder=288 --talk bugfrag:400'

AFTER = [
    # Clear arrival talk and take the BugFrag so DrkRecov burns one.
    ('do', 'wait 120; mash A 300; wait 30'),
    ('repeat', 'mash A 60; wait 20', 'chat=closed', 10),
    ('until', 'bugfrags=1', 900),
    ('repeat', 'press A; wait 20', 'chat=closed', 15),
    # Open NaviCust, place SuprArmr off the command line to bug the board, RUN, and return to the map.
    ('do', 'press START; wait 30; press DOWN; press DOWN; press DOWN; press A; wait 40; press A; wait 60'),
    ('expect', 'screen=navicust'),
    ('do', 'press A; wait 20; press UP; wait 10; press A; wait 20; press START; wait 20'),
    ('repeat', 'press A; wait 40', 'screen=status', 20),
    ('repeat', 'press B; wait 40', 'doing=map', 15),
    ('repeat', 'mash A 60; wait 20', 'chat=closed', 15),
    ('expect', 'held=none'),
    # Step into NebulaGrey's arena (dismissing MegaMan's "just ahead" line, saving "From the arena's door") and start the battle.
    ('do', 'by arena; wait 10'),
    ('repeat', 'press A; wait 20', 'chat=closed', 20),
    ('repeat', 'hold AHEAD 40', 'staging=approach', 8),
    ('until', 'card=grand', 600),
    ('until', 'chat=open', 480),
    ('repeat', 'press A; wait 20', 'guardian=NebulaGrey fighting', 40),
    # Wait for NebulaGrey's entrance and BN5's Custom Screen, pick and use DrkRecov * (burns BugFrag), then win.
    ('do', 'wait 360; press A; wait 20; press START; wait 15; press A; wait 120; press A; wait 120'),
    ('do', 'hold SELECT 4; hold SELECT+R 4; wait 6; press DOWN; press DOWN; press DOWN; press DOWN; press A; wait 60'),
    ('repeat', 'press A; wait 40', 'doing=map', 30),
    # During B_AFTER and B_LAST_WORD, no director talk (BugFrag or DarkChip) may start.
    ('expect', 'talk=none'),
    ('do', 'wait 15'),
    ('expect', 'talk=none'),
    ('until', 'chat=open', 120),
    ('expect', 'talk=none'),
    # Dismiss NebulaGrey's defeat line: during B_LOGOUT, no director talk may start either.
    ('repeat', 'press A; wait 10', 'staging=logout', 10),
    ('expect', 'talk=none'),
    ('do', 'wait 10'),
    ('expect', 'talk=none'),
    # Once the Guardian Data appears, both post-battle talks run cleanly and release MegaMan.
    ('until', 'data=fresh|data=waiting', 300),
    ('until', 'chat=open', 120),
    ('expect', 'talk=director'),
    ('repeat', 'press A; wait 20', 'darktaught=price', 25),
    ('repeat', 'press A; wait 20', 'chat=closed', 25),
    ('expect', 'talk=none'),
    ('expect', 'held=none'),
    ('expect', 'bugfrags>=1'),
    # L works, and PET Save actually saves the run.
    ('do', 'press L; wait 20'),
    ('expect', 'talk=director'),
    ('repeat', 'press A; wait 20', 'chat=closed', 25),
    ('expect', 'held=none'),
    ('do', 'press START; wait 30; press UP; wait 10; press A; wait 60'),
    ('repeat', 'press A; wait 20', 'chat=closed', 20),
    ('expect', 'saves>=4'),
]

DOOR_RELOAD_START = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet'

DOOR_RELOAD = [
    ('until', 'battle=guardian', 4000),
    ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene title --guardian 1 --dev onehit,quiet'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('repeat', 'wait 10', 'card=area', 120),
    ('expect', 'laststop=told'),
    ('expect', 'talk=none'),
    ('until', 'battle=guardian', 2400),
]

MANY = {
    'after': dict(NEEDS=('bn5',), START=AFTER_START, STEPS=AFTER),
    'door-reload': dict(START=DOOR_RELOAD_START, STEPS=DOOR_RELOAD),
}
