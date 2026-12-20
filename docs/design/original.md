---
type: Guideline
title: "Original references"
description: "Compare our pages with the original screens that established the PET language."
tags: [design, pet, ui]
group: Screens
symbols: ["look_screen", "look_navigator", "pet_menu_frame", "library_draw"]
stories: ["item", "mail", "status", "folder", "pet", "library"]
roles: ["LOOK_BAND", "LOOK_BAND_H", "LOOK_NAVY", "LOOK_PAGE", "LOOK_INK"]
ja_rules: {"Usage": "同じ目的の原作画面から始めます。配置を決める前にキーアイテムの選択行と説明を音声設定と比べます。", "Avoid": "一部を切り出すと周りの余白が失われます。全画面を比べ、拡張には共通のPET関数を使います。", "Accessibility": "240×160で見出し、矢印、説明の順にたどります。新しい画面でも色や動きに頼らずに試します。", "Behaviour": "原作にある画面と会話は原作を動かし、追加分には測定した部品を組み合わせます。2つの例外を守り、ゲーム素材はプレイヤーの環境に残します。", "Review": "条件を合わせて全画面を比べます。確認箇所の周囲を残し、顔やフォントなどの素材を抜き出して見本に使いません。"}
site: {"story": "item", "label": ["Key items", "だいじなもの"]}
ja: ["原作の画面", "PETのデザインの原点となった画面と、新しく作った画面を比べます。", "一覧と説明欄はだいじなもの、話し手はメール、数値欄はステータス、持ち物はチップフォルダを参考にしています。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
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

## Usage

Start with the original screen for the same task. Compare KeyItem’s selected row and explanation to our Audio page before choosing a new arrangement.

## Structure

Use KeyItem for a list and information page, E-Mail for a speaker, STATUS for a slot and ChipFolder for the treatment of owned objects. The final two examples show our menu and combined Library.

## Avoid

A cropped piece loses the spacing around it. Compare whole frames and use the shared PET helpers when building an extension.

## Behaviour

Drive the original game when it already owns a screen or dialogue. Our additions compose the measured pieces. Preserve the two documented menu exceptions and keep game art in the player’s own installation.

## Accessibility

At 240×160, trace the reading order from the title to the arrow to the explanation. Try the same path on the new page while ignoring colour and animation.

## Review

Compare matched full frames. Retain the context around the part under review. Do not extract portraits, font sheets or other assets for examples.

## Related

[The PET in motion](language.md) · [Lists and focus](lists.md) · [PET collections](library-pages.md)
