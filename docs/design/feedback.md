---
type: Pattern
title: "Notices and rewards"
description: "Reserve attention in proportion to the event and keep the next action clear."
tags: [design, pet, ui]
group: Patterns
symbols: ["cinema_note_box", "director_draw_request_clear", "emblem_notice_draw", "emblem_popup_draw"]
stories: ["save", "clear", "emblem", "hold", "log", "act", "arrival", "guardian"]
site: {"story": "emblem", "label": ["Emblem", "エンブレム"]}
ja: ["通知と報酬", "出来事の大きさに合わせて目立たせ方を変え、次にできることを伝えます。", "セーブはHPを隠さない小さな合図で知らせます。依頼達成には帯を、エンブレム獲得にはバッジと名前、操作の表示が入る広さを取ります。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/director/cinema.c
  - resource: src/director/request_clear.c
  - resource: src/core/emblem_notice.c
  - resource: src/director/emblem_popup.c
---

# Notices and rewards

Reserve attention in proportion to the event and keep the next action clear.

## Structure

A save is a small nonblocking acknowledgement, clear of HP. A completed request earns a ribbon. An Emblem has room for a badge, its name and an action. An arrival names the area. A guardian owns the reveal.

## Behaviour

Let Request Clear leave before showing the Emblem. Hold to inspect, tap on a touch screen or leave it alone. The earned item opens directly in the Navi Log. Save feedback has no speaker and asks for no input.

## Review

Check entry, rest, interruption and exit against a bright and dark field. Check a short Start press, partial hold and completed hold. Confirm the award is granted only once and a chime has a visible counterpart.

## Related

[Timing and interruption](timing.md) · [Navi Log and Request BBS](progress.md) · [Field overlays](field.md)
