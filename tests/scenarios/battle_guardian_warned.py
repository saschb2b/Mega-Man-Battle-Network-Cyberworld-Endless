"""MegaMan's word on the way into a guardian's arena, said with nothing
left to name. A player who had shopped at the Net Dealer and stood at full
HP walked into CircusMan with no word at all (issue #1123): the last stop
named the dealer and the heal not yet used and, with neither, said
nothing, not even whose arena it was. Here the dealer is visited and HP is
full; MegaMan still says the arena is just ahead, before the guardian's
card."""

# (quiet: no random battle on the way to his arena; a fresh run's HP full)
START = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet'

STEPS = [
    ('do', 'wait 300'),
    ('do', 'flags 0x144F 0x144F 1'),          # the Net Dealer visited (LAYER_DEALER_TOLD_FLAG)
    ('expect', 'hp=100/100'),                 # nothing to heal
    ('expect', 'laststop=untold'),
    # (a look every 8 frames: the autopilot pages a box in about 40)
    ('repeat', 'wait 8', 'talk=director|card=title', 400),
    ('expect', 'talk=director'),              # said: before the fix, his card came first
    ('expect', 'laststop=told'),              # ... and it is the last stop's
    ('expect', 'guardian~waiting'),
    ('until', 'card=title', 3000),
]
