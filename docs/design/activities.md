---
type: Screen
title: "Archive, Lab and Den"
description: "Help the player try a choice within the world where it matters."
tags: [design, pet, ui]
group: Screens
symbols: ["archive_screen_draw", "director_draw_lab", "director_draw_spar", "director_draw_den", "den_game_picture", "den_story_picture"]
stories: ["archive", "lab", "spar", "den", "school"]
site: {"story": "den", "label": ["Virus Den", "ウイルスの庭"]}
ja: ["アーカイブ、ラボ、ウイルスの庭", "選んだものを、実際に使う場所で試せるようにします。", "アーカイブにはコードと詳細、バトルラボの敵配置には実際のパネル、練習には対戦リストと案内役を出します。ウイルスの庭ではウイルスと遊び場が中心です。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/director/archive_text.c
  - resource: src/director/lab_draw.c
  - resource: src/director/spar_draw.c
  - resource: src/director/den_draw.c
  - resource: src/director/den_game_draw.c
  - resource: src/director/den_story_draw.c
---

# Archive, Lab and Den

Help the player try a choice within the world where it matters.

## Structure

Archive rows show their codes with details on the selected item. The Lab leaves real battle panels visible when placing a foe. Practice pairs a series list with the host. The Den uses the resident and the playfield as anchors.

## Behaviour

Place a prompt at the action. The same movement check drives the direction mark and the input. Keep the target and score clear as an actor moves. Show the result before offering replay.

## Review

Check both limits of movement, a timing window, the quiet lawn, the first available choice and a return from a practice battle. Avoid text boxes over active play.

## Related

[Mapped actions](shortcuts.md) · [Portraits and speakers](portraits.md) · [Lists and focus](lists.md)
