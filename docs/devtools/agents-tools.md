---
type: Tool
title: "Agents' tools: build, play, capture and compare in a call"
description: "The `cyberworld` MCP server (`tools/cw_mcp.py`; `tools/cw.py` from a shell), whose `shot`, `play` and `build` capture a screen by route, keep a playtest, compare commits or build in one call, answering in words and a picture."
tags: [devtools]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-25T08:21:00Z }
---

# Agents' tools: build, play, capture and compare in a call

An agent checking a change used to spend several calls on each look: the
build (its every compiler line in the answer), `build.py shot` with input
written as frames, a PIL script to turn the BMP into a PNG, a Read of it;
in a playtest, `play.py do` and a Read for every step, the picture 768x576
whatever was asked. The project's MCP server, `cyberworld` in the
repository's `.mcp.json` (and `.agents/plugins/cyberworld/` for Antigravity; `tools/cw_mcp.py`), does each in one call and
answers short: a line of state, what changed, and the picture inline at
the size asked. Claude Code asks once whether to use the project's server
(or `"enabledMcpjsonServers": ["cyberworld"]` in
`.claude/settings.local.json`), Antigravity loads it automatically from the
workspace plugin as `cyberworld_cyberworld`, and the same tools run from a
shell as `tools/cw.py`, which prints the picture's path instead.

| Tool | Does | Answers |
| --- | --- | --- |
| `shot` | a fresh headless game of one batch: `start`, then `do`; `ref` the same by another commit's build beside this one's | the state in words, one picture (a sheet with `every`); with `ref`, what differs, framed and counted |
| `play` | `tools/play.py`'s game NAME kept between calls: `start` (re)starts it, `do` runs input, `do: "stop"` ends it | the frame and screen, the state's lines that changed, a picture |
| `build` | `build.py host`, `linux`, `test` or `lint` | `host ok in 0.8 s, 1 files compiled`, or the complaints alone |

```bash
python3 tools/cw.py shot options/audio                      # a route: Options' Audio page
python3 tools/cw.py shot "jukebox --seed 4" --do "press A; wait 300" --every 60
python3 tools/cw.py shot "CYBERWORLD_AUTOPILOT=1 layer --seed 3" --until "layer>=2"
python3 tools/cw.py shot jukebox --ref v0.13.0                # this build beside v0.13.0's
python3 tools/cw.py play kai --start "--scene emu --run-depth 3" --do "hold UP+RIGHT 40"
python3 tools/cw.py build test
```

**Start** is a route, the game's options, or both, the options after the
route's: `"jukebox --seed 4"`, `"--scene emu --seed 7 --net-biome 3 --talk
shop:430"`; words of the form `VAR=VALUE` first set the game's environment
(`CYBERWORLD_AUTOPILOT=1`, `CYBERWORLD_STATE_POS=1`). A shot's seed is 1
unless given, so two shots, or the two sides of a comparison, are the same
game. The routes (`tools/cw_routes.py`) reach the screens agents look at
most, each checked against the state's `screen` line by `tests/test_cw.py`'s
route reading, by `tools/cw.py shot ROUTE`, which says so where a route
missed its screen, and by `build.py scenarios routes`, which fails there
([Scenarios](scenarios.md)):

| Route | Arrives at |
| --- | --- |
| `title`, `options` (its Display page), `controls`, `options/display`, `options/audio`, `options/game`, `setup`, `saves`, `launcher` | the title and the engine's own screens over it |
| `room`, `pet`, `pet/folder`, `pet/subchip`, `pet/library`, `pet/megaman`, `pet/forms`, `pet/looks`, `pet/mail`, `pet/keyitem`, `pet/options`, `jukebox` | a new run in Lan's room (seed 2), Dad's call paged, and the PET's screens |
| `layer`, `battle` | a run's first layer, its arrival's words paged and the run's opening gift picked, its first offer (`--dev quiet`); its first battle's Custom screen |
| `darkloid/shademan`, `darkloid/blizzardman`, `darkloid/cloudman`, `darkloid/cosmoman` | BN5's Darkloid at V1 in BN6's engine, the Custom screen of his battle (the `foes` step, [A battle on demand](battle-on-demand.md); BN5's ROM beside BN6's) |
| `hp` | Lan's HP after act 2 (seed 3), its words paged |

**Do** is `play.py`'s commands (`press A; wait 60; hold UP+RIGHT 30; mash A
200; shot`, the dev steps among them). **until** runs on, 60 frames a
batch, until the state says so: a state line's first word, an operator
(`=`, `!=`, `>`, `>=`, `<`, `<=`, `~` contains, `!~` lacks) and a value, several apart
by `|` (`layer>=2`, `screen=battle|doing~battle`), at most `limit` frames
(20000): the autopilot to a layer's exit, a battle to its end.

**The state** names the screen: `screen` is ours over the game first
(`devmenu`, `options-display`, `options-audio`, `options-game`, `controls`,
`statistics-question`, `share-question`, `jukebox`, `library`), then the scene's name off the
run (`title`, `saves`, `launcher`), and in it BN6's (`map`, `town`,
`battle`, `pet`, `folders`, `folder-edit`, `navicust`, `status`,
`mail`, `keyitem`, `subchip`, `comm`, `save`, `shop`, `trader`, `square`,
`game` for its own cut scenes and fades, `other`), from the second screen's
reading of BN6's modes (`src/dev/screen_name.c`). Ask for no picture
(`picture: false`, `--no-picture`) when the screen and the state's other
lines answer the question: a call of words only costs a tenth of one with
a picture. Among the state's lines, `gameframe` is the game's own count of its
main loop's frames (`BN6_FRAME_COUNT`), which stands while the engine's
`frame` goes on where the game stands still (issue #482;
[An old checkpoint](old-checkpoint.md) watches it; a `play` call's
changes leave it out, as they do `frame`), `wiggles` how often the pad
has walked MegaMan back and forth ([A walk recorded](headless-shot.md#a-walk-recorded)), `lit` with depth lighting on what its picture is of (`layer`, `map`, `battle`, `train`, or `none` where BN6's own shows: [Depth lighting](../engine/voxel.md#where-it-runs)) and `litours` how many of those the engine draws have its shadow, a run says what MegaMan holds (`chips`, `programs`, `unlockers`, `rushfood`, `regmemory`), a chat box's question its `choice`, a reward pick and BN6's shop their row, a layer what stands on it (`exitpad`, `locks`, `greentaken`, `on lane`: [Scenarios](scenarios.md), What stands on a layer), a battle says its `turn` (the
Custom screens it has opened) and its `rules`, `plain` or a `liberation`'s
three turns (issue #669), the title its step and its menu's row (`title
menu`, `cursor continue`; [Scenarios](scenarios.md) lists them), the engine's own screens their lines (Options' `line` and `value`, SAVES' `savesview` and `here`, the ROMs read as `roms`: Scenarios, The screens' lines), a dark layer its board (`board move`, `boardphase 2`, `freed 4`, `lastfight oneturn`; `board none` on a layer without one: Scenarios, A dark layer's board), `body` the body the player's next spawn takes (`body own`, or the list-6 number of a liberation's teammate in play: issue #696), and `soulturns +1` stands while
MegaMan's NaviStats hold extra turns for a Soul (BN5's SoulT+1 placed and
run, [The NaviCust](../game/navicust.md), 11). A `play` call says only what changed (`doing battle (was
walking)`); `state: "full"` says it all.

**At home and in the PET** the state has lines of its own, each its
feature's (`pet_describe`, `home_describe` and what they call; they only
read): `held` says what of BN6 holds Lan or MegaMan (`held none`: he
stands free; it was `CYBERWORLD_STATE_POS`'s line), `folder first Cannon A
sum 6eff` the folder the next battle draws from (its first chip and a sum
over all thirty), `foldercard own` whose picture that chip's card draws (its
`own`, BN6's `blank`, or another chip's by name: Gregar's Falzar Gigas drew
theirs, issue #731), `cardpower 80` and `cardchip 516` the power Folder Edit's card last drew and
its chip, as BN6 drew it (issue 835), `subchips minienrg 1 fullenrg 0 sneakrun 0 untrap 0`,
`mail 3 unread 2`, and `request quick taken got 1 of 3 held 0 settled 0`
the run's request ([Jobs](../world/home/jobs.md); on a layer too while
one is held). The PET's screens of ours say theirs while they are up:
`jukebox section 1 of 5 row 2 of 8 playing bn6:03 mode repeat` with
`juketime 4` (the seconds that song has sounded there, 0 while it is held), `library
page bn6 mega row 1 of 12 held 12 of 39 entry 60 of 249`. At home: `at
01:04` (BN6's map, its group and number: the Academy's rooms share a
place's name), `portals on 2 back 2` (Lan's HP's lit ways on and back),
`megaman in|out` (BN6's flag for MegaMan in the PET, which a jack-in asks: issue #682),
`ahead layer 7`, `clock 1` (the Net's, once it has a notch), `order
open|made` (AsterLand's of the visit), `orderable N` and `orderflag none|some`
(the copies the Order Service's list can order, and the engine's flag its
clerk asks, [the home shop](../world/home/home-shop.md)), `courier waiting|heard|gone`,
`hour morning|afternoon|evening|night`, and in Lan's HP `lab none|keeper`,
`lab builder page foes foes 1 last won` (`leaving` after it while it asks
"Leave the Lab?"), `labcopy navi 1 versions 02 wins 0` on a Navi row
(its number, the available versions in hex with V1 in bit 0, and the
wins shown), `lab fighting`, `lab editing`
([The Battle Lab](../game/battle-lab.md)); with `CYBERWORLD_STATE_POS`
each lit portal's spot there, `portal 1 on at 68 -72`. In the town
`CYBERWORLD_STATE_POS` works out the arrow's way for each state, a
quarter of a second: a scenario there reads `held` and `place` without
it.

**Pictures** are the game's 240x160 cut from the canvas, at 2x for one
frame and 1x on a sheet (`scale` 1-4; `full` the whole 256x192 canvas, the
touch controls' place). A picture costs about one token for each 750 of
its pixels: 205 at 2x, 51 at 1x, against 590 for `play.py`'s 768x576.
`second` in the input adds the second screen's.

**Comparing** with `ref` builds that commit once in a worktree of its own
under `.build/cw/ref/` (about 10 seconds; `tools/cw.py prune` removes them),
runs the same game on both builds side by side, and answers with each
frame's pixels that differ and where, old beside new with a red frame round
the difference on the new side.

**Builds** come first by themselves: a `shot` or a `play` start rebuilds
the host binary where a source is newer than it (a stale build checked
twice for a fix that was there), and says so in a line. The game runs from
`build/host/cyberworld` on this machine, not in a container (half a second
saved a run): the build image's SDL2 is the system's here; elsewhere,
`CYBERWORLD_CW_BIN` names another build, the Linux one with its own SDL2.

Nothing in the server keeps state: the games are `play.py`'s folders in
`.build/play/NAME` (its `replay` and the playtest's scripts read them, and a
`play` call's history is `play.py`'s), a shot's game a folder under
`.build/cw/g/` removed after it, and the pictures are kept in
`.build/cw/pictures/` and the games' `shots/`. It reads the ROMs from
`~/.cache/mmbn-ref/roms` (`CYBERWORLD_ROM_DIR`), writes only under `.build/`,
and opens no connection: the server can be restarted, or two run, at any
time.

For a family of screens the [UI Atlas](ui-atlas.md) runs named examples through these same tools and compares the samples side by side.

## Repeating a check

Use the worktree's `tools/verify.py` to keep the inputs of a check across
edits. Run `tools/guide.py` for the keys of the [task instructions](../project/agent-guide.md).
Use the same route, seed and input as you change the code.

```sh
tools/verify.py scenarios routes + probe 'CYBERWORLD_AUTOPILOT=1 layer --seed 3' --until 'layer>=2'
tools/verify.py -                  # run that whole batch again
tools/verify.py --show             # inspect the arguments
tools/verify.py shot options/audio --ref HEAD
tools/verify.py probe layer --state hp,layer --expect layer=1
```

A standalone `+` separates checks. The first failing process ends the batch
with its exit status. `-` reuses arguments from `.build/verify/args.json`
and runs the checks again with current sources, environment and git refs.
Use an explicit seed, commit and fuzz seed where those must stay fixed.
The runner accepts only the project checks in its help. Use one batch at
a time per worktree. On Windows prefix the scripts with `python3`.

Read the summary first. The runner groups skipped scenarios by missing ROM
and keeps the first and last diagnostics. Check `.build/verify/last.log`
for omitted details and `previous.log` for the preceding run. A skipped
case has no pass result. Inspect the pictures for visual changes and the
reports for checks that need judgment. Use [scenarios](scenarios.md) for
lasting regression tests.

`shot` and `probe` both call `cw.py shot --strict`. A timeout or a route
missing its screen fails the check. The route's screen is checked only
when no subsequent input or wait was requested. Use `--expect COND` for
the final state after input. In a comparison this tests the current build.
`probe` adds `--no-picture`. With a ref it still counts changed pixels.
Without one it avoids automatic frame captures.

Direct `cw.py shot` and `play` also accept `--strict`, `--expect` and
`--state hp,layer` (MCP `strict`, `expect`, `state`). A failed expectation
returns an error and the actual line even with `--state none`. Field
selection only changes the reply. The game, subsequent deltas and
predicates use the full state. Direct exploratory calls retain their
usual defaults. A pinned playtest uses its own binary even if the host
build is stale.

## What it saves

On 17 December 2026 three paired runs of the first batch above and its
original commands at `50257fabc` used the same Linux host binary. Each
passed 24 routes, skipped four needing BN5 and reached layer 2 with
identical state. Median wall time was 7.53 seconds before and 7.47 after.
To reproduce the original run, use the following command.

```sh
python3 build.py scenarios routes && python3 tools/cw.py shot 'CYBERWORLD_AUTOPILOT=1 layer --seed 3' --until 'layer>=2' --no-picture
```

With `o200k_base`, the original shell input took 40 tokens, the first
batch 31 and its repeat 5. The text returned fell from 1,199 tokens to 74.
These counts cover the command and its text, excluding tool envelopes,
reasoning and images. They measure this example only.

`tools/cw_bench.py` runs five tasks both ways, each step as an agent's
call, and counts what comes back (2026-10-23; a token a picture's 750
pixels, a text's 4 bytes, a shell's answer cut at 30000 characters as
Claude Code cuts it):

| Task | Before: calls | seconds | text | pictures | tokens | After: calls | seconds | text | pictures | tokens |
| --- | ---: | ---: | ---: | --- | ---: | ---: | ---: | ---: | --- | ---: |
| Options' Audio from the title | 3 | 1.2 | 260 B | 768x576 | 654 | 1 | 0.2 | 114 B | 480x320 | 232 |
| The Jukebox in a new run, a song played | 14 | 5.8 | 4.5 KB | 6 x 768x576 | 4670 | 2 | 1.0 | 239 B | 480x320 | 263 |
| The autopilot walks a layer to its exit | 3 | 3.8 | 5.4 KB | 768x576 | 1941 | 1 | 1.7 | 235 B | 480x320 | 262 |
| A screen before and after (`d89dc612~1`) | 6 | 12.8 | 324 KB | 1032x384 | 10763 | 1 | 9.8 (1.0 built) | 196 B | 964x320 | 460 |
| A one-line change built and seen | 4 | 1.9 | 15 KB | 768x576 | 4437 | 1 | 0.9 | 149 B | 480x320 | 241 |
| **All five** | **30** | **25.5** | **349 KB** | **10** | **22465** | **6** | **13.6 (4.8)** | **0.9 KB** | **5** | **1458** |

Before is the way of the tools before these: `build.py shot` and a PIL
script to read its BMP, `play.py` and a Read of each picture (with the
Linux build it needs already made), `git worktree add` and a build for the
old commit, PIL to put two frames side by side. Both ways are an agent
that knows its way; a live one spends more finding it, more so without the
routes. The autopilot's before guessed its frames (2400), the run's log
saying nothing of the layer's end; its after stops at it (1790). Most of
the text before was builds' command lines: one compiled file and the link
are 15 KB, an old commit's whole build 313 KB. `python3 tools/cw_bench.py
[TASK ...]` runs it again (the ROM, Docker; `CW_BENCH_REF` the commit to
compare with).
