"""December (docs/game/seasons/december.md): a run begun in December takes
the season and keeps it; at its first calm moment at home Dad's gift, the
Holiday colors, is granted and said once; out of Lan's house BN6's own
snow falls on Central Town; with the Seasonal extra off, or in a run of
no season, none of it."""

FREE = ('until', 'held=none', 600)
# (down the room's stairs, across the house and out of its front door: home_town.py's)
OUT = [
    ('do', 'place -62 80 3; wait 10; hold DOWN 24'),
    ('until', "place=Lan's House", 600), FREE,
    ('expect', 'weather=none'),
    ('do', 'place -78 55 1; wait 10; hold DOWN 30'),
    ('until', 'place=Central Town', 600), FREE,
]
HOLIDAY = 1 << 12

MANY = {
    'december': dict(
        GUARDS="A December run: its season kept, the Holiday colors granted and said once at home, BN6's snow outside and not in Lan's house.",
        START='room --dev season=1',
        STEPS=[
            FREE,
            ('expect', 'season=December'),
            ('expect', f'looksowned={HOLIDAY | 1}'),
            ('expect', f'lookstold={HOLIDAY}'),
        ] + OUT + [
            ('expect', 'weather=snow'),
            ('do', 'wait 120'),
            ('expect', 'talk=none'),
            ('expect', f'looksowned={HOLIDAY | 1}'),
        ]),
    'december-off': dict(
        GUARDS="December with the Seasonal extra off (--setup's 64): no season, no gift, no snow.",
        START='room --dev season=1 --setup short,0,0,0,0,64',
        STEPS=[FREE, ('expect', 'season=none'), ('expect', 'looksowned=1')] + OUT + [('expect', 'weather=none')],
    ),
    'no-season': dict(
        GUARDS="A headless run in any month takes no season unless --dev gives it one.",
        START='room',
        STEPS=[FREE, ('expect', 'season=none'), ('expect', 'looksowned=1')] + OUT + [('expect', 'weather=none')],
    ),
}
