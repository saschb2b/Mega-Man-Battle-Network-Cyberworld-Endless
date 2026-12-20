---
type: Component
title: "Primary action"
description: "A bright button gives a single next step a fixed destination beside or below the list."
tags: [design, pet, ui]
group: Components
symbols: ["look_button", "look_choice"]
roles: ["LOOK_CHOICE_W", "LOOK_PAGE"]
contains: ["choice-marker"]
variants:
  setup: [82, 80, 64, 22, ["Next · focused, with triangle", "次へ・三角で選択中"]]
  lab: [10, 137, 74, 22, ["Battle · focus still on the list", "バトル・一覧を選択中"]]
ja: ["主操作ボタン", "一覧の横や下に、次に進むための明るいボタンを置きます。", "準備の次へとラボのバトルは同じボタンを使います。ボタンが選択中のときだけ三角を添えます。", "すべての行を主操作ボタンにしません。選択が移るまで矢印は一覧に残します。", "明るい面の中央に大文字を置きます。左に三角用の余白を取り、ラボでは右に数の欄を置きます。", "パッドだけで行と操作を往復します。操作に移ると三角が付き、元の行が選択中に見えないか確認します。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:02:00Z }
sources:
  - resource: docs/design/lists.md
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: docs/screenshots/ui-setup.png
  - resource: docs/screenshots/ui-lab.png
---

# Primary action

A bright button gives a single next step a fixed destination beside or below the list.

## Specs

The button has a bright face and centred capitals. The choice triangle has its own gutter to the left. In the Lab the count occupies a separate field to the right.

## Do

Use the same button for Next in Setup and Battle in the Lab. Add the choice triangle when the button itself has focus.

## Don’t

Don’t make every selectable row a primary button. Keep the arrow in the list until focus moves.

## Accessibility

Move between the list and the action using only a pad. Confirm the triangle appears when the action takes focus and the previous row stops claiming it.

## Related

See [Lists and focus](../lists.md) for behaviour and review checks. Compare [Choice triangle](choice-marker.md).
