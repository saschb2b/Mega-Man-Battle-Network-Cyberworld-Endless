---
type: Screen
title: "Setup and settings"
description: "Use a stable tab row, a list and one area for the setting’s effect."
tags: [design, pet, ui]
group: Screens
symbols: ["title_setup_draw", "options_draw", "controls_draw", "saves_draw", "launcher_draw_all", "title_runs_draw", "options_scene_draw", "look_pointer", "looks_screen_draw"]
stories: ["setup", "display", "audio", "game", "defaults", "keys", "pad", "saves", "launcher", "title"]
roles: ["LOOK_PILL_H", "LOOK_TABS_IN", "LOOK_TAB_GAP", "LOOK_ADJUST", "LOOK_ARROW_W", "LOOK_CURSOR_W"]
ja_rules: {"Usage": "調整できる値は左右の印、子画面は進む矢印で示します。ゲームのタブで操作設定と早送りを比べます。", "Avoid": "見本にカーソルを移すと設定に戻りにくくなります。編集中の行で操作します。", "Accessibility": "パッドとタップでページを移動します。見本を隠してもページ、項目、値が読め、取り消すと以前の値が保たれるか確認します。", "Behaviour": "タブをタップ可能にし、対応する画面では復帰時に前のページと行を保ちます。起動時やセーブでは原作フォントが使えない場合もあり、スロットの状態を文と印で示します。途中のダイブは、CONTINUE、RUNS、セーブの欄のどこでもWeeklyと呼び、自分のランと見分けられるようにします。", "Review": "長い機器名、キーとパッドのタブ、初期化の取消、空きスロット、選択中のソフトを確認します。見本と操作を分けます。"}
site: {"story": "game", "label": ["Game", "ゲーム"], "also": {"defaults": ["Reset options", "設定の初期化"]}}
ja: ["準備と設定", "タブ、項目の一覧、設定の効果を示す欄の位置をそろえます。", "タブを一覧の上に置き、変えられる値には矢印を付けます。画面設定は情報欄で変化を確認できます。ボタンの割り当ては操作設定で変更します。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T19:09:14Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/scenes/title_setup.c
  - resource: src/core/options_draw.c
  - resource: src/core/controls_draw.c
  - resource: src/saves/saves_draw.c
  - resource: src/launcher/launcher_draw.c
  - resource: src/scenes/title_runs_text.c
  - resource: src/core/options_scene.c
  - resource: src/looks/looks_screen.c
---

# Setup and settings

Use a stable tab row, a list and one area for the setting’s effect.

## Usage

Use side pointers for an adjustable value and a single forward arrow for a child page. Compare Controls with Fast forward on the Game tab.

## Structure

Place the page row above the list. Put arrows at adjustable values. Show the effect in the information area, including a live preview on Display. Reserve the control editor for actual bindings.

## Avoid

Moving the editing cursor into a live preview makes it hard to return to the setting. Keep input on the row being edited.

## Behaviour

Each tab is a tap target. Keep the last page and row on return where supported. Launch and saves must work before the cartridge fonts are available. Keep slot readiness readable from its word and mark. Explain a file that fills no slot once, where the player handed it over. What the ROMs screen finds on its own waits on the slot it was meant for, so the other cartridges keep their own lines. Call an unfinished weekly dive Weekly wherever a run has its number, on CONTINUE, in RUNS and on the SAVES strip, so it is never taken for a run of the player’s own.

## Accessibility

Navigate the tabs with the pad and by touch. Read the active page, setting and value with the preview covered. Check that Cancel leaves the previous value intact.

## Review

Check a long device name, keyboard and pad tabs, reset with Cancel, an empty slot and a selected cartridge. Keep input separate from the preview.

## Related

[Frames and title bands](frames.md) · [Lists and focus](lists.md) · [Mapped actions](shortcuts.md)
