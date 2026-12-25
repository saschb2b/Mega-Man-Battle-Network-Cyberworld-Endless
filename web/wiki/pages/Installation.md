---
title: Installation
summary: How Cyberworld Endless gets onto each of its fourteen systems: the file to take, where the ROMs go and what differs.
categories: Systems, Setup
sources: docs/GUIDE.md, docs/code/platforms.md, docs/code/builds.md, docs/engine/updates.md, web/download/index.html
redirects: Install
hatnote: For the ROM files themselves, see [[ROMs]]. For building the game from its source, see [[Building]].
---
**Installation** differs by system: Cyberworld Endless runs on fourteen of them, each with a download of its own, and every one needs the player's own [[ROMs]] of BN6 Cybeast Gregar, BN5 Double Team DS and BN4 Red Sun or Blue Moon. This page lists them by kind; each system's page has its steps.

![The ROMs screen, a computer's first start](shots/launcher-desktop.png)

## What every install needs

- **The system's file.** Every release carries all of them on its [releases page](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases). The site's [download page](site:download/) leads with the system it is visited from and lists every other. All of them are free.
- **The ROMs.** Bring unmodified copies of BN6 Cybeast Gregar, [[Battle_Network_5|BN5 Double Team DS]] and [[Battle_Network_4|BN4 Red Sun or Blue Moon]], each from the USA or Japan. File names do not matter. The game checks the contents. A computer that has them can hand them to an Android device, a PortMaster handheld or another computer on the same network ([[ROMs_screen#From_another_computer]]).
- **Custom firmware on the consoles.** A game that runs and patches another game's ROM cannot be a signed title, so on Nintendo's and Sony's systems homebrew is the only way.

A computer, a phone or a tablet opens on the [[ROMs_screen|ROMs screen]] at its first start, where the files are chosen. A handheld or a console has a folder the ROMs are copied into, and also looks where its players keep GBA and DS games.

## Computers

| System | File | The ROMs | What differs |
| --- | --- | --- | --- |
| [[Windows]] 10 or 11, 64-bit | `cyberworld-endless-windows-x64-setup.exe` (installer) or `cyberworld-endless-windows-x64.zip` | The ROMs screen; found in Downloads | Not signed: **More info**, **Run anyway**. The installer's copy updates itself |
| [[macOS]] 11 or newer | `cyberworld-endless-macos.dmg` | The ROMs screen; found in Downloads | Not notarized: **Open Anyway** in System Settings |
| [[Linux]], x86-64 | `cyberworld-endless-x86_64.AppImage`, `cyberworld-endless.flatpak`, `cyberworld-endless_amd64.deb` or `cyberworld-endless-linux-x86_64.tar.gz` | The ROMs screen; found in Downloads and in EmuDeck's and RetroDECK's folders | The AppImage updates itself; `--add-to-steam` |

## Handhelds

| System | File | The ROMs | What differs |
| --- | --- | --- | --- |
| [[Steam_Deck]] | `cyberworld-endless.flatpak` | EmuDeck's or RetroDECK's folders, or Downloads | Added to Steam with one command; 5x in Gaming Mode |
| A handheld with [[PortMaster]] (AmberELEC, ArkOS, Knulli, muOS, ROCKNIX and more) | `cyberworld-endless-portmaster.zip` | `ports/cyberworld/rom/`, or `gba/` and `nds/` | Fills the screen; updates itself |
| [[New_3DS]], New 3DS XL, New 2DS XL (Luma3DS) | `cyberworld-endless.cia`, a HOME Menu title FBI installs from a QR code, or `cyberworld-endless.3dsx` for the Homebrew Launcher | `sdmc:/3ds/cyberworld-endless/rom/` | The bottom screen is the PET; 3D depth; no [[NetBattles]] |
| [[Nintendo_Switch]] (Atmosphère) | `cyberworld-endless.nro` | `sdmc:/switch/cyberworld-endless/rom/` | Started from the Homebrew Menu, opened over a game |
| [[PS_Vita]], PS TV (HENkaku or h-encore) | `cyberworld-endless.vpk` | `ux0:data/cyberworld-endless/rom/` | Closing it ends it at once |
| [[PSP]]-2000 or later (6.61 PRO or ARK-4) | `cyberworld-endless-psp.zip` | `PSP/GAME/cyberworld-endless/rom/` | Offline; another GBA core |

## Consoles

| System | File | The ROMs | What differs |
| --- | --- | --- | --- |
| [[PS4]] (GoldHEN) | `cyberworld-endless.pkg` | `/data/cyberworld-endless/rom/` or a USB drive | Sends no statistics; does not look for updates |
| [[PS5]] (jailbroken, ShadowMountPlus) | `cyberworld-endless-ps5.zip` | `/data/cyberworld-endless/rom/` or a USB drive | A native app; the touchpad is SELECT |

## Phones and tablets

| System | File | The ROMs | What differs |
| --- | --- | --- | --- |
| [[Android]] 5 or newer | `cyberworld-endless.apk` | The ROMs screen: the folder the ROMs are in | Touch controls, the PET on a second screen and updates from the download page |
| [[iPhone_and_iPad]], iOS 14 or newer | SideStore's or AltStore Classic's source, `altstore-source.json`; or `cyberworld-endless.ipa` | The ROMs screen: a folder in Files | Installed with the player's own Apple ID, renewed every seven days |

## Browser

| System | File | The ROMs | What differs |
| --- | --- | --- | --- |
| A current [[Browser|browser]], a phone's too | None: [the player](site:play/) | The player's cartridge slots; kept in the browser's storage | Nothing to install; never uploads anything |

## Online, saves and updates by system

Every system goes online to the [[Net_Square]] but the PSP; NetBattles run on all of those but the New 3DS. Every system with the Net Square also sends, receives and syncs [[Saves|saves]].

| System | Online | Saves live in | A new version |
| --- | --- | --- | --- |
| Windows | All of it | `%LOCALAPPDATA%\cyberworld-endless\` | The installer's copy installs it; the zip's opens the download page |
| macOS | All of it | `~/Library/Application Support/cyberworld-endless/` | By hand: the new `.dmg` |
| Linux | All of it | `~/.local/share/cyberworld-endless/` | The AppImage installs it; the others open the download page |
| Steam Deck | All of it | The Flatpak's own data folder | As on Linux |
| PortMaster | All of it | `ports/cyberworld/savedata/` | Installs it |
| New 3DS | All but NetBattles | `sdmc:/3ds/cyberworld-endless/` | The `.3dsx` installs it; the CIA shows a QR code |
| Nintendo Switch | All of it | `sdmc:/switch/cyberworld-endless/` | Installs it |
| PS Vita | All of it | `ux0:data/cyberworld-endless/` | Shows a QR code to the release |
| PSP | None | Beside the EBOOT | By hand: the new zip over the old folder |
| PS4 | All of it | `/data/cyberworld-endless/` | By hand: the new package |
| PS5 | All of it | `/data/cyberworld-endless/` | Names Prospero Store |
| Android | All of it | The app's own storage, a copy in the ROM folder | Opens the download page |
| iPhone and iPad | All of it | Files, **On My iPhone › Cyberworld**, a copy in the ROM folder | Through SideStore or AltStore |
| Browser | All of it | The browser's own storage | Nothing to do: the page is the newest |

[[Updates]] says how the game learns of a new version and what **Update now** does.

## Touch screens

On a touch screen (a phone, a tablet, the browser on either, a PS Vita) the game draws its own D-pad and buttons round the picture, sized for a thumb, with a MENU button that sizes and moves them. A controller or a keyboard puts them away until the screen is touched again. [[Controls]] has the rest.

## Notes

- A file's older names: the PortMaster port was `cyberworld-endless-rocknix-portmaster.zip` up to 0.6.0 and `cyberworld.zip` up to 0.4.0, when the Windows installer was `cyberworld-endless-setup-x64.exe` and the site's files `cyberworld-endless-web.zip`.
- `cyberworld-endless-website.zip` on the releases page is the site and its player as files, for hosting them oneself. Playing needs none of it.
- The game is not built for an old 3DS or 2DS, a PSP-1000 or the Nintendo DS: the first two lack the speed or the memory, the DS both.
- The same save works on every system: a run begun on one continues on another ([[Saves]]).
- If the game finds no ROM or refuses a file, [[Troubleshooting]] has the messages and what they mean.

## History

- {{v|0.1.0}}: handhelds with PortMaster, the Linux PC (an archive, an AppImage, a `.deb`, a Flatpak for the Steam Deck) and the browser.
- {{v|0.2.0}}: Windows and macOS; the game adds itself to Steam with its artwork.
- {{v|0.3.0}}: Android.
- {{v|0.4.0}}: the New 3DS, as a `.3dsx` and a CIA.
- {{v|0.7.0}}: the iPhone and iPad; the PortMaster port named for every firmware that runs PortMaster.
- {{v|0.18.0}}: the Nintendo Switch, the PS Vita, the PS4 and the PS5.
- {{v|0.22.0}}: the PSP; the game looks for new versions and, where it can, installs them itself.
