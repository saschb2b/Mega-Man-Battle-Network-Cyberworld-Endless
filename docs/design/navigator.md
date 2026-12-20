---
type: Component
title: "Navigator and information"
description: "Keep a speaker, the selected subject and its explanation in the same reading area."
tags: [design, pet, ui]
group: Components
symbols: ["look_info", "look_navigator", "look_navigator_page", "look_tag", "look_new", "control_tag"]
stories: ["gift", "log", "request", "archive", "spar", "route", "defaults"]
roles: ["LOOK_NAV_H", "LOOK_NAV_LINE", "LOOK_GREEN_HI", "LOOK_PAGE", "LOOK_INK", "LOOK_NEW"]
ja_rules: {"Usage": "事実だけなら説明欄、話し手がいるならナビ欄を使います。HPが100から140に変わる説明を、その変化を起こすメモリと一緒に見せます。", "Avoid": "自動セーブやシステムの質問に顔を添えると、誰かが話しているように見えます。機械の表示は顔なしにします。", "Accessibility": "顔を隠しても対象、結果、選んだ答えが文で分かるか、最終行が顔に重ならないか確認します。", "Behaviour": "ページをめくっても話者を保ちます。状態と操作は上の帯へ置きます。システムの質問には顔を出さず、新着は進捗や選択と別に示します。", "Review": "最長の文と最大の数を同時に表示し、選択を変えたフレームで顔と文が一致するか、最後の行に両方の答えが収まるかを見ます。"}
states: [[["Object", "物"], ["Label the facts in the information box.", "説明欄に対象の情報を置きます。"]], [["Speaker", "話し手"], ["Reserve the face slot and up to three lines.", "顔の位置と最大3行を確保します。"]], [["Question", "質問"], ["Keep both answers on the last line.", "最後の行に答えを2つ並べます。"]]]
site: {"story": "gift", "label": ["Dive Gift · memory", "ギフト・メモリ"]}
ja: ["ナビと情報欄", "話し手と選んだもの、その説明を一か所で読めるようにします。", "物の説明は情報欄に。ナビが話すときは顔と白い紙面を添えます。標準のナビ欄には40×48の顔と最大3行の文章が入ります。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/gfx/pet_look.c
---

# Navigator and information

Keep a speaker, the selected subject and its explanation in the same reading area.

## Usage

Choose an information box for a fact and a Navigator for a speaker. A change from 100 to 140 HP belongs beside the memory module that causes it.

## Structure

Use the information box for an object. Add the portrait and white page when somebody speaks. The standard Navigator reserves a 40×48 face and up to three lines. Use the page helper when the header needs a grade, HP or a shortcut.

## Avoid

A portrait on an automatic save or system question gives the machine a voice. Keep these messages faceless.

## Behaviour

Keep the speaker’s identity stable during a page change. Status and action belong on the strip. A machine asks without a face. Mark new content separately from progress or selection.

## Accessibility

Cover the portrait. The subject, consequence and selected answer should still make sense in words. Check the last line for collisions with the face.

## Review

Check the longest copy and the maximum counter together. A change of focus should update the words and portrait on the same frame. Check Yes and No on the last line.

## Related

[Portraits and speakers](portraits.md) · [Confirm in place](confirmation.md) · [Type and spacing](type-and-space.md)
