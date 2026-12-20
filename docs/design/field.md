---
type: Screen
title: "Field overlays"
description: "Keep the playfield readable through arrival, navigation, a save and the approach to a fight."
tags: [design, pet, ui]
group: Screens
symbols: ["cinema_draw", "cinema_note_box", "director_draw_map", "director_draw_layer_map", "director_draw_board", "director_draw_op_battle", "duel_describe"]
stories: ["act", "arrival", "save", "map", "board", "operator", "duel", "guardian"]
site: {"story": "map", "label": ["Map", "マップ"]}
ja: ["フィールド上の表示", "到着時や移動中、セーブ時や戦闘直前にもフィールドの様子が分かります。", "HPを残し、反対側の隅を小さな通知に使います。到着時には中央にエリア名を出し、マップでは地名を見出しにします。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/director/cinema.c
  - resource: src/director/director_map.c
  - resource: src/director/liberation_draw.c
  - resource: src/director/op_battle_draw.c
  - resource: src/director/director_duel.c
---

# Field overlays

Keep the playfield readable through arrival, navigation, a save and the approach to a fight.

## Structure

Keep HP visible and reserve the opposite corner for quiet status. Centre the area name in the arrival sequence. The map uses the place as its title. A board carries its command and phase in the board’s own language.

## Behaviour

Show a route, price or elapsed time as information. Reserve threatening motion for danger. A rival’s words belong to him. Keep the guardian’s identity hidden until the game permits the reveal.

## Review

Watch from the first visible frame through the hold. Compare an unidentified guardian with a side route that has only a motto. Check that the map closes cleanly and that a notice yields to a menu. Inspect the shot before assuming the field state proves an overlay is visible.

## Related

[Notices and rewards](feedback.md) · [Signals and uncertainty](signals.md) · [Portraits and speakers](portraits.md) · [Challenges and access](access.md)
