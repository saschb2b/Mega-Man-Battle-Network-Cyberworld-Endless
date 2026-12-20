---
type: Component
title: "Emblem slot"
description: "A small badge identifies the same achievement in a collection and an earned notice."
tags: [design, pet, ui]
group: Atoms
symbols: ["emblem_slot", "emblem_card"]
roles: ["LOOK_PANEL_GOLD", "LOOK_SHADE", "LOOK_NAVY_LO"]
contains: []
variants:
  log: [84, 33, 32, 30, ["Focused cell · corners", "選択中のマス・四隅"]]
  emblem: [6, 116, 25, 27, ["Earned · field notice", "獲得・フィールド通知"]]
  hold: [6, 116, 25, 27, ["Hold · badge stays in place", "長押し中も印を固定"]]
ja: ["エンブレム枠", "一覧と獲得通知で同じ実績を小さなバッジで示します。", "一覧では四隅で選択を示し、通知では獲得した印と名前を並べます。", "通知の印にカーソルを付けず、実績にチップの威力やコードを付けません。", "16×16のアイコンの下に等級を示す端子が3つあります。獲得の縁、選択の四隅、ピンは別々の状態です。", "消音して未獲得から獲得済みへ移動します。端子の数を読み、縁の色に頼らず四隅で選択を探します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:02:00Z }
sources:
  - resource: docs/design/progress.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-emblem.png
  - resource: docs/screenshots/ui-hold.png
---

# Emblem slot

A small badge identifies the same achievement in a collection and an earned notice.

## Specs

A 16 × 16 icon sits above three grade contacts. The earned rim, focus corners and pinned mark convey separate states.

## Do

Use focus corners in the grid. Keep the earned symbol beside its name when it moves into the field notice.

## Don’t

Don’t give a passive badge a grid cursor or show a chip’s power and code on an achievement.

## Accessibility

Move from a locked cell to an earned one with sound off. Count the lit contacts and locate focus by corners without interpreting the rim colour.

## Related

See [Navi Log and Request BBS](../progress.md) for behaviour and review checks. Compare [Item preview](item-preview.md).
