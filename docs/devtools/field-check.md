---
type: Tool
title: "The field check: every family's battle won on a liberation's fields"
description: "`tools/field_check.py` fights three of every virus family the engine holds (BN6's 29, BN5's and BN4's moved ones) on each of a liberation's fields, Surrounded, MegaMan's four columns and his two, then wipes them, failing where the battle cannot end: the game stood still, crashed or kept its battle."
tags: [devtools, battle, liberation]
generated: { by: claude-code/claude-opus-5-5, at: 2026-11-29T23:27:36Z }
---

# The field check

```bash
python3 tools/field_check.py                       # every family, V1 and V3, on all three fields
python3 tools/field_check.py --only "AI 21" Zomon --versions 0,1,2,3,4,5 --shapes surrounded
```

A liberation's battle sets its foes out on BN5's fields ([The battle's
field, as BN5's](../game/liberation/building/battle-field.md)): MegaMan's
four columns, his two, or Surrounded, the enemy's columns 1-2 and 5-6
with him between. BN6's own families never met those fields, and the ones
moved from BN5 and BN4 ([Transplanted families](../multirom/families.md))
met them only in their own games. Issue #987 was one that could not be
won: a Shrubby (BN6's AI 21) that moved from the right pair to column 1
kept facing left, and its walk along the row ahead of it ran past the
field's edge for good.

So the check asks the question of every combination: for each family,
each version asked (`--versions`, from 0; V1 and V3 by default) and each
field (`--shapes`), a headless game of the host build (`tools/cw.py`'s
shot, a process each, `--jobs` at once) sets three of it out with the
`foes` step ([A battle on demand](battle-on-demand.md)), two on the right
and one on the left where Surrounded; the autopilot fights and MegaMan
cannot fall (`--dev god,hp=9999`: a V3's blow takes 100 HP in one) for `--fight` frames (2400), long enough for
them to move, cross and use what they hold; then the `wipe` step sets
every foe's HP to 0. The battle must end and the map come back within
2400 frames. A game that stood still, crashed or kept its battle FAILs,
the line naming the frame BN6's own count (`gameframe`) stopped at and
the foes step to replay it; SKIP marks a battle the step could not set
out (a panel the field has no room for). Exit 0 when every battle was
won.

Without issue #987's fix (`src/emu/moved_facing.c`) the three Surrounded
battles of AI 21's V1-V3 FAIL, BN6's count stopped near frame 1700-2300;
with it, all are won. It needs the ROMs (BN5's and BN4's where their
families are to be checked), so it is local only; run it after a change
to what a liberation's battle fields, to the families' install, or to a
hook on BN6's battle code.
