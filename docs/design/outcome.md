---
type: Screen
title: "Result and records"
description: "Explain how the run ended before showing what the player earned."
tags: [design, pet, ui]
group: Screens
symbols: ["title_summary_draw", "look_tabs", "navi_log_draw"]
stories: ["result", "records", "log"]
roles: ["LOOK_PILL_H", "LOOK_NEW", "LOOK_PANEL_GOLD", "LOOK_NAV_LINE"]
ja_rules: {"Usage": "リザルトで終了理由を示し、収集の進捗は記録に置きます。周回を比べる前に原因が読めます。", "Avoid": "新着の印で相手を覆うと終了理由が隠れます。該当するタブに置きます。", "Accessibility": "バーの色に頼らず結果と残りHPを読みます。記録へ移って戻り、選択タブと操作の対応を確認します。", "Behaviour": "利用できるときは結果に動画保存、記録にナビログを添えます。変化を確認するまでタブに新着を残し、通常の決定は表示しません。ショートネットをクリアした時は最後の場面の中に出て、記録から場面へ戻ります。今週のダイブの帯はWEEKLY DIVEで、記録には見つけたものの行方と自分のランの場所を出します。", "Review": "両方のページと復帰を確認します。長い名前、少ないHP、周回の条件と一緒に原因が読め、次の入力を受ける準備ができているか見ます。"}
site: {"story": "result", "label": ["Result", "リザルト"], "also": {"records": ["Records", "記録"]}}
ja: ["リザルトと記録", "手に入れたものを見せる前に、ランがどう終わったかを伝えます。", "リザルトは対戦相手や勝利を結果の隣に、集計をナビ欄の上に出します。記録ではコレクションと戦績を進行状況やシードと一緒に表示します。"]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T19:09:14Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/scenes/title_summary.c
  - resource: src/gfx/pet_look.c
  - resource: src/core/navi_log.c
---

# Result and records

Explain how the run ended before showing what the player earned.

## Usage

Use Result to explain the ending. Put longer-term collection progress on Records so the player can read the cause before comparing runs.

## Structure

RESULT puts the opponent or victory beside the outcome and the counts above the Navigator. RECORDS pairs collection and record panels with progress and seed information.

## Avoid

Letting a new badge cover the opponent hides the answer to what ended the run. Keep the mark on the relevant tab.

## Behaviour

Keep Save video beside the result when available and Navi Log beside the record. Carry a new mark on the tab until the player sees what changed. A regular confirm needs no label. After a short net is won the card belongs to [its last scene](../game/base-camp.md#the-short-nets-end), which takes over on RECORDS. A weekly dive’s card has WEEKLY DIVE on its band. RECORDS then says what becomes of the finds and which row of the title is the player’s own run.

## Accessibility

Read the outcome word and remaining HP without using the bar colour. Turn to Records and back. Check the selected tab and the action attached to it.

## Review

Check both pages and the path back. Keep the cause visible alongside long names, low HP and the run modifiers. Confirm the page is ready before the next press.

## Related

[Navigator and information](navigator.md) · [Notices and rewards](feedback.md) · [Navi Log and Request BBS](progress.md)
