---
title: Jukebox
summary: The Jukebox is a key item in the PET that plays every song of BN6, and of BN5 and BN4 with their ROMs, in sections by game and by where they play.
categories: PET
sources: docs/GUIDE.md, docs/game/pet.md, docs/code/gfx-and-audio.md, docs/multirom/music.md, docs/research/sources.md, src/jukebox/jukebox_text.c
redirects: Music_player, Sound_test
image: shots/jukebox.png
caption: The Jukebox on BN6's Towns, Central Town playing
infobox:
  Kind: Key item, music player
  Opened from: KeyItem in the [[PET]], A on Jukebox
  Songs: BN6's 37; BN5's 35 and BN4's 34 with their ROMs
  Modes: Repeat, In order, Shuffle
  Held: Always
  Since: {{v|0.14.1}}
---
**The Jukebox** is a music player in the [[PET]]: every song of the game, and of BN5 and BN4 with their ROMs beside BN6's, to listen to whenever you like. Open **KeyItem**, then press A on **Jukebox**.

The game holds still while it is open, its music too, and goes on where it was when the Jukebox closes.

## Obtaining

Every profile holds the Jukebox from the start, and no song has to be earned. What decides the list is the ROMs the game reads:

| Game | Songs | Needs |
| --- | ---: | --- |
| BN6 | 37 | The BN6 ROM, which the game needs anyway |
| BN5 | 35 | [[Battle_Network_5|Battle Network 5: Team Colonel]] (USA) beside it |
| BN4 | 34 | [[Battle_Network_4|Battle Network 4: Red Sun]] (USA) beside it |

Each song is played from the player's ROM as the cartridge plays it, by BN6's own sound engine: no music is in the download.

## The sections

The songs are in sections by game, then by where they play:

| Section | Holds |
| --- | --- |
| Towns | The real world's places |
| The Net | The net's areas and the comps |
| Battles | Virus busting, the boss's prelude and battle, the final battles |
| Story | The scenes' songs |
| Screens | The title, the NaviCust, a battle's win and loss, game over, the credits |
| Unused | BN5 and BN4 alone: the songs their cartridges hold and never play, by their number ("Song 07") |

The Unused section holds seven songs of BN5's and three of BN4's that nothing in those games starts. Each is a whole song all the same.

The names are the project's own, for where each song plays. Most were verified in the ROMs (a map's music list, a battle's record, a scene's script); a few of BN6's are assumed from the community's names for them.

## Controls

| Key | Does |
| --- | --- |
| Up, Down | Pick a song |
| L, R (or Left, Right) | Turn the sections |
| A | Plays the song under the cursor |
| START | Turns the mode |
| B | Closes it, the song stopped |

On a phone a song's row plays it, the green arrows turn the sections and the mode on the band turns the mode.

| Mode | Plays |
| --- | --- |
| **Repeat** | The song, over and over |
| **In order** | The section from the song on, each song that loops twice round, then the next |
| **Shuffle** | The section in any order, each song that loops twice round |

On the left the song playing: its game, its name, its number in its game's song table, how long it has played and how often it has gone round. The lights under it are its eight tracks, lit as they sound.

## Notes

- The last song and the mode are kept for the next time, in `jukebox.ini` in the data folder, not in the run's save. The Jukebox opens quiet.
- Left out on purpose: favourites, a song as the title's music, and music over play. The game's own music is the run's.
- The [[Battle_Lab]]'s STAGE page takes its song from the same list.
- In a run, three of BN5's songs play where BN5 plays them: Before the Boss as a guardian logs in on BN5's areas, Area Liberated as a dark layer is won, One-Turn Win at a liberation's battle won in its first turn ([[Liberation_Missions]]).

## History

- {{v|0.14.1}}: the Jukebox, with BN6's songs and BN5's.
- {{v|0.15.0}}: BN5's songs named for where BN5 plays them.
- {{v|0.21.0}}: BN4's songs.
- {{v|0.22.0}}: the Unused section.

## Gallery

![BN5's The Net section](shots/jukebox-bn5.png)
![BN4's Towns section](shots/jukebox-bn4.png)
![BN5's Unused section](shots/jukebox-bn5-unused.png)
