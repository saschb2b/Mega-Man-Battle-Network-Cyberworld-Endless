---
type: Design
title: "The guard"
description: "The guard against economy drift: `build.py economy` holding the plan in play to bands a fifth either side (`econ_band`), `test_economy`'s curve tests, the run log's counts, the run-end statistics event and AGENTS.md's checks row."
tags: [game, economy]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-17T01:33:31Z }
---

# The guard

1. **The report with bands.** `python3 build.py economy` prints both
   plans on both nets and flags (`!`) any act's chips, good share,
   Mystery Data, zenny or codes held a fifth past its plan's measured
   number (`econ_band`, `src/core/economy.c`: the endless net's six acts
   and Nest, the short net's three and Nest); it prints how many of the
   plan in play's (the opening one's) are outside: 0. Run it wherever
   drops, prices, Mystery Data, the dealers' stock or the levers change.
   A change that moves a number on purpose sets its band's centre in the
   same commit, with the report's before and after in its message:
   `python3 tools/economy_centres.py` shows the centres the report gives
   beside those in `economy.c`, `--write` sets them, and the report run
   again says 0 outside (Re-centring, below). A
   run measured is a profile's past the Nest: a tournament on an act's
   first layer pays its champion's prize alone (its rounds nothing),
   taken as one in two entered and won at its first rank, by a coin of
   the seed and the layer (assumed, until the statistics read the rates;
   [the tournament](../tournament.md), A rare event on a layer).
   `--economy-plan flat` plays a game under the flat plan, to set beside
   the one in play ([Dev tools](../../devtools/overview.md)).
2. **The curves' tests.** `tests/test_core.c`'s `test_economy`: the
   opening plan is the game's; every curve of it starts at its floor, ends
   at 1, rises ever more slowly and never past the flat plan's; the flat
   plan is 1 everywhere and draws no random number; the way through the
   endless and the short net; the shares kept by draws and by the hook's
   hash (none leaned on act 1, the same for the same battle, no draw);
   every band around its number.
3. **The run log.** Each battle's line keeps the zenny and BugFrags on
   hand, and a win's busting level and reward; the run's last line its
   economy's counts ([Run log](../../devtools/run-log.md)). Playtests and autopilot
   runs check the report against the game.
4. **The statistics.** The run-end event carries the run's economy, where
   the player said yes, numbers only: `chips` found (a battle's reward, a
   Mystery Data's, a Guardian Data's Navi chip), `good` among them (tier 2
   or more), `md` opened, `zenny` earned (battles and Mystery Data), and
   the same for its first act (`chips1`, `good1`, `md1`, `zenny1`). They
   are counted whatever the answer by the run log (`runlog_tally_*`,
   `runlog_md_opened`, src/director/runlog.h; `analytics_count_*`), kept
   beside the run's checkpoint (`run.tally`, carried in a `.cwsave`), and
   written in the run log's last line; [The player's guide](../../GUIDE.md)'s table says so. Real runs' first acts can then be set beside the
   report's act 1 (9.5 chips, 2.2 good, 11.6 Mystery Data, 2,630 zenny,
   every one of them opened and won).
5. The [agent check table](../../project/agent-guide.md#checks) has a row for drops, prices, Mystery Data
   and the economy's curves: `build.py economy` with 0 outside the bands,
   `build.py test`, `build.py pacing` where battles' rewards change, and
   the game-design skill first.

## Endless spending

Look for `Endless spending` in `.build/economy.txt`. A full run of
`python3 build.py economy` now exits nonzero for a failed guard. Samples
below 300 runs still show the flags and are exploratory.

The first tables test whether the opening plan drifted. They count
offers separately. The spending table in `src/dev/economy_spending.c`
follows the same seeds from layer 1 through 114 at threats 0, 3 and 6.
Those test ordinary play, the price markup and the switch to chips in
place of field cash. It uses the [report's assumptions](measuring.md)
about wins, data and the starting folder. The shopper starts with 100 HP
and no Zenny, takes free HPMemory, skips DarkChips and keeps savings
through the Nest. After exploring an act's middle layer the shopper tries
to buy all copies of the answer, one HPMemory below the cap and the most
expensive other chip, in order, skipping unaffordable purchases. On
return, credit at most one request, the highest cash offer payable at
settlement. This assumes successful jobs, including a dare converted
at the cap. Some jobs require leaving data behind, so this deliberately
tests a generous income. Side trips, wagers, other spending and changes
to the folder are outside the model.

The check compares each seed's income with the Zenny price of **all
chip stock** actually rolled for that seed's cycle, including discounts,
copies and markups. It also checks the remaining wallet after the
shopper's narrower list. A marked row fails one of these tests.

| Test | Limit | What it protects |
| --- | --- | --- |
| Median share of chip stock | At most 45%, at least 15% on threat 0 | A full clear still leaves most stock to choose between |
| 90th percentile share | At most 55% | A run with unusually good luck still has tradeoffs |
| Middle dealer's answer | Always present, bought on at least 70% of visits at threats 0 and 3, 50% at threat 6 | A player can usually prepare for the guardian, even when field cash disappears |
| Maximum cash offer, including conversions | Half a base tier-2 chip | One job cannot replace an act's earnings |
| Richest act's mean income | At most 4.5 tier-2 chips at retail | A single surge cannot disappear into the cycle's average |
| Mean wallet at the Nest's end | At most eight tier-2 chips at retail | Repeated saving after planned purchases stays within the price of two top-tier chips |

In 300 matched runs on threat 0, the old rules passed the first-cycle
bands. The new test caught how much a player could buy after each
rebuild. The percentages below are medians of one cycle's income
divided by that cycle's dealer chip stock, before spending. The last
column counts actual purchases in the simulated visits under the new
rules. The old model prices converted offers at the start of the act.

| Layers | Old share | New share | Counter bought |
| --- | ---: | ---: | ---: |
| 1–19 | 45.7% | 33.6% | 95.7% |
| 20–38 | 58.8% | 26.3% | 99.6% |
| 39–57 | 63.3% | 22.9% | 99.6% |
| 58–76 | 62.4% | 20.8% | 99.7% |
| 77–95 | 60.7% | 19.1% | 99.2% |
| 96–114 | 59.6% | 17.8% | 98.9% |

These are checks on the model. The game never takes savings away. A
failed row calls for inspecting the source columns, stock and purchases.
Changing the centres below cannot make that row pass. For a new source
of cash, use [the common price](overview.md#what-zenny-buys-after-a-rebuild-21-december-2026)
and include its actual payout and frequency in the simulation. The
ROM-free `test_zenny` also exercises all 65,535 representable job depths
and both battle and item payout widths.

## Re-centring

For a change that moves what a run hands out on purpose: a chip moved
into a family's reward row (each of BN4's still to come does this, since
the acts' arcs pay from the signature family's row), a price, a lever.

1. `python3 build.py economy`: the report as the change left it. Read
   which numbers stand outside (`!`) and that they are the ones the
   change means to move. One that moved without a reason is a bug in the
   change, not a centre to set.
2. `python3 tools/economy_centres.py`: each centre the report measures
   beside the one in `src/core/economy.c`. `--write` sets them all, both
   plans and both nets, to the measured numbers.
3. `python3 build.py economy` again: 0 of the plan in play outside its
   bands.
4. The commit names the numbers that moved, before and after, by act.
   `python3 build.py economy noarc` writes `.build/economy-noarc.txt`,
   the same report with the acts' arcs off, where the arcs' share of a
   change is the question.

When the encounter groups were turned on (12 November 2026) the arcs
moved an act's battle zenny by -8% to +16% and its whole zenny by 5% at
most, inside every band; the centres were set to the report with the
arcs on, which also took in what the chips moved since the last setting.
