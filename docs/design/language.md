---
type: Design System
title: "The PET in motion"
description: "Give every mark a job in the network, from an almost silent save to the reveal of a guardian."
tags: [design, pet, ui]
group: Foundations
symbols: ["look_screen", "look_navigator", "control_tag"]
stories: ["route", "gift", "log", "act", "arrival", "save", "emblem", "guardian"]
roles: ["LOOK_BAND", "LOOK_NAVY", "LOOK_GOLD", "LOOK_PAGE", "LOOK_INK"]
ja_rules: {"Usage": "まず何を決める画面かを考えます。ルートでは行き先の矢印から光る経路をたどり、ナビの警告を読みます。", "Avoid": "別の目標も点滅すると、どちらを信じるか迷います。行と経路と説明は同じ行き先を示します。", "Accessibility": "音を切って静止画で確認します。形と位置で行き先が分かり、光が動くのを待たずに結果を読めますか。", "Behaviour": "原作にある画面はそのまま使います。例外は2列のPETメニューと統合ライブラリです。移動・決定・戻るは暗黙の操作とし、画面下に操作一覧を置きません。必要なキーだけを対象のそばに置き、使えない間は隠します。未知の相手は伏せます。セーブは機械が知らせ、登場人物は知っていることだけを話します。", "Review": "240×160で選択位置、変化、戻り方を確認します。入力できる最初の瞬間、長押し、リストの両端、戻ったときを試し、高解像度でも配置が同じかを見ます。"}
site: {"story": "route", "label": ["Next act", "次の章"]}
ja: ["PETの動き", "セーブを知らせる小さな合図から、ガーディアンの登場まで。画面の印には一つずつ役割があります。", "何を選ぶと、どうなるのか。選択肢と結果を並べ、ナビが一言添えます。光の走る回路やスキャン、表情の変化で、いま起きたことを伝えます。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/fidelity.md
  - resource: src/gfx/pet_look.c
  - resource: src/core/controls_prompt.c
---

# The PET in motion

Give every mark a job in the network, from an almost silent save to the reveal of a guardian.

## Usage

Sketch the decision first. On ROUTE, follow the arrow from the destination to the lit trace and the Navigator’s warning.

## Structure

Start with the decision. Put the object and its consequence together. A line from the Navigator supplies context. A connected trace, a scan or a living portrait makes the change visible.

## Avoid

A second flashing target makes the player choose which cue to trust. Keep the row, path and message on the same destination.

## Behaviour

Use the game’s own screen when it has one. The two-column PET menu and the combined Library are the two documented exceptions. Keep ordinary navigation, confirm and back implicit. Never add a footer of controls. When an action needs a cue, put the live binding on its target and let it move with the target. Remove the cue when the action is unavailable. Let an unknown guardian stay unknown. A machine acknowledges a save. A character speaks only about what they can know.

## Accessibility

Pause on a single frame with the sound off. Find the selected destination by shape and position, then read the consequence without waiting for the trace to move.

## Review

Read the entire 240×160 picture first. Can you tell where the cursor is, what changes and how to leave? Trace each prompt to the object it changes. Check the first legal input, a held button, both ends of a list and the return. A richer display may refine strokes without changing the layout.

## Related

[Mapped actions](shortcuts.md) · [Colour by role](palette.md) · [Type and spacing](type-and-space.md) · [Notices and rewards](feedback.md) · [Signals and uncertainty](signals.md) · [Original references](original.md)
