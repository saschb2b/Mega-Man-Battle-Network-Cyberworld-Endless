---
type: Component
title: "Rival challenge"
description: "The rival card pairs the time to beat with the challenger and the terms of the challenge."
tags: [design, pet, ui]
group: Screen patterns
symbols: ["director_draw_duel", "duel_card_frame"]
roles: ["LOOK_CHOICE_W", "LOOK_TEXT"]
contains: ["face-slot", "choice-marker"]
variants:
  invitation: [14, 24, 212, 111, ["ProtoMan · Later selected by default", "ブルース・初期選択はあとで"]]
  accept: [14, 24, 212, 111, ["Same challenge · Race selected", "同じ挑戦・レースを選択"]]
ja: ["ライバルの挑戦", "ライバルのカードは目標タイム、挑戦者、条件を一緒に見せます。", "回答を替えても目標と報酬を固定し、あとで挑めることを示します。", "閉じた金庫には使いません。足りない条件を説明し、閉じられるようにします。", "212×111のパネルに目標、顔、報酬を置き、区切り線の下に回答を並べます。答えを替えると三角が移ります。", "挨拶中に押し続けてから離し、あとでが選択中か確認します。両方の答えで目標タイムを比べ、取消で閉じるか試します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/access.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-invitation.png
  - resource: docs/screenshots/ui-accept.png
---

# Rival challenge

The rival card pairs the time to beat with the challenger and the terms of the challenge.

## Specs

A 212 × 111 panel contains the target and portrait, the prize and a divider above the answers. Moving between Race and Later changes the triangle.

## Do

Keep the target and reward fixed while the response changes. A player can defer with Later.

## Don’t

Don’t use this layout for a locked vault. A missing requirement needs an explanation and dismissal.

## Accessibility

Hold through the greeting, then release. Verify Later is still selected. Compare the target time on both answers and check that cancelling dismisses the invitation.

## Related

See [Challenges and access](../access.md) for behaviour and review checks. Compare [In-place question](in-place-question.md).
