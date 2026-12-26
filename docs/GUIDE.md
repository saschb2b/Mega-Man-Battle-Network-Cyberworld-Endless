---
type: Player Guide
title: "The player's guide"
description: "The player's guide on GitHub: what you need, the install on each system, controls, a run in full, saving and moving saves, online play in the Net Square, screen, sound, the Jukebox, troubleshooting and building."
tags: [player]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-25T08:21:00Z }
---

# The player's guide

The [README](../README.md) shows the game on one page. This guide holds the
rest: what you need, the install on each system, the controls, a run in
full, saving, online play in the Net Square, the screen, the anonymous
statistics, troubleshooting and building the game yourself.

[What you need](#what-you-need) · [Install](#install) · [Playing](#playing) ·
[A run](#a-run) · [Getting stronger](#getting-stronger) ·
[What carries over](#what-carries-over) · [MegaMan's colours](#megamans-colours) · [Saving and losing](#saving-and-losing) ·
[Saving a battle clip](#saving-a-battle-clip) · [Moving saves between devices](#moving-saves-between-devices) · [Online](#online-the-net-square) · [Screen](#screen) · [Updates](#updates) · [Discord](#discord) · [Anonymous statistics](#anonymous-statistics) ·
[Troubleshooting](#troubleshooting) · [Building](#building)

## What you need

Bring **three unmodified ROMs** from your own cartridges. You need
**BN6 Cybeast Gregar** (`.gba`), **BN5 Double Team DS** (`.nds`) and
either **BN4 Red Sun** or **Blue Moon** (`.gba`). Each can be the USA or
the Japanese version, in any mix.

| Slot | USA | Japan |
| --- | --- | --- |
| BN6 | Mega Man Battle Network 6: Cybeast Gregar, SHA-1 `89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6` | ロックマンエグゼ6 電脳獣グレイガ, SHA-1 `48472efa4657db47cd3b6d146d9fe9fe730c4439` |
| BN5 | Mega Man Battle Network 5: Double Team DS, SHA-1 `251ac54ed93e680a64b2fc51f2b806d6b768acfc` | ロックマンエグゼ5 DS ツインリーダーズ, SHA-1 `91c0e8cbab2b1887e73f9f0275514965f51f29b8` |
| BN4 | Mega Man Battle Network 4: Red Sun, SHA-1 `a97e96a7da03abd70f7953328e511b9fa29179f1` | ロックマンエグゼ4 トーナメント レッドサン, SHA-1 `7efe1b77c39b58e1400af5392bec313003fa7861` |
| or | Mega Man Battle Network 4: Blue Moon, SHA-1 `5e017c803ddc768efb8010314b46bc17e9757f71` | ロックマンエグゼ4 トーナメント ブルームーン, SHA-1 `c4302ada1ff652c740dff51df6dec801fd5b7854` |

**With Japanese cartridges** a run is the same one: a seed gives one net,
with the same viruses, chips and shops. What the games say themselves is as
your cartridge has it, so names, dialogue and menus are Japanese. The lines
Cyberworld Endless adds are English for now. A saved run needs the BN6
cartridge it began with, records and unlocks count with both. Online you
share the Square, trades and dives with everyone. A NetBattle needs two
players whose three cartridges come from the same regions.

- A handheld with PortMaster installed (AmberELEC, ArkOS, Knulli, muOS,
  ROCKNIX and others), a Steam Deck, an
  x86-64 Linux PC (glibc 2.34 or newer: Ubuntu 22.04, Debian 12, Fedora 35
  and later), a 64-bit Windows 10 or 11 PC, a Mac with macOS 11 or newer
  (Apple silicon or Intel), an Android 5 or newer phone, tablet or
  handheld, a New 3DS, New 3DS XL or New 2DS XL with custom firmware
  (Luma3DS) and FBI, a Switch with custom firmware (Atmosphère), a
  PlayStation Vita or PlayStation TV with custom firmware (HENkaku or
  h-encore) and VitaShell, a PSP-2000, PSP-3000, PSP Go or PSP Street with
  custom firmware (6.61 PRO or ARK-4), a PS4 with GoldHEN, a jailbroken PS5 with
  ShadowMountPlus, or a current browser.
- **Mega Man Battle Network 6: Cybeast Gregar** as an unmodified `.gba`
  file, dumped from your own cartridge. Cybeast Falzar, the European version
  and the Legacy Collection's do not work yet.
- **Mega Man Battle Network 5: Double Team DS**, or Twin Leaders DS from
  Japan, an unmodified 32 MiB `.nds`. The one cartridge
  supplies both teams. If you used Team Colonel before, add the DS file
  before starting the game. Keep your saves. Its [music](multirom/music.md)
  plays as on a DS and includes five alternate battle themes. Double Team DS also supplies
  sound effects. If you like the GBA's music better, Team Colonel or Team
  ProtoMan can [play it beside the DS file](#bn5s-music-from-the-gba).
  BN5's net areas then turn up
  in runs, in place of the BN6 areas they resemble (ACDC Area, Oran
  Area, SciLab, End Area, its Undernet and Nebula Area), each in about
  half the runs that come there, in BN5's own tiles, music and
  bystanders, their random battles BN5's own, fought in BN6's engine
  (every Cross and chip of the run works there). In half the runs a Navi
  of BN5's guards such an area (KnightMan, ShadowMan, NumberMan,
  TomahawkMan, ToadMan, Colonel). From act 2 a coin of the run's seed
  puts his Team ProtoMan partner in his place: MagnetMan for KnightMan,
  GyroMan for ShadowMan, SearchMan for NumberMan, NapalmMan for
  TomahawkMan, Meddy for ToadMan, and DarkProto, BN5's ProtoMan, for
  Colonel in the Undernet. The five partners appear in their own bodies and
  speak with their own portraits. Both teams leave their Navi chips,
  V1 in acts 1 to 3 and SP from act 4. Win with dark power and a Navi
  leaves his DS chip instead. So does the Darkloid of a dark layer. BN5's
  DS chips only work after a DarkChip in the same battle, and nothing else
  hands them out.
  The Undernet's and
  the Graveyard's acts draw their guardians from both games' Navis, all
  twelve of these and BN5's LarkMan and GridMan among them there. Beaten
  in a SOUL BN5 run ([MegaMan's form](#what-carries-over)), one of the
  twelve gives his Soul, which MegaMan can UNITE with in every battle
  after: Team Colonel's six, and GyroSoul, SearchSoul with its
  SHUFFLE on the Custom screen, NapalmSoul, MagnetSoul, MeddySoul with
  her capsules there, and ProtoSoul. LarkMan and GridMan have no Soul to
  give. Each act of
  a run is about one virus family, named on the act's card ("BombCorn
  signal"): its first layer meets it alone, the second beside a partner,
  the third in a battle built around it, and that family can be BN5's
  in a BN6 area, more often the deeper the run. Such a battle pays from
  that family's own rewards. Half the chips their shops and
  Mystery Data hold are BN5's, which the Library lists on BN5's page, and its
  flames of darkness hold BN5's DarkChips, and BlakWing or DjangoDS once you
  carry one. You can collect its songs for the
  [Jukebox](#the-jukebox).
- **Mega Man Battle Network 4: Red Sun or Blue Moon**.
  Use one unmodified cartridge dump. Both editions fill the same BN4 slot
  and unlock the same content. BN4's five net areas
  then turn up in runs, in place of the BN6 areas they
  resemble (ACDC Area, Town Area, Park Area, the net of far countries and
  its Undernet), each in about half the runs that come there (a quarter
  where BN5 has an area there too), in BN4's own tiles, music and battle
  backgrounds; their battles are BN6's. In half the runs a Navi of
  BN4's guards such an area (GutsMan or AquaMan in ACDC Area, FireMan or
  Roll in Town Area, WoodMan in Park Area, ThunderMan or WindMan in the
  net of far countries, SearchMan, JunkMan and LaserMan in the Undernet's and
  the Graveyard's acts), leaving Guardian Data as BN5's do. BN4's comps,
  homepages and Black Earth stand in for BN6's comps, homepages and the
  Graveyard the same way, with the BN6 area's guardians. Fifteen of BN4's
  virus families (Billy, Spikey, Shrimpy, Walla, Elmperor, CirKill,
  VolGear, Kilby, MagTect, Spidy, Boomer, Dharma, Weather, Moloko and
  Gaia) join the ones an act can be about, or stand beside its virus,
  in BN6's areas and in BN5's where BN5 is there too,
  MegaMan naming them as the older Net's the first time. Each pays from
  its own game's rewards. BN4 adds 139 chips to the ordinary reward pool.
  All 19 of its Program Advances can form, including DarkNeo in a NetBattle.
  A flame on a BN4 layer can offer one of ten more chips. Using dark power
  costs 20 max HP once per battle. If you use it to win against a BN4 Navi,
  his chip prize becomes the DS version. You can also collect songs for the
  [Jukebox](#the-jukebox). BN4 also brings tournaments. Now and then
  a Mr.Prog runs one off the way
  on a layer, three Navis in a row on BN4's own bracket, BN4's among
  them ([A run](#a-run)).

No download or page includes game data.

## Install

Every system has its own download on the [releases page](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases): pick
yours from the table. The project's
[download page](https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/download/)
leads with the system you visit it with, and lists every other. Each needs your own
ROMs ([What you need](#what-you-need)); none contains game data.

| You play on | Download | Steps |
| --- | --- | --- |
| Windows 10 or 11, 64-bit | `cyberworld-endless-windows-x64-setup.exe` (an installer) or `cyberworld-endless-windows-x64.zip` (a folder, nothing installed) | [On Windows](#on-windows) |
| A Mac, macOS 11 or newer | `cyberworld-endless-macos.dmg` | [On a Mac](#on-a-mac) |
| A Linux PC, x86-64 | `cyberworld-endless-x86_64.AppImage`, `cyberworld-endless.flatpak`, `cyberworld-endless_amd64.deb` or `cyberworld-endless-linux-x86_64.tar.gz` | [On a Linux PC](#on-a-linux-pc) |
| A Steam Deck | `cyberworld-endless.flatpak` | [On a Steam Deck](#on-a-steam-deck) |
| An Android phone, tablet or handheld | `cyberworld-endless.apk` | [On Android](#on-android) |
| An iPhone or iPad, iOS 14 or newer | through SideStore or AltStore Classic: its source, `altstore-source.json`; or `cyberworld-endless.ipa` | [On an iPhone or iPad](#on-an-iphone-or-ipad) |
| A handheld with PortMaster | `cyberworld-endless-portmaster.zip` | [On a PortMaster handheld](#on-a-portmaster-handheld) |
| A New 3DS, New 3DS XL or New 2DS XL | `cyberworld-endless.cia` (HOME Menu) or `cyberworld-endless.3dsx` (Homebrew Launcher) | [On a New 3DS](#on-a-new-3ds) |
| A Switch with custom firmware | `cyberworld-endless.nro` (Homebrew Menu) | [On a Switch](#on-a-switch) |
| A PS Vita or PS TV with custom firmware | `cyberworld-endless.vpk` (VitaShell) | [On a PS Vita](#on-a-ps-vita) |
| A PSP with custom firmware | `cyberworld-endless-psp.zip` (its `PSP/GAME` folder) | [On a PSP](#on-a-psp) |
| A PS4 with GoldHEN | `cyberworld-endless.pkg` (the Package Installer) | [On a PS4](#on-a-ps4) |
| A jailbroken PS5 | `cyberworld-endless-ps5.zip` (Prospero Store, or its folder in `/data/homebrew/`) | [On a PS5](#on-a-ps5) |
| A browser, a phone's too | nothing: [the player](https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/play/) | [In a browser](#in-a-browser) |

On Windows, Linux and a Mac, [RecompLauncher](https://recomplauncher.com/game/mega-man-battle-network-cyberworld-endless)
installs and updates the game for you: it asks for all three ROMs,
checks them and starts the game on the title,
keeping its saves and settings in the game's own folder there
([RecompLauncher](engine/recomplauncher.md)).

Releases up to 0.6.0 named the PortMaster port
`cyberworld-endless-rocknix-portmaster.zip`; up to 0.4.0 it was
`cyberworld.zip`, the Windows installer `cyberworld-endless-setup-x64.exe`
and the website's files `cyberworld-endless-web.zip`.

From 0.22.0 the game tells you on its title when a newer version is out,
and on Windows (the installer's copy), as an AppImage and on a PortMaster
handheld installs it itself with one press ([Updates](#updates)). 0.22.0
is the first that looks: install it by hand once, as before.

### The ROMs screen

Add the three ROMs together or one at a time, in any order. Each slot takes the first
verified ROM for that game. BN6 and BN4 stand there as Game Boy Advance cartridges and BN5 as a DS card.
A check mark means the file passed its SHA-1 check. File names do not matter.

On systems without a file picker, **ROM CHECK** shows which cartridges
are **READY** and which are **NEEDED**. Quit, copy the missing games into
the indicated folder and start again. If it names a different edition,
replace that file with one the slot shows, the USA or the Japanese version.

![Blue Moon in the BN4 slot beside Gregar and Double Team DS](screenshots/launcher-desktop.png)

- **PC or Mac.** Select **CHOOSE FILES**, click an empty slot, or drop
  files on the window. Selecting one supported game also finds the others
  beside it. **ADD FOLDER** or dropping a folder checks that folder and
  its immediate subfolders. Use an unmodified `.gba` or `.nds`, or one game per
  [ZIP file](engine/zipped-roms.md). The game keeps copies of the ROMs it
  finds outside its own folder and leaves your originals alone.
- **Steam Deck or Linux without a file chooser.** Put your files in
  Downloads. The screen checks again every few seconds, or use **SCAN
  AGAIN**. The desktop builds also check their own `rom` folder and common
  GBA and DS folders, including EmuDeck's and RetroDECK's. The games can be
  in different folders. On Linux the chooser uses `zenity` or `kdialog`.
- **Android, iPhone or iPad.** Choose **ADD FOLDER** to remember a folder
  for later starts, or **ADD FILES** to select several ROMs.
  Extract ZIPs first. On Android, use **ADD FILES** for ROMs directly in
  Download.

#### From another computer

If a computer on your network has all three ROMs and Cyberworld Endless
open, you don't need the files. Start the game on the other device and
wait a moment: **COPY FROM** and that computer's name appears on the ROMs
screen. Press it, answer **Yes** on the computer, and the missing ROMs come
over, checked. On a handheld's **ROM CHECK** press A.

- The question appears on the computer whatever you are doing there, and
  the game waits until you answer. Online it goes on behind the question.
- Linux, Windows and macOS share. They, Android and PortMaster handhelds
  can copy.
- The copy stays on your network, and every copy asks first. **STOP
  SHARING** on the computer's ROMs screen turns it off.
- Nothing appears? Both devices have to be on the same network, not a
  guest one. A firewall has to allow the game, or port 27913 for UDP and
  TCP. Windows asks at the first start: allow private networks.

If you add BN4 or BN5 first, it stays ready while you find BN6. A wrong
edition or damaged file leaves the good ones in place, and the slot it was
meant for says what's wrong with it. **PLAY** appears
when all three slots are ready. Each label is its game's own title picture,
read from your ROM.

Later starts go straight to the game. If a ROM is missing, the screen
opens again so you can replace it before starting or continuing a run.
To review the files, open **Options › Game › ROMs** or press R on the title screen.
On a desktop you can also drop ROMs or a folder directly on the title.
**DONE** returns you to the title.

The screen also says where your saves are kept. On a PC or a Mac that is
the data folder, which uninstalling leaves alone. On a phone or tablet,
where uninstalling the app deletes its files, it names the folder that
keeps a copy for a reinstall: the ROM folder you chose, or another chosen
with **SAVES › FILE › Folder** ([Moving saves between devices](#moving-saves-between-devices)).
ROMs chosen as files leave no folder for the copy until you choose one.

### On Windows

From the [releases](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases), for 64-bit Windows 10 and 11:

- **Installer:** `cyberworld-endless-windows-x64-setup.exe` installs the game for
  you alone (no administrator), adds it to the Start menu and, if you like,
  the desktop; Settings > Apps removes it again.
- **Zip:** `cyberworld-endless-windows-x64.zip` holds the same game in a
  folder: unpack it anywhere and run `cyberworld-endless.exe`.

The game is not signed, so Windows may say "Windows protected your PC" the
first time: **More info**, then **Run anyway**. The first start opens the
[ROMs screen](#the-roms-screen): a ROM in Downloads is in already, else
choose the file in Windows' file dialog or drop it on the window. The game
keeps a copy in `%LOCALAPPDATA%\cyberworld-endless\rom\`, where the saves
live too (uninstalling leaves them). It opens in a window at the largest whole
scale that fits; F11, Alt+Enter or Options' **Display** switches to
fullscreen, and the game opens as you left it. Keyboards and
controllers (Xbox, PlayStation, Switch) work as on Linux. Steam's own **Add
a Non-Steam Game** takes `cyberworld-endless.exe`.

### On a Mac

`cyberworld-endless-macos.dmg` from the [releases](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases) holds one app for Apple
silicon and Intel Macs, macOS 11 and newer: drag **Cyberworld Endless** into
Applications. Apple has not notarized it (that takes a paid developer
account), so the first start is refused: open **System Settings > Privacy &
Security**, choose **Open Anyway** beside Cyberworld Endless and confirm (on
macOS 14 and older, Control-click the app and choose **Open**). The first
start opens the [ROMs screen](#the-roms-screen) (a ROM in Downloads is in
already); the ROM's copy, the saves and `keys.ini` live in
`~/Library/Application Support/cyberworld-endless/`.

### On a Linux PC

Three ways from the [releases](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases), each with a menu entry and an icon you
can pin to the dock:

- **AppImage** (any distribution): download
  `cyberworld-endless-x86_64.AppImage`, make it executable (`chmod +x`, or
  the file's Properties) and start it. On the first start it offers to add
  itself to the application menu. It does not need libfuse2.
- **.deb** (Debian, Ubuntu, Mint, Pop!_OS): download
  `cyberworld-endless_amd64.deb` and open it with your software centre, or
  `sudo apt install ./cyberworld-endless_amd64.deb`. It appears in the menu
  as **Cyberworld Endless**; remove it like any other package.
- **Flatpak** (any distribution with Flatpak): download
  `cyberworld-endless.flatpak` and open it with your software centre, or
  `flatpak install --user cyberworld-endless.flatpak`.

The first start opens the [ROMs screen](#the-roms-screen): a ROM in
Downloads or in EmuDeck's and RetroDECK's folders is in already; else
choose the file (a file chooser when `zenity` or `kdialog` is installed)
or drop it on the window. The game keeps a copy in
`~/.local/share/cyberworld-endless/rom/` (the Flatpak's in
`~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/`), where your saves
also live. It opens in a window at the largest whole scale that fits; F11,
Alt+Enter or Options' **Display** switches to fullscreen, and the game
opens as you left it.

With Steam installed, the first start from the desktop offers to add the
game to Steam as well, with its library artwork; `--add-to-steam` does it
later (the AppImage: `./cyberworld-endless-x86_64.AppImage --add-to-steam`;
the Flatpak: see the Steam Deck steps below).

`cyberworld-endless-linux-x86_64.tar.gz` is the same game as a plain folder:
unpack it anywhere and run `./cyberworld-endless`; `./install.sh` adds it
to the menu. Its `README.md` has the keyboard keys.

### On a Steam Deck

The Deck runs the Linux build, best as a Flatpak, the way SteamOS installs
software:

1. In Desktop Mode, download `cyberworld-endless.flatpak` from the
   [releases](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases)
   and open it: Discover installs it (and the runtime it needs from
   Flathub).
2. Add it to Steam with its library artwork (the capsules, the banner, the
   logo and the icon): open **Konsole** and paste

   ```bash
   python3 "$(flatpak info --show-location io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless)/files/share/cyberworld-endless/steam/add-to-steam.py"
   ```

   It asks to close Steam for a moment (Steam reads its games only when it
   starts), adds the game and opens Steam again; run it again after
   reinstalling, add `--remove` to take the entry away. Without the
   artwork: right-click **Cyberworld Endless** in the application menu and
   choose **Add to Steam**.
3. Return to Gaming Mode: the game is in your library under **Non-Steam**,
   and Steam hands the Deck's controls to it as a gamepad.
4. The ROMs: with EmuDeck or RetroDECK there is nothing to do. The game looks
   in the `gba` and `nds` folders of `Emulation/roms` and `retrodeck/roms`,
   on the Deck and on its SD card, finds the ROMs by their contents and keeps
   copies of its own. Otherwise put the `.gba` and `.nds` files, or their
   `.zip`s, into Downloads: the ROMs screen finds them within a few seconds,
   in Gaming Mode too, which has no file chooser. Or choose them there in
   Desktop Mode.

The AppImage works too: right-click it, **Properties**, **Permissions**,
**Is executable**, and start it once in Desktop Mode. It offers to add
itself to the application menu and to Steam, with the artwork.

In Gaming Mode it fills the screen, at 5x (1200x800) on the Deck's 1280x800.
On a Deck OLED, set the game's refresh rate to 60 Hz (the **...** button,
**Performance**, **Refresh Rate**, with the per-game profile on): the game
runs at the GBA's 60 frames a second, which the OLED's 90 Hz shows for one
refresh or two in turn, a slight judder. Or keep 90 Hz and turn on
smooth motion ([Screen](#screen)).
The Deck's A, B, L1 and R1 are the GBA's A, B, L and R, the Menu button (☰)
is Start and the View button (⧉) is Select. To quit, hold View and Menu
for a second, then again; or use the Steam button's **Exit Game**. Saves
live in `~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/cyberworld-endless/`
(the AppImage's in `~/.local/share/cyberworld-endless/`) and survive
SteamOS updates.

### On Android

Download `cyberworld-endless.apk` from the
[releases](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases)
on the phone, tablet or handheld and open it (Android asks once to allow
installs from your browser or file manager). The first start opens the
[ROMs screen](#the-roms-screen): tap BN6's slot and choose the folder your
ROMs are in, with Android's own folder picker. The app opens only the
`.gba` and `.nds` files there and keeps copies of all three ROMs in its own storage, beside your saves. It names any ROM it refuses,
and why ("BN6 Cybeast Falzar, not Gregar"). Android 11 and later keep apps
out of Download itself: put the ROMs in a folder in it, such as
Download/ROMs, or tap **ADD FILES** and pick BN6 and the others
together (hold one to select more). The folder is looked in again at each
start, so BN5 or BN4 put there later comes in by itself; R on the title, or holding the
app's icon and tapping **ROMs** (Android 7.1 and later), opens the ROMs
screen again. A handheld's own controls, a Bluetooth or USB
controller (two Joy-Cons as one) and the touch screen all work: the game
draws touch controls round the picture until a controller's button is
pressed, and Back asks before it quits. On a handheld with a second
screen, such as the AYN Thor, the lower one is the PET beside the game, as
on a 3DS ([android/README.md](../android/README.md#the-second-screen)).

For [updates](#updates), the game shows what's new and can open the
download page for you. It never needs permission to install apps.

Uninstalling the app deletes its own files, the saves among them. The
game keeps a copy, `cyberworld-endless.cwsave`, in your ROM folder or a
folder chosen with **SAVES › FILE › Folder**; after a reinstall, choose that
folder again and the game offers the copy back
([Moving saves between devices](#moving-saves-between-devices)).
Android's own backup, where it is turned on, keeps the saves and settings
too, never the ROMs.

### On an iPhone or iPad

Apple's App Store has no place for a game that runs on a ROM, so the app
comes through [SideStore](https://sidestore.io), which installs apps with
your own Apple ID and keeps them up to date. Not AltStore PAL, the EU's App
Marketplace edition: it installs only apps Apple has notarized ("missing a
marketplaceID").

1. Set up SideStore once, with a computer: [iloader](https://iloader.app)
   (Windows, macOS or Linux) installs it over a USB cable, then the
   LocalDevVPN app on the phone lets SideStore install and renew apps by
   itself ([SideStore's guide](https://docs.sidestore.io/docs/installation/install)).
   On iOS 16 and newer, turn on Developer Mode too. AltStore Classic works
   the same way, with AltServer on a Windows PC or a Mac.
2. In SideStore, open **Sources**, tap **+** and add
   `https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest/download/altstore-source.json`
   (the [download page](https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/download/#ios)
   has a button that does it on the phone).
3. Install **Cyberworld Endless** from the source. With a free Apple ID an
   app lasts seven days: SideStore renews it, and offers each new version.
4. Start it: the [ROMs screen](#the-roms-screen) opens. Tap BN6's slot
   and pick the folder your ROMs are in, in Files. The app opens only the
   `.gba` and `.nds` files there, copies all three ROMs in, and looks in the folder again at each start, so BN5 or BN4
   put there later comes in by itself. A file in iCloud Drive that is not on the phone yet is
   downloaded first (in a big folder, download BN6's in Files yourself).
   Or tap **ADD FILES** and pick the ROMs, or put them in Files, **On
   My iPhone › Cyberworld**, where the app keeps your saves too and looks
   at every start. Deleting the app deletes that folder with it. The
   game keeps a copy of the saves, `cyberworld-endless.cwsave`, in your
   ROM folder or a folder chosen with **SAVES › FILE › Folder**; after a
   reinstall, choose that folder again and the game offers the copy back.

Touch controls round the picture, or a controller (MFi, Xbox,
PlayStation). `cyberworld-endless.ipa` on the releases page is the app
alone, for another installer. The app was built and started in the iOS
Simulator, not yet on an iPhone: reports are welcome.
[ios/README.md](../ios/README.md) has the rest.

### On a PortMaster handheld

For a handheld whose firmware runs PortMaster: AmberELEC, ArkOS, Knulli,
muOS, ROCKNIX and others (the game was made on a Retroid Nova and a
Retroid Pocket Flip 2). On a PC, a Mac or an
Android device, take that system's download from the table above.

1. Download `cyberworld-endless-portmaster.zip` from the
   [releases](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases) and unpack it (or build it with
   `python3 build.py package`, which writes it to `build/release/`, see
   [Building](#building)).
2. Copy `cyberworld/` and `Cyberworld Endless.sh` into the handheld's
   `ports` folder, where PortMaster keeps its ports (on ROCKNIX:
   `/storage/roms/ports/`).
3. Leave the ROMs in the `gba` and `nds` folders next to `ports`, or copy
   them into `ports/cyberworld/rom/`. The game checks its own folder first,
   then those two. File names do not matter.
4. Refresh the game list and start **Cyberworld Endless**.

The first start records the game's boot once, which takes a few seconds.
After that the game starts straight away.

### On a New 3DS

On a New 3DS, New 3DS XL or New 2DS XL with custom firmware (Luma3DS),
open **FBI**, choose **Remote Install**, then **Scan QR Code**, and scan the
code on the
[download page's 3DS entry](https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/download/#3ds):
FBI downloads `cyberworld-endless.cia` from the newest release and installs
it on the HOME Menu, with its icon and banner. Or copy the CIA to the SD
card and install it from FBI's SD browser. `cyberworld-endless.3dsx` is the
same game for the Homebrew Launcher (`sdmc:/3ds/`).

**Updating without a QR code** works differently for the two copies.

- From the Homebrew Launcher, choose **Update now** in the game. If you
  dismissed the offer, open **OPTIONS → Game → Update to** on the title
  screen. Start the game again from the Launcher when it closes.
- For the HOME Menu, close the game. Once a release includes
  `cyberworld-endless.unistore`, put that file in
  `sdmc:/3ds/Universal-Updater/stores/` once, or
  [add its address](../3ds/README.md#updates) in
  [Universal-Updater](https://universal-team.net/projects/universal-updater).
  In **Settings → Select UniStore**, highlight **Cyberworld Endless**,
  press START to refresh it and A to open it. Choose `cyberworld-endless.cia`
  and confirm. When the queue finishes, start the game from the HOME Menu.

Put your three ROMs in `sdmc:/3ds/cyberworld-endless/rom/`, or leave them
where you keep GBA and DS games (`sdmc:/roms/gba/`, `sdmc:/roms/nds/`,
`sdmc:/roms/`, `sdmc:/gba/`, `sdmc:/nds/`). They can be in different
folders, and any file name works.
The first NEW GAME boots BN6 once, about 15 seconds of black
screen. The bottom screen is the PET beside the game, framed like BN6's
own PET screens, with HP, Zenny and BugFrags; on the net it shows the
layer's map, always open, in the folder editor the whole folder, in a
battle the Custom screen's chip and the fight, in the NaviCustomizer the
program under the cursor and what RUN would bring, in the Library the
chip under the cursor, in E-Mail the mail's sender, in a shop the entry
under the cursor, and in the town and on the title the PET at home with
MegaMan's face.
The older 3DS and 2DS are too slow for it.
[3ds/README.md](../3ds/README.md) has the rest.

<img src="screenshots/second-battle.png" width="208" alt="A New 3DS's two screens in a battle: BN6's Custom screen on top, the Cannon under its cursor as a large card below with its text, and the enemies' HP">
<img src="screenshots/second-folder.png" width="208" alt="The folder editor on top; below, the whole folder as BN6's chip icons with its codes, elements and Megas">
<img src="screenshots/second-navicust.png" width="208" alt="The NaviCustomizer on top; below, Custom1 as a card: its blue shape, where it goes, whether it fits, and what RUN would bring">

### On a Switch

On a Switch with custom firmware (Atmosphère), copy
`cyberworld-endless.nro` into `sdmc:/switch/cyberworld-endless/` on the SD
card and start it from the Homebrew Menu. Open the Menu by holding R while
you start a game, which gives the game a title's whole memory; from the
Album it runs with less.

Put your three ROMs in `sdmc:/switch/cyberworld-endless/rom/`, or leave
them where you keep GBA and DS games (`sdmc:/roms/gba/`, `sdmc:/roms/nds/`,
`sdmc:/roms/`, `sdmc:/gba/`, `sdmc:/nds/`). They can be in different
folders, and any file name works. The GBA's buttons are on the Switch's buttons of the same names,
Plus for START and Minus for SELECT. Online is as everywhere, NetBattles
included. [switch/README.md](../switch/README.md) has the rest.

### On a PS Vita

On a PlayStation Vita or PlayStation TV with custom firmware (HENkaku or
h-encore), copy `cyberworld-endless.vpk` to the memory card and install it
from VitaShell; the game gets its bubble on the home screen.

Put your three ROMs in `ux0:data/cyberworld-endless/rom/`, or leave them
where you keep GBA and DS games (`ux0:roms/gba/`, `ux0:roms/nds/`,
`ux0:roms/`, `ux0:data/gba/`). They can be in different folders, and any
file name works. Cross is the GBA's A and Circle its B; a touch on the front screen shows
the touch controls. Closing the game from the LiveArea ends it at once, so
a run goes on from its last checkpoint. Online is as everywhere.
[vita/README.md](../vita/README.md) has the rest.

### On a PSP

On a PSP-2000, PSP-3000, PSP Go or PSP Street with custom firmware (6.61
PRO or ARK-4), unpack `cyberworld-endless-psp.zip` onto the memory stick
(a PSP Go's own memory works too): the game lands in
`PSP/GAME/cyberworld-endless/` and shows on the XMB under Game, Memory
Stick. A PSP-1000 has too little memory for it.

Put your three unmodified ROMs (two `.gba` files and one `.nds`) in
`PSP/GAME/cyberworld-endless/rom/`. The game also checks `ms0:/ROMS/GBA`,
`ms0:/ROMS` and `ms0:/PSP/GAME/gpSP`. Any file names work.
PSP plays offline, with no Net Square, NetBattles, trades
or cloud saves. A few effects are thinned out to fit its memory; the game
is whole. Cross is the GBA's A and Circle its B. HOME's Exit Game
ends it at once, so a run goes on from its last checkpoint. A new
version is the new zip unpacked over the old folder; your saves stay
beside the EBOOT. Its GBA core is gpSP rather than mGBA, so this build is
distributed under the GPL (its `SOURCE.txt` says where the source is).
[psp/README.md](../psp/README.md) has the rest.

### On a PS4

On a PS4 with GoldHEN, install `cyberworld-endless.pkg` from its Package
Installer; a PS5 that installs PS4 packages (etaHEN) takes the same
package. The game gets its tile on the home screen.

Put your three ROMs in `/data/cyberworld-endless/rom/` on the internal
drive (GoldHEN's FTP reaches it), or leave them on a USB drive (`roms/gba/`,
`roms/nds/`, `gba/`, `nds/` or the drive's top). They can be in different
folders, and any file name works. Cross is the GBA's
A and Circle its B. Online is as everywhere; this build sends no statistics and never
asks. [ps4/README.md](../ps4/README.md) has the rest.

### On a PS5

On a jailbroken PS5, the game is a native app: install it from Prospero
Store, or unzip `cyberworld-endless-ps5.zip` and copy its `CWEN00001/`
folder into `/data/homebrew/`, where ShadowMountPlus registers it. Your
ROMs go where the PS4's do, `/data/cyberworld-endless/rom/` or a USB
drive, and the saves beside it, outside the app, so an update keeps them.
Cross is the GBA's A, and the touchpad's press is SELECT (BN6's map): the
Create button is the PS5's own, for its screenshots. Online is as
everywhere. [ps5/README.md](../ps5/README.md) has the rest.

### In a browser

Open **[the player](https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/play/)**. Choose one or more files, or drop them on the page.
**Add folder** appears in browsers with folder selection. The player
checks that folder and its immediate subfolders. A ZIP can hold one
game. Extract archives over 40 MiB first.

**Play** is available once all three games are ready.
Adding the last game starts play automatically
unless a file needs attention. The page checks each ROM by SHA-1 and
keeps it with your saves in this browser (IndexedDB). Nothing is uploaded.
Next time choose **Play**. The game uses the largest whole scale the
window holds. **Menu** over
the screen (or F1) pauses the game and holds the rest: Fullscreen, Smooth
motion, the controls, **Save backup** and **Load backup**, which open the
game's **SAVES** screen over the title ([Moving saves between devices](#moving-saves-between-devices)),
and **Forget all**, which removes the ROMs and saves. SAVES exports one
`cyberworld-endless.cwsave` file or imports one through the browser's own
file chooser. The same file works on the other systems.

On a phone or tablet the game fills the screen and draws its own buttons
round the picture, sized for a thumb: a D-pad, A, B, L, R, Start and
Select, under the picture when the phone is upright and beside it when it
lies on its side, and a MENU button that sizes and moves them (see
[Playing](#playing)). A controller or a keyboard puts them away until the
screen is touched again.
Added to the home screen (the browser's *Add to Home screen* or *Install*),
it opens full screen like an app.

`cyberworld-endless-website.zip` on the releases page is this site and its
player as files, for hosting them yourself; playing needs none of it.

## Playing

Each start opens with the developer's boot screen and a note from MegaMan
on where to report bugs and ideas: the project's GitHub page, with a QR
code for a phone's camera. Any button skips them.

On the title screen, press Start. **NEW GAME** starts a fresh run.
With a save, the cursor starts on **CONTINUE**. It shows the last run
you played and its layer. For example, **02 L3** takes you to slot 02
on layer 3. One step down, **RUNS** opens
[your saved runs](#saving-and-losing). Press B on the menu to see the
opening screen again, with your best depth and the game's version.

In the net, the buttons are the Game Boy Advance's and BN6 plays as it always
has. On a keyboard the layout is the one Capcom's PC version (the Legacy
Collection) uses: the left hand moves and opens the Custom screen, the right
hand uses chips and the buster.

| Button | Keyboard | Also |
| --- | --- | --- |
| D-Pad | W A S D | Arrow keys |
| A | J | X |
| B | K | Z |
| L / R | Q / E | |
| Start | Enter | Keypad Enter |
| Select | R | Backspace |
| [Fast forward](#fast-forward) | Tab | Space |
| [Data Capsule](#the-data-capsule) | I | |

Keys are positions, so on an AZERTY keyboard you move with Z Q S D. F11 or
Alt+Enter switches to fullscreen (kept for the next start); Escape twice
quits. A controller's D-pad
and left stick move, its A and B are A and B (on a Nintendo pad the buttons
marked so), its shoulders L and R and its left trigger L too, its right
trigger and a press of its right stick fast forward, its Y (Triangle on a
PlayStation pad, X on a Nintendo one) opens the
[Data Capsule](#the-data-capsule), Start is Start and Back (Minus) is
Select; holding Back and Start for a second, twice, quits,
whatever they are set to. Two Joy-Cons are one controller, on a phone too;
one alone is a small one held sideways.

**Back to the title:** in a run, Options' Game page ends with **Return to
title**. It asks first and says where the run is saved (where MegaMan
stands when he is free to move, as a quit saves it), then shows the
title's menu. Pick **CONTINUE** to go straight back or **RUNS** to switch.
SAVES and the ROMs screen are a button away. The Net Square has its own Leave instead.

**Soft reset:** **A+B+Select+Start** together, as mapped, returns to the
title too, in a battle as well, and saves nothing: **CONTINUE** takes the
run up at its last checkpoint; what came after it is lost.

**The PET's menu** in a run is BN6's own laid out in two columns:
ChipFolder, SubChip, Library, MegaMan, Forms and Colours down the left,
E-Mail, KeyItem, Options and Save down the right, your HP, Zenny and
BugFrags in a strip under them and where you are on the band, EXIT under
Save. Down from ChipFolder and Up to Save count as in BN6; Right goes
across, and on to EXIT. Forms holds the run's Crosses and Souls
([Getting stronger](#getting-stronger)), Colours MegaMan's look
([MegaMan's colours](#megamans-colours)). In the Net Square the menu
stays BN6's own.

**Options** holds the game's settings, a press away wherever you are: the
title's menu ends with **OPTIONS** (Select
there opens it too), and in a run the PET's menu (START on the map) has
**Options** in the place BN6 gives Comm, which a run never used; the game
waits under it, and B brings you back to the PET where you were. On a
phone or tablet the touch controls' menu has **OPTIONS** as well. It has
three pages, tabs across the top of its list, the one shown lit green: **L** and **R** turn from one to the next as the Library turns its
own, and a tap on a tab opens it: **Display**, the picture ([Screen](#screen)); **Audio**, the
music's and the sound effects' levels, the output and the sound ([Sound](#sound)); and **Game**,
with **Controls** (the controls screen, not on the 3DS, whose buttons are
its own), **Touch controls** where there is a touch screen (below),
**Fast forward**'s speed ([Fast forward](#fast-forward)),
**Run** and **A's reach**, **Real-Op HUD** (**Detailed** or **Simple** for Real Operation's chip dock),
**Statistics**, your answer to the statistics' question, where the game
can send them, **Discord** on Windows, Linux and macOS ([Discord](#discord)),
and in a run **Return to title** (above) — or on the title, **Saves** and
(where the launcher is present) **ROMs**. Left and Right turn a line's value, kept at once; B
leaves (on a phone, the touch controls' B), and Options opens again on
the page and line you left. **START** (or a tap on START:DEFAULT) puts a
page's lines back as they came, after a Yes: Fullscreen, Controls and
Statistics stay as you set them.

On the Display page, under the lines, a battle of BN6's own plays beside
the note on the line under the cursor, through every Display setting as
it stands: turn a line and the battle changes at once. It is a scene for
that line: MegaMan, a Mettaur, a Piranha and a Puffy trading shots for
the colours, LCD 3x and the scale; a Mettaur's wave hitting MegaMan, who
flickers, for Frame blending; MegaMan stepping across his row under a
moving sky for Smooth motion. It is BN6 itself, run on a second GBA of
the game's own from your ROM, unheard, only while the page is shown (on
the 3DS, whose memory holds one GBA, the paused game shows there
instead).

**The controls screen** sets the buttons, laid out as big games lay theirs.
Options' **Controls** opens it. It has a tab for
the controller and, on a PC or in a browser, one for the keyboard: L and R
(Tab on a keyboard) switch them. Each GBA button has a row with a **MAIN**
and an **ALSO** slot: choose a slot and press the button (or key) you want
there. One another GBA button had moves over, the two swapping where that
one would be left with none, and the line under the rows says what moved.
X (Backspace or Delete on a keyboard) clears a slot, though every GBA button
keeps one. **D-PAD** sets its four directions in turn, each a button, a
stick, a hat or a key. **A and B** has presets: as labeled; **B on X**, left
of A as on the GBA (Square on a PlayStation pad; a Nintendo pad has its B
there already); and A and B swapped. The dot at each row's end lights when
its button is pressed, so a map can be tried before it is kept. **Set all**
asks for every button in turn, for a pad laid out its own way (waiting
skips one). **Defaults** brings the tab's device back as it came, and
**Done**, or Back after a change, asks you to press the new A to keep them:
if you do not within ten seconds, the old ones stay. The screen itself
always takes the controller's own A, B and D-pad, the keyboard and taps,
whatever the buttons are set to. Nintendo's pads keep their buttons apart
from the others', as their A sits where the others' B does.

A controller SDL has no layout for (an 8BitDo Micro on a PC, or a pad a
browser does not know) is read as it is: its hat and first stick move,
its first two buttons are A and B, and the screen names its buttons by
number (**Btn 1**), so each can be given its GBA button there. Its D-pad,
whatever it sends, is set with **D-PAD**, and **Set all** sets everything.

The screen writes `pad.ini` and `keys.ini` in the save folder
(`~/.local/share/cyberworld-endless/` on Linux, `savedata/` on the
handheld), made with these defaults on the first start; by hand they set
the sticks too. `pad.ini` names a controller's buttons as SDL does (`a`,
`leftshoulder`, `lefttrigger`, `-lefty`), and those of one read as it is
under `[joystick]` as SDL's mappings name a joystick's: `b0`, `h0.1` (its
hat up), `-a1` (its second axis one way).

A touch screen shows the buttons on it from its first touch (a Steam
Deck's too), until a key or a controller is used again. Playing on a
handheld's own buttons and they get in the way? Options › Game ›
**Touch controls** **Off** keeps them away while a controller is
connected or the keyboard plays (`touch_controls = off` in
`settings.ini`); a phone with neither still shows them at a touch, so
it can always be played. The D-pad takes
diagonals where MegaMan walks (the net's walkways run along them, the Net
Square's included) and four
directions in battles and menus. Their **MENU** button pauses the game and
opens their menu: **SIZE** and **OPACITY** of them all, **HAPTICS** (a tick
under the thumb, on Android and in browsers that can), **OPTIONS** (the
controls screen, the sound) and **EDIT LAYOUT**: tap
a button to choose it, drag it where your thumb wants it, pinch it or drag
a corner to size it, give it its own opacity, or take a preset
(**DEFAULT**, **LEFT-HANDED**, **COMPACT**, and **LARGE** where the screen
has room); **DONE** keeps them, **CANCEL** leaves them as they were. Their
**▶▶** is [fast forward](#fast-forward)'s. The
phone upright and on its side keep an arrangement each (`touch.ini` in the
save folder).

| Button | In the net | In battle |
| --- | --- | --- |
| A | Talk, open Mystery Data (from a step or two off with Options' A's reach on **Wide**) | Use a chip |
| B | Run (or walk, with Options' Run on **Always**); in a chat, hold to fast-forward the text | Fire the buster |
| L | Ask MegaMan where you are and what's ahead; the layer's Mystery Data counters show at the top right for a few seconds | Open the Custom screen; on it, try to run (never from a guardian) |
| R | Jack in (at Lan's PC); in Lan's HP, jack out | Open the Custom screen; on it, describe the chip or Cross under the cursor |
| Start | Open the PET | Pause |
| Select | Press for the isometric cyberworld map of the layer so far, and again to close it (a battle, a chat, the PET or a warp closes it too); or hold it and it shows while held, as you like it. MegaMan walks under it. It draws extruded biome-coloured walkways, raised platforms, ladders, arrow lanes, pixel-art service icons (holographic scanner reticles for services MegaMan senses but has not reached), an animated energy-trace path to the exit or guardian (or to the Recovery Mr.Prog first while MegaMan is hurt), and the Mystery Data MegaMan knows of | On the Custom screen, hide it to see the field; again to bring it back (in a Battle Lab Real-Op fight, leaves the test) |

Options' **Run** line (on its Game page; `run` in `settings.ini`) says
how BN6's run is held. **Hold B**, as it comes, is BN6's way: B held runs.
**Always** runs with no button held, on the net and in the real world,
and B held walks instead, for a player who holds B for the buster in
battle and would rather not hold it on the field too. A battle, a menu, a
chat and the PET keep B as it always is. The run is BN6's own either way.

In the net MegaMan walks as in BN6: a single direction goes straight across
the screen, and two together (like DOWN+LEFT) go along a walkway.

Options' **A's reach** line (on its Game page; `reach` in `settings.ini`)
says how far A answers in the net. **BN6**, as it comes, is BN6's own: A
talks to the navi and opens the Mystery Data MegaMan faces and touches.
**Wide** turns him to the navi or Mystery Data near him, or walks him up
to one a step or two before him, for running through a layer without
lining up with each thing; never over a gap or off a ledge, where he
walks there as in BN6. The real world is BN6's either way.

### How it begins

Your first run opens at SciLab, hours before Lan is up. **A** turns the
page, **START** skips to the next part and then to your run. From then on
the game looks in on Dr. Hikari now and then: when you come home after an
act, after MegaMan's first deletion and at the end of a short net. You see
each of these once. The short net's end plays every time you win one, with
your results in the middle of it.

Want to see one again? Press **A** at Lan's bed and let him take a nap. He
dreams of all you've seen so far. Left and right pick a dream, **A** plays
it, **START** ends it and **B** wakes him. It takes no time and changes
nothing, so have as many as you like.

Nothing in these scenes changes your run. If you've played before, your
next new run shows you the opening once, as a look back. Quit in the
middle and it starts over next time. The
[week's DeepNet](#the-weeks-deepnet) and a run on a seed you typed in have
none of them.

### SciLab's keynote

Once your first run is over, the PET rings the next time you are out on
the Net: SciLab has sent a mail about the new PET. [The Data
Capsule](#the-data-capsule) offers it right there and its button starts
the show. Dad stands on a stage and
shows a full hall what this game adds to BN6's PET, and the screen behind
him says where you find it. It takes about two and a half minutes. A
turns the page, holding B hurries, Start skips the whole thing.

A later run you already have going gets the mail too, where MegaMan
stands. You are told of it once. After that it lies in E-Mail in every run, and
closing the letter plays it again. Your run waits meanwhile and goes on
exactly as it was.

### The Data Capsule

The small box at the top of the screen, in the Net and at home. While
[a song of yours](#the-jukebox) plays on your run it rests there as a note
and a little level meter. When something happens it grows and tells you:
the run was saved, how far your request is, a new song, a new Emblem, a
virus on its way to your Den. One thing at a time, then it shrinks back.

Press its button to open it: **Y** on a handheld or an Xbox controller,
**Triangle** on a PlayStation one, **X** on a Switch or a Nintendo one,
**I** on a keyboard. On a touch screen, tap it. MegaMan waits while it is
open and the music plays on.

| Open | |
| --- | --- |
| Left, Right and A | Pick one of its buttons and press it: the mode, the song before, Play or Stop, the next song, the whole Jukebox |
| L / R | The song before, the next one |
| Start or Select | Turn the mode: Repeat, In order, Shuffle |
| B or its own button | Close it; on a touch screen, tap beside it |

**Stop** gives the layer its own music back. In Lan's HP and in town you
pick the song for your next run and hear it while the capsule is open.

Under a new song its button plays it right away, and under a new Emblem it
opens the Navi Log there. Nothing is lost if you let it go: the song is in
the Jukebox and the Emblem in the log. In a battle or a chat the news
waits until you are free.

The controls screen sets its button (its **CAPSULE** row; it may have
none). If you had given that button to something else before, it stays
there and the capsule has none until you pick one.

### Fast forward

Fast forward runs the game faster where nothing is decided against the
clock: walking a layer, the town and its places, chats, fades and warps,
a battle's opening up to its first Custom screen, and its results from
the last deletion on. The fight itself always runs at BN6's speed, from
its first Custom screen to its end, the pause with it; so do BN6's own
menus (the PET, shops, traders, mail), and online it never runs. The one
fight it runs in is a Virus Battler's (below), whose viruses fight on
their own: his VIRUS LIST and the placing stay at BN6's pace.

Press its button to turn it on and again to turn it off: **Tab** or
**Space** on a keyboard, a controller's right trigger or a press of its
right stick, **▶▶** on the touch controls (beside MENU upright, beside
START on its side). Held instead, it runs only while held; held while it
is on, the game slows to BN6's pace until you let go, for a careful walk
along a walkway. The controls screen sets its button as it sets the GBA's
(its **FAST** row; it may have none). Where it cannot run, its button does
nothing and the touch controls' **▶▶** is not there: in a fight, on BN6's
menus, online, on the title, and everywhere with Options' line at
**Off**. Turned on before a battle, it waits through the fight and runs
again as the results show. While it runs, two orange arrows, the PET's
cursor, show in the picture's top right corner.

Options' **Fast forward** line sets how fast: **2x**, **3x** (the default)
or **4x**, or **Off**, where its button does nothing (`fast_forward` in
`settings.ini`). The music plays on at its own pace while the game runs
fast, and the game takes the song up where it got to when fast forward
stops; the game's sounds play fast with what is on screen, at their own
pitch. `fast_music = off` in `settings.ini` plays the music faster with
the game instead, at its own pitch (BN5's songs keep their pace). A machine
that cannot run the game that fast runs it as fast as it can (the New 3DS
gains little). The run's rules do not change with it: random battles come
as often per step, every reward is the same, and the run's minutes count
the game's own time, so the week's DeepNet ranks a dive alike with it or
without.

### Rumble and triggers

A controller rumbles on the beats of a fight: when MegaMan is hit (harder
the more of his HP it takes), when his buster's charge is full and when
the charged shot fires, on a counter's Full Synchro, when a virus is
deleted (a Navi longer), as he takes Beast Out or a Cross, at his own
deletion, and as he jacks in. His own attacks are felt as they sound:
the rumble follows BN6's sound of each one as it plays, so a buster shot
is a short tick, every bullet of a Vulcan its own, a sword a swing and a
Cannon a blast with its rumbling tail, and his hits landing a knock. The
buster's charge hums, rising as it fills, clicks once it is full, throbs
while you hold it, and the charged shot kicks back as it leaves the
buster. The
enemies' attacks are felt only when they hit him. Each one comes with
what the screen and the sound already show, so turning it off loses
nothing. Nothing rumbles while fast forward runs or online.

On a PS5 DualSense the adaptive triggers click where a pull does
something. Once the Custom gauge is full, the trigger that is L or R
resists and gives way halfway, as the press opens the Custom screen.
Where fast forward can run, FAST's trigger has a lighter click like a
switch. Elsewhere both triggers pull free. By default L2 is L and R2 is
FAST; the controls screen moves them, and the clicks follow.

Options' **Audio** sets them: **Vibration** (**Strong**, **Medium**, the
default, **Weak** or **Off**; `vibration` in `settings.ini`) and, while
a DualSense is the controller in use, **Trigger effects** (**On** or
**Off**; `trigger_effects`).

- **Where:** the Linux builds (a Steam Deck's own controls too), Windows,
  macOS and iOS rumble a controller, iOS without the trigger effects. A
  PortMaster handheld and the Switch rumble where their SDL drives the
  motor (untested). Android, the browser and the 3DS don't yet; the PS
  Vita has no motor.
- **Bluetooth or USB:** a DualSense rumbles and clicks either way. Over
  Bluetooth the game asks SDL for the controller's full reports, which it
  keeps until it is turned off. On Windows, a game reading it through
  DirectInput afterwards may need the controller turned off and on again.
- **Steam:** with Steam Input on for the game's shortcut, the game sees
  Steam's own controller in the DualSense's place. Rumble still gets
  through, but the trigger effects don't. Turn Steam Input off for the
  shortcut (its Properties, Controller) or start the game outside Steam
  to feel the triggers.

### A run

A new stretch of net has opened under the town: the Endless Net. Its
paths change every time someone jacks in, it only goes down, and
everything in it is copied from the real net, the guardians too, built
from every battle MegaMan has fought. Something at the bottom keeps
copying. Dad calls the first time; after that Lan and MegaMan talk it
over as they go, and L asks MegaMan where they are.

A run begins at home, in Lan's room in Central Town. Step up to his PC
and press R to jack MegaMan into Lan's HP. Follow the boardwalk straight
ahead to the link to the Endless Net. After each act MegaMan comes back
here. Take a side path when you have something to do at home.

- The first crossing leads to **Requests** on the upper left and the
  **Chip Archive** on the lower right.
- The **Online Gate** is down the middle crossing, by the WELCOME signs.
- The two staircases meet in the **Sky Garden**. The first leads to
  the Battle Lab once Dad sends the keeper. The second leads to Virus
  Battler practice once you have the BtlrCard. You can cross the bridge
  between them from your very first visit.
- With the BtlrCard, take the blue ring beside **Mettaur** or talk to
  it to visit the **Virus Den**. Every new family opens a path or
  extends a clearing. Follow the sand behind the Jukebox to find
  Piranha at the **Tide Pools**, or look for Cragger among the rocks
  in the **Quarry**. The ring, pond and Jukebox stay put.
- Once Mayl has been in town, the ring with the steaming cup leads to the
  **NetCafe** ([Lan's friends](#lans-friends)). Take the last turn down,
  then the path off its side before the lawn.
- Press A on the grass to call nearby friends over, beside one to
  pet it and again to play fetch. L opens its card. Pick **Team** and
  a chip code, or flip through the families with L and R. Leave by the
  blue pad or with R.
- With BN5 installed, **Beach Day** plays in the den. You can still
  find the recording on a dive.
- Try the **Jukebox** by the trees. Pick one of your [recordings](#the-jukebox)
  and watch who comes running. The biggest fan jumps higher and sends
  up hearts. Left and Right change the song, B stops it. The tune goes
  in that friend's **Diary**.
- Walk up to a host and use **Play** (Select). You can also
  pick **Play** on their cards. Finish a round at any score to earn
  care and leave a keepsake at the pond.
  - **Gem Dig** gives Mettaur six swings. Tap as the pick lands.
    Chain precise hits to reach the rare crystal at 24 m.
  - In **Pond Rally**, move Gunner into a crystal's lane and fire.
    The first shot starts the 18-second clock. Aim for pairs and keep
    your streak going for a high score.
  - In **Manor Lights**, Haunted Candle flips four windows at once.
    Light the whole wall in eight casts. Take as long as you like.
  - In **Castle Cut**, press Up for Swordy's wide cut or Right for the
    long one. Count the gems in each path. You get one cut per rack.
  - In **School Call**, watch the four Piranhas and tap their directions
    back in order when the arrows appear. The call grows to seven notes.
  - In **Tree Pinball**, launch Armadill along the dotted path. Use
    the flippers to light four flowers and shoot through the Judge
    Tree's gate. The four lights on the right track the flowers.
    You get three balls. Flowers stay lit when you lose one.
  - In **Lunch Rush**, tap to stoke OldStov. Keep the needle in the
    gold band. Check the next order on the board. A hot pan needs
    time to cool down for soup.
  - In **Buoy Hop**, steer Quaker in the air. Let go to brake. Aim
    for the gold centres to build a streak. Two falls end the climb.
- Float a toy at the **pond** and come back after a Guardian. The hosts
  take turns inviting you to their games.

Your den is yours for good. The BtlrCard, every virus on it and all you
raise them to stay with you from run to run, a deletion included, and
your saved runs share them. The den and your partners stay home when you
dive the [week's DeepNet](#the-weeks-deepnet).

You can also pick a **Partner** in JACK-IN SETUP. The row is marked NEW
after your first run with the card. Look for **VP**
(Virus Pet) stacked beside its name and a heart in your hand. **Team**
equips it if there's room for a Mega. Otherwise it waits in the Pack.
Move it in **ChipFolder**. A new partner takes the same place.

Play the chip with an open panel in your row. Your partner comes out
in front, strikes once for the power on its chip and goes home. Most
hit along your row, so line it up like a Cannon. If nobody's there it
waits a few seconds for someone to step in. The card tells you which:
**Hits row**, **Range 2** or **Finds foe**. If it deletes a foe it gets
one more go. WindBox doesn't strike. Its wind blows every foe to the back
or pulls them to the front, depending on its form, and whatever you delete
in it counts as its knockout.

Each partner keeps its HP between battles. At zero its chip says
**Resting** and stays out of the draw. The trip back to Lan's HP
heals every partner. Watch for your friend's heart and refilling bar
beside MegaMan's HP when the recovery sound plays.

Open **Grow** on its card. For V2, let your partner land a knockout or
survive a Guardian fight you win. Back home, pet it and play fetch.
Dancing to a favorite song or finishing its game counts too. Pick
two different activities, then give it spare Standard chips from the
Pack. The favorite at the top earns double. Copies in folders stay put.

Choose **Evolve** when all three rows are full. Later forms ask for
different feats. Browse them with Left and Right. Before you spend a
chip, **Evolve** shows the HP, MB and power each one brings. You can earn
both branches and switch between forms you've learned. Progress carries
over, and your chosen form starts the next run at full strength. In
the Net Square your best form joins you at full HP.

Step into the Net link to open **ROUTE** where the run forks.
**NEXT ACT** lists the areas and their guardians. NEW marks a guardian
MegaMan hasn't fought. Move up or down and follow the gold line
at the lower left to see which guardian each choice leads to. MegaMan tells you what he senses.
A takes the highlighted route. B closes the screen.

Press Left, Right, L or R to switch to **REVISIT AREAS** when it's
available. You can stock up in each of the last two areas you cleared
once per visit. The blue ring brings you home. Each trip advances
the Net's clock and gives later guardians another 10% HP. The gold
number shows the total after the trip.

With ROUTE closed, R in Lan's HP asks to jack out to Lan's PC. Head
down the stairs and out of the front door to reach Central Town,
Capcom's own, home between the acts. The day goes on with the run:
morning as it begins, afternoon after the first act, evening after the
second, night before the Nest. The town remembers: the plaza's Mr.Prog
calls the Net's news (the guardian MegaMan just deleted, or how the last
run ended), Lan's classmate, the neighbor and the man from the lab speak
of the run, and the crowd stands somewhere new at each visit. In the
house Lan's mother goes about her day, by the hour: the dishes, the
laundry, dinner. Talk to her if you like. She hears the fridge from the
other end of the house, and one night a run somebody else is home for
dinner. AsterLand
and the Cyber Academy are open. At AsterLand's counter the Order Service
sells any chip the Library holds, in your folder's codes, one order a
visit. Its list sorts as the folder editor's does: START goes on to the
next of BN6's seven sorts (ID, ABCDE, Code, Attack, Element, No. for the
copies you hold, MB), SELECT turns the order around, and the clerk says
which it is; the list opens in the last one again. The same clerk sells
MegaMan's colours, a palette for 6000 zenny ([MegaMan's
colours](#megamans-colours)). Beside the counter the
SubChip seller stocks the keys the act ahead asks for, and its Chip
Trader trades as in BN6, START sorting your Pack there.

**Take a request right in Lan's HP.** Talk to the courier or read the
board beside him. The Request BBS shows the three clients and their
pay together. Move up or down to hear what each one wants. **FILED**
means you've already collected pay for that kind of job. Press **A** to
choose. The question starts on No. Choose Yes to take it, No to keep
looking or **B** from the list to leave with none. AsterLand's board, the club in class 6-1 and the lab's
man in town share those same offers.

Each client has five kinds of work. One day the lab wants every Mystery
Data on a layer. Another day it wants just one on each of two layers.
The club might want a pair of clean wins in a row. The NetBattler might
bet you can't finish the guardian above half HP. Pick one job for the
act. The [Data Capsule](#the-data-capsule) counts it with you as you go,
and **L** in the Net tells you where it stands. At the next visit, collect
from the client or the courier. Then you can take the next job.

<p align="center">
<img src="screenshots/home-pc.png" width="240" alt="Lan at his PC in his room: Jack in! MegaMan, Execute!!">
<img src="screenshots/home-hp.png" width="240" alt="The bridge between the Battle Lab and Virus Battler practice in Lan's HP">
<img src="screenshots/town-central.png" width="240" alt="Lan out of his front door in Central Town, his house's blue roof behind him">
</p>

<p align="center">
<img src="screenshots/home-news.png" width="240" alt="Central Town at evening, after act 2: the plaza's Mr.Prog calls the news, HEATMAN'S COPY IS DELETED!">
<img src="screenshots/home-request.png" width="240" alt="In AsterLand, the NetBattler at the request board: I need a Fire chip. Big NetBattle!">
<img src="clips/home-visit.gif" width="195" alt="As a New 3DS shows it: Lan crosses Central Town at evening into AsterLand and orders a chip at its counter, each chip's card on the bottom screen">
<img src="clips/home-sort.gif" width="240" alt="The Order Service's list sorted with START: by ABCDE, Code, Attack (SELECT, low first), Element, No., MB and ID, the clerk naming each">
</p>

<p align="center">
<img src="clips/sky.gif" width="240" alt="MegaMan walking a generated layer of Sky Area: a cyan glass catwalk onto its fields of framed squares">
<img src="clips/weather.gif" width="240" alt="MegaMan walking a generated layer of Mr. Weather Comp: its solar panels with their lights, its conveyors">
<img src="clips/acdc-bn5.gif" width="240" alt="With Battle Network 5's ROM: MegaMan walking a layer of BN5's ACDC Area, its cyan platforms and green walkways">
</p>

Each layer is a new layout of platforms and walkways in the style of one of
the game's areas. Look for the swirling portal to go deeper. A blue ring
like the one you landed on in Lan's HP takes you home.

On the way, the game's own random battles come up, with the viruses of that area. How hard
a battle is depends on how deep you are, not on the area: the viruses grow
stronger (V2, V3, SP) act by act, and a battle never holds more than MegaMan
can be expected to handle at that point. The first battles of a run, and
the first after each guardian, are gentler. Rewards follow the Busting
Level as in BN6. The battlefields are the area's own too: its panels
(grass, ice, holes), and where BN6 set them, rocks and cubes. Now and then
(a battle in forty or so) a green Mystery Data sits on the enemies' side:
it breaks at the first hit, yours or theirs, but still there when the
battle ends, it gives a rare find besides the battle's reward: most often
a chip a tier above a blue Mystery Data's, in your folder's codes where
it comes in one.

Three layers make an act. The second layer of every act always has the Net
Dealer and a Recovery Mr. Prog. The third ends in a guardian's arena, and
the room before it again has a heal and the Net Dealer. The card at the
start of each act shows the guardian waiting at its end, so you can set
your folder for it, once MegaMan knows him. A guardian he has never
battled is "???", a strong signal he doesn't recognize, until the Navis
on the net talk: a bystander on the act's first layer has heard who it
is, and every Net Dealer keeps two of a chip that answers the act (the
guardian's weakness, or a hard hitter when it has none) and says so.
Step into the arena and the Navi logs in for the game's own boss
battle. Once MegaMan has battled a guardian, in any run, he knows it:
the card names it, and on its layer he warns you of its way of
fighting from his battle data. Guardians remember how your earlier
battles went. You can see the exit pad down a narrow path past the
guardian. Take the Guardian Data left behind after the battle and the
purple cyberbarrier lifts. At the end of an act, the blue ring takes MegaMan
home to Lan's HP. As he and Lan finish talking, watch his HP climb in green. If your partner needed rest too,
you'll hear one recovery chime for both of them.

The ROUTE screen lists the ways into the next act. For
each he reads its data and its guardian's signal, naming him where he
has battled him, so you choose the fight your folder answers, and what
he senses on its first layer: a strong virus signal (a Server), someone
selling programs, a trader's call.
In the short net, once the Secret Area has been cleared in any run, act
2's also offers a dark way: act 3 in the Undernet, with one of its own
Navis, harder battles and richer data. Until then its row stands there
sealed.

From the second act, every act forks once more inside it, at its first
layer's exit pad. The ROUTE screen opens there too: the act's second
layer with its Net Dealer, NaviCust vendor and usually a heal, or a
risked layer in its place. Check the gold warning. "No shop" leaves a
heal on that route. "No shop/heal" gives up both. Follow either line
up to the same guardian. The risked layer can be the
Undernet's (tougher viruses, richer data), a dark layer where the act
offers one, or the run's Glitch layer ("???", and the exit pad itself
glitches where one waits).
The cursor never starts on the risked row.

Once a cycle ChargeMan waits at one of these pads, by the departure
board of his train, and the ROUTE screen has a third row: **Rescue
train**. It takes you past the act's second layer and everything on it,
straight to the guardian's, if you can drive. Up and down change tracks.
Pick up every Mr. Prog and keep clear of the rocks, or hold A until the
engine glows and let go to ram them. Each one left behind and each crash
turns a face red. They pay by the faces still green when you arrive, and
the fourth red one ends the ride on the layer you meant to skip. With
ChargeCross the engine glows in half the time.

The Undernet has no random battles. HeelNavis stand watch there, each
with one stretch of the walk he looks along and away from again. The
bracket on the floor is his look. Stay in it too long and he comes at
you. Go through while he looks away, or walk up to him from any other
side: the battle is the same, but part of his ground is yours. He's gone
after it. A SneakRun hides you from all of them for as long as it lasts.
Stand still with the map open and nobody comes. Walk on under it and they do.
With EraseCross or DustCross, press A right beside one: he's gone, and
there is no battle.

Robot Control Comp catches fire. When you come near a steel cube the
floor turns red and embers fly in from one side: the flames come from
there. Get to the other side of the cube and stay behind it until the
floor is itself again. A flame takes a little of your HP and the fire is
over. Each cube has one. HeatCross and SpoutCross walk right through.

Sky Area has no random battles either. HeelNavis walk their rounds
there, the same way every time. Watch one go by and step in behind him,
or run into his back and part of his ground is yours. On the act's
second layer the lights go out. You see what's near MegaMan and whatever
shines by itself: lanterns, pads, the Net Dealer, cyberbatteries. Bump
into a HeelNavi and your light shrinks. A battery fills it, and the
second one brings the power back. Stand on a floor switch and you see
everything until you step off. With ElecCross or TenguCross your light
stays full.

The two layers above a Nest are haunted, unless their area plays a game
of its own. EvilSpirits hover in a knot off the way, and MegaMan has a
few SoulWeapons for them, counted in the corner. Look at one from close
by and press A: up and down pick the weapon, A strikes, B walks away. A
red spirit goes in one hit, a yellow one takes two and a blue one three,
but a hit from behind finishes any of them. Whoever is left right beside
MegaMan bites. Clear them all and the layer has no more battles, and the
spirits and your unused strikes turn into BugFrags.

On Wi-Fi the endless net can sometimes offer **Crosstalk** in the
Undernet's place. Three signals have got mixed up. Walk from pad to
pad on the first island and watch the two lights in the corner.
Listen to what MegaMan hears with the left shoulder button.
Choose **Cut** to silence the line underfoot. Follow the blue and
pink lines in either order. Each has a side path of its own.

Your own Wi-Fi signal sets the wiring as you go in. Losing the link
after that is fine. The game never searches for nearby devices.
PortMaster handhelds, Linux, Windows and Android can offer the crossing
when they can confirm a Wi-Fi connection. Runs with a seed you entered
and weekly dives keep their usual routes.

The risked layer at an act's fork can be a layer gone dark (its row
says "Dark layer", and MegaMan says so too): a Liberation Mission of
BN5's, its board of dark panels, DarkHoles and their guardians, and a
Darkloid at the far end: one of BN5's where its ROM is beside BN6's
(DarkMegaMan among them from act 5), one of BN6's Navis without it.
Gregar's Cross Navis whose Crosses you hold come along, and with Double Team DS the Navis whose Souls you hold, as many as BN5's team of that stage has
room for (two at act 2, up to five later); where you hold more, you pick
the team as you arrive. Each takes his turn every PLAYER PHASE: walk him
beside a dark panel and press A for Liberation, his own command or Pass
to rest; R hands play to the next Navi yet to act. Hold **L** to look
round the board: the D-pad moves the view, faster with B, and the panels
the Darkloids can strike next glow red. The commands are
BN5's. Team Colonel's: Colonel's ScrenDiv, TomahawkMan's TomahawkSwing,
NumberMan's NumberCheck, ShadowMan's SneakAttack, ToadMan's LifeMelody,
MegaMan's LongSwrd; KnightMan has none, and nothing on the board hurts
him or a Navi beside him. Team ProtoMan's: ProtoMan's WideSwrd, GyroMan's
BombLiberation, SearchMan's PanelSearch, NapalmMan's Napalm and
MagnetMan's MagnetBarrier; Meddy has none of her own yet. ProtoMan
stands in BN6's own body, the other five in a HeelNavi's, as they do as
guardians. The Cross Navis borrow Team ProtoMan's: HeatMan Napalm,
ElecMan MagnetBarrier, SlashMan WideSwrd, EraseMan PanelSearch, ChargeMan
BombLiberation. A teammate's battles are MegaMan's in that Navi's Soul
or Cross from the first turn, on that Navi's own HP: if it runs out, he
leaves the board, not the run.

With BN4's ROM beside BN6's, a layer now and then holds a
tournament: on an act's first layer from act 2, about one act in four, a
Mr.Prog stands on a ring of its own off the way, as ProtoMan waits for his
duel. BN4's hologram projector stands there too, its venue's by the
tournament's title, with the first opponent's hologram over it: check it
to see the whole bracket before you answer.
He says its terms and asks, the cursor on No; a No leaves him standing.
A Yes is one try: BN4's own bracket screen, then three Navis in a row,
MegaMan's HP carried from round to round. They come from BN6's and BN5's
Navis and BN4's own (GutsMan, ThunderMan, WindMan, FireMan, SearchMan,
AquaMan, WoodMan, JunkMan, Roll, BurnerMan, SparkMan, TopMan, ColdMan,
MetalMan, KendoMan and VideoMan). A round
lost does not end the run: MegaMan is left with 1 HP, as in ProtoMan's
netbattle, and is out. Only the champion is paid, with a Navi chip (the
final's own) and a full heal.

Tournaments grow over a run. Each one won makes the next a bigger one, in
BN4's own order. Red Sun calls the first three Den Battle, Eagle and
Red Sun. Blue Moon calls them City Battle, Hawk and Blue Moon. The second
has tougher rounds and pays two Navi chips, the third pays three, and
the Free Tournament follows on either cartridge. The Navi beaten in the
last final is back in the next bracket for a rematch. One lost or left alone does not move you up.

A run is **the short net**: three acts, then the Cybeast Nest on layer 10,
about an hour. When the Nest's guardian falls, the run is won, and that
opens **the endless net**: the long dive described below, repeating
harder after its own Nest.

The endless net's first four acts visit four of Central, Seaside, Sky and Green Area, the
Robot Control, Aquarium, Judge Tree, Mr. Weather and CopyBot comps, two home
computers and the Aquarium, ACDC, Green and Sky homepages. The order is
random, but the gentler areas come first (Central or a home computer) and
the hardest last (Sky, Mr. Weather,
ACDC HP, CopyBot's comp). Then come the Undernet and the Graveyard, and
layer 19 is the Underground, the Cybeast's den: no copied guardian waits
at its end but Gregar itself, in BN6's own final battle, and Gregar SP
at the bottom of every Net after the first. After that the cycle starts
again, harder.

Once the Secret Area has been cleared in any run, Bass waits there in
every run after: BN6's dormant stone in its arena, then Bass himself, in
the form his record with you has made him (Bass, Bass SP once beaten,
Bass BX once he has fallen twice and the Cybeast once). MegaMan senses
him at the golden gate before it opens, so the fight is yours to choose;
it pays one of BN6's GigaChips.

**To earn both BassCross forms**, gather three ScrtData from blue
Mystery Data and take a dark warp to the Undernet copy. Open the golden
gate and beat ProtoMan's copy. Finish the run to earn the S mark. Return
through the gate on later runs to beat the real Bass, then Bass SP.
Listen to Chaud after each battle. Both forms open at the rematch.
Past wins count. The Nest's title mark is separate.

With BN4's or BN5's ROM beside BN6's, the endless net's deep acts can
hold **the older Net's legends**: Nebula Grey, Duo, BN4's Bass and BN5's
Bass, each his game's last boss or the superboss past its ending. In Lan's
HP before the Undernet's act, where BN4 or BN5 dresses it, or the
Graveyard's, the ROUTE screen may list the same area twice: the act's own
way, and a second row with a crown, "Stronger than a guardian" in gold, and
MegaMan's warning of what he senses. Take it and the legend waits in the
guardian's place, at his own HP, never held to the act's: stronger once
MegaMan has beaten him, stronger still on every Net after the first. His
data pays a power of your form the run lacks (a Cross, a BN5 Soul or a
BN4 Soul) and a GigaChip of his game's; lost, the run ends as at any
guardian. A run meets two at most, one a fork, and the short net none.

### Getting stronger

- **A gift to start.** Pick two HPMemory (+40 HP), an attack that fits
  your starting folder or a NaviCust program. On a personal dive, press
  **R** to review **Reroll all**. Confirm once to replace all three.
  The new HP offer has equal chances of +20 and +60. You still pick
  one gift. If your last run ended before its first guardian, Mr.Prog
  gives you an extra HPMemory before you choose.
- **Guardian Data.** An act's guardian normally leaves five HPMemory (+100 max HP), its
  own Navi chip at the version you beat (in `*` where BN6 has one and your
  folder doesn't use its letter), and a Cross or a Soul, by the run's
  form (Forms, below). Your maximum goes up at the crystal. Your HP
  refills back at Lan's HP, even if you've reached the HPMemory limit
  of 1000 base HP. At the limit the crystal skips HPMemory and a rich
  Mystery Data holds a chip in its place.
- **The NaviCust.** Guardian Data also offers three NaviCust programs, one
  from each of three builds (buster, hand, guard, field, HP), or BugFrags
  if you take none. BugFrags are what the NaviCust vendor takes, and a
  battle won with bugs on the board pays a BugFrag a bug level, five at
  most. The Undernet hides one program in a blue Mystery Data on each of
  its layers, and a Server's prize has one beside its chips. A program you already hold shows how many beside its
  name ("Held 1"), and one a copy would add nothing to (a second UnderSht
  or SuperArmor, SuperArmor beside BodyPack, Attack+1 beside AttckMAX) is
  not offered. The second and fourth acts' guardians grow the board
  from 4x4 to 5x4, then 5x5. Programs that work on the net do so on a
  layer: OilBody, Fish, Battery and Jungle bring battles with viruses of
  their element, Millions turns the green Mystery Data to zenny, and with
  Humor or Poem a second L after MegaMan's word on the way gets you a joke
  or a poem. A layout that breaks BN6's rules runs bugged,
  and MegaMan says what the bug does. A program turns with L and R only
  with its colour's Spin: each run hides one, a colour you don't have yet,
  in a blue Mystery Data deeper in, and you keep it for every run after.
  A program's compression code, once you enter it (hold RIGHT on the
  program in the NaviCust and press its ten buttons), is kept: in every run
  after, the program comes compressed, and Dad's Compression mail lists its
  code. Entered again, the code undoes it for that run, as in BN6. The
  NaviCust vendor enters one for you, 3 BugFrags for each block it takes
  off: his screen shows the shape it leaves and which of your programs
  would then fit, and a program on the board shrinks where it stands.
- **Reg memory.** Each layer before a guardian hides a RegUp, behind a
  lock or at a detour's end: Reg memory grows from 4 MB to about 20 by the
  third act, and a Regular Chip that fits (the folder's EDIT, SELECT)
  starts every battle in your hand. Winning a duel against ProtoMan earns
  Chaud's TagChip system for good: two chips tagged come to your hand
  together.
- **Forms.** A run plays one of MegaMan's forms, chosen on the setup's
  FORM row: **CROSS** (BN6's Crosses and BeastOut), **SOUL BN5** (BN5's
  twelve Souls) or **SOUL BN4** (BN4's twelve). Every guardian pays in the
  run's form: his own Cross or Soul where it is his game's, else the one
  of his kind (in CROSS, ToadMan gives SpoutCross; in SOUL BN5, HeatMan
  gives NapalmSoul), else one the run lacks.
- **Crosses.** In a CROSS run, deleting HeatMan, ElecMan, SlashMan, EraseMan or ChargeMan
  as an act's guardian gives MegaMan their Cross for the rest of the run,
  chosen in the Custom screen as in BN6. Falzar's five give theirs the
  same way: SpoutMan, TomahawkMan, TenguMan, GroundMan and DustMan, for
  SpoutCross, TomahawkCross, TenguCross, GroundCross and DustCross. A run
  can hold all ten and CROSSSELECT lists five: **Forms** in the PET's
  menu opens FORMS, where the Crosses held past five wait as spares, and
  A on one Cross and A on another swaps them, as in the folder editor,
  whenever you like and at no cost. Its other page lists the Souls you
  hold and the kind of chip each takes.
- **BeastOut.** Beat the Cybeast at the endless net's own Nest, and
  BeastOut joins the Custom screen for the rest of the run; the
  Graveyard's guardian only stirs the beast. Once the Cybeast has fallen
  in any run, the setup's HELP page can bring BeastOut from the first
  battle instead, in either net. In a Soul form the beast gives SoulT+1
  in its place: each unison lasts four turns.
- **Chips.** Mystery Data, shops and traders draw from the whole chip
  library by rarity: Megas deeper down and, rarely, a Giga. Green Mystery
  Data holds chips, zenny and BugFrags; in deep layers a blue one may hold
  ScrtData.
- **Red Data.** From layer 2, a green crystal sometimes turns red.
  Open it for a 50/50 shot at a four- or five-star Standard chip or a
  Mega. Lose the toss and you face tougher local viruses. The fight
  uses up the crystal and pays normal battle drops.
  Choose **Use Untrap** for a sure chip, or **Leave it** to come back
  later. If you already used Untrap in the PET, press A to get the chip
  right away.

### Places to find

| Place | What it does |
| --- | --- |
| Net Dealer (a green Normal Navi) | The game's shop: chips, an HP Memory and SubChips |
| NaviCust vendor (a pink navi), on every act's middle layer | NaviCust programs and a rare chip, for BugFrags |
| Chip Trader | Three chips in, one out |
| BugFrag Trader | The game's BugFrag trades |
| Recovery Mr. Prog | Restores HP. In Green he has two vegetables instead: press A in front of one and then the six keys it shows, before the clock runs out. Every key you get heals MegaMan a little, all six a third of his HP. SlashCross and TomahawkCross have longer |
| Server | A strong virus signal: an optional harder battle that pays your pick of a chip that attacks, one that helps, one of either kind or a NaviCust program, named before you fight. From the fourth act it may hold an SP Navi. Never on the first layer |
| Golden gate | Three ScrtData open the Secret Area in Undernet Zero; once it has been cleared, Bass waits behind it |
| Sealed gate | From the third act: sealed with a Navi's code, which deleting him twice as a guardian earns, in any runs. Once earned, every such gate opens to his SP, whose chip is the prize |
| Collector's vault | From the second act: its lock opens for a Library of 30 chips (60 in act 3, 90 later), and it holds three rare chips, one to take |
| Virus Battler (a Mr.Prog of his own colour) | BN6's Virus Battler, at a side path's end on an act's first layer in about half the acts from the second. Your stored viruses fight his pair on their own. Entry costs zenny (500 to 3000 by act), each win adds that much to the pot, and after each win you take the pot or fight on; a loss or a draw loses it. A whole series won pays the pot, and once a run his BN6 prize. The first one you meet gives you the BtlrCard. Once you hold the card, a HeelNavi up the second staircase in Lan's HP lets you fight any round of any Battler's series for practice, picked on his screen (L and R turn the series): no entry, no pot, no prize, nothing kept |

A Net Dealer with healing in stock sells **one healing SubChip**.
AsterLand sells one per act. Heal25% restores a quarter of MegaMan's
current max HP, with a 50 HP minimum. Heal50% joins the shops in act
two if max HP is above 100. Heal100% fills the bar. The PET shows the
actual gain before you spend one. At 400 of 1,000 HP, the three leave
MegaMan at 650, 900 or 1,000 HP.

### What carries over

MegaMan starts every run as strong as the first time: what runs leave
behind is options. From the second run, NEW GAME opens a setup in three
pages, RUN, HELP and EXTRAS: L and R turn them, NEXT at a page's foot
goes on to the next, JACK IN! at the last's starts the run, and START
starts it from any page. RUN holds:

- **Net:** the short net, or the endless net once a short one is won.
- **Folder:** the starting folder. The row turns through all eleven and
  counts the open ones ("Folder 3/11"). An open folder says what it plays
  like. A locked one is shown too, dim behind a LOCKED tag: you can look
  at it, not take it, and under what it plays like stands a hint at the
  kind of deed that opens it ("Opens when something big falls"), never
  the deed. The deed is out in the Net: a bystander on a layer may tell
  how one opens, as a friend's story, and from then on the setup and the
  run's summary say it plainly ("Delete any guardian to open it"). When
  three runs have ended with nothing new heard, the Endless Net BBS in
  your mail posts the next one. Each opens in any run and stays open:

  | Folder | What it plays like | To open it |
  | --- | --- | --- |
  | Standard | BN6's own starting folder | Open from the start |
  | Blade | Swords in S for LifeSword; nothing reaches the back row | Delete any guardian |
  | Storm | Elec chips: double on Aqua foes, plain on the rest | Delete an Aqua guardian (SpoutMan or DiveMan) |
  | Z-Canon | Three Program Advances in codes in a row (GigaCan1, WideBrn1, FlmHook1) and LifeSword's three swords; most of it hits close | Use a Program Advance |
  | Busting | Heavy hitters in L and R, and no Recovery chip | Clear an act without using a Recovery chip |
  | Lean | Seven kinds of chip in B or \*: any five make a hand, and little else | Reach layer 10 |
  | Steady | BN6's ExtraFolder with four Recov30: a step up from Standard, in few codes | Reach act 3 |
  | Navi | BlastMan, DiveMan and CircusMan with small chips in their codes and help to hold a foe; the rest hits soft | Use a Navi chip |
  | Ember | GrasSeed's grass, then Fire chips on it for double; short reach | Delete a guardian in HeatCross |
  | Tide | Aqua chips in A and T: double on Fire foes, bubbles and ice to hold one | Delete a Fire guardian (HeatMan or BlastMan) |
  | Breaker | AreaGrab, CrakShot and Geddon in A and B: the enemies' panels grabbed or broken, little damage, and holes on your side too | Win a battle with the enemies on three panels or fewer (a hole counts as none) |

  Chips the net gives lean to the codes the folder holds most: the chip
  comes as it rolled, in one of those codes where it can.
- **Form:** CROSS, SOUL BN5 or SOUL BN4 (Forms, above). A first run is
  CROSS. SOUL BN5 opens once one of BN5's Navis has fallen as a guardian,
  SOUL BN4 once one of BN4's has. The row names the best threat rung won with each form. In a
  Soul form the Standard folder is that game's own starting folder.
- **Power** is the one slot for what you bring from the first battle.
  In CROSS, choose a Cross whose Navi you beat as a guardian. In a Soul
  form you can pick a Soul you won earlier. Guardians still give their
  usual rewards.
- **BassCross and SolCross** fit the Power slot in **all three forms**.
  Changing Form keeps your special power. Choose a different Power to
  replace it. The PET's Forms screen lists it under UNITE. Give up a
  non-elemental attack chip to UNITE for three turns with **BassCross
  Gold** (Shooting Buster) or **BassCross Silver** (Hell's Rolling).
  For **SolCross**, register Django, DjangoSP and DjangoDS in the
  Library. DjangoDS waits at a flame of darkness on a BN5 layer once you
  carry a DarkChip. Give up a GunDelSol or Django chip to UNITE, then charge
  the buster for GunDelSol.
- **Threat:** ten rungs that each add one constraint (stronger viruses
  from act 2, fewer heals, dearer dealers, EX guardians, SP Navis in
  Servers, Mystery Data of chips only, half the Chip Traders, drafts of two
  programs, four HPMemory a guardian, a second guardian below the short
  net's Nest), each opened by winning on the one below.
- **Seed:** Random, a new net each time, or a seed you type for a race.
  A on the row types eight digits (0-9 and A-F): Up and Down turn one,
  Left and Right move, A keeps it, B puts the row back. Left and Right on
  the row bring back the seed you typed last. Anyone who types the same
  seed with the same setup, the same ROMs and the same version gets the
  same net: its areas, guardians and layers. A typed seed's run opens
  nothing and sets no record, as it could be learned by heart. Every
  run's seed stands on its summary's RECORDS, so a good one can be passed
  on.
HELP holds the helpers, each on or off: two more
HPMemory at the start, a heal on every layer, gentler battles, and All *: every chip of the run in *, the wildcard, so any five
go in a hand and every Program Advance forms from its chips in order.
Once the endless net's own Nest has fallen, a fifth: BeastOut from the
first battle. Helped runs count for everything.

EXTRAS holds what the run adds to BN6, each on or off, all on unless you
switch one off: Liberation (BN5's Liberation Missions on a dark layer),
Tournament (a rare event on a layer: three Navis in a row for a champion's prize,
with BN4's ROM, on BN4's own bracket;
[A run](#a-run)),
Glitch (the rare Glitch layer), Virus Battler, DarkChips (the flames of
darkness), where another game's ROM is read, Older nets (its areas,
Navis and viruses in BN6's net), Seasonal (the time of year: a run
begun in December has snow falling on Central Town, frozen battlefields
in the Net, Dad's holiday mail and gift, the town's people in a
holiday mood, and with BN4's ROM ColdMan among the deep acts' guardians),
and Area games (the Undernet's lookouts, Green's vegetables, Robot
Control's fire, Sky's patrols, the EvilSpirits above a Nest and
ChargeMan's train; off, the Undernet and Sky have random battles, Green a
Recovery Mr. Prog's patch and the others a quiet floor, like any other
area, and no train stops). A run keeps what it was started with, counts for
everything, and its summary names what was off.

**What does the Chip Archive take?** Mr.Prog introduces himself on
your first jack-in to Lan's HP. Look for him across from Requests.
When you return after a Guardian, he files one spare per missing code.
He checks all three folders first. He also leaves enough food for your active
partner's next form if you have it, keeping preferred chips first. **Filed +3** above
him means three new codes, even if none finished a chip.

Check the terminal or talk to Mr.Prog. Use **L/R** to switch pages.

- **Ready** lists each spare you can send. Choose one or use **Send all**.
  Both ask first. Only a single pick lets you spend a chip marked **Food**.
- **Missing** shows the codes you've filed and the ones you still need.
  Filing Cannon A puts A under **Filed** and leaves B, C and \* under **Need**.
  Choose **Track** on Cannon and the tag above Mr.Prog shows **Cannon 1/4**.
  When it says **Cannon done**, check the desk to see the complete set.
  You can switch chips or stop tracking whenever you like.
- **Done** lists the chips you've finished. The gift meter counts these.
- **Menu** has **Auto filing** and **Send all**. Auto
  starts on. Turn it off here to save spares for trades. You can still
  send chips by hand.

Send every code of a chip (Cannon A, B, C and \*) to archive that kind for
good. At ten completed kinds, the Archiver sends a matching attack
when he has one. Dive support covers the rest. At 25 kinds the chip
gift can include an extra chip and at 50 it can include two. The
Archiver favours codes your folder uses. Pick the chip row to take
the whole pack.

**How do I get more viruses for the den?** With Virus Battler enabled,
look down side paths on the first layer of an act, starting on Layer 4.
The first Virus Battler you talk to gives you the **BtlrCard** with
**Mettaur and Gunner**. You can turn down the paid match and keep the card.

Once you have it, look for **Rare** viruses on dives from Layer 7 onward.
Delete a Rare or Rare 2 from a family you don't have and win the battle.
When you get **new Virus Data**, that family is yours across runs.
On a weekly dive the card is the Battler's, and what joins it is gone with
the dive.
Back on the layer, watch it warp from your card into the garden in the
[Data Capsule](#the-data-capsule) as you walk. In Lan's HP, take the last turn on the right before the Net link.
The blue ring beside Mettaur takes you to the **Virus Den**. You can
also talk to Mettaur. Visit your new friend, team up or pick it for a
Virus Battler match. Each new family starts at V1. Later forms come
from **Grow** on its card. Take the matching ring back or press **R**
to return to the same landing.

Every chip MegaMan holds joins the Library, which every run's PET shows
whole, a page per game: Left and Right turn from StdChip to MegaChip and
GigaChip and on to BN5's pages and BN4's, **L** and **R** move the list a
screenful, as in BN6's own Library. Each page is
that game's own Library in its own numbers, counted against the chips a
run can hand out today, and a chip two games share fills its place on
both. A class whole turns its count gold. A Chip Trader's prize is new to
the Library first, and the summary counts what a run added. The NaviCust programs MegaMan has run with come
back too: a later run's program vendor lists two of them first, and the
Spins found, one a run, turn their colour's programs in every run after. The run's
summary is a two-tab PET screen (**RESULT** and **RECORDS**; **L** and
**R** switch tabs, **A** turns from RESULT to RECORDS and again to leave):
**RESULT** showcases what ended the run — the guardian's mugshot or a live
1:1 battle snapshot of the virus that deleted MegaMan, its remaining HP
bar and a compact telemetry strip — while **RECORDS** lists what the run
opened (marked NEW), the closest goal, the helpers it had and your run's
loadout when nothing unlocked. Milestones put BN6's
own marks in a row above the title's logo: Gregar for a won short net,
Bass's emblem for the endless net's Nest, the S for the Secret Area,
ProtoMan for a win on the top threat rung, STD, MEGA and GIGA COMP for a
class of the Library complete.

### The Navi Log

Choose **NAVI LOG** on the title screen, go right from ChipFolder in
the PET or press **SELECT** on RECORDS after a personal run. Where you
can save video, press **SELECT** in the log to switch between Emblems
and [Replays](#saving-a-battle-clip).

On the **Emblems** tab, press or hold **L** and **R** to turn the pages.
On a keyboard, **Q** and **E** turn pages by default. The **R** key on
the other tab means **SELECT**. The marks under the grid stand for the
pages. A gold mark is a finished page and a red one has something new. Tap
a mark to go there.

Move over an Emblem to see its goal. Press **A** to pin the goal for
MegaMan to remember on **L** in the Net. The
[Data Capsule](#the-data-capsule) tells you when a pinned goal's count goes
up. Press **A** again to unpin it. When a socket lights up, press **A** to
hear what MegaMan remembers about that moment.

Listen for a chime and watch for **NEW EMBLEM** in the
[Data Capsule](#the-data-capsule). Press its button while it shows or tap
it on a touchscreen. The log opens on that Emblem. **B** takes you
straight back to the field. If the run ends as you earn an Emblem, look
for it on RECORDS and press **SELECT**.

All three personal runs share the Navi Log offline. Each of the 98
Emblems records a goal once, and its grade says how hard it is: Standard,
Mega or Giga. Clients pay for requests during a run. Emblems give no
rewards. Losing or abandoning a run leaves the log intact. Try a
five-second clean win, a guardian finished in a Cross, a round of every
game in the Virus Den or a new starting folder. Look for **WON** when
choosing a folder you've already taken through the short Net. Weekly dives
have their own rules and typed seeds keep no personal performance records.

### MegaMan's colours

**Colours** in the PET's menu opens a screen for MegaMan's look. His
plain body has three channels: **Armour** (his helmet, arms and legs),
**Suit** (his bodysuit) and **Accent** (the gold of his fins and emblem).
Each takes any of the sixteen colours of a palette you own, or PLAIN, the
channel as BN6 draws it; his outline and his skin stay as they are. A on
a channel opens the palette's grid, **L** and **R** turn through the
thirteen palettes, and MegaMan wears the colour under the cursor as it
moves: A keeps it, B puts the old one back. A palette you don't own yet
can be tried on him there, not kept, and the box says where it comes
from. Three looks are kept, A to C: Left and Right on the Look row change
the one he wears, and A there copies it over another or sets it all
plain.

He wears the look on the field, in battle, in a chat box and on the
Custom screen. A Cross, a Soul and BeastOut keep their own colours, and
the look is back with his plain body. It is a look and nothing else: no
battle plays differently for it.

Classic is yours from the start. The other twelve palettes are earned,
each once for good:

| Palette | How it is earned |
| --- | --- |
| Undernet | A run reaches the Undernet |
| Gregar | The Cybeast falls at the endless net's Nest |
| ProtoMan | Chaud's respect: the netbattle against ProtoMan won |
| Nebula | One of BN5's Darkloids deleted |
| Tournament | BN4's tournament won |
| Hazard | A run won on the top threat rung |
| Central Town, Seaside, Sky | Sold at AsterLand's counter beside the Order Service, 6000 zenny each |
| Mystery | A find: ColrData in one blue Mystery Data of a run, on layer 4, 6 or 7 |
| Glitch | The same find on a Glitch layer, in the runs that have one |
| Holiday | Dad's gift at home in a run begun in December (the Seasonal extra on) |

A run hides one such find at most, never a palette you own, and a dive
of the week's DeepNet earns no palette. MegaMan says where a new palette came from, the first
one brings Dad's mail **Colors**, and a profile from before palettes gets
the milestones it already holds at its next start.

Other players see your look. In the Net Square it goes with your name,
and the players around you are drawn in theirs. A part of the Square has
room for only so many looks at once (in the plaza three besides yours,
nine in Trade Central, ten on the stage): the nearest players get
theirs, and the ones farther off are drawn in BN6's blue until they come
nearer. On the week's DeepNet the other divers on your layer wear
their looks the same way, your crew first, as many as the layer has room
for. In a NetBattle each MegaMan wears his player's look on both
screens, with your own face in the emotion window; in a Team NetBattle
fought side by side, all four keep BN6's colours.

### The Battle Lab

Every virus MegaMan deletes adds to his battle data on its family. At
eight, of any version, in any run, the data on that family is complete.
Once it is complete on three families, Dad's lab sends one of its Navis
to Lan's HP, a teal one beside a glass capsule in the back left corner:
there from the next run on, and Dad's mail on the first layer says so.

Talk to the Navi to set up a test battle:

- **FOES:** the families with complete data, each in a version MegaMan
  has deleted (Left and Right turn it). A lifts one onto the foes'
  panels and sets it down; A on a foe set takes it off. Four at most.
  A family still short shows its count, "5/8".
  Navis follow the viruses. As soon as you face a guardian, the Lab
  can copy that version, even if you lose. If HeatMan EX ends your run,
  you can practice against him in Lan's HP before the next dive. Meeting
  him in a tournament round counts too. His NaviCode still takes two
  wins. Bass and the Cybeast need a win in the form you want to fight.
  Winning the netbattle against ProtoMan also opens his V1. A Navi
  fights alone.
- **FIELD:** A turns the panel under the cursor to its next type; the
  row below takes one of BN6's own fields whole.
- **STAGE:** the background, the song, the folder (MegaMan's own or
  the Lab's) and — once your profile has met a SciLab Link Relay —
  **Real-Op: Off / On** to test fights in Real Operation (Left and Right
  turn each).
- **SETS:** four sets are kept with their best win. A takes one in hand.
- **BATTLE!** at the foot, or START.

It is a test: nothing in it can delete MegaMan, it pays nothing, and the
run is afterwards exactly as it was, HP and all. L on the Custom screen
(or SELECT during a Real-Op test) leaves at once. MegaMan fights with the NaviCust he holds, and with his
folder or the Lab's own: A on STAGE's Folder, turned to the Lab's, opens
BN6's folder editor with every chip your profile has held in any run, in
each of its codes. The run's folder and Pack stay as they are.

Turn **Real-Op** on and open the Lab's folder to find **CannMode**,
**SwrdMode** and **FinalGun** in the Pack. The first two cost half a gauge
and give MegaMan eight seconds with Cannon or LongSwrd. FinalGun takes a
full gauge and charges for two seconds before firing. Your edits to this
folder last for the visit. Switch Real-Op off to see your usual Lab folder.

Back in the Lab you see the time, the busting level and the HP lost, and
a set keeps its best.

### Real Operation (SciLab Link Relay)

On Act 2 and deeper first layers, a **SciLab Link Relay** can spawn off
the main path. Taking it starts a live **Real Operation** (BN4.5/BN5's
Operation Battle inside BN6's own engine, no extra ROM needed) across
three escalating Protocols (virus squad, Rogue Navi, Overclocked EX/SP
Navi) with spared 1 HP defeat. MegaMan moves, dodges and fires on his own
while you call `BACK`, `MID` and `FRONT` orders and slot chips live from
the 3-slot Battle Chip dock at the foot of the screen (each cartridge
showing its class, icon, name, code, element, boosted damage and
quarter-cost gauge; **Options › Game › Real-Op HUD** switches between
**Detailed** and a cleaner **Simple** view that still shows code and
damage). Clearing a Protocol pays a folder-aware `SYNCHRO DATA` pick
(Protocol 1 targets missing third chips for two-of-three Program Advances
in your folder) and unlocks **Real-Op** on the Battle Lab's `STAGE`
screen.

### Lan's friends

Come home after your first battle with a guardian, won or lost, and there
is a mail from Mayl: **The ducks!** Meet her at the LevBus stop in Central
Town before dark, then check the blue bird on the plaza and choose who to
see first, Dex in class 6-1 or Yai at AsterLand. See both and the bird
calls everybody together.

After the first walk Roll has the **NetCafe** open, day and night, and
everything in it is free.

- **Talk** to the Navi at the table and choose what the two of you do from
  now on. Come back after a dive and they have something on their mind.
  Then go and see their operator in town. That's where Dad calls the two
  of them to work.
- **Play** their own game. There's nothing to win or lose in it.
- At the counter, have a coffee, save somebody a seat for next time or
  take the orders yourself.

Dad's work is getting lost Navis out of the Endless Net, so you run into
the friends near the entrance of a layer. Walk past or stop. The first two
times you only talk. After that each of them needs a minute of your help,
on every dive.

| Layer | Who | What you do | What you get |
| --- | --- | --- | --- |
| 1 and 10 | Roll | Follow a frightened caller's song up and down until they aren't afraid any more | Her chip |
| 1 and 10 | Mick's Navi | Shine a light beside the ones who hide, never at them, until they come out | A NaviCust program |
| 4 and 13 | Glide | Point the way home at the forks of this layer | The act's Mystery Data on your map |
| 4 and 13 | Tab's Navi | Pack a box for somebody who can't walk any more | One of three good chips, for zenny |
| 7 and 16 | GutsMan | Fight for a cornered Navi. Pick the virus you take and he hammers the other | His punch, or his Navi chip after the first time |

Past layer 19 the count starts again. The two of a pair take turns from
dive to dive. On layer 1 the present takes the place of Mr.Prog's Dive
Gift, so have a look at both. GutsMan's battle is a real one, with your HP
and your folder. The other jobs can only cost you the present.

What they remember about you stays from run to run and is in your
[backups](#moving-saves-between-devices). The week's DeepNet has none of
them.

### Saving and losing

**NEW GAME** uses a free slot. Keep up to three runs, in any mix of
short and Endless nets. Your existing run becomes 01. A new run appears
when it first saves. Quitting before that first save or
canceling setup leaves every saved run in place.

To switch while playing, choose **Options → Game → Return to title**.
Pick **RUNS** and press A on a run. The list shows its starting
folder, layer, time played and where you'll resume. Highlight a run
to see when you last played it in local time. An older save may show
**File date** instead. Copying a file can change that date. Each run keeps its
own folder, pack, HP, zenny and partner trip. Runs share your Library,
unlocks, records, Archive and Virus Den. A win or a deletion ends just
that run.

An unfinished weekly dive has its own slot in **RUNS**, called **Weekly**.
It's apart from your own runs and takes nothing from them. You can resume
it offline. If you have both kinds of save from an older build, the
first **CONTINUE** picks your most recent playable personal run.

To free a personal slot, highlight that run,
press Start for **Manage**, choose **Abandon run** and confirm **Yes**.
This is permanent. A full list never replaces a run for you. If a run
cannot load, its slot stays reserved until you remove it.

The run is saved each time you arrive on a layer and as a guardian's
Guardian Data appears ("Run saved" shows at the top), and again when
you quit while MegaMan is free to move on a layer (not in a battle, a
talk or a guardian's scene; the quit prompt says which); CONTINUE brings
you back to where it was saved. The PET's Save saves the run where
MegaMan stands; its E-Mail keeps Dad's mails: the dive's report, your
records against every guardian, and the battle data on each one you have
met. When MegaMan is
deleted the run is over: the title screen shows how deep you got, how many
viruses and Navis you deleted, and your best depth. When the short net's
Nest falls, the run is won.

Saves live in `savedata/` in the data folder: `ports/cyberworld/` on a
PortMaster handheld, `~/.local/share/cyberworld-endless/` on Linux
(the Flatpak's under `~/.var/app/`), `%LOCALAPPDATA%\cyberworld-endless\`
on Windows and `~/Library/Application Support/cyberworld-endless/` on a
Mac, where uninstalling leaves them. A phone or tablet keeps a copy in its
ROM folder or a folder you choose, and **SAVES** on the title exports one
file on every system ([Moving saves between devices](#moving-saves-between-devices)).
Import and Undo swap the whole set of runs, the dive and the profile together.

### Saving a battle clip

On a run battle's **RESULT**, press **SELECT** for **Save video**. If the
battle ended your run, wait for **RESULT** after GAME OVER. You can still
switch back from **RECORDS** before leaving the summary. On **RECORDS**,
the same button opens **NAVI LOG**. Close the log to return to the record.

The game renders the video with battle music and sound effects only when
you ask. **B** cancels the export. You can try again while the result is
open. Leave the result and the game forgets the unsaved battle.

The clip opens with MegaMan in his first fighting form and colours,
facing the enemies in that battle. A faint gold infinity mark stays in
the top right during play. Pause on the closing logo to scan the QR
code for the [download page](https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/download/).

In a race against ProtoMan, the opening gives you his time to beat.
Both clocks appear during the fight. In a no-hit race, **NO HITS**
changes to **HIT** if a hit counts against you. The closing card shows
the verdict, so you can see how you won the battle and still lost the
race. A NetBattle against ProtoMan has no clock.

**Watch a saved battle.** Open **Navi Log** on the title menu or the
PET. Press **SELECT** to switch from **Emblems** to **Replays**, or tap
the Replays tab. The newest clips come first. **L** and **R** turn pages.

Rest the cursor on a thumbnail for a short, silent preview. You can
also hover with a mouse or tap a different clip to select it. Press
**A** or tap the selected clip to watch from the beginning with sound.
Press **A** to pause or resume. **B** returns to the same clip in the grid.

**Share a clip.** When **Share** appears beside the selected clip on
Android, iPhone, iPad or Mac, press **START** and choose an app.
On other devices, press **START** for **File** to see the folder and
filename. On Windows and Linux, press **A** to copy the path and
paste it into a file picker, for example when attaching a video in
Discord.

On Android, sharing appears when an app can receive the video. Press
**SELECT** again on RESULT to share immediately. Cancelling leaves
the video in Replays. Android keeps it in the app's private
`files/data/replays/` folder, outside Gallery and your ROM folder.
Share a copy before uninstalling the app.

On other devices the `replays` folder sits beside `savedata`. Look for
a `.mov` file starting with `win-` or `loss-` followed by the date and time.

| Device | Default replay folder |
| --- | --- |
| PortMaster handhelds | `ports/cyberworld/replays/` |
| iPhone and iPad | Files → On My iPhone or On My iPad → Cyberworld → replays |
| Windows | `%LOCALAPPDATA%\cyberworld-endless\replays\` |
| Mac | `~/Library/Application Support/cyberworld-endless/replays/` |
| Linux | `~/.local/share/cyberworld-endless/replays/` |
| Flatpak, including Steam Deck | `~/.var/app/io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless/data/cyberworld-endless/replays/` |
| Switch | `sdmc:/switch/cyberworld-endless/replays/` |
| PS Vita | `ux0:data/cyberworld-endless/replays/` |
| PS4 and PS5 | `/data/cyberworld-endless/replays/` |

On a nightly build, look in `cyberworld-nightly` on PortMaster or
`cyberworld-endless-nightly` on Windows and Linux. If you chose a data
folder with `--data-dir`, look in `replays` there. Nothing uploads
automatically. Save backups don't include videos.

Available on PortMaster handhelds and other native mGBA builds except
New 3DS. The browser, PSP, Battle Lab, Virus Battler and online Arena
don't offer this action.

### Moving saves between devices

Press L on the title (Q on a keyboard) to open **SAVES**: three pages,
**CLOUD**, **CODE** and **FILE**, turned with L and R (or a tap on
their tabs), each a short list with a box that says what the line under
the cursor does. Whichever way saves come in, both are shown side by
side first, yours are kept unless you choose **USE THOSE**, and START
(**START:UNDO IMPORT** on the band, after a Yes) brings back what an
import replaced. Runs from two devices are never merged; controls,
screen settings, volumes and your statistics answer stay on each.

**FILE.** **Export** writes your progress, unlocks, Library, records and
the current run's checkpoint to one file, `cyberworld-endless.cwsave` (no
ROM in it). Copy it to the other device, start the game there with your
own ROMs and choose **Import**. In the browser, **Save backup** in the
player's menu opens SAVES over the title, and **Load backup** opens it
with the file chooser.

**CODE.** To move them once without a file, choose **Send**: the game
puts that same file on its server and shows a ten-digit code. On the
other device, within 15 minutes, choose **CODE › Receive** and type the
code (the keys on the screen, or a keyboard's digits). A code works
once. The file is locked with the code before it leaves, so the server
cannot read it, and it is gone once received or after its 15 minutes.

**CLOUD.** To keep them synced for good, as Steam Cloud does, choose
**Turn on** on one device, then **Add a device** there and type its code
under **CLOUD › Link with a code** on each other one. From then on each
device fetches the newest saves as the game starts (the title waits a
moment for it) and sends its own a few seconds after every save and as
you close it. Only where two devices both played since they last synced
does the game ask which saves to keep. The saves are sealed on your
device, so the server cannot read them; cloud saves nobody fetches or
sends for 180 days are deleted. **Unlink this device** stops it on one
device, **Delete cloud saves** removes them from the server. Every system
with the Net Square sends, receives and syncs, the browser too; it needs
a connection to the official server, and nothing else of yours goes with
it.

On Android, an iPhone or an iPad the game keeps that file in your ROM
folder, or one you choose with **FILE › Folder**, a few seconds after
each save. After a reinstall, choose that folder again: the game finds
the copy and offers it back. It never writes over a file another device
left there, and asks once which saves to keep. **Auto-copy** turns the
copy on or off; elsewhere it starts off and goes to Downloads (a PC or a
Mac) or the data folder (a PortMaster handheld, the 3DS).

The game refuses damaged files and files from a newer version. Your
current saves stay as they were.

### Online: the Net Square

Other players' MegaMen meet in a **Net Square**, a net of its own on a
server: up to eight in a channel, who walk, say a phrase, read each
other's cards, trade a spare chip, NetBattle and watch each other's
NetBattles, and dive the same net each week. Every system goes online,
the browser too. Nothing there changes your run: no battles of the net,
no heal, no shop, no saves. What comes home is a chip you traded and
what you changed in the PET there: a folder, the NaviCust.

<p align="center">
<img src="screenshots/online-square.png" width="240" alt="Eight players' MegaMen round the Net Square's landmark, their names over them, Hello! and Nice build! in bubbles">
<img src="screenshots/online-trade.png" width="240" alt="Trade Central's chip trade: You and Them, each chip's card, and Deal! lit">
<img src="screenshots/online-battle.png" width="240" alt="A NetBattle between two players' MegaMen in the Net Square's Arena">
</p>

#### Going online

The way there is the white Online Gate off the middle crossing in Lan's HP, where
every run begins after the jack-in and where MegaMan comes home after
each act. Step on it. The first time, the Mr.Prog who keeps it asks for
the name other players will see, says what the server learns (your
PET's address, that name, and MegaMan as he is) and asks before you go,
the cursor on **No**. After that MegaMan asks each time. Yes saves the
run right there, and you go; the gate flickers while the server answers,
and B calls it off.

**R**, or the pad you arrived by (step on it, or A facing it), takes you
home. MegaMan is back on the
gate exactly as he left it; if the game was closed in the Square, the
next CONTINUE puts him there.

**START** opens the PET in the Square as anywhere: edit a folder before
a NetBattle, run the NaviCust, use a SubChip. What you change there
comes home with you (also if the game is closed in the Square). Save
there saves nothing new: the run was saved at the gate.

The Square lends you one **BugChain** in star code for NetBattles.
It copies NaviCust bugs to your opponent. For DarkNeo, pick `DrkLine *`,
`BugChain *` and either Bass F or BassAnly F. You can't trade the loan.
To keep your folder edits, put BugChain back in the Pack before leaving.
Otherwise you'll go home with the last set of folders you had without it.

The keeper changes your name or the server: the official Square (he
asks first, the cursor on **No**), or another one's address (`host` or
`host:port`, as its owner gives it). A Square on your own network needs
its address alone, `192.168.1.20` say: the server says it as it starts,
and an address that can only be on your network is taken as a Square
started there with nothing set (`ws://`, port 8765).
He also moves you to the next or the last channel.

#### Finding your way

Everyone arrives in the **welcome plaza** and comes back here between
trips. Meet by the landmark. The lights on the floor match the signs
that show where each route leads.

- **Trade Central** is to the upper left. Check the offers on the
  board beside the warp or by the clerks.
- **Arena Folder** marks the Mr.Prog beside the arrival spot. Talk to
  him to build your Archive Battle folder, even if you're here alone.
- **The Arena** is to the upper right. LIVE means a NetBattle is on.
  See the referee by the ring to watch.
- **The stage** is to the lower left. Step into the footlights and
  cheer with friends.
- **Weekly** marks the dock below the landmark. The portal shows how
  many Navis are diving. The way home has its own pier to the right.

The signs show a friend's name or the crowd size when there's no
event to announce. The gem you arrive on takes you back. Press **L**
and pick **Look around** to hear who's where.

#### If your connection drops

A hiccup doesn't send you home. When the Square stops answering for a
couple of seconds the game holds still, MegaMan right where he stood, and
**Reconnecting...** shows over the Square while it tries again, for up to
30 seconds (a bar shows the time left after the first five). The server
keeps your spot meanwhile: the others still see your MegaMan standing
there. When the link is back, **Back online!** flashes and you play on.
**B** on that screen gives up and takes you home at once; past the 30
seconds you go home too, and MegaMan says the link broke.

A NetBattle rides out the drop: the server holds the battle with your
place, and once the link is back the two games catch each other up and
fight on from the same frame, a Team NetBattle's relay and two a side
too. If the wait passes 20 seconds the battle stops with no result for
either of you, and the card that says why stays until B. A trade that
wasn't done yet is off (nothing changes hands); a trade both of you had
already agreed to still comes home with you. On a dive of the week's
DeepNet the layer goes on without the link ([The week's
DeepNet](#the-weeks-deepnet)).

If the gate says **a newer version is out**, the server runs a newer
version of the game than yours: update from the game's download page. If
it says the Square's server is behind, its host has to update it. If it
says the Square is **under maintenance**, its host has closed it for a
while, and the sign on the gate says until when.

PSP plays offline. On New 3DS you can visit the Square, trade, and
dive into the week's DeepNet. Fighting and watching NetBattles require
a system that can run both players' games at once.

#### In the Square

The welcome plaza with a landmark in its middle (a statue, a monument or
a giant cybertree, by the server), its board and the pad home, and warps
to Trade Central, the Arena's ring with its stands, and a stage.
In Sky Area, stairs lead up to the stage and the ring. The week's portal calls out who logs in, two Navis stroll about
(one by the market warp, one before the stage) and chat about who's here
and what just happened, and every three
minutes they parade round the landmark: walk with them. A on a tree, the
landmark, the sign or the board says what it is; the board lists who's
here, the last trade and NetBattle, the trade offers up and this week's
DeepNet.

- **SELECT** opens the emote strip: MegaMan's twelve emotes in two
  rows, the one under the cursor played by MegaMan in the window above
  with its name and whom it goes to ("AT ALPHA" when you face him). **A**
  sends it and closes the strip; **L** and **R** turn to the phrases and
  back; **B** or SELECT closes it. MegaMan performs each emote himself,
  with BN6's own poses and sounds, the same on every screen; a phrase
  goes over his head. Phrases and emotes come from fixed lists: there is
  no free text, and no one can type at you. The strip opens on the last
  one you sent, so SELECT, A sends it again. On a phone, SELECT's touch
  button opens it, and a tap on an emote or a phrase sends it; a tap on
  the window closes it.
- **Hold L and press a direction** for one of four favourites at once:
  up Wave, right Cheer, down Bow, left Laugh at first. To change one,
  **hold SELECT on the strip and press a direction**: the emote or phrase
  under the cursor goes on L and that direction (kept in `network.ini`).
  A Wave, Cheer or Bow facing another MegaMan is aimed at him; a hand
  blinks over the name of a player who waved at you, and your next one
  answers him: within five seconds, a "!!" and a sparkle between you on
  every screen. Emote together with other players round the landmark or
  on the stage, and the Square cheers, the louder the more join.
- **On a second screen** (the 3DS's bottom screen, an Android handheld's
  lower one), tap an emote or phrase to send it.
- **L** tapped holds **Look around**, where MegaMan says which way Trade
  Central and the Arena are from where you stand (both off the plaza,
  Trade Central to its upper left and the Arena to its lower left), and
  **Quiet please**, which hides everyone else's phrases and emotes until
  **Let them talk**.
- **A** facing another player's MegaMan shows his card (HP, act and
  layer, Crosses and Souls), and lets you ask him for a NetBattle, wave,
  mute or block him. Blocked players are gone from your Square.

#### Trades

**Trade Central**, a desk in a wing off the plaza, trades one of your
spare chips (copies beyond those in your folders) for another player's.
Pick the player, then your chip on the spares list, each chip's card
beside it; he picks one back, and the chip trade shows both. When you
both say **Deal!**, the cards swap and the chip is in your Pack: put it
in a folder right there, in the PET, if you like. BN5's chips trade like
BN6's. One trade a visit: the chip comes home with you before the next.
A chip you offered and then put in a folder is no spare any more: the
offer comes down.

**The trade board**, at the same desk: put one spare up with what you
want for it (anything, a chip of an element, a Sword, Wind, Break or
Cursor chip, or a Mega), and everyone in your channel reads it, there
and on the welcome plaza's board, until you take it down, leave or trade.
To answer an offer, pick it at the desk: the list shows only your spares
that fit its want.

#### NetBattles

When both systems support NetBattles, pick **Battle** on the
other player's card. Solo players can choose between two formats.

**Archive Battle** uses your saved **Arena Folder**. Look for the orange
**Arena Folder** sign above Mr.Prog by the Net Square entrance. Talk to him
to edit your folder or load a starting folder you've earned. You can play
right away with Standard. Your edits save when you leave the editor. Each chip in your Library
gives you a copy in any of its usual codes. File Cannon A and you can
add more Cannon A right away, up to the folder limit. Editing costs
nothing and leaves your run's chips alone.

Both players get 1,000 HP and a level 3 buster. Programs, forms and
virus partners sit out. Your Regular and TagChips go with the folder.

**Run Battle** brings the build from this dive. You fight with your MegaMen as
they are (HP, NaviCust, buster, Crosses, BN5's chips in your folder) and
with your Souls: UNITE on the Custom screen as in a run, and the other
player sees your Soul too. Where more than one of your folders holds
chips, MegaMan asks which goes. Win or lose, you are back in the Square
where you stood, and nothing is won or lost. The result card asks
whether to go again with the same player, the cursor on **No**: when you
both say Yes, you are back on the Custom screen in about a second, with
new hands, and the set's score keeps counting. No, B, or no Yes from the
other within half a minute, and you stay in the Square.

Before you ask, the Square shows who is free: a small mark over a
player's name says he is in a NetBattle, watching one, or at a trade,
and three bars beside his card show the link between you (bars only;
more is better). Once you ask, a strip at the top of your screen shows
his PET ringing, then his half minute to answer running down once he
reads your challenge; **Call off** on his card takes it back. When
someone asks you, your PET rings, a "!" stands over his name, and
MegaMan reads you his card before asking whether to take it; your half
minute starts only when the question is up.

**Team up** on a player's card asks him to be your partner; **Split up**
on your partner's card ends it. A Battle between two teams is a Team
NetBattle, and MegaMan asks how to fight: **One by one** or **Side by
side**; the other team hears which before it answers. One by one is a
relay: the one who asked to team up picks who goes first, without seeing
the other team's pick, then both orders are shown. The leads fight; the
winner stays on with the HP he has left and the loser's partner comes
in, until both of one team's MegaMen are deleted. Whoever waits watches
the bout from the stands. Between bouts the result card shows the
MegaMen standing and who is next. Side by side, all four MegaMen fight
on one field, two a side: the one who asked to team up leads on each
team, and his partner picks his own chips on his own Custom screen while
the leads wait for him; once anyone has pressed OK, whoever is still
picking has 30 seconds, then his picks so far are taken; the team whose MegaMen are
both deleted loses. A partner fights as his whole MegaMan: his folder,
HP and buster, his NaviCust's programs, his Crosses and Beast Out on
his own Custom screen, his Program Advances, and UNITE with his own
Souls. If a player leaves, the match breaks off with no result for
either team.

The battle answers your presses with rollback: each game runs it at
once, guessing the other player's buttons, and when his real presses
come in otherwise it rewinds the frames that guessed wrong and plays
them again. Where the other game's rollback covers the whole trip, your
keys go in on the frame you press them. Each system measures how far it
can rewind, and each player's delay is set on its own: a game on a
slower link or system keeps the delay the other needs, and the near
player does not wait on the far one's link. Each press also goes to the
server over UDP where that gets through, so a lost packet holds back
nothing behind it.

NetBattles run on computers, phones and tablets, PortMaster handhelds,
the Steam Deck, the Switch, the PS Vita, the PS4, the PS5 and in the browser.

#### Watching

The Mr.Prog by the Arena's ring tells how a NetBattle is asked for.
Once you have fought, he calls each bout as you come back and keeps the
count while you go again with the same player. While two others fight he
calls their NetBattle too (their HP, the last chips they used, the
winner). On supported systems he asks whether to watch. You see the
battle itself, a moment behind the players, from its start however late
you came. **R** shows the other side, **L** cheers, **B** takes you
back. The players hear the cheers from him after their battle. New 3DS
players get the referee's calls and the Board's post.

#### The week's DeepNet

Every Monday (00:00 UTC) each server opens a net of its own for the
week, and everyone on that server who dives it dives the same net, its
layers' random battles the same for everyone, from the same start: the short net, the Standard folder, threat 0, no helpers
and no Cross, nothing your other runs unlocked. The portal in the
welcome plaza, a purple vortex, tells you how many Navis are diving
and asks whether to join them ("3 NAVIS
DIVING! DIVE IN?"), and Yes warps MegaMan straight onto the dive's first
layer. Your first dive of a week hears the week's dates first, its
cursor on No; after that the cursor starts on Yes.

**A dive is a net of its own, not a new run.** Your own run waits where
the gate saved it, and everything you find on a dive stays on it:
chips, zenny, songs and viruses. Your settings come along. Your Virus
Den stays home and so do your partners, so everyone starts alike. You
can tell where you are by the names: the first layer's card says
**Weekly Dive**, the map's corner says **Deep Net 4** where your own
run says Layer 4, and saves say **Dive saved**.

You dive it together with everyone on the server who dives it at the
same time. Whoever stands on your layer walks there as a MegaMan, his
name over him; you walk through each other. On the layer's map each is a
round dot. A band at the foot of the screen says what happens to the
others: who was deleted on which layer, who beat a guardian, who cleared
the net.

- **Crews.** A crew is who walks with you. Stand near another diver for
  a second and you are a crew, up to four: nothing to ask, nothing to
  answer, strangers too. A dotted ring under a diver says a crew is about
  to form. Your crewmates' names turn green, each with a green ring at
  his feet, and on the map a crewmate's dot is white in a green ring,
  with an arrowhead on the map's edge when he is off it. A crew holds
  while you can see each other: walk out of sight and two seconds later
  you are out of it. A crewmate who goes on to the next layer first stays
  in for ten seconds, so a crew that goes down together arrives as one.
  A fifth beside a crew of four is told it is full.
- **The crew's plates.** Under the HP box a plate for each crewmate gives
  his name, his HP over his max HP with a bar, and where he is when he
  is not beside you: his layer ("L3"), BATTLE, BUSY (a chat, the PET, a
  shop) or HOME between acts. A second screen lists the crew over its
  map, each with his link's bars.
- **A crew's battles.** A crewmate's random battle starts at once with
  every free crewmate in it, all on one field against the viruses he met,
  each with his own folder and his own reward after; the band says whose
  it is ("Alpha's battle!"), and an ally's HP stands under his name. A
  crewmate with a chat, the PET or a shop open stays where he is. A crew
  of four fights up to about 1.4 times as many battles as a diver alone,
  each of them together. On the New 3DS you can join a crew and
  explore together. You fight random battles on your own.
- **Pulled back.** A crewmate deleted in a crew's random battle that the
  crew wins is pulled back onto the layer, once a dive: each crewmate
  still standing gives a quarter of the HP he has left, and the fallen
  comes back with the sum, half his max HP at most, and with nothing
  from that battle. A second deletion ends the dive.
- **A guardian's door.** Step into the arena with other divers on the
  layer and you wait at its door; the first one there leads, and the
  band says who waits. While the leader's crew is still on the layer,
  the door waits ten seconds for them, counting down in the band and
  calling them over: a press of A does nothing then, and **holding A**
  goes in early. After the wait the leader's **A** goes in with everyone
  waiting (up to four) and anyone's **B** goes alone. A fifth is told
  the party is full: A takes him in alone, or he waits for a place.
  While a party gathers, the plates list it, the leader first. A party
  meets the guardian a diver alone meets, his HP times the party, and
  fights him on one field, every MegaMan with his own folder and chips,
  the guardian taking aim at each in turn. A MegaMan deleted in it ends
  his own dive, even if the party wins. On the New 3DS you fight on
  your own field and share the guardian's HP with the party. If you
  lead on a New 3DS, everyone fights on a separate field.
- **A dropped link.** The dive goes on while the link is down. The band
  says **Reconnecting...**, then that you dive alone, and the game keeps
  calling the Square for as long as the dive lasts; **Back online!**,
  and the others are there again, your crew forming as before. Of a
  crewmate whose game went away the band says his signal is gone, and
  that it is back when he returns.
- **Traces of the week.** Where a diver was deleted this week a skull
  burst stays; **A** on it says who and to what. **R** on a layer opens
  the phrases you know from the Square: **A** leaves one on your panel
  for everyone diving after you, who can wave at it.
- **Mystery Data** sit in the same places for everyone and each of you
  opens your own. The band names the week's first to open one, and those
  others have opened sparkle.
- **Busting.** After a battle won the band says your time and your place
  among the week's divers who fought the same battle.

Your personal runs wait in their own slots. If you played the dive
last, **CONTINUE** shows its layer (for example **Weekly L3**). You can
also pick **Weekly** in **RUNS**. Either way you land at your checkpoint.
If the Square answers, you see the other divers on your layer and your
crew forms again when you stand together. The
portal also offers an unfinished dive: Keep diving, Start over or Not
now. Divers don't trade.

A dive's end has a RESULT of its own, WEEKLY DIVE on its band: the layer
reached, the crew's battles fought and won, and the dive's place on the
week's Board. How deep you got goes up on the Board as your dive ends,
with no visit to the Square needed: the week's
eight deepest dives (a **+** beside a dive that fought a guardian as a
party, a **\*** beside one its crew pulled back), your own best and its place, and last week's three; who is
diving right now and on which layer; and the week's fastest busts of
each guardian, alone and by party size. Dive as often as you like; your
best counts. The board says the layers are as players report them, and
nothing is won for one. A dive unlocks nothing and counts in none of
your records. **RECORDS** says where to pick up your own run again:
**CONTINUE**, or **NEW GAME** if you have none.

#### Servers

Anyone can run a Net Square: the server is a small program of its own,
in Python, with ready builds for Linux, Windows and macOS and a Docker
image, and it never needs a ROM or sees a save. For a LAN party, unzip
it on one computer and start it: nothing needs setting, and it names the
address the others type at the gate. For a Square always up, with HTTPS
for the browser and the 3DS, three commands on a server with Docker and
a domain ([server/README.md, Host your own Net
Square](../server/README.md#host-your-own-net-square) says how, both
ways and the ones between). Each server has its own channels, moderators
and week's DeepNet. Give its address to the gate's keeper to go there.

The official server asks for no account and no e-mail. It sees the
address your game connects from, the name you chose, where MegaMan
stands and his public card while you are there; your identity on it is
a key your game makes for that server alone. It keeps its trades and
the week's board, by that identity and your name, and no log of who came
and went. There is no free text, so there is nothing to report: block a
name from his card. Its rules, who moderates it, how long it keeps what
and how to have your data removed are in
[its policy](../server/README.md#the-official-server).

## Screen

The game's 240x160 picture is scaled by a whole number so it stays sharp: 5x
on the Nova's 1280x960 screen and 6x on the Flip 2's 1920x1080 screen, with
black borders around it. Where a whole number would leave it a quarter
smaller or more than the screen allows, it fills the screen instead, each
pixel's edge a little soft: on a 640x480 screen (an RG35XX Pro, an RG35XX
Plus) it is 640x427 rather than 480x320. That is **Auto**, the default.
Options' **Display** (on the title's menu, or the PET's in a run) has the
other ways on its **Scale** line, changed at once and
kept:

- **Integer**: whole pixels everywhere, every pixel the same size.
- **Fill**: as big as the screen holds, its shape kept. On a wide screen
  that is the screen's whole height, with no border above and below: a
  1920x1080 screen shows it 1620x1080 rather than 1440x960.
- **Stretch**: the whole screen, no border at all, the picture pulled from
  the GBA's 3:2 to the screen's shape (on a 16:9 screen, about a fifth
  wider than the game drew it).

`screen = auto`, `whole` (or `integer`), `fill` or `stretch` in
`settings.ini` in the data folder sets it as well. On a PC the window keeps
the same rules as it is resized. A phone held upright shows the picture as
wide as its screen the same way, over the touch controls (1080x720 on a
1080-wide phone, rather than 960x640), wherever the controls keep their
size; on its side the picture keeps its whole scale beside them. While the
touch controls are shown they keep their room, so Fill and Stretch take the
screen once they are away (a controller in hand). The 3DS fills its top
screen's height (Fill, 1.5x) unless Integer shows it at 1x, or Stretch over
the top screen's whole width. The browser player sizes the picture itself,
at the largest whole scale its window holds.

On a PC, Display's **Fullscreen** puts the game borderless over the whole
screen, as F11 or Alt+Enter do, and the game opens as you last left it
(`fullscreen = on` or `off` in `settings.ini`; `--fullscreen` or `--window`
on the command line come first).

The game runs at the GBA's 60 frames a second. A 60 or 120 Hz screen shows
every frame for the same time; a 90, 144 or 165 Hz one (a Steam Deck OLED,
many PC monitors) shows them for one refresh or two in turn, which reads as
a slight judder. **Smooth motion** mixes the two latest frames at each
refresh instead: motion is even, a little blurred, and a frame later. Turn
it on in Options' **Display** (not on the 3DS, whose screen keeps the GBA's
pace), in the browser player's menu (the two keep in step), or with
`smooth_motion = on` in `settings.ini` in the data folder (made on the first
start). A screen at 60 or 120 Hz, or one that follows the game (FreeSync,
G-Sync), needs neither.

A GBA's own screen showed the game darker and softer than a modern screen
does, and each frame faded into the next. Three lines of Display bring
that back, each off until you turn it on, as RetroArch's mGBA core and its
shaders do it:

- **Colour correction**: **GBA** shows the colours as mGBA's Color
  Correction does, a GBA screen's darker, softer ones
  (`colour_correction = gba`). The next three are libretro's handheld
  colour shaders as RetroArch runs them: **VBA**, the GBA's colours as
  VisualBoyAdvance showed them, darker still in the middle tones (`vba`);
  **DS**, the game on the first DS's screen, dimmer whites and softer
  colours (`nds`); **PSP**, a PSP 1000's or 2000's screen, as bright as
  the game's own, its reds and greens warmer (`psp`).
- **Frame blending**: mGBA's Interframe Blending. **Simple** mixes each
  frame half and half with the last; **Smart** does that only where a
  pixel flickers; **LCD** is its LCD ghosting, each frame fading out over
  the next four; **LCD fast** a lighter one with a longer trail
  (`interframe_blending = simple`, `smart`, `lcd_ghosting` or
  `lcd_ghosting_fast`).
- **LCD 3x**: RetroArch's lcd3x shader, each pixel striped red, green and
  blue with a dark line through each row, the picture a little darker
  (`lcd3x = on`; not on the 3DS). It looks best at a scale of 3 or more.

Colour correction changes everything on the game's screen, the map and
Cyberworld's own PET screens with the game's picture, so Options shows
it as you choose it; Frame blending changes the game's picture alone.
Neither touches the ROMs screen, SAVES or the touch controls. How each
matches mGBA's is in [The GBA's screen](engine/lcd.md). The battle beside
Display's lines shows each as you turn it, Frame blending on a MegaMan
flickering from a hit, as a still picture never could.

**Depth lighting**, under those lines, lights the world as the game
runs: everybody has a soft shadow in their own shape, platforms have a
lit and a dark side, flames, crystals and a charged buster light the
floor, and the sky behind lies a little out of focus. It works on the
net, in town, in battle and on ChargeMan's train. The game's pixels stay
as sharp as they are and where they are; the HUD, chat boxes and BN6's
menus stay out of the light. It is off until you turn it on
(`depth_lighting = on`), and not offered on the Vita. How it works is in
[Depth lighting](engine/voxel.md).

On the 3DS the same line is **3D depth**: the 3D slider tilts the 6×3
battlefield into true perspective at 60 fps with upright projected
fighters and a repeating cyber-background behind the stage and through
broken panels, and gives the net and town depth while keeping the HUD,
dialogue boxes, Custom screen and Battle Result crisp at the screen. It is
on as it comes (`depth_3d`); off, the slider does nothing. How it works
is in [3D depth](engine/stereo.md).

## Sound

The music and sounds are BN6's own, played by its own sound engine as a
GBA plays them: in a run by the game itself, and on the title and the
screens around it by the same engine's rules, followed note for note
([The engine's own sound](engine/emulation/engine-sound.md)). The Legacy Collection's are not: it plays recordings from
the soundtrack CDs in their place, mixed its own way, BN6's more muffled
than the cartridge (The Rockman EXE Zone's wiki). So the same song can
sound brighter here. BN5's songs and its attacks' sounds
[play as on a DS](multirom/music.md). BN6 mixes its music 10512 times a second, and what
the GBA makes of that mix carries a bright hiss above the music.
**Soft** gives the sound the Legacy Collection's balance, measured from a
recording of it on the same songs: the highs from 5 kHz up taken down as it
has them (-4.5 dB at 8 kHz, -10 at 10 kHz, -18 at 13 kHz) and the deepest
bass a little (-3 dB around 100 Hz). **GBA**, the default, leaves it as the
cartridge plays it. **mGBA** is mGBA's Audio Filter as RetroArch's mGBA
core has it: a gentle low-pass that softens the highs more the higher its
level (`low_pass = 60` in `settings.ini`, 5 to 95, mGBA's own default 60;
this game runs it at 48 kHz, where today's RetroArch core's 60 sounds
like 50 here: [The sound out](engine/sound-out.md)). Choose in Options'
**Audio** (on the title's menu, or the PET's in a run): Left, Right or A
on **Sound** changes it at once, so you hear it, and it is kept. The
browser player's menu has a **Sound** button too, and `sound = gba`,
`sound = soft` or `sound = mgba` in `settings.ini` in the data folder
sets it as well.

### BN5's music from the GBA

BN5's songs come from Double Team DS. The GBA games have their own versions
of them. If you like those better and have **Team Colonel** or **Team
ProtoMan** as an unmodified `.gba`, add it beside your three ROMs. You still
need Double Team DS for everything else.

- **PC or Mac.** Drop the file on the title or on the
  [ROMs screen](#the-roms-screen). The music changes at once.
- **Android, iPhone or iPad.** Press BN5's cartridge on the ROMs screen, then
  press it again to pick the file. This works on a PC or Mac too.
- **Browser.** Drop the file on the page before you press **Play**, or click a
  cartridge there to pick it.
- **Handhelds and consoles.** Copy it into the folder your other ROMs are in
  and set **BN5 music** to **GBA** in Options' **Audio**.

Options' **Audio** has **BN5 music** from then on, **DS** or **GBA**. It
changes the song that is playing, and it is kept (`bn5_music = ds` or `gba`
in `settings.ini`). The line is only there if the file is, so if you don't
see it, the game hasn't found one. On GBA you hear those songs on the layers,
in battles and in the Jukebox. The five extra battle themes and the sound
effects stay the DS's. A NetBattle has BN6's own music, as before.

### Output and levels

**Output** lays the sound out for where you listen:

| Output | For |
| --- | --- |
| **Speakers** (the default) | The game's stereo as it plays it. |
| **Headphones** | Each ear hears a little of the other side, lower and a moment later, as from speakers in a room (bs2b's crossfeed): easier on long sessions in headphones. |
| **Mono** | Both sides the same: one speaker, one earbud, or hearing on one side. A GBA's own speaker played it this way. |

`output = speakers`, `headphones` or `mono` in `settings.ini` sets it too.

**Music** and **Effects** each go from **10**, the game's own level, down
to **1**, every step 3 dB quieter, and **Off**. Left and Right stop at
the ends, so the sound never jumps from silence to the loudest; A goes
round from 10 to Off. Turn the music off to play your own over the game:
its songs fall silent and its sound effects play on, the menus', the
chips' and the battles'. With both off the game makes no sound at all.
Each applies at once and is kept (`music = 7`, `effects = 0` in
`settings.ini`; an older file's `on` and `off` still read). Turned down
together, the game sounds exactly as it does, only quieter. Set far apart
(the music 6 steps or more under the effects), the quieter one plays
through the GBA's own volume steps and loses its quietest notes, as the
game's fades do. In a run, Options holds the game and its music, so a
music level is heard back in the game or on the title. The Jukebox still
plays the song you choose with the music off. A run stays quiet then, a
song you left on included. In a NetBattle the music
and the effects play at the louder of your two levels: both GBAs of a
NetBattle run alike on both players' systems, and the music is part of
what they run. Output and Sound are your own there too.

## The Jukebox

Your song collection starts empty. Open **Mystery Data** on a layer to find
a recording along with the usual reward. The first find on each new
layer adds a song you don't have yet. You keep it even if the run ends
there. You can find 111 songs across the three cartridges. BN6 has
37, BN5 has 40 and BN4 has 34. Look for five alternate battle themes
in the BN5 collection. The week's DeepNet has its own save slot, so
songs found there stay in that dive.

You can listen right on the layer where you found a song. It comes up in
the [Data Capsule](#the-data-capsule) at the top of the screen. Press the
capsule's button and it plays on your run. For your whole collection open
**KeyItem** in the PET and choose **Jukebox**. The game and its music
pause until you close it. You can also play your collection
for your friends in the Virus Den.

**Leave a song on for your run.** Close the Jukebox while a song plays
and it becomes the music of your run's layers, this run's and the next
ones'. The Data Capsule names it and keeps a small note up while it plays.
Open the capsule to skip to another song, change the mode or stop it, all
without the PET. Battles, guardians and other big moments keep their own
music, and your song goes on after them. Lan's home, the Virus Den and the
NetCafe keep theirs, and so do a Crosstalk layer and the golden gate. To
hear the layers' own music again, press **Stop** there, or **A** on the
song that plays in the Jukebox. The week's DeepNet starts without your
song, as it does without your collection.

Each game has five music sections. Look in **Towns** for real-world places
like Queen Bohemia and in **The Net** for areas and comps like ToyRobo
Comp. The other sections are **Battles**, **Story** and **Screens**.
**L** and **R** (or
Left and Right) turn the sections, Up and Down pick a song, **A** plays
it or stops it, **START** turns the mode and **B** closes it. On a phone a
song's row plays or stops it, the green arrows turn the sections and the
panel below the player changes mode. The mode counts on a run too: with
In order or Shuffle your layers go through the whole section.

| Mode | Plays |
| --- | --- |
| **Repeat** | the song, over and over |
| **In order** | the section from the song on, each song that loops twice round, then the next |
| **Shuffle** | the section in any order, each song that loops twice round |

The lights under a song are its eight tracks, lit as they sound. The
song you left on and the mode are kept for the next time (`jukebox.ini`
in the data folder).

## Updates

At each start the game looks on its GitHub page for a newer version: one
request for the newest release's `update.json`, which says its version,
what is new in it and its files. Nothing about you, your game or your
device is sent. When one is out, the first time the title's menu shows a
box opens with what is new, the release's notes a page an entry, each
with its picture: Left and Right turn the pages, Up and Down scroll a
long one, SELECT shows the picture full size. **Later** (B) dismisses
this version's offer. You can still open it from **OPTIONS** on the
title, marked **NEW**. Choose **Update to** on the Game page.

**Update now** and **Download** show a progress bar. **Hide** leaves
the percentage in Options. If the download stops or the file fails its
check, the box tells you what went wrong and offers **Retry**.

| You play | How to update |
| --- | --- |
| On Windows, installed with the installer | Downloads the new installer, and the game ends, installs the new version over itself (no administrator, nothing to click) and starts again |
| The Linux AppImage | Downloads the new AppImage over the old one (the same file name, so a menu entry or Steam's shortcut keeps working) and starts it |
| A copy the itch app installed | Nothing: the itch app updates it by itself |
| The Linux `.deb` | **Download** saves the checked `.deb` in Downloads. Keep the box open to start your package installer. Confirm the upgrade there and restart the game. If the installer stays closed, use **Open .deb** or open the file shown in Downloads yourself |
| Windows' zip, the Flatpak, the tar.gz | **Open site** asks your browser to open the download page. Download and install the same kind of file you used last time. If no page appears, SELECT copies the release link and **QR code** shows it for a phone |
| A PortMaster handheld | Downloads the new version, and the game ends: PortMaster's message asks you to keep the device on while the launcher puts it in place (your saves and ROMs stay in the folder), then the game starts again. Switched off halfway, the next start puts the old version back. Where the launcher is older than 0.22.0 (a folder copied over by hand), the game puts it in place itself as it closes: start it again from the ports' list |
| Android | Choose **Open site** to open the official download page in your browser. Download the Android APK, open it and confirm the update. |
| The Switch, from the Homebrew Menu | Downloads the new `.nro` beside yours, and the game ends, puts it in your file's place and starts it again |
| The New 3DS, from the Homebrew Launcher (the `.3dsx`) | Downloads the new `.3dsx` beside yours, and the game ends and puts it in your file's place: the Homebrew Launcher comes back, and you start the game again there |
| The New 3DS, from the HOME Menu (the CIA) | Close the game and install the new CIA from [the project's UniStore](#on-a-new-3ds) or through FBI. The game's **QR code** opens the release page on a phone |
| The PS Vita | **QR code** (A) shows the release's page as a code for your phone's camera, where the new VPK is |
| The PSP | Nothing: it plays offline and does not look; the new zip unpacked over the old folder updates it |
| The PS5 | Nothing: the note names Prospero Store, which lists the new version, and the releases page |

**Upgrading an older Linux package?** Through 0.28.0, **Download** on
the `.deb` only asks a browser to open the site. If it returns straight to
the menu, get [the Linux Debian package](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest/download/cyberworld-endless_amd64.deb)
and install it over the old version. You can keep your saves and settings.

The game checks each file it downloads against the release's SHA-256.
After it hands off an update, the next start tells you whether it went
in. If it didn't, the box asks again. Your run stays at its checkpoint.
The update line shows on the title only, never in a run.
**Updates** on Options' Game page switches the look off (`updates = off`
in `settings.ini`) and on again. The iPhone and iPad app updates through
SideStore or AltStore, as before.

### The nightly

To play what is coming before it is released, the
[nightly](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/tag/nightly)
is the game as it stands each night, with what was merged since the last
release, and the faults that came with it. It comes for Linux (an
AppImage, which AppImageUpdate or Gear Lever keep up to date), Windows
(a zip), PortMaster handhelds (a zip for `ports/`: **Cyberworld Endless
Nightly** in the list), Android (**Cyberworld Nightly**, an app beside
the release's) and the browser
([play-nightly](https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/play-nightly/)).
The title shows its version as `v0.25.0+37 nightly`: name it in a
report.

It keeps its own saves, apart from the release's, so a run it saves
never meets an older build. To take your progress along, export your
saves in the release's SAVES and import them in the nightly's. It does
not update itself in the game: download the next one from the same page.

## Discord

On Windows, Linux and macOS, with the Discord app open on the same
computer, your friends on Discord see that you play Cyberworld Endless
and how far your run has come, on your profile and in the member list:

| You are | Discord shows |
| --- | --- |
| On a layer | **Layer 14 · Sky Area** (the short net: **Layer 7 of 10**), and **Exploring**, **Busting viruses**, **Fighting ElecMan** or **Dueling ProtoMan**, with the run's threat where it has one |
| Home between acts | **Home · layer 4 next**, and the town or **Lan's HP** |
| In the Net Square | **In the Net Square**, **Online** or **NetBattling** |
| On the title, the setup, a run's summary | **On the title screen**, **Setting up a run**, **Run over on layer 14** or **Won the run on layer 10** |

with the time you have played this session, your best layer and runs on
the picture's tooltip, and a **Get Cyberworld Endless** button for your
friends. The game talks only to the Discord app on your computer, never
to a server of its own, and Discord shows it as its own **Activity
Privacy** settings allow. **Discord** on Options' Game page switches it
off (`discord = off` in `settings.ini`) and on again; off clears it at
once. Nothing shows when Discord is closed: the game looks for it again
every 20 seconds. The Flatpak can reach both the Discord app and
Discord's Flatpak. The handhelds, the consoles, the phones and the
browser have no Discord beside them, and no line.

## Anonymous statistics

At its first start the game asks once whether it may send anonymous play
statistics. Nothing is sent before you say yes: the cursor starts on
**No**, and B or Escape answers no as well. A yes helps a free game: the
statistics show which systems it runs on, which setups runs take, how far
they get and which guardians stop them, so the hard spots are known rather
than guessed. They go to the game's own site on the developer's
[Umami](https://umami.is) (`umami.saschb2b.com`), kept apart from the
project page's:

| When | What is sent |
| --- | --- |
| The game starts | the system (Linux, Windows, Steam Deck, Android, 3DS, Switch, PS Vita, PS5, the browser...), the version and the screen's size |
| A run begins | its setup (net, folder, MegaMan's form, Cross, threat, helpers, the extras switched off, its season, whether its seed was typed), whether BN5 joins, and how many runs you finished before |
| A guardian's battle ends | the guardian, won, lost or left, the layer, net and threat, MegaMan's HP left in percent, the battle's seconds, and how many times you have met him |
| A new run finds the game's kept start broken (it held a played game, and is made again) | what it held: its zenny, MegaMan's max HP, a run's key items and the pack's chips, as numbers |
| A run ends | won or lost, the layer and area, who deleted MegaMan (a guardian, ProtoMan or viruses), the minutes played, its setup, and what it found: how many chips and how many of them good ones (3 stars or more, Mega or Giga), how many Mystery Data opened and how much zenny earned, in the whole run and in its first act; and of how many virus families your battle data is complete |
| An act ends (its guardian falls, or the run ends in it) | the act and cycle, net and threat, whether its guardian fell, and of its random battles how many were fought, won and run from, the HP they cost in percent and the busting levels of those won: the area's own battles, and apart from them those built around the act's signature virus family, with that family's number and which of its battles were fought |
| ... and beside it, what the run chose | won or lost, the layer, net and threat, the trips back home, how many requests were taken, kept and vowed, the orders made at AsterLand, the NaviCust drafts left for their BugFrags, the Undernet's and dark layers entered, ProtoMan's duels and netbattles taken and won, the folder's edits between layers, the Virus Battlers' series begun, rounds fought on after a win and pots taken, and the seconds on the net's maps against those in battle |

### Online

Online play's statistics go under the same answer (issue #156): counts
and settings only, so that the Square's servers and the NetBattles'
rollback are tuned on real networks.

| When | What is sent |
| --- | --- |
| A visit to a Net Square ends | the system, how it ended (left, called off, no answer, another version, another ROM, the name refused, full, barred, removed, the connection lost, gone to dive, under maintenance, an older server, another Square after the connection came back, the game closed), the minutes in the Square, and whether the server was the official one (never its address) |
| A NetBattle ends | the system, which side of the cable you were, the input delay and rollback window, the rollbacks and the deepest, the longest tick in milliseconds, the stalls waiting for the other's keys, the frames of delay lent to a slow link, how much of the other's keys came by the faster way (UDP) in percent, its seconds, and how it ended (won, lost, disconnected, the two games apart, stopped, left) |
| A trade is done | that one was, and whether it began with a trade board's offer |
| You stop watching a battle | how (its end, left, too slow, stopped, the connection lost) and its seconds |
| The week's dive begins | MegaMan's form, whether its setup was the week's standard one and MegaMan a new game's, and a hash of its starting folder (a number, never the chips) |
| The week's dive is posted | its layer and act, and whether it reached the end |
| The week's dive ends | how many layers it entered, on how many another diver was too, the most divers on one, the biggest crew, the party fights and the biggest party |

Never sent from the Square: your name or another's, your identity on a
server, the server's address, the chips, phrases or anything typed.

Never sent: names, accounts, an ID of you, your install or your device,
the ROMs or their hashes, file paths, saves or controls. Umami sets no
cookies. Its server sees the internet address each request comes from, as
any website does: it turns it into a country (and a region or city where
its location database knows one) and counts one player's events together
by a one-way hash that changes every month, and does not keep the address.

To change your answer, open **Options** (on the title's menu, or the PET's
in a run), whose **Statistics** line shows it; A on the line asks again,
on the 3DS too. `statistics = on`
or `off` in `settings.ini` in the data folder sets it too; without the
line the game asks. Each request goes out once, beside the game's frames,
never in their way; with no network it is dropped, and after three
failures in a row nothing more is sent until the next start. A system that
cannot send never asks: a handheld without libcurl, or the Flatpak with
its network taken away (`flatpak override --unshare=network`), which it
has for this alone.

## Troubleshooting

- **"Put your Mega Man Battle Network 6: Cybeast Gregar ROM (USA or Japan) in ..."**:
  the game could not find Gregar. Check that its `.gba` file is in
  `ports/cyberworld/rom/`.
- **"... is not a supported ROM"** or **"... is not an 8 MB GBA ROM"**: the
  file is a different game, version or region, or it is patched or
  compressed. Check the [versions and file hashes](#what-you-need).
- **"Add the missing ROMs (USA or Japan)"** means the game found Gregar but still
  needs Double Team DS (`.nds`), Red Sun or Blue Moon (`.gba`), or both.
  Add the files named on screen and restart. Your saves stay in place.
- **Anything else**: the last start's output is in `ports/cyberworld/log.txt`.
  Please attach it when you report a problem.
- **Reporting a bug**: the
  [bug report's form](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/new/choose)
  asks for the version (the title's bottom left corner), your system and
  your save: **SAVES › FILE › Export** on the title
  ([Moving saves between devices](#moving-saves-between-devices)). With
  the save we can play your run; it holds no ROM. Never attach a ROM.

## Building

For developers. Builds run in Docker:

```bash
python3 build.py
```

```bash
python3 build.py test
```

```bash
python3 build.py package
```

```bash
python3 build.py run
```

`run` builds the Linux desktop binary and plays it on this machine in a
window, with the ROM from `~/.cache/mmbn-ref/roms` (or `CYBERWORLD_ROM_DIR`)
and saves in `.build/desktop`. `python3 build.py serve` builds the project
site and the browser version and serves them on `http://localhost:8080`;
`python3 build.py screenshots` retakes the screenshots in
`docs/screenshots` from scripted headless runs, and `python3 build.py clips`
records the site's short videos (WebM and MP4, `docs/clips`, and a GIF of
the README's clips) the same way. Those of online play (`online-*`) need
other players, so they come from several games at once in a Square of their
own on a local server (`tools/online_pictures.py`: the Linux build and the
server, built first; `--keep` reuses the scenes captured). `python3 build.py release`
writes the release files to `build/release/`, each named for its system:
`cyberworld-endless-portmaster.zip` for PortMaster; for Linux the
AppImage (with its `.zsync` for updates), the `.deb` and the tar.gz; and
`cyberworld-endless-website.zip`, the site and the player to host
elsewhere. Each target builds in its own Docker image
(`docker/`): the handheld on Debian bullseye, whose glibc is older than
any firmware PortMaster serves, with the firmware's own SDL2; the Linux desktop on
bookworm with SDL2 built to load X11, Wayland and the sound servers at run
time, the browser with Emscripten.

GitHub Actions runs lint and ROM-free tests on ready pull requests.
A push to `main` checks all game platforms before publishing the browser
build on GitHub Pages. A version tag at the tip of `main` starts the
[release workflow](code/platforms.md#publishing-a-release) automatically.
It builds and checks the tagged commit before publishing the downloads.

`build.py shot` runs the game headlessly for scripted screenshots and soak
tests, `build.py atlas` draws every area's layers and `build.py tour` has the
game show every room of them. In a development build, Select+R opens a dev menu (no
random battles, can't die, one-hit enemies, speed, skip to the next layer or
guardian). See [Dev tools](devtools/overview.md) for the tools,
[AGENTS.md](../AGENTS.md) for the development workflow,
[Level design](world/level-design/overview.md) for how layers are laid out and
[ROM data](rom/overview.md) for where the ROM data comes from.

## Follow updates

- **On GitHub:** on this repository, **Watch → Custom → Releases**, and
  GitHub tells you when a new version is out.
- **Without an account:** add the [release feed](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases.atom) to any
  RSS reader.
- **Talk:** the [Discussions](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/discussions) have the announcements,
  questions and answers, ideas and players' runs.
- **Chat:** the [Discord server](https://discord.gg/mfZyWFvyfG) is where players talk, share runs
  and folders, find each other for NetBattles and pitch ideas, and new
  versions are announced there too. Bugs still go to
  [the issues](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/new/choose),
  where they are tracked.
