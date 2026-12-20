---
type: Component
title: "Arrival and reveal"
description: "An arrival names the area. A reveal gives a known opponent the foreground."
tags: [design, pet, ui]
group: Screen patterns
symbols: ["cinema_draw", "cinema_note_box"]
roles: ["LOOK_TEXT", "LOOK_PANEL_GOLD"]
contains: ["field-notice"]
variants:
  act: [0, 36, 240, 88, ["Act · unknown guardian", "章・未知のガーディアン"]]
  arrival: [0, 43, 240, 71, ["Area · name and motto", "エリア・名前と標語"]]
  guardian: [0, 116, 240, 44, ["Reveal · name and epithet", "登場・名前と二つ名"]]
ja: ["到着と登場", "到着では地名、登場では判明した相手を大きく示します。", "静止中に場所を読めるようにし、相手の名前は登場してから示します。", "未確認の信号を実名にせず、セーブ通知で地名を隠しません。", "章や場所を中央の帯に、標語を下に置きます。判明した相手の登場では姿と名前を別の領域に置きます。", "消音して静止中に止め、動きや色に頼らず名前、警告、セーブの表示を確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:02:00Z }
sources:
  - resource: docs/design/field.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-act.png
  - resource: docs/screenshots/ui-arrival.png
  - resource: docs/screenshots/ui-guardian.png
---

# Arrival and reveal

An arrival names the area. A reveal gives a known opponent the foreground.

## Specs

The act or location occupies the centre band. The motto sits below it. A known guardian has a dedicated reveal with the opponent and title in separate areas.

## Do

Keep the place readable through the hold. Give a guardian a name only once the encounter reveals it.

## Don’t

Don’t turn an unknown signal into a named encounter or let a save notice cover the area name.

## Accessibility

Watch with audio muted. Stop at the readable hold and find the name, warning and saved message without relying on motion or colour.

## Related

See [Field overlays](../field.md) for behaviour and review checks. Compare [Field notice](field-notice.md).
