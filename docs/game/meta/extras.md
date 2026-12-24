---
type: Feature
title: "The extras"
description: "The extras: what a run adds to BN6 that a player may leave out (Liberation Missions, the tournament, the Glitch layer, the Virus Battler, the DarkChips' flames, the older nets, the seasons, the areas' own games), each on or off on the JACK-IN SETUP's EXTRAS page, all on by default, kept for the run and named on its summary; the owner's calls of 5 November 2026."
tags: [game, meta, setup]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T03:05:00Z }
sources:
  - id: owner
    resource: "The owner's brief and calls, given in the project's sessions on 5 November 2026"
    title: "A way to opt out of version-specific additions"
    author: human:saschb2b
  - id: code
    resource: "src/core/run.h (EXTRA_*, run_extra), src/core/extras.c, src/core/extras_text.c, src/scenes/title_setup.c, src/core/run_tourney.c"
    title: "The extras as built"
---

# The extras

The owner's brief (5 November 2026): not every player wants the
additions the run makes to BN6 from other versions and of its own, so a
player may switch them off for a run. The JACK-IN SETUP holds them on a
page of their own, EXTRAS, beside the run's choices and the
[helpers](decisions.md).

## The eight, and where each is honoured

| Extra | What it brings | Off: where it is held back |
| --- | --- | --- |
| Liberation | BN5's Liberation Missions on a dark layer past some forks ([Liberation Missions](../liberation/overview.md)) | `lib_dark_offered` and `lib_dark_taken` (`src/director/liberation_way.c`): no act's fork offers a dark layer (the Undernet's stands in its row, [the ways on](../ways-on.md)); no special route can be found |
| Tournament | A tournament's Mr.Prog on an act's first layer, rarely: three Navis in a row for its champion's prize, a loss leaving 1 HP ([the tournament](../tournament.md)) | `run_tourney_at` (`src/core/run_tourney.c`), which the generator asks (`layer_tourney`, `src/net/net_pieces.c`): no Mr.Prog on any layer with the switch off, `--dev tourney`'s included |
| Glitch | The rare glitching pad to a [Glitch layer](../glitch-layer.md) | `run_glitch_at` (`src/core/run_glitch.c`): the act's fork at that layer's exit pad offers its dark layer or the Undernet's instead ([the ways on](../ways-on.md)) |
| Virus Battler | BN6's [Virus Battler](../../world/level-design/virus-battler.md) at a side path's end | `fill_layer` (`src/net/net_gen.c`): placed as ever, then taken away, so every other object stands where it would (`test_extras`) |
| DarkChips | The flame of darkness offering a DarkChip on each act's middle layer ([DarkChips](darkchips.md), [BN6's own](bn6-darkchips.md)) | `dark_flame_setup` (`src/director/director_dark.c`): no flame, BN5's or BN6's |
| Older nets | Other games' areas, Navis and viruses in BN6's net ([other games' ROMs](../../multirom/overview.md)) | `run_dress`, `run_xguardian_at`, `run_darkloid` (`src/core/run.c`), `group_nets` (`src/core/group_pool.c`: the acts' arcs draw on BN6's families alone), `loot_layer_nets` (`src/core/loot.c`): BN6's own areas, guardians, Darkloids, battles and finds; no Soul, as no Navi of BN5's is met |
| Seasonal | The time of year: a run begun in December dressed for it ([seasons](../seasons/overview.md)) | `run_take_season` (`src/core/run.c`): the run takes no season, so `run_season` is none wherever a season is asked for (the town's snow, the icy fields, BlizzardMan's odds, Dad's gift and mail, the words) |
| Area games | The game BN6 plays in an area, on that area's layers: the Undernet's lookouts in place of its random battles, Sky's patrols in place of its own, Green's vegetables in place of the Recovery Mr. Prog's patch, Robot Control's fire and the EvilSpirits above a Nest ([an area plays its own game](../field-games.md)), and ChargeMan's train at an act's exit | `layer_game` (`src/net/net_games.c`), `run_train_at` (`src/core/run_train.c`): no layer has a game and no exit a train, every other object stands where it would (`tests/test_games.c`), the layer rolls its battles as before, the Mr. Prog has his patch and the ROUTE screen's row keeps its old words |

Switching Older nets off changes the run, and all three ROMs are still required.
The tournament's line was shown before the bracket reached runs, a dim
note under it saying so (the owner's call); with the bracket in runs
(0.20.0) the note is gone.

## The calls (5 November 2026)

1. **Which extras.** The four the owner named (Liberation, the
   tournament, the Glitch layer, DarkChips), and of those proposed, the
   older nets and the Virus Battler. The rival's duels stay without a
   switch (never forced, the duel starts on No, and his clearance opens
   official gates and TagChips), as do the Mystery Data's pieces (the
   economy's, held to its bands). Since 30 November 2026 the tournament
   is an event off the way too, its question starting on No; its switch
   stays, for a run that is to hold none.
2. **The tournament's line shown now**, before the bracket reaches runs.
3. **A run with extras off counts as any run**: toward unlocks, marks
   and records, as a helped run does ([Decisions](decisions.md), 3); its
   summary names what it left out and the statistics carry it.
4. **The seventh, Seasonal** (7 December 2026, the owner's brief: a run
   setting to switch the seasons off, on by default): the time of year
   is something a run adds to BN6 that a player may leave out, so its
   switch stands with the others ([seasons](../seasons/overview.md)).
5. **The eighth, Area games** (23 December 2026, with the first of them):
   the one switch for all of them. A player who wants the Undernet's
   random battles, Green's patch, a cool floor in Robot Control or the
   lights on in Sky has them here.
6. **The screen in tabs** (the owner's direction, as Options' pages):
   RUN, HELP and EXTRAS, L and R between them, NEXT at each page's foot
   and JACK IN! at the last's.

## The design

Reasoned with the game-design skill:

- **The dialectic** is the meta layer's, what you bring against what you
  find ([the design](design.md)), turned on the run's own content: a
  player decides what the net may hold before it is found. Each switch
  takes a piece of what is found out of the run's scope, never a power
  from MegaMan's: DarkChips and the older nets' Souls are power the run
  offers, and switching them off makes a run poorer, not easier. The
  tournament was the one switch that eased a run while its bracket stood
  in the guardian's place (until 29 November 2026); now it takes an
  optional event away, as the others do, and the run's summary names
  what was off as before.
- **The loop layer** is the meta's setup, feeding the run's: the choice
  is made once, before the first layer, and holds for the whole run
  (`run.extras_off`, set at JACK IN! and never changed after). A switch
  that could turn mid-run would let a player read act 3's card and switch
  its bracket away.
- **The patterns**: Celeste's Assist Mode for granular opt-outs over one
  "classic" toggle (each addition a player may dislike is its own line);
  Slay the Spire's custom runs for a run's rules set before it begins;
  defaults that ship the game as designed, all on, so a player who never
  opens the page plays today's game.
- **Against the core loop**: it adds no system and no decision inside
  the run, so the main path's pace is untouched. The review asks that a
  new system meet a player gentle or opt-in first ([the core
  loop](../core-loop.md), Outside the loop); this is the same courtesy
  from the other side, a way out of what has already shipped, and the
  statistics' `off` shows which additions players leave out.

## Records and statistics

- `run.extras_off`, a bit each (`1 << EXTRA_*`), 0 for all on: the run's
  save grew with it (`RUN_MAGIC` "CWEB"; a "CWEA" run continues with every
  extra on, `save_legacy.c`). The profile keeps the last run's
  (`last_extras_off`), which the next setup starts from.
- The summary's band names them after the helpers, "HELP: HP+  OFF:
  Glitch", or their counts where the names run long
  (`src/scenes/title_summary.c`).
- The anonymous statistics' run-start and run-end events carry `off`, the
  extras left out by name ("Glitch, DarkChips"), "none" for none
  (`setup_json`, `src/analytics/analytics.c`).
- The week's net plays with every extra on, its setup standard
  ([the week's net](weekly-net.md)).

## What a seed makes

A layer seed makes the same layer with every extra on as before, so
`LAYER_MAKE` stays. With one off, only what it holds back changes: the
Glitch layer's fork offers its act's other risked layer, a dark layer's act the Undernet's in its row,
second layer, a Battler's layer loses him alone (`test_extras` makes
each Battler's layer both ways and compares the rest), and with the older
nets off the acts take BN6's own areas, as a run whose seed dressed none
does.

## The screen

The JACK-IN SETUP in tabs as Options' pages ([the engine's
screens](../../engine/ui.md)): `look_tabs` draws both. RUN holds the net,
the folder, the Cross and the threat rung; HELP the helpers; EXTRAS the
eight, each On or Off between BN6's small arrows. Three rows are in sight,
the rest scrolled with the window's bar, so that the information box
keeps its three lines. A starts on each page's NEXT, so A by A goes
through every page to JACK IN!; START jacks in from any page, its hint
on the band. `--setup NET,FOLDER,THREAT,HELPERS,CROSS,OFF` sets a headless
run's extras (OFF a bit each, in EXTRA_*'s order: 1 Liberation, 2
Tournament, 4 Glitch, 8 Virus Battler, 16 DarkChips, 32 Older nets, 64
Seasonal, 128 Area games).
