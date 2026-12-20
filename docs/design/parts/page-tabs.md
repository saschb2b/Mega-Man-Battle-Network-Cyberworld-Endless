---
type: Component
title: "Page tabs"
description: "A tab switches the content within the current task."
tags: [design, pet, ui]
group: Components
symbols: ["look_tabs", "look_pill", "look_button", "director_draw_fork"]
roles: ["LOOK_PILL_H", "LOOK_TABS_IN", "LOOK_TAB_GAP"]
contains: ["key-face"]
variants:
  game: [5, 16, 230, 21, ["Settings · three pages", "設定・3ページ"]]
  route: [5, 14, 230, 19, ["Route · next page available", "ルート・次のページあり"]]
  setup: [5, 16, 230, 21, ["Setup · active page first", "準備・先頭が選択中"]]
  result: [5, 15, 230, 19, ["Result and Records", "結果と記録"]]
  revisit: [5, 14, 230, 19, ["Route · previous page available", "ルート・前のページあり"]]
  audio: [5, 16, 230, 21, ["Settings · middle tab", "設定・中央のタブ"]]
  display: [5, 16, 230, 21, ["Settings · first tab", "設定・先頭のタブ"]]
  records: [5, 15, 230, 19, ["Records active · Result at left", "記録を選択・左は結果"]]
  lab: [3, 0, 234, 19, ["Lab · four pages", "ラボ・4ページ"]]
  missed: [5, 14, 230, 19, ["Route · same tab with a lost signal", "ルート・失われた信号"]]
  defaults: [5, 16, 230, 21, ["Current tab during reset", "初期化中のタブ"]]
ja: ["ページタブ", "同じ目的の画面内で内容を切り替えます。", "準備、設定、結果では同列のページを共通のL/R行で切り替えます。ルートの2つの一覧では選択タブと行をつなぎ、別のタブに割り当てを出します。", "1ページだけの画面にタブを付けたり、二つの操作を同時に選択中に見せたりしません。", "共通のL/R行は両端の余白と間隔を引いた幅を等分し、現在のページにはlook_button、ほかにはlook_pillを使います。ルートは一覧内の高さ10ピクセルの見出しで選択タブと枠をつなぎ、別のタブにキーの幅を確保します。", "白黒で形から選択中のページを探します。パッドと再割り当てしたキーで往復し、設定では各タブの端をタップします。切替後の行と説明が同じページか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T16:50:00Z }
sources:
  - resource: docs/design/lists.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-game.png
  - resource: docs/screenshots/ui-result.png
  - resource: docs/screenshots/ui-revisit.png
  - resource: docs/screenshots/ui-route.png
  - resource: docs/screenshots/ui-setup.png
  - resource: docs/screenshots/ui-audio.png
  - resource: docs/screenshots/ui-display.png
  - resource: docs/screenshots/ui-records.png
  - resource: docs/screenshots/ui-lab.png
  - resource: docs/screenshots/ui-missed.png
  - resource: docs/screenshots/ui-defaults.png
---

# Page tabs

A tab switches the content within the current task.

## Specs

The shared L/R row splits the width equally after subtracting both insets and all gaps. Its active page uses look_button and its peers use look_pill. ROUTE uses a separate 10-pixel heading inside the list. It joins the active tab to the window and reserves space for the other tab’s mapped key.

## Do

Use the shared L/R row for peer pages in Setup, Options and Result. For ROUTE’s two lists, connect the active tab to its rows and put the mapped key on the other tab.

## Don’t

Don’t add a row of tabs for a single page or use the selected treatment for a second live control.

## Accessibility

Find the active page by shape with colour removed. Switch both ways on a pad and a remapped keyboard. Tap each Options tab at its edges. After a page change, verify the row and its explanation belong to the same page.

## Related

See [Lists and focus](../lists.md) for behaviour and review checks. Compare [Title band](title-band.md).
