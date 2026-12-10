---
type: Design
title: "SciLab Link Relay and Real Operation"
description: "Operation Battle (BN4.5/BN5 Real Operation) replicated inside BN6's battle engine as the SciLab Link Relay spawnable event (Protocols 1–3) and an unlocked Battle Lab toggle."
tags: [game, battle, events]
generated: { by: antigravity/gemini-3-pro, at: 2026-12-10T20:00:00Z }
---

# SciLab Link Relay and Real Operation

Inspired by Mega Man Battle Network 4.5: Real Operation and Battle Network 5's
Operation Battle (requested in the community `#ideas` forum), **Real Operation**
runs inside BN6's own battle engine without requiring another ROM. MegaMan
fights autonomously while the player operates him live from a 3-chip bar at the
bottom of the screen.

## Design lens

- **Dialectic:** *Direct Action vs. Live Operating* — standard BN6 fights reward
  manual dodging and turn-by-turn planning on the Custom Screen; Real Operation
  flips the roles so MegaMan handles dodging and firing while the player manages
  real-time gauge tempo, 1-slot hand sculpting, Program Advance assembly, and
  tactical column orders.
- **Core loop fit:** Feeds [the core loop](core-loop.md) as a rare, opt-in
  seeded event off the main path (parallel to [the tournament](tournament.md)
  and [the rival](rival.md)): zero permanent meta-power, zero Game Over on
  failure, and high-agency rewards that reshape the current run's folder.
- **Anti-patterns avoided:** Never replaces normal BN6 combat globally; never
  ends a run on AI error (defeat is spared at 1 HP); never locks rewards behind
  layer generation RAM dependencies.

## Owner's calls (10 December 2026)

1. **Shuffle on `B`:** **1-slot cycle** — costs 25% of the Custom Gauge
   (`0x1000`), discards the highlighted slot, and draws the next chip from the
   deck so players can hold two pieces of a Program Advance and fish for the
   third.
2. **Defeat stake:** **Spared at 1 HP** via `battle_spare.c` — never Game Over,
   one try per Relay, Relay closes on loss.
3. **Spawn cadence:** **Act 2 onward** on an act's first layer (`~1` act in 3 by
   `run.seed`, guaranteed at least once per Endless cycle, never on a layer with
   a Glitch warp or [a tournament](tournament.md)).
4. **Scope:** Ship both the **SciLab Link Relay** event (Protocols 1–3) and the
   **Battle Lab `Real-Op: Off / On`** toggle on `STAGE` (unlocked once the
   profile has met a Relay in a run; see [the Battle Lab](battle-lab.md)).

## Operation Battle engine

- **Battle-loop hooks (`src/director/op_battle.c`, [BN6's battles](../rom/battle.md)):**
  - `BN6_CUSTOM_MAIN` (`0x08026A88`, Custom Screen state 4) advances
    `BN6_CUSTOM_SCREEN` straight to state 8 (`sub_8026A6C` -> `sub_8027D78`
    teardown) while the window is still off-screen, starting BN6's live Custom
    Gauge and `BATTLE START!` straight into Fight (`0x0C`).
  - `BN6_CUSTOM_ASK_IN` (`0x0800A1D2`) jumps to `BN6_CUSTOM_ASK_NO`
    (`0x0800A218`, `movs r0,#0; pop {pc}`), blocking `L`/`R` from opening the
    Custom Screen while leaving Z=1 cleanly for `sub_80080D2`.
  - `BN6_HAND_VALIDATE` (`0x0800B090`) returns early so dynamically assembled
    Program Advances in `BN6_BATTLE_HAND` (`0x020349C0`) are accepted without
    being turned into `0x185`.
- **Live 3-chip bar & gauge economy:**
  - `LEFT` / `RIGHT`: move cursor across the 3 live slots.
  - `A`: slot in the highlighted chip (Standard: 50% gauge `0x2000`; Mega / Giga
    / P.A.: 100% gauge `0x4000`; modifier chips `Atk+10`, `Atk+30`, `Navi+20`:
    25% gauge `0x1000` armed onto the next attack chip).
  - `B`: cycle the highlighted slot for 25% gauge (`0x1000`).
  - `L` / `R`: shift MegaMan's preferred tactical column (`BACK`, `MID`, `FRONT`).
  - When the deck runs empty, non-Mega/Giga Standard chips reshuffle back in so
    long fights never soft-lock.
  - Program Advances are matched live across the 3 slots by reading BN6's own PA
    recipe list (`BN6_PA_LIST_REF`, covering BN6, BN5, and BN4 recipes).
- **Autonomous MegaMan AI (`src/director/op_battle_ai.c`):**
  Reads `BN6_T1_OBJECTS`, `BN6_T3_OBJECTS`, and `BN6_FIELD_PANELS` to dodge
  incoming threats on a 6-frame human reaction cadence, respect the player's
  `BACK` / `MID` / `FRONT` column order, align to enemies to fire slotted chips,
  and weave buster/charged shots between chips.
- **HUD (`src/director/op_battle_draw.c`):**
  Draws a 240×160 overlay using BN6's own ROM assets (zero custom pixel fonts):
  spatial column bracket on the field, 25%/50% Custom Gauge ticks, top-right
  deck counter in BN6's own HP box tiles (`BN6_HUD_HP_BOX` / `BN6_HUD_HP_PAL`)
  mirroring MegaMan's top-left HP box, a fixed-width stance frame aligned with
  the Emotion Window (`BN6_CHAT_FONT` via `look_text`), armed modifier boosts
  in BN6's real gold battle digits (`BN6_HUD_GOLD_PLUS` / `BN6_HUD_GOLD_DIGIT`),
  and 3 rounded MMBN metallic chip pills sitting at `y = 145..158` with a 3px
  background margin below row 3 (matching BN4.5/BN5 Operation Battle), showing
  real 14×14 ROM chip icons, proportional ROM chip names & yellow codes, smooth
  in-pill charge fills, BN6 `look_corners` selection brackets, and a gold P.A.
  banner when all 3 slots form a Program Advance.

## SciLab Link Relay (Protocols 1–3)

Placed off the main path at a detour end (`src/net/net_relay.c`,
`src/core/run_relay.c`) as a blue SciLab Mr.Prog (`SPR_PROG_BLUE`). The first
time a profile meets a Relay, Dad calls (`HEARD_REALOP`, `src/layer/relay_words.c`)
to explain his Real Operation link test. Protocol rank persists across the run
in BN6 event flags `RELAY_RANK_FLAG` (`0x14F9`–`0x14FA`, 2 bits):

1. **Protocol 1 — Sync Check:** Act-band virus squad. Reward: 1-of-3 **Synchro
   Data** pick ([the reward pick's screen](reward-pick.md), `PICK_RELAY`), with
   slot 0 targeting a missing 3rd chip for any 2-of-3 Program Advance in the
   live folder, plus **Full Synchro** (`BN6_MOOD_KEPT = BN6_MOOD_SYNCHRO`) for
   the next fight.
2. **Protocol 2 — Live Fire:** Seeded Rogue Navi in the act's band. Reward:
   1-of-3 pick of 2 rare/Mega chips and 1 Operator NaviCust program (`Custom1`,
   `SuperArmor`, `ChpShufl`, `MegFldr1`, `FldrPak1`, `Custom2`), plus **Full
   Synchro**.
3. **Protocol 3 — Full Synchro:** Seeded EX/SP-band Rogue Navi with **Overclock**
   (FastGauge + 25% gauge restore on Counter-Hit). Reward: 1-of-3 pick featuring
   the defeated Navi's chip and 2 high-tier chips, plus a **Full Heal**.

## Battle Lab Real-Op toggle

Meeting a Link Relay in a run sets `profile.realop_open = 1`, revealing a
`Real-Op: Off / On` row on the Battle Lab's `STAGE` tab (`src/director/lab.c`,
`src/director/lab_battle.c`). When `On`, launching a test battle restores the
Lab's clean pre-battle snapshot and enters with Real Operation armed so players
can test any folder against any unlocked foe or Navi; pressing `START` then
`SELECT` exits back to the Lab with RAM restored byte-for-byte.
