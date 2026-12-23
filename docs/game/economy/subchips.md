---
type: Research
title: "SubChips for a long run"
description: "How a carried heal grows with MegaMan, why each counter sells one and two field tools to consider later."
tags: [game, economy, progression, subchips]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T15:12:00Z }
sources:
  - id: player
    resource: "Aguiargo 100's suggestion relayed by the owner on 21 December 2026"
  - id: run
    resource: "src/layer/shop.c, src/layer/shop.h, src/core/economy.c, src/layer/layer_heal.c, src/net/net_services.c, src/core/pacing.c, src/director/battle_floor.c and src/dev/economy_report.c at ad48b2aaa"
  - id: pokerogue
    resource: "https://wiki.pokerogue.net/gameplay:items"
  - id: deadcells
    resource: "https://deadcells.com/patchnotes/23"
  - id: hades
    resource: "https://justgameguides.com/game/hades/shop-items"
  - id: spire
    resource: "https://bloxodes.com/wiki/slay-the-spire-1/potions"
  - id: proposal
    resource: "Owner approval of the healing trial on 21 December 2026. Prices compared with the Endless economy model, not measured player spending."
---

# SubChips for a long run

**Owner decision, 21 December 2026.** Apply Aguiargo 100's quarter,
half and full heals with a 50 HP minimum on the smallest, one healing
purchase per counter and prices that grow with the act.[^player]
The two field tools below are ideas for a separate trial.

At 400 of 1,000 HP, do you stay on the main path or risk a
[branch without a dealer or heal](../ways-on.md)? A small heal would
put MegaMan at 650, a half at 900. Is the last 100 HP worth paying for
a full heal? Would you spend that money on the chip that answers the
guardian instead? This is the [act's choice to prepare or press on](../core-loop.md).
It belongs between battles, with no change to the folder, battle rewards
or the next run.

## What other games do

Sources read on 21 December 2026. The last two are player guides.

| Game | What the player can do | What fits Endless |
| --- | --- | --- |
| [PokéRogue](https://wiki.pokerogue.net/gameplay:items) | Super Potion gives the larger of 50 HP and a quarter of max HP. Stronger potions enter the shop in later waves. | Protect the opening heal and add the half heal once it has its own job. |
| [Dead Cells, update 23](https://deadcells.com/patchnotes/23) | Boss Cell difficulty changes which stops have fountains, a partial refill or neither. | Balance access separately from the size of a heal. Keep the gaps between safe stops. |
| [Hades](https://justgameguides.com/game/hades/shop-items) | Charon's Well offers immediate healing, recovery over three chambers and a way to secure a future Trove where possible. | Sell a reason to take a detour even at full HP. Use what the seed already placed. |
| [Slay the Spire](https://bloxodes.com/wiki/slay-the-spire-1/potions) | A Blood Potion or a Smoke Bomb takes up limited space. Escaping forfeits the fight's rewards. | Let a player give up a possible drop for safe passage. Keep keys out of that trade. |

## How much one use buys

A flat 50 loses value as soon as max HP grows. A straight 25% would
halve the opening heal. The two meet at 200 HP. Each use restores
at most the missing HP.

| Max HP | Old MiniEnrg | Straight 25% | Small with floor | Half | Full |
| ---: | ---: | ---: | ---: | ---: | --- |
| 100 | 50 | 25 | 50 | 50 | To full |
| 140 | 50 | 35 | 50 | 70 | To full |
| 200 | 50 | 50 | 50 | 100 | To full |
| 600 | 50 | 150 | 150 | 300 | To full |
| 1,000 | 50 | 250 | 250 | 500 | To full |
| 1,500 | 50 | 375 | 375 | 750 | To full |

Use **current max HP when used**, including NaviCust HP+ above the
[1,000 base HP limit](../progression/structure.md) and any loss to
[DarkChips](../meta/darkchips.md). Round fractions down. FullEnrg already
fills the bar. The [PET](../pet.md) lists **Heal25%, Heal50% and
Heal100%** in its eight-letter rows. It shows the actual gain before
use, including the minimum on Heal25%. At full HP the item stays in
the PET. At 100 max HP or below, including after a DarkChip, the
half heal stays off the shelf.
The small heal already does as much or more. Apply that check at the
counter, keeping the seed's stock independent of RAM.

## What the shops can support

Both [shops](../../rom/scripts-and-shops.md) have eight rows. In
`shop_dealer_stock`, four distinct chips, HPMemory and three different
[keys](../../world/level-design/undernet-doors.md) would fill the list.
`add_subs` used to fit MiniEnrg first in the remaining space, then draw
from FullEnrg, SneakRun and Untrap. [AsterLand](../../world/home/home-shop.md)
had the keys and all four. Neither shop sold LocEnemy.[^run]

**Changing the percentage alone breaks the price ladder.** The old
shops had unlimited stock of MiniEnrg at 100z and FullEnrg at 1,000z.
At 1,000 HP four new Minis would cover the bar for 400z, split across
injuries as needed. Stock and the number MegaMan can carry are different
limits.

### What a full heal costs late

The [opening plan](opening-plan.md) estimated 930z at the middle dealer
in act one. An 800z HPMemory and a 100z Mini leave 30z. Even a rise to
200z would rule that out. Late in a run the problem reverses.
A flat 1,000z takes less than a tenth of act five's earnings
in the [economy model](guard.md). From act two, index a full heal to that act's
base HPMemory price, even when HPMemory itself is off the shelf.[^proposal]

| Endless act | Model zenny | Full at 1,000z | Small / half / full | Full as share |
| --- | ---: | ---: | --- | ---: |
| 1 | 2,870 | 35% | 100 / unavailable / 1,000 | 35% |
| 2 | 3,840 | 26% | 300 / 600 / 1,200 | 31% |
| 3 | 7,140 | 14% | 400 / 800 / 1,600 | 22% |
| 4 | 8,140 | 12% | 500 / 1,000 / 2,000 | 25% |
| 5 | 12,240 | 8% | 600 / 1,200 / 2,400 | 20% |
| 6 | 10,460 | 10% | 700 / 1,400 / 2,800 | 27% |

The percentages use a whole act's earnings from the first cycle's
opening plan (`ECON_ZENNY` centres in `src/core/economy.c`). The
[model](measuring.md) assumes the player wins every fight and opens
every Mystery Data. Actual cash at the counter will vary.

### Rules at the counter

- **One healing purchase per counter.** Reopening a shop, saving or
  coming back from a [revisit](../../world/home/going-back.md) must not
  refresh that counter. A new layer has its own dealer. AsterLand's
  allocation renews with the next act. Keep bought items within the run
  and leave keys and tools independent. No automatic refills.
- **After act one**, price the three sizes in proportion. Four smalls
  give flexibility but take four counters. One full commits all that
  zenny up front. Hold the last regular act’s prices for each net’s Nest
  and keep act six prices in later cycles for the trial. Keep the Net
  Dealer's threat surcharge, which rounds down in hundreds. At threat
  3 the act two Heal25% costs 400z and the half 900z. Saving 100z by
  buying two small heals takes a second stop.
- **On the Net**, fit a small heal after the keys. Use the other row,
  when available, for a choice of a larger heal or a tool according to
  the seed. **At home**, offer every eligible heal and both tools. Even
  with three key rows that fits exactly. Delay Heal50% until act two
  of the run. Offer Heal100% on the Net too so town stays optional.
  The briefing only points to a dealer who has healing left. A spent
  Recovery Mr.Prog tells MegaMan his patch is gone.
- Keep the [one free patch per layer where present](../progression/before.md),
  the full patch before the arena, the Heals helper and threat rules.
  The [vow](../../world/home/jobs.md) forbids Mr.Prog's patch. A bought
  heal is still allowed. If buying full every time trivializes that vow
  or a dangerous branch, test scarcer full stock first.

## Two tools worth testing separately

**DataScan.** Before buying an Unlocker, read the contents of this layer's
already sensed [purple Mystery Data](../../world/level-design/purple-data.md),
including a chip's code. Decide whether to walk there and pay for the
Unlocker. It neither opens nor rerolls the data. Keep it if there's no
locked target. It reveals no hidden paths or unknown guardians. This is
a separate proposal. Keep Untrap in its slot. It now guarantees the
chip in [Red Data](../../world/level-design/red-data.md).

**SneakRun.** Since 23 December 2026 it has a use of its own: on [the
Undernet's layers](../field-games.md#the-undernets-lookouts) no lookout
sees MegaMan while its walk lasts, 6,000 frames, about three layers. Its
panel says so. In [Sky](../field-games.md#lights-out) no patrol hears him,
and whoever walks into him is the one surprised. The proposal below is for the other layers and stands. After the layer's [required battle](../progression/structure.md),
let it cancel the next optional random encounter on that layer. The
player gives up the potential battle reward. Spend it only on an actual skip.
Leaving disarms it. No effect on scripted fights, challenges, boards,
shared missions or guardians. This would give it a predictable purpose
in Endless. The [NaviCust investigation](../../rom/navicust.md) concerns
the program and does not establish how the current SubChip works.

## What would change the recommendation

Compare the same seeds with the old items, the healing trial alone,
then the tools. Include the short net's opening, a late Endless branch
at 1,000 and 1,500 HP, a vow, threat 2 and 3, and a third cycle where
the middle patch is uncertain. Check a full eight-row dealer, changing
HP+ after purchase, a nearly full bar, a save and continue, and what
the [Net Square carries home](../../online/square/pet.md). Protect old
items in an active run before reusing any entry.

Record what was offered, bought, used and left at death, HP actually
restored, zenny left for the guardian's answer and which branch was
taken. The [economy report](measuring.md) prices the answer and HPMemory
in its middle-dealer budget. It cannot say which heal players choose.
If the half never wins a purchase, try just small and full. If full is
automatic late, compare limiting its appearances with increasing its
price. If stored heals erase the difference between routes, try a shared
carry limit for healing alone. A free refill every layer would undercut
the very stops a risky route asks the player to give up.

[^player]: Aguiargo 100 proposed Heal 25%, Heal 50% and Heal 100%. The 50 HP floor and shop rules came from the research. The owner approved the healing change. No decision on the field tools.
[^run]: Stock order and prices come from `src/layer/shop.c` and `shop.h`. See the [player report and checks](../../research/sources.md#learned-from-players).
[^proposal]: Calculated examples only. These show how much of a successful act a full heal costs.
