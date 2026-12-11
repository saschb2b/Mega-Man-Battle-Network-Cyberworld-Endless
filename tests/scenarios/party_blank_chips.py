"""Carried chips stay intact (never blank chip 389) on a party's field and on
each partner's own Custom screen (docs/online/arena/what-runs.md): a folder of
Invisibl * (id 177, not in BN6's Preset Folder 0) fought on the party's core
(--dev folder=177,partycore=2,partybot=1). Before the fix, arena_loadout_install
wrote the folder without setting BN6_TOOLKIT_CHIP_MARKS, so BN6's Custom screen
and battle hand anti-cheat turned every non-starter chip into blank chip 389."""

FIELD = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --dev quiet,folder=177,partycore=2,partybot=1'

MANY = {
    'lead-and-partner-hands': dict(START=FIELD, STEPS=[
        ('until', 'partycustom=chips', 3000),
        ('until', 'marks=2 apart', 1500),
        ('expect', 'partyhand~0:177'),
        ('expect', 'partyhand~1:177'),
        ('expect', 'partyhand!~389'),
    ]),
    'partner-custom-screen': dict(START=FIELD + ',partyview=1', STEPS=[
        ('until', 'partycustom=chips', 3000),
        ('until', 'marks=2 apart', 1500),
        ('expect', 'partyhand~0:177'),
        ('expect', 'partyhand~1:177'),
        ('expect', 'partyhand!~389'),
    ]),
}
