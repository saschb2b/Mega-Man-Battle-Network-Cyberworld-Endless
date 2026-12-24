---
type: Tool
title: "tools/play.py: a game kept for a playtest"
description: "`tools/play.py`: one game kept per NAME under `.build/play` for a playtest, replayed from its seed and history, a pinned build, and the dev steps (place, flags, stuck, foes, xrecord, status, battle, sig, keynote, second, dump)."
tags: [devtools]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T02:24:00Z }
---

# tools/play.py: a game kept for a playtest

`tools/play.py` keeps one game running per NAME (`.build/play/NAME`: its
saves in `data/`, every command in `history.txt`, the seed in its first
line), so a playtester, person or agent, plays it like the handheld,
reading each picture; a session replays from the seed, `data0/` and the
history. Each start copies the current build into the session's `bin/`;
with `NAME/bin.pin` present its restarts keep that copy, so a rebuild
during a playtest leaves its CONTINUE alone. Dev steps beside the
player's: `place X Y FACING` puts MegaMan somewhere (`place X Y FACING panel` at the centre of the map's panel that holds X, Y, where a wall beside it cannot push him off it: a scenario's panels on a layer it does not know, the shared dive's), `flags FROM TO 1`
sets a block of event flags and `flags FROM TO 0` puts them back,
`stuck NAME` saves the run with BN6 holding MegaMan so (a CONTINUE's
recovery tested, issue #23), `foes 200@52 01@43` a battle of the foes named, `xrecord 811DE10` one of BN5's records in BN6's engine and `status freeze 90` a status on its enemies ([Dev tools](overview.md)), `battle` starts the layer's next random battle once he is free on its
map (on BN5 territory one of its records, in BN6's engine), `guardian` takes the run on to its next guardian's layer (the dev menu's Next guardian), `sig` puts MegaMan in the layer's signature (the state
names it and where it lies), `board KIND` stands the Navi in play on a dark layer's board beside the nearest panel of that kind his walk reaches, facing it (`dark`, `item`, `darkhole`, `guardian`, `next` the board's autopilot's choice and more: [Scenarios](scenarios.md), A dark layer's board), `camera still` leaves BN6's camera still (its mode 0, no one holding it: issue #1016's stuck view, which the next checkpoint mends; [Scenarios](scenarios.md), A dark layer's board), `by NAME` beside the layer's first shop, heal, Mystery Data, lock, gate or pad, facing it (`by shop`, `by purple`, `by block`, `by exit`: [Scenarios](scenarios.md), What stands on a layer, lists the names) and `hold AHEAD 40` holds the d-pad the way he faces, `second` saves the second screen's picture beside the
top one's, `keynote SCENE` starts [SciLab's keynote](../game/keynote.md) at one of its scenes (`start`, `capsule`), `keynote mail` brings its mail as after the title of a later run, `drop PATH` drops a file on the game's window as a player does (a ROM on the ROMs screen, a `.cwsave` on the title or SAVES: [Scenarios](scenarios.md) use it), and `dump NAME` the video memory in romlab's format (and the work RAM and the save RAM beside it, `NAMEe.bin`, `NAMEw.bin` and `NAMEs.bin`, for two dumps compared: what a screen of BN6's wrote) for
`tools/romlab/labtrace.py`.

The layer is fixed by `--seed` before `--` (`play.py start NAME --seed S
-- --scene emu ...`): play.py appends its own `--seed`, random when none
is given, after the game's arguments, so one placed after `--` loses. A
direct `play.py` starts `build/linux/cyberworld`, however old against the
tree (`tools/cw.py play` rebuilds and runs `build/host/cyberworld`); set
`CYBERWORLD_PLAY_BIN=$PWD/build/host/cyberworld` to play the tree. A
direct game of 3000 frames takes about 4 seconds, so sweeps go through it,
several side by side.

## A start's wait

A start waits for the game's sign that it reads batches: its two pipes,
`NAME/in` and `NAME/out`, which it opens only after its whole start (every
ROM read, the other games' families installed). That took past the five
seconds `start` used to allow with three ROMs under
[the 3DS's heap model](3ds-heap.md) and on a busy machine, and the first
batch then went to a file where no pipe was yet. The wait is three minutes
at most (`CYBERWORLD_PLAY_START_WAIT` another), watching the game: where it
ends first or the time runs out, the start says which and quotes `log.txt`'s
last lines. `tools/cw.py`, the scenarios and `tools/square_tour.py` start
their games through the same wait. On Windows the session lives in a
container of its own ([the dev tools on Windows](windows.md)).

## A chip tested against chosen foes

`tools/cw.py play NAME --fresh --start layer --do "chip ID CODE 30; foes
212@52; wait 300"`, CODE one of the chip's record codes (bytes 0-3 of its
record, `0x21DA8 + id*0x2C`; a code its record lacks is logged and the
chip is blank in battle). `--fresh` takes a new seed, so a start gift may
come first and the Custom screen's timing moves: look at each picture
rather than wait fixed frames. On the Custom screen `press A` picks the
first chip, `press START` jumps to OK, `press A` confirms; in the fight
`hold A 4` uses it (a plain press during BATTLE START is lost), and
`--every 6` on that step gives a contact sheet. BeastOut: `--start
"--scene emu --dev quiet,powers"`, RIGHT five times from the first chip
to OK, DOWN to the star emblem, A, then UP and A. The `--talk duel` and
`--talk challenge` chats start on No: count the A presses to the question,
then LEFT and A.

## Sound in a session

A session's game runs headless as fast as it can, its batches apart,
while the sound it opens plays on the audio device's own clock. So the
engine's songs (the Jukebox's, BN6's NaviCust theme under a screen of
ours) trail the frames, and the Jukebox's lights with them: a song a
batch old is still near its start. In session 76 kai6 saw the lights of
BN4's Virus Busting dark at "0:02" and read the song as silent; the
song's first notes come 12 ticks (a fifth of a second) in, and with the
sound in step with the frames the lights are lit 6 frames after A
(replayed 15 November 2026). The log's `music: song` lines name the
engine's songs alone: BN6's own music plays in its core and prints none,
so the room's song come back as the Jukebox closes leaves no line. For
sound in step with the frames, set `CYBERWORLD_AUDIO_DUMP=FILE` and
`CYBERWORLD_AUDIO_OFFLINE=1` (a frame of sound a frame, raw 48 kHz s16
stereo, no device opened): two such dumps of one route, one with a
Jukebox song played and one without, are byte for byte the same from
ten frames after B, in Lan's room and on a layer, the game's own music
playing on. [The PET](../game/pet.md)'s Jukebox says what the player
hears there.
