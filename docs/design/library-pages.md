---
type: Screen
title: "PET collections"
description: "Browse chips, forms, colours and music with a distinct preview and a single active selection."
tags: [design, pet, ui]
group: Screens
symbols: ["pet_menu_frame", "library_draw_view", "forms_screen_draw", "looks_screen_draw", "jukebox_draw", "look_window"]
stories: ["pet", "library", "forms", "swap", "looks", "jukebox", "recording"]
roles: ["LOOK_CARD_GREY", "LOOK_CARD_FOOT", "LOOK_FRAME_BAR", "LOOK_CURSOR_W", "LOOK_ARROW_W"]
ja_rules: {"Usage": "項目を比べるときはリストに見本を添えます。ライブラリでは番号の行を追ってもカードが見えます。", "Avoid": "未確認の枠に実物を描くと収集済みに見えます。番号と未確認の印を保ちます。", "Accessibility": "見本の隣で番号と名前を読みます。パッドで最終行とページの両端へ移り、つまみや矢印の表示が合うか確認します。", "Behaviour": "追加項目の下に原作のメニューを保ち、ライブラリは作品をまたいでまとめます。ページ名と移動できる方向を示し、補助操作と主カーソルを競わせません。", "Review": "ページの両端で切替を試し、隣のリストへ移り、未所持の項目を見ます。見本が動く間も長いラベルを確認します。"}
site: {"story": "library", "label": ["Library", "ライブラリ"], "also": {"recording": ["Jukebox", "ジュークボックス"]}}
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

## Usage

Pair a list with a preview when the player is comparing entries. The Library keeps the card in view while the player scans the numbered rows.

## Structure

Keep the two-column PET over its dimmed field. Library uses a card and rows. Forms pairs active and spare lists. Colours uses a live preview and swatches. Jukebox puts the current recording beside the list.

## Avoid

Filling unknown slots with a real chip makes the collection look more complete than it is. Preserve each number and its unknown mark.

## Behaviour

Preserve the game’s menu beneath the additional entries. Library combines entries across games. Use the named page and its available arrows. A secondary control must not compete with the main cursor.

## Accessibility

Read the item number and title beside the preview. Reach the final row and each page edge using a pad. Check that the scroll thumb and available arrows agree.

## Review

Turn a page at both ends, shift focus to an adjacent list and inspect an unowned item. Check wide labels with the preview moving.

## Related

[Cards and previews](cards.md) · [Lists and focus](lists.md) · [Original references](original.md)
