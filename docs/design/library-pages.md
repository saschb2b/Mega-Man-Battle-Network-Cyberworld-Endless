---
type: Screen
title: "PET collections"
description: "Browse chips, forms, colours and music with a distinct preview and a single active selection."
tags: [design, pet, ui]
group: Screens
symbols: ["pet_menu_frame", "library_draw_view", "forms_screen_draw", "looks_screen_draw", "jukebox_draw"]
stories: ["pet", "library", "forms", "swap", "looks", "jukebox", "recording"]
site: {"story": "library", "label": ["Library", "ライブラリ"]}
ja: ["PETのコレクション", "チップ、フォーム、カラー、曲ごとに見本を用意し、選択は一つに絞ります。", "PETは背景を暗くして2列で表示します。ライブラリにはカード、フォームには使用中と予備の一覧、カラーには見本、ジュークボックスには再生中の曲を添えます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/director/pet_menu_frame.c
  - resource: src/library/library_draw.c
  - resource: src/forms/forms_screen.c
  - resource: src/looks/looks_screen.c
  - resource: src/jukebox/jukebox.c
---

# PET collections

Browse chips, forms, colours and music with a distinct preview and a single active selection.

## Structure

Keep the two-column PET over its dimmed field. Library uses a card and rows. Forms pairs active and spare lists. Colours uses a live preview and swatches. Jukebox puts the current recording beside the list.

## Behaviour

Preserve the game’s menu beneath the additional entries. Library combines entries across games. Use the named page and its available arrows. A secondary control must not compete with the main cursor.

## Review

Turn a page at both ends, shift focus to an adjacent list and inspect an unowned item. Check wide labels with the preview moving.

## Related

[Cards and previews](cards.md) · [Lists and focus](lists.md) · [Original references](original.md)
