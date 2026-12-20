---
type: Typography
title: "Type and spacing"
description: "Measure the actual letters and leave space for the longest value, binding and description."
tags: [design, pet, ui]
group: Foundations
symbols: ["look_caps", "look_caps_width", "look_title", "look_title_width", "look_text", "look_text_width", "look_text_cells", "look_wrapped", "look_wrapped_lines", "look_wrapped_from", "look_note", "look_rule"]
stories: ["log", "archive", "forms", "launcher", "display"]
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

## Structure

Heavy capitals name a screen. Small capitals label it. Use the chat font for facts and sentences, and battle lettering for chip names. Before the ROM loads, use the built-in pixel font. Read dimensions from the returned inner rectangle.

## Behaviour

Reserve the value and the bound action first. Wrap the remaining text using the same advances as drawing. LOOK_LINE and LOOK_NAV_LINE describe different baselines. At higher densities only stroke placement changes. Keep tap targets in logical pixels.

## Review

Compare the native view and the real display replay. Look for clipped descenders, crowded numbers, broken diagonals and an extra line after a wrap. Thin rules must leave the glyphs intact.

## Related

[Colour by role](palette.md) · [Navigator and information](navigator.md) · [Mapped actions](shortcuts.md)
