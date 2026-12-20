---
type: Component
title: "Portrait slot"
description: "A face identifies the speaker or shows how a chosen look will appear."
tags: [design, pet, ui]
group: Atoms
symbols: ["look_navigator_page", "looks_preview_draw"]
roles: ["LOOK_NAV_H", "LOOK_NAV_LINE"]
contains: []
variants:
  gift: [8, 104, 40, 48, ["Navigator · full width page", "ナビ・全幅のページ"]]
  route: [70, 104, 40, 48, ["Navigator · beside the trace", "ナビ・経路の横"]]
  looks: [10, 21, 45, 52, ["Appearance preview", "外見の見本"]]
  invitation: [177, 30, 45, 52, ["Challenger", "挑戦者"]]
  chip: [8, 104, 40, 48, ["Chip description", "チップ説明"]]
  chip-pad: [8, 104, 40, 48, ["Controller · same speaker", "パッド・同じ話者"]]
  trade: [8, 104, 40, 48, ["Question · spoken", "話し手のいる質問"]]
  program: [8, 104, 40, 48, ["Program description", "プログラムの説明"]]
  log: [8, 104, 40, 48, ["Goal description", "目標の説明"]]
  fork: [70, 104, 40, 48, ["Risk warning", "危険の警告"]]
  revisit: [70, 104, 40, 48, ["Travel guidance", "移動の案内"]]
  request: [8, 104, 40, 48, ["Request BBS · Mr. Prog", "掲示板・プログラムくん"]]
  missed: [70, 104, 40, 48, ["Message for the lost route", "失われた道の説明"]]
  accept: [177, 30, 45, 52, ["Rival · same face after selection", "ライバル・選択後も同じ顔"]]
ja: ["顔の枠", "顔で話し手を示したり、選んだ外見を確認したりします。", "通常の静止した顔は40×48の枠に保ち、話し手と文を同時に替えます。", "無言の説明で口を動かしたり、システムの自動通知に顔を付けたりしません。", "標準のナビの顔は40×48です。ライバルと外見の見本には専用の枠があります。姿勢が変わっても中心を固定します。", "各姿勢で止め、行頭を隠さず、切替の動きを見なくても話者の変更が分かるか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/portraits.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-looks.png
  - resource: docs/screenshots/ui-invitation.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-program.png
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-fork.png
  - resource: docs/screenshots/ui-revisit.png
  - resource: docs/screenshots/ui-request.png
  - resource: docs/screenshots/ui-missed.png
  - resource: docs/screenshots/ui-accept.png
---

# Portrait slot

A face identifies the speaker or shows how a chosen look will appear.

## Specs

A standard Navigator face occupies 40 × 48 logical pixels. The rival and appearance previews have their own frames. Keep the centre fixed through pose changes.

## Do

Keep a resting face in the standard 40 × 48 slot. Change the speaker and the text together.

## Don’t

Don’t animate a silent information page as speech or attach a portrait to an automatic system message.

## Accessibility

Freeze at each pose. Check the face never hides the first character and that a change of speaker is apparent even without the transition.

## Related

See [Portraits and speakers](../portraits.md) for behaviour and review checks. Compare [Information box](information-box.md).
