---
type: Component
title: "Choice triangle"
description: "The triangle marks the active answer or the single action that advances the page."
tags: [design, pet, ui]
group: Atoms
symbols: ["look_choice"]
roles: ["LOOK_CHOICE_W"]
contains: []
variants:
  reroll: [140, 132, 15, 20, ["Default answer · No", "初期回答・いいえ"]]
  invitation: [132, 106, 18, 21, ["Defer · Later", "見送る・あとで"]]
  setup: [82, 79, 16, 22, ["Single action · Next", "次へ進む操作"]]
  trade: [122, 131, 15, 20, ["Decline a trade", "交換を断る"]]
  accept: [39, 107, 18, 21, ["Accept · Race", "挑む・レース"]]
  defaults: [56, 132, 17, 20, ["Reset · No", "初期化・いいえ"]]
ja: ["選択の三角", "選んだ回答や先へ進むための操作を三角で示します。", "回答のすぐ前に置き、機能ごとの初期選択に従います。文字の読みやすさを保ちます。", "両方の答えや通常の行に三角を付けません。印が二つあると次の入力先が曖昧になります。", "答えの先頭の前に置き、2つの答えを同じ高さにそろえます。回答を変えたら印だけを動かします。", "白黒でレースとあとでを比べます。挨拶から長押ししても、選ぶまではあとでに三角が残るか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T16:50:00Z }
sources:
  - resource: docs/design/lists.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-invitation.png
  - resource: docs/screenshots/ui-setup.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-accept.png
  - resource: docs/screenshots/ui-defaults.png
---

# Choice triangle

The triangle marks the active answer or the single action that advances the page.

## Specs

Place the point before the answer’s first letter, with the same baseline for both answers. Only the marker moves when the response changes.

## Do

Place it immediately before the answer. Follow the feature’s default and keep the label readable.

## Don’t

Don’t mark both answers or use a triangle to decorate ordinary rows. A second active mark makes the next press ambiguous.

## Accessibility

Compare Race and Later without colour. Hold the opening input through the greeting and verify that the triangle stays on Later until a deliberate choice.

## Related

See [Lists and focus](../lists.md) for behaviour and review checks. Compare [Row cursor](row-cursor.md).
