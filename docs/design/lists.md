---
type: Component
title: "Lists and focus"
description: "Use one clear focus mark and make page and scroll boundaries visible."
tags: [design, pet, ui]
group: Components
symbols: ["look_window", "look_scroll", "look_cursor", "look_cursor_scaled", "look_choice", "look_pointer", "look_arrow", "look_vertical_arrow", "look_tabs", "look_pill", "look_button"]
stories: ["audio", "jukebox", "request", "archive", "route", "item"]
site: {"story": "audio", "label": ["Audio", "音声"]}
ja: ["リストとカーソル", "いま選んでいる項目と、先に続くページや行を見分けられるようにします。", "水色の枠に主なリストを一つ置き、長いときは右端にスクロールバーを出します。オレンジの矢印は行、緑の三角は質問の答えを指します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/gfx/pet_look.c
---

# Lists and focus

Use one clear focus mark and make page and scroll boundaries visible.

## Structure

Place one primary list in the cyan window. Reserve the right track if rows run on. Use the orange arrow for a row, page arrows for directions, the green triangle for a choice and the bright button for the one action.

## Behaviour

Ordinary rows retain their ink under the arrow. ROUTE darkens a row to connect it to its lit path. A pill is a pressable option. When focus moves to another control, quiet the old cursor. An unavailable direction loses its arrow.

## Review

The standard cursor steps right one pixel, returns, then moves two pixels right, six frames per pose. Sample all three. Check the first and last row, the first scroll and the return from a child.

## Related

[Frames and title bands](frames.md) · [Confirm in place](confirmation.md) · [Route selection](routes.md)
