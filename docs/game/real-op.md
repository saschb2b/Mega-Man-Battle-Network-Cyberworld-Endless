---
type: Design
title: "SciLab Link Relay and Real Operation"
description: "Operation Battle (BN4.5/BN5 Real Operation) replicated inside BN6's battle engine as the SciLab Link Relay spawnable event (Protocols 1–3) and an unlocked Battle Lab toggle."
tags: [game, battle, events]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T20:52:14Z }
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
  - Spending from full releases the [gauge's full flag](../rom/battle.md)
    so the game charges again from the amount left (issue #1130).
  - Real-Op deals straight to the field. For a chip with calculated power,
    the [battle routine](../rom/online.md) runs before the first chance
    to use it. The Lab checks CosmoMan SP at 80 on a fresh save. The
    record's 1145 selects the routine. Armed boosts stay separate. Each
    slot shows [the power on its chip's card](../multirom/chips-code.md#a-chips-power-on-a-card),
    the armed boosts added to a number, `???` where the battle alone knows it.
  - Program Advances are matched live across the 3 slots by reading BN6's own PA
    recipe list (`BN6_PA_LIST_REF`, covering BN6, BN5, and BN4 recipes).
- **Autonomous MegaMan AI (`src/director/op_battle_ai.c`):**
  Reads `BN6_T1_OBJECTS`, `BN6_T3_OBJECTS`, and `BN6_FIELD_PANELS` to dodge
  incoming threats on a 6-frame human reaction cadence, respect the player's
  `BACK` / `MID` / `FRONT` column order, align to enemies to fire slotted chips,
  and weave buster/charged shots between chips.
  A foe on a walkable panel of MegaMan's side counts as a strike on that
  panel. The same warning that follows a wave down the row now follows
  Armadill as it rolls in. In the Relay and the Battle Lab its body can
  cross MegaMan's panel without a separate attack object or a lit panel.
  Enemies waiting on their own side remain targets for the buster.
  The AI reads the field once after the frame and scans actors and attacks
  once per decision. The [threaded core](../engine/emulation/thread.md)
  can run the next frame while the HUD draws from that field and the
  updated hand. The column bracket still shows owned ground even if an
  obstacle blocks MegaMan's step there.
- **HUD (`src/director/op_battle_draw.c`):**
  Draws a 240×160 overlay over BN6's battle frame: spatial column bracket on
  the field, 25%/50%/75% quarter ticks on BN6's Custom Gauge, top-right deck
  counter in BN6's HP box tiles (`BN6_HUD_HP_BOX` / `BN6_HUD_HP_PAL`) mirroring
  MegaMan's top-left HP box, a fixed-width stance frame aligned with the
  Emotion Window (`BN6_CHAT_FONT` via `look_text`), armed modifier boosts in
  BN6's real gold battle digits (`BN6_HUD_GOLD_PLUS` / `BN6_HUD_GOLD_DIGIT`),
  and a 3-slot bottom Battle Chip cartridge dock (`y = 144..159`, selected
  cartridge lifted 1px with a cast shadow and BN6 `look_corners` brackets)
  giving each chip immediate visual metadata without covering row-3 enemy HP:
  - **Class identity (color + silhouette + crest):** titanium silver-steel for
    Standard, emerald-accented housing for 25% Modifier chips (`Atk+10`,
    `Atk+30`, `Navi+20`), electric aqua-cyan with subtle gold contact pins and
    an `M` crest for Mega, blazing crimson-rose with gold corner caps, full
    gold contact pins and a gold-trimmed `G` crest for Giga, deep amethyst with
    notched corners and a `D` crest for DarkChips, and unified royal gold with
    glowing inter-slot circuit bridges, `PA` crests and a gold P.A. damage
    banner when all 3 slots form a Program Advance.
  - **Per-slot metadata (`Options -> Game -> Real-Op HUD`, `settings.ini` `realop_hud`):**
    - **Detailed** (default): chamfered Battle Chip shell framing the real 14×14
      ROM chip icon, full non-truncated chip name (with BN6 version marks
      expanded), dedicated yellow code badge (with crisp `*` wildcard), 5×5
      element emblem for all 11 BN6 elements, damage readout (lighting up in
      gold with armed `Atk+`/`Navi+` boosts applied), and a 1/2/4-quarter
      segmented gauge cost & live charge meter mirroring the top Custom Gauge's
      quarters.
    - **Simple**: keeps the full class-coded cartridge shells, gold contacts,
      P.A. circuit bridges, and 1px selection lift, replacing the detailed
      element/crest/quarter-cell grid with a spacious mixed-case chip name,
      yellow code, live boosted damage readout, and smooth in-cartridge charge
      fill.

The dock fits in one 240×18 texture, refreshed on a change to the hand,
cursor, boost, flash, charge shown, HUD style or colour correction. The
shadow blends over the field each frame. If the renderer cannot draw
into a texture, the same pieces draw straight onto the canvas.

## SciLab Link Relay (Protocols 1–3)

Placed off the main path at a detour end (`src/net/net_relay.c`,
`src/core/run_relay.c`) as a blue SciLab Mr.Prog (`SPR_PROG_BLUE`). Nor
does it share a layer with [a Virus Battler](../world/level-design/virus-battler.md),
another blue Mr.Prog off the way: a player on 0.27.0 met both a few panels
apart and took them for one doubled. The Relay keeps to the acts he leaves
free, his act's even where the run's extras leave him out (his layer stands
the same without him), and an endless cycle's
guaranteed Relay is drawn from those; in the one cycle in about thirty
whose every act has a Battler (or a Glitch warp or a tournament), that
cycle has no Relay. The first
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

### Red Sun's three operator commands

The owner chose to lend all three in the Battle Lab's Real-Op editor
only. On STAGE, turn Real-Op on and choose the Lab's folder. Open the
folder to add a command from the Pack. The first edit starts with the
saved Lab folder, or MegaMan's folder when no Lab folder exists. The
operator edits a copy for this visit. Turning Real-Op off restores the
ordinary Lab folder. Turning it back on during the visit recalls the
operator's copy. Leaving the Lab discards it. No command enters a run's
rewards, the Library, a Relay deck or the profile's saved folder.

- CannMode and SwrdMode each spend half a gauge. For 480 running
  frames MegaMan lines up on the first foe's row and uses Cannon (40)
  or moves to the front of his territory to use LongSwrd (80).
- FinalGun spends the full gauge. MegaMan backs up and charges for
  120 running frames. Red Sun's own firing routine targets the first
  opposing actor with twelve shots of 50 during a time stop.

Another order replaces the mode. The bar beside the column order drains
for the two timed modes and fills during FinalGun's charge. Red Sun
gives the commands blank pictures and descriptions. The Lab shows the
picture and icon of each actual attack and a three-line explanation.
The normal Lab pack also includes eligible BN4 chips the profile has
held. BugChain remains exclusive to NetBattles.

The operating AI uses the Lab's own movement and threat model and BN6's
Cannon and LongSwrd animations. The [Red Sun orders](../rom/bn4.md)
supply their targets, powers and timers. The [headless scenarios](../devtools/scenarios.md)
in `tests/scenarios/lab_operator.py` exercise the editor and all three
orders inside BN6's battle loop.
