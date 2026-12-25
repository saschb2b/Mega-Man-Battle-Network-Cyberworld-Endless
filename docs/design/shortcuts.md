---
type: Component
title: "Mapped actions"
description: "Put the player’s current binding where the action happens and keep it legible across devices."
tags: [design, pet, ui]
group: Components
symbols: ["control_toggle", "control_toggle_span", "control_key", "control_key_width", "control_hint", "control_hint_width", "control_tag", "control_tag_width", "control_info", "look_hint", "look_hint_width"]
stories: ["keys", "pad", "chip", "chip-pad", "reroll", "emblem", "player", "route", "log", "replays"]
roles: ["LOOK_ORANGE", "LOOK_PAGE", "LOOK_INK", "LOOK_CAPS_H"]
ja_rules: {"Usage": "分かりにくい操作は対象のそばに示します。この例ではコントローラーとキーボードを切り替えると引き直しがRBからEに変わります。", "Avoid": "MachGun3のBはチップコードです。機器を変えたときに変えるのは引き直しのキーだけです。", "Accessibility": "長いキー名を割り当ててパッドに切り替え、操作名が読めるか確認します。タッチでは表示範囲の両端を押します。", "Behaviour": "直前に使った機器と現在の割り当てに従い、キー、丸いボタン、記号を描き分けます。操作一覧を画面下に置かず、移動・決定・戻るは省きます。操作できる間だけ対象に表示します。タップ範囲は操作に合わせ、時間制限のある表示は有効な間だけ出します。", "Review": "同じ報酬をキーボードとパッドで比べます。長い名前、長押し、確認を閉じた直後を試し、押したまま次の項目が決まらないか確認します。"}
states: [[["Keyboard", "キーボード"], ["Show the bound key in a keycap. The example uses E.", "割り当てたキーを表示します。例ではEです。"]], [["Controller", "パッド"], ["Use the matching button shape. Here it reads RB.", "対応するボタンの形を使います。例ではRBです。"]], [["Remap", "変更"], ["Measure the new binding before placing the action.", "変更したキー名の幅を測ってから操作名を置きます。"]]]
site: {"story": "chip-pad", "label": ["Dive Gift · controller", "ギフト・パッド"]}
ja: ["操作の表示", "実際に割り当てたキーやボタンを、使う場所に表示します。", "操作のすぐそばにキーの形や短いラベルを置きます。機器によって幅が変わるので、表示する文字を測って配置します。チップコードは常にアルファベットです。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T21:42:35Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/core/controls_prompt.c
  - resource: src/gfx/pet_look.c
---

# Mapped actions

Put the player’s current binding where the action happens and keep it legible across devices.

## Usage

Name a less obvious action next to its target. Switch between Controller and Keyboard here to see Reroll change from RB to E.

## Structure

Attach the key face to the selected object, actor or destination. A shortcut for a whole set belongs beside that set, as with Reroll. Add a short verb only when the target alone is ambiguous. Measure with the matching width function. The low-level text hint is for an already resolved key. A chip code stays a letter.

## Avoid

Never collect commands in a footer. Keep familiar navigation, confirm and back implicit. A description or score can stay in its own panel. Treating the B beside MachGun3 as a button confuses the chip code with a binding. Only the Reroll key changes with the device.

## Behaviour

Read the last device and active binding. A keyboard key, controller disc and PlayStation symbol have distinct silhouettes. A PlayStation’s words go by its age: Options and Share on a PlayStation 4 pad, Create on the 5’s, Start and Select on a PlayStation 3 pad, a PSP and a Vita. Keep confirm and cancel implicit on PET lists. Leave out button footers. Put a less familiar shortcut beside the item it affects, as the [Navi Log](progress.md) does with Share. Let focus carry the prompt. Clear it during a committed move, a disabled state or a result. Move the touch target with its action. Show the timed input at the target only while meaningful.

## Accessibility

Try the longest remapped key with a keyboard, then switch to a pad. Confirm the label still describes the action. On touch, tap both edges of its visible target.

## Review

Compare the keyboard and controller versions of the same reward. Look at the item while moving focus. The cue must follow without covering it. Check a long remap, a held input and the first frame after a modal closes. A held press cannot choose the next item.

## Related

[Lists and focus](lists.md) · [Confirm in place](confirmation.md) · [Notices and rewards](feedback.md)
