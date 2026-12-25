---
title: Jukebox
summary: The Jukebox plays songs found in Mystery Data. Play them in the PET or at the cabinet in the Virus Den.
categories: PET
sources: docs/GUIDE.md, docs/game/pet.md, docs/game/virus-partner.md, src/jukebox/album.c, docs/code/gfx-and-audio.md, docs/multirom/music.md, docs/research/sources.md, src/jukebox/jukebox_text.c
redirects: Music_player, Sound_test
image: shots/jukebox.png
caption: The Jukebox on BN6's Towns, Central Town playing
infobox:
  Kind: Key item, music player
  Opened from: KeyItem in the [[PET]] or the cabinet in the Virus Den
  Songs: 37 from BN6, 35 from BN5 and 34 from BN4
  Modes: Repeat, In order, Shuffle
  Held: Always
  Since: {{v|0.14.1}}
---
**The Jukebox** plays recordings collected from [[Mystery_Data|Mystery Data]] on the Net. Open **KeyItem** in the [[PET]] and select **Jukebox**.

The game holds still while it is open, its music too, and goes on where it was when the Jukebox closes. A song still playing as it closes becomes [[#On_a_run|the run's music]].

## Obtaining

Every profile starts with an empty Jukebox. The first green, blue or purple Mystery Data opened on a new [[Layers|layer]] adds a song alongside the usual reward. The profile keeps the recording even if the run ends on that layer. Opening the same data after a CONTINUE gives no second song. Songs found on the week's DeepNet stay with that dive.

Each ROM adds songs to the pool. Removing a ROM hides its recordings until it returns.

| Game | Songs | Needs |
| --- | ---: | --- |
| BN6 | 37 | The BN6 ROM, which the game needs anyway |
| BN5 | 35 | [[Battle_Network_5|Battle Network 5: Double Team DS]] beside it |
| BN4 | 34 | [[Battle_Network_4|Battle Network 4: Red Sun or Blue Moon]] beside it |

Each song is played from the player's ROM as the cartridge plays it, BN5's by the DS's sound engine and the others by BN6's own: no music is in the download.

## In the Virus Den

With the BtlrCard, talk to Mettaur in Lan's HP to enter the [[Virus_Den]]. Press A at the cabinet beside the trees and pick a song. The list closes as the music starts. Nearby viruses bob along. If the song's biggest fan lives in the den, it runs over and jumps higher, with hearts above its head. Try Green Town with Mettaur or Virus Busting with Gunner.

Left and Right or L and R change the song. Press B to stop it, then L at the cabinet to see the dancer's card. Its **Diary** records the last song it danced to.

## On a run

Close the Jukebox while a song plays and it is the music of the run's [[Layers|layers]], this run's and the next ones'. The [[Data_Capsule]] names it, keeps a small note up while it plays, and opens to skip to another song, change the mode or stop it. In order and Shuffle go through the whole section on a run too.

Battles, guardians and the other big moments keep their own music, and the song goes on after them. So do Lan's HP, the town, a Crosstalk layer and the golden gate. The week's [[DeepNet]] starts without the song.

To hear the layers' own music again, press Stop in the capsule, or A on the song that plays in the Jukebox.

## The sections

The songs are in sections by game, then by where they play:

| Section | Holds |
| --- | --- |
| Towns | The real world's places |
| The Net | The net's areas and the comps |
| Battles | Virus busting, the boss's prelude and battle, the final battles |
| Story | The scenes' songs |
| Screens | The title, the NaviCust, a battle's win and loss, game over, the credits |

Look in Towns for Queen Bohemia, End City and Nebula Base. The Net holds Drill, Factory, Ship and Gargoyle Comp in BN5 and ToyRobo, Meteor and Dracky Comp in BN4.

The names describe the places and scenes. Community music lists helped identify the ten songs previously listed by number.

## Controls

| Key | Does |
| --- | --- |
| Up, Down | Pick a song |
| L, R (or Left, Right) | Turn the sections |
| A | Plays the song under the cursor, or stops it |
| START | Turns the mode |
| B | Closes it; a song that plays goes on in the run |

On a phone, tap a row to play or stop a song, the green arrows to turn sections or the panel below the player to change mode.

| Mode | Plays |
| --- | --- |
| **Repeat** | The song, over and over |
| **In order** | The section from the song on, each song that loops twice round, then the next |
| **Shuffle** | The section in any order, each song that loops twice round |

On the left the song playing: its game, its name, its number in its game's song table, how long it has played and how often it has gone round. The lights under it are its tracks, lit as they sound.

## Notes

- The last song and the mode are kept for the next time, in `jukebox.ini` in the data folder, not in the run's save.
- The [[Battle_Lab]]'s STAGE page can use a song before it turns up in Mystery Data.
- In a run, three of BN5's songs play where BN5 plays them: Before the Boss as a guardian logs in on BN5's areas, Area Liberated as a dark layer is won, One-Turn Win at a liberation's battle won in its first turn ([[Liberation_Missions]]).

## History

- {{v|0.14.1}}: the Jukebox, with BN6's songs and BN5's.
- {{v|0.15.0}}: BN5's songs named for where BN5 plays them.
- {{v|0.21.0}}: BN4's songs.
- {{v|0.22.0}}: the Unused section.
- {{v|0.30.0}}: a song left playing becomes the music of the run's layers.

## Gallery

![BN5's The Net section](shots/jukebox-bn5.png)
![BN4's Towns section](shots/jukebox-bn4.png)
![Queen Bohemia playing in BN5's Towns](shots/jukebox-bn5-towns.png)
