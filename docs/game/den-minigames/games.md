---
type: Design
title: "Gem Dig and Pond Rally"
description: "How Mettaur's six swings and Gunner's timed shots work, how they look and what to verify in play."
tags: [game, design, viruses, minigames]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-15T13:40:58Z }
sources:
  - id: direction
    resource: "Owner discussion, 15 December 2026"
    title: "Individual games, contextual controls and care for completing a round"
  - id: game
    resource: "src/director/den_game.h, src/director/den_game.c, src/director/den_game_draw.c, src/director/den_pond.c"
    title: "Game clocks, inputs, scoring, results and pond keepsakes"
  - id: play
    resource: "tests/scenarios/virus_partner.py"
    title: "The pond, gem-dig, early-exit and pond-rally scenarios"
---

# Gem Dig and Pond Rally

These are the first two applications of the [minigame design guide](design.md).
The timings and scores below belong to these games. They are tuning
choices for this version. All times use 60 updates per second.

| | Gem Dig | Pond Rally |
| --- | --- | --- |
| Host | Mettaur | Gunner |
| What to watch | Pick and rock | Current, crystal and barrel |
| Decision | When to commit the tap | Which lane to reach and when to fire |
| Pressure | Six chances with a changing rest between swings | Several targets moving at once against the clock |
| Record | Metres dug | Points earned |
| A good replay | Hit the buried deposit, then try for 40 m | Keep a streak through the quick final waves |

## Gem Dig

A bright clearing gives a close side view of the pick. A cut through
the soil shows the depth and the buried crystal. The edges fill with
rock and daylight fades as the ground gets harder. At the strike, the
key lifts under the rock, dust kicks up and a good hit advances the
depth marker. Consecutive precise hits send a wave through the ground.

Watch as many practice swings as needed. The first tap commits the
first of six swings. [Mettaur's pick](../../rom/virus-families.md) has
63 ticks of motion. The windup starts four ticks before the cycle
begins. Contact falls on tick 32. Holding the key never repeats a tap.

| Distance from contact | Metres dug |
| --- | --- |
| 0–2 ticks | 5, then 7 on consecutive precise hits |
| 3–5 ticks | 3 |
| 6–9 ticks | 1 |
| Further away or skipped | 0 |

The base period is 64 ticks. Pause for 12 more at 8 m and 22 more
at 16 m in place of the earlier pause. The pick itself keeps its
timing. Reaching 24 m uncovers the rare crystal. Its keepsake shines
at the pond. Six perfect swings reach 40 m.

[Crackity Hack](https://wikirby.com/wiki/Crackity_Hack) shows how
timing can translate into a physical distance. Here the ground changes
after each hit, giving the player the next beat to judge.

## Pond Rally

Gunner stands on the near bank of a moonlit pond. Reflections, ripples
and highlights mark three currents. Up and Down move between them.
Only possible directions appear [beside Gunner](../../engine/ui.md#keys-in-play).
The first crystal waits halfway across. When Gunner is lined up, the
fire key appears at the muzzle. Aiming alone can never score.

The first shot starts 18 seconds of play. Gunner uses its aim, burst
and recovery poses. The burst locks that lane, the other crystals
keep moving, and the score changes on impact. Movement and fire are
unavailable during the shot. A shot already in flight at time up can
still score. The result waits for recovery.

Waves arrive every 69, 53 and 37 ticks over the three six-second
stages, as space permits. A linked pair takes one shot. One crystal
earns 10 points and a pair earns 20. After three hits in succession,
the next hit pays double. After six, it pays triple. Letting a crystal
reach the bank breaks the streak. Replay changes the lane order.

[Kirby on the Draw](https://wikirby.com/wiki/Kirby_on_the_Draw)
combines aiming, a time limit and targets of different values. Here
the space between shots makes the player choose between a nearby
crystal about to escape and a pair in another lane.

## Evidence to keep

Run `python3 build.py scenarios virus-partner` with the player's ROM.
Check the first contact and the change of rhythm in `pond`, a zero
score in `gem-dig`, and the difference between leaving and finishing
in `early-exit`. In `pond-rally` watch the timer before firing, the
shot before impact, a pair, a broken streak and the record on replay.
Both games write their [personal bests](../../engine/saves.md) with
the host's care and keepsake at completion.
