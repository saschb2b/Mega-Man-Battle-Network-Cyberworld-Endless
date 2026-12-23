---
type: Color
title: "Colour by role"
description: "Choose ink by what it means against its field. The atlas reads the palette directly from the PET header."
tags: [design, pet, ui]
group: Foundations
symbols: ["look_screen", "look_window", "look_slot", "look_corners", "look_tag"]
stories: ["display", "route", "log", "emblem", "lower"]
roles: ["colors"]
ja_rules: {"Usage": "背景を先に選びます。紺のリストには明るい文字、説明の白地には濃い文字を使い、調整できる値には矢印を添えます。", "Avoid": "見出しの金色をどこでも使うと、ラベルと報酬と選択中の印を区別できません。", "Accessibility": "画面設定を白黒で見ます。タブの立体感、行の矢印、数値を挟む印で操作対象を区別できるか確認します。", "Behaviour": "LOOK_GOLDは選択と経路、LOOK_PANEL_GOLDは数値と報酬、LOOK_LABEL_GOLDは第2画面などのラベルです。調整はLOOK_ADJUST、選べない行はLOOK_DIM、使用済みはLOOK_SPENTです。LOOK_WEEKは今週のネットの色で、ポータルの光、ダイブのカード、ダイブ中だけのものを示す言葉に使います。", "Review": "色に形や言葉、位置を組み合わせます。選択中、所持、選択不可、使用済みを比べます。共通の色はpet_look.hで定義し、アトラスに反映します。"}
site: {"story": "display", "label": ["Display", "画面"]}
ja: ["色の役割", "背景と情報の意味に合わせて色を決めます。色見本はゲームで使う定義から作っています。", "緑の土台に水色の枠を置き、紺色の上にリストを並べます。白い紙面には濃い文字を使います。ボタンの明るい縁と影で立体感を出し、説明欄は一段深い緑で囲みます。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T19:09:14Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/fidelity.md
  - resource: src/gfx/pet_look.c
---

# Colour by role

Choose ink by what it means against its field. The atlas reads the palette directly from the PET header.

## Usage

Choose the surface before the ink. Use list lettering on navy and dark ink on the information page. For an editable setting, pair its value with pointers.

## Structure

Green holds the page together. Cyan frames a list on navy. A white sheet carries dark ink. Keep a light and a shaded edge on a raised control. Reserve the darker green inset for explanations.

## Avoid

Borrowing the gold of a label for every highlight erases the difference between a heading, a reward and focus.

## Behaviour

LOOK_GOLD marks focus and traces. LOOK_PANEL_GOLD highlights values and awards. LOOK_LABEL_GOLD belongs to labels in the second-screen family. LOOK_ADJUST marks a value that can change. Use LOOK_DIM for an unavailable row and LOOK_SPENT for something used. LOOK_WEEK is the weekly net’s own, from its portal’s light to its dive’s card and the word on how long a thing lasts there.

## Accessibility

Read the Display example in greyscale. Find the current tab by its raised shape, the row by the arrow and the adjustable value by its two pointers.

## Review

Pair colour with a shape, a word or position. Compare a selected item with an owned one, an unavailable choice and a used chip. Add shared roles in pet_look.h. The atlas projects the literal values into tokens.

## Related

[The PET in motion](language.md) · [Lists and focus](lists.md) · [Cards and previews](cards.md) · [Second display](second-screen.md)
