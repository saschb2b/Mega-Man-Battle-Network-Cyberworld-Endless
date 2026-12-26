---
type: Engine Mechanism
title: "BN5's music in a run"
description: "How BN5's songs and sound effects sound in a run and where it plays the songs: from the player's Double Team DS on the DS's own sound driver (`src/audio/ds_*.c`) while BN6's music player keeps the time with a silent copy (`xsong.c`) and the effects begin where BN6 asks for them (`effects_ds.c`), or the songs from a Team Colonel or Team ProtoMan the player adds (`bn5_gba.c`, Options' BN5 music); Before the Boss 0x1C at a guardian's prelude on BN5's areas, its Victory 0x19 and Fanfare 0x1F at a battle won there, Area Liberated 0x18 and One-Turn Win 0x24 on dark layers, Final Battle 0x17 at Nebula Grey's battle."
tags: [multirom, bn5]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-26T01:29:00Z }
---

# BN5's music in a run

A run plays BN5's songs out of the player's
[Double Team DS](../rom/bn5-ds.md) as a DS plays them. Two players share
each song. The DS's own sound driver, written again for the engine, is the
one you hear. BN6's music player holds a silent copy and keeps the game's
time with it. [Below](#where-a-run-plays-them) is where a run plays which.

## The DS's own sound

Until 22 December 2026 BN6's sound engine played the songs, and
[a player asked](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/discussions/1355)
why they didn't sound like the cartridge. They were the right songs. A DS
arrangement has up to twelve parts, sixteen voices and samples at 22 or
44 kHz, though, and BN6's engine plays four sampled voices at 10.5 kHz.
The player's idea was one more cartridge, the GBA's Team Colonel, for its
versions of the songs. The owner wanted the cause fixed first, as everything
needed is in the DS cartridge we already read. Two days later the other
half followed: [who likes the GBA's versions better can add them](#bn5s-music-from-the-gba).

- **The songs** stay as the cartridge has them. `src/core/rom_ds_songs.c`
  keeps the 40 sequences, their two instrument banks and the waves as they
  are read in, 1.65 MB.
- **The driver** is Nintendo's, with the DS's sound hardware behind it, in
  the engine's own C ([The DS's sound driver](../rom/ds-sound.md)).
  `python3 tools/ds_verify.py` holds it against the original, running in an
  emulated DS, in every tick of every channel and every sample of the mix.
- **The rate.** A DS mixes 32,728 samples a second. `ds_out.c` takes them
  to the device's 48,000 through a filter of 24 taps: level to 13 kHz,
  0.9 dB down from there to 15 and 2.1 up to 16.3, where a DS stops.
- **The level** is a DS's times 210/256. The songs then sit where BN6's own
  do: the median of the 40 was −14.6 LUFS, BN6's is −16.3, and their copies
  on BN6's engine came to −17.0.

**Following the game.** BN6 begins, stops, fades and slows its music in
many places of its own code. So it still has the copy to do that to, in the
same slots, silent from the first note (`sound_quiet_songs_own`,
[The core's sound](../engine/emulation/core-sound.md)). After each frame
`music_ds.c` reads the game's music player and `ds_follow.c` does the same
to the DS's song:

| The game's player | The DS's song |
| --- | --- |
| begins the copy | begins with it. A state loaded in the middle of a song goes on from the copy's clock (24 to a beat, a DS's 48) |
| stops, or takes another song | is cut, as [the DS's game cuts](../rom/ds-sound.md#what-the-game-does-to-a-song) |
| fades it | fades with it, each step spread over its frames |
| turns it down, slows it, raises it | does so too: the music at half under a DarkChip on the Custom screen, a Glitch layer's drag |
| comes to the copy's end | comes to its own |

In between it runs free. MP2K halves a tempo to store it, so a copy can be
1% off a DS's pace, and nothing pulls the song to it.

**Beside the game.** Under a screen of the engine's that holds the game the
song plays on, and under the Jukebox it waits. Fast forward leaves it its
pace, whatever `fast_music` says. A [saved battle](../engine/emulation/battle-clips.md)
has it too: the core that plays the battle again has the copy silent, as
the game had it, and the song is laid over that core's sound. Songs the
engine plays itself are on the same driver: the Jukebox's and
[one left on for a run](../game/pet.md#the-song-on-a-run), the Virus Den's
and [the café's](../game/netcafe.md#music-and-wipes).

**What it costs.** In PPSSPP at 333 MHz a second of music takes 106 to
145 ms, depending on the song: 1.8 to 2.4 ms of a frame's 16.7. An effect
adds 1.0 ms while it sounds, five at once 1.1. The 3DS's modelled peak is
72.1 MB of its 86. No device was measured. Where there is no memory for
them, the log says so and BN6's engine plays the copies aloud, as it did
before. The PSP always plays them that way
([Small handhelds](../engine/emulation/small-handhelds.md)).

**Check it** with `--render-song x0/0x13:30:PATH` and a listen. In play the
state's `dsmusic` line names the song and what it follows, `dseffects` the
effects that sound. The scenarios `xrom-ds-music` walk the music through a
layer, the PET, a battle with a DarkChip, the win, a CONTINUE and a song
left on in the Jukebox. `xrom-ds-effects` are a chip, a virus and a Navi of
BN5's with sounds of their own.

## The sound effects

Many of BN5's sounds are BN6's as well, and there a run plays BN6's own.
Where a BN5 chip, virus or Navi has one that BN6 lacks, it comes from the
DS cartridge: 33 of its 289 effects, and four more are set aside
(`XSOUNDS`, `src/audio/xsong.c`). Until 23 December 2026 BN6's engine
played copies of those too. Their waves had come down from 11 kHz to 3.7,
and beside BN5's own game they were 8 dB too quiet. Now the DS's driver
plays them (`src/audio/ds_effects.c`) from the cartridge's own data, 206 KB
more to keep.

- **The start** is caught where BN6's sound engine is asked for a song
  (a hook on `BN6_M4A_SONG_START`, `effects_ds.c`). An effect of the DS's
  never gets there. It takes none of BN6's four voices, and no sound of
  BN6's cuts it off or turns it away.
- **The moment** is the one BN6's engine would have had it heard at: in the
  sound of the frame that asked, within 0.3 ms of one of BN6's own. On the
  PSP's core, gpSP, the DS's effects come 6 to 7 ms before BN6's (18 until
  24 December 2026, when [a frame there](../engine/emulation/psp-and-ds.md#the-psp-build)
  still ended 68 lines later).
- **Which gives way** when many sound is
  [the DS's rule](../rom/ds-sound.md#what-the-game-does-to-an-effect), eleven
  at once, on channels apart from the song's. One asked for twice in a frame
  sounds once. Where BN6 stops all sound at a scene's end
  (`BN6_M4A_ALL_STOP`), they are cut too.
- **The level** is the songs' 210/256 of a DS's. An effect that both games
  have is then as loud as BN6's (0.4 dB over it, the median of 218). The
  effects' volume in the options counts for them.
- **The rest follows the game's sound:** fast forward, rumble for MegaMan's
  own, a saved battle's video. A state loaded drops them.

NetBattles and the battles of a shared dive need the same game image on
every side, so there Gregar's own sounds stand in for BN5's, songs and
effects alike.

## BN5's music from the GBA

The songs were right after that, and still not what some players wanted.
The GBA's games came first and have their own arrangements of the same
songs. On 24 December 2026 the owner said yes to them in
[the same discussion](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/discussions/1355).
So the game reads one more cartridge from anyone who has it, **Team
Colonel** or **Team ProtoMan**. Options' Audio then has a line **BN5
music**, DS or GBA (`bn5_music` in `settings.ini`). On GBA, BN5's songs
come from that cartridge wherever one plays: on the layers, in battles, at
home and in the Jukebox.

**Everyone else is left alone.** The game needs three ROMs, and this one
is for a few. The owner wanted no empty slot and no hint about it on the
ROMs screen:

- Without the file Options has no such line and the
  [ROMs screen](../GUIDE.md#the-roms-screen) looks as it did. A on BN5's
  cartridge did nothing once it was in. Now it says that there is this
  music, and A again opens the chooser. Without a chooser it names the
  folder.
- Hand the file over and its music is on: dropped on the window, picked in
  a chooser, on a phone or in the browser. Nobody does that for another
  reason. The desktop, phones and the browser keep a copy as `bn5c.gba`.
- A file that just lies in the ROM folder changes nothing by itself. Team
  Colonel filled BN5's slot until 0.29.0, so many players still have it
  there. They find the line in Options, on DS.
- It fills no slot. Hand it over while Double Team DS is missing and the
  screen says that this is the wrong version. One that only lies in a folder
  is no mistake. BN5's open spot says "Your GBA version only adds music."
  behind what is needed, and nothing else on the screen speaks of it. Until
  0.30.1 the look every three seconds called it the wrong version again, on
  whichever cartridge the cursor was: "the yellow mmbn5 message all over"
  (the owner, 26 December 2026). A look through a phone's folder never
  copies the file, and [ROM sharing](../engine/rom-sharing.md) leaves it out.

**What plays.** The GBA has 35 songs, 0x01 to 0x24 without 0x0A, and the DS
numbers them the same. The five battle themes only the DS has (0x25 to
0x29) stay its own, and so do all the effects.

**How it works** (`src/audio/bn5_gba.c`). The file is told by its game code
and its size, and looked for in the folders the game takes its ROMs from.
Its song table is found by its shape
([Double Team DS and the BN5 slot](../rom/bn5-ds.md#the-gbas-songs-beside-the-dss)),
so any region's edition should do. The songs are laid out in the room the
DS's sequences leave in the prepared view, as rows 0x1B1 to 0x1D4 of its
song table. Everything that plays or copies a song of BN5's takes them from
there, on the engine's MP2K rather than the DS's driver.

In the core no song changes its slot. The run's GBA songs lie over the
bytes of BN5's own themes, and only the slots' headers change. What lay
there is kept and put back when the line says DS again. So a run goes on
with either, whichever it was saved with. NetBattles and shared dives have
Gregar's songs on both sides, as with the DS's.

Turned while a song plays, the same song begins from the other cartridge,
under the PET as well. The game's core is held there, so the engine begins
it for the game's music player (`music_game_begin`, `music_carry.c`).

**Check it.** `python3 tools/mp2k_verify.py x0/all` holds each of the 35 to
Team Colonel playing it. `--bn5-music gba --rom-content -` holds the
run's songs in the core to the ones in the view for 300 frames each. The
scenarios `xrom-gba-music` play a layer, the
PET, a battle and its win, turn the line in a run and go on with a run saved
the other way. They drop the file on the ROMs screen too, and look that
nobody without it reads of it. The state's `bn5music` line says whose songs
play and which one. Only Team Colonel (USA) was at hand.

## The copy BN6 plays

`src/core/rom_ds_music.c` turns the DS sequences into MP2K tracks. It
keeps up to eight parts, converts the 48-tick timings to 24 and decodes
the two banks' IMA ADPCM to signed 8-bit PCM at a reduced rate. Instrument
envelopes are approximate. Some DS controller events have no counterpart.
The effects in `XSOUNDS` have copies from
[the DS's effects bank](../rom/bn5-ds.md#battle-themes-and-sound-effects)
too. The two players in an Arena match use shared Gregar rows for all of
them. The GBA addresses below are Team Colonel's.

The copies are heard only where the DS's sounds couldn't be kept, and by
the content check, which plays them. What follows was measured on them.

The DS music converter keeps percussion up to 300 ms long at about
10.5 kHz. Other samples keep the 4 kHz target. It rounds the stride to
a whole number of source samples and uses that stride for pitch and
loop points too. A three-tap filter compensates for the high frequencies
lost in averaging and linear interpolation. Track volume keeps 15/16
of the original value, up from 3/4. Both changes apply to music only.

After filtering, the converter leaves magnitudes through 60 unchanged
and eases larger peaks toward 74 on the signed 8-bit scale. This leaves
room for simultaneous voices. A trace of MP2K's byte additions found
loud sums wrapping to the opposite sign, audible as clicks. The change
runs once on import and leaves effects and the mixer alone.

`--rom-content` plays 4,200 frames per BN5 Jukebox song. On each side
it compares consecutive signed samples before output filtering, including
the step between frames. The 40 songs had 880 steps larger than 180 units
in 0.29.0 and zero with the peak limit. This check covers the mix.
It cannot detect a device running out of buffered audio.

Before peak limiting, a 45-second host replay of ACDC Area (seed `0xc3847066`, song
`0x13`) showed integrated loudness rising from −18.9 to −15.5 LUFS. The mean
level after two 3 kHz high-pass filters went from −46.0 to −36.7 dBFS.
`--rom-content` checks the first 300 frames of the song at the mixer.
It requires an RMS of at least 3,800 on the signed 16-bit scale and
an RMS of at least 10% of that signal for the differences between
consecutive samples on each channel. Raising volume alone would leave
the old ratio of 7.1% unchanged.

**What the copy loses.** 22 of the 40 songs have nine to twelve parts and
the converter keeps the first eight. BN6 sounds four sampled voices at
once, and by their lengths alone more than four notes sound together for
68% of The Net (`0x13`), 99% of Undernet, 93% of Virus Busting and 92% of
Boss Battle. Melodic samples come down to 4 kHz. The parts' own priorities,
vibrato and the DS's volume curve are dropped.

A rough model, made before the driver above and never compared with a DS,
played 25 seconds of five songs (`0x13` to `0x16` and `0x21`) whole, then
under these limits, then with one lifted at a time. Under all of them the
levels in third-octave bands over time correlate at 0.67 with the whole
arrangement's. Eight voices alone would give 0.81, the volume curve with
the priorities 0.70 and full-rate samples 0.66. Twelve voices with the
curve and the priorities give 0.83, and full-rate samples on top of them
0.99. BN6's engine has no room for that: more voices cost the core's
processor time and larger samples the last 17 KB of the song region.

Each DS effect selects from a compact table of voices. For a sequence
with one program change, the table starts at that voice. This lets
`xsong` copy just the one entry. A drum kit also has one copy per source
address in each cartridge. Its first user creates the table, leaving
unused keys silent. Later songs fill only keys it still lacks. A
standalone effect packed into a virus family's own room remains
independent.

At 149 themes and fixed assignments, the [census](status.md) found
22 uses of just three kits. Sharing them recovered 29,184 bytes,
from 652,772 to 623,588 bytes used in the 655,360-byte song region.
That pass included the four BN4 comp themes, Duo and Tournament Bout.
The [PSP's page allocator](../engine/emulation/psp-and-ds.md#all-three-roms)
still found 75 spare pages in the prepared view.

With two more BN4 effects installed, the emulator used 623,676 bytes.
A separate playback check installed all 151 assignments before playing
any. The stereo output matched the source for every frame, both with
the fixed slots installed in table order and with that order reversed.
Each pass covered 87,781 frames. The 22 music tracks ran through their
first loop or ending and another 180 frames, the effects for 300 each.
Silencing the BN4 kit deliberately caused 11 mismatches, all of them
BN4 music. Every BN5 mix stayed identical.

With the higher-rate percussion, installing the themes and every fixed
assignment in `tools/census_audio.py` used 637,760 of 655,360 bytes.
A longer sample can move a song even when the map stays the same.
On CONTINUE, `layer_resume_music` checks an imported header against
the live song table. If it moved, the warp restarts the map's song
before the player can read the old tracks.

The [Jukebox](../game/pet.md#the-jukebox) adds all five of Double Team
DS's alternate Virus Busting arrangements. The run's battle choices stay
the same. A song left on there plays [on the run's layers](../game/pet.md#the-song-on-a-run)
in place of their own, from the cartridge's data and without a song slot.
Every cue in the table below keeps its moment. The developer's separate [sound test](../rom/bn5-ds.md#the-ds-sound-test)
uses no song slots.

## Where a run plays them

Where a run has a moment BN5 has, BN5's song for it plays there, as BN5
plays it. BN6's music player holds its copy, made once by
`src/audio/xsong.c` with the board's songs ([Liberation Missions](../game/liberation/overview.md)), after
every song copied before it, so each keeps its place in a saved state.
Each cue is the moment's own in BN5, read in its code or scripts
([BN5's maps, songs, text and objects](../rom/bn5-world.md), Where BN5 plays its songs):

| Song | Where BN5 plays it | Where a run plays it |
| --- | --- | --- |
| 0x1C, Before the Boss | before a fight: ProtoMan or Colonel showing himself, the scenario comps' last maps, a mission's opening | a guardian's prelude on BN5's areas, as he logs in (`guardian_prelude_song`, set by the layer with its battle themes); a dark layer's opening (PR #207) |
| 0x18, Area Liberated | a mission won: its board's routine 6, the Colonel's tally of target and actual phases | a dark layer won, as the words of its par begin; the board's own song again once the prize is given |
| 0x24, One-Turn Win | a liberation's battle won in its first turn, in place of the win's usual song (0x08007A82) | a liberation's battle won in its first turn, BN6's own win answered by a hook on its song (`BN6_WIN_SONG`, `win_song.c`, armed by `liberation_cues.c`) |
| 0x17, Final Battle | Nebula Grey's two story records (0x4F, 0x68) | Nebula Grey's battle, the run's last act's guardian where BN5 dresses the Graveyard (issue #1057; copied at the grown slot 0x1FC on the music player (the themes' twelve slots are taken) and begun by a hook on the battle's start, `win_song_start`, the record's byte holding the boss theme; `guardian_nebula_grey_song`, set with the layer's songs; [BN5's Navis](../game/bosses/bn5-navis.md), Nebula Grey) |
| 0x0E, Hope | where help comes: the friends' Navis, MegaMan's voice heard again, the last rally | [the base camp](../game/base-camp.md), where Dr. Hikari counts on the two of them: the power back in the opening, over the cut to Lan asleep, and "They're both coming home." before the endless net's Nest (`src/director/camp_music.c`, its copy at the fixed slot 0x376 in `XSOUNDS`, on the music player) |
| 0x19, Victory, and 0x1F, Fanfare | a battle won (`BN5_BATTLE_WIN_SONG`, 0x08007530, and a liberation's, 0x08007A82): 0x19 for its battle kinds 4 and 5 or where the options' bit 2 is set, else 0x1F. BN6's win picks between its own 0x19 and 0x1F the same way (kind 8 too), so the numbers name the same moments in both games | a battle won on a layer drawn in BN5's areas or a dark layer's mission maps: BN6's win's pick kept, its number answered by BN5's song of that number (`win_song.c`, the same hook; their copies at the fixed slots 0x370 and 0x371, beside BN5's other sounds, `XSOUNDS`). BN4's areas keep BN6's (their win not traced) |

**Why these** (the game-design skill's lens): music is a cue of where
the player is and what is at stake, never noise. A dark layer's
dialectic is clearing fast against clearing safely, the par its measure;
the win's own songs keep a BN5 area BN5's to the end of each fight, as
its battle theme already does (variety a veteran hears: the core loop's
lack 5), and the one-turn jingle answers mastery at the moment it happens, beside the
1 TURN LIBERATE! banner that already says it (the sound never the only
sign), and the won song closes the board's session where BN5 closes its
mission, a beat apart from every battle's fanfare. The prelude keeps a
BN5 area BN5's through the guardian's whole scene: its theme, its
before-the-boss song, its boss theme, as its battles' music already is
(a super boss's staging keeps BN6's, [Guardians and super bosses](../game/bosses/overview.md)). Weighed and left
out: Nebula 0x02 (no scene of Nebula's own in a run), Challenge 0x23
(no such place), Sorrow 0x0D (BN6's own defeat and game over already
speak at a run's losses). Hope 0x0E was left out too while no friend
arrived in a run. The base camp has the moment for it.

**Beach Day** (`0x06`) plays in the [Virus Den](../game/virus-partner.md#by-the-trees)
by the owner's choice, on the DS's driver. It takes no slot in the core.
The den mutes the field music and leaves effects audible until the warp home. Only a
recording chosen at the cabinet can start a dance. Check with
`--render-song x0/0x06:8:PATH` and [the garden's sound checks](../game/den-minigames/games.md#sound-in-the-garden).

**Verification.** With all three cartridges, set `CYBERWORLD_EMU_DEBUG=1`
and `CYBERWORLD_AUTOPILOT=1`. The install log records the slot and
cumulative copy size. On `--net-biome x0 --seed 2 --dev god,onehit`
a won battle reached Victory's header in slot 0x370. On
`--run-depth 5 --dev dark,god,onehit --seed 2` the board cycled from
0x41 to 0x42 and back, and a first-turn win reached slot 0x373. The
[slot map](../rom/sound.md) explains why these numbers fit their calls.
The content check starts each assigned theme from silence and compares
300 frames of the installed stereo mix against its source.
