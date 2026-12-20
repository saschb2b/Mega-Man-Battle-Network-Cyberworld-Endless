---
type: Component
title: "Companion detail"
description: "The lower panel expands the item or person already selected on the main screen."
tags: [design, pet, ui]
group: Components
symbols: ["second_chip_card", "second_library_card", "second_program_shape", "second_row", "second_wrapped"]
roles: ["LOOK_LABEL_GOLD", "LOOK_NAVY", "LOOK_TEXT", "LOOK_SPENT"]
contains: ["chip-code"]
variants:
  custom: [8, 47, 303, 106, ["Battle · selected chip", "バトル・選択中のチップ"]]
  second-library: [56, 310, 304, 168, ["Library · codes and copies", "ライブラリ・コードと所持数"]]
  second-navicust: [56, 310, 304, 102, ["NaviCust · shape and effect", "ナビカス・形と効果"]]
  second-mail: [56, 310, 304, 107, ["Mail · sender and subject", "メール・送信者と件名"]]
  second-status: [56, 310, 304, 107, ["Status · face and run statistics", "ステータス・顔と周回の情報"]]
  second-town: [56, 310, 304, 107, ["Home · next step", "自宅・次の行動"]]
  second-shop: [56, 310, 304, 132, ["Shop · item and owned copies", "ショップ・品物と所持数"]]
  lower: [9, 47, 301, 135, ["Folder · codes and totals", "フォルダ・コードと集計"]]
ja: ["サブ画面の詳細", "メイン画面で選んだ品物や人物の詳細を下の画面に出します。", "チップは横長カード、プログラムは形のマス、送信者と能力値は見出し付きの行で示します。", "次のドローは伏せ、未確認カードの場所も確保し、補足の行を固定します。", "横長のチップカードは高さ100ピクセルです。プログラムは8ピクセルのマスを縦横7個並べ、補足行は18ピクセルずつ送ります。", "名前とコードで上の選択と下のカードを照合します。最終行を読み、フォルダとパックの数を区別できるか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:02:00Z }
sources:
  - resource: docs/design/second-screen.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-custom.png
  - resource: docs/screenshots/second-library.png
  - resource: docs/screenshots/second-navicust.png
  - resource: docs/screenshots/second-mail.png
  - resource: docs/screenshots/second-status.png
  - resource: docs/screenshots/second-town.png
  - resource: docs/screenshots/second-shop.png
  - resource: docs/screenshots/ui-lower.png
---

# Companion detail

The lower panel expands the item or person already selected on the main screen.

## Specs

A horizontal chip card uses a 100-pixel block. Programs use a 7 × 7 grid of 8-pixel cells. Supporting rows use an 18-pixel step.

## Do

Use a wide card for a chip, a grid for a program and labelled rows for a sender or a character’s stats.

## Don’t

Don’t reveal a future draw or collapse an unknown card’s space. Keep the supporting rows steady.

## Accessibility

Match the top selection to the lower card using the name and code. Check the last description line and distinguish counts in the folder from copies in the pack.

## Related

See [Second display](../second-screen.md) for behaviour and review checks. Compare [Chip card](chip-card.md).
