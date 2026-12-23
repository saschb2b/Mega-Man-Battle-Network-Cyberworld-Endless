---
type: Screen
title: "Dive Gift and reward picks"
description: "Compare a memory module, chip pack and program in the same choice layout."
tags: [design, pet, ui]
group: Screens
symbols: ["director_draw_pick", "workshop_draw", "library_card_compact", "look_navigator", "control_tag", "control_key"]
stories: ["gift", "chip", "chip-pad", "program", "reroll", "server", "workshop", "compress"]
roles: ["LOOK_NAV_H", "LOOK_NAV_LINE", "LOOK_CARD_FOOT", "LOOK_CURSOR_W", "LOOK_CHOICE_W"]
ja_rules: {"Usage": "メモリ、チップ、プログラムの間を移っても比較の配置を保ち、それぞれの効果を見本に反映します。", "Avoid": "使い切った後も引き直しを出すと空押しを招きます。操作表示を消し、新しい候補を読みやすくします。", "Accessibility": "手を止めてコード、個数、操作を読みます。質問を開き、キーを離して取り消した後も同じ品と見本が選ばれているか確認します。", "Behaviour": "確認中も元の3つを見せます。取り消すと内容と位置が戻り、使用後は引き直しの表示が消えます。ほかの選択ではライブラリのカード全体も使えます。サーバーの報酬はチップ3枚とプログラム1つの4行で、行をチップの絵の高さに揃えて送らずに見せます。圧縮の画面では、減るブロックを枠だけで描き、値段を行の右端に置きます。払えない行は薄くして残します。", "Review": "両方の表示密度でコードと個数を比べ、機器ごとの表示を確認します。操作可能になるまで長押しする場合と、引き直しの取消を試します。"}
site: {"story": "program", "label": ["Dive Gift · program", "ギフト・プログラム"]}
ja: ["ダイブギフトと報酬", "メモリ、チップ、プログラムを同じ配置で見比べられます。", "左に見本、右に選択肢を置きます。引き直せる間はリストの下にボタンを表示します。確率や確認はナビに代わってダイブサポートが伝えます。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T20:06:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/reward-pick.md
  - resource: src/director/reward_pick_draw.c
  - resource: src/director/workshop_draw.c
  - resource: src/library/library_draw.c
  - resource: src/gfx/pet_look.c
  - resource: src/core/controls_prompt.c
---

# Dive Gift and reward picks

Compare a memory module, chip pack and program in the same choice layout.

## Usage

Keep the same comparison layout as the selection crosses from memory to a chip to a program. Change the preview to show what each gift does.

## Structure

Put the preview on the left and the choices on the right. Keep the mapped reroll below the list while available. The Navigator gives way to Dive Support for odds and the question.

## Avoid

A reroll prompt after the last use invites a dead press. Remove the action once spent and leave the new choices readable.

## Behaviour

Keep the original three choices in view during confirmation. Returning from a cancelled reroll leaves the row and contents intact. After use the shortcut disappears. Other picks can use the full Library card.

A won Server's pick has four rows, three chips and a program. Each is the chip icon's height, so none scrolls and the information box keeps its four lines.

The NaviCust vendor's workbench keeps the draft's card and list. The blocks a program would lose are drawn hollow and go one by one once paid. The price ends each row, under the sum it is paid from. A row that can't be paid for stays in the list, dimmed.

## Accessibility

Read code, quantity and the mapped action with one hand off the controls. Open the question, release the key and cancel. Check the same item and preview are still selected.

## Review

Compare the chip code and count at both densities and the prompt on both devices. Check a hold through the first available frame and a cancelled reroll.

## Related

[Cards and previews](cards.md) · [Confirm in place](confirmation.md) · [Mapped actions](shortcuts.md)
