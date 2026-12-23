---
type: Component
title: "Data Capsule"
description: "One small box at the top of the field tells what happened, holds what goes on and opens to its controls."
tags: [design, pet, ui]
group: Components
symbols: ["capsule_draw", "capsule_post", "capsule_say", "capsule_alert_draw", "capsule_player_draw"]
roles: ["LOOK_NAVY_LO", "LOOK_EDGE", "LOOK_GREEN_HI", "LOOK_PANEL_GOLD", "LOOK_TEXT"]
contains: ["emblem-slot", "key-face"]
variants:
  run-song: [106, 2, 28, 15, ["At rest · song on the run", "待機・ランの曲"]]
  player: [46, 2, 148, 58, ["Open · five buttons", "展開・5つのボタン"]]
  emblem: [55, 2, 130, 28, ["Alert · one action", "お知らせ・操作は1つ"]]
  mail-news: [54, 2, 132, 28, ["Alert · SciLab’s mail", "お知らせ・科学省のメール"]]
  joins: [50, 2, 140, 48, ["Picture · a virus on its way", "映像・ウイルスの移動"]]
ja: ["データカプセル", "画面上部の小さな枠が出来事を知らせ、続いていることを示し、開くと操作できます。", "知るだけのことは1行で、操作できることはお知らせで伝えます。縁の色で種類を示します。続いているものは水色、良い知らせは緑、新しい品は金、失敗はオレンジです。待っている知らせは順番に最後まで見せます。", "判断、ガーディアンの台詞、戦闘の状態は入れません。HPの上まで広げず、2つの知らせを同時に出さず、伝えることがなければ残しません。", "上端の中央に置き、両端を丸くします。待機中は幅28、高さ15で、音符と音量を示します。1行の知らせも同じ高さで、幅は文字に合わせます。お知らせは高さ28で、アイコン、見出し、名前、ボタンとその働きを並べます。開くと幅148、高さ58です。枠が先に動き、中身は3フレーム遅れて続きます。", "割り当てたボタンだけで開閉し、次にタッチだけで試します。音を消してお知らせを読みます。途中で戦闘に入り、終わった後に最初から出るか確認します。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T21:37:18Z }
sources:
  - resource: docs/design/feedback.md
  - resource: docs/game/data-capsule.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/director/capsule_draw.c
  - resource: src/director/capsule_player.c
  - resource: docs/screenshots/ui-run-song.png
  - resource: docs/screenshots/ui-player.png
  - resource: docs/screenshots/ui-emblem.png
  - resource: docs/screenshots/ui-joins.png
  - resource: docs/screenshots/ui-mail-news.png
---

# Data Capsule

One small box at the top of the field tells what happened, holds what goes on and opens to its controls.

## Specs

It hangs at the top centre with rounded ends. At rest it is 28 by 15 pixels, a note and the song’s level. A line of news is as tall and as wide as its words. An alert is 28 tall, with an icon, a heading in small capitals, a name and its button above what that does. Open it is 148 by 58. The box moves first and its contents follow three frames later.

## Do

Use a line for a thing to know and an alert for a thing to act on. Let the edge say the kind. Cyan goes on, green is good news, gold is new and orange went wrong. Give a waiting message its whole turn.

## Don’t

Don’t put a decision, a guardian’s line or a battle’s state in it. Don’t grow it over HP, show two messages at once or keep it up with nothing to tell.

## Accessibility

Open and close it with the mapped button alone, then by touch alone. Read an alert with the sound off. Walk into a battle halfway through one and check that it comes again from the start.

## Related

See [Notices and rewards](../feedback.md) for behaviour and review checks. Compare [In-place question](in-place-question.md).
