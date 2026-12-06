---
type: Measurement
title: "The prototype's measures"
description: "Measures of the ROM-free Liberation prototype (`tools/liberation.py`, `tools/liberation_bn5.py`) beside BN5's nine boards: boards kept and rejected per act, shape and dark bands, par, each command's worth, the quality bar's numbers, and item panels' access against BN5's before and after the only-way guarantee."
tags: [game, liberation, bn5]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-06T13:45:00Z }
---

# The prototype's measures

`python3 tools/liberation.py --seeds 30 --runs 12` (acts side by side on
all cores, about an hour for the late acts with the command rule's
plays); `python3 tools/liberation_bn5.py` with BN5's ROM for its nine and
the par's yardstick. BN5's own boards, measured the same way, stand
beside them:

| Act | BN5 | Kept of tried | Rejected most for | Panels | Fields | Fill | Dark | Dense | Par (BN5's) | Two under / at / over par | Close calls | Ways to the first holes |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 2 | 1 | 30 of 70 | commands 24 | 111 (100) | 70% (72%) | 28% (22%) | 42% (33%) | 3.6 (3.6) | 9.9 (7) | 8 / 43 / 49% | 41% | 1.3 |
| 3 | 2-3 | 30 of 127 | commands 57, barrier 26 | 194 (175-220) | 78% (74-82%) | 27% (23-28%) | 57% (43-48%) | 3.9 (3.5-3.9) | 14.1 (9) | 14 / 34 / 52% | 43% | 2.2 |
| 4 | 4-5 | 30 of 150 | commands 74, barrier 30 | 222 (220-237) | 94% (97%) | 40% (43-46%) | 66% (51-61%) | 4.9 (5.5-6.0) | 13.3 (9-10) | 14 / 38 / 48% | 46% | 2.8 |
| 5 | 6-7 | 24 of 360 | commands 105, barrier 103, situation 94 | 232 (217-248) | 94% (94-97%) | 40% (43-48%) | 68% (59-60%) | 5.0 (4.8-5.4) | 13.0 (10-12) | 19 / 35 / 45% | 43% | 3.4 |
| 6 | 8-9 | 30 of 297 | commands 106, barrier 88 | 224 (222-223) | 94% (88-99%) | 40% (46-48%) | 66% (50-64%) | 4.9 (4.1-5.1) | 12.6 (14-16) | 11 / 44 / 45% | 45% | 2.8 |

(Fields: panels in a 2x2 block of floor. Fill: the floor's share of its
box. Dense: dark panels around a dark panel. Close calls: the planner's
decisions whose second-best choice was within 10% of its best, a measure
of real choices. Ways: distinct orders of the first two DarkHoles over
the plays. A situation: a command's situation could not be placed.)

Each command's worth on the boards kept, the phases its Navi saves over
himself without it, the same plays paired: TomahawkSwing +1.1 to +1.7,
ScrenDiv +0.5 to +1.7, LifeMelody +0.2 to +0.9, NumberCheck +0.3 to
+1.0 (and 1.1 to 2.6 items taken a play with no battle), SneakAttack +0.3
to +0.5 (100 to 240 HP struck off a play), KnightMan's StoneBody +0.2 to
+0.8, MegaMan's LongSwrd +0.15 to +0.9. What it says:

- **The boards read as BN5's.** Their shape and their dark keep to BN5's
  bands (the pictures in the pull request), and route choice opens up
  from act 3: two to three and a half ways to take the first DarkHoles.
- **Every command earns its Order Point where it is kept**, and the rule
  costs boards: it keeps between one in two and one in fifteen of those
  tried, most often for a utility command the planner had no use for. On
  every board tried (before the rule) TomahawkSwing alone pays everywhere
  (+0.6 to +1.2); ScrenDiv pays early; SneakAttack, NumberCheck and
  LifeMelody pay where their situation is, little elsewhere. The
  situations are what make them, as BN5's hand-made missions do.
- **The par sits above BN5's in acts 2-5 and below in act 6.** It is the
  planner's median times BN5's own ratio at that stage, so it follows
  the generated boards, which are a little larger early and lack BN5's
  late maze of barriers (59 on mission 9 against about 5 here).
- **Left to tune:** the late acts' rejections (a barrier wall that cuts
  a field of two-wide ways, a cache's clean panel), the late maze of
  barriers, and the cost of the command rule in the engine, where its
  plays run as the layer is made (a precomputed check, or the rule's
  plays on a worker, if it is too slow on the 3DS).

## The quality bar's measures, the prototype

The same staircase, barriers, traps and measures in the prototype, its
teams BN5's (`python3 tools/liberation.py --seeds 20 --runs 8`, an act a
core; the route's player's plays a quarter of the par's):

| Act | Kept of tried | Rejected most for | Dead decisions on the way | Sensible moves a decision | Par (middle half) | The route | Traps |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 2 | 20 of 160 | dead 81, commands 22, situations 36 | 46% | 1.6 | 8.7 (2.3 wide) | none | none |
| 3 | 2 of 240 | dead 106, barrier 94, route 19 | 51% | 1.6 | 11.5 (3.3) | +2.5 | none |
| 4 | 13 of 240 | barrier 147, route 35, commands 22 | 50% | 1.8 | 12.1 (2.7) | +2.4 | none |
| 5 | 2 of 240 | barrier 162, situations 26, holes 16 | 49% | 2.0 | 14.0 (2.1) | +3.7 | 4 |
| 6 | 5 of 240 | barrier 137, route 31, commands 21 | 50% | 1.8 | 13.0 (2.4) | +2.5 | 4 |

A team decides about as often a decision as MegaMan alone (one in two
dead), and its phases hold more decisions, one a Navi. The prototype's
floors, BN5's trees of platforms, seldom cut off a sealed region by a wall
of its own (three to thirty panels with nothing in them): from act 3 most
of its tries fail there, where the engine's layers, looped, keep 38 to 40
of 40. Its numbers stand for the rules' direction; the engine's for the
boards a run meets.

## Item panels' access

A player's report (issue #1023, 1 December 2026): an item panel reached
from one side alone, "which opens potential roadblocks". Each item panel
measured (`item_access` in `tools/liberation.py`; the engine's the same
in `tests/test_core.c`, `lib_item_tally`): its **sides**, the floor beside
it a Navi may come to stand on (every panel but the Darkloid's: a DarkHole,
a ring or a barrier opens in time); those **clean at the start**; whether
it is **the only way on**, the floor without it parting the start from a
DarkHole, the Darkloid, a key, another item or a BonusPanel (and from a
DarkHole or the Darkloid themselves), and what it **walls off** then; and
the **liberations** to take it, the dark panels freed on the cheapest way,
it among them (its phases for MegaMan alone).
`python3 tools/liberation_bn5.py --items` (BN5's ROM),
`python3 tools/liberation.py --items --seeds 300` (the prototype, its
teams BN5's) and `build/host/test_core --liberation-items 300` (the
engine's boards on its dark layers, MegaMan alone):

| Whose | Act | Boards | Items a board | Sides 1 / 2 / 3 / 4 | Clean sides at the start | The only way on | ... to a DarkHole or the Darkloid | Boards with one | It walls off | Liberations to take one |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| BN5 | missions 1-9 | 9 | 14.4 | 3 / 25 / 21 / 52% | 0.43 | 3.8% | 1.5% | 22% (missions 1, 8) | 26 panels | 10.4 |
| BN5 | mission 1 | 1 | 7 | 0 / 71 / 29 / 0% | 0.86 | 29% | 29% | its one | 55 | 6.9 |
| BN5 | missions 2-9 | 8 | 15.4 | 3 / 22 / 20 / 54% | 0.41 | 2.4% | 0 | 12% (mission 8) | 6 | 10.6 |
| Prototype, before | 2 | 219 | 8.2 | 0 / 88 / 8 / 3% | 0.45 | 32% | 13% | 87% | 21 | 7.2 |
| | 3 | 167 | 13.1 | 3 / 77 / 12 / 8% | 0.38 | 23% | 8.8% | 90% | 33 | 12.1 |
| | 4 | 103 | 18.4 | 3 / 46 / 41 / 9% | 0.30 | 9.7% | 2.3% | 76% | 28 | 12.0 |
| | 5 | 37 | 22.5 | 3 / 40 / 44 / 12% | 0.38 | 9.9% | 2.3% | 95% | 38 | 11.2 |
| | 6 | 70 | 23.5 | 3 / 40 / 47 / 10% | 0.40 | 7.9% | 1.8% | 80% | 27 | 10.4 |
| Prototype, after | 2 | 213 | 8.2 | 0 / 74 / 24 / 2% | 0.41 | 0 | 0 | 0 | - | 7.2 |
| | 3 | 161 | 13.0 | 3 / 74 / 15 / 8% | 0.36 | 0 | 0 | 0 | - | 11.7 |
| | 4 | 101 | 18.3 | 3 / 39 / 47 / 10% | 0.30 | 0 | 0 | 0 | - | 12.0 |
| | 5 | 35 | 22.4 | 4 / 31 / 55 / 10% | 0.36 | 0 | 0 | 0 | - | 11.1 |
| | 6 | 59 | 23.3 | 3 / 33 / 53 / 10% | 0.42 | 0 | 0 | 0 | - | 10.8 |
| Engine, before | 2 | 297 | 6.0 | 0 / 29 / 55 / 15% | 0.46 | 3.1% | 3.0% | 18% | 13 | 4.0 |
| | 3 | 265 | 10.0 | 1 / 50 / 45 / 4% | 0.33 | 5.0% | 4.8% | 38% | 14 | 4.1 |
| | 4 | 298 | 12.0 | 5 / 21 / 34 / 40% | 0.53 | 3.5% | 2.8% | 33% | 9 | 3.2 |
| | 5 | 203 | 14.0 | 1 / 40 / 46 / 13% | 0.41 | 6.3% | 5.5% | 53% | 20 | 4.2 |
| | 6 | 155 | 15.0 | 2 / 46 / 42 / 11% | 0.39 | 4.7% | 3.8% | 50% | 17 | 5.4 |
| Engine, after | 2 | 298 | 6.0 | 1 / 27 / 57 / 16% | 0.46 | 0 | 0 | 0 | - | 3.9 |
| | 3 | 269 | 10.0 | 1 / 46 / 49 / 4% | 0.33 | 0 | 0 | 0 | - | 4.2 |
| | 4 | 297 | 12.0 | 5 / 20 / 33 / 42% | 0.50 | 0 | 0 | 0 | - | 3.1 |
| | 5 | 202 | 14.0 | 1 / 36 / 49 / 13% | 0.42 | 0 | 0 | 0 | - | 4.2 |
| | 6 | 172 | 15.0 | 2 / 42 / 46 / 10% | 0.40 | 0 | 0 | 0 | - | 5.6 |

(Boards: those kept of 300 seeds an act, the prototype's of its harder
floors fewer. The engine's 300 layers an act are the tests' dark layers,
`layer_generate` at the act's depth.)

What our boards did that BN5's do not: **from act 3 on, a third to a
half of the engine's boards put an item panel on the only way to a DarkHole
or the Darkloid, which BN5 does on its first mission alone (two item
panels on its first walkway); its later eight never, mission 8's three
only-way panels lying on spurs with an item past them.** The generator
took the dark's fewest-sided panels first, and on our floors some of
those are a walkway's or a doorway's, where the walk has no way round: the
player must liberate the item panel, or the spur's end with it, to go on,
and its side is the one the walkway gives. A walled-in item panel (one
side) was never the difference: BN5 has 3%, ours 0% to 5%, and the dark
panels liberated to take one stay as they were. The prototype's floors,
BN5's trees of platforms joined by one-wide walkways, show the same at
three to ten times the rate.

The fix is a guarantee, not a rule (The generator, Guarantees): no item,
key, chip, zenny or command's cache on a cut panel of the floor. An item
panel stays where BN5 tucks its own, in the dark's corners and folds, a
detour the player chooses; it is never a toll on the way on.
