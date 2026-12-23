---
type: Component
title: "Count"
description: "A compact number gives the total or remaining amount for the object beside it."
tags: [design, pet, ui]
group: Atoms
symbols: ["look_box", "look_band_space", "look_slot"]
roles: ["LOOK_BAND_H", "LOOK_NAVY_LO", "LOOK_TEXT", "LOOK_PANEL_GOLD"]
contains: []
variants:
  log: [76, 0, 57, 15, ["Collection · 0 of 82", "コレクション・82個中0個"]]
  library: [175, 17, 51, 15, ["Page · 12 of 200", "ページ・200個中12個"]]
  program: [203, 77, 30, 17, ["Rerolls remaining", "引き直しの残り"]]
  map: [183, 20, 45, 18, ["Map objective", "マップの目標"]]
  lower: [9, 162, 150, 20, ["Folder limits", "フォルダの上限"]]
  chip: [204, 77, 29, 17, ["One reroll left", "引き直し残り1回"]]
  chip-pad: [204, 77, 29, 17, ["Controller · one use left", "パッド・残り1回"]]
  gift: [204, 77, 29, 17, ["Memory · remaining reroll", "メモリ・残り回数"]]
  reroll: [204, 77, 29, 17, ["Uses before confirming", "決定前の回数"]]
  result: [5, 91, 80, 25, ["Layers reached", "到達階層"]]
  vault: [124, 105, 109, 13, ["Library requirement · 12 of 30", "必要な収集数・30個中12個"]]
  lab: [84, 138, 33, 20, ["Placed enemies · 0 of 4", "配置した敵・4体中0体"]]
ja: ["カウンター", "対象のそばに合計や残りの数を小さく示します。", "対象の近くに数を置き、最も幅の広い値を確保してから隣の語を入れます。", "数が増えても見出しの斜線にかかったり操作表示を押し出したりしないようにします。", "現在数、区切り、合計を一つの欄に収めます。ナビログでは全体と現在のページの数を分けます。", "ナビログの2つの数を白黒で読み、桁が増えてもページと全体のどちらの数か判別できるか確認します。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T07:14:05Z }
sources:
  - resource: docs/design/frames.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-library.png
  - resource: docs/screenshots/ui-program.png
  - resource: docs/screenshots/ui-map.png
  - resource: docs/screenshots/ui-lower.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-result.png
  - resource: docs/screenshots/ui-vault.png
  - resource: docs/screenshots/ui-lab.png
---

# Count

A compact number gives the total or remaining amount for the object beside it.

## Specs

Reserve one field for the current number, separator and total. Navi Log keeps separate counters for the whole collection and the current page.

## Do

Keep each total next to its subject. Reserve the widest value before placing a neighbouring label.

## Don’t

Don’t let a growing count run into the title stripes or push a shortcut off the page.

## Accessibility

Read both counters on Navi Log without using colour. Verify which total belongs to the page and which belongs to the collection as the digits grow.

## Related

See [Frames and title bands](../frames.md) for behaviour and review checks. Compare [Value arrows](value-arrows.md).
