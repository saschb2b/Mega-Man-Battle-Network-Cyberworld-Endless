---
type: Component
title: "Run summary"
description: "Result gives the cause and totals, then Records puts that run in context."
tags: [design, pet, ui]
group: Screen patterns
symbols: ["title_summary_draw", "look_tabs"]
roles: ["LOOK_NAVY", "LOOK_PANEL_GOLD", "LOOK_NEW", "LOOK_TEXT"]
contains: ["page-tabs", "stat-panel", "message-box"]
variants:
  result: [7, 33, 226, 58, ["Result · foe and remaining HP", "結果・相手と残りHP"]]
  records: [7, 33, 226, 73, ["Records · collection and loadout", "記録・収集と構成"]]
ja: ["周回のまとめ", "結果で原因と集計を示し、記録で周回の位置付けを伝えます。", "タブの下に相手とHP、集計、短い説明を並べます。保存操作は結果に添えます。", "結果にコレクション全体を載せず、閲覧用の記録に操作カーソルを付けません。", "高さ58の結果欄で相手と残りHPのバーと数字を並べ、下に高さ22の集計と高さ37の説明を置きます。", "バーの色に頼らず勝敗、相手、HPの数値を読みます。記録と往復して使える操作を確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/outcome.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-result.png
  - resource: docs/screenshots/ui-records.png
---

# Run summary

Result gives the cause and totals, then Records puts that run in context.

## Specs

The 58-pixel outcome area pairs the opponent with a remaining HP bar and number. A 22-pixel stat strip and a 37-pixel message follow.

## Do

Compose the opponent picture and HP, the stat strip and a short note beneath the page tabs. Keep the save action with Result.

## Don’t

Don’t put the full collection on the outcome page or give a read-only record an action cursor.

## Accessibility

Read who won, the opponent and the HP number without using bar colour. Turn to Records and back while checking which shortcut is active.

## Related

See [Result and records](../outcome.md) for behaviour and review checks. Compare [Stat panel](stat-panel.md).
