---
title: Home shop
summary: The home shop is AsterLand's counter in Central Town: BN6's Order Service for one chip a visit, three of MegaMan's palettes, the SubChip seller's keys for the act ahead, and the Chip Trader.
categories: Home
sources: docs/world/home/home-shop.md, docs/world/home/asterland-and-academy.md, docs/game/looks-earning.md, docs/GUIDE.md, src/layer/shop.c, src/core/looks_routes.h, docs/game/economy/subchips.md
redirects: AsterLand
image: shots/home-sort.png
caption: The Order Service's list, sorted by Attack
infobox:
  Kind: Shop, at home
  Where: AsterLand, in [[Central_Town]]
  Order Service: One chip a visit, at twice a Net Dealer's price
  Colours: Three palettes, 6000 zenny each
  SubChips: The act's keys, one heal, SneakRun and Untrap
  Since: {{v|0.11.0}}
---
The **home shop** is AsterLand's counter in Central Town, open at every visit [[Home|home]]. Its clerk runs BN6's Order Service, which sells any chip the [[Library]] holds, one order a visit; he also sells three of MegaMan's palettes. Beside him stands the SubChip seller with the keys the act ahead asks for, and across the room BN6's Chip Trader.

The net's [[Shops|dealers]] stay the gamble, since their stock is rolled. The counter is the sure thing, and priced as one.

## Order Service

![The second screen shows the chip under the cursor](shots/home-order.png)

The screen is BN6's own Order Service, with the clerk's face in its box. Its list holds every Standard and Mega chip of BN6's order list that the Library holds, so it grows from run to run with the profile.

What the run changes:

- **The code** is the [[Folder|folder]]'s, wherever the chip comes in one of its codes.
- **The price** is twice a Net Dealer's for the same chip: from 1000 zenny for a common chip, up by its rarity, to 8000 for a Mega chip. In the [[Endless_Net|endless net]] it rises with each time around, as the dealers' prices do.
- **One order a visit.** After it the clerk says so until the next visit. A chip is ordered once a run, as BN6 has it.

### Sorting the list

BN6 lists its orders by ID alone, five to a page. Here the list sorts as the folder editor's does. START goes on to the next of BN6's seven sorts, each in the direction BN6 first sorts it:

| Sort | First press |
| --- | --- |
| ID | Low first |
| ABCDE | A to Z |
| Code | A to * |
| Attack | High first |
| Element | In BN6's order |
| No. | Most first |
| MB | Light first |

SELECT turns the sort around. The cursor goes back to the top and the clerk's box names the sort. No. counts the copies of that chip in that code in the folder and the Pack. The list opens in the last sort again, at the next visit and after a quit.

## MegaMan's colours

Three of the thirteen palettes of MegaMan's [[Colours|colours]] are sold here: Central Town, Seaside and Sky, 6000 zenny each. While the profile lacks one of them, the clerk's greeting ends in a choice, an order or MegaMan's colors, and the second lists the ones not owned yet. A palette is the profile's for good, and buying one does not use up the visit's order. With all three owned, he opens his orders at once.

## SubChip seller

The man in the white coat sells from BN6's Central Town SubChip shop, restocked for the run. First come the keys the act ahead's locks want, each only where the act has a lock for it:

| Key | Before act 1 | Each act after |
| --- | --- | --- |
| Unlocker, one for each purple Mystery Data ahead | 600 zenny | 300 more |
| RushFood | 300 zenny | 100 more |
| WWW-ID | 1000 zenny | 300 more |

After the keys come the [[Healing#SubChips|healing SubChips]], SneakRun and Untrap. Pick one heal per act. Returning from an earlier layer leaves that purchase in place. When keys are in stock, the Mr.Prog in [[Lan's_HP]] says so.

## Chip Trader

AsterLand's Chip Trader is BN6's, and gives from AsterLand's own prize list, in the folder's codes as the layers' traders do. START sorts the Pack on its screen.

The Number Trader beside it reads "Out of order". Its codes are no secret, and every run would have taken BN6's prizes from it without earning them.

## Notes

- BN6's In-Stock Chips are not sold at the counter. The net's dealers are the run's stock.
- The Request BBS hangs in the same room ([[Jobs]]).
- L in AsterLand says where the orders and the SubChips are.
- On a [[Second_screen|second screen]] the shop's panel shows the card of the chip under the cursor and how many the folder and the Pack hold.

## History

- {{v|0.11.0}}: the home shop: the Order Service at twice a dealer's price, one order a visit; the SubChip seller's keys; the Chip Trader; the Number Trader out of order.
- {{v|0.13.0}}: the Order Service sorts on START and SELECT.
- {{v|0.24.0}}: the clerk sells the palettes Central Town, Seaside and Sky.

## Gallery

![START goes through the seven sorts](clips/home-sort.gif)
![A visit on a New 3DS: across the town at evening and to the counter](clips/home-visit.gif)
