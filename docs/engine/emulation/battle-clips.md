---
type: Engine Mechanism
title: "Saving a battle clip"
description: "How the client keeps a run battle in memory and renders a video with stereo sound on request from RESULT or the deletion summary."
tags: [engine, emulation, battle, replay]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T01:30:00Z }
sources:
  - { id: gallery, resource: "src/core/replay_gallery.c", title: "Navi Log grid and file details" }
  - { id: player, resource: "src/core/replay_player.c", title: "Playback, pause and the sound clock" }
  - { id: reader, resource: "src/emu/replay_movie.c", title: "Movie index and video decoder" }
  - { id: decoder, resource: "src/emu/replay_aac.c", title: "AAC playback on Android" }
  - { id: apple, resource: "src/core/replay_apple.m", title: "Share a movie on iOS and macOS" }
  - { id: clip, resource: "src/emu/battle_clip.c", title: "Battle lifetime, export and prompts" }
  - { id: tape, resource: "src/emu/battle_tape.c", title: "Inputs and host changes on the original and playback cores" }
  - { id: video, resource: "src/emu/clip_video.c", title: "Frame conversion, H.264 and the playback core's stereo sound" }
  - { id: race, resource: "src/director/duel_card.c", title: "Live and recorded race clocks" }
  - { id: duel, resource: "src/director/director_duel.c", title: "Chaud’s verdict" }
  - { id: lineup, resource: "src/emu/clip_match.c", title: "Opening roster and battle picture" }
  - { id: cards, resource: "src/emu/clip_card.c", title: "Matchup, watermark and closing animation" }
  - { id: brand, resource: "tools/clip_brand.py", title: "Title artwork, download QR and original music" }
  - { id: android, resource: "android/app/src/main/java/io/github/saschb2b/cyberworldendless/GameActivity.java", title: "Android chooser launched by shareReplay" }
  - { id: provider, resource: "android/app/src/main/java/io/github/saschb2b/cyberworldendless/ReplayProvider.java", title: "Single movie read grant and attachment metadata" }
  - { id: manifest, resource: "android/app/src/main/AndroidManifest.xml", title: "Private provider and per-build authority" }
  - { id: aac, resource: "src/emu/clip_aac.c", title: "Android MediaCodec, stereo packets and encoder delay" }
  - { id: mov, resource: "src/emu/clip_mov.c", title: "QuickTime tracks and their shared clock" }
---

# Saving a battle clip

A player can [save the fight](../../GUIDE.md#saving-a-battle-clip) after
seeing how it ended. Skipping the action costs no extra press. The
ordinary result, reward and run summary stay in charge. A loss stays a
loss, including when the player cancels an export or the disk fills up.

## During play

The client takes one opening snapshot using the Arena's
[single-core rollback](../../online/arena/rollback/what-it-puts-back.md)
(`arena_core_snap_save`). A run's battle depends on more than the keys.
The director writes between frames, and [hooks](hooks.md) can write in the
middle of a frame, change registers, halt the CPU or redirect a call.
`battle_tape.c` keeps those effects and the keys the core actually saw in
execution order. It remembers a changed cartridge page just before its
first write, so it can recover the opening cartridge without making a
second copy at every encounter. [^tape]

The roster comes from the live opponents when the first Custom screen
or fight opens. The fight phase can still be showing a transformation.
Once the battle clock starts, the client keeps one rendered picture
and its [standing sprite mask](../stereo.md) in memory, 192,000 bytes
plus the bounds. Matching bodies to their starting panels keeps the
first turn's form and [colours](../../game/looks.md), even after a
deletion. HP plates and the chip queue stay out of the matchup. If
the picture is unavailable, the names still introduce the fight.
[^lineup] [^cards]

For [ProtoMan's duels](../../game/rival.md), the clip keeps the terms
at battle entry. Only a timed race reserves an extra word beside each
frame's keys. After the director processes that frame, the word holds
the displayed time (zero while hidden) and whether a hit has counted.
The player's HP alone cannot tell whether a hit fell inside the grace
period. [^clip] [^tape] [^race]

No frame encoder, file or server runs for the replay during play. The
input and effect log has a 16 MiB allocation guard in case the game sits
at chip select indefinitely. If it fills or the snapshot cannot be made,
the fight continues and the result says **No replay**. The client discards
the recording on leaving the result or on escape. On a deletion it keeps
the fight through GAME OVER and the summary's tabs. A reset discards it.
The Battle Lab, Virus Battler and the Arena use different battle paths.
The browser, New 3DS and gpSP builds leave the feature out. [^clip]

## On Save video

A private mGBA core gets the opening cartridge and snapshot. Its breakpoint
handlers play back the recorded effects and instructions. They never call
the live handlers or deliver their events to the director. A different
hook address, a different order of frames and hooks or a different final
VRAM checksum fails the export. [^tape]

Rendering advances in short batches between input polls so the mapped
Cancel button works throughout. The movie streams to the data folder's
`replays/` directory, with a timestamp and a sequence number to keep
existing clips. A cancelled or failed write removes the incomplete file
and leaves the fight available to try again. The saved notice points to
the Navi Log. File details belong to the selected movie there.
[Portable saves](../saves.md) carry progress without the movies.
[^clip]

On a win the recording includes up to two seconds of RESULT, ending
sooner if the player asks to save. The replay skips a solid opening
screen and the sound that went with it. It keeps flashes during the
fight. The last battle picture comes from the same core as the rest.
Only after the blank check does the exporter blend a small gold infinity
into the upper right of the movie. [^clip] [^cards]

The matchup names the challenge and shows the target for a race.
The exporter draws the live clock panel into each visible race picture
using the recorded values. The closing card gives both times and
Chaud's verdict for a completed race. RESULT comes before Chaud speaks,
so the clip uses his scoring function without updating the record.
A deletion gets **DELETED** in place of a finish time. A NetBattle
has no race clock. These details travel in the video itself.
[^cards] [^clip] [^race] [^duel]

The opening borrows the pickup and title hook from *Follow Me*, the
0.29.0 trailer. The band hits as the silhouettes reveal the fighters.
The logo keeps the trailer’s F minor ninth, with the celesta and steel
pan answering the hook as the words arrive beside a steady download QR.
The cards take 66 and 48 pictures at 30 per second. Both cues use the
movie’s own 32 kHz, 16-bit stereo clock. The exporter ramps the battle
sound over four milliseconds at each cut and uses the same encoder for
the whole movie. The game never needs the FluidR3 GM soundfont.
To rebuild `src/emu/clip_brand.h`, `clip_opening.h` and `clip_closing.h`,
run `python3 tools/clip_brand.py` with Pillow, qrcode 8.2 and the
`cyberworld-music` Docker image.
[^cards] [^video] [^brand]

[Minih264](../../code/third-party.md) encodes one 240 by 160 picture
per two GBA frames, about 30 pictures a second. Every frame contributes
to the sound, even when its picture is skipped. The playback core runs
at the GBA's pace. Its two channels go straight to the movie at 32 kHz,
independent of the device volume and the live audio buffer. The tape
holds the writes that silenced [Double Team DS's songs](../../multirom/music.md#the-dss-own-sound),
so that core plays their copies silent as well. `battle_clip.c` follows
its music player and lays the DS's song over each frame's samples. The
tape also says where the core comes past a hook (`tape_watch`), so
[the DS's effects](../../multirom/music.md#the-sound-effects) begin there
as they did in the game. [^video]

The number of stereo samples from the core sets each H.264 picture's
duration, so rounding the GBA's frame rate cannot accumulate drift. The
QuickTime writer streams both tracks and keeps their indexes in memory
until the file closes. PortMaster and desktop builds store 16-bit stereo
PCM beside each picture. [^mov]

On Android, MediaCodec encodes the sound as stereo AAC-LC at 96 kb/s
during export. The writer indexes each packet of 1,024 samples separately.
It pads the last packet with silence and uses a QuickTime edit list to
play just the original interval. It uses the encoder's reported delay
when available. Android's software encoder can omit it, so the default
is the two packets measured on Android 14. [^aac] [^mov]

If the encoder cannot start, the same export uses PCM. If an export fails
while rendering, **Retry save** uses PCM for that battle. Cancelling a
save leaves compression available on the next attempt. [^aac] [^clip]

## Watching a saved clip

On builds with Save video, Select switches between Emblems and Replays
in the [Navi Log](../../game/meta/achievements.md). The owner chose
the Route screen’s two tabs to keep the title menu the same height.
L and R turn pages on either tab. The gallery reads the data folder’s
`replays/` directory on entry, newest timestamp first. It keeps four
thumbnails for the visible page. After 24 ticks on one clip, a silent
preview replaces its still. Moving to another clip restores the still
immediately. A desktop pointer moves focus only when the mouse moves.
Leaving a movie returns to the same selection. A damaged movie can
still be located. [^gallery]

The gallery reads the movie, so it works after a restart without the
battle tape, the original run or a separate catalog. The reader accepts
the QuickTime layout and AVC configuration from the game’s encoder.
The preview loops over up to two seconds near each end of the battle,
skipping the matchup and closing cards. It seeks directly to each
key frame and decodes at 30 fps without opening the audio track.
Opening the movie closes the preview and starts at the first picture.
[h264bsd](../../code/third-party.md) decodes the video. [^reader]

The player reads ahead on the main thread. The sound callback consumes
32 kHz stereo samples from a ring at the device’s 48 kHz rate. The
number consumed sets the picture clock. Pause stops both, and closing
the movie restores the previous sound source. With no sound device the
game’s 60 Hz clock advances the pictures. Android reads the AAC
configuration and the encoder delay from the movie. Only the original
interval plays, as it does for PCM. [^player] [^decoder]

## Sharing a saved movie

On Android, iOS and macOS, the gallery checks the selected movie
before offering Share. START opens the system share sheet. If sharing
is unavailable, the shortcut and its touch target disappear together.
Elsewhere START opens File with the actual directory and filename.
Windows and Linux can copy the full path. The gallery runs offline.
[^gallery] [^apple]

Android checks for an app that accepts the movie before offering
**Share video** on RESULT or **Share** in the gallery. Both open the
same chooser. Cancelling leaves the result, reward and movie in place.
[^clip] [^android]

`ReplayProvider` accepts a single win or loss filename in
`files/data/replays/`. Android's [share sheet](https://developer.android.com/training/sharing/send)
gets a `video/quicktime` attachment with a temporary read grant for that
one content URI. The receiving app can read its name, size and bytes.
The provider is private, with a different authority for the
[nightly](../nightly.md) and release. It runs outside the game process
so the recipient can still open the movie while the game is stopped.
[^provider] [^manifest]
