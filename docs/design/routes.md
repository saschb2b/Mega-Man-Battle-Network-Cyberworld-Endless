---
type: Screen
title: "Route selection"
description: "Compare the ways on the pad and let the player trace the selected way to its destination."
tags: [design, pet, ui]
group: Screens
symbols: ["director_draw_fork", "fork_link", "look_navigator_page"]
stories: ["route", "revisit", "fork", "train", "missed"]
roles: ["LOOK_BAND", "LOOK_GOLD", "LOOK_NAVY_LO", "LOOK_TEXT", "LOOK_NAV_H", "LOOK_NAV_LINE"]
ja_rules: {"Usage": "各ルートの費用と特徴を比べます。選択行から図の枠をたどり、警告を読みます。", "Avoid": "未登場の相手を名指しすると正体が分かってしまいます。信号の強さと判明している立ち寄り先だけを出します。", "Accessibility": "経路を静止させて消音し、選択行、終点の枠、警告が一致するか見ます。最長の地名と費用を並べて読みます。", "Behaviour": "枠、金色の印、矢印を同じ行に結びます。未知の行き先と失った信号を区別し、戦利品は約束しません。ナビが感知できることだけを伝えます。", "Review": "再訪に移り最初のタブに戻り、費用のかかる道と封じられた3行目を確認します。携帯機の大きさで、経路が止まっても読めるかを見ます。"}
site: {"story": "fork", "label": ["Risk", "危険な道"], "also": {"missed": ["Signal lost", "失われた信号"]}}
ja: ["ルート選択", "パネルの上で道を比べ、選んだルートを目的地までたどれます。", "画面名はROUTE。別のページがあるときだけタブを出し、移動先に対応するボタンを表示します。名前と費用は同じ行に、立ち寄り先はその下に置きます。3行のときは選択行だけが2行目を開きます。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T03:05:00Z }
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

## Usage

Use the route list to compare the cost and character of each way forward. Follow the selected row to the bracket in the diagram before reading the warning.

## Structure

Keep ROUTE above the stripes. Show the tabs only when another page exists. Put the mapped shoulder on the other tab. Let the name and cost share the first line and put stops below. Three rows have room for one second line, so the selected row opens and the others close to their name. Reserve the strip by the Navigator for HP and page position.

## Avoid

Naming an unseen guardian in a preview spoils the reveal. Show the strength of the signal and only the stops the player can know.

## Behaviour

Join the bracket, gold plate and arrow to one selection. Distinguish an unknown destination from a lost signal. Do not promise loot. The Navigator reads what MegaMan can sense.

## Accessibility

Freeze the trace and mute the audio. Check that the selected row, the bracketed endpoint and the warning still agree. Read the cost beside the longest destination.

## Review

Turn to revisits, return to the first tab, select the costly way and inspect the sealed third row. Check the motion at handheld size and keep the path legible when it stops.

## Related

[Signals and uncertainty](signals.md) · [Lists and focus](lists.md) · [Navigator and information](navigator.md)
