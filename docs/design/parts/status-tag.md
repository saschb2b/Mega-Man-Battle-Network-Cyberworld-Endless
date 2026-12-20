---
type: Component
title: "Status tag"
description: "A small strip label qualifies the message or names its available action."
tags: [design, pet, ui]
group: Atoms
symbols: ["look_tag", "control_tag"]
roles: ["LOOK_CAPS_H", "LOOK_BAND", "LOOK_PAGE", "LOOK_NAVY_LO"]
contains: []
variants:
  log: [71, 94, 161, 13, ["Grade and PIN share the strip", "等級とピン留め"]]
  chip: [140, 95, 93, 11, ["Origin · From the archive", "出所・アーカイブ"]]
  den: [141, 105, 93, 13, ["Context · partner chip", "対象・パートナーチップ"]]
  request: [149, 95, 84, 11, ["Progress · one quest", "進捗・依頼"]]
  route: [150, 94, 82, 13, ["Current and maximum HP", "現在と最大のHP"]]
  display: [167, 90, 66, 13, ["Bound action · reset", "操作・初期化"]]
  result: [7, 115, 83, 11, ["Bound action · save video", "操作・動画保存"]]
ja: ["状態ラベル", "説明の補足や実行できる操作を小さなラベルに収めます。", "ナビログでは等級と操作を両端に置き、間に状態を収めます。", "等級をボタンのように見せません。割り当てを添えるのは操作だけです。", "小さな大文字の幅を測ります。ナビログの等級と操作にはラベルの幅に12ピクセルを足して確保します。", "STANDARDとUNPINを並べ、等級、状態、操作を区別でき、話者の1行目に重ならないか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/navigator.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-den.png
  - resource: docs/screenshots/ui-request.png
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-display.png
  - resource: docs/screenshots/ui-result.png
---

# Status tag

A small strip label qualifies the message or names its available action.

## Specs

Measure the small capitals before drawing the tag. A Navi Log grade and action each reserve the width of the label plus 12 pixels.

## Do

Reserve the outside edges for grade and action in Navi Log. Give status only the space that remains between them.

## Don’t

Don’t make a grade look like a binding. Only an action needs the player’s key.

## Accessibility

Check STANDARD with UNPIN. Read the grade, state and action separately and make sure no word covers the speaker’s first line.

## Related

See [Navigator and information](../navigator.md) for behaviour and review checks. Compare [Count](count.md).
