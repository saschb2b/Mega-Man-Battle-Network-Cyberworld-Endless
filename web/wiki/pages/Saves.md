---
title: Saves
summary: When Cyberworld Endless saves a run and what a quit keeps, where the saves are, and how they move between systems through the title's SAVES screen: a .cwsave file, a ten-digit code, or cloud saves, with both saves shown before anything is replaced and Undo after.
categories: Setup
sources: docs/releases/v0.27.0.md, docs/releases/v0.26.0.md, docs/GUIDE.md, docs/engine/saves.md, docs/engine/saves-screens.md, docs/code/screens.md, docs/releases/v0.9.0.md, src/director/director_save.c
redirects: Save, Cloud_saves
image: shots/saves-page-file.png
caption: SAVES' FILE page
infobox:
  A run is saved: On arriving on a layer, at a guardian's door, as Guardian Data appears, with the PET's Save, at a quit
  Screen: Options → Game → Saves at the title, or L (Q on a keyboard)
  Ways to move: CLOUD, CODE, FILE
  File: `cyberworld-endless.cwsave`
  Holds: The profile, the records, the current run; no ROM
  Since: {{v|0.12.0}}
---
**Saves** in Cyberworld Endless are the run in progress and the profile it belongs to. A run is saved by itself as it goes, CONTINUE on the title takes it up where it was saved, and the title's **SAVES** screen moves everything to another system, by a file, by a code or through cloud saves.

## When a run is saved

![The Data Capsule says "Run saved" as MegaMan arrives on layer 3](shots/layer-saved.png)

The run is saved:

- each time MegaMan arrives on a [[Layers|layer]];
- as he steps into a [[Guardians|guardian]]'s arena, so a fight that is lost to a quit begins again at its door;
- as the guardian's Guardian Data appears;
- with **Save** in the [[PET]], where MegaMan stands;
- at a quit, or Options' Return to title, while MegaMan is free to move on a layer.

CONTINUE on the title brings the run back to where it was saved. "Run saved" shows at the top of the screen each time, in the [[Data_Capsule]]. A quit in a battle, a talk or a guardian's scene saves nothing new, and the quit prompt says which it is: CONTINUE then begins at the checkpoint before. The same holds for the soft reset, A+B+Select+Start, which never saves ([[Controls#Soft_reset]]).

When MegaMan is [[Deletion|deleted]] the run is over. The profile stays: the best depth, the records and everything a run opens ([[Profiles]], [[Unlocks]]).

## Where saves are kept

Saves live in `savedata/` in the game's data folder:

| System | Data folder |
| --- | --- |
| [[Windows]] | `%LOCALAPPDATA%\cyberworld-endless\` |
| [[macOS]] | `~/Library/Application Support/cyberworld-endless/` |
| [[Linux]] | `~/.local/share/cyberworld-endless/` (the Flatpak's under `~/.var/app/`) |
| [[PortMaster]] handhelds | `ports/cyberworld/` |
| [[Android]], [[iPhone_and_iPad]] | The app's own storage, with a copy in a folder of the player's (below) |
| [[Browser]] | The browser's own storage (IndexedDB) |

The consoles keep them in the game's folder on the card or drive ([[Installation]]). The data folder also holds `settings.ini`, the controls' files and `log.txt`.

To give up a run without playing it out, delete `savedata/run.sav`; the best depth is kept in `profile.sav`.

## What survives an uninstall

On a PC or a Mac, uninstalling leaves the data folder alone, and a reinstall finds the saves there.

On Android, an iPhone or an iPad, uninstalling deletes the app's files. So the app keeps a copy, `cyberworld-endless.cwsave`, in the ROM folder or a folder chosen in SAVES, renewed a few seconds after each save. After a reinstall, choose that folder again: the game finds the copy and offers it back ([[#The_automatic_copy]]).

In the browser, the saves last as long as the site's storage does: **Forget all** in the player's menu, or clearing the site's data, removes them. **Save backup** there exports the file first.

## The SAVES screen

Press L on the title (Q on a keyboard) to open **SAVES**. It opens over the title or the [[ROMs_screen|ROMs screen]], never in a run: from a run, [[Options]]' Return to title leads there. It has three pages, **CLOUD**, **CODE** and **FILE**, turned with L and R or a tap on their tabs, each a short list with a box that says what the line under the cursor does. A strip under the tabs names THIS DEVICE's run and record.

Whichever way saves come in, three things hold:

- Both saves are shown side by side first, and this device's are kept unless **USE THOSE** is chosen.
- START (**START:UNDO IMPORT** on the band, after a Yes) brings back what an import replaced.
- Runs from two devices are never merged: one side's saves are taken whole.

Where a system has only the file (the [[PSP]]), SAVES shows the FILE page alone.

## What travels

A save file holds the progress and nothing else:

| Travels | Stays on each device |
| --- | --- |
| The profile: runs, records, unlocks and the [[Library]] | Controls, keys and the touch layout |
| The [[Rival|rival]]'s and the guardians' records, and what [[Lan's_friends|Lan's friends]] remember | Screen settings and the volumes |
| The current run and its checkpoint | The answer to the statistics' question |
| The week's [[DeepNet]] dive | SAVES' own settings: the copy's switch and folder |

No ROM is ever in it, and the other device needs its own.

## By file

![Both saves side by side before anything changes](shots/saves-compare.png)

**FILE › Export** writes everything to one file, `cyberworld-endless.cwsave`. Copy it to the other device, start the game there with your own ROM and choose **FILE › Import**. A `.cwsave` dropped on a desktop's window opens the same comparison. In the browser, **Save backup** in the player's menu opens SAVES over the title, and **Load backup** opens it with the file chooser.

## By code

To move saves once without a file, choose **CODE › Send**: the game puts that same file on its server and shows a ten-digit code. On the other device, within 15 minutes, choose **CODE › Receive** and type the code, with the keys on the screen or a keyboard's digits. A code works once. The file is locked with the code before it leaves, so the server cannot read it, and it is gone once received or after its 15 minutes.

## Cloud saves

To keep saves synced for good, as Steam Cloud does, choose **CLOUD › Turn on** on one device, then **Add a device** there, and type its code under **CLOUD › Link with a code** on each other one. There is no account. From then on each device fetches the newest saves as the game starts (the title waits a moment for it) and sends its own a few seconds after every save and as it closes.

Only where two devices both played since they last synced does the game ask which saves to keep, with the same comparison. The saves are sealed on the device, so the server cannot read them. Cloud saves nobody fetches or sends for 180 days are deleted. **Unlink this device** stops it on one device; **Delete cloud saves** removes them from the server, and each device keeps its own.

Every system with the [[Net_Square]] sends, receives and syncs, the browser too. It needs a connection to the official server, and nothing else of the player's goes with it.

## Import and Undo

The comparison shows THIS DEVICE beside THE FILE, THE CODE or THE CLOUD, whatever brought the saves: each side's run, area, runs and best, and the system and date it was last played on. The cursor starts on the side with more progress. **KEEP THESE** changes nothing; **USE THOSE** replaces this device's saves, and the result says what came in and what Undo brings back, with **CONTINUE** where that run can go on.

**UNDO IMPORT** swaps the two back, and again swaps them forward. What an earlier Undo held is kept too, as `saves-replaced-1.cwsave` to `-3` in the data folder. An import is put in place in steps that a power cut cannot leave half done: at the next start the game puts back whichever saves were whole.

A file that cannot be used is refused before anything changes, with one reason and "Your saves are kept.":

| Refused | What to do |
| --- | --- |
| A file from a newer version of the game | [[Updates|Update]] the game on this device first |
| A damaged file | Export it again on the other device |
| A run that needs BN5 where BN5's ROM is missing | Add [[Battle_Network_5]]'s ROM here first |

## The automatic copy

**FILE › Auto-copy** keeps `cyberworld-endless.cwsave` up to date in a folder, written three seconds after the game last saved and as the app goes to the background or quits.

| System | The copy | Its folder |
| --- | --- | --- |
| Android, iPhone, iPad | On as it comes | The ROM folder, or one chosen with **FILE › Folder** |
| A PC or a Mac | Off as it comes | Downloads, or a chosen folder |
| A PortMaster handheld, the [[New_3DS]] | Off as it comes | The data folder |
| The browser | None: it exports by download | |

It never writes over a file another device left there. Such a file opens the comparison once, over the title or the ROMs screen, and the answer is kept for that folder, so it does not reopen at every start. A copy that fails is tried again at the next save, and the FILE page says so.

## History

- {{v|0.9.0}}: the run saves at a guardian's door.
- {{v|0.11.0}}: a copy of the saves in the ROM folder on a phone, offered back after a reinstall.
- {{v|0.12.0}}: SAVES on the title: export, import, the comparison and Undo, on every system.
- {{v|0.22.0}}: sending by code, cloud saves, and the pages CLOUD, CODE and FILE.
- {{v|0.22.1}}: Options' Return to title, the way to SAVES from a run.
- {{v|0.26.0}}: a save interrupted by a sudden shutdown can be recovered.
- {{v|0.27.0}}: Saves is on the title’s Options → Game page. L still opens it directly.

## Gallery

![The CLOUD page](shots/saves-page-cloud.png)
![The CODE page](shots/saves-page-code.png)
![A code to type on the other device](shots/saves-code.png)
![An import's result](shots/saves-result.png)
![Save in the PET](shots/pet-save.png)
