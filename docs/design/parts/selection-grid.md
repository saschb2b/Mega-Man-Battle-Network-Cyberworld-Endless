---
type: Component
title: "Selection grid"
description: "Cells share a window and a single selection that drives the preview and description."
tags: [design, pet, ui]
group: Components
symbols: ["navi_log_draw", "emblem_slot"]
roles: ["LOOK_NAVY", "LOOK_GOLD", "LOOK_FRAME"]
contains: ["emblem-slot", "count"]
variants:
  log: [75, 15, 158, 78, ["Navi Log · framed grid, page and count", "ナビログ・枠とページと数"]]
  log-later: [75, 15, 158, 78, ["A finished page · another has something new", "達成したページ・別のページに新着"]]
  looks: [150, 17, 84, 99, ["Colours · swatches in the same window family", "カラー・同じ枠の色見本"]]
ja: ["選択グリッド", "マスを一つの枠にまとめ、選択に合わせて見本と説明を変えます。", "共通の枠に一覧を入れます。ナビログでは移動や別のマスのタップで見本が変わり、選択中のマスをタップすると操作します。", "各マスを別のウィンドウにせず、カラーの一覧に移ったら元の行カーソルを弱めます。", "ナビログは158×78の枠に2行を入れ、13ピクセルの帯にページと数を置きます。各行の幅をマスで分けます。下の枠にページごとの5×3の印を並べ、開いているページは幅を10にします。", "短い行の末尾まで方向入力で移動します。別のマスを1回タップし、カードと説明が同時に替わるか見ます。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T07:14:05Z }
sources:
  - resource: docs/design/progress.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-log-later.png
  - resource: docs/screenshots/ui-looks.png
---

# Selection grid

Cells share a window and a single selection that drives the preview and description.

## Specs

Navi Log fits two rows inside one 158 × 78 window. A 13-pixel header carries the page and its total. Cells divide the available width of each row. Marks of 5 × 3 for the pages sit on the lower frame, the open page’s 10 wide.

## Do

Put the grid inside the existing window. In Navi Log, moving or tapping another cell previews it. A tap on the focused cell acts on it.

## Don’t

Don’t give each cell a separate window or leave the list cursor bright while the Colours grid has focus.

## Accessibility

Reach every cell by direction alone, including the last cell of a short row. Tap a different cell once to inspect it. Check the card and description update together.

## Related

See [Navi Log and Request BBS](../progress.md) for behaviour and review checks. Compare [Emblem slot](emblem-slot.md).
