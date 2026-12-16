---
title: Browser
summary: Cyberworld Endless in a current browser, a phone's too: nothing to install, the ROMs and saves kept in the browser's own storage and never uploaded.
categories: Systems
sources: docs/GUIDE.md, docs/code/builds.md, docs/code/site-and-media.md, docs/engine/updates.md
redirects: Web, Browser_player
image: shots/browser-player.png
caption: Layer 1 in the browser, with keyboard controls below the game
infobox:
  Kind: Browser
  File: None: the site's player
  Needs: A current browser, on a computer, a phone or a tablet
  ROMs: Dropped on the player's cartridge slots; kept in the browser's storage (IndexedDB)
  Saves: The browser's storage (IndexedDB)
  Online: All of it
  Updates: None needed: the page is the newest version
  Since: {{v|0.1.0}}
---
The **browser** build of Cyberworld Endless is the [player](site:play/) on the project's site: the same game with nothing to install, on a computer's browser or a phone's. The ROMs and saves stay in the browser's own storage and are never uploaded.

## Installing

1. Open [the player](site:play/).
2. Select several ROMs together or drop them on the page. Where available, **Add folder** checks a folder and its immediate subfolders. Use one game per ZIP. Extract the .gba first for archives over 16 MiB.
3. The page checks each file by its SHA-1, says why it refuses one, and shows each game's face on its cartridge.
4. With BN6 ready, **Play** starts the game. BN5 and BN4 can be added before playing or on a later visit. Adding the last game starts play automatically unless a file needs attention.

On a phone or tablet, the browser's *Add to Home screen* or *Install* makes the page open full screen like an app.

## ROMs and saves

The page keeps the ROMs and the saves in the browser's own storage (IndexedDB). Clearing the site's data removes both, as does **Forget all** in the player's menu.

**Save backup** and **Load backup** in that menu open the game's SAVES screen over the title. It exports one `cyberworld-endless.cwsave` file, or imports one through the browser's own file chooser; the same file works on every other system, and the codes and cloud saves do too ([[Saves]]).

## Differences

**Toolbar.** Open Controls or switch to fullscreen above the game. **Menu** (F1) pauses play and offers Smooth motion, Save backup, Load backup and Forget all.

**The picture.** The player sizes the picture itself, at the largest whole scale its window holds.

**On a phone or tablet.** The game fills the screen and draws its own buttons round the picture, sized for a thumb: a D-pad, A, B, L, R, START and SELECT, under the picture when the phone is upright and beside it on its side, and a MENU button that sizes and moves them. A controller or a keyboard puts them away until the screen is touched again ([[Controls]]).

**Online.** The [[Net_Square]] works as everywhere, [[NetBattles]] and watching from the stands included, against another browser or a game on any other system.

**Other games.** BN5's and BN4's areas, viruses, Navis and chips run in the same emulator as BN6's, so there is nothing more to start up.

## Notes

- The browser's build has no threads: the page drives one game frame every 1/60 second.
- There is nothing to update. The page is published anew with the site, and the saves in the browser stay.
- A controller does not rumble in the browser yet.
- `cyberworld-endless-website.zip` on the releases page is the site and its player as files, for hosting them oneself.
- The Japanese site has its own page of the player under `ja/`.

## History

- {{v|0.1.0}}: the browser build on the project's site.
- {{v|0.3.0}}: on a phone or tablet the player fills the screen, turns with the phone and installs to the home screen.
- {{v|0.13.0}}: the Net Square and NetBattles in the browser.
- {{v|0.29.0}}: The player accepts folders and ZIPs. Players can finish adding ROMs after choosing BN6.
