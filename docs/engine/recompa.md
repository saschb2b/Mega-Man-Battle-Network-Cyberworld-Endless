---
type: Feature
title: "Recompa"
description: "How Recompa, the Android catalog of native ports, lists the APK from recompa.json attached to each GitHub release: the name, what the game is, the required BN6, BN5 and BN4 ROMs checked by SHA-1 and saved for the ROMs screen's folder picker, and why it never goes on Google Play."
tags: [engine, platforms, launcher, release, android]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-21T15:49:33Z }
---

# Recompa

[Recompa](https://recompa.app) is an Android app, itself outside Google
Play, that finds, installs and updates native game ports from their GitHub
releases; the handhelds' counterpart of the desktop's
[RecompLauncher](recomplauncher.md). It took Cyberworld Endless in on its
own on 2026-11-11 as `mega-man-battle-network-cyberworld-endless`, from the
APK in the releases, guessing the rest: "Megaman Battle Network", a static
recompilation, BN5 and BN4 optional. What it shows and asks for now comes
from `recompa.json` at the repository's root, which the release workflow
attaches to every release beside the APK (`.github/workflows/release.yml`,
Checksums). Recompa reads the latest release's file every few hours; the
file's rules are its developer guide (https://recompa.app/recompa-agent.md)
and its schema (https://recompa.app/schema/recompa.json, which the file
names, so an editor checks it as it is written).

## What the player gets

- **The name and what it is**: Cyberworld Endless, a port of BN6 Cybeast
  Gregar on the GBA (`original_platform: gba`), of the type `emulator`
  (Recompa's "an emulator packaged for one game": BN6 runs in the built-in
  mGBA core, [Why an emulator](emulation/why-an-emulator.md)), with the second screen's map
  (`dual_screen`, android/README.md, The second screen).
- **The APK**: `cyberworld-endless.apk` alone (`asset_pattern`), signed with
  the release key: Recompa pins the first signer it saw (android/README.md,
  Signing) and warns players when it changes.
- **The ROMs**: BN6 Cybeast Gregar (USA), BN5 Double Team DS (USA) and BN4
  Red Sun or Blue Moon (USA), each accepted only by the SHA-1 of the whole
  file that `src/core/rom.c` pins (`ROM_BN6_GREGAR_US`, `XROM_BN5_DS_US`,
  BN4's two editions), the same dumps the game and
  [RecompLauncher](recomplauncher.md) take. Recompa checks the player's
  copies and saves them where the player says (`in_app_picker`); the
  game's ROMs screen then takes the folder they were saved in, all three
  at once, as for any folder (android/README.md).

The game needs nothing of Recompa's: no SDK (its library wants Android 7,
the game runs from 5), and the game's own update still works beside
Recompa's, as both install the same signed APK from the same release.

## Why not Google Play

Considered on 2026-12-21 with the owner and set aside. Every recomp and
decomp port that needs the original game ships its Android build outside
Play (Gen1Recomp, Zelda64Recomp-Android, Goemon64Recomp-Android,
UnleashedRecomp-Android), and Recompa is not on Play either. A listing
would name a Capcom game and show its frames, a takedown there counts
against the whole developer account, Play's reviewers cannot get past the
ROMs screen without the ROM, and Play forbids the game's own updater
([The game's own updates](updates.md)).
