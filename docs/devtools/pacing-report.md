---
type: Tool
title: "Pacing report: every act's battles and guardians"
description: "`python3 build.py pacing` rolls every area's random battles in every act and draws 500 runs' guardians into `.build/pacing.txt`, marking OVER or OUTSIDE past the act's band, BN5's territories and the encounter groups included, then plays seeds 1-12 for the battles per layer and act, NONE marking a layer without one."
tags: [devtools]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-21T00:02:26Z }
---

# Pacing report: every act's battles and guardians

```bash
python3 build.py pacing
```

Rolls the random battles of every area in every act it can visit, on the
first two cycles, without running the game (`src/dev/pacing_report.c`):
300 rolls per layer, the run's opening battles and a Server challenge. For
each it prints the act's band ([Progression](../game/progression/overview.md)), the viruses' HP
together (lowest, median, highest), the strongest hit and how many battles
reached each version, and marks OVER where a battle lies past the band or
its damage cap. A challenge that meets an SP Navi is counted apart. Then it
draws 500 runs and lists the guardian each act met, with version and HP,
marked OUTSIDE when one lies past the act's band, and the Net Dealers'
answers: per act and element, the chips 300 layers list first, with a `+`
on those over the act's cap (stocked one, not two). Last, the Net's clock
([3. Going back, and the Net's clock](../world/home/going-back.md)): each act's median guardian HP at 0 to 6
notches, beside the next act's band.

Where BN5's ROM is beside BN6's, its families and Navis are installed as
a core starts, and each area one of its areas dresses ([Other games' ROMs](../multirom/overview.md))
is followed by that area's battles: its own records in BN6's engine where
it is native (issue #82's D1: rows `native`, `opening` and `challenge`,
as the director rolls them, `xterritory_encounter`, with how many were
the older net's); where it is not (an install that failed) a line says
so, its layers fighting the BN6 area's own battles above. These counts
cover the area's original rolls, before an arc or a rebuilt Net replaces
a battle. Family numbers include the full range of installed viruses.

After the families, the encounter groups
([Encounter groups](../game/progression/encounter-groups.md)): for each ROM set the ROMs read make up (BN6 alone, with
BN5, with BN4, with both), the pool's families by act and how many ways
each of the eleven templates fills under the act's band, its cap on one
hit and both measured caps. An installed pool family missing either solo
measurement is flagged even if it cannot be drawn. The report then rolls
300 group battles for every layer
of every act's areas, and one layer of three acts on the second cycle,
each one's HP, hit and predicted pressure read again from the ROM's
records: lowest, median and highest HP, the hardest hit, the most
pressure, the share standing on a field of the area's own, each
template's count, OVER past a limit or on a shared or special panel.
Then the acts' arcs: 200 runs' arcs for every act's
area by their seeds, how many acts have one, the share whose signature
is one of the area's own, how many families were a signature, the most
pressure of each beat and of the Server's challenge against its cap,
OVER past a limit; and under each line what the beats' paying rows hold
against the rows of the area's own battles (chip entries of ten, zenny
a row, kinds of chip). Act 1's lines also list each distinct beat once
as the `foes` step takes it (`beat 2: 1@52/200@51`), few enough to fight
each one ([Encounter tags and danger](encounter-tags.md)).
The first Net's layer table counts the families and trios that actually
made those ordinary arc battles. It reports mean total HP, strongest hit,
predicted pressure and predicted cost across equal samples per area.
These are the signature encounters only. Layer 1's is the second battle
if the player stays for it. Servers and native rolls are separate.

The continuity check asks every act's arc first on its second and its
third layer, as a CONTINUE there does, in the BN6 area and in each older
net's area that dresses it (40 seeds each): OVER where a signature,
partner or home differs from its first layer's
(docs/game/progression/encounter-groups.md, Step 2).

The rebuilt Net checks cover both escorts and a sample at the same
point in act 4 of successive Nets. Layers 29, 48, 67, 86, 162, 200, 390
and 941 use two draws per seed on the same terrain to isolate the
[formation rules](../game/progression/encounter-groups.md#after-gregar).
They report trio frequency, median HP and median predicted pressure
plus cost for generated groups. A retained local rare must leave the
entire original battle intact. It is counted separately and cannot
contribute zero HP to the medians. A new group must preserve the
rare's exact version. The sample does not replay a player's path or folder.

Before them, each net's families as their own records set them (their
role, stage and placements; `*` its net's own, `!` those set on special
panels alone): what the groups' pool takes their places from. The
visitors' rolls that stood here went with the visitors. The guardians of
the older net follow
the first cycle's own: each of BN5's six in every act its area can come
in, and in the deep's acts where his HP reaches their band (those short
of it are not in the pool: said so), at the version he is fought at, his
own HP and as he spawns, on threat 4 too, against BN6's guardians' band;
OUTSIDE past it.

Then `tools/battle_floor.py` plays seeds 1-12 side by side (the test
autopilot, each in a fresh data folder under `.build/battle_floor/`, with
`--dev god,onehit` so the walk is measured act after act, 60000 frames;
`--seeds` and `--frames` after the action) and counts the random battles
on every layer MegaMan left, from the run log's layer lines
([Run log](run-log.md)): a row a seed (`4:1`, depth 4 and one battle; `g` a
guardian's layer, `l` a dark one), then each act's layers, battles, the
share a layer, how many had none and its whole acts' range. A layer
without a guardian (not a dark layer's board, not a trip back) holds one
to three ([the battle floor](../game/progression/structure.md)), NONE marking one without and
OVER past three, and an act six at most, its guardian's layer's battles
among them (BN5's End Area's eight in two would show). About three
minutes on all cores.

Output: `.build/pacing.txt`. It needs the ROM, and prints how many
battles and guardians were past their band, the territories' included,
and how many layers and acts were past theirs; after a change to the
bands, the areas, the encounter code or the generator's walk, both
numbers should stay 0.

## Community formations

The [player examples](../game/progression/formation-reports.md) have
a table in `src/dev/pacing_groups.c`. It reuses the draws above.

- **Area** counts 200 ordinary records per area from the reward
  comparison at the middle of each act, or the Nest's sole layer.
- **Arc** counts every ordinary beat in the first Net's layer table,
  grouped by act. It excludes Server challenges.
- **Rebuilt** counts generated groups at each sampled depth in act 4.
  A retained local rare stays in the separate rare count.

Each column counts fights. A trio can match several columns, each
at most once. **Extra** counts a pair of different families with a
measured V1 addition to pressure or cost. **Cover** counts walls
that start in front of their partner out of all wall templates.
The remaining columns track the named pairs. For DarkMech with
BigHat, V1 and SP count the BigHat version. For Catack with wind,
V1 counts the base WindBox. These are possible interactions.
The report cannot tell us whether the attack happened or a player
had time to react.

`OVER` includes a guard missing legal cover on a rebuild, moving
onto a special panel, a third enemy moving off its row or another
group sharing a row. The [scenario](scenarios.md) `echo-rebuild/wall`
checks the enemy panels in the running battle, including a CONTINUE.
