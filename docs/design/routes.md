---
type: Screen
title: "Route selection"
description: "Compare the ways on the pad and let the player trace the selected way to its destination."
tags: [design, pet, ui]
group: Screens
symbols: ["director_draw_fork", "fork_link", "look_navigator_page"]
stories: ["route", "revisit", "fork", "missed"]
site: {"story": "fork", "label": ["Risk", "危険な道"]}
ja: ["ルート選択", "パネルの上で道を比べ、選んだルートを目的地までたどれます。", "画面名はROUTE。別のページがあるときだけタブを出し、移動先に対応するボタンを表示します。名前と費用は同じ行に、立ち寄り先はその下に置きます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/ways-on.md
  - resource: src/director/fork_panel_draw.c
  - resource: src/director/fork_link.c
  - resource: src/gfx/pet_look.c
---

# Route selection

Compare the ways on the pad and let the player trace the selected way to its destination.

## Structure

Keep ROUTE above the stripes. Show the tabs only when another page exists. Put the mapped shoulder on the other tab. Let the name and cost share the first line and put stops below. Reserve the strip by the Navigator for HP and page position.

## Behaviour

Join the bracket, gold plate and arrow to one selection. Distinguish an unknown destination from a lost signal. Do not promise loot. The Navigator reads what MegaMan can sense.

## Review

Turn to revisits, return to the first tab, select the costly way and inspect the sealed third row. Check the motion at handheld size and keep the path legible when it stops.

## Related

[Signals and uncertainty](signals.md) · [Lists and focus](lists.md) · [Navigator and information](navigator.md)
