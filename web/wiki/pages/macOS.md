---
title: macOS
summary: Cyberworld Endless on a Mac with macOS 11 or newer: one app for Apple silicon and Intel in a .dmg, opened once through Privacy & Security.
categories: Systems
sources: docs/GUIDE.md, macos/README.txt, docs/code/platforms.md, docs/code/builds.md, docs/engine/updates.md
redirects: Mac
infobox:
  Kind: Computer
  File: `cyberworld-endless-macos.dmg`
  Needs: macOS 11 or newer, Apple silicon or Intel
  ROMs: Chosen on the [[ROMs_screen|ROMs screen]]; copied to `~/Library/Application Support/cyberworld-endless/rom/`
  Saves: `~/Library/Application Support/cyberworld-endless/`
  Online: All of it
  Updates: By hand: the new `.dmg`
  Since: {{v|0.2.0}}
---
The **macOS** build of Cyberworld Endless is one app for Apple silicon and Intel Macs, macOS 11 and newer, in a `.dmg`. Apple has not notarized it, so the first start has to be allowed once in System Settings.

## Installing

1. Download `cyberworld-endless-macos.dmg` from the [download page](site:download/) and open it.
2. Drag **Cyberworld Endless** into Applications.
3. The first start is refused ("Apple could not verify..."). Open **System Settings > Privacy & Security**, scroll to Cyberworld Endless, choose **Open Anyway** and confirm. On macOS 14 and older, Control-click the app and choose **Open** instead.
4. The [[ROMs_screen|ROMs screen]] opens. A ROM in Downloads is in its slot already; otherwise choose the file in the Mac's own open panel, or drop it on the window.

## ROMs and saves

The ROMs' copies, the [[Saves|saves]], `settings.ini` and `keys.ini` are in `~/Library/Application Support/cyberworld-endless/`. Removing the app leaves that folder alone.

## Differences

The game opens in a window at the largest whole scale that fits; F11, Option+Return or Options' [[Display]] page switches to fullscreen. Command-Q quits.

The keyboard's layout is the one the PC builds share: W A S D or the arrows, J or X for A, K or Z for B, Q and E for L and R, Return for START, R or Delete for SELECT. Keys are positions, and `keys.ini` or Options' [[Controls]] changes them. Xbox, PlayStation and Switch controllers work, and others macOS knows.

With the Discord app open, friends see the run's progress ([[Discord_presence]]).

## Notes

- **Not notarized.** Notarizing takes a paid Apple developer account. The app is signed ad hoc, which is why macOS asks.
- **Updates.** The Mac's app does not look for a new version yet. A new release is the new `.dmg`, dragged over the old app; the saves stay ([[Updates]]).
- The app is built on a Mac by the project's CI, as the build needs Apple's SDK.

## History

- {{v|0.2.0}}: the first macOS build.
