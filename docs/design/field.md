---
type: Screen
title: "Field overlays"
description: "Keep the playfield readable through arrival, navigation, a save and the approach to a fight."
tags: [design, pet, ui]
group: Screens
symbols: ["cinema_draw", "capsule_draw", "director_draw_request_clear", "director_draw_map", "director_draw_layer_map", "director_draw_board", "director_draw_op_battle", "duel_describe"]
stories: ["act", "dive", "arrival", "save", "run-song", "clear", "map", "red-data", "board", "operator", "duel", "guardian"]
roles: ["LOOK_BAND_H", "LOOK_RAIL", "LOOK_FRAME", "LOOK_TEXT"]
ja_rules: {"Usage": "位置を確かめるときはマップ、一時的な出来事には短い通知を使います。地名を見出しに置き、マスを空けます。", "Avoid": "到着した地名をマップの上に残すと現在地と競合します。地図には専用の見出しを使います。", "Accessibility": "原寸で地名、数、位置の印を読みます。消音し、カプセルの知らせがHPや次の操作を隠さないか確認します。", "Behaviour": "経路、価格、時間は情報として示し、脅威の動きは危険なときに限ります。ライバル自身の言葉を使い、登場までは正体を伏せます。自分のランではないネットは、到着のカード、マップの隅、セーブの知らせで同じ名前を名乗ります。", "Review": "最初の表示から静止までを見ます。未知の相手と標語だけの寄り道を比べ、地図の終了と通知からメニューへの切替を実際の画面で確認します。"}
site: {"story": "map", "label": ["Map", "マップ"], "also": {"act": ["New act", "次の章の到着"], "dive": ["The week’s dive", "今週のダイブの到着"], "arrival": ["Area arrival", "エリア到着"], "guardian": ["Guardian", "ガーディアン"]}}
ja: ["フィールド上の表示", "到着時や移動中、セーブ時や戦闘直前にもフィールドの様子が分かります。", "HPを残し、上端の中央をデータカプセルに使います。右隅はゲージとLボタンの集計のために空けます。到着時には中央にエリア名を出し、マップでは地名を見出しにします。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T19:09:14Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/data-capsule.md
  - resource: docs/online/weekly-net.md
  - resource: src/director/capsule.c
  - resource: src/director/cinema.c
  - resource: src/director/director_map.c
  - resource: src/director/liberation_draw.c
  - resource: src/director/op_battle_draw.c
  - resource: src/director/director_duel.c
---

# Field overlays

Keep the playfield readable through arrival, navigation, a save and the approach to a fight.

## Usage

Use a map for orientation and a short notice for a passing event. The map title names the place while the grid stays available for navigation.

## Structure

Keep HP visible. The top centre belongs to the [Data Capsule](../game/data-capsule.md) and the corner opposite HP to a dark layer’s gauge and L’s counts. Centre the area name in the arrival sequence. The map uses the place as its title. A board carries its command and phase in the board’s own language.

## Avoid

An arrival name that lingers over the map competes with the current location. Give the map its own clear heading.

## Behaviour

Show a route, price or elapsed time as information. Reserve threatening motion for danger. A rival’s words belong to him. Keep the guardian’s identity hidden until the game permits the reveal.

A net that isn’t the player’s own run says so in everything that names a place or a save. [The week’s dive](../online/weekly-net.md#telling-a-dive-from-a-run) puts Weekly Dive on its first card, Deep Net 4 in the map’s corner and Dive saved in the capsule. Name it in the labels already there. An extra mark over the field would sit on the picture for a whole dive.

[Red Data](../world/level-design/red-data.md) puts the 50% trap chance on Open and labels Use Untrap as safe. Keep the contents hidden until the receipt. Leave starts selected and B leaves it alone. Untrap appears only while held. Once used in the PET, opening the crystal goes straight to the chip receipt.

## Accessibility

Read the area name, count and position mark at native size. With the sound off, check that a passing notice leaves the HP area and the next action visible.

## Review

Watch from the first visible frame through the hold. Compare an unidentified guardian with a side route that has only a motto. Check that the map closes cleanly and that a notice yields to a menu. Inspect the shot before assuming the field state proves an overlay is visible.

## Related

[Notices and rewards](feedback.md) · [Signals and uncertainty](signals.md) · [Portraits and speakers](portraits.md) · [Challenges and access](access.md)
