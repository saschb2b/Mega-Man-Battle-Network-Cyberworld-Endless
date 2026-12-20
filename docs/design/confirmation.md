---
type: Pattern
title: "Confirm in place"
description: "Ask the question where the player was already reading, with the original choice still visible."
tags: [design, pet, ui]
group: Patterns
symbols: ["analytics_ask_draw", "look_choice", "look_info", "look_navigator", "control_info"]
stories: ["defaults", "statistics", "reroll", "trade", "request"]
site: {"story": "reroll", "label": ["Reroll", "引き直し"]}
ja: ["その場で確認", "選んだものを残したまま、直前まで読んでいた場所に質問を出します。", "説明欄を質問に切り替え、選んだ答えに緑の三角を付けます。システムからの質問に顔は付けず、誰かが尋ねるときはその人の顔を出します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/analytics/analytics_ask.c
  - resource: src/gfx/pet_look.c
  - resource: src/core/controls_prompt.c
---

# Confirm in place

Ask the question where the player was already reading, with the original choice still visible.

## Structure

Keep the subject on screen. Replace its explanation with the question and put the green choice triangle beside the selected answer. Let a system ask without a portrait. Use the speaker’s page when a character asks.

## Behaviour

Follow the feature’s existing default. Dive Support and resetting Options start on No. Cancel restores the original offer or setting and focus. A second press is required to take a new gift.

## Review

Exercise accept, cancel, a held confirm and a return. Verify that a cancelled action keeps the underlying state. A screen transition must never consume the same press twice.

## Related

[Navigator and information](navigator.md) · [Mapped actions](shortcuts.md) · [Dive Gift and reward picks](rewards.md)
