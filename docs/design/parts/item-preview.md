---
type: Component
title: "Item preview"
description: "The preview shows what the selected entry would give the player."
tags: [design, pet, ui]
group: Components
symbols: ["look_card", "library_card_compact", "library_card_face", "emblem_card"]
roles: ["LOOK_CARD_GREY", "LOOK_CARD_DARK", "LOOK_CARD_FOOT", "LOOK_SLOT"]
contains: ["chip-card", "emblem-slot"]
variants:
  chip: [5, 15, 71, 80, ["Compact card · code and power", "小型カード・コードと威力"]]
  program: [5, 15, 71, 80, ["Program · occupied cells", "プログラム・占有マス"]]
  gift: [5, 15, 71, 80, ["Memory · HP increase", "メモリ・HP増加"]]
  library: [6, 16, 81, 138, ["Full card · description below", "全体カード・説明付き"]]
  chip-pad: [5, 15, 71, 80, ["Controller · chip code unchanged", "パッド・コードは同じ"]]
  trade: [9, 16, 222, 80, ["Exchange · paired cards", "交換・2枚のカード"]]
  reroll: [5, 15, 71, 80, ["Keep the original during confirmation", "確認中も元の見本を残す"]]
  log: [5, 15, 71, 78, ["Emblem beside the collection", "一覧の隣のエンブレム"]]
  spares: [6, 16, 86, 136, ["Trade list · description on the card", "交換リスト・説明あり"]]
ja: ["アイテムの見本", "選択中の項目で何を得られるかを見せます。", "対象に合わせてチップのコード、プログラムの占有マス、メモリの増加量を見せます。", "無関係な物にチップの枠を使ったり、選択より1行遅れて見本を替えたりしません。", "ギフトは左の68×78を使い、メモリは増加量、プログラムは形、チップは小型カードを示します。ナビログのエンブレムには番号と等級があります。", "種類の違う項目を素早く移動し、止めて絵、名前、説明を比べます。色がなくても形や言葉で種類を判別できるか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T16:50:00Z }
sources:
  - resource: docs/design/cards.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-program.png
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-library.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-spares.png
---

# Item preview

The preview shows what the selected entry would give the player.

## Specs

Dive Gift uses a 68 × 78 preview at the left. Memory shows the increase, a program shows its shape and a chip uses its compact card. The Navi Log Emblem uses its own number and grade.

## Do

Choose the visual for the object. Preserve the chip code, the program’s occupied cells or the memory increase.

## Don’t

Don’t reuse a chip frame for an unrelated object or let the preview lag one row behind the cursor.

## Accessibility

Move quickly between different kinds of item. Stop and compare the picture, selected name and text. Make sure a shape or word identifies the kind without colour.

## Related

See [Cards and previews](../cards.md) for behaviour and review checks. Compare [List window](list-window.md).
