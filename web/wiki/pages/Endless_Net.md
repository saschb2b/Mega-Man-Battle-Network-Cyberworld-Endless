---
title: Endless Net
summary: The Endless Net is the net under the town that every run goes down: as the short net of ten layers, and, once that is won, as the endless net of nineteen layers a cycle that repeats harder.
categories: Gameplay
sources: docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/GUIDE.md, docs/game/progression/structure.md, docs/game/meta/decisions.md, docs/world/home/going-back.md, src/core/run.h, src/core/pacing.c, src/core/loot.c
redirects: Short_net
image: shots/nest.png
caption: The card of the Cybeast Nest, the bottom of each Net
infobox:
  The short net: Layers 1 to 10, about an hour
  The endless net: 19 layers a cycle, without end
  Opens: The endless net, by winning a short one
  Bottom: The [[Nest|Cybeast Nest]]
  Later cycles: A quarter harder each
  Since: {{v|0.2.0}}
---
The **Endless Net** is the stretch of net that has opened under the town, and the place every [[Run|run]] goes down. The game plays it in two lengths: the short net, three [[Acts|acts]] and the Cybeast Nest, and the endless net, six acts and the Nest, then around again.

## Premise

Its paths change every time someone jacks in, it only goes down, and everything in it is copied from the real net, the [[Guardians|guardians]] too, built from every battle MegaMan has fought. Something at the bottom keeps copying. The [[Story|story]]'s opening tells how that began. On the way down Lan and MegaMan talk it over, and L asks MegaMan where they are.

## The short net

A new game is the short net: layers 1 to 9 are three acts, and layer 10 is the [[Nest|Cybeast Nest]], paced as a fourth act. Its guardian is one of the Nest's own, never at SP, and his fall wins the run. On [[Threat|threat]] 10 a second guardian waits on a layer below it.

Once the Secret Area has been cleared in any run, the second act's end also offers a dark way: act 3 in the Undernet, with one of its own Navis, harder battles and richer data.

## The endless net

![The setup after a first win: the endless net is open](shots/setup-first-win-endless.png)

Winning a short net opens the endless net, chosen in the run's setup. Its first three acts are the short net's.

| Act | Layers | Where |
| --- | --- | --- |
| 1 to 4 | 1 to 12 | Four of the surface's [[Areas|areas]]: Central, Seaside, Sky and Green Area, the story's comps, the home computers and the homepages. The order is random, but the gentler areas come first and the hardest last |
| 5 | 13 to 15 | The Undernet |
| 6 | 16 to 18 | The Graveyard |
| Nest | 19 | The Underground, the Cybeast's den |

No copied guardian waits on layer 19 but Gregar itself, in BN6's own final battle: 2500 HP on the first Net, and Gregar SP at 4000 on every Net after it. A CROSS run earns [[Beast_Out|BeastOut]] for the rest of the run. A Soul run earns SoulT+1.

## Cycles

After the Nest the net starts again at act 1, and the layer numbers go on: layer 20 is the second cycle's first. Each cycle changes the following.

| What | Each later cycle |
| --- | --- |
| A battle's HP band and its cap on one hit ([[Battles]]) | A quarter higher |
| Virus versions | One higher, SP at most |
| Guardians | At SP |
| Rare viruses | In 2% more battles |
| The middle layer's Recovery Mr.Prog ([[Healing]]) | No longer certain from the third cycle |
| A Net Dealer's chips ([[Shops]]) | Half the first cycle's price dearer each cycle |
| The Net Dealer's HPMemory and keys | Priced as if the acts counted on |

## Going back

At home after an act, the pink pad's ROUTE screen in [[Lan's_HP]] has a second page that leads back to the areas already won: one layer of an old area to stock up in, each once a visit. Every such trip moves the Net's clock a notch, and each guardian after it has a tenth more HP for every notch.

## History

- {{v|0.2.0}}: the short net, and the endless net a win opens.
- {{v|0.11.0}}: going back, priced by the Net's clock; the Cybeast at the bottom of the endless net gives BeastOut.
- {{v|0.25.0}}: the pink pad’s ROUTE screen lists the ways back. Gregar now rewards the form chosen at setup.
- {{v|0.26.0}}: a crowned route can lead to a legend in acts 5 and 6.

## Gallery

![The Undernet, act 5](shots/undernet.png)
![The Graveyard, act 6](shots/graveyard.png)
![After the Cybeast's fall](shots/cybeast-den.png)
