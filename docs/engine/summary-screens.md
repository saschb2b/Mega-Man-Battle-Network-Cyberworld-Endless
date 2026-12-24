---
type: Research
title: "Run summary screens elsewhere: reworking RESULT and RECORDS"
description: "How roguelikes and handheld dungeon crawlers showcase the cause of defeat, balance forensic clarity with emotional closure, and respect the player's time (Hades, The Binding of Isaac, Slay the Spire, Enter the Gungeon, Noita, Balatro, Pokemon Mystery Dungeon, Shiren the Wanderer), applied to a 240x160 PET screen with RESULT and RECORDS tabs, a visual culprit slot and a forensic HP readout."
tags: [engine, ui, summary, research]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T02:37:00Z }
sources:
  - id: game-design-interface
    resource: ".claude/skills/game-design/references/interface/menus-and-screens.md"
    title: "Game design skill: Menus, Screens, and the HUD (lifecycle screens, respecting the player's time)"
  - id: game-design-foundations
    resource: ".claude/skills/game-design/references/interface/interface.md"
    title: "Game design skill: Game Interface and UX Foundations (usability vs engageability, cognition limits)"
  - id: hades-slay-gungeon-noita-balatro
    resource: "web search, 2026-12-10: roguelike death and run summary UX across Hades, Slay the Spire, Enter the Gungeon, Noita, Balatro, Binding of Isaac, Spelunky, Pokemon Mystery Dungeon and Shiren the Wanderer"
    title: "Cross-game UX survey of roguelike post-mortem and cause-of-defeat screens"
---

# Run summary screens elsewhere: reworking RESULT and RECORDS

The first run summary (`src/scenes/title_summary.c`) stacked three plain
strips on RESULT (a 28-pixel dark green ending note, a 47-pixel cyan list
window for three rows, and a 59-pixel NAVIGATOR box), followed by a mostly
empty RECORDS screen when nothing unlocked. Modifiers (`OFF: DARKCHIPS`)
and the run's seed (`SEED 00000001`) collided with the top band's diagonal
stripes, and over half of all lost runs (virus deletions,
[The core loop, reviewed](../game/core-loop.md)) named only the area and
never the enemy that deleted MegaMan.

## What other games do

A death or run-end screen sits at the psychological hinge between failure
and the next run. Across the genres surveyed on 10 December 2026:

- **Visual culprit first.** *The Binding of Isaac* ("I was killed by this
  thing -> [sprite]") and *Hades* ("Slain by [Boss]" with a portrait)
  show *who* ended the run visually before asking the player to parse
  numbers. Players parse pictures faster than prose, and a clear culprit
  removes the feeling of an unfair or mysterious loss.
- **Forensic attribution.** *Pokemon Mystery Dungeon* and *Shiren the
  Wanderer* name the exact enemy, floor and context in a strict reading
  order on a small handheld screen (headline, culprit, location, tally,
  next step). *Noita* and *Spelunky* pair the culprit with the fatal
  moment so the player connects cause to lesson.
- **Build reflection and velocity.** *Slay the Spire*, *Enter the Gungeon*
  and *Balatro* surface what the player brought (deck, loadout, engine)
  alongside the failure so the loss answers "was it my build or my play?",
  while keeping exit fast and predictable.
- **Narrative closure.** *Hades* pairs the defeat with a short character
  reaction so death feels like continuity (battle data carried home)
  rather than a cold spreadsheet.

## Game-design lens

- **Core dialectic.** Inside a run: *prepare or press on*; across runs:
  *what you bring, against what you find*
  ([The meta layer's design](../game/meta/design.md)). The summary is the
  verdict of that tension: what test ended the run on RESULT, and what
  carries into the next run on RECORDS.
- **Loop layer.** The Run -> Meta -> Next Run lifecycle bracket.
- **Faults addressed.** Both usability (band-stripe collisions, blind
  one-way page turn, unattributed virus deaths) and engageability (no
  visual showcase for the killer or how close the fight was, empty void
  on RECORDS when nothing unlocked).

## What fits a 240x160 PET screen

Following [The PET's screens](ui.md) and the tabbed grammar established in
[Settings screens elsewhere](settings-screens.md) and
[Save screens elsewhere](saves-screens.md):

- **Clean band and `look_tabs`.** The band stays clear (`RESULT` or
  `WEEKLY DIVE`), never crowded by modifiers or seeds. Two tabs (`RESULT` and
  `RECORDS`, turned freely with L/R or Left/Right, B returning from
  RECORDS, A/START stepping RESULT -> RECORDS -> title) make both pages
  visible up front; an orange `NEW` badge perches on the RECORDS tab's
  upper-right lip when unlocks or a new best are waiting.
- **Hero Cause-of-Defeat Showcase (RESULT, top 58 pixels).** A white-framed
  STATUS `look_slot` on the left shows the culprit visually: the guardian's
  40x48 mugshot (from BN6, Falzar's portraits or BN5's ROM) with a bottom
  accent strip in its signature colour, or a 1:1 crop of the live battle
  frame centred on the killer enemy's panel (`src/director/battle_defeat.c`,
  frozen before GAME OVER and clamped to y 24..144 clear of BN6's HUD bars)
  for viruses and mugshot-less foes, or MegaMan with EQUIP's orange corners
  on victory. Beside it in a dark navy dossier: a colour-plus-text outcome
  tag (`DELETED`, `CLEARED`, `DIVE OVER`) and fight kind (`SUPER BOSS`,
  `GUARDIAN`, `VIRUS SQUAD`, `RIVAL DUEL`, `DARK LAYER`, `NAVI GATE`,
  `SERVER`, `???` for [what stands on a Glitch
  layer](../game/glitch-layer.md#what-is-said-of-it), `CREW BATTLE`, `SHORT NET`), the culprit's exact
  battle name in BN6's bold font (plus `+N` if other foes still stood), the
  full area name, and a pixel HP bar with exact remaining HP (amber when at
  or below 25% HP left).
- **Compact telemetry and NAVIGATOR note.** Three side-by-side panels
  replace the 47-pixel list window (`REACHED`, `VIRUSES`, `NAVIS`; or
  `REACHED`, `CREW`, `BOARD` on a weekly dive). Under them, a full-width
  NAVIGATOR box holds MegaMan's two-line word (flowing across both lines
  without clipping long phrases) and puts run modifiers (`HELP`, `OFF`,
  `THREAT`) in a dark green `look_tag` on its header bar, clear of the
  top band.
- **Zero-void RECORDS.** Top cards for `LIBRARY` and `BEST` (`THIS WEEK`
  on a dive), a middle box showing up to four `NEW` unlocks or, when
  nothing unlocked, the run's loadout (`Folder`, `Form`, `Net` and
  `Threat`), and the `INFORMATION` box at the foot with `SEED` in its
  header tag and the closest goal on its page. A dive opens nothing, so
  the box says in the goal's place that finds stay in the Deep Net and
  which row of the title is the player's own run, CONTINUE or NEW GAME
  ([Telling a dive from a run](../online/weekly-net.md#telling-a-dive-from-a-run)).
