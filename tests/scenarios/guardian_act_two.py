"""Act 2's guardians are BN6's six that its band fits: SlashMan, TenguMan
and JudgeMan, whose V1s have 800 HP, stand beside HeatMan, SpoutMan and
CircusMan at the band's top, 700 (pacing_guardian_hp,
docs/game/progression/structure.md, Choosing guardians)."""

# (seed 1's act 2 is JudgeMan's; the autopilot walks into him)
START = 'CYBERWORLD_AUTOPILOT=1 layer --seed 1 --run-depth 6 --dev god,quiet'

STEPS = [
    ('until', 'guardian~fighting', 20000),
    ('expect', 'guardian~JudgeMan'),
    ('expect', 'guardianhp=700'),
    ('until', 'enemyhp>0', 1500),
    ('expect', 'enemyhp=700'),
]
