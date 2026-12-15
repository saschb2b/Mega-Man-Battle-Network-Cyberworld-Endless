---
title: Starting folders
summary: The eleven folders a run can begin with: what each plays like, the hint its locked row shows, what opens it and where it came from.
categories: Between_runs
sources: docs/releases/v0.25.0.md, docs/GUIDE.md, docs/game/meta/shelf.md, docs/game/meta/decisions.md, docs/game/meta/design.md, docs/game/meta/folders-measured.md, docs/game/meta/forms.md, docs/game/meta/rumors.md, src/core/meta.h, src/core/meta_text.c, CHANGELOG.md
redirects: Shelf, Starting_folder
hatnote: For the folder during a run, see [[Folder]].
image: shots/shelf-states.png
caption: The Folder row three times: open, locked with its hint, and heard of
infobox:
  Kind: [[Unlocks|Unlock]]
  Folders: 11
  Open from the start: Standard
  Chosen at: The JACK-IN SETUP's RUN page
  Since: {{v|0.2.0}}; the shelf {{v|0.24.0}}
---
**Starting folders** are the folders of thirty chips a [[Run|run]] can begin with. There are eleven: Standard, open from the start, and ten that each open with a deed done in any run and then stay open. They are among the [[Unlocks|unlocks]]: a different way to play the same net, not a stronger one.

## The shelf

![The row on the four folders of 0.24.0](shots/shelf-folders.png)

The Folder row of the JACK-IN SETUP turns through all eleven and counts the open ones beside its name ("Folder 3/11"). A folder stands on it in one of three states:

| State | The row | The information box |
| --- | --- | --- |
| Open | Its name; the run takes it | What it plays like |
| Locked | Its name dim behind a LOCKED tag | What it plays like, and under it a hint at the kind of deed that opens it, never the deed |
| Heard | As locked | What it plays like, and the deed plainly ("Delete any guardian to open it") |

A locked folder can be looked at, not taken: its thirty chips stay hidden, A on it gives BN6's refusal, and the run starts with the last open folder the row showed. A folder newly opened is marked NEW.

## The folders

| Folder | What it plays like | Locked, its hint | Opens when you | Where it came from |
| --- | --- | --- | --- | --- |
| Standard | BN6's own starting folder | | (open from the start) | BN6's NEW GAME |
| Blade | Swords in S for LifeSword; nothing reaches the back row | Opens when something big falls | Delete any guardian | Ours, {{v|0.2.0}} |
| Storm | Elec chips: double on Aqua foes, plain on the rest | Opens where lightning strikes hardest | Delete an Aqua guardian (SpoutMan or DiveMan) | Ours, {{v|0.2.0}} |
| Z-Canon | Three [[Program_Advances|Program Advances]] in codes in a row (GigaCan1, WideBrn1, FlmHook1) and LifeSword's three swords; most of it hits close | Opens when chips work as one, in order | Use a Program Advance | Ours, {{v|0.17.0}} |
| Busting | Heavy hitters in L and R, and no Recovery chip | Opens for an act with no safety net | Clear an act without using a Recovery chip | Ours, {{v|0.17.0}} |
| Lean | Seven kinds of chip in B or \*: any five make a hand, and little else | Opens deep down in the Net | Reach layer 10 | Ours, {{v|0.17.0}} |
| Steady | BN6's ExtraFolder with four Recov30: a step up from Standard, in few codes | Opens for a Navi who lasts | Reach act 3 | BN6's own preset, {{v|0.24.0}} |
| Navi | BlastMan, DiveMan and CircusMan with small chips in their codes and help to hold a foe; the rest hits soft | Opens when a friend helps | Use a Navi chip | BN6's Navi folder made a start's, {{v|0.24.0}} |
| Ember | GrasSeed's grass, then Fire chips on it for double; short reach | Opens in the heat of a big fight | Delete a guardian in HeatCross | Ours, {{v|0.24.0}} |
| Tide | Aqua chips in A and T: double on Fire foes, bubbles and ice to hold one | Opens where the flames burn hottest | Delete a Fire guardian (HeatMan or BlastMan) | Ours, {{v|0.24.0}} |
| Breaker | AreaGrab, CrakShot and Geddon in A and B: the enemies' panels grabbed or broken, little damage, and holes on MegaMan's side too | Opens when their ground gives way | Win a battle with the enemies on three panels or fewer (a hole counts as none) | Ours, {{v|0.25.0}} |

Each opens in any run, helped or not, and stays open. A deed done before its folder existed counts: a profile that has beaten HeatMan or BlastMan had Tide at once.

In a run of a Soul [[Forms|form]] ([[Forms#The_FORM_row|the FORM row]]), the Standard folder is that game's own start in place of BN6's: BN5's NEW GAME folder for SOUL BN5, BN4's for SOUL BN4 (AirShot in \* and Vulcan1 in S, codes BN6's records lack swapped for the nearest).

## Hearing how one opens

The deed behind a hint is out in the Net.

- **A rumor.** A bystander on a [[Layers|layer]] may tell how a locked folder opens, as a friend's story ("My buddy deleted a guardian! Next dive, his whole folder was swords!"). It is said only of a folder still locked and unheard, and only once the setup has shown the shelf. From then on the setup and the run's summary say the deed plainly. [[Rumors]] has the bystanders' other secrets.
- **The BBS.** When three runs have ended with nothing new heard, the Endless Net BBS in the [[PET]]'s mail posts the next folder's deed, in the shelf's order. The count begins again from there, so a stuck player hears one folder every three runs.

The summary's closest goal follows the same rule: "The Blade folder opens when something big falls." while it is locked and unheard, "Delete any guardian to open the Blade folder." once heard.

## What the folder changes in a run

The chips the net gives lean to the codes the starting folder holds most: a chip comes as it rolled, in one of those codes where it can. Net Dealers, the gift and Chip Traders always lean, Mystery Data and battles half the time. With the All \* helper every chip comes in \* and the codes no longer matter, which leaves Lean and Z-Canon little of their own ([[Unlocks#Helpers|Helpers]]).

## Notes

- The first run of a profile skips the setup and starts on Standard.
- A dive of the week's [[DeepNet]] starts on Standard whatever is open.
- The six oldest folders were measured (hands drawn, whole runs played) before the four of 0.24.0 were chosen from BN6's presets and from archetypes of the project's own.

## History

- {{v|0.2.0}}: Blade and Storm beside Standard.
- {{v|0.17.0}}: Z-Canon, Busting and Lean.
- {{v|0.24.0}}: the shelf (every folder shown, the locked ones with a hint, the deed heard in the net), Steady, Navi, Ember and Tide, and Z-Canon rebuilt around three Program Advances.
- {{v|0.25.0}}: Breaker, the panel game.

## Gallery

![Z-Canon: three Cannons in order become GigaCan1](clips/folder-zcanon.gif)
![Ember: GrasSeed's grass, then FireBrn1 on it for double](clips/folder-ember.gif)
