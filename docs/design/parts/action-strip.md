---
type: Component
title: "Offer action strip"
description: "The strip acts on all the offers, independently of the highlighted row."
tags: [design, pet, ui]
group: Components
symbols: ["director_draw_pick", "control_key", "control_tag"]
roles: ["LOOK_PANEL_GOLD", "LOOK_TEXT", "LOOK_PANEL_SHADE"]
contains: ["key-face", "count"]
variants:
  gift: [76, 77, 157, 18, ["Ready · one use left", "使用可能・残り1回"]]
  chip-pad: [76, 77, 157, 18, ["Controller · RB replaces E", "パッド・Eの代わりにRB"]]
  reroll: [76, 77, 157, 18, ["Active · question below", "確認中・下に質問"]]
  chip: [76, 77, 157, 18, ["Keyboard · E", "キー・E"]]
  program: [76, 77, 157, 18, ["Same action for a program", "プログラムでも共通"]]
ja: ["候補の操作帯", "選択中の一行とは別に、候補全体への操作を帯に置きます。", "左にキーと操作、右に残り回数を置き、確認中は同じ候補を残します。", "引き直しを4つ目のギフトに見せません。使用後は最終候補の表示に切り替えます。", "候補のすぐ下に157×16の帯を置きます。キー幅を先に測り、使用後はキーと回数を最終候補の文に替えます。", "キーとパッドを比べます。質問中も押し続けてから離し、取り消して3候補と選択が元どおりか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/rewards.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-program.png
---

# Offer action strip

The strip acts on all the offers, independently of the highlighted row.

## Specs

The 157 × 16 strip sits directly below the offers. Measure the mapped key first. When spent, the final-offer text replaces both the key and the count.

## Do

Place the mapped key and action on the left, the remaining use on the right. During confirmation, keep the same offers visible.

## Don’t

Don’t present Reroll as a fourth gift. After use, replace its prompt with the final-offer message.

## Accessibility

Compare keyboard and controller. Hold the shortcut through the question, release it and cancel. Check the original three choices and focus remain intact.

## Related

See [Dive Gift and reward picks](../rewards.md) for behaviour and review checks. Compare [Key face](key-face.md).
