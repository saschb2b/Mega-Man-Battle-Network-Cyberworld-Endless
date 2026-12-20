---
type: Component
title: "Information box"
description: "This area explains the selected item or setting without a speaker."
tags: [design, pet, ui]
group: Components
symbols: ["look_info", "look_tag"]
roles: ["LOOK_GREEN_HI", "LOOK_PAGE", "LOOK_INK", "LOOK_LINE"]
contains: ["status-tag", "key-face"]
variants:
  audio: [5, 90, 230, 65, ["One-line explanation", "1行の説明"]]
  display: [5, 90, 230, 65, ["Preview beside the effect", "見本と効果"]]
  game: [5, 90, 230, 65, ["Wrapped control names", "折り返した操作名"]]
  looks: [5, 116, 230, 39, ["Short appearance note", "外見の短い説明"]]
  setup: [5, 104, 230, 51, ["Explanation and action", "説明と操作"]]
  den: [5, 104, 230, 51, ["Action at the point of use", "対象のそばの操作"]]
  item: [5, 96, 230, 59, ["Original · item facts", "原作・アイテム情報"]]
  result: [5, 116, 230, 39, ["Run summary", "結果のまとめ"]]
  records: [5, 106, 230, 49, ["Run seed and log action", "シードとログ操作"]]
  vault: [5, 104, 230, 51, ["Locked · missing requirement", "施錠中・不足条件"]]
ja: ["説明欄", "選んだ項目や設定を話し手なしで説明します。", "選択に合わせて説明を替え、見本がある場合は効果をその横に示します。", "機械的な設定に話す顔を付けません。誰かが話す場合はナビ欄を使います。", "白い本文はラベル帯の下です。キーの幅を取ってから折り返し、画面設定は見本の横の残り幅を使います。", "240×160で最長の説明を出し、行を替えても末尾と初期化キーが読めるか確認します。見本を隠してもう一度読みます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/navigator.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-audio.png
  - resource: docs/screenshots/ui-display.png
  - resource: docs/screenshots/ui-game.png
  - resource: docs/screenshots/ui-looks.png
  - resource: docs/screenshots/ui-setup.png
  - resource: docs/screenshots/ui-den.png
  - resource: docs/screenshots/ui-item.png
  - resource: docs/screenshots/ui-result.png
  - resource: docs/screenshots/ui-records.png
  - resource: docs/screenshots/ui-vault.png
---

# Information box

This area explains the selected item or setting without a speaker.

## Specs

The white page starts below the optional label strip. Reserve the shortcut before wrapping text. Display uses the remaining width beside the live scene.

## Do

Let the description follow focus. Keep a setting’s effect beside the live preview when one is available.

## Don’t

Don’t give a mechanical setting a speaking portrait. Use a Navigator when a character has something to say.

## Accessibility

Use the longest setting description at 240 × 160. Check the final line and the reset key while changing rows. Read it again with the preview covered.

## Related

See [Navigator and information](../navigator.md) for behaviour and review checks. Compare [Navigator page](speaker-page.md).
