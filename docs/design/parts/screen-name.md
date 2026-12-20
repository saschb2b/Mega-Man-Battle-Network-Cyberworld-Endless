---
type: Component
title: "Screen name"
description: "The heavy capitals at the left identify the current task or place."
tags: [design, pet, ui]
group: Atoms
symbols: ["look_title", "look_title_width"]
roles: ["LOOK_PAGE", "LOOK_BAND_H"]
contains: []
variants:
  route: [13, 1, 43, 13, ["Task · Route", "作業・ルート"]]
  log: [13, 1, 57, 13, ["Short name beside a count", "数の隣の短い名前"]]
  map: [13, 1, 66, 13, ["Place · End Area 2", "場所・エンドエリア2"]]
  setup: [13, 1, 91, 13, ["Longer name · Jack-in Setup", "長い画面名・準備"]]
  gift: [13, 1, 64, 13, ["Task · Dive Gift", "作業・ギフト"]]
  trade: [13, 1, 72, 13, ["Task · Chip Trade", "作業・チップ交換"]]
  result: [13, 1, 55, 13, ["Task · Result", "作業・結果"]]
ja: ["画面名", "左上の太い大文字で現在の作業や場所を示します。", "数値を置く前に画面名を測ります。リストが変わってもROUTEを残します。", "子画面に親の名前を重ねたり、斜線に別の見出しを置いたりしません。", "太い大文字を1行で測ります。メイン画面では帯の端に2本の斜線を残します。", "原寸で長い名前と最大の数を読みます。子画面を開き直し、選択を動かす前に画面の目的が分かるか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:02:00Z }
sources:
  - resource: docs/design/type-and-space.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-map.png
  - resource: docs/screenshots/ui-setup.png
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-result.png
---

# Screen name

The heavy capitals at the left identify the current task or place.

## Specs

Use the measured title width and a single line of heavy capitals. On a primary page leave the band’s far end for the two stripes.

## Do

Measure the name before placing a count. Keep ROUTE in place as the player changes lists.

## Don’t

Don’t repeat the parent name on a child page or fill the stripes with a second heading.

## Accessibility

Read a long title beside the largest count at native resolution. Reopen a child page and identify the new task before moving focus.

## Related

See [Type and spacing](../type-and-space.md) for behaviour and review checks. Compare [Title band](title-band.md).
