---
type: Screen
title: "Network and trade"
description: "Let the player distinguish access, an exchange and a temporary interruption."
tags: [design, pet, ui]
group: Screens
symbols: ["netpass_draw", "trade_screen_draw_list", "trade_screen_draw_deal", "reconnect_draw", "strip_draw"]
stories: ["pass", "trade", "spares", "link"]
roles: ["LOOK_CARD_FOOT", "LOOK_NAV_H", "LOOK_CHOICE_W", "LOOK_NAV_LINE"]
ja_rules: {"Usage": "交換では渡すものと受け取るものを並べます。接続中断では時間と終了操作を示す欄を使います。", "Avoid": "提案中に成功の印を出すと交換済みに見えます。選んでいる間は質問を残します。", "Accessibility": "色を消して交換をたどります。文中の両方の名前とコード、形で選んだ答えを確認し、音なしで待機中だと分かるか見ます。", "Behaviour": "状態を言葉と印で示し、提案と完了を区別します。再接続の時間のそばには割り当てた操作を置きます。ローカルの見本は取引も外部接続も行いません。", "Review": "長いチップ名、個数、価格を確認し、待機に移っても何を交換するか追えるか試します。"}
site: {"story": "trade", "label": ["Chip trade", "チップ交換"], "also": {"spares": ["Trade list", "交換リスト"]}}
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

## Usage

For an exchange, show what leaves and what arrives together. Use a status panel for an interruption that needs a timer and an exit.

## Structure

NetPass shows the available stamps. In Trade Central keep both sides of the deal above the question. A reconnect panel keeps status, remaining time and the exit together. Emotes stay near the actor.

## Avoid

A success cue during a proposal makes a pending trade look final. Keep the question visible while the player is deciding.

## Behaviour

State changes need words and marks. A proposed exchange is distinct from a completed one. Use the bound action beside the reconnect timer. Local previews do not send a trade or open a remote session.

## Accessibility

Trace the exchange with colour removed. Read both chip names and codes in the question, then identify the selected answer by shape. Check that waiting is legible without a chime.

## Review

Inspect a long chip name, a count and a price. Check the transition to waiting without losing track of what is being exchanged.

## Related

[Confirm in place](confirmation.md) · [Mapped actions](shortcuts.md) · [Cards and previews](cards.md)
