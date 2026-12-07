---
type: Design
title: "Seasons"
description: "Seasonal events: a run begun in a season of the year takes it as it begins and keeps it, dressing the town, the Net's battles and what people say, never the economy or a layer's rooms; the Seasonal extra to switch it off (on by default), where the season is kept, and the design reasoned with the game-design skill."
tags: [game, design, seasons, meta]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-07T00:15:00Z }
sources:
  - id: owner
    resource: "The owner's brief in the project's session of 7 December 2026"
    title: "Seasonal events, December's first, with a run setting to switch them off, on by default"
    author: human:saschb2b
  - id: code
    resource: "src/core/season.c, src/core/run.h (EXTRA_SEASONAL, RUN_SEASON_SHIFT, run_season), src/core/run.c (run_take_season)"
    title: "The seasons as built"
  - id: bn6f
    resource: "~/.cache/mmbn-ref/bn6f data/textscript: searched for christmas, xmas, santa, snowman, reindeer and holiday"
    title: "BN6's script, searched for a holiday"
---

# Seasons

The owner's brief (7 December 2026): bring the time of year into the
game, December's first, with a run setting that switches it off, on by
default. A season dresses a run begun in it. It changes what a player
sees and hears and, a little, the battles' fields. It never changes a
price, a drop, a reward's worth or a layer's rooms.

## What the originals have

BN6, BN5 and BN4 have no holiday of their own. BN6's whole script
(bn6f's text scripts) has no Christmas, Santa, snowman or reindeer; its
"holiday" is a day off school, said in passing (verified: the search in
this page's sources). BN5's and BN4's are assumed the same: there is no
disassembly of either to search, and none is known to the community's
references ([Sources](../../research/sources.md)).

What they do have is winter in pieces:
- BN6's own snow, which falls on Central Town in its fourth chapter.
- Its battlefields with Ice panels.
- BN5's BlizzardMan, the Darkloid of the Snow (BN4's ice Navi is
  ColdMan, not yet in the game).

A season is built from those, as the rest of the run is built from
BN6's own pieces ([Fidelity](../fidelity.md)).

## The design

Reasoned with the game-design skill:

- **The dialectic.** A season serves the meta layer's *what you bring
  against what you find* ([the meta layer's
  design](../meta/design.md)) from the side of what is found: it varies
  the world a run meets. It asks no decision of its own. Its one effect
  on play is battlefields with Ice panels on both sides, BN6's own, and
  every one is a field the fairness test already holds fair.
- **The loop layers.**
  - **Meta:** the setup's switch, and the colours a season gives.
  - **Session:** the town at home, Dad's mail and the people's words.
  - **Moment-to-moment:** the icy fields.
  Each one feeds a layer the run already has, and none adds a step to
  the main path.
- **Patterns.**
  - *Seasonal dressing* (Animal Crossing's and Stardew Valley's
    calendars, Hades' and Dead Cells' holiday touches): the same game
    in the season's clothes.
  - *A cosmetic gift that comes back each year* rather than a
    limited-time grind.
  - *Ludonarrative fit:* Dad, who made MegaMan, gives him new colours.
    The snow is BN6's own, in BN6's own town.
- **Ethics.** A season's gift is looks alone. One run begun in the
  month earns it, at its first moment at home, so it asks for no
  appointment grind. A player who misses a December misses a look until
  the next one, and nothing else. No streak, login reward or countdown.
- **Against the core loop** ([the core loop](../core-loop.md)):
  - No new system on the main path.
  - Words are swapped where they were, not added: the town's folk, the
    bystanders, the news Mr.Prog and the gift Mr.Prog say December's
    lines in place of their own.
  - What is new is the run's first two boxes in Lan's room, MegaMan's
    word on the gift, and a mail.

## How a run takes its season

- **When.** A run takes its season as it begins (`run_take_season`, at
  JACK IN! and at a headless start), from the local date
  (`season_today`), and keeps it to its end. A checkpoint made on
  31 December and played on 2 January is still December's.
- **Where it is kept.** The season sits in the top four bits of
  `run.extras_off` (`RUN_SEASON_SHIFT`, 12): it is part of the run's
  setup, as the extras are. The extras take bits 0 to 6, bits 7 to 11 are
  free, and
  `Run`'s size and `RUN_MAGIC` stay as they were. A run saved before
  seasons reads season 0, none.
- **The switch.** Seasonal is the seventh extra (`EXTRA_SEASONAL`, bit
  6), on the setup's EXTRAS page with the others ([the
  extras](../meta/extras.md)). Its dim note says whether today's runs
  take a season ("On now: December") or which comes next ("Next:
  December"). With it off, the run takes none. A profile from before
  reads it on (a clear bit), as every extra's default is.
- **Runs that take no season:**
  - The week's net (`weekly_dive` takes none), whose dive is the same
    for everyone and standard ([the week's net](../meta/weekly-net.md)).
  - A headless run (a capture's, a scenario's, the autopilot's), which
    is the same in any month unless `--dev season=N` gives it one (1
    December, -1 none).
- **What a seed makes.** A layer seed makes the same rooms, objects and
  rolls in any season, so `LAYER_MAKE` stays. December changes:
  - The field a random battle stands on, by a draw of its own.
  - The Darkloid's odds.
  - Words.
  A seed typed for a race ([a seed of your own](../meta/seeded-runs.md))
  makes the same run for two players whose setups both have the season.
- **Where it is said.**
  - `season` in the run's state (`director_describe`).
  - `season` in the statistics' run-start and run-end events: "December"
    or "none" (`setup_json`).

## The seasons

| Season | Dates | What it brings |
| --- | --- | --- |
| December | 1 to 31 December | [December](december.md) |

A season to come is a row here and a value of `SEASON_*`
(`src/core/season.h`), its dates in `season_of_date`. It follows the
same rule: BN6's own pieces first, words in place of words, and a gift
that is looks alone.
