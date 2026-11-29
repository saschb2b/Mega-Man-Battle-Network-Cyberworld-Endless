---
title: Zenny
summary: Zenny is BN6's money and a run's too: battles, Mystery Data and guardians earn it, the Net Dealers and the town spend it, and the first act hands out about half of what the last does.
categories: Economy
sources: docs/game/economy/overview.md, docs/game/economy/opening-plan.md, docs/game/economy/decided.md, docs/game/economy/guard.md, docs/game/economy/where-decided.md, docs/game/progression/structure.md, src/core/economy.c, src/core/loot.c, src/layer/shop.c, src/core/jobs.c
redirects: Economy
image: shots/dealer-one-box.png
caption: The Net Dealer, a run's first place to spend
infobox:
  Earned from: Battles, Mystery Data, guardians, requests
  Spent at: Net Dealers, the town's counter, the Virus Battler
  Act 1: About 2,870 (measured)
  Act 6: About 10,460 (measured)
  Kept between runs: None
  Since: {{v|0.1.0}}
---
**Zenny** is the money of BN6 and of a [[Run|run]]. A run earns it on the way down and takes none of it into the next run. The other currency, BugFrags, pays the NaviCust vendor ([[Shops]]).

## Earning

| Source | Zenny |
| --- | --- |
| A [[Battles|battle]] | BN6's own reward row: zenny where the Busting Level's entry is not a chip |
| A green [[Mystery_Data]] | 100 to 500, more with depth |
| A blue Mystery Data | 800, and 60 more a layer |
| A [[Guardians|guardian]]'s battle | Where its reward is zenny: 600, and 300 more an act |
| A [[Jobs|request]] kept | 500, and 250 more an act, for the kinds that pay zenny |
| The [[Virus_Battler]] | The pot: the entry fee again for each win |
| A [[Liberation_Missions|Liberation Mission]] | Zenny with its par's prize |

In the early acts the Mystery Data's and the guardian's zenny are scaled down by the opening plan, below: half in act 1.

## Spending

| Where | Price |
| --- | --- |
| A Net Dealer's chips | By rarity: 500, 1000, 2000, 4000 or 8000 |
| The Net Dealer's answer chip | 400 at most in act 1, 300 more an act |
| The Net Dealer's HPMemory | 800 in act 1, 400 more an act |
| An Unlocker | 600 in act 1, 300 more an act |
| RushFood | 300 in act 1, 100 more an act |
| A WWW-ID | 1000 in act 1, 300 more an act |
| The town's Order Service ([[Home_shop]]) | Twice a dealer's price for the chip |
| A palette ([[Colours]]) | 6000 |
| The Virus Battler's entry | 500 to 3000 by act |
| A cyberbarrier in Seaside ([[Set_pieces]]) | A toll to pass |

On [[Threat|threat]] 3 every Net Dealer charges half again, and on threat 6 Mystery Data holds no zenny. A dealer's chips cost half the first cycle's price more in each later cycle of the [[Endless_Net|endless net]].

## By act

`build.py economy`, the game's own report, plays 300 runs that open every Mystery Data and win every battle, and holds each number to a band a fifth either side. Its centres for the endless net:

| Act | Zenny earned | Chips found | Good chips | Mystery Data | Chips of the best code held |
| --- | --- | --- | --- | --- | --- |
| 1 | 2,870 | 9.4 | 23% | 11.7 | 3 |
| 2 | 3,840 | 9.0 | 30% | 12.6 | 5 |
| 3 | 7,140 | 13.0 | 36% | 18.0 | 8 |
| 4 | 8,140 | 13.3 | 42% | 17.9 | 11 |
| 5 | 12,240 | 17.2 | 58% | 24.3 | 15 |
| 6 | 10,460 | 15.7 | 70% | 22.4 | 18 |
| Nest | 5,290 | 5.6 | 69% | 7.6 | 19 |

The short net follows its own curve, open by its third act: 2,720 zenny in act 1, 4,070 in act 2, 8,500 in act 3 and 4,020 at its Nest.

At act 1's dealer the answer's two copies and the HPMemory cost up to 1,600 together, more than a run holds by its second layer: one or the other, not both. Deeper the run earns more than the acts' answers and HPMemory cost.

## The opening plan

The first act is scarce on purpose, and the net opens up act by act. Five levers each start at a floor in act 1 and rise, fastest early, to their full value by the last act before the Nest (the endless net's sixth, the short net's third). No act hands out more than the full value.

| Lever | Full value | Act 1 | 2 | 3 | 4 | 5 | 6 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Green Mystery Data on a layer | Two to four, more on a large layer | 0.50 | 0.65 | 0.77 | 0.86 | 0.93 | 1 |
| A green data's chip kept (else its zenny) | Half of green data | 0.60 | 0.72 | 0.81 | 0.89 | 0.95 | 1 |
| Good chips in the plain finds | As rolled | 0.25 | 0.48 | 0.65 | 0.79 | 0.90 | 1 |
| Zenny in a find | As above | 0.50 | 0.65 | 0.77 | 0.86 | 0.93 | 1 |
| Finds leaning to the folder's codes | Half the data, every reward row | 0 | 0.31 | 0.54 | 0.72 | 0.87 | 1 |

Kept whole in every act: the farthest detour's rich data, purple data, a Server's pick, a vault's three, the Guardian Data, the gift, the dealer's answer, and BN6's own battle rewards by Busting Level. The Chip and BugFrag Traders pick a prize's code as BN6's do, three times in four one the Pack holds none of.

## History

- {{v|0.13.0}}: the opening plan: a leaner first act that opens up deeper.
- {{v|0.21.0}}: the numbers set again with the encounter groups, whose battles pay from the signature family's row.
