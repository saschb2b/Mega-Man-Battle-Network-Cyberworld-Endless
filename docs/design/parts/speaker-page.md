---
type: Component
title: "Navigator page"
description: "A speaker explains the selection, its effect or the next decision."
tags: [design, pet, ui]
group: Components
symbols: ["look_navigator", "look_navigator_page"]
roles: ["LOOK_NAV_H", "LOOK_NAV_LINE", "LOOK_PAGE", "LOOK_INK"]
contains: ["face-slot", "status-tag"]
variants:
  gift: [5, 96, 230, 59, ["Full width · effect of a gift", "全幅・ギフトの効果"]]
  route: [67, 94, 168, 61, ["Compact · HP and signal", "小型・HPと信号"]]
  log: [5, 94, 230, 61, ["Grade, goal and action", "等級と目標と操作"]]
  chip: [5, 96, 230, 59, ["Description and combination", "説明と組み合わせ"]]
  chip-pad: [5, 96, 230, 59, ["Controller · same description", "パッド・同じ説明"]]
  program: [5, 96, 230, 59, ["Program effect", "プログラムの効果"]]
  fork: [67, 94, 168, 61, ["Risk warning", "危険の警告"]]
  revisit: [67, 94, 168, 61, ["Return destination", "戻る場所"]]
  trade: [5, 96, 230, 59, ["Spoken question", "話者のいる質問"]]
  request: [5, 94, 230, 61, ["Request · courier and objective", "依頼・配達員と目標"]]
  missed: [67, 94, 168, 61, ["Lost signal · character response", "失われた信号への反応"]]
ja: ["ナビ欄", "話し手が選択内容や効果、次の判断について説明します。", "最初に顔の幅を取り、帯には状態と操作、顔の隣には最大3行を置きます。", "顔や長い等級、キー表示で最終行を押し出したり数字を隠したりしません。", "標準では左に顔、右に最大3行を置きます。ルートとナビログは61ピクセルの枠に少し高い補足帯があります。", "顔が出ている間に選択を替え、文、顔、状態がそろって変化し、3行目が顔に重ならないか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/navigator.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-program.png
  - resource: docs/screenshots/ui-fork.png
  - resource: docs/screenshots/ui-revisit.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-request.png
  - resource: docs/screenshots/ui-missed.png
---

# Navigator page

A speaker explains the selection, its effect or the next decision.

## Specs

The standard layout reserves a face on the left and up to three lines on the right. Route and Navi Log use a 61-pixel box with a taller metadata strip.

## Do

Make room for the face first. Reserve the strip for status and actions, then fit up to three lines beside the portrait.

## Don’t

Don’t let a portrait, a long grade or a binding displace the final line or cover a number.

## Accessibility

Move selection while the portrait is visible. Check that the words, portrait and status change together and the third line never crosses the portrait.

## Related

See [Navigator and information](../navigator.md) for behaviour and review checks. Compare [Information box](information-box.md).
