---
type: Tool
title: "UI Atlas"
description: "Build a searchable PET design system from its OKF concepts, compare the game’s actual frames and publish selected examples on the site."
tags: [design, pet, ui, tools, site]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T17:13:43Z }
sources:
  - resource: tools/ui_atlas.py
  - resource: tools/ui_design.py
  - resource: tools/ui_capture.py
  - resource: tools/ui_stories.py
  - resource: tools/site_design.py
  - resource: https://github.com/saschb2b/Open-Design-System-Format/blob/main/SPEC.md
  - resource: https://m3.material.io/components/tabs/overview
  - resource: https://m3.material.io/components/tabs/specs
  - resource: https://m3.material.io/components/tabs/guidelines
  - resource: https://m3.material.io/components/tabs/accessibility
---

# UI Atlas

Open the [PET Design System](../design/) first. The concepts give each part a job and point to its relatives. The [measured rules](../engine/ui.md) and [owner’s decisions](../game/fidelity.md) govern the design. The renderer owns the values. The atlas and site read those sources.

## Start with the part or the screen

The [component library](../design/parts/) and the [guide](../design/) share one set of examples. Use an atom for an individual mark, a component for an arrangement with a repeatable job and a screen pattern for a larger, specialised task. The [route diagram](../design/parts/signal-path.md) stays together because its trace and endpoint always express the same selection. The [message box](../design/parts/message-box.md) combines parts that also occur separately.

On the site, Components compares a part across frames. Compositions goes the other way. Choose a number to locate a part, then its name to see the alternatives. The Guide describes whole tasks, including motion and interruption. Search finds a phrase, helper or token across all three views. A link such as `design/#components/page-tabs/specs` opens that section in either language.

The four sections follow the reading order of Material’s [tabs](https://m3.material.io/components/tabs/overview). Overview shows examples. [Specs](https://m3.material.io/components/tabs/specs) connects anatomy to the PET renderer. [Guidelines](https://m3.material.io/components/tabs/guidelines) explains when to choose a variant and what to avoid. [Accessibility](https://m3.material.io/components/tabs/accessibility) gives checks for the game, including non-colour cues, input transitions and reading a still frame. These are review instructions. The examples capture particular states and cannot certify a device or an input path.

## Find and compare

From the repository root, `python3 build.py ui-atlas --list` lists the concepts, C functions and story ids. `--check` validates the catalogue. Both work without game data, SDL or Pillow.

```sh
python3 build.py ui-atlas
python3 build.py ui-atlas page-tabs message-box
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
2. Link it from the relevant concepts in `docs/design/`. For a new concept add one link to the group in its index. Use an existing file as the template. Use one-line JSON for the translated fields, symbols, roles and stories. Use the headings Usage, Structure, Avoid, Behaviour, Accessibility, Review and Related. Translate the additional sections in `ja_rules`. An optional `states` row pairs the translated input or state with its translated response. Link neighbours by relative filename. The symbols name definitions in the tree. Every exported look and input helper in the two shared headers needs a concept.
3. Put shared ink and dimensions in `src/gfx/pet_look.h`. Use the PET helpers for the new surface. Check `--check`, preview the affected stories and compare their callers. Look at 240×160 before reviewing the larger display. Check each language of the site when the public example changes.

## Add a reusable part

Start from [Page tabs](../design/parts/page-tabs.md). Add the new Markdown file in the same folder and list it in that folder’s index. Its parent guide topic owns the relevant helpers. Keep one link to that topic and a link to a neighbouring part under Related.

- Pick the group Atoms, Components or Screen patterns. Give an atom or component at least two examples to compare. A specialised screen pattern can start with one.
- Record Specs, Do, Don’t and Accessibility in the body. The `ja` array holds title, summary, Do, Don’t, Specs and Accessibility in that order. Name optional smaller parts in `contains`. The two directions of the relationship come from that one list.
- Name shared C tokens in `roles`. The foundational catalogues can select an entire group with `colors`, `spacing` or `motion`. Values come from the header. Check fixed dimensions specific to one screen against that screen’s implementation.
- Give each entry under `variants` one line with a public frame id and the JSON list `[x, y, width, height, [English, Japanese]]`. Use pixels of the complete source image, starting at its top left. Put the clearest examples first. Rectangles locate the part for inspection and can include breathing room. Take layout measurements from the renderer. The original image stays whole.
- Run `python3 build.py ui-atlas --check` and `python3 tests/test_site.py`. Check the highlights against the actual frames after a layout change. Automated checks catch bad bounds and missing references, but a valid rectangle can still point at the wrong row.

## Public examples and ODSF

The English and Japanese homepages link to `design/` in their own language. Each concept’s `site.story` chooses a whole frame. Give each distinct public story one pair of English and Japanese labels in `site.label`. List additional reviewed states by id with the same label pairs in `site.also`. Other entries that use a story get its thumbnail too. The default canvas is 240 × 160. Set `site.size` on a topic providing lower-display frames. The second display’s `site.pairs` references the existing 416 × 512 paired console screenshots by filename stem. They appear only on the site and are outside the story capture command. The `ja` field holds the translated heading, summary and structure. An optional `site.clip` names a reviewed clip already in the site’s media collection.

Run `python3 build.py ui-atlas --site-frames` or name the affected concept. Review the middle sample of each selected sequence in `.build/ui-frames/` and copy just the approved full frames to `docs/screenshots/` under the same filenames. Keep all private game data and the local comparison out of the site. The normal site build uses only those checked-in examples, the concepts and the PET header. It needs no game session.

Both builds project the design subtree as a standalone [Open Design System Format](https://github.com/saschb2b/Open-Design-System-Format/blob/main/SPEC.md) bundle. Its root declares OKF and ODSF 0.2. The palette concept carries the generated tokens and each illustrated concept links its HTML example. The local bundle sits beside the viewer. The site serves the English bundle at `design/index.md`. Its source and provenance stay in the repository’s knowledge base.
