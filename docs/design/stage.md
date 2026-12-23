---
type: Screen
title: "The keynote's stage"
description: "Introduce a feature in a scene of the game’s own, with its name and its place on the screen behind the speaker."
tags: [design, pet, ui]
group: Screens
symbols: ["slide_draw", "hall_screen", "hall_lights", "director_keynote_draw"]
stories: ["keynote", "keynote-fast", "keynote-capsule"]
roles: ["LOOK_PANEL_GOLD", "LOOK_EDGE", "LOOK_NAVY"]
ja_rules: {"Usage": "新しい機能を一度だけ、名前と見つかる場所で紹介します。話すのはパパで、画面は場所だけを示します。", "Avoid": "使い方を文章で説明したり、会話の箱にボタンを書いたりしません。エグゼ6にもともとあるものは紹介しません。", "Accessibility": "1倍の画面で名前と場所を読みます。ボタンは今の割り当てで表示し、音を消しても何を紹介しているか分かるか確認します。", "Behaviour": "画面は話が進むと替わります。STARTで最初から抜けられ、読む速さは文字送りに従います。見ているあいだランは動かず、終わると元の場所に戻ります。", "Review": "名前、場所、ボタンが話している人物や会話の箱に隠れないか見ます。場所を替えた機能は、画面の文字も直します。"}
site: {"story": "keynote", "label": ["SciLab’s keynote", "科学省の発表会"], "also": {"keynote-fast": ["Shown with its button", "ボタンといっしょに"]}}
ja: ["発表会のステージ", "ゲームの中の場面で、話し手のうしろの画面に名前と場所を出して機能を紹介します。", "ステージの上に128×56の画面があります。名前は大きく白い文字で、場所はその下に小さな大文字で、行き方の順に並べます。ボタンで始まるものは、名前の隣に今のボタンを出します。右上のSKIPは4秒で消えます。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T02:24:00Z }
sources:
  - resource: docs/game/keynote.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/director/keynote_slides.c
  - resource: src/director/keynote_script.c
  - resource: src/director/keynote_show.c
  - resource: src/map/hall_draw.c
---

# The keynote's stage

Introduce a feature in a scene of the game’s own, with its name and its place on the screen behind the speaker.

## Usage

[SciLab’s keynote](../game/keynote.md) shows each thing this game adds once, by its name and by the way to it. Dad does the talking. The screen only says what it is called and where it is.

## Structure

The screen over the stage is 128 by 56 pixels of the map itself, so whoever stands before it hides it. The name is in the chat box’s letters, white. The way to it is under it in small capitals, menu after menu with an arrow between them. A feature with a button of its own has the current binding beside the name instead. SKIP stands at the top right with Start’s key and goes after four seconds.

## Avoid

An instruction in a sentence turns a joke into a manual. Don’t name a button in the chat box and don’t introduce what BN6 already has.

## Behaviour

A slide changes with the page of the talk. Start leaves from the first second. The run stands still under it, and MegaMan is back where he stood at the end.

## Accessibility

Read the name and the way at native size. Rebind the button and check the slide. With the sound off, the screen alone should still tell what is being shown.

## Review

Look for a name, a way or a key hidden by somebody on the stage or by the chat box. When a feature moves to another menu, change its slide with it.

## Related

[Notices and rewards](feedback.md) · [Portraits and speakers](portraits.md) · [Mapped actions](shortcuts.md)
