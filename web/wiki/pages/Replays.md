---
title: Replays
summary: Save a battle clip on RESULT, find the .mov file on your device and share it. On Android, share before you leave the result.
categories: Gameplay
sources: docs/GUIDE.md, docs/engine/emulation/battle-clips.md, docs/engine/nightly.md, docs/releases/v0.29.0.md, src/core/startup.c, src/core/start_switch.c, src/core/start_vita.c, src/core/start_ps4.c, src/core/backup.c, ios/Info.plist
redirects: Replay, Battle_clips, Battle_replays, Save_video
image: shots/ui-result.png
caption: Save video on RESULT after a loss
infobox:
  Screen: RESULT
  Action: SELECT · Save video
  File: `.mov` with stereo sound
  Since: {{v|0.29.0}}
---
**Replays** are videos of [[Battles|run battles]] you save on **RESULT**, win or lose. On [[Android]], **share before leaving the result**. On other supported devices you can open the saved video later in the `replays` folder.

## Android

Press **SELECT** for **Save video**. Once the video is saved, press **SELECT** again to share it. Choose a messaging app to send it now, or a storage app to keep a copy for later. If you cancel the share sheet, you can open it again on the same result.

**Already left RESULT?** The movie is still in the app's private `files/data/replays/` folder. It won't appear in Gallery or the ROM folder. The game has no way to reopen that clip for sharing. Uninstalling the app deletes the private copy.

## Where to find a saved video

Look for a `.mov` file starting with `win-` or `loss-` followed by the date and time. Open the file to watch it or attach it to a message. The `replays` folder sits beside `savedata`. A [[Saves|save backup]] leaves the videos behind.

| Device | Default replay folder |
| --- | --- |
| [[PortMaster]] handhelds | `ports/cyberworld/replays/` |
| [[iPhone_and_iPad]] | Files → On My iPhone or On My iPad → Cyberworld → replays |
| [[Windows]] | `%LOCALAPPDATA%\cyberworld-endless\replays\` |
| [[macOS]] | `~/Library/Application Support/cyberworld-endless/replays/` |
| [[Linux]] | `~/.local/share/cyberworld-endless/replays/` |
| Flatpak, including [[Steam_Deck]] | `~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/cyberworld-endless/replays/` |
| [[Nintendo_Switch]] | `sdmc:/switch/cyberworld-endless/replays/` |
| [[PS_Vita]] | `ux0:data/cyberworld-endless/replays/` |
| [[PS4]] and [[PS5]] | `/data/cyberworld-endless/replays/` |

On a nightly build, look in `cyberworld-nightly` on PortMaster or `cyberworld-endless-nightly` on Windows and Linux. If you set a different data folder with `--data-dir`, open `replays` there.

## Saving a battle

Press **SELECT** for **Save video** on **RESULT**. After a [[Deletion|loss]], wait for the summary after GAME OVER. If you're on RECORDS, switch back to RESULT. The game shows your current [[Controls|button or key]] beside the action.

**B** cancels the export. You can try again while the result is open. If you leave without saving, the game discards the recording. Nothing uploads automatically.

The [[Browser]], [[New_3DS]] and [[PSP]] versions don't offer Save video. It is also unavailable in the [[Battle_Lab]], [[Virus_Battler]] and online [[NetBattles]].
