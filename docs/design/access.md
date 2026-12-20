---
type: Pattern
title: "Challenges and access"
description: "Separate a decision from a lock and show the requirement before a reward."
tags: [design, pet, ui]
group: Patterns
symbols: ["director_draw_duel", "duel_card_frame", "vault_access", "director_draw_pick"]
stories: ["invitation", "accept", "vault", "scan"]
roles: ["LOOK_CHOICE_W", "LOOK_TEXT", "LOOK_PAGE", "LOOK_INK"]
ja_rules: {"Usage": "今すぐ挑むか後にするかを選べるときは答えを2つ用意します。閉じた金庫には条件と戻る方法を示します。", "Avoid": "ロックに選択の三角を付けると開けられるように見えます。実行できる操作だけに付けます。", "Accessibility": "静止画で目標タイムと選択中の答えを読み、挨拶から押し続けても挑戦が始まらないか確認します。", "Behaviour": "初期選択は「あとで」です。挨拶を長押しで終えても挑戦は始まりません。施錠中は閉じるだけで、解錠後はスキャンが落ち着いてから選びます。", "Review": "同じ目標で両方の答えを比べます。施錠表示、出現、最初の操作可能な瞬間を見て、スキャンと選択の印を区別できるか確認します。"}
states: [[["Invitation", "挑戦状"], ["Keep the target visible with Later selected.", "目標を示し「あとで」を選択します。"]], [["Locked", "施錠中"], ["Explain what is missing. Allow dismissal.", "足りない条件を示し、閉じられるようにします。"]], [["Unlocked", "解錠後"], ["Finish the scan before the chip can be selected.", "スキャンを終えてからチップを選べます。"]]]
site: {"story": "invitation", "label": ["Rival challenge", "ライバルの挑戦"], "also": {"accept": ["Race selected", "挑戦を選択"], "vault": ["Chip vault", "チップ金庫"]}}
ja: ["挑戦とロック", "選べる場面と、まだ開けられない場面を分け、報酬の前に条件を示します。", "挑戦状には相手と目標を並べ、その下に二つの答えを置きます。ロック中の宝物庫ではセキュリティキューブと不足している条件を表示し、開いたらチップの絵に切り替えます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/engine/ui.md
  - resource: docs/game/rival.md
  - resource: src/director/duel_card.c
  - resource: src/director/vault_access.c
  - resource: src/director/reward_pick_draw.c
---

# Challenges and access

Separate a decision from a lock and show the requirement before a reward.

## Usage

Offer two answers when the player can act now or defer. Give a locked vault a requirement and a way back.

## Structure

On an invitation, put the target beside the challenger and group the two answers underneath. On a locked vault, give that space to the Security Cube and the missing requirement. The chip preview takes over when access is granted.

## Avoid

A choice triangle on a lock suggests permission the player lacks. Save selection marks for actions that are available.

## Behaviour

Start on Later. A greeting can finish under a held button without taking the challenge. A locked vault only dismisses. After it opens, let the chip scan settle before selection.

## Accessibility

Read the target time and the selected answer in a still frame. Check that holding through the greeting cannot accept the challenge.

## Review

Compare both answers with the same target. Check the locked readout, the reveal and the first actionable frame. Keep the focus mark distinct from the scan.

## Related

[Confirm in place](confirmation.md) · [Dive Gift and reward picks](rewards.md) · [Field overlays](field.md)
