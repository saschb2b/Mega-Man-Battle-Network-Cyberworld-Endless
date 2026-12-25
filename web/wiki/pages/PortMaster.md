---
title: PortMaster
summary: Cyberworld Endless as a PortMaster port, for handhelds whose firmware runs PortMaster (AmberELEC, ArkOS, Knulli, muOS, ROCKNIX and others): a folder in ports, the ROMs in its rom folder or beside ports.
categories: Systems
sources: docs/GUIDE.md, port/README.md, docs/code/platforms.md, docs/code/builds.md, docs/engine/updates.md
image: shots/portmaster.png
caption: The port's own screenshot: a battle at 640x480
infobox:
  Kind: Handheld
  File: `cyberworld-endless-portmaster.zip`
  Needs: A firmware that runs PortMaster: AmberELEC, ArkOS, Knulli, muOS, ROCKNIX and others
  ROMs: `ports/cyberworld/rom/`, or `gba/` and `nds/`
  Saves: `ports/cyberworld/savedata/`
  Online: All of it
  Updates: Installs them itself
  Since: {{v|0.1.0}}
---
The **PortMaster** port of Cyberworld Endless is for a handheld whose firmware runs PortMaster: AmberELEC, ArkOS, Knulli, muOS, ROCKNIX and others. It is the system the game was first made for, on a Retroid Nova and a Retroid Pocket Flip 2.

## Installing

1. Download `cyberworld-endless-portmaster.zip` from the [download page](site:download/) and unpack it.
2. Copy `cyberworld/` and `Cyberworld Endless.sh` into the handheld's `ports` folder, where PortMaster keeps its ports (on ROCKNIX, for one: `/storage/roms/ports/`).
3. Leave the ROMs in the `gba` and `nds` folders beside `ports` or copy them into `ports/cyberworld/rom/`. The game checks its own folder first, then those two. File names do not matter.
4. Refresh the game list and start **Cyberworld Endless**.

The first start records the game's boot once, which takes a few seconds. After that the game starts straight away.

## ROMs and saves

There is no [[ROMs_screen|ROMs screen]] here. The game looks for ROMs at startup. Where it lacks some, its ROM CHECK can copy them from a computer on the same network that has the game open: press A and answer Yes there ([[ROMs_screen#From_another_computer]]). The [[Saves|saves]] go to `ports/cyberworld/savedata/`, `settings.ini` is in `ports/cyberworld/`, and the last start's output is in `ports/cyberworld/log.txt`.

## Differences

The game fills the handheld's screen. Its 240x160 picture is scaled by a whole number where that fits well: 5x on a 1280x960 screen, 6x on a 1920x1080 one, with black borders round it. Where a whole number would leave it a quarter smaller or more than the screen allows, it fills the screen instead: on a 640x480 screen it is 640x427 rather than 480x320. Options' [[Display]] page has the other ways.

The handheld's buttons are the GBA's. Holding SELECT shows the layer's map, and SELECT with START quits ([[Controls]]).

The [[Anonymous_statistics|anonymous statistics]] are asked for only where the firmware has libcurl; without it the game never asks.

## Notes

- **Updates.** **Update now** downloads the new version, and the game ends. PortMaster's message asks to keep the device on while the launcher puts it in place; the saves and ROMs stay in the folder, and the game starts again. Switched off halfway, the next start puts the old version back. Where the launcher is older than 0.22.0's (a folder copied over by hand), the game puts the new version in place itself as it closes: start it again from the ports' list. A firmware without python3 gets a note naming the releases page ([[Updates]]).
- The port's binary is built against an old glibc, older than any firmware PortMaster serves has, so one zip serves them all.
- On a PC, a Mac or an Android device, take that system's own download ([[Installation]]).

## History

- {{v|0.1.0}}: the first version, a PortMaster launcher made for the Retroid Nova and the Retroid Pocket Flip 2.
- {{v|0.5.0}}: built for an older glibc than ArkOS, AmberELEC, muOS or Knulli have, where it had needed ROCKNIX's, and laid out as PortMaster's own ports are.
- {{v|0.7.0}}: named for every firmware that runs PortMaster; the file is `cyberworld-endless-portmaster.zip`.
- {{v|0.22.0}}: the port updates itself.
- {{v|0.29.0}}: The port also checks the `gba` folder next to `ports`.
- {{v|0.30.0}}: ROM CHECK copies the ROMs from a computer on the same network.
