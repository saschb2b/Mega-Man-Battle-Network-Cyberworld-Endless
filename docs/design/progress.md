---
type: Screen
title: "Navi Log and Request BBS"
description: "Give the selected goal a stable place for its context, progress and next action."
tags: [design, pet, ui]
group: Screens
symbols: ["navi_log_draw", "emblem_card", "emblem_slot", "director_draw_requests", "director_draw_request_clear"]
stories: ["log", "request", "clear", "emblem", "hold"]
site: {"story": "log", "label": ["Navi Log", "ナビログ"]}
ja: ["ナビログと依頼掲示板", "目標の内容、進み具合、次にすることを同じ場所に表示します。", "一覧の隣にエンブレムを置き、ナビ欄の両端にランクと操作、その間に進み具合を表示します。依頼掲示板では一覧を見ながら配達員の質問に答えられます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/core/navi_log.c
  - resource: src/core/emblem_art.c
  - resource: src/director/request_panel.c
  - resource: src/director/request_clear.c
---

# Navi Log and Request BBS

Give the selected goal a stable place for its context, progress and next action.

## Structure

Place the emblem beside the collection grid. Keep the grade at one end of the Navigator strip and the action at the other. Fit status between them. The Request BBS uses a list and a courier who can ask a question in place.

## Behaviour

Keep progress legible as a number, including when a finer rule shows progress too. A new emblem opens to the earned entry. Distinguish a pinned goal from an unread one.

## Review

Check the widest grade with UNPIN, the largest counter, a long request, and the change from an earned notice to that same goal. Do not cover the stripes.

## Related

[Notices and rewards](feedback.md) · [Navigator and information](navigator.md) · [Cards and previews](cards.md)
