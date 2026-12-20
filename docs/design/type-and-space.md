---
type: Typography
title: "Type and spacing"
description: "Measure the actual letters and leave space for the longest value, binding and description."
tags: [design, pet, ui]
group: Foundations
symbols: ["look_caps", "look_caps_width", "look_title", "look_title_width", "look_text", "look_text_width", "look_text_cells", "look_wrapped", "look_wrapped_lines", "look_wrapped_from", "look_note", "look_rule"]
stories: ["log", "archive", "forms", "launcher", "display"]
roles: ["spacing"]
ja_rules: {"Usage": "ナビログでは等級と操作を両端に置き、間に残った幅を測って状態を収めます。", "Avoid": "文字数だけでは字幅や長いキー名を扱えません。実際に描く文字を表示と同じ関数で測ります。", "Accessibility": "原寸で最小のラベルを読み、一番長い訳文でも末尾の語、数値、操作名が同時に見えるか確認します。", "Behaviour": "内側の領域を基準に値と操作の幅を確保し、描画時の字幅で折り返します。LOOK_LINEとLOOK_NAV_LINEは別の行間です。高解像度でもタップ範囲の論理座標は同じです。", "Review": "原寸と実際の拡大表示を比べ、文字の下端や数値の間隔、斜線、折り返しによる余分な行、罫線と文字の重なりを確認します。"}
site: {"story": "log"}
ja: ["文字と余白", "実際の文字幅を測り、長い数値やキー名、説明文が収まる余白を取ります。", "画面名は太い大文字、小見出しは小さな大文字。文章は会話用、チップ名はバトル用の書体を使います。ROMを読み込む前は内蔵のドット文字で表示します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/fidelity.md
  - resource: src/gfx/pet_look.c
---

# Type and spacing

Measure the actual letters and leave space for the longest value, binding and description.

## Usage

Lay out a strip from both ends. In Navi Log, place the grade and the action, measure the space between them, then fit the status.

## Structure

Heavy capitals name a screen. Small capitals label it. Use the chat font for facts and sentences, and battle lettering for chip names. Before the ROM loads, use the built-in pixel font. Read dimensions from the returned inner rectangle.

## Avoid

Counting characters misses narrow letters and wide bindings. Measure the final text with the same helper that lays it out.

## Behaviour

Reserve the value and the bound action first. Wrap the remaining text using the same advances as drawing. LOOK_LINE and LOOK_NAV_LINE describe different baselines. At higher densities only stroke placement changes. Keep tap targets in logical pixels.

## Accessibility

Read the smallest label at native size, then try the longest translated line. Check that the last word, number and action are all visible together.

## Review

Compare the native view and the real display replay. Look for clipped descenders, crowded numbers, broken diagonals and an extra line after a wrap. Thin rules must leave the glyphs intact.

## Related

[Colour by role](palette.md) · [Navigator and information](navigator.md) · [Mapped actions](shortcuts.md)
