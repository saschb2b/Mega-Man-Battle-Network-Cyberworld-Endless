---
title: Liberation Missions
summary: A Liberation Mission is a layer gone dark, a board of Battle Network 5's made afresh from the layer's own floor, which a team of Navis liberates phase by phase toward a Darkloid.
categories: Events
sources: docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/game/liberation/overview.md, docs/game/liberation/decisions.md, docs/game/liberation/special-routes.md, docs/game/liberation/building/stage-1.md, docs/game/liberation/building/stage-2-battle.md, docs/game/liberation/building/stage-3-team.md, docs/game/liberation/building/cross-navis-team.md, docs/game/liberation/building/stage-4-darkloids.md, docs/game/liberation/building/par-prize.md, docs/game/liberation/bn5/overview.md, docs/game/economy/dark-layer-prize.md, docs/GUIDE.md
redirects: Liberation_Mission, Dark_layer
image: shots/liberation-darkloid.png
caption: A dark layer's opening: the camera on the Darkloid at the board's far end
infobox:
  Kind: A layer of its own, the dark layer
  Comes: An act's second layer, behind one way at the fork in [[Lan's_HP]]
  How often: Two forks in three from act 2: acts 2 and 3 of the short net, 2 to 4 of the [[Endless_Net|endless net]]
  Needs: [[Battle_Network_5|Battle Network 5: Double Team DS]]
  Costs: The second layer's Net Dealer, heal, data and duel
  Pays: The Darkloid's chip by the par, or zenny; a special route
  Since: {{v|0.15.0}}
---
A **Liberation Mission** is a layer gone dark: one of *Battle Network 5*'s Liberation Missions, made afresh from the layer's own floor. MegaMan and the Navis whose [[Souls]] and [[Crosses]] the [[Run|run]] holds liberate its dark panels phase by phase, close its DarkHoles and delete the Darkloid at its far end, against a par that decides the prize. It needs the BN5 ROM beside BN6's ([[Battle_Network_5]]); without it no layer goes dark.

## When one comes

From the second [[Acts|act]], every act forks at its first layer's exit pad ([[Layers#The_way_on]]), and in two of three of the acts that have two ways in, the second row there is a dark layer: it stands in the act's second [[Layers|layer]]'s place, whichever area the act took. The short net meets dark layers in acts 2 and 3, the endless net in acts 2 to 4, one an act at most.

![The ROUTE screen at an act's first exit pad: the second layer as it is, or the dark layer in its place](shots/route-act.png)

The row reads dark before it is taken: "Dark layer", a frame round a core before its name, "Liberation,speed pays" under it, and its price in gold beside it. MegaMan says so too ("Lan... It's gone dark!", "Dark panels,like Nebula's!"). On the layer, its card says "A layer here has gone dark" in the motto's place.

It is a risk the player chooses, and the cursor never starts on it. A dark layer holds its board and nothing else a second layer holds: no Net Dealer and no Recovery Mr.Prog ([[Shops]], [[Healing]]), no [[Mystery_Data]], no [[Set_pieces|set piece]] and no duel with the [[Rival|rival]]. The Liberation switch on the EXTRAS page of the run's setup leaves dark layers out of a run altogether. Before this the dark layer stood behind one of the two ways in [[Lan's_HP]] by the run's seed, as often as not the pad that asked nothing.

## The board

The board is the layer's floor, one panel a square: 190 to 240 panels, 40 to 47 in a hundred of them dark. On it stand BN5's pieces, placed by BN5's rules from the layer's seed:

- **Dark panels**, each liberated by a battle.
- **DarkHoles**, each in a ring of dark with a guardian on it (BigBrute, TinHawk, Bladia). A guardian deleted comes back from its DarkHole until the hole itself is closed.
- **Item panels** in the dark's corners: Order Points, hearts, chips or zenny.
- **BonusPanels** at dead ends, freed without a battle; each spins BN5's roulette.
- **The Darkloid** at the far end, on his ring, three panels by three.

Each act adds one of BN5's rules: act 3 a barrier and its key, with a sealed region behind it; act 4 a roaming TinHawk and a barrier across the way. A planner plays every board as it is made, sets its par from its plays and turns away boards with too many dead phases or nothing to decide, so no two boards are the same and each can be won.

Everything on the board is BN5's own, read from its ROM as the game runs: the board and its backdrop, the banners, the command window, the L view and its camera, the units and the board's music. A CONTINUE goes on with the same board, phase and freed panels.

## A phase

![A dark panel's battle, won in its first turn](clips/bn5-lib-battle.gif)

In the PLAYER PHASE each Navi of the team acts once. The Navi in play walks the clean panels as BN6 walks MegaMan; A beside the dark panel he faces opens BN5's command window, and R hands play to the next Navi yet to act.

| Command | What it does |
| --- | --- |
| Liberation | A battle of BN5's three turns (TURN 1 START!, TURN 2 START!, FINAL TURN!). Won, the panel is freed and its item given; won in the first turn (1 TURN LIBERATE!), the dark around it is freed too. When the final turn's gauge fills, TIME UP! and LIBERATE FAILED!: the panel stays dark and the phase is spent. There is no running from it |
| The Navi's own command | Spends an Order Point; see [[#The_team]] |
| Pass | Rests the Navi: a fifth of his HP comes back, as BN5's Pass gives it |

A liberation's viruses are the act's own, BN5's on BN5's territory, and harder the more dark lies round the panel. A guardian and a DarkHole are battles of their own: a DarkHole closed takes its guardians for good and frees the eight panels round it.

Then the DARKLOID PHASE plays as BN5 plays it. The Darkloid strikes first, within his reach, lit red; then each guardian warps toward the team and strikes. He heals a tenth of his HP for every dark panel still round him. The board's harm never takes MegaMan's last HP: only a battle deletes him, and that ends the run as any [[Deletion|deletion]] does.

With every DarkHole closed, the Darkloid's ring can be liberated and he can be fought from it. Delete him and the exit opens where he stood.

## The team

![The TEAM screen: seven Navis held for two places](shots/liberation-team.png)

MegaMan leads, and with him come the Navis whose Souls the run holds and Gregar's Cross Navis whose Crosses it holds, as many as BN5's team of that stage has places for: a team of two in act 2 (MegaMan and one more), three in act 3, four in act 4. Where the run holds more, the player picks the team on arrival, and the last pick is remembered. Each teammate has BN5's HP for the stage.

A teammate's battle is MegaMan's, in that Navi's Soul or Cross from the first turn and on that Navi's own HP. If it runs out, the Navi leaves the board, not the run.

| Navi | Command | Comes with |
| --- | --- | --- |
| MegaMan | LongSwrd: the panel ahead and the one behind it | Always |
| Colonel | ScrenDiv | His Soul |
| TomahawkMan | TomahawkSwing | His Soul |
| NumberMan | NumberCheck | His Soul |
| ShadowMan | SneakAttack | His Soul |
| ToadMan | LifeMelody | His Soul |
| KnightMan | None: nothing on the board hurts him or a Navi beside him | His Soul |
| ProtoMan | WideSwrd | His Soul |
| GyroMan | BombLiberation | His Soul |
| SearchMan | PanelSearch | His Soul |
| NapalmMan | Napalm | His Soul |
| MagnetMan | MagnetBarrier | His Soul |
| Meddy | None of her own yet | Her Soul |
| HeatMan | Napalm | HeatCross |
| ElecMan | MagnetBarrier | ElecCross |
| SlashMan | WideSwrd | SlashCross |
| EraseMan | PanelSearch | EraseCross |
| ChargeMan | BombLiberation | ChargeCross |

The commands are BN5's. The Cross Navis borrow those of [[Team_ProtoMan]], each by his element. ProtoMan stands on the board in BN6's own body, and his five teammates use the same Double Team DS sprites as they do as [[Guardians|guardians]].

## The Darkloid

With BN5, the Darkloid can be BlizzardMan, ShadeMan, CloudMan, DarkMegaMan or CosmoMan. The act favours BlizzardMan in act 2, ShadeMan in act 3 and CloudMan in act 4. DarkMegaMan appears in act 5 and sometimes in act 6. In a December run, BlizzardMan is more likely.

## The prize

![Back on the board, the exit open: "Right on par!"](shots/liberation-par.png)

The board pays by its phases against the par, in BN5's three tiers exactly:

| Phases taken | Pays |
| --- | --- |
| Two under par, or fewer | The Darkloid's Navi chip, SP |
| Within par | The Darkloid's Navi chip, V1 |
| Over par | [[Zenny]]: 1000 in act 2 and 250 more an act |

Beaten with [[DarkChips#Dark_victories|dark power]], the Darkloid leaves his DS chip in place of either chip.

BN5's own zenny, 1000 a mission rising to 5000, would pay more than the chip at par is worth, so dawdling would beat racing the par; the run's zenny stays below either chip.

## The special route

From act 3 a board holds a sealed region behind a barrier. Its key lies off the way, and the detour costs two to ten phases over the par, about a tier of the prize. At its far end an item panel holds a route ("A way out of here nobody's used..."). Found, the route is kept for the run and opens a third way at the next fork:

| The board's act | What the route opens |
| --- | --- |
| 3, in the short net | At the [[Nest]], a second way: its second guardian, another last boss |
| 3, in the endless net | At act 4's fork, a third [[Areas|area]] the run has not taken, with a guardian of its own |
| 4, in the endless net | At the Nest, a second way: its second guardian instead of the Cybeast, at the Cybeast's HP at least |

The route pays in the run's shape, not in power: a way's guardian fits the act like the others', and the Nest's second guardian is never an easier last boss than the Cybeast. A route not found, or found and left at its fork, costs nothing but the phases spent. The act that comes by it says so on its card: "By the route found in the dark".

## Differences from Battle Network 5

- BN5 has nine missions, each a fixed list of panels over one of its net maps (read from its ROM). Here every board is made from a seed on a generated layer.
- BN5's team is the story's. Here it is whoever the run has won: BN5's Souls, and BN6's Crosses with Team ProtoMan's commands.
- BN5's par is a number in each mission's record. Here a planner that plays by BN5's rules sets it, scaled by its own results on BN5's nine.
- The special route is the run's own. BN5 has nothing like it: its item panels hold a heart, a key, Order Points, zenny, BugFrags or a chip, and its nine boards hold no other kind (verified in the ROM).
- A mission is no chapter's end here. It is one layer of an act, taken by choice, and the act's guardian still waits after it.

## History

- {{v|0.15.0}}: Liberation Missions, MegaMan alone on the board, the Darkloid a Navi of BN6's.
- {{v|0.15.1}}: the team of the run's Soul Navis; BlizzardMan and ShadeMan as Darkloids; BonusPanels; special routes.
- {{v|0.16.0}}: the Cross Navis join, and the player picks the team.
- {{v|0.21.0}}: CosmoMan and CloudMan as Darkloids; a board pays its Darkloid's own chip.
- {{v|0.25.0}}: a dark layer is now a choice at the first exit of an act, in place of its middle layer.
- {{v|0.26.0}}: DarkMegaMan can lead a dark layer in acts 5 and 6. December favours BlizzardMan.
- {{v|0.30.0}}: L moves the view over the board, the BonusPanel's roulette shows its prizes, and nobody slips between two dark panels that touch at a corner.

## Gallery

![PLAYER PHASE 01, BN5's Order Points gauge at the top right](shots/liberation-phase.png)
![The Darkloid's reach lit red, the harm in BN5's yellow digits](shots/liberation-reach.png)
![ChargeMan's command window: Liberation, BombLiberation, Pass](shots/liberation-bomb.png)
![The Darkloid's phase](clips/bn5-lib-darkloid.gif)

## See also

- [[Souls]] and [[Crosses]], which bring the team
- [[Battle_Network_5]], what its ROM adds to a run
- [[Glitch_layer]], the other layer a run can turn aside to
