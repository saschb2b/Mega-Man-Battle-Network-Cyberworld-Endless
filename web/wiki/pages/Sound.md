---
title: Sound
summary: Cyberworld Endless plays BN6's own music and sounds as a GBA plays them; Options' Audio page sets the music's and effects' levels, the output (speakers, headphones, mono) and a filter (GBA, Soft, mGBA).
categories: Setup, Options
sources: docs/GUIDE.md, docs/engine/sound-out.md, docs/engine/emulation/engine-sound.md, docs/multirom/music.md, src/core/options_text.c, src/core/options.c
redirects: Audio
image: shots/options-audio.png
caption: Options' Audio page
infobox:
  Music, Effects: 10 (the game's own level) down to 1, Off
  Output: Speakers (the default), Headphones, Mono
  Sound: GBA (the default), Soft, mGBA
  Set in: [[Options]] › Audio
---
The **sound** of Cyberworld Endless is BN6's own: its music and sounds, played by its own sound engine as a GBA plays them. The Audio page of [[Options]] sets how loud the music and the effects play, how the sound is laid out for speakers or headphones, and whether the GBA's bright highs are softened. The same page holds a controller's rumble ([[Controls#Rumble_and_triggers]]).

## Whose sound it is

In a [[Run|run]] the game itself plays its music and sounds. On the title and the screens around it the engine plays them by the same sound engine's rules, followed note for note. With another game's ROM beside BN6's, that game's music plays in its areas and its songs can be collected for the [[Jukebox]] ([[Battle_Network_5]], [[Battle_Network_4]]).

The Legacy Collection's sound is not this one: it plays recordings from the soundtrack CDs in the game's place, mixed its own way, BN6's more muffled than the cartridge (The Rockman EXE Zone's wiki). So the same song can sound brighter here. BN6 mixes its music 10512 times a second, and what the GBA makes of that mix carries a bright hiss above the music.

## Music and Effects

![The levels](shots/options-levels.png)

**Music** and **Effects** each go from **10**, the game's own level, down to **1**, every step 3 dB quieter, and **Off**. Left and Right stop at the ends, so the sound never jumps from silence to the loudest; A goes round from 10 to Off. Each applies at once and is kept (`music = 7`, `effects = 0` in `settings.ini`; an older file's `on` and `off` still read).

Turn the music off to play other music over the game: its songs fall silent and its sound effects play on, the menus', the chips' and the battles'. With both off the game makes no sound at all. The Jukebox still plays the song chosen there with the music off.

Turned down together, the game sounds exactly as it does, only quieter. Set far apart (the music 6 steps or more under the effects), the quieter one plays through the GBA's own volume steps and loses its quietest notes, as the game's fades do. In a run, Options holds the game and its music, so a music level is heard back in the game or on the title.

## Output

**Output** lays the sound out for where it is heard:

| Output | For | `settings.ini` |
| --- | --- | --- |
| **Speakers** (the default) | The game's stereo as it plays it | `output = speakers` |
| **Headphones** | Each ear hears a little of the other side, lower and a moment later, as from speakers in a room (bs2b's crossfeed): easier on long sessions in headphones | `output = headphones` |
| **Mono** | Both sides the same: one speaker, one earbud, or hearing on one side. A GBA's own speaker played it this way | `output = mono` |

## The filter

The **Sound** line chooses what is done with the GBA's highs. Left, Right or A changes it at once, so it is heard, and it is kept.

| Sound | What is heard | `settings.ini` |
| --- | --- | --- |
| **GBA** (the default) | As the cartridge plays it: BN6's own mix, crisp and bright | `sound = gba` |
| **Soft** | The Legacy Collection's balance, measured from a recording of it on the same songs: the highs from 5 kHz up taken down as it has them (-4.5 dB at 8 kHz, -10 at 10 kHz, -18 at 13 kHz) and the deepest bass a little (-3 dB around 100 Hz) | `sound = soft` |
| **mGBA** | mGBA's Audio Filter as RetroArch's mGBA core has it: a gentle low-pass that softens the highs more the higher its level | `sound = mgba` |

The mGBA filter's level is `low_pass` in `settings.ini`, 5 to 95, mGBA's own default 60. This game runs it at 48 kHz, where today's RetroArch core's 60 sounds like 50 here. The [[Browser|browser]] player's menu has a **Sound** button too.

## BN5's music from the GBA

BN5's songs come from [[Battle_Network_5|Double Team DS]] and play as on a DS. The GBA games, *Team Colonel* and *Team ProtoMan*, have their own versions of the same songs. A player who likes those better can add one of the two as an unmodified `.gba` beside the three ROMs. Double Team DS is still needed for everything else.

- On a PC or a Mac, drop the file on the title or on the [[ROMs_screen|ROMs screen]].
- On a phone or a tablet, press BN5's cartridge on the ROMs screen, then press it again to pick the file.
- In the [[Browser|browser]], drop it on the player's page before Play.
- On a handheld or a console, copy it into the folder of the other ROMs and set **BN5 music** to **GBA**.

**BN5 music** is a line of the Audio page, **DS** or **GBA**, and is there only while such a file is. It changes the song that plays, and is kept (`bn5_music = gba` in `settings.ini`). On GBA those songs play on the [[Layers|layers]], in battles and in the [[Jukebox]]. The DS's five extra battle themes and its sound effects stay the DS's.

## In a NetBattle

In a [[NetBattles|NetBattle]] the music and the effects play at the louder of the player's two levels: both GBAs of a NetBattle run alike on both players' systems, and the music is part of what they run. Output and Sound stay each player's own there.

## While fast forward runs

The music plays on at its own pace while [[Fast_forward|fast forward]] runs the game, and the game's sounds play fast at their own pitch ([[Fast_forward#Sound]]).

## History

- {{v|0.14.1}}: Soft, the Legacy Collection's balance.
- {{v|0.15.0}}: Music and Effects, each on or off.
- {{v|0.19.0}}: Music and Effects in ten steps, Output, and the mGBA filter.
- {{v|0.30.0}}: BN5's music and sounds play as on a DS, from the player's cartridge.

## Gallery

![Output](shots/options-output.png)
![The music turned off](shots/options-music.png)
