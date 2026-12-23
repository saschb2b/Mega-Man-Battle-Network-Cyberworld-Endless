---
type: Component
title: "Stage slide"
description: "The screen over the keynote’s stage gives one feature its name and the way to it."
tags: [design, pet, ui]
group: Screen patterns
symbols: ["slide_draw", "hall_screen"]
roles: ["LOOK_PANEL_GOLD", "LOOK_EDGE", "LOOK_NAVY"]
contains: ["key-face"]
variants:
  keynote: [56, 4, 128, 56, ["Name and the way to it", "名前と見つかる場所"]]
  keynote-fast: [56, 4, 128, 56, ["Name with its button", "名前とボタン"]]
ja: ["ステージの画面", "発表会のステージの上の画面が、1つの機能の名前と見つかる場所を示します。", "1枚に1つの機能だけを載せます。動く絵は機能そのものを見せます。", "使い方の説明や2つ目の機能は載せません。話し手の言葉をくり返しません。", "128×56で、色は64色まで。名前は会話の文字で白く、影をつけます。場所は小さな大文字で、メニューのあいだに矢印を置きます。ボタンのある機能は、名前の左に今のボタンを出します。", "1倍で名前と場所を読みます。ボタンを替えて画面も替わるか、音を消しても内容が分かるか確認します。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T02:24:00Z }
sources:
  - resource: docs/design/stage.md
  - resource: docs/game/keynote.md
  - resource: src/gfx/pet_look.h
  - resource: src/director/keynote_slides.c
  - resource: docs/screenshots/ui-keynote.png
  - resource: docs/screenshots/ui-keynote-fast.png
---

# Stage slide

The screen over the keynote’s stage gives one feature its name and the way to it.

## Specs

It is 128 by 56 pixels of the map with 64 colours of its own. The name is in the chat box’s letters, white over a dark shadow. The way is under it in small capitals, with an arrow between two menus. A feature started by a button has the current binding to the left of its name.

## Do

Give a slide one feature. Let the moving picture be the thing itself, the Den’s virus or the palettes as they are.

## Don’t

Don’t explain how it works and don’t put a second feature beside it. Don’t repeat what the speaker says.

## Accessibility

Read the name and the way at native size. Change the binding and check the slide. Mute the sound and tell what is shown from the slide alone.

## Related

See [The keynote’s stage](../stage.md) for behaviour and review checks. Compare [Data Capsule](data-capsule.md).
