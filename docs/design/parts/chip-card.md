---
type: Component
title: "Chip card"
description: "The card ties the chip picture to its code, element and power."
tags: [design, pet, ui]
group: Components
symbols: ["look_card", "library_card_compact", "library_card_face", "library_card_blank"]
roles: ["LOOK_CARD_GREY", "LOOK_CARD_DARK", "LOOK_CARD_INK", "LOOK_CARD_FOOT"]
contains: ["chip-code"]
variants:
  library: [6, 16, 81, 138, ["Library · description and contacts", "ライブラリ・説明と端子"]]
  chip: [6, 15, 69, 80, ["Compact · description below", "小型・説明は下段"]]
  trade: [9, 16, 222, 80, ["Trade · offer and return", "交換・渡すものと受け取るもの"]]
  chip-pad: [6, 15, 69, 80, ["Controller · same card", "パッド・同じカード"]]
  spares: [6, 16, 86, 136, ["Spare chip · full card", "余ったチップ・全体カード"]]
  custom: [9, 50, 300, 102, ["Second display · horizontal card", "サブ画面・横長のカード"]]
  second-library: [56, 310, 304, 107, ["Companion · codes and description", "サブ画面・コードと説明"]]
ja: ["チップカード", "チップの絵をコード、属性、威力と結びます。", "閲覧には説明付き、ナビが説明するときは小型、交換では対等な2枚を使います。", "入力機器でチップコードを変えず、エンブレムにチップの能力値を付けません。", "絵、コード、属性、威力が基本です。威力はBN6のカードと同じく、数字、???、または空欄です。全体カードは説明と金の端子を加え、小型ギフトは説明をナビに移します。", "原寸で交換の両カードを比べます。絵が似ていても、名前とコードを下の質問と照合できるか確認します。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T20:52:14Z }
sources:
  - resource: docs/design/cards.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-library.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-spares.png
  - resource: docs/screenshots/ui-custom.png
  - resource: docs/screenshots/second-library.png
---

# Chip card

The card ties the chip picture to its code, element and power.

## Specs

The picture, code, element and power form the identity block. The power is the one BN6's own card shows: [a number, `???` or nothing](../../multirom/chips-code.md#a-chips-power-on-a-card). The full card adds a description and gold contacts. A compact gift moves the explanation to the Navigator.

## Do

Choose a full card for browsing, a compact card when the Navigator carries the explanation, and equal cards for an exchange.

## Don’t

Don’t change the chip code with the input device or give an Emblem the statistics of a battle chip.

## Accessibility

Compare both cards in Trade at native size. Match each name and code to the question below, even when both chip pictures look similar.

## Related

See [Cards and previews](../cards.md) for behaviour and review checks. Compare [Chip code](chip-code.md).
