---
type: Component
title: "Setting row"
description: "A label at the left pairs with a value, a swatch or a way into another page."
tags: [design, pet, ui]
group: Components
symbols: ["options_draw", "title_setup_draw", "looks_screen_draw", "look_pointer"]
roles: ["LOOK_ADJUST", "LOOK_DIM", "LOOK_TEXT", "LOOK_CURSOR_W"]
contains: ["row-cursor", "value-arrows"]
variants:
  game: [10, 41, 210, 30, ["Controls opens a page · Fast forward adjusts", "操作設定は別画面・早送りは調整"]]
  setup: [10, 53, 210, 17, ["Setup · change the level", "準備・レベルを変更"]]
  looks: [66, 38, 79, 63, ["Colours · preset and channel swatches", "カラー・外見と色見本"]]
  audio: [9, 41, 211, 17, ["Sound · numeric adjustment", "音声・数値調整"]]
  display: [9, 41, 211, 17, ["Display · switch a setting", "画面・設定切替"]]
  records: [10, 60, 220, 44, ["Reference · read-only loadout", "参照・変更できない構成"]]
ja: ["設定行", "左の名前に、値、色見本、別画面への入口を組み合わせます。", "その場で変更する値は左右の印で挟みます。操作設定では編集画面を開く矢印を一つ置きます。", "閲覧専用の数値を矢印で挟みません。記録は終わった周回の情報です。", "設定では行を13ピクセルずつ送ります。左端の矢印の後に名前、右側には値と左右の印、または進む印を1つ置きます。", "最長の値で消音して移動し、子画面、閲覧専用、変更可能な項目が見分けられるか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/settings.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-game.png
  - resource: docs/screenshots/ui-setup.png
  - resource: docs/screenshots/ui-looks.png
  - resource: docs/screenshots/ui-audio.png
  - resource: docs/screenshots/ui-display.png
  - resource: docs/screenshots/ui-records.png
---

# Setting row

A label at the left pairs with a value, a swatch or a way into another page.

## Specs

Options uses a 13-pixel row step. The label starts after the cursor gutter. The right edge holds either a measured value with paired pointers or a single chevron.

## Do

For a change in place, bracket the measured value. For Controls, leave room for the single chevron that opens the editor.

## Don’t

Don’t give a read-only summary adjustment arrows. A value on Records describes a completed run.

## Accessibility

Use the longest value and navigate without sound. Check that a child page, a read-only summary and a value that can change remain distinguishable.

## Related

See [Setup and settings](../settings.md) for behaviour and review checks. Compare [Value arrows](value-arrows.md).
