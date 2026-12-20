---
type: Component
title: "Cards and previews"
description: "Show the item under the cursor in the visual language of the thing the player receives."
tags: [design, pet, ui]
group: Components
symbols: ["look_card", "look_corners", "library_card_compact", "library_card_face", "library_card_blank", "library_card_lines", "emblem_card"]
stories: ["library", "chip", "program", "gift", "trade", "log"]
site: {"story": "chip", "label": ["Keyboard", "キーボード"]}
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

## Structure

Use a framed picture, chip name, code, element and power on a chip card. A compact preview can keep the code on the card and the explanation below. A program occupies the grid. A memory module has its own recessed field.

## Behaviour

Use orange corners for the owned or equipped object. Keep a separate arrow on the selected row. Keep slots stable as the selection changes. The item, price and explanation must agree.

## Review

Change rows across object types, compare an empty and filled entry and check the longest name beside its code. A silhouette or a label should still distinguish the item without colour.

## Related

[Dive Gift and reward picks](rewards.md) · [PET collections](library-pages.md) · [Colour by role](palette.md)
