---
type: Component
title: "Field notice"
description: "A notice acknowledges an event while the field stays in view."
tags: [design, pet, ui]
group: Components
symbols: ["director_draw_request_clear", "emblem_notice_draw", "emblem_popup_draw", "cinema_note_box", "cinema_note_frame", "run_music_draw"]
roles: ["LOOK_PANEL_GOLD", "LOOK_CARD_DARK", "LOOK_TEXT"]
contains: ["emblem-slot", "key-face"]
variants:
  clear: [11, 19, 218, 46, ["Completion · no input", "達成・操作不要"]]
  emblem: [4, 115, 174, 30, ["Award · hold to inspect", "報酬・長押しで確認"]]
  hold: [4, 115, 174, 30, ["Inspect · hold in progress", "確認・長押し中"]]
  arrival: [161, 0, 78, 19, ["Save · passive acknowledgement", "セーブ・通知のみ"]]
  act: [161, 0, 78, 19, ["Save · stays clear of the act banner", "セーブ・章名と分離"]]
ja: ["フィールド通知", "フィールドを残したまま出来事を知らせます。", "依頼達成の帯が終わってからエンブレムを示し、獲得項目があるときは確認方法を添えます。", "HPを覆ったり、通知を重ねたり、読むだけの表示に回答を求めたりしません。", "達成の帯は依頼名、報酬はバッジ、名前、長押しかタップの操作を出します。長押しの進行は下辺に表示します。", "通知音を消し、静止中に読み、長押しを途中で離します。長押し完了とタップで同じ獲得項目が開くか確認します。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T17:14:00Z }
sources:
  - resource: docs/design/feedback.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-clear.png
  - resource: docs/screenshots/ui-emblem.png
  - resource: docs/screenshots/ui-hold.png
  - resource: docs/screenshots/ui-arrival.png
  - resource: docs/screenshots/ui-act.png
---

# Field notice

A notice acknowledges an event while the field stays in view.

## Specs

The completion ribbon carries the request name. The award adds a badge, name and hold or tap action. Progress fills along its lower edge during a hold.

## Do

Let Request Clear finish before naming the Emblem. Offer a way to inspect the earned entry when there is one.

## Don’t

Don’t cover HP, stack competing messages or imply that a passive acknowledgement needs a response.

## Accessibility

Mute the chime. Read the event during its hold and release early. Check that the full hold and touch action open the same earned entry.

## Related

See [Notices and rewards](../feedback.md) for behaviour and review checks. Compare [In-place question](in-place-question.md).
