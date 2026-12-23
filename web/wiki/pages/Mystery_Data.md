---
title: Mystery Data
summary: Mystery Data on a run's layers comes in BN6's three colours: green at dead ends, blue at the ends of detours, and now and then a locked purple one; what each holds is rolled by depth.
categories: Gameplay, Economy
sources: docs/GUIDE.md, docs/game/pet.md, docs/game/economy/overview.md, docs/game/economy/opening-plan.md, docs/world/level-design/purple-data.md, docs/world/level-design/set-pieces.md, src/core/loot.c, src/net/net_gen.c, src/core/economy.c
image: shots/reward.png
caption: A Mystery Data's find, in BN6's own box
infobox:
  Green: Chips, zenny, BugFrags
  Blue: Better chips, zenny, an HPMemory, the layer's key items
  Purple: A chip of the rarest tiers, behind an Unlocker
  A layer: About four to eight
  Since: {{v|0.1.0}}
---
**Mystery Data** lies on every [[Layers|layer]] of a run as it does in BN6's net, in BN6's colours. Where it lies and what it holds are made from the run's seed with the layer; what it gives opens up [[Acts|act]] by act ([[Zenny#The_opening_plan]]).

The first find on a new layer also adds a recording to the [[Jukebox]] if any songs remain to collect. It stays with the profile even if the run ends there.

## Colours

| Colour | Where | What it holds |
| --- | --- | --- |
| Green | At dead ends and in rooms: two to four a layer, more on a large one; half as many in act 1 | A chip (half of them), zenny (a third) or 3 to 8 BugFrags. In the early acts a share of the chips is zenny instead: four in ten in act 1 |
| Blue | At the ends of detours: two a layer, three from layer 7, one more in the Undernet | A chip a tier above a green one's (six in ten) or zenny, 800 and 60 more a layer |
| Blue, rich | The farthest detour's, and three in ten of the other blue ones (fewer in the early acts) | A chip three tiers up. From act 2, 15% of them hold an HPMemory |
| Purple | At the landmark's foot, on six in ten of an act's middle layers and three in ten of its guardians'; never on an act's first | A chip of the rarest tiers, a Mega now and then, never one the layer's dealer lists |

A green data's zenny is 100 to 500, more with depth, and half of that in act 1.

## Key items

Blue data also holds what a run looks for:

- the layer's RegUp, on each layer before a guardian's;
- the run's Spin for the [[NaviCust]], one a run, a colour the profile lacks, deeper in;
- a NaviCust program on each of the Undernet's layers, in a find's place;
- ScrtData in deep layers, three of which open the golden gate;
- an Unlocker, on three in ten of the layers that hold a purple data.

## Purple data

![Purple data is locked](shots/purple.png)

Purple Mystery Data is locked until BN6's own Unlocker opens it. The [[Shops|Net Dealer]] stocks one for each purple data the act holds from his layer on, at 600 zenny in act 1 and 300 more an act, and says so. BN6's 4000 zenny would be out of a run's reach. Where the layer that hides the run's Spin holds a purple data, the Spin lies in it, as BN6 hid SpinBlue.

## On a battlefield

In about one [[Battles|battle]] in forty a green Mystery Data sits on the enemies' side, as in BN6. It breaks at the first hit, from either side; still there when the battle ends, it gives a rare find besides the battle's reward, most often a chip a tier above a blue data's.

## Codes

From act 2 half the chips found may lean to the folder: the chip stays as it rolled, and its code becomes one of the codes the folder holds most, where the chip comes in one. None leans in act 1, so a first act's codes are the net's own.

## Finding it

L shows the layer's Mystery Data counters at the top right for a few seconds, taken of those seen or sensed, by colour. The map (SELECT) marks each one seen and not yet taken, and every purple one while MegaMan holds an Unlocker. MegaMan names Mystery Data he senses behind a lock.

![The counters at L](shots/counters-l.png)

## By act

What a run finds if it opens every one, the mean of 300 runs of the endless net as the game's economy report measures it:

| Act | 1 | 2 | 3 | 4 | 5 | 6 | Nest |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Mystery Data | 11.7 | 12.6 | 18.0 | 17.9 | 24.3 | 22.4 | 7.6 |

## Threat

On [[Threat|threat]] 6 Mystery Data holds chips, never zenny.

## History

- {{v|0.1.0}}: green, blue and purple Mystery Data on the layers.
- {{v|0.3.0}}: the green Mystery Data on a battlefield.
- {{v|0.13.0}}: fewer green data in the early acts, and plainer finds.
