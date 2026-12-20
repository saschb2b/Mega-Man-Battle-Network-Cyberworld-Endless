---
type: Screen
title: "Second display"
description: "Use the companion display to explain the current selection on the primary screen."
tags: [design, pet, ui]
group: Screens
symbols: ["second_draw", "second_folder_draw", "second_battle_draw", "second_frame", "second_row"]
stories: ["lower", "custom", "folder"]
site: {"story": "lower", "label": ["Folder", "フォルダ"]}
ja: ["サブ画面", "メイン画面で選んでいるものをもう一つの画面で説明します。", "PETの枠に場所と所持情報を載せます。中身はメイン画面に合わせて変わり、選択中のものは両方の画面で同じ見せ方をします。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/second/second.c
  - resource: src/second/second_folder.c
  - resource: src/second/second_battle.c
  - resource: src/second/second_frame.c
---

# Second display

Use the companion display to explain the current selection on the primary screen.

## Structure

The PET frame holds place and resources. The body follows the player’s screen. Keep the selected object in the same visual language as the primary display.

## Behaviour

Show what the player can already inspect. Never reveal the next draw or a hidden enemy action. Use the shared label ink and the spent colour for a used chip. The lower display has its own surface.

## Review

Inspect the full lower frame alongside the primary selection. Check the card, slot and count positions. A primary-screen density change must leave this display intact.

## Related

[Colour by role](palette.md) · [Cards and previews](cards.md) · [PET collections](library-pages.md)
