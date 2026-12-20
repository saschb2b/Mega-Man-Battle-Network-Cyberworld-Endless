---
type: Feature
title: "BN4's homepage floors"
description: "How the eight BN4 homepages join paths, fit their gardens and rings to a generated room and move their backdrops."
tags: [world, level-design, tiles, bn4]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T16:45:14Z }
sources:
  - id: red-sun-pages
    resource: "Battle Network 4 Red Sun (USA), group 0x88, maps 0 through 7"
    title: "Original homepages beside generated layers in the tile test"
  - id: gregar-scroll
    resource: "Battle Network 6 Cybeast Gregar (USA), map scroll tables and headless frames"
    title: "Matching the two single-axis motions by instructions and in motion"
---

# BN4's homepage floors

The [act's look](identity.md#bn4-maps-in-an-act) fixes the palette, the
garden and the backdrop. All eight originals use [one tile sheet](../../rom/bn4.md).
On that sheet the lip of a path, the side of a teddy bear and a piece
of a warp can all sit at the same place in a panel. Picking a close
panel at a time left bits of all three in the road.

## How the drawing fits

`src/map/bn4_home.c` reads the finished floor. A corner sees the four
panels that meet there. Their occupancy selects a diamond of four,
eight and four tile entries from the player's maps. Together the
diamonds cover the lip, top and front face through a bend or a
crossing. The two road colours interlock on straight runs of at least
three panels, one or two panels wide. A wider join takes the middle of
Arrow's long row of teeth. A short bend keeps the rim continuous.

A room can hold a garden wherever a rectangle fits inside the floor
with a panel of floor left on all sides. Repeat the middle of the
largest such bed between its own ends. The round landing uses the
closed half of Pink's plain circle twice, in the chosen page's colours.
Its centre stays clear of the red and green warp marks. The game places
the actual layer objects as usual.

| Look | What to look for |
| --- | --- |
| x23 Aqua | Scalloped pools of pale crests and blue rings at the two ends of the route. |
| x24 Pink | Rows of bears in a recessed bed, pink rings on the terminals and small pads. |
| x25 Lime | A single file of shogi pieces through the middle of a yellow platform. |
| x26 Amber | A triangular duck pond, diamond highlights on the steps and a ring at the exit. A narrow room keeps its highlights. |
| x30 Gold | Mint landings, gold connectors and the hanging sign on a long down-left run with room below it. |
| x31 Arrow | Two ranks of soldiers linked across the back where they fit, one block in a small bed. The original makes its arrowheads with the outline of the floor. Generated rooms keep their own shapes. |
| x32 Grid | A rectangular bank of monitors with a separate top row, clear paths beside it. |
| x33 Ring | Cyan floor, violet spokes and whole purple circles on pads, terminals and the signature room. |

## Checked on 20 December 2026

Compare `--atlas DIR:a23:2` and the seven corresponding numbers
against `dc1357fc1`. Each [tile test](../../devtools/tile-test.md)
drew eight layers. Each original is the `src` picture for its group
and map number (for Ring use `88_7`). The 64 coordinate hashes and
the cell grids, ignoring case for the atlas's off-floor flags, matched.
Three Aqua tiles where two corners meet needed the
[hole repair](floor-holes.md). None of the 64 layers had an open hole.

| Look | Panels | Pixel breaks before | Pixel breaks after |
| --- | ---: | ---: | ---: |
| Aqua | 1,675 | 3,299 | 1,434 |
| Pink | 1,636 | 1,591 | 1,227 |
| Lime | 1,622 | 2,599 | 820 |
| Amber | 1,762 | 1,903 | 1,006 |
| Gold | 1,498 | 1,295 | 1,208 |
| Arrow | 1,661 | 1,815 | 188 |
| Grid | 1,739 | 4,558 | 675 |
| Ring | 1,683 | 4,619 | 1,472 |

The picture test counts breaks across at least half a tile edge.
Across 13,276 panels the count fell from 21,679 to 8,030.
Smaller nicks rose from 3,373 to 4,363, with Aqua contributing 1,874.
Unseen neighbours rose from 4,508 to 8,001. Those count against the
page's learned maps, even for joins taken whole from a sibling on the
same sheet. There are no individual fallback picks in the new pass.
The ordinary picker remains available if a source map cannot be read.

For motion use `--scene emu --seed 811 --net-biome x23 --dev quiet`
and compare frames 460 and 476 outside the floor and chat box.
Aqua moves eight pixels right. Lime moves four down. Pink, Amber,
Gold and Ring move eight right and four down. Arrow and Grid animate
in place. The [scroll table](../../rom/bn4.md) gives the routines that
make those differences.
