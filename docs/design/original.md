---
type: Guideline
title: "Original references"
description: "Compare our pages with the original screens that established the PET language."
tags: [design, pet, ui]
group: Screens
symbols: ["look_screen", "look_navigator", "pet_menu_frame", "library_draw"]
stories: ["item", "mail", "status", "folder", "pet", "library"]
site: {"story": "item", "label": ["Key items", "だいじなもの"]}
ja: ["原作の画面", "PETのデザインの原点となった画面と、新しく作った画面を比べます。", "一覧と説明欄はだいじなもの、話し手はメール、数値欄はステータス、持ち物はチップフォルダを参考にしています。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/fidelity.md
  - resource: src/gfx/pet_look.c
  - resource: src/director/pet_menu_frame.c
  - resource: src/library/library.c
---

# Original references

Compare our pages with the original screens that established the PET language.

## Structure

Use KeyItem for a list and information page, E-Mail for a speaker, STATUS for a slot and ChipFolder for the treatment of owned objects. The final two examples show our menu and combined Library.

## Behaviour

Drive the original game when it already owns a screen or dialogue. Our additions compose the measured pieces. Preserve the two documented menu exceptions and keep game art in the player’s own installation.

## Review

Compare matched full frames. Retain the context around the part under review. Do not extract portraits, font sheets or other assets for examples.

## Related

[The PET in motion](language.md) · [Lists and focus](lists.md) · [PET collections](library-pages.md)
