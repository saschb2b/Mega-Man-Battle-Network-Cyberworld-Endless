---
title: Troubleshooting
summary: What to do when Cyberworld Endless does not find or take a ROM, when the buttons, the picture, the sound or the saves are not as expected, when an update fails, and what to attach to a bug report.
categories: Setup
sources: docs/GUIDE.md, docs/engine/saves.md, docs/engine/updates.md, src/core/rom.c, src/launcher/launcher_text.c
hatnote: For each system's own steps, see [[Installation]].
---
**Troubleshooting** lists the game's known stumbling blocks by symptom, each with what to do and the article that explains it. Where nothing here fits, the last start's output is in `log.txt` in the game's data folder (`ports/cyberworld/log.txt` on a PortMaster handheld): attach it to a report.

## The ROM

| Symptom | What to do |
| --- | --- |
| "Put your Mega Man Battle Network 6: Cybeast Gregar ROM (USA or Japan) in ..." | The game found no ROM. Put the `.gba` file in the folder the message names (`ports/cyberworld/rom/` on a PortMaster handheld), or use the [[ROMs_screen|ROMs screen]] |
| "... is not a supported ROM", or a slot's "Not taken" with a reason | The file is another game, version or region. Only unmodified ROMs from the USA or Japan work: [[ROMs#What_is_refused]] |
| "... is not an 8 MB GBA ROM", "changed: patched, trimmed or a bad dump" | The file is patched, trimmed, compressed or badly dumped. Dump it again, unpatched |
| "zipped: unzip it first" | Extract the .gba for the browser, phone or tablet. Desktop builds, PortMaster handhelds and consoles also read .zip files. |
| No file chooser opens (a Steam Deck's Gaming Mode, a Linux PC without `zenity` or `kdialog`, the Flatpak) | Put the file in Downloads: the ROMs screen finds it within a few seconds |
| PLAY is missing | Fill all three slots. BN5 needs Double Team DS (.nds). For BN4 use either Red Sun or Blue Moon (.gba). Check the US editions in [[ROMs]]. |
| The ROMs screen comes back at a start | BN6's ROM is missing from where it was, or BN5's or BN4's has gone |

## Buttons

| Symptom | What to do |
| --- | --- |
| A controller's buttons are the wrong way round, or do nothing | [[Options]] › Game › Controls: **A and B**'s presets, or **Set all** for a pad laid out its own way ([[Controls#The_controls_screen]]) |
| The D-pad does not move MegaMan | The controls screen's **D-PAD** asks for the four directions in turn |
| A map went wrong and cannot be undone | The controls screen always takes the controller's own A, B and D-pad and the keyboard: **Defaults** brings the device back as it came |
| The touch buttons are in the way on a handheld | Options › Game › **Touch controls** › **Off** ([[Controls#Touch_controls]]) |
| No rumble | Options › Audio › **Vibration**; Android, the browser and the 3DS do not rumble yet ([[Controls#Rumble_and_triggers]]) |
| A DualSense's triggers do not click under Steam | Turn Steam Input off for the game's shortcut, or start the game outside Steam |
| The fast forward button does nothing | It runs outside the fight only, never online, and not with Options' line at Off ([[Fast_forward]]) |

## Picture and sound

| Symptom | What to do |
| --- | --- |
| Motion judders on a 90, 144 or 165 Hz screen | Options › Display › **Smooth motion** ([[Display#Smooth_motion]]) |
| The picture is small, with wide borders | Options › Display › **Scale**: **Fill** ([[Display#Scale]]) |
| The picture's pixels look soft on a small screen | **Scale**: **Integer** |
| The music sounds brighter than in the Legacy Collection | Options › Audio › **Sound**: **Soft** ([[Sound#The_filter]]) |
| No sound at all | Options › Audio: **Music** and **Effects** are both Off |

## Saves and runs

| Symptom | What to do |
| --- | --- |
| CONTINUE begins earlier than where the game was left | A quit in a battle or a talk, or a soft reset, saves nothing: the run goes on from its last checkpoint ([[Saves#When_a_run_is_saved]]) |
| The saves are gone after a reinstall on a phone or tablet | In SAVES or on the ROMs screen, choose the folder the ROMs were in again: the game finds its copy and offers it back ([[Saves#What_survives_an_uninstall]]) |
| An import is refused | The file is from a newer version, is damaged, or its run needs BN5's ROM. The saves here are kept ([[Saves#Import_and_Undo]]) |
| The wrong saves were imported | START on SAVES: **UNDO IMPORT** |
| "Not saving: savedata could not be put back." | An import was cut short and the game writes no saves over the ones waiting in the data folder. The saves beside it are whole: report it ([[Reporting_bugs]]) |
| A run should be given up | Delete `savedata/run.sav`; the profile is kept in `profile.sav` |

## Updates and online

| Symptom | What to do |
| --- | --- |
| The title says a version "was not installed" | The download or the installer failed and the old copy is as it was. The update box asks again, and A tries again ([[Updates#Safety]]) |
| The update box does not come back | Later was chosen for that version: SELECT on the title, or Options' **Update to** line there |
| Discord shows nothing | The Discord app must be open on the same computer, with its Activity Privacy on; the game looks for it every 20 seconds ([[Discord_presence]]) |
| The Net Square cannot be reached, or the connection drops | [[Net_Square]] and [[Servers]] |

## Reporting a problem

The bug report's form on GitHub asks for three things: the version (the title's bottom left corner), the system, and the save, written by **SAVES › FILE › Export** on the title ([[Saves#By_file]]). With the save the developer can play the same run; it holds no ROM. Never attach a ROM. [[Reporting_bugs]] has the form and what else helps.

## See also

- [[Community]], for asking other players
