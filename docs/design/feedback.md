---
type: Pattern
title: "Notices and rewards"
description: "Reserve attention in proportion to the event and keep the next action clear."
tags: [design, pet, ui]
group: Patterns
symbols: ["cinema_note_box", "cinema_note_frame", "run_music_draw", "director_draw_request_clear", "emblem_notice_draw", "emblem_popup_draw", "emblem_slot"]
stories: ["save", "run-song", "clear", "emblem", "hold", "log", "act", "arrival", "guardian"]
roles: ["LOOK_PANEL_GOLD", "LOOK_TEXT", "LOOK_CARD_DARK", "LOOK_CAPS_H"]
ja_rules: {"Usage": "セーブの合図は控えめにし、受賞時にはバッジと確認方法を出します。判断が必要なときだけ質問します。", "Avoid": "達成の帯に報酬を重ねると理由が隠れます。順番に知らせます。", "Accessibility": "音を切って長押しの進み具合を見ます。途中で離し、通知が消えた後にナビログで報酬を探します。タップも試します。", "Behaviour": "依頼達成の帯が消えてからエンブレムを出します。長押しかタップでナビログの該当項目が開きます。放っておいても消えます。セーブには顔も入力も不要です。", "Review": "明暗の違う背景で登場、静止、中断、終了を見ます。短押し、途中で離す操作、長押しを比べ、二重に受け取らず、音と表示が対応するかを確かめます。"}
states: [[["Request clear", "依頼達成"], ["Finish the ribbon before the award appears.", "達成の帯が消えてから報酬を出します。"]], [["Hold Start", "長押し"], ["Fill the line under the award name.", "報酬名の下で線が伸びます。"]], [["Hold complete or tap", "長押し完了・タップ"], ["Open Navi Log at the earned entry.", "ナビログで獲得した項目を開きます。"]]]
site: {"story": "emblem", "label": ["Emblem", "エンブレム"]}
ja: ["通知と報酬", "出来事の大きさに合わせて目立たせ方を変え、次にできることを伝えます。", "セーブはHPを隠さない小さな合図で知らせます。依頼達成には帯を、エンブレム獲得にはバッジと名前、操作の表示が入る広さを取ります。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T17:14:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/director/cinema.c
  - resource: src/director/request_clear.c
  - resource: src/core/emblem_notice.c
  - resource: src/director/emblem_popup.c
  - resource: src/core/emblem_art.c
---

# Notices and rewards

Reserve attention in proportion to the event and keep the next action clear.

## Usage

Use a quiet cue for a save. Give a named award room for the badge and a way to inspect it. Reserve a question for a decision the player still needs to make.

## Structure

A save is a small nonblocking acknowledgement, clear of HP. A completed request earns a ribbon. An Emblem has room for a badge, its name and an action. An arrival names the area. A guardian owns the reveal.

## Avoid

Stacking the award on top of Request Clear hides the reason it appeared. Let each message finish in turn.

## Behaviour

Let Request Clear leave before showing the Emblem. Hold to inspect, tap on a touch screen or leave it alone. The earned item opens directly in the Navi Log. Save feedback has no speaker and asks for no input.

## Accessibility

Mute the chime and watch the hold indicator fill. Release early, then find the award in Navi Log after the notice leaves. Test the tap path as well.

## Review

Check entry, rest, interruption and exit against a bright and dark field. Check a short Start press, partial hold and completed hold. Confirm the award is granted only once and a chime has a visible counterpart.

## Related

[Timing and interruption](timing.md) · [Navi Log and Request BBS](progress.md) · [Field overlays](field.md)
