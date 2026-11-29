---
title: Encounter groups
summary: Encounter groups make each act about one virus family, its signature: one battle a layer meets that family alone, then in a pair, then in a constellation built from every ROM's viruses, and that battle pays from the family's reward row.
categories: Gameplay
sources: docs/game/progression/encounter-groups.md, docs/game/progression/encounter-groups-measured.md, docs/game/progression/structure.md, docs/game/economy/decided.md, src/core/groups.c, src/core/group_arc.c
redirects: Signature_family, Constellations
image: shots/groups-act-card.png
caption: The act's card names its signature family
infobox:
  An act: One signature family, by the run's seed
  A layer: One group battle
  The pool: Every virus family of every ROM read
  Pay: The signature family's reward row
  Off: With the Gentle helper
  Since: {{v|0.21.0}}
---
**Encounter groups** are the battles a run builds itself, beside each [[Areas|area]]'s own. Each [[Acts|act]] draws one virus family as its signature, and one random [[Battles|battle]] a layer is about that family: first alone, then with a partner, then in its constellation before the guardian. The card at the act's start names the family ("Act 2 - Gunner signal").

## The arc of an act

![The three beats of an act around Gunner](shots/groups-beats.png)

| Layer | The beat |
| --- | --- |
| First | The signature alone: one virus |
| Second | A pair: the signature beside a partner family |
| Third | Its constellation: three families, or three of the signature, before the guardian |

The Nest's one layer is its constellation. The beat is a layer's first random battle; on the run's first layer it is the second, after the run's very first battle. A layer's other battles are the area's own formations. The signature is the same on every layer of the act and after a CONTINUE, since it is drawn from the run's seed and the act alone.

## The pool

The partners and constellations are filled from one pool: the virus families of every ROM the game reads, BN6's and, with their ROMs, [[Battle_Network_5]]'s and [[Battle_Network_4]]'s. Each family is tagged by what it does (where it stands, its element, a trick such as breaking panels, summoning, guarding or denying area), and about ten authored templates say which tags make a battle. So a constellation can set a BN6 virus beside one of BN5's and one of BN4's.

How often the signature is one of the area's own families falls with depth:

| Act | Signature from the area's own |
| --- | --- |
| 1 | Three runs in four |
| 2 | Half |
| 3 | A third |
| 4 | A quarter |
| 5, 6 and the Nest | Any family |

With BN6's ROM alone act 1 has no group: its battles stay the area's own. A run with Older nets switched off in the setup's EXTRAS draws from BN6's families alone.

## Limits

A group's battle is held to what the act's own battles are: the act's HP band, its cap on one hit and its virus versions ([[Battles#How_they_scale]]), and two measured caps besides, one on how hard the group presses and one on the HP it costs. Act 1 holds every beat to the eased limits, the band's lower half. Nothing is multiplied: every virus is one of its game's own, at a version its game has.

The Server's challenge on a layer is the signature's hardest constellation, inside a challenge's limits. Where the area's challenge rolls an SP Navi, the Navi stays.

## Pay

A group's battle pays from the signature family's own reward row at the version fought, and the Busting Level picks the entry as ever. Where the signature's row holds no chip, the group's row with the most chips pays instead. Measured against the area's own battles, a signature's row holds about as many chip entries, a fifth to a quarter less zenny, and many more kinds of chip.

The [[Shops|Net Dealer]]'s answer chip counts the signature too: where the guardian is weak to nothing, the signature's weakness is one more kind among the area's viruses.

## Exceptions

- No act has an arc with the Gentle helper.
- A side layer has no beat.
- A [[Glitch_layer|glitch layer]] has no beat either, but its battles from its second stage are groups of any template.

## History

- {{v|0.21.0}}: every act has its virus; the card names it.

## Gallery

![The first beat: the signature alone](shots/groups-beat-1.png)
![The third beat: its constellation](shots/groups-beat-3.png)
![A constellation's battle](clips/groups-constellation.gif)
