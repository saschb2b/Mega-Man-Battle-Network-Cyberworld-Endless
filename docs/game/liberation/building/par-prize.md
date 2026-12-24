---
type: Feature
title: "The par's prize, as built"
description: "The par prize as built, BN5's tiers exactly, with its game-design reasoning: the Darkloid's own SP two under par and his V1 at par where the registry holds his chips (ShadeMan's, BlizzardMan's, CosmoMan's, CloudMan's), else a Server's chip and one a tier lower, zenny over par from 1000 to 2000 by act (`lib_prizes.c`)."
tags: [game, liberation, bn5]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-06T15:21:00Z }
---

# The par's prize, as built (25 October 2026)

BN5's tiers exactly, the owner's decision 6: the board won two phases
under par or better pays a chip, within par a chip, over par zenny, the
same three rows and bounds as every BN5 mission's (The par's prize, above;
`LB.prize` from the phase and par as the Darkloid falls,
`src/director/liberation.c`). What each pays, reasoned with the
game-design skill (`src/layer/lib_prizes.c`, `lib_par_zenny` in
`src/director/liberation_board.c`):

- **The chips:** BN5's two are a better chip and a lesser one of the same
  kind (the Darkloid's SP and plain chips, later a Mega chip and his DS
  one). The run's are a chip a Server's win pays two under par (two
  layers deeper, the rarer tiers weighted) and one a tier lower at par,
  as stage 1 had them: our Darkloid is a BN6 Navi whose own battle pays
  BN6's rows for him beside the prize, so his chip again would be a
  second copy, not a better one.
- **The Darkloid's own chips (9 November 2026):** BN5's Darkloids' Navi
  chips registered and moved ([BN4's chips in a run](../../../multirom/bn4-chips.md),
  Past 511), a board whose Darkloid is ShadeMan or BlizzardMan (and,
  since his chips play at 515-517, CosmoMan, and since 12 November,
  moved, CloudMan at 512-514) pays as
  BN5's missions do: his SP two under par, his V1 at par
  (`lib_darkloid_prize`; the act's Darkloid is `run_darkloid`'s, from the
  run's seed, so the layer's make reads no RAM; `LAYER_MAKE` 113). The
  dialectic is BN5's own, racing the par against playing the board safe;
  the loop layer the act, the board its climax; the pattern a trophy of
  the boss beaten, the signature reward. Both are Megas of tier 3, a
  dealer's 4,000 each (`build.py economy`'s dark table, BN5's Darkloids'
  lines), where the Server's chips they replace were worth 1,677 to
  2,863: the board's prize is richer, as BN5's is, and over par (653 to
  2,000) stays below either. SP and V1 differ in power, not in tier. A
  Darkloid of BN6's (no BN5 ROM, or none fightable) keeps the Server's
  chips below.
- **A dark win (24 December 2026):** a Darkloid beaten in a battle a dark
  power ran in leaves his DS chip in place of either chip
  (`lib_prize_script`, the board's `dark_win`, kept through a CONTINUE), as a
  guardian does ([Dark victories](../../meta/darkchips.md#dark-victories)).
  BN5 pays its Darkloids' DS chips from the seventh mission on. Over par it's
  zenny as before, so a dark win doesn't replace the race against the par.
  DarkMegaMan and a Darkloid of BN6's have no DS chip and pay as they did.
- **The zenny:** BN5 pays 1000 a mission, 5000 from the fifth. The run
  pays BN5's first mission's 1000 at the second act, where a board first
  stands, and a quarter of it more each act, to 2000 at the sixth; dearer
  on later cycles as a chip's price is, and the zenny curve's share as
  every zenny the engine sets (653, 959, 1,288, 1,636, 2,000 under the
  opening plan). BN5's own climb would pay 3,435 to 5,000 from the fourth
  act, more than the chip at par is worth at a dealer's (2,345 to 2,430,
  `build.py economy`'s dark table), and racing the par would lose to
  dawdling: over par stays the lesser prize, never a lost run, as BN5's.
- **How it is told:** the mission won's tally, in BN5's own words (The
  board's words and banners as BN5's, below: SUCCESS! and MegaMan's
  "Target" and "Actual"), then the chip or the zenny given in BN6's own
  box at once, as BN5's "You got a battle chip for:" and "You got:"
  follow its tally (`ta_lib_prize`, `ta_lib_prize_zenny`,
  `src/layer/service_words.c`). Without BN5's ROM, Lan's words say the
  phases and the tier (`lib_won_words`). (This pull request first had
  MegaMan say what the Darkloid left before the give; merged with the
  board's words, BN5's tally says it, and the give follows bare.) BN5's
  Officials stay out: no one on our board stands for them.
- **An honest par (December 2026, issue #1023):** the tiers are only
  worth racing if the par is one a well-built run can make. The planner
  used to take a battle with the Darkloid as a flat coin, deleting him
  four times in five whatever his HP, so its par (11, 13, 15 alone at
  acts 2 to 4) named boards that took a player several battles more
  ([The board's HP](board-hp.md), The Darkloid's HP by act). It now plays
  his HP and his heal, each battle taking two fifths of it, his ring
  freed first: the par alone is 17, 18, 24, with BN5's teams 10, 9, 8
  at acts 2 to 4 (BN5's own 7 to 10), so the Server's chip two under par
  stays a reach, not a given, and over par the lesser prize. What a
  board pays did not move; `build.py economy` 0 outside its bands.
- **Checked:** `build.py test` (the zenny by act and cycle, under either
  plan), `build.py economy` (0 outside the bands; the dark table flags an
  act whose zenny over par reaches the chip at par's price), and seed 3's
  act 2 board played by the autopilot at each tier with `--dev
  libpar=N` (its 8 phases two under a par of 10, at a par of 8, over one
  of 6), beside BN5's mission 1 at 5, 7 and 8 phases in romlab (the
  pictures in the pull request).
