---
type: Pattern
title: "Notices and rewards"
description: "Reserve attention in proportion to the event and keep the next action clear."
tags: [design, pet, ui]
group: Patterns
symbols: ["capsule_draw", "capsule_post", "capsule_say", "capsule_alert_draw", "capsule_player_draw", "director_draw_request_clear", "emblem_notice_draw", "emblem_slot"]
stories: ["save", "run-song", "player", "new-song", "joins", "mail-news", "count", "clear", "emblem", "log", "act", "arrival", "guardian"]
roles: ["LOOK_PANEL_GOLD", "LOOK_TEXT", "LOOK_CARD_DARK", "LOOK_CAPS_H"]
ja_rules: {"Usage": "知るだけのことは1行で、操作できることはバッジとボタンのあるお知らせで伝えます。どちらもデータカプセルに出します。判断が必要なときだけ質問します。", "Avoid": "達成の帯に報酬を重ねると理由が隠れます。知らせごとに場所を変えると、どこを見ればよいか分かりません。", "Accessibility": "音を切ってお知らせを読みます。ボタンを押さずに見送り、後でナビログから報酬を探します。タップも試します。", "Behaviour": "依頼達成の帯が消えてからエンブレムを出します。カプセルのボタンかタップでナビログの該当項目が開きます。放っておいても消えます。読む前に戦闘や会話が始まったら、終わった後に最初から出します。セーブには顔も入力も不要です。", "Review": "明暗の違う背景で登場、静止、中断、終了を見ます。お知らせの表示中と待機中にボタンを押し比べ、二重に受け取らず、音と表示が対応するかを確かめます。"}
states: [[["Request clear", "依頼達成"], ["Finish the ribbon before the award appears.", "達成の帯が消えてから報酬を出します。"]], [["Capsule button or tap on an alert", "お知らせ中にボタン・タップ"], ["Do what the alert says. An Emblem opens Navi Log at the earned entry.", "お知らせに書かれた操作をします。エンブレムならナビログの該当項目を開きます。"]], [["Capsule button or tap otherwise", "それ以外でボタン・タップ"], ["Open the player and hold the game under it.", "プレイヤーを開き、ゲームを止めます。"]]]
site: {"story": "emblem", "label": ["New Emblem", "新しいエンブレム"], "also": {"player": ["Data Capsule, open", "開いたデータカプセル"], "mail-news": ["New mail", "新着メール"], "run-song": ["Song on the run", "ランの曲"], "joins": ["A virus joins", "ウイルスが仲間に"]}}
ja: ["通知と報酬", "出来事の大きさに合わせて目立たせ方を変え、次にできることを伝えます。", "セーブは画面上部のデータカプセルに1行で出します。エンブレムや新しい曲は、バッジと名前、操作の表示が入る大きさに広がります。依頼達成には帯を使います。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T17:14:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/game/data-capsule.md
  - resource: src/director/capsule.c
  - resource: src/director/cinema.c
  - resource: src/director/request_clear.c
  - resource: src/core/emblem_notice.c
  - resource: src/director/emblem_news.c
  - resource: src/core/emblem_art.c
---

# Notices and rewards

Reserve attention in proportion to the event and keep the next action clear.

## Usage

Passing news goes to the [Data Capsule](../game/data-capsule.md), one piece after the other. Use a line for a save. Give a named award room for the badge and a button to inspect it. Reserve a question for a decision the player still needs to make.

## Structure

A save is a line in the capsule, clear of HP. An Emblem or a new song makes it grow until a badge, a name and an action fit. A completed request earns a ribbon. An arrival names the area. A guardian owns the reveal.

## Avoid

Stacking the award on top of Request Clear hides the reason it appeared. A new corner for each kind of notice leaves the player looking for them. Let each message finish in turn, in the one place.

## Behaviour

Let Request Clear leave before showing the Emblem. The capsule’s button or a tap opens the earned item in the Navi Log. Left alone, it goes by itself. News cut short by a battle or a chat before it could be read comes again, whole, once MegaMan is free. Save feedback has no speaker and asks for no input.

## Accessibility

Mute the chime and read the alert. Let it go unanswered, then find the award in Navi Log. Test the tap path as well.

## Review

Check entry, rest, interruption and exit against a bright and dark field. Press the button on an alert, on the song at rest and with nothing up. Confirm the award is granted only once and a chime has a visible counterpart.

## Related

[Timing and interruption](timing.md) · [Navi Log and Request BBS](progress.md) · [Field overlays](field.md)
