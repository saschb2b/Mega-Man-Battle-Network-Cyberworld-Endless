---
type: Component
title: "List window"
description: "A cyan frame groups the rows that share one selection."
tags: [design, pet, ui]
group: Components
symbols: ["look_window", "look_scroll", "look_cursor"]
roles: ["LOOK_EDGE", "LOOK_NAVY", "LOOK_TEXT", "LOOK_FRAME", "LOOK_FRAME_BAR"]
contains: ["selection-row", "row-cursor", "count"]
variants:
  audio: [6, 37, 228, 52, ["Fixed rows · settings", "固定行・設定"]]
  library: [86, 15, 150, 140, ["Scrolling rows · Library", "スクロール・ライブラリ"]]
  fork: [5, 15, 230, 78, ["Two lines per destination", "1項目2行・行き先"]]
  gift: [77, 15, 158, 62, ["Compact · beside a preview", "見本の隣の小型リスト"]]
  item: [5, 15, 230, 81, ["Original · two columns", "原作・2列"]]
  game: [6, 37, 228, 52, ["Child page and values", "子画面と数値"]]
  display: [6, 37, 228, 52, ["Settings with preview", "見本付きの設定"]]
  setup: [6, 37, 228, 66, ["Rows and a single action", "行と一つの操作"]]
  chip: [77, 15, 158, 62, ["Current chip", "選んだチップ"]]
  chip-pad: [77, 15, 158, 62, ["Controller · current chip", "パッド・チップ"]]
  program: [77, 15, 158, 62, ["Current program", "選んだプログラム"]]
  reroll: [77, 15, 158, 62, ["Inactive during confirmation", "確認中のリスト"]]
  revisit: [5, 15, 230, 78, ["Revisit list with cost", "費用と再訪リスト"]]
  route: [5, 15, 230, 78, ["Next act with linked path", "経路と連動する次の章"]]
  missed: [5, 15, 230, 78, ["Third row · sealed route", "3行目・封じられた道"]]
  lab: [4, 20, 112, 86, ["Lab · short list", "ラボ・短い一覧"]]
  recording: [88, 16, 146, 139, ["Music · scrollable recordings", "音楽・スクロールする曲目"]]
  request: [6, 15, 228, 78, ["Requests · objective and reward", "依頼・目標と報酬"]]
  spares: [92, 16, 142, 134, ["Trade · spare chips", "交換・余ったチップ"]]
  defaults: [6, 37, 228, 52, ["Reset · keep current values visible", "初期化・現在の値を残す"]]
ja: ["リスト枠", "同じ選択操作で移動する行を水色の枠にまとめます。", "内枠に行を収め、画面外に続く場合は右端にスクロール用の幅を取ります。", "説明までリストの枠で囲みません。選択中の項目の説明は説明欄に置きます。", "枠と任意の見出しを除いた内側が行の領域です。スクロール欄があれば右の余白を増やします。", "先頭、最初のスクロール、末尾を試します。選択行全体が見え、子画面から想定の位置に戻るか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T16:50:00Z }
sources:
  - resource: docs/design/lists.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-audio.png
  - resource: docs/screenshots/ui-library.png
  - resource: docs/screenshots/ui-fork.png
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-item.png
  - resource: docs/screenshots/ui-game.png
  - resource: docs/screenshots/ui-display.png
  - resource: docs/screenshots/ui-setup.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-program.png
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-revisit.png
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-missed.png
  - resource: docs/screenshots/ui-lab.png
  - resource: docs/screenshots/ui-recording.png
  - resource: docs/screenshots/ui-request.png
  - resource: docs/screenshots/ui-spares.png
  - resource: docs/screenshots/ui-defaults.png
---

# List window

A cyan frame groups the rows that share one selection.

## Specs

The window returns the row area after subtracting its border and optional heading. The right inset grows when the scroll track is present.

## Do

Use the returned inner rectangle for the rows. Reserve a right track when more rows exist below the window.

## Don’t

Don’t frame every explanation as another list. Put the selected item’s description in the information area.

## Accessibility

Visit the first row, the first scroll and the last row. Check that the selected item stays fully visible and that a return from a child restores the expected row.

## Related

See [Lists and focus](../lists.md) for behaviour and review checks. Compare [Information box](information-box.md).
