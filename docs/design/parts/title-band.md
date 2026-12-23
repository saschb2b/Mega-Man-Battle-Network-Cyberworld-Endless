---
type: Component
title: "Title band"
description: "The band tells the player which screen is open."
tags: [design, pet, ui]
group: Components
symbols: ["look_screen", "look_band", "look_band_space", "look_stripes"]
roles: ["LOOK_BAND", "LOOK_BAND_H", "LOOK_GREEN", "LOOK_RAIL"]
contains: ["screen-name", "count"]
variants:
  setup: [5, 0, 230, 15, ["Page name only", "画面名のみ"]]
  log: [5, 0, 230, 15, ["Name with a collection count", "画面名と収集数"]]
  map: [5, 0, 230, 15, ["Place as the title", "地名が見出し"]]
  lower: [0, 0, 320, 22, ["Second display · location at right", "サブ画面・右に場所"]]
  item: [5, 0, 230, 15, ["Original · KeyItem", "原作・キーアイテム"]]
  route: [5, 0, 230, 15, ["Route with tabs", "タブ付きのルート"]]
  fork: [5, 0, 230, 15, ["Route without tabs", "タブのないルート"]]
  revisit: [5, 0, 230, 15, ["Revisit page", "再訪ページ"]]
  display: [5, 0, 230, 15, ["Options · Display", "設定・画面"]]
  audio: [5, 0, 230, 15, ["Options · Audio", "設定・音声"]]
  game: [5, 0, 230, 15, ["Options · Game", "設定・ゲーム"]]
  result: [5, 0, 230, 15, ["Result", "結果"]]
  den: [5, 0, 230, 15, ["Virus Den", "ウイルスの庭"]]
  den-dive: [5, 0, 230, 15, ["Virus Den · this dive", "ウイルスの庭・ダイブ中"]]
  looks: [5, 0, 230, 15, ["Colours", "カラー"]]
  trade: [5, 0, 230, 15, ["Chip Trade", "チップ交換"]]
  library: [5, 0, 230, 15, ["Library · counts", "ライブラリ・収集数"]]
  gift: [5, 0, 230, 15, ["Dive Gift · memory", "ギフト・メモリ"]]
  chip: [5, 0, 230, 15, ["Dive Gift · keyboard", "ギフト・キー"]]
  chip-pad: [5, 0, 230, 15, ["Dive Gift · controller", "ギフト・パッド"]]
  program: [5, 0, 230, 15, ["Dive Gift · program", "ギフト・プログラム"]]
  reroll: [5, 0, 230, 15, ["Dive Gift · confirmation", "ギフト・確認"]]
  records: [5, 0, 230, 15, ["Records · same title", "記録・同じ見出し"]]
  missed: [5, 0, 230, 15, ["Route · signal lost", "ルート・信号消失"]]
  request: [5, 0, 230, 15, ["Request BBS", "依頼掲示板"]]
  recording: [5, 0, 230, 15, ["Jukebox", "ジュークボックス"]]
  vault: [5, 0, 230, 15, ["Chip Vault", "チップ金庫"]]
  spares: [5, 0, 230, 15, ["Trade list", "交換リスト"]]
  defaults: [5, 0, 230, 15, ["Options · reset", "設定・初期化"]]
ja: ["タイトル帯", "どの画面を開いているかを示します。", "画面名は一つです。子画面では名前を入れ替え、2本の斜線を残します。", "階層表示や操作名を斜線に重ねません。操作は対象のそばに移します。", "メインの帯の下には1ピクセルの区切りがあり、左右にレールが続きます。名前と数は斜線の手前までに収めます。ダイブ中の庭のTHIS DIVEのように、いつまで残るかを示す言葉も同じです。入りきらない見出しには付けません。", "最小表示で短い名前と長い名前を試し、タイトル、数、斜線が重ならないか見ます。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T19:09:14Z }
sources:
  - resource: docs/design/frames.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-setup.png
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-map.png
  - resource: docs/screenshots/ui-lower.png
  - resource: docs/screenshots/ui-item.png
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-fork.png
  - resource: docs/screenshots/ui-revisit.png
  - resource: docs/screenshots/ui-display.png
  - resource: docs/screenshots/ui-audio.png
  - resource: docs/screenshots/ui-game.png
  - resource: docs/screenshots/ui-result.png
  - resource: docs/screenshots/ui-den.png
  - resource: docs/screenshots/ui-den-dive.png
  - resource: docs/screenshots/ui-looks.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-library.png
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-program.png
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-records.png
  - resource: docs/screenshots/ui-missed.png
  - resource: docs/screenshots/ui-request.png
  - resource: docs/screenshots/ui-recording.png
  - resource: docs/screenshots/ui-vault.png
  - resource: docs/screenshots/ui-spares.png
  - resource: docs/screenshots/ui-defaults.png
---

# Title band

The band tells the player which screen is open.

## Specs

The main band is followed by a one-pixel divider. Rails run down the sides. The title and an optional count must end before the stripes start. So must a word on how long the page’s things last, as THIS DIVE in the Den on a weekly dive. A title too long for it goes without.

## Do

Use one name. Let a child page take over the band and keep both diagonal stripes legible.

## Don’t

Don’t add a breadcrumb or lay an action over the stripes. Move the action beside its target.

## Accessibility

At the smallest display size, check that the title, optional counter and diagonal lines stay separate for both a short and a long name.

## Related

See [Frames and title bands](../frames.md) for behaviour and review checks. Compare [Page tabs](page-tabs.md).
