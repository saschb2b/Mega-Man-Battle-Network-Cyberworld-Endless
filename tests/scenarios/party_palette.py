"""Each partner keeps his own look on a party's field while the lead wears a
form (docs/online/shared-dive.md, Looks on the field): two and four MegaMen
in a custom look against layer 3's guardian on the party's core (--dev
partycore=N,partybot=2: partners on their own NaviStats and screens, the lead
on the pad), the lead entering SlashCross at the first Custom screen. Before
the fix, party_looks.c read the lead's NaviStats for every seat, so the lead's
Cross dropped every partner's look back to BN6's default blue."""

FIELD = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --setup endless,0,0,0,3 --dev quiet,look=2.2,2.9,2.12,partybot=2,partycore='
SLASH = 'press UP; wait 10; press A; wait 20; press A; wait 20; press START; wait 10; press A'

MANY = {
    'two-lead-cross': dict(START=FIELD + '2', STEPS=[
        ('until', 'partycustom=chips', 3000),
        ('expect', 'partylooks~0:drawn'),
        ('expect', 'partylooks~1:drawn'),
        ('do', SLASH),
        ('until', 'marks=2 apart', 1500),
        ('expect', 'partylooks~1:drawn'),
    ]),
    'four-lead-cross': dict(START=FIELD + '4', STEPS=[
        ('until', 'partycustom=chips', 3000),
        ('expect', 'partylooks~0:drawn'),
        ('expect', 'partylooks~1:drawn'),
        ('expect', 'partylooks~2:drawn'),
        ('expect', 'partylooks~3:drawn'),
        ('do', SLASH),
        ('until', 'marks=4 apart', 1500),
        ('expect', 'partylooks~1:drawn'),
        ('expect', 'partylooks~2:drawn'),
        ('expect', 'partylooks~3:drawn'),
    ]),
}
