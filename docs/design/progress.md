---
type: Screen
title: "Navi Log and Request BBS"
description: "Give the selected goal a stable place for its context, progress and next action."
tags: [design, pet, ui]
group: Screens
symbols: ["navi_log_draw", "gallery_draw", "emblem_card", "emblem_slot", "director_draw_requests", "director_draw_request_clear"]
stories: ["log", "log-later", "replays", "request", "count", "clear", "emblem"]
roles: ["LOOK_NAV_H", "LOOK_NAV_LINE", "LOOK_NEW", "LOOK_GOLD", "LOOK_BAND_H"]
ja_rules: {"Usage": "コレクションは一覧のマスで、長い依頼名は行で見せます。選んだ目標の説明は同じ位置に置きます。", "Avoid": "見出しの斜線にピン留め操作を置くと対象から離れます。説明の上の帯に置きます。", "Accessibility": "細いゲージを隠して数値で進捗を読みます。四隅で選択を探し、新着とピン留めを区別します。開いているページは印の幅で見分けます。", "Behaviour": "細いゲージがあっても数値で進捗を示します。獲得通知から該当の項目を開き、ピン留めと未読を描き分けます。すべて達成したページは印と名前と数を金色にし、未読のあるページも印で示します。", "Review": "最長の等級と解除の表示、最大の数、長い依頼、通知から同じ目標への移動を確認します。斜線は空けます。"}
site: {"story": "log", "label": ["Navi Log", "ナビログ"], "also": {"log-later": ["Navi Log, a page finished", "ナビログ・達成したページ"], "request": ["Request BBS", "依頼掲示板"]}}
ja: ["ナビログと依頼掲示板", "目標の内容、進み具合、次にすることを同じ場所に表示します。", "一覧の隣にエンブレムを置き、ナビ欄の両端にランクと操作、その間に進み具合を表示します。依頼掲示板では一覧を見ながら配達員の質問に答えられます。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T07:14:05Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/core/navi_log.c
  - resource: src/core/replay_gallery.c
  - resource: src/core/emblem_art.c
  - resource: src/director/request_panel.c
  - resource: src/director/request_clear.c
---

# Navi Log and Request BBS

Give the selected goal a stable place for its context, progress and next action.

## Usage

Use a grid to scan a collection and a list for requests with longer names. Give the selected goal a stable place for its description.

## Structure

Place the emblem beside the collection grid. Keep the grade at one end of the Navigator strip and the action at the other. Fit status between them. Put a mark for each page on the grid's lower frame, the open one twice as wide. The Request BBS uses a list and a courier who can ask a question in place.

Where the game saves video, use the [Route](routes.md) pair of tabs. Put the mapped Select key on the other tab so the shoulders still turn pages. Show the duration under each thumbnail. Put Share or File with the selected clip’s date and outcome. Hide unavailable actions and leave the clip count in the title bar. In File, put Copy path beside the filename. Play the selected movie at full size and return to the same corners.

## Avoid

Putting PIN in the title stripes separates it from the goal. Keep the action on the strip above the explanation. Leave Play, Back and Resume implicit. A row of button reminders below the gallery separates the shortcuts from their targets.

## Behaviour

Keep progress legible as a number, including when a finer rule shows progress too. The count of a request or of the pinned goal goes by in the [Data Capsule](../game/data-capsule.md) after something moved it. A new emblem opens to the earned entry. Distinguish a pinned goal from an unread one. Turn a page’s mark, name and count gold when nothing on it is left to earn. Show which page has the unread entry.

Let the cursor settle before playing a silent preview inside the selected thumbnail. Keep the corners, duration and other clips still. Stop the preview immediately when focus moves. A player can open the full movie at any time.

## Accessibility

Read progress as a number with the fine gauge hidden. Find the selected goal by its corners and distinguish a new entry from a pinned one. Find the open page by the width of its mark.

## Review

Check the widest grade with UNPIN, the largest counter, a long request, and the change from an earned notice to that same goal. Do not cover the stripes.

## Related

[Notices and rewards](feedback.md) · [Navigator and information](navigator.md) · [Cards and previews](cards.md)
