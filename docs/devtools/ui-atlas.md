---
type: Tool
title: "UI Atlas"
description: "Build a searchable PET design system from its OKF concepts, compare the game’s actual frames and publish selected examples on the site."
tags: [design, pet, ui, tools, site]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T15:52:00Z }
sources:
  - resource: tools/ui_atlas.py
  - resource: tools/ui_design.py
  - resource: tools/ui_capture.py
  - resource: tools/ui_stories.py
  - resource: tools/site_design.py
  - resource: https://github.com/saschb2b/Open-Design-System-Format/blob/main/SPEC.md
---

# UI Atlas

Open the [PET Design System](../design/) first. The concepts give each part a job and point to its relatives. The [measured rules](../engine/ui.md) and [owner’s decisions](../game/fidelity.md) govern the design. The renderer owns the values. The atlas and site read those sources.

## Find and compare

From the repository root, `python3 build.py ui-atlas --list` lists the concepts, C functions and story ids. `--check` validates the catalogue. Both work without game data, SDL or Pillow.

```sh
python3 build.py ui-atlas
python3 build.py ui-atlas shortcuts rewards
python3 build.py ui-atlas look_navigator --ref origin/dev
tools/verify.py ui-atlas chip chip-pad --native --ref HEAD --fail-on-diff
```

Open `.build/ui-atlas/index.html` in a browser. It works offline. A specific example has a fragment like `#rewards/chip-pad`. Search by task, label or C name. Expand a function to see its implementation and callers. A helper selection includes the concepts that name it and screens with a drawing function in a direct caller’s file. This is a conservative source search. It cannot tell which path a particular frame exercised.

Use your local game data as for the [agent tools](agents-tools.md) and install Pillow. The full set uses BN6, BN5 DS and BN4. A story starts a fresh game under `.build/` with a fixed seed and local network previews. It runs the route and scenario steps, checks the destination, takes the whole native frame, then replays for the 720×480 display at the same game times. The headless pipe counts completed frames. The display capture takes a zero-based draw index. The display selector reports actual UI density. A second-screen story has just its own canvas. `--native` skips the display replay.

Compare the first input, holds and exits by eye. Play, pause or step the sampled frames. A sequence samples at its declared stride, so it can miss a change between samples. A story checks the state at the start of sampling. A separate [scenario](scenarios.md) owns the full input sequence and its assertions. A state check alone cannot establish that an overlay is visible.

`--ref` uses the agent tools’ cached native host build of the named commit. It compares each pair of corresponding samples and reports changed pixels and any shift in arrival time. A reference has to understand the same steps and state assertions. A missed state fails the capture and keeps the previous atlas. A difference leaves a reviewable atlas and returns failure only with `--fail-on-diff`. A focused build replaces the local selection.

## Add a state

1. Reuse an existing entry when the state already has one. Otherwise give a `Story` in `tools/ui_stories.py` a stable id, a visible label, a route or start, and a state expectation. Reuse named setup steps from scenarios. End at the state to inspect. Choose up to 16 samples and a stride in game frames. Give variants of one device-dependent example the same label and different device names.
2. Link it from the relevant concepts in `docs/design/`. For a new concept add one link to the group in its index. Use an existing file as the template. The build reads the one-line JSON values of `title`, `description`, `symbols`, `stories`, `site` and `ja` from the YAML. Use the headings Structure, Behaviour, Review and Related. Link neighbours by relative filename. The symbols name definitions in the tree. Every exported look and input helper in the two shared headers needs a concept.
3. Put shared ink and dimensions in `src/gfx/pet_look.h`. Use the PET helpers for the new surface. Check `--check`, preview the affected stories and compare their callers. Look at 240×160 before reviewing the larger display. Check each language of the site when the public example changes.

## Public examples and ODSF

The English and Japanese homepages link to `design/` in their own language. Each concept’s `site.story` chooses a whole frame. Give each distinct public story one pair of English and Japanese labels in `site.label`. Other entries that use that story get its thumbnail too. The `ja` field holds the translated heading, summary and structure. An optional `site.clip` names a reviewed clip already in the site’s media collection.

Run `python3 build.py ui-atlas --site-frames` or name the affected concept. Review the middle sample of each selected sequence in `.build/ui-frames/` and copy just the approved full frames to `docs/screenshots/` under the same filenames. Keep all private game data and the local comparison out of the site. The normal site build uses only those checked-in examples, the concepts and the PET header. It needs no game session.

Both builds project the design subtree as a standalone [Open Design System Format](https://github.com/saschb2b/Open-Design-System-Format/blob/main/SPEC.md) bundle. Its root declares OKF and ODSF 0.2. The palette concept carries the generated tokens and each illustrated concept links its HTML example. The local bundle sits beside the viewer. The site serves the English bundle at `design/index.md`. Its source and provenance stay in the repository’s knowledge base.
