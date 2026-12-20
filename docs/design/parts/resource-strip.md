---
type: Component
title: "Resource strip"
description: "Three fixed slots keep the player’s resources readable across the companion panels."
tags: [design, pet, ui]
group: Components
symbols: ["second_frame", "second_slot", "second_row"]
roles: ["LOOK_SLOT", "LOOK_SLOT_EDGE", "LOOK_LABEL_GOLD", "LOOK_TEXT"]
contains: []
variants:
  lower: [3, 23, 314, 18, ["Folder · HP, Zenny and BugFrags", "フォルダ・HPと所持情報"]]
  custom: [3, 23, 314, 18, ["Battle · same positions", "バトル・同じ配置"]]
  second-shop: [51, 287, 314, 18, ["Shop · check funds against the price", "ショップ・所持金と価格"]]
ja: ["資源表示", "サブ画面が切り替わっても3つの固定欄で所持情報を読めます。", "名前に対応する値を右にそろえ、戦闘の内外で順番を保ちます。", "資源欄に操作を置いたり、自分のHPの場所に敵のHPを入れたりしません。", "地名の下に3つの欄を並べます。各欄で名前は左、数値は右にそろえます。", "大きな所持金と少ないHPを並べ、値が枠内に収まるか、自宅と戦闘で同じ位置か確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/second-screen.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-lower.png
  - resource: docs/screenshots/ui-custom.png
  - resource: docs/screenshots/second-shop.png
---

# Resource strip

Three fixed slots keep the player’s resources readable across the companion panels.

## Specs

Three slots share a horizontal strip below the place name. Each label sits left and each value aligns to its own right edge.

## Do

Pair each label with its own right-aligned value. Keep the same reading order in and out of battle.

## Don’t

Don’t put a control inside the resource strip or mix an enemy’s HP into the player’s slot.

## Accessibility

Use a large balance beside low HP. Verify each value remains in its slot, then compare the same strip at home and in battle.

## Related

See [Second display](../second-screen.md) for behaviour and review checks. Compare [Count](count.md).
