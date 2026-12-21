---
type: Design
title: "Measuring it"
description: "How progression is measured: `build.py pacing` rolls every area's battles per act and 500 runs' guardians against their bands and plays seeds 1-12 for the battles per layer and act, `tests/test_core.c` checks the rules, `runlog.txt` records battles, and `build.py economy` measures handouts."
tags: [game, progression]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T23:36:04Z }
---

# Measuring it

- `python3 build.py pacing` rolls every area's battles in every act and
  draws 500 runs' guardians, and marks anything past its band
  ([Dev tools](../../devtools/overview.md)). It reports 0 now. Median battle HP by act: about
  140, 200, 270, 340, 400 and 500, and 510 in the Nest. The super bosses'
  forms are listed after the guardians, unflagged: their battles are
  BN6's own. Then it plays seeds 1-12 (`tools/battle_floor.py`) and counts
  the random battles on every layer MegaMan left: one to three on a layer
  without a guardian ([the battle floor](structure.md)), NONE marking one
  without, and six at most an act.
- For [rebuilt Nets](encounter-groups.md#after-gregar), the same report
  checks both escorts and the breakable data, then samples the first
  and next formation on layers 29, 48, 67, 86, 162, 200, 390 and 941
  across 200 seeds. It reads the enemies back from the pool's battles
  and checks placement,
  distinct families, HP, hit, predicted pressure and cost against the
  carried limits. It also checks that the draw leaves the run's random
  stream alone.
- `tests/test_core.c` checks the acts, bands, versions, area tiers, guardian
  choice and heals without a ROM.
- `runlog.txt` in the data folder records every battle (area, foes, their
  HP, MegaMan's HP before and after, the zenny on hand, a win's busting
  level and reward), each layer left with its random battles, and where
  each run ended.
- `python3 build.py economy` measures what a run hands out, act by act:
  chips, good chips, codes, zenny against what there is to buy, Mystery
  Data ([Economy](../economy/overview.md), [Dev tools](../../devtools/overview.md)), the flat plan (before issue
  #154) beside the opening one in play, each against its bands on the
  endless net and the short one. It reports 0 of the plan in play's
  outside them; a change to drops, prices or Mystery Data runs it as a
  change to battles runs the pacing report.
