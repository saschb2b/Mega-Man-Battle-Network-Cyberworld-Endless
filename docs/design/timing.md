---
type: Behavior
title: "Timing and interruption"
description: "Let motion show a change of state while keeping input and the next decision predictable."
tags: [design, pet, ui]
group: Motion
symbols: ["look_fade_in", "look_cursor", "emblem_notice_tick", "capsule_frame", "cinema_update"]
stories: ["display", "route", "clear", "emblem", "player", "guardian"]
roles: ["motion"]
ja_rules: {"Usage": "起点を決めます。カーソルは反復、ページは一度だけフェードインし、達成の帯は次の報酬に場所を譲ります。", "Avoid": "演出のために入力待ちを加えると操作できる時点が変わります。既存の更新処理に従います。", "Accessibility": "消音でコマ送りし、静止中に文を読み、中断して開き直します。報酬や次の操作に入力が重複しないか確認します。", "Behaviour": "時間は更新処理で数え、描画はその状態を読みます。入力開始は各機能が決めます。一時停止、別の表示、早送りでも既存の規則を守り、演出のために入力を遅らせません。", "Review": "一周、中断、開き直し、最初の有効入力を確認します。音なしでも出来事が分かるか見ます。アトラスのフレーム番号はゲーム内時間です。"}
states: [[["Page opens", "画面を開く"], ["Use the PET fade once on entry.", "入るときに一度フェードします。"]], [["Row in focus", "選択中"], ["Repeat three cursor poses, six game frames each.", "3つの姿勢を各6フレームで繰り返します。"]], [["Ribbon exits", "帯が消える"], ["Give the next notice its own readable hold.", "次の通知に読む時間を確保します。"]], [["Capsule changes shape", "カプセルの形が変わる"], ["Move the box first. Its words follow three frames later.", "枠を先に動かし、文字は3フレーム遅れて出します。"]]]
site: {"story": "clear", "clip": "courier-pays", "label": ["Request clear", "依頼達成"]}
ja: ["動きと操作のタイミング", "状態の変化を動きで伝え、次にいつ操作できるか分かるようにします。", "きっかけ、登場、読める時間、退場を決めます。よく見る合図は短く、特別な登場には間を取ります。ページはフェードで切り替え、カーソルは一定のリズムで動かします。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T21:42:35Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/gfx/pet_look.c
  - resource: src/core/emblem_notice.c
  - resource: src/director/capsule.c
  - resource: src/director/cinema.c
---

# Timing and interruption

Let motion show a change of state while keeping input and the next decision predictable.

## Usage

Start with the event. A row cursor repeats, a page fades in once and a completion ribbon must leave room for the award that follows.

## Structure

Define the trigger, entrance, readable hold and exit. Give a frequent cue little weight and reserve the longer beat for a reveal. Use the PET fade for a page and the cursor cadence for focus. The [Data Capsule](../game/data-capsule.md) changes its size on a spring, and what both sizes show keeps its place.

## Avoid

Adding a second input delay to finish an effect changes when the player can act. Let the existing update path decide when input becomes legal.

## Behaviour

Count time in the existing update path. Drawing observes the phase. Input readiness belongs to the feature. Pauses, covers and fast forward must respect the same rules as the existing surface. Never extend a lockout for polish.

## Accessibility

Step through the cue with audio off. Read the message during its hold, interrupt it and reopen the screen. Check for a duplicate award or a press leaking into the next action.

## Review

Review a complete loop, an interrupted hold, an immediate reopen and the first legal input. Check that silent playback still communicates the event. In the atlas, the frame numbers are game time, not the sample index.

## Related

[Notices and rewards](feedback.md) · [Portraits and speakers](portraits.md) · [Lists and focus](lists.md)
