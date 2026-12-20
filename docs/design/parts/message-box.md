---
type: Component
title: "Message box"
description: "The lower reading area combines a heading, optional metadata, a text page and, when needed, a speaker or answers."
tags: [design, pet, ui]
group: Components
symbols: ["look_info", "look_navigator", "look_navigator_page", "look_tag"]
roles: ["LOOK_PAGE", "LOOK_INK", "LOOK_NAV_H", "LOOK_NAV_LINE", "LOOK_LINE"]
contains: ["status-tag", "face-slot", "choice-marker"]
variants:
  setup: [6, 104, 228, 51, ["Information · short page with action", "説明・操作付きの短い欄"]]
  route: [67, 94, 168, 61, ["Speaker · portrait and HP", "話者・顔とHP"]]
  trade: [6, 96, 228, 59, ["Speaker with two answers", "話者と回答"]]
  gift: [6, 96, 228, 59, ["Gift · portrait and effect", "ギフト・顔と効果"]]
  chip: [6, 96, 228, 59, ["Gift · extra combination line", "ギフト・組み合わせ"]]
  chip-pad: [6, 96, 228, 59, ["Controller · same layout", "パッド・共通の配置"]]
  program: [6, 96, 228, 59, ["Program description", "プログラム説明"]]
  reroll: [6, 96, 228, 59, ["Question · no speaker", "顔なしの質問"]]
  log: [6, 94, 228, 61, ["Grid selection · grade and pin", "一覧・等級とピン"]]
  looks: [6, 116, 228, 39, ["Colours · short note", "カラー・短い説明"]]
  display: [6, 90, 228, 65, ["Display · live scene inside", "画面・見本入り"]]
  audio: [6, 90, 228, 65, ["Audio · effect of the row", "音声・項目の説明"]]
  game: [6, 90, 228, 65, ["Game · multi-line note", "ゲーム・複数行"]]
  den: [6, 106, 228, 49, ["Den · contextual hint", "庭・操作のヒント"]]
  result: [7, 117, 226, 37, ["Result · two-line note", "結果・2行の説明"]]
  records: [7, 108, 226, 46, ["Records · seed and shortcut", "記録・シードと操作"]]
  defaults: [6, 90, 228, 65, ["Settings · reset question", "設定・初期化の確認"]]
ja: ["メッセージ欄", "下の読み取り領域に見出し、補足、本文を置き、必要に応じて顔や回答を加えます。", "事実はlook_infoで示し、話者がいれば顔を加えます。質問は対象を残して最終行を両方の答えに空けます。", "どの欄も顔付きと同じ高さに固定しません。余白、文字、順序をそろえ、中身に合わせて高さを決めます。", "本文とラベル帯が基本です。標準の顔付きは高さ59、ルートは状態帯を含めて61、結果の短い説明は37ピクセルです。", "顔、操作、質問を順に出して最長の文を読みます。最後の答えが見え、長押しを離しても次の操作が決まらないか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/navigator.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-setup.png
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-trade.png
  - resource: docs/screenshots/ui-gift.png
  - resource: docs/screenshots/ui-chip.png
  - resource: docs/screenshots/ui-chip-pad.png
  - resource: docs/screenshots/ui-program.png
  - resource: docs/screenshots/ui-reroll.png
  - resource: docs/screenshots/ui-log.png
  - resource: docs/screenshots/ui-looks.png
  - resource: docs/screenshots/ui-display.png
  - resource: docs/screenshots/ui-audio.png
  - resource: docs/screenshots/ui-game.png
  - resource: docs/screenshots/ui-den.png
  - resource: docs/screenshots/ui-result.png
  - resource: docs/screenshots/ui-records.png
  - resource: docs/screenshots/ui-defaults.png
---

# Message box

The lower reading area combines a heading, optional metadata, a text page and, when needed, a speaker or answers.

## Specs

Start with the page and its label strip. The standard portrait page is 59 pixels tall. Route uses 61 for its status strip. The Result note uses 37 for text alone.

## Do

Start with look_info for a fact. Add a portrait for a speaker. For a question, keep the subject visible and reserve the last line for both answers.

## Don’t

Don’t force every box to the portrait height. Keep the inset, type and order consistent while the content determines the height.

## Accessibility

Read the longest line with a face, an action and a question in turn. Check the last answer remains visible and releasing a held key cannot select a second action.

## Related

See [Navigator and information](../navigator.md) for behaviour and review checks. Compare [Navigator page](speaker-page.md).
