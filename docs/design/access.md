---
type: Pattern
title: "Challenges and access"
description: "Separate a decision from a lock and show the requirement before a reward."
tags: [design, pet, ui]
group: Patterns
symbols: ["director_draw_duel", "duel_card_frame", "vault_access", "director_draw_pick"]
stories: ["invitation", "accept", "vault", "scan"]
site: {"story": "invitation", "label": ["Challenge", "挑戦状"]}
ja: ["挑戦とロック", "選べる場面と、まだ開けられない場面を分け、報酬の前に条件を示します。", "挑戦状には相手と目標を並べ、その下に二つの答えを置きます。ロック中の宝物庫ではセキュリティキューブと不足している条件を表示し、開いたらチップの絵に切り替えます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:40:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: docs/game/rival.md
  - resource: src/director/duel_card.c
  - resource: src/director/vault_access.c
  - resource: src/director/reward_pick_draw.c
---

# Challenges and access

Separate a decision from a lock and show the requirement before a reward.

## Structure

On an invitation, put the target beside the challenger and group the two answers underneath. On a locked vault, give that space to the Security Cube and the missing requirement. The chip preview takes over when access is granted.

## Behaviour

Start on Later. A greeting can finish under a held button without taking the challenge. A locked vault only dismisses. After it opens, let the chip scan settle before selection.

## Review

Compare both answers with the same target. Check the locked readout, the reveal and the first actionable frame. Keep the focus mark distinct from the scan.

## Related

[Confirm in place](confirmation.md) · [Dive Gift and reward picks](rewards.md) · [Field overlays](field.md)
