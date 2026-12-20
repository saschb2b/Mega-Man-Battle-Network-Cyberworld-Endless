---
type: Behavior
title: "Timing and interruption"
description: "Let motion show a change of state while keeping input and the next decision predictable."
tags: [design, pet, ui]
group: Motion
symbols: ["look_fade_in", "look_cursor", "emblem_notice_tick", "emblem_popup_input", "cinema_update"]
stories: ["display", "route", "clear", "emblem", "hold", "guardian"]
site: {"story": "clear", "clip": "courier-pays", "label": ["Request clear", "依頼達成"]}
ja: ["動きと操作のタイミング", "状態の変化を動きで伝え、次にいつ操作できるか分かるようにします。", "きっかけ、登場、読める時間、退場を決めます。よく見る合図は短く、特別な登場には間を取ります。ページはフェードで切り替え、カーソルは一定のリズムで動かします。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/gfx/pet_look.c
  - resource: src/core/emblem_notice.c
  - resource: src/director/emblem_popup.c
  - resource: src/director/cinema.c
---

# Timing and interruption

Let motion show a change of state while keeping input and the next decision predictable.

## Structure

Define the trigger, entrance, readable hold and exit. Give a frequent cue little weight and reserve the longer beat for a reveal. Use the PET fade for a page and the cursor cadence for focus.

## Behaviour

Count time in the existing update path. Drawing observes the phase. Input readiness belongs to the feature. Pauses, covers and fast forward must respect the same rules as the existing surface. Never extend a lockout for polish.

## Review

Review a complete loop, an interrupted hold, an immediate reopen and the first legal input. Check that silent playback still communicates the event. In the atlas, the frame numbers are game time, not the sample index.

## Related

[Notices and rewards](feedback.md) · [Portraits and speakers](portraits.md) · [Lists and focus](lists.md)
