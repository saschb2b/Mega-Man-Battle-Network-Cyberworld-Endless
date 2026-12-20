---
type: Design System
title: "The PET in motion"
description: "Give every mark a job in the network, from an almost silent save to the reveal of a guardian."
tags: [design, pet, ui]
group: Foundations
symbols: ["look_screen", "look_navigator", "control_tag"]
stories: ["route", "gift", "log", "act", "arrival", "save", "emblem", "guardian"]
site: {"story": "route", "label": ["Next act", "次の章"]}
ja: ["PETの動き", "セーブを知らせる小さな合図から、ガーディアンの登場まで。画面の印には一つずつ役割があります。", "何を選ぶと、どうなるのか。選択肢と結果を並べ、ナビが一言添えます。光の走る回路やスキャン、表情の変化で、いま起きたことを伝えます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/fidelity.md
  - resource: src/gfx/pet_look.c
  - resource: src/core/controls_prompt.c
---

# The PET in motion

Give every mark a job in the network, from an almost silent save to the reveal of a guardian.

## Structure

Start with the decision. Put the object and its consequence together. A line from the Navigator supplies context. A connected trace, a scan or a living portrait makes the change visible.

## Behaviour

Use the game’s own screen when it has one. The two-column PET menu and the combined Library are the two documented exceptions. Keep familiar buttons implicit. Let an unknown guardian stay unknown. A machine acknowledges a save. A character speaks only about what they can know.

## Review

Read the entire 240×160 picture first. Can you tell where the cursor is, what changes and how to leave? Check the first legal input, a held button, both ends of a list and the return. A richer display may refine strokes without changing the layout.

## Related

[Colour by role](palette.md) · [Type and spacing](type-and-space.md) · [Notices and rewards](feedback.md) · [Signals and uncertainty](signals.md) · [Original references](original.md)
