---
type: Component
title: "Stat panel"
description: "A read-only group pairs each result with a short label."
tags: [design, pet, ui]
group: Components
symbols: ["title_summary_draw"]
roles: ["LOOK_PANEL_GOLD", "LOOK_TEXT", "LOOK_NEW"]
contains: ["count"]
variants:
  result: [7, 93, 226, 22, ["Run · layer, viruses and Navis", "周回・階層と撃破数"]]
  records: [7, 33, 226, 25, ["Records · Library and best layer", "記録・ライブラリと最高階層"]]
  lab: [4, 106, 111, 31, ["Lab · HP and deletions", "ラボ・HPと撃破数"]]
ja: ["集計パネル", "短いラベルごとに結果を示す閲覧専用の枠です。", "比較する数値を隣り合わせにし、新記録には別の印を付けます。", "合計にカーソルや調整矢印を付けません。操作できる場所に限ります。", "結果は高さ22ピクセルに3つの欄、記録は広い2欄で新着を添えられます。名前は値の上です。", "最大と最小の数を並べて読みます。色を隠してもNEWの文字で新記録を確認できるか見ます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:02:00Z }
sources:
  - resource: docs/design/outcome.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-result.png
  - resource: docs/screenshots/ui-records.png
  - resource: docs/screenshots/ui-lab.png
---

# Stat panel

A read-only group pairs each result with a short label.

## Specs

Result uses three cells on one 22-pixel strip. Records uses two larger fields and can attach a new mark. Labels stay above their values.

## Do

Use adjacent cells for counts the player will compare. Give a new record a separate mark.

## Don’t

Don’t add a cursor or adjustment arrows to totals. Reserve those marks for controls.

## Accessibility

Read the largest total beside the shortest one. Cover the colour cue and verify the word NEW still identifies a changed record.

## Related

See [Result and records](../outcome.md) for behaviour and review checks. Compare [Setting row](setting-row.md).
