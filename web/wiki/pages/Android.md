---
title: Android
summary: Cyberworld Endless on an Android phone, tablet or handheld: one APK, the ROMs read from a folder the player chooses, touch controls or a controller, and update notices.
categories: Systems
sources: docs/GUIDE.md, android/README.md, docs/code/platforms.md, docs/engine/updates.md, docs/engine/recompa.md
image: shots/launcher-phone.png
caption: The ROMs screen on a phone, BN6 and BN5 in their slots
infobox:
  Kind: Phone, tablet or handheld
  File: `cyberworld-endless.apk`
  Needs: Android 5 or newer (arm64, 32-bit ARM or x86-64)
  ROMs: A folder chosen on the [[ROMs_screen|ROMs screen]]; copied into the app's own storage
  Saves: The app's own storage; a copy, `cyberworld-endless.cwsave`, in the ROM folder
  Online: All of it
  Updates: Download page, Recompa or Obtainium
  Since: {{v|0.3.0}}
---
The **Android** app of Cyberworld Endless is one APK for phones, tablets and Android handhelds, Android 5 and newer. It reads the ROMs from a folder the player chooses, plays by touch or with a controller, and on a handheld with a second screen shows the PET on it.

## Installing

1. Download `cyberworld-endless.apk` from the [download page](site:download/) on the device and open it. Android asks once to allow installs from the browser or file manager.
2. The first start opens the [[ROMs_screen|ROMs screen]]. Tap BN6's slot and choose the folder the ROMs are in, with Android's own folder picker. The app needs no storage permission for it.
3. The app opens the `.gba` and `.nds` files there and copies all three required ROMs into its own storage. It names any file it refuses, and why ("BN6 Cybeast Falzar, not Gregar").
4. **PLAY** starts the game.

Android 11 and later keep apps out of the Download folder itself. Put the ROMs in a folder inside it, such as Download/ROMs, or tap **ADD FILES** and pick BN6 and the others together (hold one to select more).

With the game open on a computer on the same network no file is needed: **COPY FROM** on the ROMs screen brings all three over ([[ROMs_screen#From_another_computer]]).

[Recompa](https://recompa.app) and [Obtainium](https://obtainium.imranr.dev), two Android apps that install other apps from their releases, install it too, and then each new version from the game's GitHub releases, with no trip to the download page. Each keeps the saves, as an update from the download page does.

## ROMs and saves

The folder is looked in again at each start. R on the title opens the ROMs screen again, as does holding the app's icon and tapping **ROMs** (Android 7.1 and later). Nothing of the ROMs leaves the device.

Uninstalling the app deletes its own files, the saves among them. So the game keeps a copy, `cyberworld-endless.cwsave`, in the ROM folder or in a folder chosen with **SAVES › FILE › Folder**, written a few seconds after each save. After a reinstall, choose that folder again and the game offers the copy back. It never writes over a file another device left there without asking. Android's own backup, where it is turned on, keeps the saves and settings too, never the ROMs. [[Saves]] has the rest.

For [[Replays|battle videos]], press **SELECT** again on **RESULT** to share now or open **Navi Log → Replays** and press **START** to share later. Videos stay in private app storage and the save backup skips them.

## Differences

![The touch controls beside the picture, the phone on its side](shots/touch.png)

A handheld's own controls, a Bluetooth or USB controller (two Joy-Cons as one) and the touch screen all work. Without a controller the game draws its touch controls round the picture from the start: a D-pad, A, B, L, R, START and SELECT, under the picture when the phone is upright and beside it on its side. A controller's button puts them away, and a touch brings them back. Their **MENU** button sizes and moves them, and each way of holding the phone keeps its own arrangement ([[Controls]]). Back asks before it quits.

Held upright, a phone shows the picture as wide as its screen (1080x720 on a 1080-wide phone, rather than 960x640), wherever the controls keep their size; on its side the picture keeps its whole scale beside them ([[Display]]).

On a handheld with a second display, above all the AYN Thor, the lower screen is the PET beside the game, as on a [[New_3DS]]: the layer's map on the net, the whole folder in the folder editor, the chip under the cursor in a battle ([[Second_screen]]). A touch on it does nothing; the controls stay with the game. A phone without one plays as before.

## Notes

- **[[Updates]].** Choose **Open site** to open the official download page in your browser. Download the Android APK, open it and confirm the update. The game never needs permission to install apps. Installed with Recompa or Obtainium, the app gets the new version from them instead.
- The app asks for the internet permission for the [[Net_Square]], the [[Anonymous_statistics|anonymous statistics]] and the look for a new version.
- A controller does not rumble on Android yet.

## History

- {{v|0.3.0}}: the first Android app.
- {{v|0.9.0}}: Joy-Cons work; the AYN Thor's lower screen keeps the layer's map open.
- {{v|0.10.0}}: a second screen is the PET beside the game.
- {{v|0.22.0}}: the app updates itself.
- {{v|0.29.1}} brought **Open site** to Android in place of in-game installation.
- {{v|0.30.0}}: COPY FROM brings the ROMs over from a computer on the same network.

## Gallery

![A phone held upright: the picture over the controls](shots/phone-upright.png)
![The AYN Thor's lower screen in a battle](shots/second-thor.png)
