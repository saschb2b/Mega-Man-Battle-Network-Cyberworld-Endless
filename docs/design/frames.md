---
type: Component
title: "Frames and title bands"
description: "Name one screen once and keep the diagonal title stripes clear."
tags: [design, pet, ui]
group: Components
symbols: ["look_screen", "look_band", "look_band_space", "look_stripes", "look_band_note", "look_box", "look_box_field", "look_panel", "look_slot", "pet_panel_draw"]
stories: ["display", "setup", "log", "map", "jukebox"]
roles: ["LOOK_BAND", "LOOK_BAND_H", "LOOK_RAIL", "LOOK_GREEN", "LOOK_METAL", "LOOK_BOX_BAND", "LOOK_FADE_IN"]
ja_rules: {"Usage": "場所が変われば見出しも変えます。準備画面では画面名を固定し、実行、ヘルプ、追加要素の中身を切り替えます。", "Avoid": "斜線に操作を重ねると見出しの境界が消えます。本文中の該当する操作のそばに置きます。", "Accessibility": "色に頼らず画面名とタブを確認し、背面の停止したフィールドを操作対象と間違えないか見ます。", "Behaviour": "画像や値はスロット、説明は平らなパネル、小さな欄は細い枠に入れます。ショートカットは本文の操作のそばに置き、描画とタップ判定に同じ内枠を使います。", "Review": "長い見出しと最大の数を並べ、原寸で斜線が2本見えるか、フィールドの上でフェードがどう見えるか確認します。"}
states: [[["Switch tab", "タブ切替"], ["Keep the screen name. Replace the body.", "画面名を残し、中身を入れ替えます。"]], [["Open child", "子画面"], ["Give the child the whole heading.", "子画面の名前に切り替えます。"]], [["Field panel", "パネル"], ["Dim the field behind the foreground task.", "操作するパネルの背後を暗くします。"]]]
site: {"story": "setup", "label": ["Setup", "準備"]}
ja: ["フレームと見出し", "画面名は一度だけ表示し、見出しの斜線に文字を重ねません。", "左右のレールと上の帯で画面を囲みます。数値は斜線が始まる前に収め、変動するスコアの幅を空けておきます。フィールドでパネルを開くと背景が暗くなります。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/fidelity.md
  - resource: src/gfx/pet_look.c
  - resource: src/core/pet_panel.h
---

# Frames and title bands

Name one screen once and keep the diagonal title stripes clear.

## Usage

Use the title band for a change of place. On Setup the screen name stays fixed while Run, Help and Extras switch the contents underneath.

## Structure

Use the rails and band around the body. A count fits beside the title only before the stripes. Reserve live score width. Open a child page under its own heading. On the field, dim the paused game behind a PET panel.

## Avoid

A shortcut over the diagonal stripes hides the end of the heading. Put it beside the action in the body.

## Behaviour

A slot contains an image or value. A flat panel explains. Use a slim box for a compact field. A shortcut belongs beside the action in the body. Use the same inner bounds for drawing and hit testing.

## Accessibility

Read the page name and active tab without using colour. Check that the paused field behind a panel cannot be mistaken for an active control.

## Review

Check a long heading with the largest count. At native size the two stripes should still read as stripes. Check the fade with the field behind it.

## Related

[Lists and focus](lists.md) · [Mapped actions](shortcuts.md) · [Type and spacing](type-and-space.md)
