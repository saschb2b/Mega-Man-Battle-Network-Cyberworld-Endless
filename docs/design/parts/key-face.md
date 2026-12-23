---
type: Component
title: "Key face"
description: "The face identifies the current binding for an action the player may need to discover."
tags: [design, pet, ui]
group: Atoms
symbols: ["control_key", "control_key_width", "control_tag", "control_tag_width"]
roles: ["LOOK_PAGE", "LOOK_INK"]
contains: []
variants:
  chip: [81, 77, 19, 18, ["Keyboard · E", "キーボード・E"]]
  chip-pad: [81, 77, 19, 18, ["Controller · RB", "パッド・RB"]]
  route: [127, 14, 21, 18, ["Other tab · E", "別のタブ・E"]]
  revisit: [30, 14, 21, 18, ["Return tab · Q", "戻るタブ・Q"]]
  emblem: [163, 4, 13, 13, ["Open the Navi Log on it", "ナビログで確認"]]
  den: [11, 130, 19, 19, ["Action beside the hint", "説明のそばの操作"]]
  gift: [81, 77, 19, 18, ["Reroll · memory selected", "引き直し・メモリ"]]
  program: [81, 77, 19, 18, ["Reroll · program selected", "引き直し・プログラム"]]
  reroll: [81, 77, 19, 18, ["Action in progress", "確認中の操作"]]
  result: [8, 114, 18, 14, ["Save video", "動画を保存"]]
ja: ["キー表示", "見つけにくい操作の現在の割り当てを示します。", "使用中の機器と割り当てから幅を測り、同じ引き直しをキーとパッドで比べます。", "MachGun3のBをボタンにしません。どの機器でもチップコードは文字のままです。", "現在の割り当てを取得し、キー単体ならcontrol_key_width、ラベル付きの帯ならcontrol_tag_widthで測ります。", "同じ候補でキーからパッドに替え、形と文字を確認します。長いキー名でも操作が見えるか試します。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T21:42:35Z }
sources:
  - resource: docs/design/shortcuts.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-revisit.png
  - resource: docs/screenshots/ui-emblem.png
  - resource: docs/screenshots/ui-den.png
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-program.png
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-result.png
---

# Key face

The face identifies the current binding for an action the player may need to discover.

## Specs

Resolve the active binding first. Measure it with control_key_width for a standalone key or control_tag_width for a labelled strip.

## Do

Read the active device and measure the bound key. Compare the same Reroll action on a keyboard and controller.

## Don’t

Don’t turn the B beside MachGun3 into a button. It is the chip code and stays a letter on every device.

## Accessibility

Switch from keyboard to pad while reading the same offer. Check the key’s shape and text together. Try a long remap and confirm that it leaves the action visible.

## Related

See [Mapped actions](../shortcuts.md) for behaviour and review checks. Compare [Item preview](item-preview.md).
