---
title: Deletion
summary: When MegaMan is deleted the run is over: the summary and the title show how deep it got, the profile keeps its best depth and what the run opened, and the next run starts as strong as the first.
categories: Gameplay
sources: docs/releases/v0.27.0.md, docs/GUIDE.md, docs/game/meta/arena-door.md, docs/game/meta/overview.md, docs/game/progression/structure.md, docs/game/progression/status.md, docs/engine/emulation/layer.md, src/director/director_end.c
redirects: Deleted, Game_over
image: shots/summary-guardian.png
caption: HeatManEX had 240 HP left when the run ended
infobox:
  Ends: The [[Run|run]]
  Kept: The best depth, the guardians' records, what the run opened
  Lost: The run's chips, zenny, HP and programs
  A checkpoint: At a guardian arena's door
  Since: {{v|0.1.0}}
---
**Deletion** ends a [[Run|run]]. When MegaMan's HP runs out in any battle of the run, the run is over: there is no retry and no continue from an earlier layer.

## What happens

RESULT shows the guardian or virus that deleted MegaMan, its remaining HP, the layer reached and the viruses and Navis deleted. L or R switches to RECORDS for the [[Library]], best depth, unlocks and seed. A advances from RESULT to RECORDS and then to the title. A profile's first deletion has a short scene of the [[Story|story]] before it.

![RECORDS shows the setup and seed when nothing new opened](shots/summary-records-27.png)

The saved run is removed with it, so CONTINUE is gone until a new run saves.

## What stays

- The best depth, in the profile.
- The [[Guardians|guardians]]' memory: they remember how the battles with MegaMan went, run after run, and MegaMan knows each one he has battled.
- Everything the run opened, even though it was lost: [[Starting_folders|starting folders]], a Cross start, the Library's new entries, a Spin, compression codes, the BtlrCard's viruses. [[Unlocks]] lists them. A lost run opens no [[Threat|threat]] rung; that takes a win.
- If the run ended before its first guardian, the next run's gift comes with an extra HPMemory.

The run's chips, zenny, HPMemory, programs and Crosses are gone: MegaMan starts every run as strong as the first time.

## What does not end the run

- A teammate whose HP runs out on a [[Liberation_Missions|Liberation Mission]]'s board leaves the board, not the run.
- A battle in the [[Battle_Lab]] or a NetBattle in the [[Net_Square]] costs a run nothing.

A [[Tournament|tournament]] round lost does not end it either: MegaMan is left with 1 HP and out of the tournament, as in ProtoMan's netbattle.

## The arena's door

![A CONTINUE from the arena's door](shots/continue-door.png)

A quit inside a battle cannot suspend the run, so the run saves the frame MegaMan steps into a guardian's arena, and "Run saved" shows. A quit or a crash during the fight comes back, on CONTINUE, "From the arena's door": the act's card shows, the guardian logs in again, and MegaMan has the HP and chips he walked in with, never better. A crash or a closed lid costs nothing, and a quit wins nothing over losing but the fight's knowledge.

## Quitting

What CONTINUE brings back depends on where the game was quit.

| Quit | CONTINUE |
| --- | --- |
| While MegaMan is free to move on a layer | Where he stood ("From where you left off") |
| In a talk, a shop or the PET | The run as it stood the frame before it opened ("From before that talk") |
| In a random battle | The last save; the battle is not kept |
| On a won battle's RESULT | After the battle, its reward kept |
| In a guardian's fight | The arena's door |

The quit prompt says which of these applies. [[Saves]] has the save files and how a run moves between systems.

## Giving up a run

A NEW GAME over a saved run ends that run. So does deleting `savedata/run.sav` in the data folder; the best depth is kept in `profile.sav`.

## History

- {{v|0.1.0}}: deletion ends the run.
- {{v|0.9.0}}: the run saves at a guardian arena's door.
- {{v|0.27.0}}: the RESULT tab shows what deleted MegaMan and how much HP it had left.
