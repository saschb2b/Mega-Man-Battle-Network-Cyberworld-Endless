---
title: Windows
summary: Cyberworld Endless on a 64-bit Windows 10 or 11 PC: an installer that updates itself, or a zip that installs nothing.
categories: Systems
sources: docs/GUIDE.md, windows/README.txt, docs/code/platforms.md, docs/code/builds.md, docs/engine/updates.md
infobox:
  Kind: Computer
  File: `cyberworld-endless-windows-x64-setup.exe` (installer) or `cyberworld-endless-windows-x64.zip`
  Needs: Windows 10 or 11, 64-bit
  ROMs: Chosen on the [[ROMs_screen|ROMs screen]]; copied to `%LOCALAPPDATA%\cyberworld-endless\rom\`
  Saves: `%LOCALAPPDATA%\cyberworld-endless\`
  Online: All of it
  Updates: The installer's copy installs them itself
  Since: {{v|0.2.0}}
---
The **Windows** build of Cyberworld Endless is one `.exe` for 64-bit Windows 10 and 11, offered as an installer and as a zip. Both are the same game; only the installer's copy updates itself.

## Installing

1. Take one of the two files from the [download page](site:download/):
   - `cyberworld-endless-windows-x64-setup.exe` installs the game for the signed-in user alone (no administrator), adds it to the Start menu and, on request, the desktop. **Settings > Apps** removes it again.
   - `cyberworld-endless-windows-x64.zip` holds the game in a folder: unpack it anywhere and run `cyberworld-endless.exe`.
2. The game is not signed, so Windows may say "Windows protected your PC" the first time: **More info**, then **Run anyway**.
3. The first start opens the [[ROMs_screen|ROMs screen]]. A ROM in Downloads is in its slot already; otherwise choose the file in Windows' own file dialog, or drop it on the window. **PLAY** starts the game.

## ROMs and saves

The game keeps its copy of each ROM in `%LOCALAPPDATA%\cyberworld-endless\rom\`. The [[Saves|saves]], `settings.ini`, `keys.ini` and `runlog.txt` are in `%LOCALAPPDATA%\cyberworld-endless\`. Uninstalling leaves the folder where it is; deleting it starts over. `--data-dir FOLDER` on the command line keeps it elsewhere.

## Differences

The game opens in a window at the largest whole scale that fits. F11, Alt+Enter or Options' [[Display]] page switches to fullscreen, and the game opens as it was left.

It is played with a keyboard or any controller (Xbox, PlayStation, Switch and others). The keyboard's layout is that of Capcom's PC version: W A S D or the arrows, J or X for A, K or Z for B, Q and E for L and R, Enter for START, R or Backspace for SELECT. Keys are positions, so an AZERTY keyboard moves with Z Q S D; `keys.ini` or Options' [[Controls]] changes them. Escape twice quits, as does holding Back and Start on a controller for a second, twice.

With the Discord app open, friends see the run's progress ([[Discord_presence]]).

## Notes

- **Updates.** The installer's copy downloads the new installer, ends, installs the new version over itself with no administrator's prompt and nothing to click, and starts again. The zip's copy opens the download page instead. A copy the itch app installed is updated by the itch app ([[Updates]]).
- **Steam.** Steam's **Add a Non-Steam Game to My Library** takes `cyberworld-endless.exe`.
- The `.exe` carries SDL2 and the GBA core inside; nothing else is installed.

## History

- {{v|0.2.0}}: the first Windows build, as an installer and a zip.
- {{v|0.5.0}}: the installer renamed from `cyberworld-endless-setup-x64.exe` to its present name.
- {{v|0.22.0}}: the installer's copy updates itself.
