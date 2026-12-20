---
type: Pattern
title: "Confirm in place"
description: "Ask the question where the player was already reading, with the original choice still visible."
tags: [design, pet, ui]
group: Patterns
symbols: ["analytics_ask_draw", "look_choice", "look_info", "look_navigator", "control_info"]
stories: ["defaults", "statistics", "reroll", "trade", "request"]
roles: ["LOOK_CHOICE_W", "LOOK_PAGE", "LOOK_INK", "LOOK_NAV_LINE"]
ja_rules: {"Usage": "ギフトを3つとも交換するなど、結果を伴う選択では、答える前に何が変わるか見せます。", "Avoid": "質問だけを別枠で重ねると判断材料が隠れます。元の候補、残り回数、確率を残します。", "Accessibility": "消音して三角で選択中の答えを確認します。質問を開いたキーを押し続け、離して取り消した後も元の行に戻れるか試します。", "Behaviour": "初期選択は機能ごとに従います。ダイブサポートと設定の初期化は「いいえ」です。取り消すと内容と選択位置が戻ります。新しいギフトを受け取るには改めて押します。", "Review": "決定、取消、決定の長押し、復帰を試し、取り消したときに元の状態が保たれ、一度の入力が二度使われないか確認します。"}
states: [[["Open reroll", "質問を開く"], ["Keep the offers visible. Start on No.", "候補を残し「いいえ」から始めます。"]], [["Cancel", "取り消す"], ["Restore the original row and offers.", "元の行と候補を戻します。"]], [["Accept", "決定する"], ["Replace the offers. Wait for a fresh press to pick.", "候補を更新し、次の入力で選びます。"]]]
site: {"story": "reroll", "label": ["Reroll", "引き直し"]}
ja: ["その場で確認", "選んだものを残したまま、直前まで読んでいた場所に質問を出します。", "説明欄を質問に切り替え、選んだ答えに緑の三角を付けます。システムからの質問に顔は付けず、誰かが尋ねるときはその人の顔を出します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/analytics/analytics_ask.c
  - resource: src/gfx/pet_look.c
  - resource: src/core/controls_prompt.c
---

# Confirm in place

Ask the question where the player was already reading, with the original choice still visible.

## Usage

Use a question for a choice with a consequence, such as replacing all three gifts. Show what stands to change before the player answers.

## Structure

Keep the subject on screen. Replace its explanation with the question and put the green choice triangle beside the selected answer. Let a system ask without a portrait. Use the speaker’s page when a character asks.

## Avoid

A detached Yes or No box covers the evidence. Keep the current offers, remaining use and odds in view.

## Behaviour

Follow the feature’s existing default. Dive Support and resetting Options start on No. Cancel restores the original offer or setting and focus. A second press is required to take a new gift.

## Accessibility

With sound muted, identify the active answer by the triangle. Hold the opening key through the question, release it and cancel. Check that the original row still has focus.

## Review

Exercise accept, cancel, a held confirm and a return. Verify that a cancelled action keeps the underlying state. A screen transition must never consume the same press twice.

## Related

[Navigator and information](navigator.md) · [Mapped actions](shortcuts.md) · [Dive Gift and reward picks](rewards.md)
