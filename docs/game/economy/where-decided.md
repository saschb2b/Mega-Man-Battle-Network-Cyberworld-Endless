---
type: Code Map
title: "Where it is decided"
description: "Where the economy is decided in code: plans and bands in `src/core/economy.c`, Mystery Data and chip rolls in `src/core/loot.c`, data placement, battle rewards, dealers, traders, dark-layer prizes, requests' pay, the report, run counts."
tags: [game, economy]
generated: { by: claude-code/claude-opus-5-5, at: 2026-11-23T14:35:13Z }
---

# Where it is decided

| What | Where |
| --- | --- |
| The plans, their curves, the bands, the report's assumptions | `src/core/economy.c` |
| A Mystery Data's content | `src/core/loot.c` (`loot_mystery_roll`); its key items `src/layer/layer_objs.c` (`fill_mystery`) |
| Green and blue data on a layer | `src/net/net_gen.c` (`place_data`) |
| Chip rarity, codes leaned to the folder | `src/core/loot.c` (`roll_chip`, `loot_fit_code`, `loot_folder_code`) |
| A guardian's chip-entry zenny | `src/core/loot.c` (`loot_guardian_zenny`), `src/director/encounter.c` |
| A dark layer's par prize: its chips, the zenny over par | `src/layer/lib_prizes.c`, `src/director/liberation_board.c` (`lib_par_zenny`) |
| Battle rewards (BN6's rows, the lean) | `src/director/encounter.c` (`lean_row`) |
| Dealer stock, prices | `src/layer/shop.c`, `src/core/loot.c` (`chip_price`) |
| A held Soul's kind in the finds and on a dealer's list | `src/core/loot_souls.c` (`LOOT_SOUL_LEAN`), the Souls as the layer was made `src/director/souls.c` (`souls_layer_bn5`) |
| Traders: their pools as BN6 has them, its code pick | `src/layer/trader.c` |
| A dark layer's chips ([Liberation Missions](../liberation/overview.md)): its par's prizes, its item panels' and its BonusPanels' (one of four, the item panels' band, as BN5's are its mission's standard chips) | `src/layer/lib_prizes.c` |
| Requests' pay | `src/core/jobs.c` |
| The Virus Battler's stake, pot and series (BN6's own) | `src/layer/battler.c`, `src/director/director_battler.c`; where he stands `src/net/net_pieces.c` (`layer_battler`) |
| Dealer tier prices and custom Zenny amounts | `src/core/economy.c` (`econ_tier_price`, `econ_payout`), including [the cash rate at the HP cap](../../world/home/jobs.md) via `jobs_at_hp_cap` |
| The report | `src/dev/economy_report.c` rolls each layer. `src/dev/economy_spending.c` follows a shopper and [checks purchasing power](guard.md#endless-spending). |
| The run's counts, sent at its end | `src/director/runlog.c` (kept, saved as `run.tally`, a battle's reward and a Guardian Data's chip counted), `src/director/director_jobs.c` (the Mystery Data opened, as a layer is left), `src/analytics/analytics.c` (`analytics_count_*`, `analytics_run_end`) |
