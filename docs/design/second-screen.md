---
type: Screen
title: "Second display"
description: "Use the companion display to explain the current selection on the primary screen."
tags: [design, pet, ui]
group: Screens
symbols: ["second_draw", "second_folder_draw", "second_battle_draw", "second_frame", "second_row", "second_slot", "second_stripes", "second_wrapped", "second_chip_card", "second_library_card", "second_program_shape", "second_color_swatch", "second_status_draw", "second_library_draw", "second_forms_draw", "second_frame_body", "second_frame_rest"]
stories: ["lower", "custom", "folder"]
roles: ["LOOK_LABEL_GOLD", "LOOK_SPENT", "LOOK_SLOT_EDGE", "LOOK_EXIT", "LOOK_TEXT"]
ja_rules: {"Usage": "現在の選択を補う情報をサブ画面に置きます。フォルダでは各枠にコードを添え、下に集計を置きます。", "Avoid": "次のチップを予告すると隠れた情報が分かります。既に確認できる情報に限ります。", "Accessibility": "サブ画面の原寸で2列のコードを読みます。画面を片方ずつ見てもメインの選択が理解できるか確認します。", "Behaviour": "見られる情報だけを示し、次のドローや隠れた敵の行動は伏せます。共通のラベル色と使用済みの色を使います。サブ画面には専用の描画面があります。", "Review": "メインの選択とサブ画面全体を並べ、カード、枠、数値の位置を確認します。メインの表示密度を変えてもサブ画面を保ちます。"}
site: {"story": "lower", "size": [320, 240], "label": ["Folder · second display", "フォルダ・サブ画面"], "also": {"custom": ["Battle · second display", "バトル・サブ画面"]}, "pairs": {"second-library": ["Library · both screens", "ライブラリ・両画面"], "second-status": ["Status · both screens", "ステータス・両画面"], "second-navicust": ["NaviCust · both screens", "ナビカス・両画面"], "second-mail": ["Mail · both screens", "メール・両画面"], "second-shop": ["Shop · both screens", "ショップ・両画面"], "second-town": ["Home · both screens", "自宅・両画面"]}}
ja: ["サブ画面", "メイン画面で選んでいるものをもう一つの画面で説明します。", "PETの枠に場所と所持情報を載せます。中身はメイン画面に合わせて変わり、選択中のものは両方の画面で同じ見せ方をします。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/second/second.c
  - resource: src/second/second_folder.c
  - resource: src/second/second_battle.c
  - resource: src/second/second_frame.c
  - resource: src/second/second_card.c
  - resource: src/second/second_pet.c
---

# Second display

Use the companion display to explain the current selection on the primary screen.

## Usage

Move supporting facts about the current selection to the companion display. The Folder view keeps chip codes with their slots and totals below.

## Structure

The PET frame holds place and resources. The body follows the player’s screen. Keep the selected object in the same visual language as the primary display.

## Avoid

A prediction of the next chip would reveal hidden game state. Limit the companion to information the player can already inspect.

## Behaviour

Show what the player can already inspect. Never reveal the next draw or a hidden enemy action. Use the shared label ink and the spent colour for a used chip. The lower display has its own surface.

## Accessibility

Read across the two rows of codes at the second display’s own size. Check that the primary selection remains understandable when looking at one screen at a time.

## Review

Inspect the full lower frame alongside the primary selection. Check the card, slot and count positions. A primary-screen density change must leave this display intact.

## Related

[Colour by role](palette.md) · [Cards and previews](cards.md) · [PET collections](library-pages.md)
