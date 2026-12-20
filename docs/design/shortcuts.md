---
type: Component
title: "Mapped actions"
description: "Put the player’s current binding where the action happens and keep it legible across devices."
tags: [design, pet, ui]
group: Components
symbols: ["control_key", "control_key_width", "control_hint", "control_hint_width", "control_tag", "control_tag_width", "control_info", "look_hint", "look_hint_width"]
stories: ["keys", "pad", "chip", "chip-pad", "reroll", "emblem", "hold"]
site: {"story": "chip-pad", "label": ["Controller", "コントローラー"]}
ja: ["操作の表示", "実際に割り当てたキーやボタンを、使う場所に表示します。", "操作のすぐそばにキーの形や短いラベルを置きます。機器によって幅が変わるので、表示する文字を測って配置します。チップコードは常にアルファベットです。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/core/controls_prompt.c
  - resource: src/gfx/pet_look.c
---

# Mapped actions

Put the player’s current binding where the action happens and keep it legible across devices.

## Structure

Use a key face at a target, a hint beside its action or a small tag in a strip. Measure with the matching width function. The low-level text hint is for an already resolved key. A chip code stays a letter.

## Behaviour

Read the last device and active binding. A keyboard key, controller disc and PlayStation symbol have distinct silhouettes. Keep confirm and cancel implicit on PET lists. Move the touch target with its action. Show the timed input at the target only while meaningful.

## Review

Compare the keyboard and controller versions of the same reward. Check a long remap, a held input and the first frame after a modal closes. A held press cannot choose the next item.

## Related

[Lists and focus](lists.md) · [Confirm in place](confirmation.md) · [Notices and rewards](feedback.md)
