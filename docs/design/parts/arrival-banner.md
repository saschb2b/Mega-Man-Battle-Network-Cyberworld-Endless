---
type: Component
title: "Arrival and reveal"
description: "An arrival names the area. A reveal gives a known opponent the foreground. A ribbon marks a request paid."
tags: [design, pet, ui]
group: Screen patterns
symbols: ["cinema_draw", "director_draw_request_clear"]
roles: ["LOOK_TEXT", "LOOK_PANEL_GOLD"]
contains: []
variants:
  act: [0, 36, 240, 88, ["Act · unknown guardian", "章・未知のガーディアン"]]
  dive: [0, 36, 240, 88, ["Dive · the week’s net", "ダイブ・今週のネット"]]
  arrival: [0, 43, 240, 71, ["Area · name and motto", "エリア・名前と標語"]]
  guardian: [0, 116, 240, 44, ["Reveal · name and epithet", "登場・名前と二つ名"]]
  clear: [11, 19, 218, 46, ["Completion · request paid", "達成・依頼の報酬"]]
ja: ["到着と登場", "到着では地名、登場では判明した相手を大きく示し、達成した依頼は帯で祝います。", "静止中に場所を読めるようにし、相手の名前は登場してから示します。達成の帯が終わってから次の知らせを出します。", "未確認の信号を実名にせず、帯が出ている間はデータカプセルに何も出しません。", "章や場所を中央の帯に、標語を下に置きます。今週のダイブでは帯にダイブの名前、上に地名、下に決まりごとを置きます。判明した相手の登場では姿と名前を別の領域に置きます。達成の帯は依頼名を示し、入力を求めません。", "消音して静止中に止め、動きや色に頼らず名前、警告、依頼名を確認します。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T19:09:14Z }
sources:
  - resource: docs/design/field.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-act.png
  - resource: docs/screenshots/ui-dive.png
  - resource: docs/screenshots/ui-arrival.png
  - resource: docs/screenshots/ui-guardian.png
  - resource: docs/screenshots/ui-clear.png
---

# Arrival and reveal

An arrival names the area. A reveal gives a known opponent the foreground. A ribbon marks a request paid.

## Specs

The act or location occupies the centre band. The motto sits below it. The week’s dive has its own name there, the area over it and its rule for a motto. A known guardian has a dedicated reveal with the opponent and title in separate areas. The completion ribbon carries the request’s name and asks for no input.

## Do

Keep the place readable through the hold. Give a guardian a name only once the encounter reveals it. Let the ribbon finish before other news comes.

## Don’t

Don’t turn an unknown signal into a named encounter or let the capsule tell news while a banner is up.

## Accessibility

Watch with audio muted. Stop at the readable hold and find the name, the warning and the request without relying on motion or colour.

## Related

See [Field overlays](../field.md) for behaviour and review checks. Compare [Data Capsule](data-capsule.md).
