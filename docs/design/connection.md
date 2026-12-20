---
type: Screen
title: "Network and trade"
description: "Let the player distinguish access, an exchange and a temporary interruption."
tags: [design, pet, ui]
group: Screens
symbols: ["netpass_draw", "trade_screen_draw_list", "trade_screen_draw_deal", "reconnect_draw", "strip_draw"]
stories: ["pass", "trade", "spares", "link"]
site: {"story": "trade", "label": ["Chip trade", "チップ交換"]}
ja: ["通信と交換", "接続、取引、一時的な通信切れを見分けられるようにします。", "ネットパスにはスタンプを、交換の質問の上にはお互いの品を並べます。再接続中は状態、残り時間、退出方法をまとめて表示します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/online/netpass_draw.c
  - resource: src/online/trade_screen_draw.c
  - resource: src/online/reconnect_draw.c
  - resource: src/online/emote_strip_draw.c
---

# Network and trade

Let the player distinguish access, an exchange and a temporary interruption.

## Structure

NetPass shows the available stamps. In Trade Central keep both sides of the deal above the question. A reconnect panel keeps status, remaining time and the exit together. Emotes stay near the actor.

## Behaviour

State changes need words and marks. A proposed exchange is distinct from a completed one. Use the bound action beside the reconnect timer. Local previews do not send a trade or open a remote session.

## Review

Inspect a long chip name, a count and a price. Check the transition to waiting without losing track of what is being exchanged.

## Related

[Confirm in place](confirmation.md) · [Mapped actions](shortcuts.md) · [Cards and previews](cards.md)
