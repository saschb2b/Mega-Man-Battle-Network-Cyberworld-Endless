---
type: Behavior
title: "Portraits and speakers"
description: "Distinguish a resting Navigator from a speaking character and a living preview."
tags: [design, pet, ui]
group: Motion
symbols: ["look_navigator_page", "anim_portrait", "virus_portrait", "den_pet_portrait", "looks_preview_draw"]
stories: ["route", "duel", "den", "looks", "log", "mail"]
roles: ["LOOK_NAV_H", "LOOK_NAV_LINE", "LOOK_PAGE", "LOOK_INK"]
ja_rules: {"Usage": "話し手の位置を静止した顔で示します。外見を変える画面では顔と全身を一緒に見せます。", "Avoid": "説明文だけで口を動かし続けると、新しい台詞があるように見えます。発話時だけ動かします。", "Accessibility": "動きの両端で止め、変化の瞬間を見逃しても話者と選んだ外見が分かるか確認します。文字の位置は固定します。", "Behaviour": "状態に合う動きを選び、姿勢が変わっても中心を保ちます。説明だけのページでは話す動きを繰り返さず、話者が変われば顔も替えます。機械に顔は付けません。", "Review": "待機と切替をコマ送りし、体が枠内に収まり、顔が文字に重ならず、話者と文が一致するか見ます。時間は更新処理で進めます。"}
states: [[["Reading", "説明"], ["Use the resting portrait in its slot.", "枠に静止した顔を置きます。"]], [["Dialogue", "会話"], ["Follow the game’s speaker sequence.", "原作の話者の動きに従います。"]], [["Preview", "見本"], ["Apply the look to the face and full body.", "顔と全身の両方に外見を反映します。"]]]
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

## Usage

Use a resting face to anchor a speaker. For a change of appearance, show the face and body together so the player can judge both at once.

## Structure

A standard Navigator draws the resting mugshot in a fixed slot. Original dialogue runs the game’s own portrait sequence. The Den can animate the whole resident. The Colours preview links the worn palette to the body and face.

## Avoid

Looping a talking pose under a static description implies new dialogue. Keep the mouth still until the speaker actually speaks.

## Behaviour

Choose motion for the state being shown. Keep the centre stable across poses. Do not start a speaking loop for a silent information page. A different speaker gets the correct face. A machine stays faceless.

## Accessibility

Pause on each extreme pose. Check the speaker and the selected look are identifiable even if the viewer misses the transition. Keep the text baseline still.

## Review

Step through an idle loop and a transition. Check that the body stays in its field, the face never covers a word and the change of speaker agrees with the text. Leave animation time to the update path.

## Related

[Navigator and information](navigator.md) · [Timing and interruption](timing.md) · [Archive, Lab and Den](activities.md)
