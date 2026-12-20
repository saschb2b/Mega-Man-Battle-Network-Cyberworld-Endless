---
type: Component
title: "Frames and title bands"
description: "Name one screen once and keep the diagonal title stripes clear."
tags: [design, pet, ui]
group: Components
symbols: ["look_screen", "look_band", "look_band_space", "look_stripes", "look_band_note", "look_box", "look_box_field", "look_panel", "look_slot", "pet_panel_draw"]
stories: ["display", "setup", "log", "map", "jukebox"]
site: {"story": "setup", "label": ["Setup", "準備"]}
ja: ["フレームと見出し", "画面名は一度だけ表示し、見出しの斜線に文字を重ねません。", "左右のレールと上の帯で画面を囲みます。数値は斜線が始まる前に収め、変動するスコアの幅を空けておきます。フィールドでパネルを開くと背景が暗くなります。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/fidelity.md
  - resource: src/gfx/pet_look.c
  - resource: src/core/pet_panel.h
---

# Frames and title bands

Name one screen once and keep the diagonal title stripes clear.

## Structure

Use the rails and band around the body. A count fits beside the title only before the stripes. Reserve live score width. Open a child page under its own heading. On the field, dim the paused game behind a PET panel.

## Behaviour

A slot contains an image or value. A flat panel explains. Use a slim box for a compact field. A shortcut belongs beside the action in the body. Use the same inner bounds for drawing and hit testing.

## Review

Check a long heading with the largest count. At native size the two stripes should still read as stripes. Check the fade with the field behind it.

## Related

[Lists and focus](lists.md) · [Mapped actions](shortcuts.md) · [Type and spacing](type-and-space.md)
