---
type: Feature
title: "7. A town that remembers"
description: "A town that remembers (issue #87): the plaza Mr.Prog calls the Net's news, four townsfolk speak of the run (`town_words.c`), and people stand elsewhere at each visit (`town_folk.c`)."
tags: [world, home]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-15T18:34:04Z }
---

# 7. A town that remembers

- **The run**: people speak of the last guardian deleted, the act,
  MegaMan's HP, the Cross he brought, the threat. One line each, BN6's
  voice ([Voice](../../voice/rules.md)); returning players hear less.
- **The runs**: how the last run ended, the best layer, a guardian beaten
  often ("Back for SpoutMan again, Lan?").
- **Crowds that move**: people stand elsewhere at each visit, and more of
  them walk (sprites with all four walks, [The overworld](../overworld.md)).
- **The news**: a board or the TV reports the net (the guardians deleted,
  the depth, Lan's name beside the best layer).

As built (issue #87): Central Town's plaza Mr.Prog, who explained the old
statue's port, calls the Net's news in a Mr.Prog's capitals: at a run's
start how the last run ended ("BLASTMAN'S COPY DELETED MEGAMAN! ON LAYER
3!", the Nest brought down, or the layer it reached; the very first run
the new Net under town), after an act the guardian just deleted and
where. Four people have lines of the run's (`town_words.c`, one line a
person, each visit its own): Lan's classmate ("Lan! You beat BlastMan's
copy? No way!", then the guardians counted), the neighbor (the threat,
then "Back home already?"), the man from the lab (the best layer Dad keeps
looking at, then the readings coming in) and the gossip by the statue (a
guardian MegaMan has beaten three times or more, else the Net that copies
every battle); the rest say what is said at their place. At each visit a
different one in four is out and the standing people trade places
(`town_folk.c`: from the run's depth, so a CONTINUE finds them where they
were; a walker keeps his walk, the Mr.Prog and the robot dog theirs).
The profile keeps how the last run ended (`last_lost_to`, `last_won`).
On the morning after [the base camp's opening](../../game/base-camp.md)
five of them speak of the night the lights went out, and so does Lan at
his front door (`town_morning_folk` in `town_lines.c`). That's over once
he comes home from the first act.
More walkers and news on the TV are still ideas.

## The living room TV

The downstairs TV plays the full MegaMan NT Warrior opening from the
beginning on each visit. The owner supplied the video and approved
shipping this silent 32 by 18 conversion as an exception to the asset
rule. The executable contains one copy of `src/director/nt-warrior.ctv`
(724 frames, 417,800 bytes). The original MP4 stays out of the build.

Check the set and Lan and MegaMan catch someone watching them. Lan turns
to face the player as he asks how long they've been there and looks back
at the set when the box closes. The [TV check](../../rom/world.md)
follows the eight cells of the set itself.

To replace the opening, install FFmpeg, Python and Pillow and run
`python3 tools/house_tv.py video.mp4 /path/to/data`. Use the folder
containing `settings.ini`. To keep part of a video, add
`--start 19.75 --duration 3` (seconds). Remove `house-tv.dat` to restore
the opening. A missing or unreadable file also plays the bundled loop.

Both sources use 12 pictures per second sharing one palette. Each picture
costs 576 bytes plus a single 776-byte header per CTV2 file. The player
keeps 1,600 bytes for the current picture and palette in addition to the
read-only opening. Leaving the house closes any override.

At the foot of the stairs in the
[headless capture](../../devtools/headless-shot.md) setup (town, seed 2, down after
Dad's call), the glass begins at (40, 79) in the 240 by 160 frame. Its
32 columns rise a pixel per pair and each holds 18 pixels. The director
follows the same BG1 scroll as the liberation board, laying one picture
over the glass for five game frames before the LCD filter runs.
