---
title: Profiles
summary: A profile is the record the game keeps beside the run's save: what the player has opened, collected and done over every run.
categories: Between_runs
sources: docs/game/virus-partner.md, docs/GUIDE.md, docs/engine/saves.md, docs/game/meta/overview.md, docs/game/meta/weekly-net.md, docs/game/meta/what-megaman-knows.md, docs/game/battle-lab.md, docs/game/pet.md, docs/game/rival.md, src/core/save.h
redirects: Profile
hatnote: For the run's own save and moving saves between systems, see [[Saves]].
image: shots/title-best.png
caption: The title, with the profile's best depth at the lower right
infobox:
  Kind: Save data
  Files: `profile.sav`, `rivals.sav`, `friends.sav`, `battle.sav`
  Kept in: `savedata/` in the data folder
  Holds: Unlocks, the collection, battle data, records
  Outlives: Every run
---
**A profile** is what the game keeps of a player beside the run in progress: everything earlier runs opened, collected and recorded. A [[Run|run]] ends with MegaMan's [[Deletion|deletion]] or a win and its save goes; the profile stays, and every [[Unlocks|unlock]] is a line of it.

A data folder holds one profile. It is made at the first start and grows with the game: a profile from an older version reads what was added since as empty, and loses nothing.

## What it holds

### Unlocks

The highest [[Threat|threat]] rung open, the [[Starting_folders|starting folders]] opened and the ones only heard of, the Crosses and Soul forms a run may bring, whether the [[Endless_Net|endless net]] and the BeastOut helper are open, and the [[Title_marks|title's marks]]. The setup's last choices are kept too, so the next JACK-IN SETUP starts where the last run's did.

### The collection

| Kept | What it is |
| --- | --- |
| The [[Library]] | Every chip MegaMan has held, a mark a chip |
| NaviCust programs | Every program he has run with; later runs' vendors list two first |
| Spins | The colours found, of six |
| Compression codes | Every code entered, applied as each run begins |
| The BtlrCard | Families for the [[Virus_Battler]] and each partner’s progress and forms in the [[Virus_Den]] |
| Palettes and looks | The palettes owned and the three looks kept ([[Colours]]) |

### Battle data

For every virus family, how many MegaMan has deleted in any run (the gauge fills at eight) and which of its versions: the [[Battle_Lab]] reads both. For guardians and super bosses, whether he has battled them: a Navi he has met is named before the fight, and Dad's mail with his battle data is in every run's [[PET]].

A run's own deletions wait beside its checkpoint and join the profile as the run ends, so a CONTINUE from an older save counts no battle twice.

### Records

![Dad's Records mail: wins and losses against each guardian met](shots/pet-records.png)

The runs played, the best depth and where the last run ended, the viruses and Navis deleted, the Nest's and the Secret Area's clears, and the short nets won. MegaMan's wins and losses against each [[Guardians|guardian]] are kept with the NaviCodes earned (a guardian deleted twice), and the duels won and lost against the [[Rival|rival]].

The title shows the best depth, and Dad's Records mail in the PET lists every guardian met with the wins and losses, three a page, "code" beside those whose NaviCode MegaMan holds.

### What has been said

MegaMan explains a thing of the run's own once (what Reg memory is for, a DarkChip's price, what Lan's HP is). The profile keeps what he has said, so a later run hears it short or not at all.

## What it does not hold

- **The run**: its layer, folder, zenny and HP are `run.sav` and the files beside it. Deleting `savedata/run.sav` gives up a run without playing it out; the best depth stays in `profile.sav`.
- **Settings**: Options' choices are `settings.ini`, the [[Jukebox]]'s last song `jukebox.ini`.
- **Power**: nothing in a profile raises MegaMan's HP or attack in a new run.

## The week's net

A dive of the week's [[DeepNet]] plays in a save slot of its own, with a standard profile made from the player's: the settings, what MegaMan has already said and the viruses of the [[Virus_Den]] come along, and nothing else a run has earned does. What the dive earns stays out of the profile in turn.

## Moving it

SAVES on the title exports the profile with the run in one `.cwsave` file, and the cloud and the code send the same ([[Saves]]). Uninstalling on a desktop leaves `savedata/` where it is.

## History

- {{v|0.2.0}}: unlocks and the title's marks.
- {{v|0.3.0}}: the Library and the Spins.
- {{v|0.21.0}}: the battle data on virus families.
