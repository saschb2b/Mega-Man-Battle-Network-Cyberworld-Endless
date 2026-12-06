---
type: Feature
title: "The nightly: dev's game for players, each night"
description: "The nightly pre-release: dev's newest green commit built each night (nightly.yml, build.py nightly) for players who want to play ahead of the next release, its version ending in .nightly, its saves kept apart from a release's (its own data folder and saves' copy, its own Android app, PortMaster folder and browser storage), its files, the page at play-nightly/, and what it leaves for later (an updater channel)."
tags: [engine, platforms, updates, releases]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-06T23:20:00Z }
---

# The nightly: dev's game for players, each night

Players asked (December 2026) to play what is on `dev` without waiting
for the next release. The owner chose a nightly over handing out CI's
artifacts (a GitHub login to download, gone after 14 days) or a build
per push (`dev` takes dozens of merges a day, and a report would name a
build nobody could find again). Releases come every three to five days,
so a day's wait at most is little.

## What it is

One pre-release on GitHub, tagged `nightly`, replaced each night that
`dev` moved (`.github/workflows/nightly.yml`, at 02:17 UTC):

1. **The commit**: `dev`'s newest whose CI run on the push passed
   (`gh run list --workflow CI --branch dev --status success`). Where the
   `nightly` tag points at it already, nothing is built. A run started
   by hand with `force` builds all the same.
2. **The files**: `build.py nightly` with the commit checked out, its
   tags with it, and Android's APK in a job of its own
   (`CYBERWORLD_NIGHTLY=1 build.py android`, signed with the release's
   key, none without it).
3. **The release**: the tag moved to the commit, the files uploaded over
   the last night's under the same names, the page written anew from
   `NIGHTLY.md`. A pre-release, never GitHub's latest, so nothing that
   follows the latest release sees it: [the game's own
   updates](updates.md) (`releases/latest/download/update.json`), the
   AppImage's update information, AltStore's source, `tools/itch.py`.
4. **The page**: GitHub Pages gets main's site as CI publishes it, with
   the nightly's browser build at `play-nightly/` beside `play/`.

The schedule runs the default branch's copy of the workflow (main's),
which builds `dev`'s commit; until the workflow is on main, nothing runs
by itself. The github-pages environment deploys from main alone, so a
run started on another branch publishes the release and stops before
the page.

## Its version and its channel

`build.py nightly` sets `CYBERWORLD_NIGHTLY=1`, and `version()` then
gives `0.25.0+37.gabc1234.nightly`: the last release, the commits since,
the commit, and the channel. The title shows it as `v0.25.0+37 nightly`
(`src/scenes/title_version.c`), which a report names; the statistics,
the log and Discord's presence carry it whole.

The game reads the channel from its version: the Makefile writes
`channel_build.h` (`CW_NIGHTLY`, 1 where the version ends in `.nightly`),
Android's CMake the same, and `src/core/channel.h` gives the code
`CHANNEL_NIGHTLY` and `CHANNEL_SUFFIX` (`-nightly`, a release's empty).
The header is rewritten only where the channel changed, so a nightly's
build and a release's in one folder rebuild what includes it.

The updater does not look from a nightly: its version is no release's
(`update_version_release`), as with any development build.

## Its saves, apart

A nightly may write a run in a newer format than the release reads
(`RUN_MAGIC`, `LAYER_MAKE`), and a release that met one would not
continue it. So a nightly keeps its own:

| System | The nightly's |
| --- | --- |
| Linux, Windows | Its data folder `cyberworld-endless-nightly` beside the release's (`startup.c`'s `desktop_data_dir`); its ROMs also found in the release's folder's `rom/`, so a player who has the release picks none again |
| Linux AppImage | No menu entry and no Steam shortcut offered (`main.c`): they are the release's, which the nightly's would take over. Its update information names the `nightly` tag, so AppImageUpdate and Gear Lever follow the nightly |
| Windows | The zip alone, unpacked to `Cyberworld Endless Nightly/`: the installer would install over the release's copy, under the same registry key |
| PortMaster | `cyberworld-nightly/` and `Cyberworld Endless Nightly.sh` beside the release's port (`build.py`'s `nightly_port`), without `port.json` and `gameinfo.xml`, the release's listing, and without `update.py` |
| Android | An app of its own, `io.github.saschb2b.cyberworldendless.nightly`, named Cyberworld Nightly, its shortcut its own (`android/app/src/nightly/res/`, over main's for the release build type where `cwNightly`); its data, ROM folder and saves' copy its own |
| The browser | `play-nightly/`, its ROMs and saves in IndexedDB under `/cyberworld-endless-nightly` (`build.py`'s `nightly_web`), kept out of search engines |
| Every system | The saves' copy (`BACKUP_NAME`, [Portable saves](saves.md)) `cyberworld-endless-nightly.cwsave`, so it never writes over the release's copy in a shared folder |

A player brings the release's saves over through SAVES: exported from
the release, imported into the nightly (an older build's file imports
into a newer one). The other way an import refuses where the run's
format is newer, as between any two builds.

## Its files

| File | System |
| --- | --- |
| `cyberworld-endless-nightly-x86_64.AppImage` and its `.zsync` | Linux |
| `cyberworld-endless-nightly-windows-x64.zip` | Windows |
| `cyberworld-endless-nightly-portmaster.zip` | PortMaster handhelds |
| `cyberworld-endless-nightly.apk` | Android |
| `cyberworld-endless-nightly-web.zip` | The page at `play-nightly/`, as Pages serves it |
| `SHA256SUMS.txt` | Their digests |

The page lists them with the pull requests merged into `dev` since the
last release (`build.py`'s `nightly_notes`). macOS, iOS and the consoles
have no nightly: their builds come from the releases alone.

## What comes later

Phase 2, asked for and set aside to ship the nightly first: an Updates
channel in Options (Stable or Nightly), the nightly's own `update.json`
for the game's updater to follow, so a player on the nightly gets each
night's build through the update box. Until then a nightly is downloaded
from its release page (or followed by AppImageUpdate on Linux).
