---
type: Screen
title: "Archive, Lab and Den"
description: "Help the player try a choice within the world where it matters."
tags: [design, pet, ui]
group: Screens
symbols: ["archive_screen_draw", "director_draw_lab", "director_draw_spar", "director_draw_den", "director_draw_cafe", "den_game_picture", "den_story_picture", "den_pet_portrait", "den_info"]
stories: ["archive", "lab", "spar", "den", "net-tag", "guts-quake", "wind-patrol", "fire-crew", "rush-order", "energy-converter", "cafe-shift", "school"]
roles: ["LOOK_CURSOR_W", "LOOK_ARROW_W", "LOOK_NAVY", "LOOK_TEXT"]
ja_rules: {"Usage": "何をするか選ぶ間もウイルスやバトルパネルを残します。庭では行動リストの隣にウイルスを置きます。", "Avoid": "動く対象に説明を重ねるとタイミングが分かりません。操作のそばに印を置き、遊ぶ場所を空けます。", "Accessibility": "移動の両端を静止画と消音した動きで見比べ、進めなくなると方向表示が変わるか確認します。", "Behaviour": "画面下に操作一覧を置かず、操作の場所に印を置き、移動判定と方向表示を一致させます。動いても対象と得点を隠さず、再挑戦の前に結果を見せます。", "Review": "移動の両端、入力の時間、静かな庭、最初の選択、練習バトルからの復帰を試します。プレイ中の場所を文で覆いません。"}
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
  - resource: src/director/barista_draw.c
  - resource: src/director/converter_draw.c
---

# Archive, Lab and Den

Help the player try a choice within the world where it matters.

## Usage

Keep the resident or battle panel visible while choosing what to do. In the Den the resident stays beside the action list.

## Structure

Archive rows show their codes with details on the selected item. The Lab leaves real battle panels visible when placing a foe. Practice pairs a series list with the host. The Den uses the resident and the playfield as anchors.

In the [NetCafe](../game/netcafe.md#the-room), hold the field during a game. Roll’s hearts give away her crossing. Mark the selected landing with the bound key until the chase starts. On a battle grid, show MegaMan in his battle stance facing across the panels.

In [Guts Quake](../game/netcafe.md#guts-quake) use the ropes to count GUTS, BAM, STEP. Line up the fist with BAM and the wave crossing MegaMan’s feet with STEP. Put the bound direction and its arrow on the clear row beside MegaMan. Leave both clear of his helmet when he has to move up. Light the key throughout the timing window. Remove it on the first attempt and mark one lamp. Keep the beat going after a miss.

Glide calls out the threatened bridge. Show where the Wind chip will send a Catack and how far the others will advance. Keep the flames and the water path visible in Mick’s drill. The Academy Bot reacts as the last fire dies down. At AsterLand, use the same symbols on the order slip and the stock. Move the key from the paper to the selected chip. Follow each chip past the till into the box. Give the customer time to react. In Energy Converter the gold bracket follows the selected pair. Keep the falling pieces legible against a dark grid. Let the bar below CHAIN drain as MegaMan charges, then show the hit against the enemy’s remaining HP. At the counter, move the cue from the chosen ingredient to the finished cup. Keep back implicit throughout.

## Avoid

A row of controls along the bottom draws the eye away from play. An instruction box over a moving target hides the timing cue. Put the prompt beside the action and leave the playfield clear.

## Behaviour

Place a prompt at the action. The same movement check drives the direction mark and the input. Keep the target and score clear as an actor moves. Show the result before offering replay.

## Accessibility

Check each movement limit in a paused frame and again in motion with sound off. Verify that the direction cue changes when movement becomes impossible.

## Review

Check both limits of movement, a timing window, the quiet lawn, the first available choice and a return from a practice battle. Avoid text boxes over active play.

## Related

[Mapped actions](shortcuts.md) · [Portraits and speakers](portraits.md) · [Lists and focus](lists.md)
