---
name: release
description: Cut a Cyberworld Endless release - the CHANGELOG and players' notes with every entry pictured, the trailer for a minor version, the version and PS5 contentVersion, dev brought to main and tagged, the release checked, then itch.io and the PS5 catalog in step. Use when asked to publish, release or ship a version, or to prepare one (notes, media, the candidate's checks).
---

# A release

A release is the owner's call to publish (ask for the go-ahead unless he
gave it), but everything before the tag is prepared without waiting on him.
AGENTS.md's Release row lists the checks; this is the order that works.
Releases since 0.5.0 are betas, published as GitHub's latest (the label
comes from `.github/workflows/release.yml` and `src/scenes/scene_title.c`).
[lessons.md](lessons.md) holds what bit past releases on the way: read it
before the tag.

## 1. What ships

- `git log --merges --first-parent vPREV..origin/dev`: every PR since the
  last tag. The CHANGELOG's `## Unreleased` has an entry for every
  player-facing change, in its voice: short, for players who know Battle
  Network, never explaining BN6's own mechanics. Developer-only work
  (the differential, symbols, research) stays out.
- The CHANGELOG keeps its invitation to the Discord server at the very
  top, above every version, and each release's notes carry it right under
  their opening paragraph (the owner, 24 November 2026: "we need adoption
  and engagement"). The invite is docs/project/discord.md's.
- Each release's notes close, after their thanks, with one line of support
  (the owner, 29 November 2026: "more conversion"; the site's coffee link
  had 9 clicks in 90 days against 861 downloads, and players who come
  back for a release are the ones who give): "Cyberworld Endless is free
  and stays free. If you enjoy it, [a coffee](https://buymeacoffee.com/saschb2b)
  helps pay for the Net Square's server." Support for the maker, never a
  price: no early builds, no content and no perks in the game for it.
- Stale pages are a release bug: GUIDE, the site, the README and
  `docs/itch/` say what the build does (a "not in runs yet" left behind
  once a feature shipped is caught here).

## 2. The notes and their pictures

`docs/releases/vX.Y.Z.md`, written as
[docs/releases/overview.md](../../../docs/releases/overview.md), "How a
release's notes are written", says. Above all: open with the trailer, then
the title and one paragraph of the news. **Never "the Nth beta"** (the
owner, 8 November 2026). Every CHANGELOG entry gets a `###` with its own
picture or GIF.

- Pictures come from scripted headless runs added to `build.py`'s
  SCREENSHOTS/CLIPS (a fresh `--data-dir` each; `--input "0:place X Y FACE"`
  stands MegaMan at a set piece; dev routes in docs/devtools/). Two media
  agents in their own worktrees, a 60-minute box each, have done this well.
- Before/after against the last release where something visible changed:
  `python3 tools/before_after.py vPREV --new X.Y.Z` (host build first).
- Look at every picture: capturing has found real bugs before the tag
  (wrong tiles, a stale line, blank cards). Fix those first.
- Clips the notes show go in `README_GIFS` (GitHub plays no video from the
  repo; about 1 MB each at 15 fps).

## 3. The trailer (a minor release)

The trailer skill (`.claude/skills/trailer/`): a new look and an original
piece, its gates reviewed by the owner (the cut, the music). It replaces
the last trailer everywhere; the notes open with it.

## 4. The version

- CHANGELOG `## Unreleased` becomes `## X.Y.Z (date)`; commit "Release X.Y.Z".
- `ps5/sce_sys/param.json`'s contentVersion set to the version (lint holds
  it to the CHANGELOG's).
- `python3 tools/layers.py --record vX.Y.Z` adds the release's row to
  docs/code/layers.md's numbers (hand-written lines, pairs of units that
  include each other, the baseline's size), with its `docs/log.d/` entry.
- `TAG=vX.Y.Z CI=1 python3 build.py`, then `TAG=vX.Y.Z python3 build.py
  screenshots title marks` (screenshots run `build/host/cyberworld` without
  rebuilding it; build first or the title shows the old version). Where
  layers or timing changed, re-shoot all and look at every changed file;
  after `clips`, keep only clips whose `.mp4`/`.png` changed.
- `python3 tools/old_checkpoint.py`: the last two releases' runs continued
  by this build must go on (issue #482: 0.20.0's checkpoint stood still in
  0.21.0 at the first hit; docs/devtools/old-checkpoint.md). A FAIL is
  fixed before the tag; its lists say what the old state still held.

## 5. Main, the tag and manual publication

- Use the exact `dev` commit with its generated files in step. The nightly's
  unit tests alone do not qualify a release. For an optional rehearsal,
  `gh workflow run CI --ref dev` checks the game platforms without publishing.
- Fast-forward `main` to that SHA. If the generated commit carries
  `[skip ci]`, use an empty follow-up commit so the Pages push runs.
  Confirm the tree on `main` matches the candidate. Tag that exact commit
  with the annotated `vX.Y.Z` tag and push the tag.
- With the owner's release go-ahead, run
  `gh workflow run release.yml --ref main -f tag=vX.Y.Z`. Only this manual
  run publishes. It checks that the tag and `main` both match the run's
  SHA before building and again before publication. It runs the checks,
  game builds, server builds, deployment tests and Flatpak build itself.
- Inspect any failure. Re-run failed jobs for a transient failure. For
  a fix, promote the corrected commit and move only an unpublished tag
  as in [lessons.md](lessons.md). Dispatch Release again from `main`.

## 6. After publication

- Check the release: its title, latest, its assets (the IPA,
  `altstore-source.json` and, from 0.22.0, `update.json` among them: the
  game's look for a new version reads the latest release's, so it names
  this one, docs/engine/updates.md), the site's /download/ links, the
  Linux files in a clean `debian:bookworm` container.
- itch.io (docs/project/itch.md, Each release): `python3 tools/itch.py push`,
  the description where `docs/itch/` changed, the devlog post
  (`tools/itch.py devlog`, posted on itch, then `tools/itch.py record --post
  TAG URL`), and `tools/itch.py check`.
- Discord: the release posts itself in `#announcements` (`discord-release.yml`,
  docs/project/discord.md, Releases there); press **Publish** on it so the
  servers that follow the channel get it. A missing post: `gh workflow run
  discord-release.yml -f tag=vX.Y.Z`. Then the threads the release
  resolved: one line each with the version and link, drafted for the
  owner's OK, a forum post closed after it (the discord-sweep skill,
  section 8).
- A new trailer on YouTube: the youtube-publish skill
  (`.claude/skills/youtube-publish/`; docs/project/youtube.md); once its
  row is on dev, its link to Discord beside the release's post: `gh
  workflow run discord-release.yml -f tag=vX.Y.Z -f video_only=true`, and
  **Publish** on it.
- The PS5 catalog: a PR from the owner's fork updating CWEN00001's record
  (version, artifact_url, sha256, icon_url; ps5/README.md, Submitting to
  Prospero Store).
- Issues fixed on dev get "In vX.Y.Z." once on main.
- Sweep merged branches and worktrees: keep `main`, `dev` and `pr-media`.
- Runs on real devices are the owner's, after the release, and no blocker.
