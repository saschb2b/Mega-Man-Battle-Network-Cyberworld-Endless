---
type: Component
title: "Virus Den resident"
description: "The resident anchors the Den while actions, facts and play change around it."
tags: [design, pet, ui]
group: Screen patterns
symbols: ["director_draw_den", "den_pet_portrait", "den_info", "den_game_picture"]
roles: ["LOOK_NAVY", "LOOK_GOLD", "LOOK_TEXT"]
contains: ["row-cursor", "information-box"]
variants:
  den: [6, 16, 155, 88, ["Den · resident, HP and habitat", "庭・住人とHPと生息地"]]
  school: [6, 16, 228, 136, ["School Call · prompt on the field", "スクールコール・場内の操作"]]
ja: ["ウイルスの庭の住人", "住人を中心に行動、情報、遊びを切り替えます。", "庭のページは姿と情報を一緒に置き、ゲーム中は遊び場を空けて対象のそばに操作を出します。", "常に住人を話し手にしたり、ゲーム中までメニューの行動リストを残したりしません。", "庭では住人に155×88の枠、行動に68×88のパネルを使い、下に高さ46の説明欄を置きます。", "動く住人がHPや選択中の行動に重ならないか確認します。遊びでは消音して対象の上の操作表示を探します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: docs/design/activities.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-den.png
  - resource: docs/screenshots/ui-school.png
---

# Virus Den resident

The resident anchors the Den while actions, facts and play change around it.

## Specs

The Den gives the resident a 155 × 88 window and the action list a 68 × 88 panel. A 46-pixel information area sits below.

## Do

Keep the portrait and facts together on the Den page. During a game, leave the playfield clear and show prompts at their targets.

## Don’t

Don’t turn the resident into a speaking Navigator by default or carry the menu’s action list into active play.

## Accessibility

Check that the resident’s motion stays clear of HP and the active action. In play, mute the sound and locate the prompt on its target.

## Related

See [Archive, Lab and Den](../activities.md) for behaviour and review checks. Compare [Live preview](live-preview.md).
