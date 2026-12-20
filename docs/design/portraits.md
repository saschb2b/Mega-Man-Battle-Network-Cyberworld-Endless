---
type: Behavior
title: "Portraits and speakers"
description: "Distinguish a resting Navigator from a speaking character and a living preview."
tags: [design, pet, ui]
group: Motion
symbols: ["look_navigator_page", "anim_portrait", "virus_portrait", "den_pet_portrait", "looks_preview_draw"]
stories: ["route", "duel", "den", "looks", "log", "mail"]
site: {"story": "looks", "clip": "colours-pick", "label": ["Colours", "カラー"]}
ja: ["顔と話し手", "待機中のナビ、会話中の人物、動く見本を描き分けます。", "ナビの顔は決まった位置に置き、会話には原作の表情の動きを使います。ウイルスの庭では全身が動き、カラー選択では体と顔の両方に色が反映されます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/gfx/pet_look.c
  - resource: src/gfx/portrait.c
  - resource: src/director/den_draw.c
  - resource: src/looks/looks_preview.c
---

# Portraits and speakers

Distinguish a resting Navigator from a speaking character and a living preview.

## Structure

A standard Navigator draws the resting mugshot in a fixed slot. Original dialogue runs the game’s own portrait sequence. The Den can animate the whole resident. The Colours preview links the worn palette to the body and face.

## Behaviour

Choose motion for the state being shown. Keep the centre stable across poses. Do not start a speaking loop for a silent information page. A different speaker gets the correct face. A machine stays faceless.

## Review

Step through an idle loop and a transition. Check that the body stays in its field, the face never covers a word and the change of speaker agrees with the text. Leave animation time to the update path.

## Related

[Navigator and information](navigator.md) · [Timing and interruption](timing.md) · [Archive, Lab and Den](activities.md)
