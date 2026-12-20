---
type: Component
title: "PET screen frame"
description: "The title band, side rails and foot define the area that a full PET page can use."
tags: [design, pet, ui]
group: Components
symbols: ["look_screen", "look_band", "look_stripes"]
roles: ["LOOK_BAND_H", "LOOK_RAIL", "LOOK_BAND", "LOOK_GREEN", "LOOK_METAL_HI", "LOOK_METAL", "LOOK_METAL_LO"]
contains: ["title-band", "screen-name"]
variants:
  route: [5, 15, 230, 140, ["Body · list over two panels", "本文・一覧と2つの下段"]]
  gift: [5, 15, 230, 140, ["Body · preview, offers and message", "本文・見本と候補と説明"]]
  trade: [5, 15, 230, 140, ["Body · exchange and answer", "本文・交換と回答"]]
  setup: [5, 15, 230, 140, ["Body · tabs and form", "本文・タブと項目"]]
  library: [5, 15, 230, 140, ["Body · card and catalogue", "本文・カードと一覧"]]
  looks: [5, 15, 230, 140, ["Body · preview, editor and swatches", "本文・見本と編集と色"]]
  log: [5, 15, 230, 140, ["Body · collection and goal", "本文・一覧と目標"]]
  audio: [5, 15, 230, 140, ["Body · settings", "本文・設定"]]
  display: [5, 15, 230, 140, ["Body · display preview", "本文・画面の見本"]]
  game: [5, 15, 230, 140, ["Body · game options", "本文・ゲーム設定"]]
  den: [5, 15, 230, 140, ["Body · resident and actions", "本文・ウイルスと行動"]]
  map: [5, 15, 230, 140, ["Body · map viewport", "本文・地図"]]
  result: [5, 15, 230, 140, ["Body · outcome and totals", "本文・結果と数"]]
  records: [5, 15, 230, 140, ["Body · records", "本文・記録"]]
  chip: [5, 15, 230, 140, ["Body · chip preview", "本文・チップの見本"]]
  chip-pad: [5, 15, 230, 140, ["Body · same layout on a pad", "本文・パッドでも共通"]]
  program: [5, 15, 230, 140, ["Body · program selection", "本文・プログラム"]]
  reroll: [5, 15, 230, 140, ["Body · in-place question", "本文・その場での確認"]]
  fork: [5, 15, 230, 140, ["Body · unpaged list", "本文・タブなし"]]
  revisit: [5, 15, 230, 140, ["Body · revisit list", "本文・再訪リスト"]]
  missed: [5, 15, 230, 140, ["Body · three routes", "本文・3行の道"]]
ja: ["PETの外枠", "見出しと両側のレールと下枠で画面の本文領域を決めます。", "look_screenが返す内枠に一覧、下の説明、見本を収めます。", "リストを別の外枠で囲んだり、メインのレールをサブ画面へ引き伸ばしたりしません。", "240×160では本文の左上が(5, 15)、大きさが230×140です。下と左右のレールは同じ太さです。", "原寸で末尾、両側のレール、操作できる最初の行を確認します。拡大しても範囲と操作位置が一致するか比べます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:02:00Z }
sources:
  - resource: docs/design/frames.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-setup.png
  - resource: docs/screenshots/ui-library.png
  - resource: docs/screenshots/ui-looks.png
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-audio.png
  - resource: docs/screenshots/ui-display.png
  - resource: docs/screenshots/ui-game.png
  - resource: docs/screenshots/ui-den.png
  - resource: docs/screenshots/ui-map.png
  - resource: docs/screenshots/ui-result.png
  - resource: docs/screenshots/ui-records.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-program.png
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-fork.png
  - resource: docs/screenshots/ui-revisit.png
  - resource: docs/screenshots/ui-missed.png
---

# PET screen frame

The title band, side rails and foot define the area that a full PET page can use.

## Specs

At 240 × 160 the primary body starts at (5, 15) and measures 230 × 140. The bottom rail and the two side rails have the same thickness.

## Do

Use the body returned by look_screen. Place the list, lower message and preview within that rectangle.

## Don’t

Don’t nest a second screen frame around a list or stretch the primary rails onto the companion display.

## Accessibility

Check the lowest line, both rails and the first actionable row at native size. Compare the larger display for the same bounds and input targets.

## Related

See [Frames and title bands](../frames.md) for behaviour and review checks. Compare [Title band](title-band.md).
