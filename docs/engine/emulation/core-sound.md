---
type: Engine Mechanism
title: "The core's sound"
description: "How the core's sound reaches the device: `audio_pace.c` nudges mGBA's resampling by the ring's averaged fill and fills the ring again after a hitch, settings.ini's `sound` and `output` shape it, and a hook on TrkVolPitSet (`sound_quiet.c`) makes the quieter of music and effects quieter or silent."
tags: [engine, emulation]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T06:30:00Z }
---

# The core's sound

mGBA's blip buffers resample the GBA's sound to the device's 48 kHz, a
frame at a time, into `emu.c`'s ring, which the audio callback reads. The
GBA runs 59.7275 frames a second and the loop 60, so the core makes 0.45%
more sound than the device plays: the rate the blip buffers resample to is
nudged by how full the ring is (`audio_pace.c`), and the game's sound
plays 0.45% high and fast, as every 60 Hz emulator plays it. The nudge
reads the ring's fill averaged over about two thirds of a second. It read
the fill itself before: the device takes the ring in blocks (512 samples
on a desktop, 1024 on a handheld, more on some sound servers), so the
fill after each frame swung by a block, and the pitch with it, 10 to 18
cents from one frame to the next in a model of those reads (40 with
2048-sample ones), a warble on held notes; averaged, under a cent
(`tests/test_core.c`'s `test_audio_pace` holds it there, and fails on
the old way). A ring past `LAT_MAX` is still cut to its target, the
average with it.

On a display a little off 60 Hz a frame lasts as long as its refresh
([The loop's pacing](../frame-pacing.md)) and makes as much more or less
sound: `P.slow` is multiplied on, 0.1% at 59.94 Hz. The nudge alone holds
the ring at 59.94, but in the model it ran dry nine times a second at
59.5. `test_audio_pace` runs 59.1, 59.94 and 60.9 Hz too.

On 3DS the ring targets 2,336 stereo frames at 48 kHz. The extra 800
frames give a late update one refresh of room. The device reads 1,024
frames at once. In `test_audio_pace` one update misses a refresh every
121 frames and catches up on the next. The old 1,536 target ran dry
six times in a minute of those reads. The 3DS target held throughout.
Longer stalls can still drain it.

**After a hitch.** The device plays on while the game stands. Where a frame
took longer, or the display held a picture for a refresh more, the ring is
as much emptier, and a read that finds it dry is a crack. The loop used to
make up for that time with a frame nobody saw, whose sound filled the ring
again. It lets the time go now ([The loop's pacing](../frame-pacing.md),
What is let go), and the nudge alone takes a second or two to fill the
ring, in which each frame a little late was another crack. So the next
frame is heard longer: by what the hitch took, or by all the ring lacks
once a read has found it dry, up to half a read over its target
(`audio_pace_lacks`). Its end is heard twice, joined by a crossfade of 5 ms
where it is most like what came before (`audio_longer`), and the frame
after it goes on where that one ends. No frame is played for it and no
silence added.

Cracks a minute in a simulation of the loop, the display and the device's
reads at 59.94 Hz, something standing still for 4 to 40 ms about every five
seconds (23 December 2026, 80 minutes each):

| The ring | What stands still | The loop before | The time let go, no more | Now |
| --- | --- | --- | --- | --- |
| 1024, read 512 at a time (a desktop) | the display | 10.4 | 32.8 | 10.7 |
| | the game | 7.8 | 9.6 | 8.1 |
| 1536, read 1024 at a time (a handheld) | the display | 6.4 | 17.2 | 4.9 |
| | the game | 6.2 | 7.7 | 5.1 |
| 2336, read 1024 at a time (the 3DS) | the display | 1.2 | 2.0 | 0.6 |

A game of 18 ms a frame, too slow for its pace, was silent for 4.6 seconds
of each minute, and is now for half a second. `tests/test_frame_pace.c`
(`test_holes`) holds the cracks to that and fails without either part.

A ring that is merely low starts none of it: a sound server that reads in
bursts leaves it low 18 to 20 times a minute. Nor does a hitch where the
clock paces the loop (75, 90, 144 Hz). The frames after it come the sooner
there and fill the ring by themselves; made longer as well, they saved no
crack and put the pitch over 15 cents off for 14% of the time.

What the device hears then goes through settings.ini's `sound`
(`src/audio/sound_filter.c`, the engine's own sound too): `gba` as it is,
`soft` with the Legacy Collection's balance. That was measured, not
guessed: its net and virus battle themes found in a recording of it by
their notes (chroma matched against our captures, 35 chunks of 6 s), each
chunk's third-octave spectrum against ours on the same bars. Flat from
300 Hz to 5 kHz, it falls away above (-4.5 dB at 8 kHz, -10 at 10, -18 at
13, -29 at 16) and below (-3.5 from 80 to 160 Hz, -12 at 40), the two
songs within a dB of each other. Soft is three biquads fitted to it,
within 0.8 dB from 35 Hz to 17 kHz: a low-pass at 6750 Hz (Q 0.88), a
high-pass at 68 Hz and a low shelf of -2.5 dB at 320 Hz. It takes the
images of BN6's 10512 Hz mix ([Sound and music](../../rom/sound.md), The sound's mix) down
with the rest of the highs. `mgba` puts it through mGBA's libretro Audio
Filter instead, and `output` lays it out for speakers, headphones or one
ear ([The sound out](../sound-out.md)). None of them touches the game: a
headless capture's frames are the same byte for byte with any.

**The music and the effects** (settings.ini's `music` and `effects`,
levels 0 to 10, Options' Audio; `src/audio/sound_heard.c`; [The sound
out](../sound-out.md) has the whole chain). BN6 plays its music on player
31 and each sound on a player of its own, and works each track's volume
out in one routine, TrkVolPitSet, from the track's own, the fade's and its
pan; each of its notes takes what it worked out ([Sound and music](../../rom/sound.md), The
music and the effects silenced). The louder of the two levels is the
device's gain; a hook there (`src/emu/sound_quiet.c`) gives the quieter
one's tracks their share of what BN6 works out, right and left, worked
out as BN6's own code does it (its fields read from the ROM's code,
verified there), and a silenced player's none, and leaves the rest
untouched: the notes play on, quieter or silent, so the effects take the
channels they took before, and the game runs as it did. A change tells the
tracks that play, of the players whose share it moves, to work their
volume out again before the next frame; so does a state's load, whose
tracks hold what the setting was when it was saved. The engine's own MP2K
does the same in its C (`mp2k_shares_set`), but for the song the Jukebox
plays, which was asked for and plays at the game's own level where the
music is off; with both off the device hears nothing at all.

**One song silenced.** Where [a song from the Jukebox](../../game/pet.md#the-song-on-a-run)
plays in place of a layer's own, the hook gives the music's tracks none
only while the game's music player holds that song's header
(`sound_quiet_song_away` takes two: the song of the layer MegaMan stands
on, and the one still sounding as he leaves it). The player is asked at
each call, so a battle's theme or a jingle begun there is heard from its
first note.

**A cartridge's songs silenced.** The copies of
[Double Team DS's songs](../../multirom/music.md#the-dss-own-sound) are
silent the same way (`sound_quiet_songs_own`): the engine plays those
songs on the DS's own driver, over the core's sound, and the copy only
keeps the game's time. The hook asks whose song the player holds at each
of its tracks' volumes, so the first note is silent too.

**A sound beside the core's.** That cartridge's
[effects](../../multirom/music.md#the-sound-effects) never reach BN6's
sound engine. They are added to each frame's sound as it is taken from the
core (`emu_sound_beside`), before fast forward shortens it or the ring
takes it, on the core's thread where it has one. A frame that isn't heard
still counts for them, and a state loaded drops them.

A silenced note on the PSG ticked all the same. CgbSound starts a note
with an attack at volume 0 and lets the PSG's own envelope step up. At
64 Hz it reached 1 of 15 on the right before the next frame held the
note at the volume worked out, none: a peak of 768 at every note in the
dump. A second hook as CgbSound begins (`BN6_M4A_CGB_SOUND`) takes the
attack from the notes a silenced player has just begun
(`BN6_CHAN_ATTACK`), and the dump is silent to the sample (22 December
2026). Options' levels at Off and fast forward's music go through the
same two hooks.

The Arena's and the stands' cores take no hook: each player's system runs
both GBAs and hashes their states whole, sound and all (`arena_pair.c`),
so a NetBattle is heard at the louder of the two levels.

The levels were proved on the core's sound dumped (`CYBERWORLD_AUDIO_DUMP`, a Central layer, `--seed 2`):
with the music off nothing from the moment the net's song begins, the
jack-in's effects alone before it; with the effects off nothing in the
jack-in's sound, and the song at the same level (within 0.02 dB) and
envelope (0.95 by 10 ms) as with both; with both on, the same byte for byte
as the build before the hook, and an autopilot run's battles and run log
the same with the effects off. With the levels (2 November 2026): the same
run at the defaults the same byte for byte as the build before them; the
music at 4 under the effects at 10 heard 23 dB down in the song's windows
where no effect plays (18 meant: [The sound out](../sound-out.md) has what
the share costs), the effects at 4 leaving the music's windows as they
were; the hook's numbers checked in `tests/test_emu.c` against BN6's own
(0x6F and 0x8D for a track at 127, 64, panned -8; 0x0E and 0x12 at a share
of 32).
