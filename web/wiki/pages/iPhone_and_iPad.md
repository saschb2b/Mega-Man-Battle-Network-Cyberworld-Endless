---
title: iPhone and iPad
summary: Cyberworld Endless on an iPhone or iPad with iOS 14 or newer: installed through SideStore or AltStore Classic with the player's own Apple ID, the ROMs picked in Files.
categories: Systems
sources: docs/GUIDE.md, ios/README.md, docs/code/platforms.md, docs/engine/updates.md
redirects: iOS, iPhone, iPad
image: shots/phone-upright.png
caption: The game's touch controls under the picture, the phone held upright
infobox:
  Kind: Phone or tablet
  File: SideStore's or AltStore Classic's source, `altstore-source.json`; or `cyberworld-endless.ipa`
  Needs: iOS 14 or newer; SideStore or AltStore Classic, set up once with a computer
  ROMs: A folder picked in Files on the [[ROMs_screen|ROMs screen]], or **On My iPhone › Cyberworld**
  Saves: **On My iPhone › Cyberworld**; a copy, `cyberworld-endless.cwsave`, in the ROM folder
  Online: All of it
  Updates: Through SideStore or AltStore
  Since: {{v|0.7.0}}
---
The **iPhone and iPad** app of Cyberworld Endless runs on iOS 14 and newer, on every iPhone since the iPhone 6s and every iPad since the fifth. Apple's App Store has no place for a game that runs on a ROM, so it is installed through SideStore or AltStore Classic, with the player's own Apple ID.

## Installing

1. Set up [SideStore](https://sidestore.io) once, with a computer: [iloader](https://iloader.app) (Windows, macOS or Linux) installs it over a USB cable, then the LocalDevVPN app on the phone lets SideStore install and renew apps by itself ([SideStore's guide](https://docs.sidestore.io/docs/installation/install)). On iOS 16 and newer, turn on Developer Mode too. AltStore Classic works the same way, with AltServer on a Windows PC or a Mac.
2. In SideStore, open **Sources**, tap **+** and add `https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest/download/altstore-source.json`. On the phone, the [download page](site:download/#ios) has buttons that do it.
3. Install **Cyberworld Endless** from the source.
4. Start it: the [[ROMs_screen|ROMs screen]] opens. Tap BN6's slot and pick the folder the ROMs are in, in Files.

Not AltStore PAL, the EU's App Marketplace edition: it installs only apps Apple has notarized, and refuses the source ("missing a marketplaceID").

## ROMs and saves

The app opens only the `.gba` files of the folder picked (and of the folders directly in it), copies BN6's and, if they are there, BN5's and BN4's in, each checked by its SHA-1, and names every other `.gba` with why it was refused. It looks in the folder again at each start, so BN5 or BN4 put there later comes in by itself. A file in iCloud Drive that is not on the phone yet is downloaded first; in a big folder, download BN6's in Files beforehand. **FILES INSTEAD** picks the files themselves, several at once. Or put the ROMs in Files, **On My iPhone › Cyberworld**, under any file name.

**On My iPhone › Cyberworld** is the app's own folder: it holds the ROMs' copies, the saves, `settings.ini`, `keys.ini` and `touch.ini`, and the saves can be copied off there. Deleting the app deletes it. So the game keeps a copy of the saves, `cyberworld-endless.cwsave`, in the ROM folder or in a folder chosen with **SAVES › FILE › Folder**. After a reinstall, choose that folder again and the game offers the copy back ([[Saves]]).

## Differences

The game draws its touch controls round the picture, clear of the notch and the home indicator, with a tick under the thumb; turning the phone moves them under the picture or beside it. A controller works too (MFi, Xbox, PlayStation) and rumbles, without a DualSense's trigger effects ([[Controls]]).

Sent to the background, the app keeps the run where MegaMan stands.

## Notes

- **Seven days.** With a free Apple ID an app lasts seven days. SideStore and AltStore renew it by themselves, and offer each new version the source lists; the game does not look for updates itself here ([[Updates]]).
- `cyberworld-endless.ipa` on the releases page is the app alone, for another installer. It is signed ad hoc: the installer signs it again.
- The app was built and started in the iOS Simulator, not yet on an iPhone. Reports are welcome ([[Reporting_bugs]]).

## History

- {{v|0.7.0}}: the first iPhone and iPad app.
- {{v|0.8.0}}: SideStore named first, as AltStore PAL refuses the source.
