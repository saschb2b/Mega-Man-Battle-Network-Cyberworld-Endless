---
type: Component
title: "Companion frame"
description: "The companion display keeps the current place and resources above a changing panel."
tags: [design, pet, ui]
group: Components
symbols: ["second_frame", "second_frame_body", "second_frame_rest", "second_stripes"]
roles: ["LOOK_BAND", "LOOK_GREEN", "LOOK_EDGE", "LOOK_EDGE_HI", "LOOK_EDGE_LO"]
contains: ["resource-strip", "companion-detail"]
variants:
  lower: [0, 0, 320, 44, ["Folder · at home", "フォルダ・自宅"]]
  custom: [0, 0, 320, 44, ["Battle · area and layer", "バトル・場所と階層"]]
  second-library: [48, 264, 320, 44, ["Two displays · Library", "2画面・ライブラリ"]]
  second-status: [48, 264, 320, 44, ["Two displays · Status", "2画面・ステータス"]]
  second-mail: [48, 264, 320, 44, ["Two displays · Mail", "2画面・メール"]]
  second-shop: [48, 264, 320, 44, ["Two displays · Shop", "2画面・ショップ"]]
  second-navicust: [48, 264, 320, 44, ["Two displays · NaviCust", "2画面・ナビカス"]]
  second-town: [48, 264, 320, 44, ["Two displays · Home", "2画面・自宅"]]
ja: ["サブ画面の外枠", "サブ画面では変化するパネルの上に現在地と資源を残します。", "サブ画面用の内枠を使います。周回中はメインが切り替わってもHP、ゼニー、バグのかけらを同じ位置に保ちます。", "メインのレールを拡大せず、別の選択も作りません。サブ画面はメインに従います。", "サブ画面の見出しは20ピクセルで、y=24から高さ16の資源帯が入ります。本文は周回中ならy=44、周回外ならy=26からです。", "メインを切り替えてから下を見て、見出しと選択が一致するか確認します。サブ画面を見なくてもメインを操作できるか試します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/second-screen.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-lower.png
  - resource: docs/screenshots/ui-custom.png
  - resource: docs/screenshots/second-library.png
  - resource: docs/screenshots/second-status.png
  - resource: docs/screenshots/second-mail.png
  - resource: docs/screenshots/second-shop.png
  - resource: docs/screenshots/second-navicust.png
  - resource: docs/screenshots/second-town.png
---

# Companion frame

The companion display keeps the current place and resources above a changing panel.

## Specs

The lower display has a 20-pixel header and a 16-pixel resource strip at y = 24. The run panel begins at y = 44. Outside a run, the body starts at y = 26.

## Do

Use the lower display’s body rectangle. During a run keep HP, Zenny and BugFrags in fixed slots as the primary screen changes.

## Don’t

Don’t scale up the primary rails or invent a second selection. The companion follows the main screen.

## Accessibility

Switch the primary page, then look down. Confirm the lower title and selected object match. Verify the primary display remains usable when the companion is out of sight.

## Related

See [Second display](../second-screen.md) for behaviour and review checks. Compare [PET screen frame](screen-frame.md).
