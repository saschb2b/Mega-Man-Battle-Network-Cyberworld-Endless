---
type: Component
title: "Navigator and information"
description: "Keep a speaker, the selected subject and its explanation in the same reading area."
tags: [design, pet, ui]
group: Components
symbols: ["look_info", "look_navigator", "look_navigator_page", "look_tag", "look_new"]
stories: ["gift", "log", "request", "archive", "spar", "route", "defaults"]
site: {"story": "gift", "label": ["Memory", "メモリ"]}
ja: ["ナビと情報欄", "話し手と選んだもの、その説明を一か所で読めるようにします。", "物の説明は情報欄に。ナビが話すときは顔と白い紙面を添えます。標準のナビ欄には40×48の顔と最大3行の文章が入ります。"]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:32:00Z }
sources:
  - resource: docs/engine/ui.md
  - resource: src/gfx/pet_look.h
  - resource: src/gfx/pet_look.c
---

# Navigator and information

Keep a speaker, the selected subject and its explanation in the same reading area.

## Structure

Use the information box for an object. Add the portrait and white page when somebody speaks. The standard Navigator reserves a 40×48 face and up to three lines. Use the page helper when the header needs a grade, HP or a shortcut.

## Behaviour

Keep the speaker’s identity stable during a page change. Status and action belong on the strip. A machine asks without a face. Mark new content separately from progress or selection.

## Review

Check the longest copy and the maximum counter together. A change of focus should update the words and portrait on the same frame. Check Yes and No on the last line.

## Related

[Portraits and speakers](portraits.md) · [Confirm in place](confirmation.md) · [Type and spacing](type-and-space.md)
