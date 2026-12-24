---
title: Chips
summary: Where a run's Battle Chips come from, how their rarity and codes are rolled act by act, and which of Battle Network 5's and 4's chips play in BN6's battles.
categories: Chips
sources: docs/GUIDE.md, docs/game/economy/overview.md, docs/game/economy/decided.md, docs/game/economy/measuring.md, docs/multirom/chip-registry.md, docs/multirom/bn4-chips.md, docs/multirom/status.md, src/core/loot.c, src/core/chip_pool.c, src/core/economy.c, src/core/xchips_registry.c, src/core/xchips_registry_bn4.c
redirects: Battle_Chips, Chip
hatnote: For the folder a run starts with, see [[Starting_folders]]; for the list of chips a profile has held, see [[Library]].
image: shots/library-bn5.png
caption: The Library's page for Battle Network 5's chips
infobox:
  Kind: Class page
  Games: Battle Network 6, and with their ROMs Battle Network 5 and 4
  BN6: Every standard, Mega and Giga chip of its chip data
  BN5's own: 153 that play
  BN4's own: 77 that play in a run
  Carried over: None; the [[Library]] remembers what was held
---
**Chips** are Battle Network's Battle Chips, and a [[Run|run]] hands them out in place of the story: every one MegaMan holds was found, won or bought since the run began. They play as they do in BN6, so this page says only where they come from, how the run rolls their rarity and codes, and what [[Battle_Network_5|Battle Network 5]]'s and [[Battle_Network_4|Battle Network 4]]'s ROMs add.

A chip's own data (its damage, its element, its codes) is the original game's. Look it up on [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/); nothing here copies it.

## Obtaining

A run starts with one of the [[Starting_folders|starting folders]] and nothing in the Pack. From there:

| Source | What it gives |
| --- | --- |
| A random [[Battles|battle]] | BN6's own reward for the Busting Level, from the row of one of the viruses fought. A battle built around an act's virus family pays from that family's row ([[Viruses#Rewards]]) |
| Green [[Mystery_Data]] | A chip, zenny or BugFrags |
| Blue Mystery Data | A chip a step rarer, or zenny; deeper down it may hold ScrtData |
| A battle's own Mystery Data | One battle in forty or so sets a green one on the enemies' side. Still whole at the end, it gives a find a tier above a blue one's |
| Net Dealer ([[Shops]]) | Chips for zenny, and two of a chip that answers the act's [[Guardians|guardian]] |
| NaviCust vendor | One rare chip beside its programs, for BugFrags |
| Chip Trader, BugFrag Trader | BN6's trades. A prize is new to the Library first |
| Server | An optional harder battle that pays a pick of three better chips or a [[NaviCust]] program, named before the fight |
| Collector's vault | Three rare chips, one to take, behind a lock the Library's count opens |
| The first layer's gift | A ★3 chip, if that is the one of the three gifts picked |
| Guardian Data | The guardian's own Navi chip ([[Guardians#Guardian_Data]]) |
| [[Home_shop|The Order Service]] at home | Any chip the Library holds, in the folder's codes, one order a visit |
| [[Trade_Central]] | One spare chip for another player's, online |

Chips do not carry over. What a run leaves is the [[Library]]: every chip held joins it, and it decides what the Order Service and the vaults offer later.

## Rarity

Every find rolls a tier first and then a chip of that tier from the whole library. The five tiers follow BN6's stars and classes:

| Tier | Chips |
| --- | --- |
| 0 | Standard, ★1 |
| 1 | Standard, ★2 |
| 2 | Standard, ★3 |
| 3 | Standard, ★4 and ★5; Mega chips up to ★4 |
| 4 | ★5 Mega chips and Giga chips |

The weights move with the layer, not the area. A green Mystery Data's chip, in the [[Endless_Net|endless net]]'s first cycle, comes out like this (the share of each tier, an act's three layers together):

| Act | Tier 0 | Tier 1 | Tier 2 | Tier 3 | Tier 4 |
| --- | --- | --- | --- | --- | --- |
| 1 | 64% | 34% | 2% | none | none |
| 2 | 56% | 35% | 8% | none | none |
| 3 | 45% | 35% | 15% | 5% | none |
| 4 | 34% | 34% | 23% | 9% | none |
| 5 | 23% | 32% | 31% | 13% | under 1% |
| 6 | 12% | 31% | 39% | 16% | 2% |
| The Nest | 8% | 30% | 42% | 18% | 3% |

The short net opens faster: its third act already rolls 21% tier 2 and 7% tier 3. A blue Mystery Data rolls a step richer than a green one. The prizes (a Server's three, a vault's, purple Mystery Data, the rich data of the deeper layers) keep their full odds from the first act, because they are earned rather than found.

The first act is scarce on purpose. Since {{v|0.13.0}} a run's finds follow what the project calls the opening plan: on act 1 a layer lays half as many green Mystery Data, a green one keeps its chip 60% of the time (zenny otherwise), the good chips (tier 2 and up) weigh a quarter of what they do later, and a find holds half the zenny. Each of these opens act by act to its full value at the net's last act. BN6's own battle rewards are untouched, so busting well pays a larger share of the early chips.

## Codes

A chip found in Mystery Data comes in one of its own codes, picked at random. Deeper in a run, up to half of the finds are then moved to one of the codes the folder holds most, where the chip comes in one: the code leans, never the chip. The lean is off in act 1 and grows with the net (about a third of its full strength in the endless net's act 2, full by act 6), so a first act's finds come in whatever code they rolled.

- A chip from a battle comes in the code the Busting Level earns, as in BN6.
- A Chip Trader's or BugFrag Trader's prize takes its code as BN6's traders do: three times in four one the Pack holds none of.
- The dealer's two answer chips and the Order Service's chips come in the folder's codes.
- A guardian's Navi chip comes in `*` where BN6 has it in one and the folder does not use its letter.
- With the helper **All \***, every chip of the run is in `*` ([[Unlocks]]).

A run that holds a [[Souls|Soul]] leans a quarter of its finds, and a dealer's fourth chip, to the kind of chip that Soul unites with.

## Other games' chips

With another game's ROM beside BN6's, that game's chips come into the run where its net does: on a layer one of its [[Areas|areas]] dresses, half the chips the finds and the stock hold are that game's, of the same tiers, and in the Undernet's and the Graveyard's acts half come from every older game read. Its viruses pay from their own game's reward rows wherever they are fought.

A chip that both games have by name is one chip, BN6's. The rest have an id of their own in BN6's chip tables, and their names, pictures and code are read from the player's ROM. One whose code has not been moved into BN6's engine yet sits out: it never enters a find or a shop, and where a virus's reward row names it, the battle pays 200 zenny in its place.

| Game | Chips BN6 has by name | Its own that play | Its own that sit out |
| --- | --- | --- | --- |
| Battle Network 5 (Double Team DS) | 121 | 153 (95 standard, 57 Mega, 1 Giga) | none |
| Battle Network 4 (either US edition) | one chip a name: BN6's, or BN5's own | 77 in a run: 73 standard, 4 Mega | 89: 29 standard, 55 Mega, 5 Giga |

Most of BN4's that sit out are its Navi chips (GutsMan's and his SP play). Its dark chips come from its flames and from Navis beaten with dark power, and so do BlakWing and BN5's DS chips: see [[DarkChips]]. Each game's [[Program_Advances]] are counted there.

The Library lists each game's chips on a page of its own, in that game's numbers.

## History

- {{v|0.12.0}}: Battle Network 5's own chips play in BN6's battles.
- {{v|0.13.0}}: the opening plan: a scarcer first act, no lean to the folder's codes there, traders' codes as BN6's.
- {{v|0.21.0}}: Battle Network 4's chips, and a battle built around an act's virus pays from that virus's row.

## Gallery

![A Net Dealer's shelf on a layer](shots/bn4-shop.png)
![A won Server's pick: three chips and a program](shots/server-data.png)
![Meteors, one of Battle Network 4's chips, in a BN6 battle](shots/bn4-chip-meteors.png)
![A Navi chip of Battle Network 5's](shots/bn5-chip-shademan.png)
![The Library's page for Battle Network 4](shots/library-bn4.png)
