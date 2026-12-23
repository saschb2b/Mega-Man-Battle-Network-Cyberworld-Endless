---
type: Engine Mechanism
title: "BN5's music in a run"
description: "Where a run plays BN5's songs through BN6's music player (`src/audio/xsong.c`): Before the Boss 0x1C at a guardian's prelude on BN5's areas, its Victory 0x19 and Fanfare 0x1F at a battle won there, Area Liberated 0x18 and One-Turn Win 0x24 on dark layers, Final Battle 0x17 at Nebula Grey's battle."
tags: [multirom, bn5]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T17:26:20Z }
---

# BN5's music in a run

The GBA references below describe Team Colonel. With [Double Team DS](../rom/bn5-ds.md),
`src/core/rom_ds_music.c` turns the DS sequences into MP2K tracks. It
keeps up to eight parts, converts the 48-tick timings to 24 and decodes
the two banks' IMA ADPCM to signed 8-bit PCM at a reduced rate. Instrument
envelopes are approximate. Some DS controller events have no counterpart.
The [DS effects bank](../rom/bn5-ds.md#battle-themes-and-sound-effects)
supplies the effects assigned to BN5 in `XSOUNDS`. The two players in
an Arena match still use shared Gregar rows for the copies.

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

**Why it does not sound like the cartridge.** A player asked in
[discussion #1355](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/discussions/1355).
Every song is the right one ([its own map lists](../rom/bn5-ds.md) say
so), but a DS arrangement does not fit BN6's sound engine. 22 of the 40
songs have nine to twelve parts and the converter keeps the first eight.
BN6 sounds four sampled voices at once, and by their lengths alone more
than four notes sound together for 68% of The Net (`0x13`), 99% of
Undernet, 93% of Virus Busting and 92% of Boss Battle. Melodic samples come
down to 4 kHz. The parts' own priorities, vibrato and the DS's volume
curve are dropped.

What each limit costs was measured on 22 December 2026 with a model of
the DS sound driver. It played 25 seconds of five songs (`0x13` to `0x16`
and `0x21`) whole, then under our limits, then with one limit lifted at a
time, and the levels in third-octave bands over time were compared with
the whole arrangement's. Under all our limits their correlation is 0.67.
Lifted alone, eight voices give 0.81, the volume curve with the priorities
0.70 and full-rate samples 0.66. Twelve voices with the curve and the
priorities give 0.83, and full-rate samples on top of them 0.99. So the
voices come first, then the samples. Inside BN6's engine more voices cost
the core's processor time, and larger samples the last 17 KB of the song
region. *Assumed:* the model follows the driver as emulator authors
describe it. It was not compared with a DS.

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

Where a run has a moment BN5 has, BN5's song for it plays there, as BN5
plays it, through BN6's own music player: its copy made once by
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
by the owner's choice. The Jukebox's MP2K player reads the song directly
from the Double Team DS conversion. This takes no slot in the core. The den mutes the
field music and leaves effects audible until the warp home. Only a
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
