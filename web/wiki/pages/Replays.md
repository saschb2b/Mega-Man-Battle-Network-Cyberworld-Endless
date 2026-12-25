---
title: Replays
summary: Watch a saved battle in Navi Log, share it with another app or find the video on your device.
categories: Gameplay
sources: docs/GUIDE.md, docs/engine/emulation/battle-clips.md, docs/engine/nightly.md, docs/releases/v0.29.0.md, docs/releases/v0.29.1.md, src/core/replay_gallery.c, src/core/keymap.c, src/core/startup.c, src/core/start_switch.c, src/core/start_vita.c, src/core/start_ps4.c, src/core/backup.c, ios/Info.plist
redirects: Replay, Battle_clips, Battle_replays, Save_video
image: shots/navi-log-replays.png
caption: The Replays tab with a loss selected. On this device, File shows where the video is saved.
infobox:
  Screen: RESULT
  Action: SELECT · Save video
  File: `.mov` with stereo sound
  Since: {{v|0.29.0}}
---
**Replays** are videos of [[Battles|run battles]] you save on **RESULT**, win or lose. Open the **[[Navi_Log]]** from the title menu or your PET, then press **SELECT** or tap **Replays**. You can come back after closing the game.

## Watch and share

Use the direction pad to choose a clip. The newest comes first. **L** and **R** turn pages on either tab. On a keyboard the defaults are **Q** and **E** for pages and **R** or **Backspace** for **SELECT**.

Rest on a thumbnail to preview the battle without sound. You can also hover with a mouse or tap another clip to select it. Press **A** or tap the selected thumbnail to play from the beginning with sound. **A** pauses and resumes. **B** returns to the same clip.

* **Android, iPhone, iPad and Mac** — When **Share** appears beside the selected clip, press **START** and choose an app, such as Discord. Cancelling leaves the video in the gallery.
* **Other devices** — Press **START** for **File** to see the folder and filename. On Windows and Linux, press **A** to copy the path. Paste it into the file picker when attaching the video.

On [[Android]], sharing appears when an app can receive the video. You can also press **SELECT** again on RESULT to share immediately. The original stays in the app's private `files/data/replays/` folder. It won't appear in your phone's Gallery or the ROM folder. Share a copy before uninstalling the app.

**No Replays tab?** In version {{v|0.29.1}}, Android can only share while RESULT is open. If you already left, keep the app installed. A build with the Replays tab can open your earlier clips.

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
