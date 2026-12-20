---
type: Component
title: "Selection row"
description: "A row can have focus even when its action is unavailable."
tags: [design, pet, ui]
group: Components
symbols: ["look_cursor", "look_cursor_scaled", "look_window"]
roles: ["LOOK_CURSOR_W", "LOOK_TEXT", "LOOK_DIM", "LOOK_NAVY_LO"]
contains: ["row-cursor"]
variants:
  route: [6, 30, 225, 28, ["Available · current destination", "移動可能・行き先"]]
  missed: [6, 68, 225, 21, ["Inspectable · Signal lost", "確認のみ・信号消失"]]
  reroll: [79, 19, 152, 19, ["Inactive · answer below has focus", "非アクティブ・下の回答を選択中"]]
  gift: [79, 19, 152, 19, ["Ready · first gift", "選択可能・最初の候補"]]
  fork: [6, 54, 225, 34, ["Two lines · cost and consequence", "2行・費用と結果"]]
  request: [10, 20, 218, 24, ["Objective with payment", "目的と報酬"]]
  library: [89, 32, 135, 16, ["Collection entry · name and code", "一覧・名前とコード"]]
ja: ["選択行", "実行できない項目にも説明を読むために選択が移る場合があります。", "名前、利用可否、結果を一緒に見せます。途絶えた道も矢印で指して理由を読めます。", "カーソルがあるだけで決定できると判断しません。質問に移ったら元の矢印を弱めます。", "名前と必要な説明を行に置き、右端に費用や状態を置きます。進めない道も選択中の矢印と不可の説明を同時に示します。", "信号消失に移り、閉じた理由を読んで別の行に移れ、進める未知の道と区別できるか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:02:00Z }
sources:
  - resource: docs/design/lists.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-missed.png
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-fork.png
  - resource: docs/screenshots/ui-request.png
  - resource: docs/screenshots/ui-library.png
---

# Selection row

A row can have focus even when its action is unavailable.

## Specs

A name and optional fact occupy the row. The right edge holds cost or status. A focused lost route keeps the arrow but retains its unavailable text.

## Do

Keep the name, availability and consequence together. A lost signal can explain a closed way while the arrow still points at it.

## Don’t

Don’t infer that a row can be accepted just because it has the cursor. Quiet the old arrow when a question takes focus.

## Accessibility

Move focus to Signal lost. Check that the player can read why the way is closed, leave the row and distinguish it from an unknown but usable route.

## Related

See [Lists and focus](../lists.md) for behaviour and review checks. Compare [Row cursor](row-cursor.md).
