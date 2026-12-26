"""Issue #733: a form of the Glitch layer's copy taken off takes its own
objects with it. DiveMan's torpedo launcher, bound to him from the
battle's first frame, fired on under JudgeMan; EraseMan's ghosts went on
flying after he had gone, their caller an object of another kind. Now
each ends as its Navi glitches out, and nothing of his is left at work
under the next form (docs/game/glitch-layer.md, A form's leftovers; the
swap step of docs/devtools/battle-on-demand.md). Nor on the panels: a
player died to something they could not see while TenguMan stood there,
the strikes of BlastMan's flamethrower left behind as he was deleted in
the middle of it, 50 HP every two seconds until the battle's end."""

DIVEMAN = [
    ('do', 'wait 300; swap 149:200 155:3000'),        # DiveMan V1, then JudgeMan V1
    ('until', 'swapform=1', 3000),
    ('expect', 'leftovers=0'),
    ('until', 'swapform=2', 12000),                   # DiveMan deleted, JudgeMan on his panel
    ('expect', 'leftovers=0'),                        # his torpedo launcher ended with him
    ('do', 'wait 300'),
    ('expect', 'swapform=2'),
    ('expect', 'leftovers=0'),                        # and nothing of his at work since
]

# (EraseMan's beam deletes MegaMan whatever his HP: held, and MegaMan's own buster on him, no autopilot)
ERASEMAN = [
    ('do', 'swap 113:20 155:3000'),                   # EraseMan V1, then JudgeMan V1
    ('until', 'phase=custom', 1500),
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('expect', 'swapform=1'),
    ('do', 'status paralysis 3000'),
    ('repeat', 'press B; wait 30', 'swapform=2', 40),
    ('expect', 'leftovers=0'),                        # his ghosts' caller ended with him
    ('do', 'wait 300'),
    ('expect', 'swapform=2'),
    ('expect', 'leftovers=0'),
]

# (the order it was reported in, and the moment: no shot until his flame stands on MegaMan's row, then BlastMan down before it is over)
BLASTMAN = [
    ('do', 'swap 102:20 144:1 12C:3000'),             # HeatMan EX, BlastMan EX, TenguMan EX
    ('until', 'phase=custom', 1500),
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('repeat', 'press B; wait 30', 'swapform=2', 40),
    ('repeat', 'wait 2', 'formstrikes>=2', 1500),     # his flamethrower's strikes on the panels ahead of him
    ('repeat', 'press B; wait 2', 'swapform=3', 20),  # shot down in it (it lasts some 200 frames, these are 160)
    ('expect', 'strays=0'),                           # they are gone with him
    ('do', 'wait 300'),
    ('expect', 'swapform=3'),
    ('expect', 'strays=0'),
]

MANY = {
    # (the autopilot fights; god keeps MegaMan up, DiveMan's share small)
    'diveman': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 15 --net-biome 0 --dev god,quiet', STEPS=DIVEMAN,
                    GUARDS="DiveMan's torpedo launcher ended with him (issue #733)"),
    'eraseman': dict(START='layer --seed 15 --net-biome 0 --dev god,quiet', STEPS=ERASEMAN,
                     GUARDS="EraseMan's ghosts called no more once he is gone"),
    # (HeatMan EX strikes harder than the 100 HP a layer starts him on)
    'blastman': dict(START='layer --seed 15 --net-biome 0 --dev quiet,hp=9999', STEPS=BLASTMAN,
                     GUARDS="BlastMan's flamethrower strikes nobody once he is gone: no damage from nothing under the next form"),
}
