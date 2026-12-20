---
type: Component
title: "Row cursor"
description: "The arrow points to the item that will respond to the next input."
tags: [design, pet, ui]
group: Atoms
symbols: ["look_cursor", "look_cursor_scaled"]
roles: ["LOOK_CURSOR_W", "LOOK_GOLD"]
contains: []
variants:
  audio: [9, 42, 13, 16, ["Ordinary row · Music", "通常の行・音楽"]]
  route: [5, 35, 13, 18, ["Linked path · Aquarium HP", "経路と連動・Aquarium HP"]]
  reroll: [80, 20, 15, 18, ["Inactive · question open", "非アクティブ・確認中"]]
  chip: [81, 36, 15, 17, ["Preview follows the row", "見本と連動"]]
  den: [167, 41, 16, 19, ["Action list · Team", "行動リスト・チーム"]]
  item: [13, 23, 16, 17, ["Original · KeyItem", "原作・キーアイテム"]]
  library: [90, 32, 15, 16, ["Numbered entry", "番号付きの項目"]]
  game: [8, 41, 13, 16, ["Child page · Controls", "子画面・操作設定"]]
  display: [9, 42, 13, 16, ["Display setting · Fullscreen", "画面設定・全画面"]]
  chip-pad: [81, 36, 15, 17, ["Controller · same row", "パッド・同じ行"]]
  program: [81, 53, 15, 17, ["Program · last row", "プログラム・最終行"]]
  gift: [81, 20, 15, 17, ["Memory · first row", "メモリ・先頭行"]]
  fork: [5, 61, 14, 17, ["Risk · two-line row", "危険・2行の項目"]]
  revisit: [5, 31, 14, 17, ["Revisit · first row", "再訪・先頭行"]]
  looks: [67, 37, 15, 17, ["Preset · Look", "プリセット・外見"]]
  missed: [5, 67, 14, 18, ["Inspectable · unavailable route", "確認のみ・進めないルート"]]
  spares: [91, 33, 14, 19, ["Chip offered for trade", "交換に出すチップ"]]
  request: [12, 26, 15, 19, ["Request · two lines", "依頼・2行"]]
  recording: [94, 82, 15, 16, ["Selected recording", "選択中の曲"]]
  lab: [6, 22, 15, 18, ["Lab · first enemy", "ラボ・最初の敵"]]
ja: ["行カーソル", "次の操作を受ける項目を矢印で指します。", "移動しても文字色を保ちます。ルートでは選択行を暗くし、経路と結びます。", "選択が別の行にあるとき、所持品に矢印を置きません。所持と選択を分けます。", "左端の余白で右に1、0、2ピクセルずらし、各位置を6フレーム保ちます。", "3つの姿勢で止めて、先頭の文字に触れず同じ行を指すか確認します。質問を開いたら回答に選択が移ることを見ます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T16:50:00Z }
sources:
  - resource: docs/design/lists.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-audio.png
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-den.png
  - resource: docs/screenshots/ui-item.png
  - resource: docs/screenshots/ui-library.png
  - resource: docs/screenshots/ui-game.png
  - resource: docs/screenshots/ui-display.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-program.png
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-fork.png
  - resource: docs/screenshots/ui-revisit.png
  - resource: docs/screenshots/ui-looks.png
  - resource: docs/screenshots/ui-missed.png
  - resource: docs/screenshots/ui-spares.png
  - resource: docs/screenshots/ui-request.png
  - resource: docs/screenshots/ui-recording.png
  - resource: docs/screenshots/ui-lab.png
---

# Row cursor

The arrow points to the item that will respond to the next input.

## Specs

The arrow sits in the row’s left gutter. The three horizontal offsets are +1, 0 and +2 pixels, held for six game frames each.

## Do

Keep the row text steady as the cursor moves. On ROUTE, darken the selected row to connect it to the path.

## Don’t

Don’t move the arrow to an owned item when focus is elsewhere. Keep ownership and selection separate.

## Accessibility

Pause all three poses. The point must stay on the same row, clear of its first letter. Open a question and check that focus is visible on the answer.

## Related

See [Lists and focus](../lists.md) for behaviour and review checks. Compare [Choice triangle](choice-marker.md).
