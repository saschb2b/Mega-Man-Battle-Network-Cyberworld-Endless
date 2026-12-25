---
type: Tool
title: "build.py shot: a headless capture's options"
description: "`build.py shot`'s options for a headless capture in the build image: the scenes, run depth, area, guardian, seed, setup and marks, `--talk`, scripted `--input` and `--taps`, and the frames saved."
tags: [devtools]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-25T01:45:00Z }
---

# build.py shot: a headless capture's options

`shot` runs headless in the build image with the repository at `/src` and
`~/.cache/mmbn-ref/roms` (override with `CYBERWORLD_ROM_DIR`) mounted
read-only; `--data-dir` defaults to `.build/data`. `--scene emu` starts a new
run on the game, `--run-depth N` at depth N, `--net-biome N` in one area (`xN` another game's area N, its ROM beside BN6's: [Other games' ROMs](../multirom/overview.md)),
`--guardian N` with navi N guarding every area,
`--seed S` with a given seed, `--scene town` from the town as NEW GAME does,
`--scene dive` a [week's dive](../online/weekly-net.md#telling-a-dive-from-a-run) as the Square's portal begins one, without its server (`--seed` is its net and its week: the same seed again is that week's second dive), on layer 1 or `--run-depth`'s,
`--scene launcher` the ROMs screen (the ROMs in `--rom-dir`; `--launcher auto`, `open` or `off` sets a start's own),
`--scene saves` the SAVES screen,
`--scene summary` the title's run summary (a win's with `--setup short` at
`--run-depth 10`), `--setup NET,FOLDER,THREAT,HELPERS[,CROSS[,OFF]]` the run's setup (CROSS the navi whose Cross it brings, 1-5; OFF the extras switched off, a bit each: 1 Liberation, 2 Tournament, 4 Glitch, 8 Virus Battler, 16 DarkChips, 32 Older nets, [the extras](../game/meta/extras.md)),
`--marks HEX` the title's marks, `--screen auto|whole|fill|stretch` the
scale over `settings.ini`'s (Options' Display), `--colour-correction off|gba|vba|nds|psp`,
`--interframe-blending off|simple|smart|lcd_ghosting|lcd_ghosting_fast` and
`--depth-lighting on|off|debug` (`--voxel` too) [depth lighting](../engine/voxel.md) (debug: what each pixel was taken for, in flat colours; `--voxel-pitch DEGREES`, `--voxel-zoom` and `--voxel-depth` its camera; it shows only in a `--screen-shot`),
`--film on|hud` a trailer's take: `--shot`'s and `--shot-range`'s pictures are the screen's, depth lighting drawn at the screen's own scale however long a frame takes (`--size 1440x960`: six pixels a pixel), and the world stands there without the HUD, the layer's name, a story scene's START prompt and the name under a dream, whoever walks behind the HP or the PET's icon whole (`hud`: without the HP and the name alone, for an area whose game counts something in the corner; `tools/trailers/cinema_takes.py`), `CYBERWORLD_STEREO_SHOT=FRAME:PATH` saves that frame's two eyes of the 3DS's [3D depth](../engine/stereo.md) side by side, `--lcd3x on|off` the GBA's screen's ([The GBA's screen](../engine/lcd.md); lcd3x
shows only in a `--screen-shot`), `--touch` the touch controls from the
start (as on a phone; with `--size` a phone's screen and `--dpi N` its density), `--talk NAME:FRAME,...` opens a
layer's chats at its frames (npc, shop, heal, programs, gift, challenge,
undernet, gate, navigate for a Navi gate, vault, duel for ProtoMan's terms, official for an official gate, trader and bugtrader for a Chip or BugFrag Trader, battler for a Virus Battler (`--dev battler=K` puts one on the layer); intro, defeat, reward for the guardian; status for L; rumor for the layer's whisper (rumor_lines.c), said by the engine; whisper for its second bystander's own script, whose saying keeps a starting folder heard ([The shelf of starting folders](../game/meta/shelf.md)); narrate for a trailer's narrator, Dad saying the boxes the environment's `CYBERWORLD_NARRATE` holds (`|` between boxes, as a words file writes them) in BN6's own chat box ([YouTube](../project/youtube.md), the narrator); dark for a flame of darkness ([The meta layer](../game/meta/overview.md));
fragment for MegaMan's words at a ScrtData; bugfrags gives 50 BugFrags, keys an Unlocker, rushfood three RushFood, wwwid a WWW-ID, zenny 10000 zenny, regup a RegUP3). `--input "FRAMES:BUTTONS,..."` scripts the
buttons, each step held for its FRAMES one after another, not at an absolute frame (`"200:,4:START,100:"` presses START at frame 200; `"200:START"` holds it from 0 to 200, which the title ignores for its first 20 frames; `--shot` frames are absolute) (`UP+RIGHT`, `A`; play.py's dev steps too, `0:place X Y FACE`, `0:flags FROM TO 1`, `0:sig` (MegaMan in the layer's signature, [Identity](../world/level-design/identity.md)), `0:board KIND` (on a dark layer's board, the Navi in play beside the nearest panel of that kind, [Scenarios](scenarios.md)), `0:by NAME` (beside the layer's first of a kind, facing it: `by shop`, `by purple`, `by block`, [Scenarios](scenarios.md), What stands on a layer; `AHEAD` among the buttons the d-pad the way he faces), `0:glitch` (by the Glitch warp or its copy, [the Glitch layer](../game/glitch-layer.md)), `0:guardian` (on to the run's next guardian's layer, the dev menu's Next guardian) and `0:battle`, the layer's next random battle as soon as MegaMan is free on its map, BN5's on its territory; `300:battle` waits its 300 frames first; `0:foes 200@52/01@43` a battle in BN6's engine of the enemy ids named at their panels, column then row, `0:xrecord 811DE10` one of BN5's battle records in BN6's engine (`build.py xrecords` lists them), `0:bracket T IIFFSS/...` BN4's tournament bracket moved into BN6 ([A battle on demand](battle-on-demand.md)), and `0:status freeze 90` its enemies given a status as a hit leaves it, [Dev tools](overview.md); `0:drop PATH` a file dropped on the window, as play.py's `drop`; `0:dump PREFIX` the video memory, palettes, IO registers and OAM as `PREFIXv.bin`, `p`, `i` and `o`, as play.py's `dump`; a script takes 512 steps at most, and a longer one is refused with its count, not run cut short), `--taps "FRAME:X,Y[>X2,Y2];..."` fingers at screen pixels (a tap, or a drag over 20 frames: the touch controls, their menu and editor), `--shot FRAME:PATH,...` and `--shot-range A:B:PREFIX` (with `--watch ADDR:LEN`, those bytes of the core's memory after each frame of the range appended to `PREFIX.w`, as romlab's `watch`: [the bracket's differential](bracket-diff.md))
save frames (the canvas; `--screen-shot FRAME:PATH,...` the whole screen, the touch controls on it; `--second-shot FRAME:PATH,...` the second screen, the 3DS's bottom one with its panel, at `--second-size WxH` an Android display's, and `--second-shot-range A:B:PREFIX` its frames as `--shot-range` the picture's), and `--sheet CAT:IDX:ANIM[:PAL]:PATH` or `--sheet
@CAT:FIRST:COUNT:PATH` draw sprites. Environment variables reach the image
only when `build.py` lists them (`CYBERWORLD_EMU_DEBUG`, `CYBERWORLD_AUTOPILOT`
and the audio ones).

## The autopilot, judged

`CYBERWORLD_AUTOPILOT=1` plays the battle (a Custom-screen planner, chip
reach, dodges, the charged buster, layer heals), and any change of timing
reshuffles a run's encounters, so one seed's win or loss flips by chance.
A change to it, or a claim that a build regressed, is judged by a tally
over seeds 1-12 on both builds, each with a fresh `--data-dir`
(`--frames 15000` or 30000; `--run-depth 3` isolates act 1's guardian);
a day tuned on seeds 1-3 chased noise. `.build/data/runlog.txt`, the
default data folder's, gathers runs of many builds, modes and profiles
and once led a whole bisect after a regression that never was: never
cite it for a build. The README's and release's screenshots, the clips and
`tools/before_after.py` are timed by the `weak` autopilot's rhythm and walk:
compare a weak run's `--shot` pictures with the base build's. Its walk
changed once, on the owner's word ([A walk recorded](#a-walk-recorded)), so a
frame number from before 25 December 2026 that follows a walk may lie some
frames off: look at the picture it takes. The pacing report plays the same
tally for its battles ([Pacing report](pacing-report.md)).

## A walk recorded

The owner of the first scene of 0.30.0's trailer, 25 December 2026: MegaMan
walks "wiggly which we have often in recordings and i want that gone for good
and for future". BN6's pad has eight ways and the net's floors run along four
of them. The autopilot picked the best of the eight afresh each frame, so
between two of them it swung every other frame, and BN6 begins his walk again
at each turn: he slid and shook.

- **Who walks him** asks `src/emu/pad_walk.h`: over panels straight on, a
  corner turned on its panel's middle, over free ground his way kept while
  it leads there within 40 degrees. The autopilot, a dark layer's board and
  a guardian's staging do, and `tools/square_tour.py` has the rule in
  Python. Among the shortest paths the autopilot takes the one that keeps
  his way, or he went down a wide floor in stairs. A new tool that steers
  him uses these, or holds one way at a time.
- **What tells a wiggle**: every headless run counts them
  (`src/dev/walk_watch.h`): a turn taken back, or a stop walked on from,
  within 12 frames. The state says `wiggles N`, and `wiggled FRAME` for the
  last. With `CYBERWORLD_EMU_DEBUG=1` the log names each with its place.
- **What refuses it**: a `--shot-range` with a wiggle in it ends the run with
  exit code 3, where `build.py clips`, `tools/trailer.py` and
  `tools/before_after.py` stop, and a cinematic trailer's take is thrown
  away (`tools/trailers/cinema_takes.py`), its picture named.
- **What keeps it so**: the scenarios `straight-walks/…`, a layer of each
  game, the clips' autopilot, a guardian's arena, Lan's house, a town and a
  board. On the old walk every one of them failed, with 28 to 422 wiggles.
