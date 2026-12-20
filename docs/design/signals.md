---
type: Motion
title: "Signals and uncertainty"
description: "Show the presence and character of a threat without giving away an unseen guardian."
tags: [design, pet, ui]
group: Motion
symbols: ["fork_link", "fork_panel_wave", "director_draw_fork", "cinema_draw"]
stories: ["route", "revisit", "fork", "act", "arrival", "guardian"]
site: {"story": "revisit", "clip": "route-choose", "label": ["Revisit", "戻る"]}
ja: ["信号と未知の敵", "未遭遇のガーディアンの正体は伏せたまま、敵の気配や特徴を伝えます。", "接続点から金色の線を追うと行き先が分かります。未知の相手は信号で、分かっている行き先はアイコンで示します。戻る道の先には青いリングがあります。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/ways-on.md
  - resource: src/director/fork_link.c
  - resource: src/director/fork_panel_draw.c
  - resource: src/director/cinema.c
---

# Signals and uncertainty

Show the presence and character of a threat without giving away an unseen guardian.

## Structure

Anchor the way in the Net link. Follow the selected gold trace to its destination. At an unknown guardian show a signal. A known destination can use its icon. A revisit leads home to the blue ring.

## Behaviour

An ordinary signal is quick, a beast’s heavier and a dark signal broken. Use cadence as well as colour. Keep travel cost and clear time visually distinct from a threat. Keep names and numbers still while the signal moves.

## Review

Compare on, back and risked routes. Scrub several phases and check the reading at the slowest point. A moving trace should still end at the selected destination after the cursor moves.

## Related

[Route selection](routes.md) · [Field overlays](field.md) · [The PET in motion](language.md)
