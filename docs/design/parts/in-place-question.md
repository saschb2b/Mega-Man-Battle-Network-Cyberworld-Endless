---
type: Component
title: "In-place question"
description: "An in-place question lets the player check a consequence against the current offer."
tags: [design, pet, ui]
group: Components
symbols: ["look_choice", "look_info", "look_navigator"]
roles: ["LOOK_CHOICE_W", "LOOK_NAV_LINE", "LOOK_PAGE", "LOOK_INK"]
contains: ["choice-marker", "message-box"]
variants:
  reroll: [5, 96, 230, 59, ["System · replace gifts", "システム・引き直し"]]
  trade: [5, 96, 230, 59, ["Speaker · confirm both sides", "話し手・交換内容を確認"]]
  invitation: [24, 78, 193, 53, ["Invitation · race or defer", "挑戦状・挑むか見送るか"]]
  defaults: [5, 90, 230, 65, ["Reset · keep page settings visible", "初期化・設定を残す"]]
  accept: [24, 78, 193, 53, ["Invitation · Race selected", "挑戦状・挑む"]]
ja: ["その場での確認", "今の候補を見ながら操作の結果を確かめられます。", "対象を残して答えの上に質問を置き、取り消すと元の選択に戻します。", "一時的な通知には使いません。質問を開いた入力でそのまま決定させません。", "候補を残し、説明を質問に替えます。話者がいれば左に置き、答えは両方とも最終行に並べます。", "開いたキーを押し続けてから離し、取り消します。行と値を確認し、次は押し直して決定し、操作が1回だけ起きるか試します。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T21:42:35Z }
sources:
  - resource: docs/design/confirmation.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-invitation.png
  - resource: docs/screenshots/ui-defaults.png
  - resource: docs/screenshots/ui-accept.png
---

# In-place question

An in-place question lets the player check a consequence against the current offer.

## Specs

Preserve the visible offer and replace the explanation with the question. A speaker may occupy the left slot. Both answers share the final line.

## Do

Keep the object visible. Put the question above the answers and restore the previous selection on cancel.

## Don’t

Don’t use confirmation for a passing notice. Don’t let the press that opened the question also accept it.

## Accessibility

Hold the opening key, release and cancel. Check the row and its value have survived. Then accept with a fresh press and confirm that only one action occurs.

## Related

See [Confirm in place](../confirmation.md) for behaviour and review checks. Compare [Data Capsule](data-capsule.md).
