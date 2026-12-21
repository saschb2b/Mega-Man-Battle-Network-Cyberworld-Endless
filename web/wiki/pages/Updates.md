---
title: Updates
summary: At each start Cyberworld Endless looks on its GitHub page for a newer version, shows what is new in a box on the title, and on most systems installs it with one press; the look sends nothing about the player and can be switched off.
categories: Setup, Options
sources: docs/GUIDE.md, docs/engine/updates.md, docs/code/update.md, src/update/update_text.c
redirects: Update
image: shots/update-box.png
caption: The update box: the new version's notes, a page an entry
infobox:
  Looks: At each start, for the newest release's `update.json`
  Sends: Nothing about the player, the game or the device
  Installs itself: Windows (the installer's copy), the AppImage, PortMaster, the Switch, the New 3DS's `.3dsx`
  Checked by: SHA-256
  Off switch: [[Options]] › Game › Updates
  Since: {{v|0.22.0}}
---
**Updates** reach Cyberworld Endless through the game itself. At each start it looks on its GitHub page for a newer version; when one is out, a box on the title shows what is new, and **Update now** installs it on the systems that allow it. Saves, the run at its checkpoint and the settings stay as they are.

## The look

The look is one request for the newest release's `update.json`, which says its version, what is new in it and its files. Nothing about the player, the game or the device is sent. The [[PSP]] plays offline and does not look, and four systems have no look yet: [[macOS]], the [[iPhone_and_iPad|iPhone and iPad]], the [[PS4]] and the [[Browser|browser]], which is always the newest version.

## The update box

When a newer version is out, the first time the title's menu shows, a box opens with what is new: the release's notes, a page an entry, each with its picture. Left and Right turn the pages, Up and Down scroll a long one, and SELECT shows the picture full size. Its buttons say what they do: **Update now** (A) or **Later** (B), **Download** for the Linux .deb, or **Open site** for the download page.

Later is kept for that version, so the box does not come back by itself. The title's key hints then show **Update** on SELECT, and [[Options]] on the title opens on a line for it, **Update to** and the version, whose A shows the box again. The line shows on the title only, never in a run: the update ends the game, and on the title the run waits at its checkpoint.

## What Update now does

| The copy | Update now |
| --- | --- |
| [[Windows]], installed with the installer | Downloads the new installer; the game ends, installs the new version over itself (no administrator, nothing to click) and starts again |
| The [[Linux]] AppImage | Downloads the new AppImage over the old one (the same file name, so a menu entry or Steam's shortcut keeps working) and starts it |
| A copy the itch app installed | Nothing: the itch app updates it by itself |
| Windows' zip, the Flatpak, the `.deb`, the tar.gz | Opens the download page |
| A [[PortMaster]] handheld | Downloads the new version and the game ends: PortMaster's message asks to keep the device on while the launcher puts it in place (saves and ROMs stay in the folder), then the game starts again. Switched off halfway, the next start puts the old version back |
| [[Android]] | Choose **Open site** to open the download page in your browser. Download the APK, open it and confirm the update in Android. Installed with Recompa or Obtainium, the app updates through them. |
| The [[Nintendo_Switch|Switch]], from the Homebrew Menu | Downloads the new `.nro` beside the old one; the game ends, puts it in the file's place and starts it again |
| The [[New_3DS]], from the Homebrew Launcher (the `.3dsx`) | Downloads the new `.3dsx` beside the old one; the game ends and puts it in the file's place. The Homebrew Launcher comes back, and the game is started again there |
| The New 3DS's CIA, the [[PS_Vita]] | **QR code** (A) shows the release's page as a code for a phone's camera, where the new CIA or VPK is |
| The [[PS5]] | Nothing: the note names Prospero Store, which lists the new version, and the releases page |
| [[iPhone_and_iPad]] | Nothing in the game: the app updates through SideStore or AltStore |
| macOS, the PS4 | Nothing in the game: the new download from the download page goes over the old copy |
| The browser | Nothing: the page is the newest version |
| The PSP | Nothing: the new zip unpacked over the old folder updates it |

On a PortMaster handheld whose launcher is older than 0.22.0 (a folder copied over by hand), the game puts the new version in place itself as it closes: start it again from the ports' list.

## Safety

The download is checked against the release's own SHA-256 before it replaces anything. A failed one leaves the copy as it was, and A tries again. The next start says how it went, at the title's top: **Updated to** and the version, or that it was not installed, when the box asks again.

A run saved by the version before continues in the new one.

## Turning the look off

**Updates** on Options' Game page switches the look off and on again (`updates = off` in `settings.ini`). Off, the game never looks for a new version, and new versions are found on the [download page](site:download/) or the [versions page](site:versions/) as before.

## History

- {{v|0.22.0}}: the game looks for updates and installs them on Windows, as an AppImage, on PortMaster handhelds and on Android.
- {{v|0.22.2}}: the QR code where the update is on the releases page.
- {{v|0.29.1}} brought **Open site** to Android in place of in-game installation.

## Gallery

![An entry's page of the notes](shots/update-box-page.png)
![The title's hint once Later was chosen](shots/update-hint.png)
![Options' update line](shots/options-update.png)
