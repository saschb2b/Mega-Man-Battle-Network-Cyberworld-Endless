---
type: Component
title: "Cards and previews"
description: "Show the item under the cursor in the visual language of the thing the player receives."
tags: [design, pet, ui]
group: Components
symbols: ["look_card", "look_corners", "library_card_compact", "library_card_face", "library_card_blank", "library_card_lines", "emblem_card", "emblem_slot"]
stories: ["library", "chip", "program", "gift", "trade", "log"]
roles: ["LOOK_CARD_GREY", "LOOK_CARD_DARK", "LOOK_CARD_INK", "LOOK_CARD_FOOT", "LOOK_SLOT", "LOOK_GOLD"]
ja_rules: {"Usage": "手に入るものに合わせて見本を選びます。MachGun3のコードと威力、プログラムの形、メモリのHP変化を比べます。", "Avoid": "所持を示す四隅をカーソルにすると、見るだけで装備したように見えます。行の矢印は別に扱います。", "Accessibility": "白黒で名前、コード、威力を読み、ライブラリの空き枠と所持チップを文字や形で区別できるか確認します。", "Behaviour": "所持や装備にはオレンジの四隅を使い、選択行の矢印は分けます。移動しても枠を固定し、品物、価格、説明を一致させます。", "Review": "種類の違う行へ移り、空欄と記入済みの欄、最長の名前とコードを比べます。色なしでも形や名前で品物を区別できるか見ます。"}
states: [[["Browse", "閲覧"], ["Move the arrow and update the preview together.", "矢印と見本を同時に変えます。"]], [["Owned", "所持"], ["Keep ownership marks attached to the object.", "所持の印を対象に残します。"]], [["Unknown", "未確認"], ["Keep the slot in place and withhold the picture.", "位置を保ち、絵を伏せます。"]]]
site: {"story": "chip", "label": ["Dive Gift · keyboard", "ギフト・キー"]}
ja: ["カードとプレビュー", "選んだものが、手に入れた後と同じ見た目で分かります。", "チップは絵、名前、コード、属性、攻撃力をカードで表します。小さい枠ではコードを絵に残し、説明を下に移します。プログラムはマス目で、メモリは専用のくぼみに表示します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/reward-pick.md
  - resource: src/gfx/pet_look.c
  - resource: src/library/library_draw.c
  - resource: src/core/emblem_art.c
---

# Cards and previews

Show the item under the cursor in the visual language of the thing the player receives.

## Usage

Choose the preview by what the player receives. Compare MachGun3’s code and power with the grid for a program and the HP change for a memory module.

## Structure

Use a framed picture, chip name, code, element and power on a chip card. A compact preview can keep the code on the card and the explanation below. A program occupies the grid. A memory module has its own recessed field.

## Avoid

Using ownership corners as the moving cursor makes browsing look like equipping. Keep the row arrow independent.

## Behaviour

Use orange corners for the owned or equipped object. Keep a separate arrow on the selected row. Keep slots stable as the selection changes. The item, price and explanation must agree.

## Accessibility

Read the name, code and power with colour removed. Compare a blank Library slot against an owned chip by its label and silhouette.

## Review

Change rows across object types, compare an empty and filled entry and check the longest name beside its code. A silhouette or a label should still distinguish the item without colour.

## Related

[Dive Gift and reward picks](rewards.md) · [PET collections](library-pages.md) · [Colour by role](palette.md)
