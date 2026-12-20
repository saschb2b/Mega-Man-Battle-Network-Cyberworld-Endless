---
type: Screen
title: "Setup and settings"
description: "Use a stable tab row, a list and one area for the setting’s effect."
tags: [design, pet, ui]
group: Screens
symbols: ["title_setup_draw", "options_draw", "controls_draw", "saves_draw", "launcher_draw_all", "title_runs_draw"]
stories: ["setup", "display", "audio", "game", "defaults", "keys", "pad", "saves", "launcher", "title"]
site: {"story": "game", "label": ["Game", "ゲーム"]}
ja: ["準備と設定", "タブ、項目の一覧、設定の効果を示す欄の位置をそろえます。", "タブを一覧の上に置き、変えられる値には矢印を付けます。画面設定は情報欄で変化を確認できます。ボタンの割り当ては操作設定で変更します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/scenes/title_setup.c
  - resource: src/core/options_draw.c
  - resource: src/core/controls_draw.c
  - resource: src/saves/saves_draw.c
  - resource: src/launcher/launcher_draw.c
  - resource: src/scenes/title_runs_text.c
---

# Setup and settings

Use a stable tab row, a list and one area for the setting’s effect.

## Structure

Place the page row above the list. Put arrows at adjustable values. Show the effect in the information area, including a live preview on Display. Reserve the control editor for actual bindings.

## Behaviour

Each tab is a tap target. Keep the last page and row on return where supported. Launch and saves must work before the cartridge fonts are available. Keep slot readiness readable from its word and mark.

## Review

Check a long device name, keyboard and pad tabs, reset with Cancel, an empty slot and a selected cartridge. Keep input separate from the preview.

## Related

[Frames and title bands](frames.md) · [Lists and focus](lists.md) · [Mapped actions](shortcuts.md)
