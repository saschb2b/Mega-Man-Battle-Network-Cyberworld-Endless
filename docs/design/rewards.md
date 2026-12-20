---
type: Screen
title: "Dive Gift and reward picks"
description: "Compare a memory module, chip pack and program in the same choice layout."
tags: [design, pet, ui]
group: Screens
symbols: ["director_draw_pick", "library_card_compact", "look_navigator", "control_tag"]
stories: ["gift", "chip", "chip-pad", "program", "reroll"]
site: {"story": "program", "label": ["Program", "プログラム"]}
ja: ["ダイブギフトと報酬", "メモリ、チップ、プログラムを同じ配置で見比べられます。", "左に見本、右に選択肢を置きます。引き直せる間はリストの下にボタンを表示します。確率や確認はナビに代わってダイブサポートが伝えます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/reward-pick.md
  - resource: src/director/reward_pick_draw.c
  - resource: src/library/library_draw.c
  - resource: src/gfx/pet_look.c
  - resource: src/core/controls_prompt.c
---

# Dive Gift and reward picks

Compare a memory module, chip pack and program in the same choice layout.

## Structure

Put the preview on the left and the choices on the right. Keep the mapped reroll below the list while available. The Navigator gives way to Dive Support for odds and the question.

## Behaviour

Keep the original three choices in view during confirmation. Returning from a cancelled reroll leaves the row and contents intact. After use the shortcut disappears. Other picks can use the full Library card.

## Review

Compare the chip code and count at both densities and the prompt on both devices. Check a hold through the first available frame and a cancelled reroll.

## Related

[Cards and previews](cards.md) · [Confirm in place](confirmation.md) · [Mapped actions](shortcuts.md)
