---
title: Run
summary: A run is one playthrough of Cyberworld Endless, from Lan's PC down through the acts of a newly generated net to the Cybeast Nest, or to MegaMan's deletion.
categories: Gameplay
sources: docs/releases/v0.28.0.md, docs/releases/v0.27.0.md, docs/releases/v0.26.0.md, docs/releases/v0.25.0.md, docs/GUIDE.md, docs/game/progression/overview.md, docs/game/progression/structure.md, docs/game/meta/overview.md, docs/game/meta/arena-door.md, docs/game/core-loop.md, src/core/run.h, docs/game/meta/forms.md
redirects: Runs, Playthrough
hatnote: This page is about one playthrough from start to end. For what stays between runs, see [[Unlocks]].
image: shots/home-pc.png
caption: Every run begins at Lan's PC
infobox:
  Begins: At Lan's PC, with R
  The short net: 10 layers: three [[Acts|acts]], then the [[Nest]]
  The endless net: 19 layers a cycle, then again, harder
  Length: About an hour (the short net)
  Won by: The fall of the Nest's guardian
  Lost by: MegaMan's [[Deletion|deletion]]
  Saved: On arriving at a layer, at an arena's door, at a quit
  Since: {{v|0.1.0}}
---
A **run** is one playthrough: Lan jacks MegaMan in at his PC, MegaMan goes down through a net that is new every time, one [[Layers|layer]] after another, and the run ends when the Cybeast Nest's guardian falls or when MegaMan is [[Deletion|deleted]]. MegaMan starts every run as strong as the first time; what a run leaves behind is options, listed under [[Unlocks]].

## Course

A run begins at home, in Lan's room in [[Central_Town]]. Step up to his PC and press R: Lan jacks MegaMan in to [[Lan's_HP]], and its pink pad leads into the net. Before a profile's first run the [[Story|story]] opens at SciLab.

Each layer is a new layout of platforms and walkways in the style of one of the game's [[Areas|areas]]. Find the exit pad to go one layer deeper. On the way the area's [[Viruses|viruses]] meet MegaMan in BN6's own random [[Battles|battles]], and each act is about one virus family, named on the act's card ([[Encounter_groups]]). [[Mystery_Data]], a [[Shops|Net Dealer]] and a Recovery Mr.Prog ([[Healing]]) stand along the way.

Three layers make an [[Acts|act]], and a [[Guardians|guardian]] Navi waits in an arena at the end of each. His Guardian Data ([[Rewards]]) takes MegaMan [[Home|home]] to Lan's HP, where the pink pad's ROUTE screen lists the ways into the next act. For each MegaMan reads the area's data and its guardian's signal, so the player chooses the fight the [[Folder|folder]] answers. Down the stairs and out of the front door is Central Town, which remembers the run: its people speak of it, and three of them post a [[Jobs|request]] for the act ahead.

| Stage | Layers | Ends in |
| --- | --- | --- |
| Act 1 | 1 to 3 | A guardian, then home |
| Act 2 | 4 to 6 | A guardian, then home |
| Act 3 | 7 to 9 | A guardian, then home |
| The Cybeast Nest | 10 | The Nest's guardian: the run is won |

That is the short net, the run every new game starts. A win opens the [[Endless_Net|endless net]]: acts 1 to 4 on the surface, in the story's comps and the homepages, act 5 in the Undernet, act 6 in the Graveyard, and on layer 19 the Nest, where the Cybeast Gregar itself waits. After it the net starts again, harder.

Once the Secret Area has been cleared in any run, Bass waits behind its golden gate in every run after ([[Super_bosses]]).

A run can hold more than layers and guardians: a [[Liberation_Missions|Liberation Mission]], a [[Glitch_layer|glitch layer]], the [[Tournament|tournament]], the [[Virus_Battler]] and a duel with the [[Rival|rival]], each described on its own page.

## Setup

![The setup, from the second run](shots/setup.png)

The first run starts at once. From the second, NEW GAME opens a setup in three pages, RUN, HELP and EXTRAS. RUN chooses the net (short, or endless once a short one is won), the [[Starting_folders|starting folder]], MegaMan's [[Forms|form]] (CROSS, SOUL BN5 or SOUL BN4), one starting Power (a [[Crosses|Cross]], a Soul or one of [[BassCross_and_SolCross|the three special powers]]), the [[Threat|threat]] rung and the [[Seeds|seed]]: Random, or one typed for a race. HELP holds the helpers and EXTRAS the things a run adds to BN6, each on or off; [[Unlocks]] lists them. A run keeps what it was started with.

## Length

The short net takes about an hour. The endless net has no end of its own: 19 layers make a cycle, and each cycle after the first is harder.

## End

A run ends in one of three ways.

- **A win.** In the short net, the fall of the Nest's guardian on layer 10 wins the run (on threat 10, the fall of a second guardian below it). The story goes on from there, with the run's summary in the middle of it. The endless net is never won: the Cybeast's fall on layer 19 is a milestone, and the net goes on.
- **Deletion.** When MegaMan is deleted the run is over. [[Deletion]] says what the title shows then and what stays.
- **Giving up.** Starting a NEW GAME over a saved run ends it; so does deleting `savedata/run.sav` in the data folder. The best depth stays in the profile.

The summary has two tabs. RESULT shows how the run ended. RECORDS shows the seed, new unlocks and the next goal, or the folder, form and net when nothing opened. Switch tabs with L or R.

![RESULT after a Mettaur ended the run](shots/summary-virus.png)

## Saving

The run is saved each time MegaMan arrives on a layer, as a guardian's Guardian Data appears, the frame he steps into a guardian's arena, and when the player quits while MegaMan is free to move on a layer; the [[Data_Capsule]] says "Run saved" at the top. CONTINUE on the title goes on from there. The PET's Save saves the run where MegaMan stands. [[Deletion#Quitting]] says what a quit keeps, and [[Saves]] how a run moves to another system.

## History

- {{v|0.1.0}}: runs of acts of three layers, a guardian at the end of each.
- {{v|0.2.0}}: a run is the short net, and a win opens the endless one; the setup before a run.
- {{v|0.9.0}}: the run saves at a guardian arena's door.
- {{v|0.11.0}}: home after every act.
- {{v|0.21.0}}: each act is about one virus family.
- {{v|0.25.0}}: choose a form and a seed at setup, then choose the way on at each ROUTE screen.
- {{v|0.26.0}}: runs begun in December can have snow, ice panels and a gift from Dad.
- {{v|0.27.0}}: RESULT shows the last opponent and its remaining HP. RECORDS shows the loadout if nothing opened.
- {{v|0.28.0}}: a new run starts fresh even after trading at a Chip Trader in the previous one.

## Gallery

![Lan’s HP between acts](shots/home-29.png)
![The choice at an exit pad, with the price of taking the Undernet](shots/route-undernet.png)
![An act's card](shots/act-card.png)
![HeatMan guards the way out of Seaside Area](shots/heatman-29.png)
