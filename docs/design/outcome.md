---
type: Screen
title: "Result and records"
description: "Explain how the run ended before showing what the player earned."
tags: [design, pet, ui]
group: Screens
symbols: ["title_summary_draw", "look_tabs", "navi_log_draw"]
stories: ["result", "records", "log"]
site: {"story": "result", "label": ["Result", "リザルト"]}
ja: ["リザルトと記録", "手に入れたものを見せる前に、ランがどう終わったかを伝えます。", "リザルトは対戦相手や勝利を結果の隣に、集計をナビ欄の上に出します。記録ではコレクションと戦績を進行状況やシードと一緒に表示します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/scenes/title_summary.c
  - resource: src/gfx/pet_look.c
  - resource: src/core/navi_log.c
---

# Result and records

Explain how the run ended before showing what the player earned.

## Structure

RESULT puts the opponent or victory beside the outcome and the counts above the Navigator. RECORDS pairs collection and record panels with progress and seed information.

## Behaviour

Keep Save video beside the result when available and Navi Log beside the record. Carry a new mark on the tab until the player sees what changed. A regular confirm needs no label.

## Review

Check both pages and the path back. Keep the cause visible alongside long names, low HP and the run modifiers. Confirm the page is ready before the next press.

## Related

[Navigator and information](navigator.md) · [Notices and rewards](feedback.md) · [Navi Log and Request BBS](progress.md)
