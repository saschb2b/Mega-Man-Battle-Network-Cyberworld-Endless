---
type: Component
title: "Value arrows"
description: "Small arrows next to a setting show which way its value can change."
tags: [design, pet, ui]
group: Atoms
symbols: ["look_pointer"]
roles: ["LOOK_ADJUST", "LOOK_GOLD", "LOOK_DIM"]
contains: []
variants:
  audio: [180, 42, 39, 15, ["Number · music volume", "数値・音量"]]
  display: [178, 42, 42, 15, ["Switch · fullscreen", "切替・全画面"]]
  game: [178, 55, 42, 15, ["Factor · fast forward", "倍率・早送り"]]
  looks: [109, 38, 36, 17, ["Preset · Look A", "プリセット・外見A"]]
  setup: [136, 52, 81, 17, ["Difficulty · Standard", "難易度・標準"]]
ja: ["調整の矢印", "値の隣の小さな矢印は変更できる方向を示します。", "実際の値の幅に合わせて矢印を置き、範囲の両端でも収まるようにします。", "選べない方向は表示しません。操作設定は別の画面を開くため進む矢印だけです。", "設定では右端に値の幅を取り、サイズ4の印を2つ描きます。子画面はサイズ3の矢印1つです。どちらもlook_pointerを使います。", "同じ画面の操作設定と早送りを比べます。印の数と向きだけで、開く項目と調整する項目が分かりますか。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/lists.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-audio.png
  - resource: docs/screenshots/ui-display.png
  - resource: docs/screenshots/ui-game.png
  - resource: docs/screenshots/ui-looks.png
  - resource: docs/screenshots/ui-setup.png
---

# Value arrows

Small arrows next to a setting show which way its value can change.

## Specs

Options measures the value at the right edge, then draws two size-4 pointers. A child page uses one size-3 chevron. Both use look_pointer.

## Do

Place the pointers against the measured value. Leave room for both ends of the range.

## Don’t

Don’t show an unavailable direction. A forward arrow on Controls opens a page, so it stands alone.

## Accessibility

Compare Controls and Fast forward on the same page. Can you tell which opens and which adjusts using just the number and direction of the marks?

## Related

See [Lists and focus](../lists.md) for behaviour and review checks. Compare [Page tabs](page-tabs.md).
