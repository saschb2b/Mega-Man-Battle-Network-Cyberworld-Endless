---
type: Screen
title: "Archive, Lab and Den"
description: "Help the player try a choice within the world where it matters."
tags: [design, pet, ui]
group: Screens
symbols: ["archive_screen_draw", "director_draw_lab", "director_draw_spar", "director_draw_den", "director_draw_cafe", "den_game_picture", "den_story_picture", "den_pet_portrait", "den_info"]
stories: ["archive", "lab", "spar", "den", "net-tag", "guts-quake", "wind-patrol", "fire-crew", "rush-order", "school"]
roles: ["LOOK_CURSOR_W", "LOOK_ARROW_W", "LOOK_NAVY", "LOOK_TEXT"]
ja_rules: {"Usage": "何をするか選ぶ間もウイルスやバトルパネルを残します。庭では行動リストの隣にウイルスを置きます。", "Avoid": "動く対象に説明を重ねるとタイミングが分かりません。操作のそばに印を置き、遊ぶ場所を空けます。", "Accessibility": "移動の両端を静止画と消音した動きで見比べ、進めなくなると方向表示が変わるか確認します。", "Behaviour": "操作の場所に印を置き、移動判定と方向表示を一致させます。動いても対象と得点を隠さず、再挑戦の前に結果を見せます。", "Review": "移動の両端、入力の時間、静かな庭、最初の選択、練習バトルからの復帰を試します。プレイ中の場所を文で覆いません。"}
site: {"story": "den", "label": ["Virus Den", "ウイルスの庭"], "also": {"lab": ["Battle Lab", "バトルラボ"], "school": ["School Call", "スクールコール"]}}
ja: ["アーカイブ、ラボ、ウイルスの庭", "選んだものを、実際に使う場所で試せるようにします。", "アーカイブにはコードと詳細、バトルラボの敵配置には実際のパネル、練習には対戦リストと案内役を出します。ウイルスの庭ではウイルスと遊び場が中心です。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/director/archive_text.c
  - resource: src/director/lab_draw.c
  - resource: src/director/spar_draw.c
  - resource: src/director/den_draw.c
  - resource: src/director/den_game_draw.c
  - resource: src/director/den_story_draw.c
  - resource: src/director/cafe_draw.c
  - resource: src/director/drill_draw.c
  - resource: src/director/tag_draw.c
  - resource: src/director/errand_draw.c
---

# Archive, Lab and Den

Help the player try a choice within the world where it matters.

## Usage

Keep the resident or battle panel visible while choosing what to do. In the Den the resident stays beside the action list.

## Structure

Archive rows show their codes with details on the selected item. The Lab leaves real battle panels visible when placing a foe. Practice pairs a series list with the host. The Den uses the resident and the playfield as anchors.

In the [NetCafe](../game/netcafe.md#the-room), hold the field during a game. Roll runs up the stairs she picked. Mark the player's landing with the action key. On a battle grid, show MegaMan in his battle stance facing across the panels. The safe row has arrows as well as solid panels. Glide and Mick’s Navi call in from the top corner, leaving the gate and fires visible. Tab's Navi watches the order slip above the stock. Keep the quit key in the same place for all five.


## Avoid

An instruction box over a moving target hides the timing cue. Put the prompt beside the action and leave the playfield clear.

## Behaviour

Place a prompt at the action. The same movement check drives the direction mark and the input. Keep the target and score clear as an actor moves. Show the result before offering replay.

## Accessibility

Check each movement limit in a paused frame and again in motion with sound off. Verify that the direction cue changes when movement becomes impossible.

## Review

Check both limits of movement, a timing window, the quiet lawn, the first available choice and a return from a practice battle. Avoid text boxes over active play.

## Related

[Mapped actions](shortcuts.md) · [Portraits and speakers](portraits.md) · [Lists and focus](lists.md)
