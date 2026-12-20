---
type: Motion
title: "Signals and uncertainty"
description: "Show the presence and character of a threat without giving away an unseen guardian."
tags: [design, pet, ui]
group: Motion
symbols: ["fork_link", "fork_panel_wave", "director_draw_fork", "cinema_draw"]
stories: ["route", "revisit", "fork", "act", "arrival", "guardian"]
roles: ["LOOK_GOLD", "LOOK_NAVY", "LOOK_TEXT"]
ja_rules: {"Usage": "未知の気配は動く信号で示します。再訪では青い輪まで道をつなぎ、費用は行き先のそばに残します。", "Avoid": "追加費用を脅威と同じように点滅させると危険に見えます。数値は固定します。", "Accessibility": "最も暗い瞬間に止め、枠から終点をたどり費用を読みます。色相に頼らず既知と未知を区別できるか見ます。", "Behaviour": "通常の信号は速く、獣は重く、闇は途切れます。色とリズムを併用し、移動費とクリアタイムは脅威と区別します。動いても名前と数は止めます。", "Review": "通常、再訪、危険な道を比べます。何段階か止めて最も遅いときにも読めるか、カーソルを移した先に経路がつながるか確認します。"}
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

## Usage

Use a moving signal for an unknown presence. On a revisit, trace the way back to the blue ring while keeping the travel cost beside the destination.

## Structure

Anchor the way in the Net link. Follow the selected gold trace to its destination. At an unknown guardian show a signal. A known destination can use its icon. A revisit leads home to the blue ring.

## Avoid

Giving a travel surcharge the same pulse as a threat makes a price look dangerous. Keep the number steady.

## Behaviour

An ordinary signal is quick, a beast’s heavier and a dark signal broken. Use cadence as well as colour. Keep travel cost and clear time visually distinct from a threat. Keep names and numbers still while the signal moves.

## Accessibility

Pause at the dimmest phase. Follow the bracket to the endpoint and read the cost. Check whether the player can tell a known destination from an unknown one without hue.

## Review

Compare on, back and risked routes. Scrub several phases and check the reading at the slowest point. A moving trace should still end at the selected destination after the cursor moves.

## Related

[Route selection](routes.md) · [Field overlays](field.md) · [The PET in motion](language.md)
