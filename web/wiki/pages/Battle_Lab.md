---
title: Battle Lab
summary: The Battle Lab is a Navi of Dad's lab in Lan's HP who sets up test battles from the foes a profile's battle data has opened, fought without risk or reward.
categories: Between_runs
sources: CHANGELOG.md, docs/releases/v0.28.0.md, docs/releases/v0.27.0.md, docs/game/battle-lab.md, docs/GUIDE.md, docs/game/pet.md, docs/game/meta/weekly-net.md, src/core/save.h
redirects: Lab, LabPass, Battle_data
image: shots/lab-foes.png
caption: FOES: two families set on the field, BATTLE! 2/4
infobox:
  Kind: Practice
  Place: [[Lan's_HP]], up the middle stairs
  Opens: Battle data complete on three virus families
  A family complete: 8 deletions, any version, any run
  Foes a battle: 4 at most; a Navi alone
  Saved sets: 4, each with its best win
  Pays: Nothing
  Since: {{v|0.21.0}}
---
**The Battle Lab** is a place in [[Lan's_HP]] to set up any battle and fight it as a test: nothing in it can delete MegaMan, it pays nothing, and the run is afterwards exactly as it was. Its foes are the ones a [[Profiles|profile]]'s battle data has opened.

## Obtaining

Every virus MegaMan deletes adds to his battle data on its family. At eight, of any version, in any run, the data on that family is complete. Once it is complete on three families, Dad's lab sends one of its Navis to Lan's HP, a teal one before a glass capsule, up the stairs at the middle crossing. He is there from the next run on; Dad's mail **Battle Lab** on the first layer says so, and the LabPass joins the [[PET]]'s KeyItem, with the number of families whose data is complete.

What counts is a virus deleted in a run's own battle, whether the battle is then won or lost, with helpers on or off. Not counted: a [[Virus_Battler]]'s rounds, a NetBattle, a test battle, and a dive of the week's [[DeepNet]].

The Lab is open whenever MegaMan stands in Lan's HP: before the first act and after each one.

## What opens a foe

| Foe | Open when | In which versions |
| --- | --- | --- |
| A [[Viruses|virus]] family | Its battle data is complete: 8 deletions | Each version MegaMan has deleted at least once, a Rare among them |
| A [[Guardians|guardian]] | MegaMan faces him in the arena or a tournament round, even if MegaMan loses | Each version faced |
| Bass, the Cybeast ([[Super_bosses]]) | Beaten once | The versions beaten |
| ProtoMan ([[Rival]]) | Winning his netbattle also opens him | V1 |

The Lab keeps guardian copies even before it opens. If an older save records a meeting without a version, the Lab offers V1. A NaviCode still takes two wins.

A family still short shows its count on the list ("5/8"). A family of [[Battle_Network_5]] or [[Battle_Network_4]] needs its ROM read: without it, its data is kept and it shows as locked by its game.

## The builder

![FIELD: the eighteen panels painted one by one](shots/lab-field.png)

Talk to the Navi to open the builder. L and R switch between four pages over a live preview of the battle.

- **FOES** lists virus families and Navis. When arrows appear beside a version, use Left and Right to switch versions. Press A to pick up a foe, then A again to place it. Press A on a placed foe to remove it. Choose up to four viruses from any of the three games. A Navi fights alone, so the count reads 1/1.
- **FIELD** lets you change one panel at a time with A. The Preset row above the field changes all 18 panels at once.
- **STAGE**: the background, the song (the [[Jukebox]]'s list), the folder (MegaMan's own or the Lab's), and once a [[Link_Relay]] has been met, the **Real-Op** (`Off` / `On`) toggle to run the test under Operation Battle rules.
- **SETS**: four sets are kept with their best win. A takes one in hand. A set is its foes, panels, background and song; the folder is not part of it.
- **BATTLE!** or START begins the test.

The builder opens on the last set fought.

## The battle

The battle is BN6's own, fought inside a snapshot of the game: when it ends, the game is put back byte for byte, with the HP, folder, zenny and Library it had. Nothing is counted for it.

- MegaMan fights with the NaviCust, the Cross or Souls and the HP he holds.
- The blow that would delete him ends the battle; the builder is back with the same set ready.
- L on the Custom screen leaves at once, and in a test never fails.
- BN6's RESULT gives the delete time and the busting level, and its reward box reads NO DATA.
- Back in the builder the information box holds the set's last and best: time, busting level, HP lost.

### The held folder and the Lab's

On STAGE the Folder line turns between MegaMan's own folder (the starting folder before the first act, the run's later) and the Lab's. A on the Lab's opens BN6's folder editor with every chip the profile has held in any run, in each of its codes: a folder for the Lab alone. The run's folder and Pack stay as they are. The Regular chip is the run's still.

## Notes

- A family bound to special panels is set only on a field that has them; the information box says so.
- Team ProtoMan's five Navis cannot be earned for the Lab yet ([[Team_ProtoMan]]).
- There is no online board: a set's best is the profile's own.

## History

- {{v|0.21.0}}: the Battle Lab, with Navis, the Lab's folder and four saved sets.
- {{v|0.22.0}}: the builder easier to drive: B goes back a level.
- {{v|0.27.0}}: the **Real-Op** (`Off` / `On`) row on STAGE, unlocked once a profile meets a [[Link_Relay]].
- {{v|0.28.0}}: the first encounter unlocks that guardian version for practice, even on a loss. A NaviCode still takes two wins.
- {{v|0.29.0}}: The lab moved upstairs in Lan’s HP, across the bridge from Virus Battler practice.

## Gallery

![STAGE: the background, the song and the folder](shots/lab-stage.png)
![FOES with Bass and Gregar on the list](shots/lab-navi.png)
![The Lab's folder in BN6's folder editor](shots/lab-folder.png)
![RESULT after a test battle: NO DATA](shots/lab-result.png)
![Dad's mail](shots/lab-mail.png)
![A test battle from the builder and back](clips/lab-won.gif)
