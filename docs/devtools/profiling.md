---
type: Tool
title: "Profiling: where a start's instructions go"
description: "How the time to the first layer is profiled (Valgrind's callgrind on the host build, in the build image, counting each function's instructions), what the profiles of November and December 2026 found, the last of them on a PSP, what was made faster, and the hot spots left."
tags: [devtools, performance, layers]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T22:15:00Z }
---

# Profiling: where a start's instructions go

A run's first layer took about 20 seconds to make on the New 3DS
("Building the net...", `3ds/README.md`), and CONTINUE as long. The slow
systems' time follows the instructions run more than anything this
machine's clock says, so the start is profiled by counting them:
Valgrind's callgrind, each function's own count and what it calls.

`perf` needs `kernel.perf_event_paranoid` at 1 or below, which the
machine's owner sets; callgrind needs nothing, in a container.

## Running it

The host build runs in an image made from the build image with Valgrind
added (kept out of git, in `.build/`):

```sh
python3 build.py host
mkdir -p .build/prof/img
printf 'FROM cyberworld-build\nRUN apt-get update -qq && apt-get install -y -qq valgrind\n' > .build/prof/img/Dockerfile
docker build -q -t cw-layer-prof .build/prof/img
# a start that makes the boot state first, then the one measured
build/host/cyberworld --headless --rom-dir ROMS --data-dir .build/prof/d --scene emu --frames 2
docker run --rm --name cw-layer-prof --user $(id -u):$(id -g) -v "$PWD":/src -v ROMS:/rom:ro -w /src cw-layer-prof \
  valgrind --tool=callgrind --callgrind-out-file=/src/.build/prof/cg.out \
  build/host/cyberworld --headless --rom-dir /rom --data-dir /src/.build/prof/d --scene emu --frames 2
docker run --rm -v "$PWD":/src -w /src cw-layer-prof callgrind_annotate --inclusive=yes .build/prof/cg.out | head -60
```

`--frames 2` ends the run once the first layer stands: the scene's
`enter` makes it before the first frame. `ROMS` is a folder with BN6
alone, or with BN5 and BN4 beside it (their installs and hashes count).

A change that is to leave every layer as it was is checked by the
[atlas](atlas.md): every area's layers drawn by the old binary and the
new, `--atlas OUT:all:1` (its last number the seeds a layout), the pictures compared byte for byte and the
reports with their `built in N ms` taken out.

## The lab

One start measures one layer of one area, with the boot, the ROMs' hashes
and the installs around it. The lab measures every area's layers, without
the game, and checks that a change leaves them as they were:

```sh
python3 tools/layer_bench.py                        # origin/dev against this tree, every area, a seed a layout
python3 tools/layer_bench.py --base HEAD~1 --biomes 8 --seeds 3 --callgrind
python3 tools/layer_bench.py --biomes a5            # another game's area 5 (NET_AREAS + 5: BN5's Undernet)
```

`tools/layer_bench.py` builds the base commit once (a worktree in
`.build/layer-bench/src`) and this tree, has each draw every area's layers
([the atlas](atlas.md)), and fails where any picture, any text file, any
report line but its times or the coordinate data's hash differs. Then it
sums each part of making a layer over the layers, the base's against the
change's: learning an area's maps, the floor made drawable (`legal_fix`),
the tiles picked (`tilemap_pick`), the coordinate data (`coords_write`).
Milliseconds come from the atlas's report (this machine's, and noisy);
`--callgrind` counts instructions as well, exact, in the build image with
Valgrind (`cw-layer-prof`, made the first time), on fewer seeds since it
runs some fifty times slower. The atlas makes each layer twice, as the
game does and again measuring its tiles, so its counts hold both.

On a player's system the same parts are in `log.txt`, a line a layer:
`net: layer made in 47 ms: maps learned 13, floor 14, tiles 18,
coordinates 2` (`src/director/director_layer.c`; the maps learned only
where their area's were not kept).

Over every area (a seed a layout, 139 layers; 14 November 2026, this machine)
the picture is not the one a start in one area gave: the tiles' pick took
13.2 of the 14.5 seconds of making the layers, learning the areas' maps
11.0 more (once an area), the floor made drawable 1.1 and the coordinate
data 0.2. The tiles' pick and the learning are where the time is.

The lab's first find there: another game's areas pick far slower than
BN6's (BN5's Undernet 483 ms a layer here, a BN6 Comp 18), and in them
the pick spends its time laying the maps' whole panels
(`src/map/panels_lay.c`), above all finding a book's panel by its place
(`panel_at`): 45 million searches of a book sorted by place, 9.6 billion
instructions of BN5's Undernet's 45.9. Each book now keeps a grid of its
panels by place (`src/map/panels.c`; 3 KB for the largest book, the 3DS's
modelled heap the same to 0.01 MB, `tools/heap3ds.py`), which the search
reads: over every area the pick 13.3 to 7.8 seconds and making the layers
14.5 to 9.1, BN5's Undernet 35.7 to 27.0 billion instructions; every layer
the same.

Then the pieces' search (`lay_pieces`): for each of the floor's panels, for
each of its slots still open and round after round, it tried every panel
of every book for the slots it suits (`slots_like`), which hangs on the
panel's shape alone. Each shape's suiting panels are now listed once a
map's laying, in the books' order (`likes_of`), and the search tries those:
over every area the pick 7.8 to 7.2 seconds (13.0 before the grid), BN5's
Undernet 27.0 to 24.4 billion instructions; every layer the same, the
3DS's modelled heap the same.

Learning the areas' maps, after the pick the larger part over every area
(11.1 seconds): in BN4's area 34 it took 3.1 seconds, 67.6 of its 74.4
billion instructions in following its floors' own art (`tl_own_art`), and
63.0 of those in `tl_skipped`, whether a panel's tiles are left out,
which counts the panel's pixels and was asked 2.6 million times. It is now
asked once a panel and kept with the map's view (`Src.skipped`, asked
again once the map's pads are found): over every area the learning 11.1
to 4.5 seconds, area 34's 3.1 to 0.25; every layer the same, the 3DS's
modelled heap 0.02 MB more while a map is learned.

Whether a whole panel tried meets the tiles beside it (`panel_meets`)
asked every tile of the map for every panel tried, when only a pair with
one of the panel's own tiles can fail: each of the floor's panels' tiles
are now listed once a laying (`tiles_index`), and its own tiles and those
left of and over them asked. BN5's Nebula Area's pick 17.0 to 14.7
billion instructions; every layer the same, the 3DS's modelled heap the
same.

## What the profile of 14 November 2026 found

Instructions to the first layer, the second start (its boot state made),
`game_main`'s count:

| | BN6 alone | BN6, BN5 and BN4 |
| --- | ---: | ---: |
| Before | 2.54 billion | 4.09 billion |
| The floor's fix and the SHA-1 | 1.80 billion (-29%) | 3.15 billion (-23%) |
| And the installs | 1.78 billion (-30%) | 2.58 billion (-37%) |
| And the tiles' looks | 1.67 billion (-35%) | 2.46 billion (-40%) |
| And the walls | 1.50 billion (-41%) | 2.29 billion (-44%) |

Where it went before, by what each part runs:

- **Making the floor drawable** (`legal_fix`, `src/map/legal.c`): 0.96
  billion, the most of any part. For every panel not drawn exactly it
  tried each cell and each 2 x 2 block near it, and for each asked the
  look of every panel around it again on a grid that had not changed,
  and counted the whole grid's pieces of floor and void twice, a flood
  fill each time. Now each panel's look is asked once between two edits
  (the clean callback reads the cells alone, `legal.h`), the grid's
  pieces are counted once an edit, and the flood fill runs in a copy
  ringed with walls, without bounds: 0.30 billion, and every area's
  layers the same byte for byte (139 layers, 1,077 pictures, a seed a layout).
- **Each ROM's SHA-1** at the start (`src/core/rom.c`): 0.33 billion a
  ROM, its 8 MB hashed. The rounds unrolled with the words'
  roles turned by name: 0.24 billion, the same hashes (`test_sha1`, and
  each ROM still recognised).
- **The installs** with BN5 and BN4 (`xinstall_core`): 0.76 billion, 0.28
  after. The cartridge's bytes are read and written in place rather than
  a byte at a time through mGBA's bus (`src/emu/emu.c`, `cart_read` and
  `cart_write`: what GBALoad8 reads and GBAPatch8 leaves, the copy made and
  the size grown by the write's last byte, written mGBA's way); the claims'
  check (`src/emu/claims.c`) is one pass, the installers' names compared
  only where two ranges meet (four million comparisons before); and the
  code walk's "is this halfword code" is answered from marks made once a
  block (`xvirus_is_code_in`, `src/emu/xvirus_recipe.c`) rather than by
  scanning the family's blocks and data for each. Checked by the ROM copy
  after the installs, its 32 MB dumped by the old build and the new and
  compared, the same byte for byte with BN6 alone and with all three, and
  an autopilot run's log the same line for line.
- **A tile's look** (`tl_expect_look`, `src/map/tiles.c`), which both the
  tiles' pick and the learning of an area's maps ask for every tile: 0.27
  billion of its own, 0.11 after. Each of its 14 columns asked every row
  of the reach above the tile (up to 40 pixels) for floor; now only where
  the tile's top row has none, upwards and no further than the first. And
  a pixel's floor beside and below it is read from those columns'
  distances rather than asked again. The atlas's 1,077 pictures the same
  byte for byte.
- **The coordinate data's walls** (`walls`, `src/map/coords.c`), written
  for a layer's floor and again with its pads: 0.11 billion each time, 0.02
  after. It asked each cell of a 252 x 252 square for floor up to fourteen
  times through `netmap_floor_cell`; now each cell is asked once into a
  map (floor, the ground's floor raised over it, a stair). The ROM copy
  after the first layer, its 32 MB dumped by the old build and the new,
  the same byte for byte over 30 starts (six areas, BN5's among them, and
  seeds 1-12 at depths 3 and 5).

## What the profile of December 2026 found

The same warm-start profile with BN6, BN5 and BN4 (`--headless --rom-dir /rom --scene emu --frames 2`, its boot state made) went from **2.43 billion** instructions to **1.26 billion** (-47.9%):

- **Cached ROM hashes** (`src/core/rom.c`): `<data_dir>/rom_hashes.txt` caches verified SHA-1 hashes keyed by path, size, `mtime`, and a 4 KB FNV-1a spot hash sampled across 16 offsets. Repeat launches drop 0.72 billion instructions of `sha1_block` across three ROMs to zero (cold launches still run full SHA-1).
- **The installs** (`xinstall_core`): `src/emu/claims.c` keeps ranges sorted by start with a monotone prefix `max_end` for $O(\log N)$ lookup (`103M -> <1M`); `src/emu/emu.c` extends `emu_memory()` to cartridge ROM so `xvirus_tx.c`, `xnavi_sprites.c`, and `xvirus.c` check free-space `0xFF` runs and shared sprites in place (`67M -> <2M`); `xvirus_crc32` uses a 256-entry table (`35M -> <2M`); `xchips.c:same` guards `strncmp` with a first-character check (`25M -> <2M`).
- **Layer generation** (verified byte-for-byte identical across all 149 layers and 1,278 files via `tools/layer_bench.py`, `fix` -58%, total -19%):
  - `src/map/legal.c`: `edited_near()` invalidates only the local `DIRTY_R = 6` window in `F->memo` instead of wiping the whole grid, `best_block()` runs a non-mutating `block_ok()` before `unclean_near_block()`, and `topology()` splits 4-way/8-way flood fills (`76M -> 30M`).
  - `src/map/netmap.c`: `has_cell()` replaces `nm_kind() != K_VOID` inside `walkway()`, `edge()`, and `has_middle()`, `walkway()` uses a direct interior pointer fast path, and `legal_clean()` queries a material-only `floor_mat()` path (`nm_kind` `93M -> 23M`).
  - `src/map/tiles.c` & `src/map/tiles_pick.c`: inlined `tl_misses()` and `ask()`, direct pointer walks in `look_up()`, 14-bit row bitmasks in `tl_expect_for()`, and per-class `picture_diff()` checked before `unplain_kept()`/`tiles_trouble()` (`tl_expect_look` + `px_panel` + `ask` `202M -> 147M`; `tiles_trouble` `21M -> 15M`).

## What the PSP's profile found, 23 December 2026

A layer of a later area took a PSP 53 to 75 seconds, so its making was profiled
there ([the PSP's build played in PPSSPP](psp-play.md), `--profile`). A
PSP's 333 MHz make a cost plain that a computer hides: a division of
doubles is a call of some hundred instructions, and a table filled with
zeros for each tile is a tenth of a second.

It takes [8 to 12 seconds since](../engine/emulation/small-handhelds.md#the-psps-time).
On a computer the lab above has the same round over 235 layers, a seed a
layout, in milliseconds:

| | Before | Since |
| --- | --- | --- |
| Making the layers | 20,455 | 7,837 |
| ... the tiles picked, summed over the threads | 21,813 | 6,717 |
| ... the floor made drawable | 2,087 | 1,418 |
| ... the coordinate data | 691 | 340 |
| Learning the areas' maps beside it | 13,054 | 4,174 |

Every one of the 235 layers stayed the same byte for byte, towns and a
Glitch layer's looks as well. What was done, by where the time was:

- **A tile's pixel test** (`tiles_look.c`). A tile looks at some ten panels,
  and the tiles of a map lie among theirs in sixteen ways. Each panel is
  asked for once, no longer by each of a thousand pixels, and the answer is
  kept by what those panels are: ten thousand tiles have a few hundred
  tests. They are kept from map to map while one layer is made
  (`netmap_make_begin`), as a Glitch layer's looks and a floor's pieces ask
  the same again.
- **The best pair for a tile** (`tiles_best.c`). All but how a pair meets the
  tiles beside it is the same for every tile among the same panels. So the
  nearest pairs that fit are ranked once for those panels, and a pick asks
  only these few how they meet its neighbours. They are found nearest
  neighbourhood first, a floor weighed once for all the classes that share
  it, and nothing farther than the best so far is looked at.
- **A map's own floor art** (`tiles_art.c`), followed over the map past
  whatever is blank, and the source maps read a word at a time: a row of a
  tile is one.
- **A floor in pieces** (`tilemap.c`). The Aquarium's pads or Green's
  platforms are picked each as if the others were not there. Each was
  picked on the whole map, and is now on the stretch it lies in.
- **The maps' whole panels** (`panels_seek.c`). A panel that cannot beat the
  best so far is left at once, the ones alike in what suits them are asked
  once, and what lies round the place is asked once for all of them.
- **Walls, tops and rims** (`coords.c`, `voids.c`, `decor.c`, `sides.c`), a
  row at a time and only where there can be one.
- **An act's battles** (`src/core/groups.c`, `group_arc.c`). Choosing its
  families fitted every pair of the pool to learn which can pair at all,
  and added pressure and cost up in doubles. Now a family found in one pair
  is asked after no more, and the sums are whole numbers, the doubles kept
  for the few that lie on a rounding's edge. Every arc and every rebuilt
  Net the [pacing report](pacing-report.md) asks for is the same.

Two costs stay out of the counts here, as they are a start's: the ROMs'
hashes, whose loop is written out now ([the DS cartridge](../rom/bn5-ds.md#preparing-the-bn5-input)
is hashed whole once), and the claims, which a PSP no longer keeps.

## What is left

On a computer's warm start with BN6, BN5 and BN4 it was **1.26 billion** instructions before the PSP's round (0.13 billion of it in mGBA's own ROM `crc32`), not counted again since. Over a layer:

- **Learning the area's original maps** (`nm_learn`), on a PSP half to two thirds of the wait for an area's first layer: 2.8 seconds of 5.8 on a run's first, up to 7.5 of 11.7 later. It is done again when a run comes back to an area. What was learned could be kept on the memory stick, which nothing does yet.
- **Picking the tiles**, half of it asking how the ranked pairs meet their neighbours.
- **mGBA's CRC32 of the ROM copy** as the core loads it (0.13 billion for its 16 MB), in mGBA's own code. The PSP has no mGBA.

The game's frames themselves are measured by the [frame log](frame-log.md),
not here.
