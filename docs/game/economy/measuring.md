---
type: Design
title: "Measuring it"
description: "How `build.py economy` and `src/dev/economy_report.c` measure a run's handouts without running the game: layers and Mystery Data simulated by the engine's code, battle rewards from BN6's ROM rows, the assumptions, definitions and autopilot check."
tags: [game, economy]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-06T12:00:00Z }
---

# Measuring it

```sh
python3 build.py economy [RUNS]     # .build/economy.txt, 300 runs by default
```

`src/dev/economy_report.c` (`--economy PATH[:RUNS]`, [Dev tools](../../devtools/overview.md))
plays the endless net's first cycle (and the short net's ten layers) of
many runs' seeds without running the game. Two kinds of number, said
apart:

- **The engine's, simulated with its own code.** Every layer as
  `layer_generate` makes it, so the Mystery Data, dealers, Servers,
  traders and gates are the game's own; each Mystery Data's content by
  `loot_mystery_roll` (moved out of `layer_objs.c` for this, the same
  rolls in the same order); each Net Dealer's stock by
  `shop_dealer_stock` (a dealer with nothing to sell is counted at the
  report's end and among the numbers outside their band: none may be,
  issue #929), the NaviCust vendor's by `shop_program_stock`; the
  requests' pay by `jobs_offers`; a guardian's Guardian Data (his Navi
  chip, five HPMemory, and the BugFrags his draft pays skipped). The
  BugFrag table sets an act's BugFrags (Mystery Data, requests, BN6's
  battle rewards, the skip, battles won at one bug level) beside the
  vendor's prices ([The NaviCust](../navicust.md), 3 and 4).
- **The game's, read from the ROM.** Each random battle the engine rolls
  (`loot_random_battle`, the opening battles' rules as the director's)
  pays as BN6 picks a reward: one enemy at random, its reward row
  (`BN6_DROP_ROWS`, 20 entries), the busting level's row of BN6's busting
  table (16 pairs' offsets), a coin, the row's second half at low HP; the
  second entry of a pair leaned to the folder's codes as `encounter.c`'s
  hook leans it; a guardian's Navi chip entries his act's zenny
  (`loot_guardian_zenny`). [BN6's battles](../../rom/battle.md), Battle rewards.

Assumptions, each a number in the code and said in the report's header:

| Assumption | Value | From |
| --- | --- | --- |
| Random battles a layer | 1 to 3, even | the playtest sessions' run logs (`.build/play/*/data/runlog.txt`, 94 sessions): 1.7 to 2.4 battles a layer, layers 1-12 |
| Busting levels | S 20%, 10, 9, 8 and 7 15% each, 6 10%, 5 and 4 5% each | assumed: a fair player; the autopilot's are lower (below) |
| Won at low HP (3/8 or less) | 10% | assumed |
| A battle's own Mystery Data still there at its end | 50% | assumed |
| Every Mystery Data opened, every battle won | | the most a run can take |
| The folder | BN6's starting one, codes S, A and B (`loot_folder_codes`) | the standard setup |
| The areas | BN6's alone, threat 0, no helpers | where BN5's or BN4's dress an area, half the chips are that game's of the same tiers: the table below |

**[Red Data](../../world/level-design/red-data.md).** The report risks
every red crystal. As on the layer, prefer a green chip, falling back
to the first plain green. Count one find in its place and pay either
its chip or a won battle's drops. Draw the extra battle after the usual
fights to keep the comparison on the same random encounters. The table
also shows how many chips using Untrap on every offer would secure,
before the cost of buying them.

On 21 December 2026, 300 runs of the first cycle averaged 3.7 red
crystals, about 1.7 with Megas. With all three games, act 3 averaged
5,685 zenny when the first loose green turned red. Preferring a chip
raised that to 5,770, above the 5,712 floor. On seed 25, layer 2, the
first green keeps its 75 zenny and the chip on another panel turns red
(`red-data/keep-zenny`).

**The older Net's half** (since 12 November 2026, [BN4's chips in a
run](../../multirom/bn4-chips.md), unit 7). The report's last table lists
each catalogue's chips by tier (BN6's areas, BN5's ground, BN4's ground,
the deep's whole; the registry's own among them) for the ROMs read, then
measures the plan in play twice more: a run as its seed dresses it
(`run_dress`, each layer's half as `loot_layer_nets` sets it) and a run
made wholly on each ground, which no seed makes. The seed's run is held
to the bands and counted in the report's total; the wholly-one-ground
runs are shown for their direction, their ! marks not counted. With BN6
alone the table holds BN6's areas and nothing else to measure.

Definitions:

- **Good chip:** tier 2 or more of `chip_pool.h` (BN6's rarity of 3 stars
  or more for a standard chip, every Mega and Giga chip). **Strong:** a
  straight hit of 100 or more.
- **Codes held:** the most chips gained in one letter, with the \*s,
  median run, at an act's end: how big a hand of one code the finds alone
  make (BN6's Custom screen takes up to five chips of one code; \* joins
  any). **Fit:** a chip found in one of the folder's three codes or \*.
- **Kinds:** how widely the layers' Mystery Data's chips spread, over
  every run of an act: e to the power of their entropy, the number of
  chips found equally often that would spread as far. It falls when a
  lean picks the chip and rises when only the code leans.
- **Wanted:** what the act's middle-layer dealer asks for his first chip
  (the act's answer, two copies) and his HPMemory, summed act by act: the
  purchases a run plans around ([The structure](../progression/structure.md#growth), Growth).

**Checked against the game.** The run log keeps each won battle's busting
level and reward since this issue ([Run log](../../devtools/run-log.md)). Twelve
autopilot runs (seeds 1-12, fresh data folders, 40,000 frames; with `--dev
god` 90,000; with `--dev god,onehit` 20,000) won 110 random battles:

| | Autopilot (game) | Report at the same levels |
| --- | --- | --- |
| Busting levels | 1-10, median 7; 11 (S) with one-hit kills | the skill table: level 6 15% chips 143 zenny, level 8 62% chips 85 zenny |
| Act 1 battles paying a chip | 38-42% | 15-62% between levels 6 and 8 |
| Zenny a battle, act 1 | 89-131 | 85-143 |
| Guardian's reward, act 1 | 600 (his Navi chip's entry), 1000 or 2000 (his row's zenny) | the same words, 1,264 on average at the report's mix |

The autopilot opens no Mystery Data and buys nothing, so it checks the
battles' half; the Mystery Data are `layer_generate`'s and
`loot_mystery_roll`'s own, as the layers in play are (`LAYER_MAKE_HASH`
unchanged then). The opening plan's levers ran in play before it was
switched on: twelve one-hit autopilot runs under it reached acts 4 and
5, and their guardians' chip-entry zenny was the zenny curve's share of
the flat 600 to 1,800 to the zenny, act by act (300, 588, 921, 1,288,
1,683), BN6's own rows' zenny (1,000, 2,000, 3,000, 6,000) as before.
