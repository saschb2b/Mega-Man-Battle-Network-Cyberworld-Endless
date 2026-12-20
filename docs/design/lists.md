---
type: Component
title: "Lists and focus"
description: "Use one clear focus mark and make page and scroll boundaries visible."
tags: [design, pet, ui]
group: Components
symbols: ["look_window", "look_scroll", "look_cursor", "look_cursor_scaled", "look_choice", "look_pointer", "look_arrow", "look_vertical_arrow", "look_tabs", "look_pill", "look_button", "director_draw_fork"]
stories: ["audio", "jukebox", "request", "archive", "route", "item"]
roles: ["LOOK_FRAME", "LOOK_FRAME_BAR", "LOOK_NAVY", "LOOK_TEXT", "LOOK_CURSOR_W", "LOOK_CHOICE_W", "LOOK_ARROW_W", "LOOK_PILL_H"]
ja_rules: {"Usage": "項目は行、値の調整は左右の小さな矢印で示します。音声設定では行の矢印が音楽を選び、10の両脇の印が音量調整を示します。", "Avoid": "質問中に行の矢印も目立つと、どちらも操作できるように見えます。回答中は三角を優先します。", "Accessibility": "動きを止めて矢印を追います。パッドで両端へ移動し、操作音がなくても進める方向が分かるか確認します。", "Behaviour": "通常の行は文字色を保ちます。ルートでは選択行を暗くして光る経路に結びます。押せる項目にはボタンを使います。移動前のカーソルを弱め、進めない方向の矢印は消します。", "Review": "標準のカーソルは右へ1ピクセル、元の位置、右へ2ピクセルと6フレームずつ動きます。3つの姿勢、先頭と末尾、初回のスクロール、子画面からの復帰を確認します。"}
states: [[["Browse", "移動"], ["The row arrow moves. Its explanation follows.", "行の矢印と説明が一緒に変わります。"]], [["Scroll", "スクロール"], ["Keep the selected row visible and move the thumb.", "選択行を残し、つまみを動かします。"]], [["At a limit", "端"], ["Remove the unavailable direction mark.", "進めない方向の印を消します。"]], [["Question open", "確認中"], ["The triangle identifies the active answer.", "三角が現在の答えを示します。"]]]
site: {"story": "audio", "label": ["Audio", "音声"]}
ja: ["リストとカーソル", "いま選んでいる項目と、先に続くページや行を見分けられるようにします。", "水色の枠に主なリストを一つ置き、長いときは右端にスクロールバーを出します。オレンジの矢印は行、緑の三角は質問の答えを指します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/gfx/pet_look.c
  - resource: src/director/fork_panel_draw.c
---

# Lists and focus

Use one clear focus mark and make page and scroll boundaries visible.

## Usage

Use a row for an item and small side arrows for a value. In Audio, the arrow selects Music and the pointers beside 10 adjust its volume.

## Structure

Place one primary list in the cyan window. Reserve the right track if rows run on. Use the orange arrow for a row, page arrows for directions, the green triangle for a choice and the bright button for the one action.

## Avoid

Leaving the row arrow bright behind a Yes or No question suggests two live controls. Give the triangle priority until the question closes.

## Behaviour

Ordinary rows retain their ink under the arrow. ROUTE darkens a row to connect it to its lit path. A pill is a pressable option. When focus moves to another control, quiet the old cursor. An unavailable direction loses its arrow.

## Accessibility

Follow the arrow with the animation paused. Move to each end with a pad and check which directions are still available without relying on the sound of a key press.

## Review

The standard cursor steps right one pixel, returns, then moves two pixels right, six frames per pose. Sample all three. Check the first and last row, the first scroll and the return from a child.

## Related

[Frames and title bands](frames.md) · [Confirm in place](confirmation.md) · [Route selection](routes.md)
