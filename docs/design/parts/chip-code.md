---
type: Component
title: "Chip code"
description: "A letter or star belongs to the chip in the card, list or folder cell."
tags: [design, pet, ui]
group: Atoms
symbols: ["library_card_compact", "library_card_face"]
roles: ["LOOK_CARD_DARK", "LOOK_PANEL_GOLD"]
contains: []
variants:
  chip: [11, 67, 15, 16, ["Compact · B below the picture", "小型・絵の下のB"]]
  trade: [29, 70, 14, 17, ["Offer · F on the outgoing chip", "交換・渡すチップのF"]]
  lower: [9, 78, 300, 18, ["Folder · one code under each chip", "フォルダ・各チップの下"]]
  chip-pad: [11, 67, 15, 16, ["Controller · still B", "パッドでもB"]]
  spares: [20, 74, 14, 16, ["Trade list · A", "交換リスト・A"]]
  custom: [132, 69, 21, 28, ["Companion · code beside the picture", "サブ画面・絵の横"]]
ja: ["チップコード", "カード、一覧、フォルダの英字や星はチップの情報です。", "該当のチップにコードを添えます。交換では両方のコードを確認します。", "入力機器でコードを変えたり、キーの枠を付けたりしません。", "小型カードは絵の下、横長のサブ画面では絵の横、フォルダではアイコンの下にコードを置きます。", "キー表示を出した静止画で英字や星を読みます。機器を替えても同じチップのコードが変わらないか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:02:00Z }
sources:
  - resource: docs/design/cards.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-lower.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-spares.png
  - resource: docs/screenshots/ui-custom.png
---

# Chip code

A letter or star belongs to the chip in the card, list or folder cell.

## Specs

In the compact card the code shares the strip below the art. The horizontal companion card places the code beside the picture. Folder cells show it below each icon.

## Do

Keep the code next to the correct copy. In Trade, read the code on each side before comparing the offer.

## Don’t

Don’t reformat the code when input changes or use a keycap around it.

## Accessibility

Read the letter or star on a still frame with all prompts visible. Switch devices and confirm the same chip still carries the same code.

## Related

See [Cards and previews](../cards.md) for behaviour and review checks. Compare [Key face](key-face.md).
