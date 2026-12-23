---
title: Shops
summary: The shops on a run's layers are BN6's own, stocked by the run: the Net Dealer for zenny, the NaviCust vendor for BugFrags, the Chip Trader and the BugFrag Trader.
categories: Economy
sources: docs/GUIDE.md, docs/game/progression/structure.md, docs/game/economy/decided.md, docs/game/economy/opening-plan.md, docs/world/level-design/purple-data.md, docs/game/navicust.md, src/layer/shop.c, src/net/net_services.c, src/core/loot.c, docs/game/economy/subchips.md
redirects: Net_Dealer, Chip_Trader
hatnote: This page is about the shops on the layers. For the town's counter between acts, see [[Home_shop]].
image: shots/dealer-one-box.png
caption: The Net Dealer
infobox:
  Net Dealer: Chips, an HPMemory, keys and SubChips, for zenny
  NaviCust vendor: Programs, a rare chip and compression, for BugFrags
  Chip Trader: Three chips in, one out
  Screens: BN6's own shop and trader
  Since: {{v|0.1.0}}
---
The **shops** on a run's [[Layers|layers]] run BN6's own shop and trader screens; the run decides where they stand and what they stock.

## Net Dealer

A green Normal Navi who sells for [[Zenny|zenny]]. He stands on every act's middle layer, in the room before every guardian's arena, on an act's first layer from act 2 on, and on the run's first layer in half the runs. A risked layer taken in the middle layer's place at an act's fork has no dealer ([[Layers#The_way_on]]).

| On his list | Price |
| --- | --- |
| The act's answer: two of a chip of the element that hits the act's [[Guardians|guardian]] twice as hard, in the folder's codes | By rarity, 400 at most in act 1 and 300 more an act |
| Three more chips, rolled two layers deeper, in the folder's codes where they come in them | By rarity: 500, 1000, 2000, 4000 or 8000 |
| One HPMemory | 800 in act 1, 400 more an act |
| An Unlocker for each purple [[Mystery_Data]] the act still holds | 600 in act 1, 300 more an act |
| RushFood for the act's Rush gaps | 300 in act 1, 100 more an act |
| A WWW-ID where a skull door lies ahead | 1000 in act 1, 300 more an act |
| Heal25% if space remains after keys. One more row can hold Heal100%, SneakRun, Untrap or, from act two, Heal50%. | One [[Healing#SubChips|heal]] per shop. SneakRun costs 500, Untrap 800. |

He names the answer and why ("Word is, BlastMan can't stand Aqua chips"). Where the guardian is weak to nothing he stocks the hardest hit on his list instead and a chip for the area's viruses' weakness, and says so. He also names a key whose lock is on his layer. Where the run holds a [[Souls|Soul]], his last chip is one of its kind.

On [[Threat|threat]] 3 every price is half again. In later cycles of the [[Endless_Net|endless net]] his chips cost half the first cycle's price more each cycle.

## NaviCust vendor

![The NaviCust vendor's list, priced in BugFrags](shots/vendor-shop.png)

A pink Navi on every act's middle layer, who takes BugFrags: [[NaviCust]] programs, two of them first from those MegaMan has run with before, and one rare chip from the BugFrag Trader's pool at 10 BugFrags and up. If MegaMan has a program whose [[NaviCust#Compression_codes|compression code]] nobody has entered yet, he offers to compress it for 3 BugFrags a block.

## Chip Trader

![Three chips in, and the Chip Trader's question](shots/trader-three-in.png)

BN6's Chip Trader, three chips in and one out, on about one layer in four (one in eight on threat 7). It picks a prize's code as BN6's does, three times in four one the Pack holds none of, and its prize is new to the [[Library]] first.

## BugFrag Trader

BN6's BugFrag Trader stands on the Undernet's side layers and on four in ten of the Graveyard's.

## History

- {{v|0.1.0}}: the Net Dealer, the traders.
- {{v|0.13.0}}: the traders pick codes as BN6 does.
