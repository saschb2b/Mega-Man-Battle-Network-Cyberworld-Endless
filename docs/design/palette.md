---
type: Color
title: "Colour by role"
description: "Choose ink by what it means against its field. The atlas reads the palette directly from the PET header."
tags: [design, pet, ui]
group: Foundations
symbols: ["look_screen", "look_window", "look_slot", "look_corners", "look_tag"]
stories: ["display", "route", "log", "emblem", "lower"]
site: {"story": "display", "label": ["Display", "画面"]}
ja: ["色の役割", "背景と情報の意味に合わせて色を決めます。色見本はゲームで使う定義から作っています。", "緑の土台に水色の枠を置き、紺色の上にリストを並べます。白い紙面には濃い文字を使います。ボタンの明るい縁と影で立体感を出し、説明欄は一段深い緑で囲みます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/fidelity.md
  - resource: src/gfx/pet_look.c
---

# Colour by role

Choose ink by what it means against its field. The atlas reads the palette directly from the PET header.

## Structure

Green holds the page together. Cyan frames a list on navy. A white sheet carries dark ink. Keep a light and a shaded edge on a raised control. Reserve the darker green inset for explanations.

## Behaviour

LOOK_GOLD marks focus and traces. LOOK_PANEL_GOLD highlights values and awards. LOOK_LABEL_GOLD belongs to labels in the second-screen family. LOOK_ADJUST marks a value that can change. Use LOOK_DIM for an unavailable row and LOOK_SPENT for something used.

## Review

Pair colour with a shape, a word or position. Compare a selected item with an owned one, an unavailable choice and a used chip. Add shared roles in pet_look.h. The atlas projects the literal values into tokens.

## Related

[The PET in motion](language.md) · [Lists and focus](lists.md) · [Cards and previews](cards.md) · [Second display](second-screen.md)
