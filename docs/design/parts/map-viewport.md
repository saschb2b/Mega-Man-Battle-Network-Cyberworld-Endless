---
type: Component
title: "Map viewport"
description: "A framed viewport holds the projected area, route and position marks beneath the place name."
tags: [design, pet, ui]
group: Screen patterns
symbols: ["director_draw_map", "director_draw_layer_map"]
roles: ["LOOK_NAVY", "LOOK_TEXT", "LOOK_RAIL"]
contains: ["screen-frame", "screen-name", "count"]
variants:
  map: [8, 17, 224, 136, ["Map · grid, route and position", "マップ・地形と経路と位置"]]
ja: ["マップ表示", "地名の下の枠に地形、経路、位置の印を収めます。", "地図には本文領域を使い、数は隅に置き、経路と印を同じ座標系で描きます。", "地図の印を行カーソルにせず、選択用の経路図を縮尺地図に使いません。", "地図枠は本文の左右から3ピクセル、上下から2ピクセル内側です。地形、現在地、目的地を同じ座標系で示します。", "静止画で現在地と数を探し、表示範囲の端を確認します。閉じるとフィールドの操作が戻るか試します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/field.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-map.png
---

# Map viewport

A framed viewport holds the projected area, route and position marks beneath the place name.

## Specs

The map box sits three pixels inside each side of the screen body and two inside its top and bottom. Terrain, position and goal marks share its projection.

## Do

Use the screen body for the map. Keep the counter in a corner and project paths and markers through the same view.

## Don’t

Don’t treat a map marker as a list cursor or reuse the route-choice diagram as a scale map.

## Accessibility

Find the current position and the count on a still frame. Check each edge of the viewport, then close the map and verify field control returns.

## Related

See [Field overlays](../field.md) for behaviour and review checks. Compare [Count](count.md).
