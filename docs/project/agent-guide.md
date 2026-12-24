---
type: Process
title: "Agent instructions by task"
description: "Project rules, commands and verification steps selected by topic with `tools/guide.py`."
tags: [project, testing, agents]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T11:05:00Z }
sources:
  - { resource: "AGENTS.md at 50257fabc", title: "Owner's instructions and verification table" }
  - { resource: "tools/guide.py" }
---

# Agent instructions by task

Apply the sections for your change alongside the root `AGENTS.md`.
Run `tools/guide.py` to list keys, `tools/guide.py code engine town` to
read a selection. Check every applicable row. The [agent tools](../devtools/agents-tools.md)
run the checks and keep the evidence. The [merge policy](merging.md)
explains which files belong to the branch.

## project

Cyberworld Endless is a roguelike that runs Mega Man Battle Network 6:
Cybeast Gregar from the player's own ROM (USA, or the Japanese cartridge
laid out at the same addresses) on an embedded mGBA core and
directs it: generated layers in the game's map formats, the run's structure,
loot and saves. The player's Battle Network 5: Double Team DS and Battle
Network 4 are required beside it on every system
([Other games' ROMs](../multirom/overview.md)). New areas, rooms, figures,
effects, songs and scenes may use what any of the three holds. Look in all
three before deciding that something does not exist. The game is written in C11 with SDL2 and ships as a PortMaster port
for ROCKNIX, the primary target, as a Linux desktop build, as a Windows
build, as a macOS app, as a browser build on GitHub Pages and as a
homebrew build for the New 3DS (a CIA for the HOME Menu and a .3dsx), the
Switch (a .nro for the Homebrew Menu), the PlayStation Vita (a .vpk for
VitaShell), the PSP (an EBOOT on gpSP, its folder zipped), the PS4 (a fake .pkg) and the PS5 (a native app's folder,
zipped for Prospero Store) and an iPhone and iPad app through AltStore and SideStore. Reference
devices: Retroid Nova (1280x960) and Retroid Pocket Flip 2 (1920x1080).

Never commit or publish ROMs, save files, extracted assets, emulator save
states or disassembly files. `.gitignore` covers the usual names; check
`git status` before committing anything. Screenshots of the game running
are the one exception: `docs/screenshots/` and the short videos in
`docs/clips/`, made by `build.py screenshots`, `build.py clips` and
`tools/trailer.py` (the trailers, their music original), for the README and
the site.

## topics

`docs/` is the project's knowledge, kept as an Open Knowledge Format bundle
(OKF v0.2, the `.claude/skills/okf/SKILL.md`). Start at
`docs/index.md`: each folder's `index.md` lists its concepts
with one line each, so open only the ones the task needs. A concept opens
with frontmatter: its `type`, `title`, a one-sentence `description`, `tags`,
who wrote it and when (`generated`) and what it rests on (`sources`). The
old flat docs (`EMULATION.md`, `ROM_DATA.md` and the rest, still named in
commits, issues and old notes) are mapped section by section in
[docs/project/moved.md](../project/moved.md).

| Task | Where |
| --- | --- |
| Player experience, controls, install | [docs/GUIDE.md](../GUIDE.md); `README.md` is the project's one page of pictures, which links there |
| How the engine drives the game, and the memory it writes | `docs/engine/emulation/index.md` |
| What each file of the tree holds | `docs/code/index.md` |
| The dev tools: headless captures, playtests, reports, the differential | `docs/devtools/index.md` |
| Scenarios: a bug's play kept as a test of the live game, and how a fix adds one | [docs/devtools/scenarios.md](../devtools/scenarios.md) |
| How a run is paced: acts, battles, areas, guardians, growth | `docs/game/progression/index.md` |
| What carries over between runs: unlocks, the run's setup, threat | `docs/game/meta/index.md` |
| What a run hands out (chips, their rarity and codes, zenny, Mystery Data), measured by act, the plans its curves come in by, and the guard against drift | `docs/game/economy/index.md` |
| The core loop reviewed (October 2026): what works, what it lacks, what has grown, the players' statistics, the next evolution's phases and what it freezes; a new system or meta axis is checked against it first | [docs/game/core-loop.md](../game/core-loop.md) |
| Guardians and super bosses | `docs/game/bosses/index.md` |
| The NaviCust | [docs/game/navicust.md](../game/navicust.md) |
| The PET's entries in a run: Save, E-Mail (the lab's mails), KeyItem, the Jukebox | [docs/game/pet.md](../game/pet.md) |
| The chip Library, a page per entry (BN6, BN5, BN4): what each page lists and counts, its order and numbers, what the vaults and marks count | [docs/game/meta/library.md](../game/meta/library.md) |
| The rival, Chaud and ProtoMan: busting duels, the record, what his respect opens | [docs/game/rival.md](../game/rival.md) |
| Virus Den minigames, the design decisions for new hosts and how the first two games work | `docs/game/den-minigames/index.md` |
| The Battle Lab: test battles set up in Lan's HP from the foes a profile's battle data has opened, fought without risk or reward; the owner's calls | [docs/game/battle-lab.md](../game/battle-lab.md) |
| What is original, generated or adapted | [docs/game/fidelity.md](../game/fidelity.md) |
| BN5's Liberation Missions dissected, how they join the run, and the generator that makes them afresh (its prototype in `tools/liberation.py`, BN5's own nine measured by `tools/liberation_bn5.py`) | `docs/game/liberation/index.md` |
| The net's generated layers: the generator, identity, arrivals, props, set pieces | `docs/world/level-design/index.md` |
| The real world and the town | [docs/world/overworld.md](../world/overworld.md) |
| The town in a run: home after every act, its ports, its people's jobs, its shop, a town that remembers | `docs/world/home/index.md` |
| Where ROM data lives and how it was found | `docs/rom/index.md` |
| What the project has mapped of BN6 and BN5, written out for others: symbol files for debuggers, tables, how they stay in step; bn6f's functions located in Gregar and BN5, its names kept out of git | [docs/rom/symbols.md](../rom/symbols.md) |
| Other games' ROMs (Battle Network 5 first): what they can lend a run, and how | `docs/multirom/index.md` |
| What the original games have, do and lack: the sources to look in first, how a claim is verified, what players taught us | [docs/research/sources.md](../research/sources.md) |
| How reverse engineering is planned, proved and reported | `.claude/skills/reverse-engineering/SKILL.md`; [docs/re/README.md](../re/README.md), its [STATUS.md](../re/STATUS.md) and `docs/re/dashboard.html` |
| Every line a character says (MegaMan, Lan, Mr.Prog, the shops, bystanders, guardians, townsfolk): how BN6's script talks, measured, and the rules; the owner's standing directions | [docs/voice/rules.md](../voice/rules.md); the catalog of every line, the owner's review dashboard and a voice pass in [docs/voice/README.md](../voice/README.md) |
| The screens the engine draws in BN6's PET look (the Jukebox, Options, Trade Central, the second screen): BN's own screens' hierarchy, keys, cursor, letters and colours, measured, and what ours take from them | [docs/engine/ui.md](../engine/ui.md) |
| Moving saves between systems: the `.cwsave` file, import, Undo, the automatic copy | [docs/engine/saves.md](../engine/saves.md) |
| Online play (epic #120): the gate in Lan's HP, the Net Square, Trade Central, the Arena, the server and the wire | `docs/online/index.md`; the gate in [docs/world/home/square-gate.md](../world/home/square-gate.md); hosting in `server/README.md`; the wire in `shared/online/README.md`; the link cable and the Arena's engine in [docs/online/link.md](../online/link.md) and `docs/online/arena/index.md` |
| Shipped changes | `CHANGELOG.md`; the players' notes in `docs/releases/index.md` |
| How parallel PRs stay out of each other's way: the files `dev`'s workflow writes, what a branch does when it meets one, what conflicted and how often | [docs/project/merging.md](../project/merging.md) |
| The numbers each branch in flight may take (ids, slots, free-space spans, units, `Run`): a claim a branch, held apart by lint | [docs/project/claims.md](../project/claims.md) |
| The site's wiki (`web/wiki/`, an article a markdown file): its structure (MediaWiki's, as wiki.gg's roguelike wikis apply it), the sources' format, the manual of style, how to add an article | [docs/project/wiki.md](../project/wiki.md) |
| The itch.io page: its texts, settings, pictures and files, each release's devlog post, and the record (`docs/itch/state.json`) that `build.py lint` holds it to | [docs/project/itch.md](../project/itch.md) |
| The trailers on YouTube: the channel, each video's fields, the 4K masters, the upload through the owner's Chrome, the videos | [docs/project/youtube.md](../project/youtube.md); the `.claude/skills/youtube-publish/SKILL.md` |
| Players' reports and ideas on Discord made GitHub issues: the channels read through the owner's Chrome, pictures to `pr-media`, a ticket a fault and an idea, its link in the idea's thread | [docs/project/discord.md](../project/discord.md), From Discord to GitHub; the `.claude/skills/discord-sweep/SKILL.md` |
| Working through the owner's signed-in Chrome (Discord, itch.io, YouTube Studio, Buy Me a Coffee): a hidden window, what a scripted click saves and what needs a real one, file pickers | [docs/project/owners-chrome.md](../project/owners-chrome.md) |
| Several sessions or agents at once: when, their briefs and time boxes, the machine's caps, the sweep of stale PRs, cleaning up | the `.claude/skills/orchestrate/SKILL.md` |

## docs

Keeping it (the okf skill's implicit mode, whenever `docs/` changes):

- A fact goes in the concept that owns it. A new topic is a new concept in
  its folder: frontmatter with `type`, `title`, a one-sentence `description`,
  `tags` and `generated: { by: <agent>/<model>, at: <ISO time> }` (a person
  is `human:<id>`; never `human:` for what an agent wrote), its line in the
  folder's `index.md`, and at least one link to a related concept, the prose
  around it saying what the link means.
- A change to what a concept says is stamped on `dev`, not in the branch:
  the change's log entry (below) says who and when, and `dev`'s workflow
  writes that into the `generated` line of each concept the entry names
  and drops any `verified` there; `verified` records only a check that
  happened. A branch leaves the `generated` line of a concept that exists
  alone (every branch rewrote it, so two that changed one page conflicted
  in that line alone); a new concept is written with its own. A changed
  `description` changes its index line too.
- Each change logs itself as a file of its own, `docs/log.d/DATE-WORDS.txt`
  (today's date and a few words that name it): a line `by: <agent>/<model>`,
  a line `at: <ISO time>`, then its line as it is to stand in
  `docs/log.md`, each concept changed named by its path
  before what changed in parentheses: `* **Update**: project/merging.md
  (what changed), code/tools.md (its row).` `dev`'s workflow folds the
  file into the log under its date, newest first, stamps those concepts,
  and removes it; `python3 tools/log_fold.py --lint` says which concepts
  an entry will stamp. No branch edits `docs/log.md`: two
  branches' lines met at its top in 158 of 261 merges, and GitHub joins
  none of them (docs/project/merging.md, The log). This is the okf
  skill's "append a `log.md` entry", by another road; past entries are
  never edited.
- Code, tools and comments cite a concept by its path
  (`docs/engine/emulation/hooks.md`, a section after a comma); a concept
  links another relatively (`../engine/emulation/hooks.md`).
- `build.py lint` validates the bundle (`okf-validate.mjs --strict`: every
  concept typed, none orphaned, no broken link inside it) and that every
  `docs/` path the tree names exists.

## layout

What each file holds is in `docs/code/index.md`, a concept per
part of the tree; a new file gets its line there.

| Path | Its files, in the knowledge base |
| --- | --- |
| `server/`, `deploy/`, `shared/online/` | [docs/code/server.md](../code/server.md): the ROM-free server anyone can host, the official server's deployment and a self-hosted Square's, the versioned wire contract |
| `src/online/` | [docs/code/online.md](../code/online.md): online play's client |
| `src/core/` | [docs/code/core.md](../code/core.md): entry point, platform, Options, ROM access and `RomLayout`, run state and saves |
| `src/emu/` | [docs/code/emu.md](../code/emu.md): the mGBA core, hooks, the moved families, Navis, chips and Souls, free space, the `bn6*.h` headers |
| `src/director/` | [docs/code/director.md](../code/director.md): the run on the game |
| `src/net/`, `src/map/` | [docs/code/net-and-map.md](../code/net-and-map.md): layer generation, layers as game maps |
| `src/layer/` | [docs/code/layer.md](../code/layer.md): what stands on a layer |
| `src/world/` | [docs/code/world.md](../code/world.md): the real world |
| `src/gfx/`, `src/audio/`, `src/jukebox/` | [docs/code/gfx-and-audio.md](../code/gfx-and-audio.md): graphics, the engine's MP2K and DS sound driver, the Jukebox |
| `src/launcher/`, `src/library/`, `src/forms/`, `src/saves/`, `src/scenes/`, `src/second/` | [docs/code/screens.md](../code/screens.md): the ROMs screen, the Library, the forms screen, SAVES, the start and title, the second screen |
| `src/analytics/` | [docs/code/analytics.md](../code/analytics.md): the anonymous statistics |
| `src/update/` | [docs/code/update.md](../code/update.md): the game's own updates |
| `src/discord/` | [docs/code/discord.md](../code/discord.md): Discord's presence, what friends see of a run |
| `src/dev/` | [docs/code/dev.md](../code/dev.md): developer tools inside the game |
| `tests/` | [docs/code/tests.md](../code/tests.md): the ROM-free tests and lint's baselines |
| `tools/`, `.mcp.json`, `.claude/skills/`, `.agents/` | [docs/code/tools.md](../code/tools.md): research and test tools, the agents' MCP server, the scenarios' runner, the skills |
| `third_party/` | [docs/code/third-party.md](../code/third-party.md): others' code, kept as released (Monocypher) |
| `port/`, `linux/`, `windows/`, `android/`, `macos/`, `ios/`, `3ds/`, `switch/`, `vita/`, `psp/`, `ps4/`, `ps5/`, `docker/`, `.github/` | [docs/code/platforms.md](../code/platforms.md): the platforms, their packaging, the build images, CI |
| `web/`, `docs/screenshots/`, `docs/clips/` | [docs/code/site-and-media.md](../code/site-and-media.md): the site, screenshots and clips |
| `docs/` | `docs/index.md`: the knowledge base |

## rom

- A claim about the original games (what BN6 or BN5 has, does or lacks)
  is looked up in docs/research/sources.md's sources before it shapes a design,
  a doc or code, and written as verified (how) or assumed; a negative
  one names the search that came up empty. Hardcore players know the
  games better than we do: a player's claim is a lead to verify and
  credit there.
- Read data from the ROM through `RomLayout` offsets or the addresses in
  `src/emu/bn6.h`. Do not embed or generate files containing Capcom
  graphics, text, samples or sequences (sprites, tiles, palettes, fonts,
  text dumps, music); tables the engine derives are numbers only.
  Screenshots of whole frames of the game running, for the README and the
  site, are allowed; crops that isolate a sprite, a logo or a mugshot as an
  asset are not.
- Patch only the core's in-memory ROM copy, and put new data in the free
  space map in `docs/engine/emulation/memory.md`, its place a region of
  `src/emu/free_space.h` (RAM BN6 leaves alone too), which
  `tests/test_core.c` holds apart from every other; an installer writes
  within `claims_begin`/`claims_end` (`src/emu/claims.h`). Never write the
  player's ROM file. A new region is a line in `src/emu/free_space.plan`,
  written out by `python3 tools/free_space.py --write` (`--fit SIZE` says
  whether room is left); the header and memory.md's tables are never
  edited by hand.
- A new ROM offset needs a row in `docs/rom/` saying how it was
  located and how to verify it.
- An address of BN6 the engine newly names has to mean the same in the
  Japanese cartridge's layout: `tools/rom_jp_audit.py JAPANESE.gba USA.gba`
  says whether it does (docs/rom/japan.md, Checks). Without that file, the
  PR says it was not run.

Use `.claude/skills/reverse-engineering/SKILL.md` before investigating a
new ROM behavior, offset, hook, transplant, save format or emulated link.
Addresses stay in `docs/rom/` and claims in `docs/research/sources.md`;
`docs/re/` holds where the work stands (`ledger/`, a file an entry, written out by
`tools/re_status.py` as `STATUS.md` and the dashboard), not a second
address map. Every ROM fact a piece of work finds, research included, ends
in the project's map: a name in a `src/emu/bn6*.h` header, its
`docs/rom/` row, a ledger entry; notes in `.build/` alone are lost to it.
The files written from those (`docs/symbols/`, `docs/re/STATUS.md` and
its dashboard) are `dev`'s workflow's to write, not a branch's
(docs/project/merging.md).

## display

- Start in the [PET design system](../design/). Find the part, its
  neighbours and the measured rule before changing it. The [UI Atlas](../devtools/ui-atlas.md)
  lists the C helpers and stories with `python3 build.py ui-atlas --list`.
  Preview a story or helper by name and compare against a base with
  `--ref REF`. For a new state, update the concept and its story together.
  Run `python3 build.py ui-atlas --check` and inspect the affected frames.
  Refresh a changed public example with `--site-frames` after review.

- Where BN6 has a screen for something (the Custom screen, chip select,
  menus, chat boxes), drive BN6's own code to show it (a spare core
  outside a battle's determinism if need be); never redraw a copy. Our
  own drawing is for what BN6 has no screen for. The exceptions are the
  owner's calls: the PET's Library, a screen of ours over the entries where
  BN6's holds BN6's chips alone (docs/game/meta/library.md), and the PET's
  start menu, BN6's own menu laid out again in two columns from BN6's own
  pieces with BN6's menu run under it (docs/game/pet-menu.md).
- The game's 240x160 picture stays whole at a whole-number scale on every
  screen shape. The exceptions: the 3DS's top screen (400x240), where 1x
  is the only whole scale: there it fills the screen's height at 1.5x by
  default, and `screen = whole` in `settings.ini` gives 1x; and screens
  where a whole scale leaves the picture a quarter smaller or more than
  filling would (640x480: 2x against 2.67x, issue #36), which fill it with
  sharp scaling (whole-scaled, then smoothly to size) by default, and
  `screen = whole` or `fill` in `settings.ini` sets it either way; and a
  phone or tablet held upright, its touch controls under the picture,
  which fills the screen's width the same way (1080 wide: 4.5x against
  4x) as far as the controls keep their size, `screen = whole` keeping
  whole scales there too. Beyond these the player alone chooses: Options'
  Display's Fill (`screen = fill`) and Stretch (`screen = stretch`, the
  picture pulled to the screen's shape, never a default).
- **New marks and buttons compose BN's PET pieces** (`src/gfx/pet_look.h`:
  the orange cursor, the triangles, the page arrows) before any new art.
- **Show the input where it acts.** See
  [Keys in play](../engine/ui.md#keys-in-play). On every new or revised
  screen, keep ordinary navigation, confirm and back implicit. Never
  add a bottom strip of commands. Attach essential cues to the selected
  object, actor or target. Check that they follow focus and disappear
  as soon as the action is unavailable. Put movement arrows
  against the actor on the sides it can move to. Share the input check
  so a blocked direction disappears. A timed action uses the actual
  bound key at the target, with motion for the scoring window. Use
  `controls_prompt.h` for hotkeys and actions on menus. Never put a
  button prompt in a gameplay text box or leave a button name as a bare
  letter in a sentence. Check the full 240x160 frame at the limits,
  during motion and with another input device.

## code

- Draw calls must not change game state. Input is read once per frame in
  `platform_poll`.
- The C builds warning-free with the Makefile's `WARN` (`-Wall -Wextra`,
  `-Wshadow`, `-Wcast-qual`, `-Wwrite-strings`, `-Wformat=2` and more; issue
  #19) on every target, `-Werror` in CI. `build.py lint` holds the rest to
  its baselines in `tests/lint/`: no new finding of GCC's analyzer, no new
  function no build reaches, no function joins or grows past CCN 25 or 120
  lines, no ROM offset without its name in `docs/rom/`, no field of
  the game's structures as a bare offset outside `src/emu/bn6.h` (issue
  #34: `BN6_PLAYER_X`, not `BN6_PLAYER + 0x1C`), no new code smell and
  no header that is not whole on its own (Code structure, below), and no
  ROM, save, state or large file in git outside `docs/`, no conflict's
  markers left in a tracked file, and the itch.io
  page in step with `docs/itch/` (docs/project/itch.md, Keeping it in step). A
  baseline only shrinks: after fixing one, `build.py lint --update`.

- No handheld is dropped for being old or small (the owner's call,
  23 December 2026). The whole game stays on it, and its room and time come
  from fluff: effects, ornaments, copies kept to save a wait. What a PSP or
  a New 3DS leaves out is a gate in `src/core/lean.h`, asked for by its name
  and never by the machine's, and no other system changes for it
  (docs/engine/emulation/small-handhelds.md, What a new feature is held to).
- One thing per file, named for it. Past 1000 lines (a header 400) a file
  holds more than one thing, and is split by what each part does. A module
  of several files shares its state through a header of its own
  (`src/director/director_state.h` holds the director's `D`); each part's
  header declares what the other parts use, and what the rest of the game
  uses stays in the module's public header (`director.h`).
- What characters say lives apart from the logic that decides when it is
  said, in the feature's words file beside it: `*_words.c` (lines composed
  from the run's facts), `*_lines.c` (tables of lines), `*_text.c` (the
  PET's text). A voice pass (docs/voice/rules.md) reads every line there, and
  the logic reads without them.
- `build.py lint` lists the code's smells in `tests/lint/smells.txt`, none
  of which may join or grow: a file past its lines, a `.c` file including
  more than 20 of `src/`'s headers, a function taking more than 7
  parameters or indented past 5 levels, a block of 10 lines or more
  repeated, and lines of speech outside a words file. Every header has its
  guard and compiles on its own, and a `.c` file includes its own header
  first. A change that touches a listed smell takes it down where it can.
- The parts of `src/` stand in layers, lowest first in
  `tests/lint/layers.txt`: a unit (a folder, or the part of `core` or `emu`
  the file names) includes only the units its line names, and
  `build.py lint` fails a new include that goes up or sideways
  (`tools/layers.py`). The ones there were are in
  `tests/lint/layer_violations.txt`, which only shrinks. Its message names
  the way out: move what is needed down, pass it in, or have the upper
  part register a callback; `python3 tools/layers.py --why A B` shows what
  an include is used for (docs/code/layers.md, the map and Fixing a
  violation). A new folder gets its line there.

## seeds

- Keep a layer reproducible from `run.layer_seed`: a checkpoint rebuilds the
  layer before it loads `run.state`, so generation and object placement
  must not depend on the game's RAM.
- Run state is saved as a raw struct with a checksum. Changing `Run` breaks
  old saves: bump `RUN_MAGIC` in `save.c` (a `_Static_assert` on its size
  there fails the build until someone does, and sets the new size). Changing
  what a layer seed makes (layouts, object placement, loot and stock rolls):
  bump `LAYER_MAKE` by adding a file to `src/net/layer_make.d/`,
  `NNN-WORDS.txt` (the number it makes, a few words) with a clause on what
  changed, so a run saved by an older build continues its layer afresh;
  the build counts the files (`src/net/layer_make.h`). Where generation
  changed and no file was added, the unit tests fail and name the file to
  add; the hash they compare is `dev`'s workflow's to record
  (`tests/layer_make_hash.txt`, never a branch's). The hash covers 20
  seeds and has missed a change (issue #111 moved blocks on 8 of 300
  layers): where what a seed makes changed, add the file by judgement,
  the tests green or not. Emulator states (`boot-4.state`, `run.state`) are made on the device
  and never committed.

## design

A change that decides how the game plays (balance values, scaling, drop
rates, prices, rewards, progression, the NaviCust and other loadouts, menus
and screens, "is this fun") goes through the game-design skill first: name
the dialectic it serves, the loop layer it feeds and the patterns it uses,
before the numbers. This holds mid-implementation too.

For event pitches, [How an event grows](../game/event-playbook.md)
compares ways a player's choice can matter on a later dive. Its
examples are proposals awaiting the owner's decision.

For a Virus Den minigame, read [Designing a Virus Den minigame](../game/den-minigames/design.md)
and compare the idea with [the playable games](../game/den-minigames/games.md).
Start from the resident's own motion. Give it a distinct arena, a
decision to make and its own way to finish. Keep the lawn quiet and
the input at the action. A finished round earns care at any score.
Reserve rare finds and personal bests for mastery. Use music and
effects from the player's Mega Man ROMs for these games and evolution.
Keep both documents current as new residents gain games.

The whole game's course is checked with the course-check skill
(`.claude/skills/course-check/`) every few minor releases, or when the
owner asks to step back: the players' statistics first, a time-boxed
team, a devil's advocate, the owner's calls, the result in
[docs/game/core-loop.md](../game/core-loop.md). A new system or meta
axis is checked against that page first.

### The owner's standing calls

Calls the owner made once and does not want asked again; changing one goes
back to him. His design calls on each feature are in its concept (an
"owner's calls" or "decisions" section); these hold everywhere.

- **Variety, not power, at the meta** (docs/game/core-loop.md): nothing
  carried between runs makes the next one stronger. MegaMan's buster grows
  only through BN6's NaviCust within a run: no PowerUPs, busting styles
  or buster unlocks.
- **The players know BN6 by heart.** Never teach BN6's own verbs (warp
  pads, Pack and Folder, PET menus, chip codes, the Custom screen) in a
  line, hint or lesson; only what the run adds. A persona confused by a
  BN6 basic is "vanilla BN6", not a fix.
- **The fiction first:** who could know what, and where they are
  (docs/game/meta/what-megaman-knows.md). MegaMan senses where he has not
  been and names only what the run has shown him.
- **The statistics are the baseline, not the ceiling.** Few players using
  a feature nobody was pointed at measures its visibility. Never argue
  against pushing it with today's numbers; measure the lift against them.
- **Layouts stay, the drawing adapts.** Room shapes are never limited to
  what an area's art draws; the tiles are fixed instead, judged by eye
  against the original (docs/devtools/tile-test.md).
- MegaMan walks as BN6 walks him, always: no lining-up help, no sliding
  onto a walkway, no movement assist of any kind (one was removed by the
  owner's choice, docs/game/fidelity.md). Where walking drags (walkway mouths,
  lanes), the generated maps change instead, connected as Capcom's are
  (docs/world/level-design/generator.md, Navigation).

## public

- **Words in public.** The brand is Saschb2b, capital S, in what players
  read; handles and URLs stay lowercase. The handheld port is "PortMaster
  handhelds" (firmwares listed alphabetically when listed), never ROCKNIX
  alone. Release notes and the CHANGELOG open with the news, never "the
  Nth beta". Support is for the maker, never a price: no perk, early
  build or ask inside the game, and player-facing text names "the Net
  Square's server and the tools" (docs/project/discord.md, Support there).
- **Posts from his account sound like him:** casual and short, first
  person, "->" for a consequence, "1)" lists, no bold headings or tidy
  summaries, ending on a plain question or next step. Docs, PRs and notes
  keep the project's own style.
- **A fan-made engine studied for online play stays unnamed.** Its name,
  links and credits go into nothing committed or published (code, docs,
  issues, PRs, commits, the site); notes on it stay in `.build/research/`.

## trailers

A release whose news changes how the game looks or plays (a minor
version, 0.N.0, as a rule) gets a trailer of its own (the trailer skill,
`.claude/skills/trailer/`), which replaces the last one everywhere: the project's face changes with the game rather than
piling up. There are two kinds. A release with a name gets a cinematic one,
the default since 24 December 2026 (the skill's `cinematic.md`): one title,
the story and its people without a spoiler, the rest in a breath, few words
and one hit. A release that is a list of features gets one on the blueprint
(`blueprint.md`), the series of 0.22.0 to 0.29.0: its slots, frame, band and
narrator are fixed in `tools/trailers/house.py`, `pet.py` and
`house_music.py`, the rest is the release's. Either way nothing of the last
one is used again. A cut is `tools/trailers/vX_Y_Z.py` (its footage, from
scripted runs) with `vX_Y_Z_music.py` (an original piece in the manner of a
Battle Network song, written from its habits, never its notes) and
`CURRENT` in `tools/trailers/__init__.py`. It stands in `PREVIEWS` until the
owner has seen it.
`python3 tools/trailer.py` writes `docs/clips/trailer.*`, which the
project page's hero, every page's preview picture, the README, the
AltStore source and the 3DS banner's sound (the piece's `BANNER`) follow
by themselves; the hero's `aria-label` and VideoObject data on the home
page and its Japanese one, and the README's alt text, are rewritten for
it. The release's notes open with it (`../clips/trailer-play.png` linking
`../clips/trailer.mp4`, both kept by the tag). An older trailer stays at
its release's tag and still renders from its cut, into `.build/` only.

## pr

PRs target `dev`; commits carry only the author (no Co-Authored-By). A PR's description is short and
shows the change: a line or two on what changes, **See it** (pictures or
GIFs, before and after where something visible changed), a short
**Checked** list, and follow-ups if any; the mechanism stays in the
commits and docs. Its pictures (whole frames of the game or pages of the
site, never a sprite cropped out) go on the orphan branch `pr-media`
under `prs/<branch>/`, embedded by their raw URL at that branch's commit;
motion as a GIF, which GitHub plays inline. Upload them from a detached
worktree of their own (`git worktree add --detach .build/pm-wt
origin/pr-media`, removed after): a `git -C` on a `.build/` folder that
`git worktree list` does not show walks up to the session's own branch
and resets it. In anything sent to GitHub a position is "at (x, y)": an
at-sign followed by a word is a mention and notifies a stranger.

## claims

A session that starts others writes each one's claim before it starts
them: `docs/project/claims/BRANCH.json`, the numbers that branch may take
(chip ids, enemy ids, AI numbers, the dispatch's types, list numbers, song
slots, spans of the free space), the units of work it takes by name, and
whether it changes `Run`, which one branch at a time may. One small PR
for the batch, the file named in each brief; a session takes numbers only
from its claim, and its PR removes the file. `build.py lint` fails where
two claims meet (`tools/claims.py`; docs/project/claims.md).

## merge

The owner does not merge. Open a pull request targeting `dev`. Once
the local checks and **Checked** list are done, resolve conflicts and
review threads, then merge the ready PR pinned to the pushed commit.

```sh
gh pr merge N --merge --match-head-commit SHA --delete-branch
```

The owner made CI advisory on 15 December 2026. The `dev CI gate` ruleset
is disabled. Do not wait on Actions or dispatch builds to merge. Keep
drafts as drafts until their work is ready. Full checks and platform
builds must pass on the release commit before publication.

**A PR brings `dev` in only when it must.** Every time costs a commit and a
run of CI. In one month 261 of `dev`'s 600 merge commits
were one (docs/project/merging.md has the count and what conflicted).

It must, when:

- **GitHub calls it conflicting** (`gh pr view N --json mergeable`): git
  found a conflict in a file a person writes. Bring `dev` in, resolve
  it and check the resolution on the new commit.
- **It needs what merged since:** it calls, reads or tests something
  another PR changed, or takes a counted value another PR took too
  (`RUN_MAGIC`, an id, a slot, a free-space region, the economy's
  bands): bring `dev` in and set the value anew rather than merging it
  by hand. `LAYER_MAKE` is no such value any more: a bump is a file, and
  two branches' bumps both count.

It does not, when:

- **`dev` moved.** GitHub merges a PR that has no conflict however old
  its base, and "out of date" is no conflict. `dev`'s own CI on the
  merge is the check of the two together.
- **The file is one no branch writes or shares:** the generated files
  (`docs/re/STATUS.md` and its dashboard, `docs/symbols/`, the counts on
  `docs/rom/symbols.md`, `docs/voice/catalog.json`, `docs/log.md`, each
  concept's `generated` line, `tests/layer_make_hash.txt`) are written by
  `dev`'s workflow after each merge, and the registries
  (`docs/re/ledger/`, `tests/xdiff/mutations/`, `tests/xdiff/legit/`,
  `docs/log.d/`) take a file an entry. A conflict in one of them means
  the branch still carries an old copy:
  `python3 tools/generated.py restore` and
  `python3 tools/shards.py absorb` in the merge put that right, and
  `build.py lint` fails a branch that commits one.

After each merge `dev`'s workflow commits what the tools write
("Generated files, written from ...", by `github-actions[bot]`), so
`dev`'s tip is often that commit; it changes no file a branch changes.
Repair a failed generation so the release can verify the written files.
The nightly uses a successful unit test run on `dev`. A later merge can
supply that result.

A merged branch goes: deleted on GitHub and here, its worktree
(`.claude/worktrees/`, `.build/`) removed once it holds no changes. At
each release, sweep what is left: every branch and worktree already in
`dev`, kept only `main`, `dev` and `pr-media`.

## multi

Several PRs open at once, in one session's hands, are merged so that the
least waits and the least is done twice:

1. **Merge them all together first, locally**, on a scratch branch from
   `origin/dev` (in `.build/`), in the order below; resolve each
   conflict there once. That finds every conflict before anything lands.
   Where a resolution changed code, or one PR calls what another
   changed, run `CI=1 build.py test && CI=1 build.py lint` on the whole,
   once: one run here in place of a wait on CI per PR. Where the
   conflicts were in text alone (the CHANGELOG, a doc), run nothing:
   `dev`'s CI on the merges is the check.
2. **The order:** first the PRs no other open PR shares a hand-written
   file with, then the rest from the fewest shared files to the most;
   between two that tighten the run (prices, heals, sinks, battles), the
   one the statistics measure first.
3. **Merge each ready PR** as it stands where GitHub calls it mergeable
   and step 1 showed no clash with what went before. Otherwise bring
   `dev` in, reuse step 1's resolution and set counted values anew.
   Check any new resolution before merging the updated head.

## commands

```sh
python3 build.py            # host + aarch64 binaries (Docker)
python3 build.py test       # ROM-free unit tests
python3 build.py lint       # the code's checks against tests/lint (--update after fixing one)
python3 tools/voice_catalog.py   # docs/voice/catalog.json from the words files, to read a line's flags here; dev's workflow commits it, a branch does not
python3 tools/generated.py [write|check|restore]   # the files tools write (docs/re's status, docs/symbols, the voice catalog, docs/log.md): dev's workflow's, restore puts a branch's back (docs/project/merging.md)
python3 build.py shot --scene emu --run-depth 2 --frames 400 --shot "300:/src/.build/a.bmp"
CYBERWORLD_AUTOPILOT=1 python3 build.py shot --scene emu --frames 15000   # walk layers, fight
python3 build.py package    # build/port/cyberworld (PortMaster-New's layout) and the port's zip
python3 build.py run        # the Linux desktop build, played here in a window
python3 build.py windows    # build/release: the Windows installer and zip (MinGW-w64, NSIS)
python3 build.py android    # build/release/cyberworld-endless.apk (the NDK and Gradle in Docker; android/README.md)
python3 build.py macos      # build/release/cyberworld-endless-macos.dmg, on a Mac only (Apple's SDK)
python3 build.py ios        # build/release/cyberworld-endless.ipa, on a Mac with Xcode (--simulator: the Simulator's app)
python3 build.py flatpak    # build/release/cyberworld-endless.flatpak (flatpak-builder on this machine)
python3 build.py 3ds        # build/3ds: cyberworld-endless.cia and .3dsx (devkitARM in Docker; 3ds/README.md)
python3 build.py switch     # build/switch/cyberworld-endless.nro (devkitA64 in Docker; switch/README.md)
python3 build.py vita       # build/vita/cyberworld-endless.vpk (VitaSDK in Docker; vita/README.md)
python3 build.py psp        # build/psp/EBOOT.PBP (pspdev in Docker, gpSP its core; psp/README.md)
python3 build.py ps4        # build/ps4/cyberworld-endless.pkg (OpenOrbis in Docker; ps4/README.md)
python3 build.py ps5        # build/ps5/cyberworld-endless-ps5.zip, the app folder CWEN00001/ (the native-app template in Docker; ps5/README.md)
python3 tools/cw.py shot options/audio [--do CMDS] [--until COND] [--ref REF]   # one call: a look at a screen (the cyberworld MCP server's shot; docs/devtools/agents-tools.md)
python3 tools/cw.py play NAME --start ROUTE|OPTIONS --do CMDS   # one call: play.py's game, what changed and a picture (the MCP's play)
python3 tools/cw.py build [host|linux|test|lint]   # a build or check, its complaints alone (the MCP's build)
python3 build.py scenarios [NAMES] [--jobs N]   # tests/scenarios: the game played through scripted courses, its state in words checked on the way (docs/devtools/scenarios.md; the ROM)
python3 build.py scenarios --fuzz [SEED[/GAME]] [--games N] [--quits N]   # tools/scenarios_fuzz.py: runs quit at frames a seeded dice names and CONTINUEd, what came back held to what was kept (docs/devtools/scenarios.md, A quit at any frame; the ROM)
python3 tools/play.py start NAME [--fresh]   # a headless game for a playtest (build.py linux first)
python3 tools/play.py do NAME "press A; hold UP 30" [--every 10] [--keep DIR]   # input, then a picture and the state (--keep: each frame into DIR)
python3 tools/square_tour.py [SEED ...]   # the Net Square on a local server, three games: the plaza, each warp and part, the walks timed (build.py linux and server first)
python3 build.py serve      # the site and the browser build on http://localhost:8080
python3 build.py xdiff [SPEC] [--mutations]   # tools/xdiff.py: a moved virus family against its own game's battle, frame by frame (tests/xdiff; both ROMs)
python3 build.py xrecords [--all]   # tools/xrecords.py: BN5's territories' records as BN6's engine fights them, each fightable or why not (both ROMs)
python3 tools/xproxy.py [--mutations] [--souls]   # the Souls' proxy form (form 8) against HeatCross, every byte of every frame (the ROM; --souls the Souls over it, both ROMs)
python3 tools/old_checkpoint.py [--from REF] [--new REF]   # the last two releases' runs continued and played by this build, FAIL where the game stands still (docs/devtools/old-checkpoint.md; the ROMs, Docker)
python3 tools/heap3ds.py [--seeds 1-12]   # the New 3DS's heap modelled on the host build: long runs' peaks and refused allocations, BN6 alone, with BN5, with BN4 and with both (the ROMs)
python3 tools/mp2k_verify.py [SONG...]   # the engine's MP2K against BN6's own in romlab, frame by frame (the ROM)
python3 tools/ds_verify.py [13|fx0C0|songs|effects|rules|all]   # the engine's DS sound driver against Double Team DS's own in an emulated DS, tick by tick and sample by sample (the DS ROM, Docker)
python3 tools/bn5_songs.py [SONG...]   # where BN5 starts each of its songs: its code, map lists, battle records, scripts and text (BN5's ROM; docs/rom/)
python3 build.py economy [RUNS]  # what a run hands out by act, today's plan and the proposal's, against their bands (docs/game/economy/; the ROM)
python3 build.py tiles [SEEDS]  # the tile test: every area's layers drawn, wrong-floor tiles and seams per area
python3 build.py town [SEEDS]  # the town drawn per seed, and the game around it
python3 build.py world        # the real world's original maps, drawn and toured
python3 build.py screenshots [NAMES]   # docs/screenshots from scripted headless runs
python3 build.py clips [NAMES]         # docs/clips: the same runs as 30 fps videos
python3 tools/site_art.py              # web/assets/ui: the site's pixel-art frames and icons
python3 tools/app_icon.py              # linux/icons and src/core/app_icon.h: the application icon
python3 tools/steam_art.py             # linux/steam: Steam's library artwork (capsules, hero, logo); 3ds/banner.png
python3 tools/social_preview.py        # build/social-preview.png: the repository's social preview, uploaded by hand
python3 tools/trailer.py [VERSION] [--keep]   # docs/clips/trailer.*: the current trailer (tools/trailers/; an older VERSION into .build/ only)
python3 tools/trailer_youtube.py [VERSION ...]   # .build/youtube: each trailer's 4K master, thumbnail, title and description for YouTube (docs/project/youtube.md)
python3 tools/trailer_thumbnail.py [VERSION]   # .build/youtube: a cut's YouTube thumbnails (its THUMBNAILS, up to three) and their check sheet at the sizes YouTube shows (Chrome draws the SVG)
python3 tools/intro_chime.py FILE      # src/audio/intro_chime.c: the start's chime (Pixabay's "UI Success Chime", kept out of git) and its two tones
python3 tools/before_after.py v0.5.3 --new 0.6.0   # docs/screenshots/compare-*.png: one spot as the last release and this build draw it, for the notes
python3 build.py release    # build/release/: the PortMaster zip, the Linux AppImage, .deb and tar.gz, the site zip
python3 build.py nightly    # build/release/: the nightly's files from this commit, its saves apart (nightly.yml each night; docs/engine/nightly.md)
python3 tools/itch.py push   # the latest release's files to the itch.io page, a butler channel each (docs/project/itch.md; `prepare` lays them out without sending)
python3 tools/itch.py devlog  # the newest release's devlog post for itch's editor; `record --post TAG URL` once posted, `check` after (docs/project/itch.md)
python3 tools/itch_art.py    # docs/itch: the itch.io page's cover, banner and background tile; .build/itch: its screenshots at 4x
```

## ci

An agent builds, captures, plays and compares through the `cyberworld` MCP
server (`.mcp.json` for Claude Code, `.agents/plugins/cyberworld/` for Antigravity; docs/devtools/agents-tools.md) or `tools/cw.py`: a
call each, the host build made first where a source is newer, the build's
output kept to its complaints, the state in words with a `screen` line, and
the game's 240x160 picture inline at 2x, or none where the words answer.
The scenarios (`build.py scenarios`, docs/devtools/scenarios.md) are the
same games played through courses kept in `tests/scenarios/`, the state
checked on the way: the test of what only the running game shows.
`build.py shot` below stays the way for the release pictures' scripted runs
and for options the tools do not take.

The desktop and browser builds' differences are
[docs/code/builds.md](../code/builds.md); `shot`'s options
[docs/devtools/headless-shot.md](../devtools/headless-shot.md);
`tools/play.py`'s sessions and dev steps
[docs/devtools/play.md](../devtools/play.md); `tools/romlab`
[docs/devtools/romlab.md](../devtools/romlab.md).

CI runs without a ROM (docs/code/platforms.md, CI on a pull request).
Ready PRs get script lint, `build.py lint` and `build.py test` with
sanitizers. A push to `dev` runs the unit tests for the nightly. A push
to `main` runs full checks and all game builds before deploying Pages.
Server changes on `main` also test packaging and deployment. For a
rehearsal, `gh workflow run CI --ref BRANCH` checks all game platforms
with `-Werror`. Pushing a `vX.Y.Z` tag at the tip of `main` starts
Release automatically. It checks that commit and builds the game, server
and Flatpak before publishing the tested files.
Everything that needs the game (captures, autopilot, atlas, pacing)
stays local.

## push

What CI runs, a session does not run before it pushes: the builds with
`-Werror`, `build.py lint` and `build.py test`. Run here as a gate they
were done twice, queued behind every other session's on one machine, and
again after each time `dev` was brought in (the owner's call, 2026-11-24:
"husky's pre-commit hooks all over again").

- **Push as soon as the change does what it should** in the one look that
  shows it (the capture, the scenario, the test written for it). Open the
  PR then, a draft while local work is still in progress. Mark it
  ready once that work is complete. A ready PR starts advisory CI.
- **Here, only what CI cannot do.** Run what needs the ROM (scenarios,
  captures, `tiles`, `town`, `pacing`, `economy`, `xdiff`, `mp2k_verify`,
  an autopilot run) and look by eye.
- **As much of it as the change reaches.** While working, the scenarios of
  the part touched, by name. The whole set (`build.py scenarios`) once, on
  the commit that is to merge, and not again because `dev` was brought in,
  unless what came in changes the same code.
- **In the checks table, `build.py test` and `build.py lint` name what CI
  holds the change to**, so a red there can be read; they are no step to
  run here before a push.
- **Run here all the same** where it is the work itself: a unit test
  being written (its own run), a lint baseline to shrink
  (`build.py lint --update` writes `tests/lint/`), a red of CI's whose log
  does not explain it, and a merge of several PRs whose resolution changed
  code (multi, step 1). A host build made anyway for a capture costs
  nothing more with `CI=1` set, and shows CI's warnings early.

## checks

Apply the push policy above to every row. Each key prints that row alone.

| Key | Change | Checks |
| --- | --- | --- |
| `knowledge` | The knowledge base (`docs/`) | The okf skill's bookkeeping (a new concept's frontmatter, the folder's `index.md`, the change's entry in `docs/log.d/` with its `by` and `at`, a link; no `generated` line of a concept that exists, no line in `docs/log.md`); `build.py lint` (the bundle validated, every `docs/` path named exists) |
| `engine` | Engine code | `build.py test`, `build.py lint`, `build.py scenarios` (every scenario passes, once on the commit to merge; the autopilot's run of a layer and NEW GAME's way to the net are among them), a headless capture of the affected screen (`shot` with its route, `ref` against the base where it was there before) |
| `bug` | A bug fixed that only a sequence of play shows (a run's end and the next run, a quit and CONTINUE, a button through one screen into the next, an order between the engine and BN6) | Its play kept as a scenario, `tests/scenarios/NAME.py` (docs/devtools/scenarios.md, Writing one for a fix): seen to fail on the code before the fix at the step that names the bug, then to pass; what went wrong a line of the state where it was not one |
| `checkpoint` | Checkpoints, the quit's save, CONTINUE (`director_save.c`, `director_settle.c`, `director_hold.c`, `emu_keep_run`, what a state holds) | The Engine code row's, and `build.py scenarios --fuzz` on three seeds (no FAIL; a find is a seed, docs/devtools/scenarios.md, A quit at any frame) |
| `maps` | Layer generation or maps | `build.py test` (connectivity over 300 seeds), `build.py tiles` (no layer worse than `tests/atlas_baseline.txt`, the close-ups looked over), captures of every area (`--net-biome 0`-`7`) |
| `town` | The town | `build.py town` (its seeds drawn, misses marked, the game around it), an autopilot run from `--scene town` through the jack-in; where Lan's HP changes, MegaMan walked onto the pink pad from the corridor, its last frame in layer 1 (BN6's trigger stops short of the pad's art, session 74): `build.py shot --scene town --seed 2 --frames 1420 --input "$(python3 -c "print('40:,' + '4:A,6:,' * 46 + '30:,0:place -40 -8 7,10:,6:R,500:,' + '4:A,16:,' * 8 + '0:place 171 0 1,10:,25:UP+RIGHT,250:')")" --shot 1410:/src/.build/pad.bmp` (a fresh `--data-dir`), and again with `0:place 171 -5 1,10:,12:RIGHT,250:` for its last walk, MegaMan on the pad's left rim (session 75); where a pad's zone changes (`pad_art.c`), a layer's exit pad from its left rim too, docs/rom/net-maps.md's Warp pads |
| `objects` | Layer objects, scripts, shops | A capture of the talk or screen with scripted input (`shot` from `layer --talk shop:430`) |
| `lines` | Lines (a words file: `*_words.c`, `*_lines.c`, `*_text.c`) | docs/voice/rules.md's checks; `python3 tools/voice_catalog.py` (the flags of the lines touched read over, then `python3 tools/generated.py restore`: the catalog is `dev`'s workflow's to commit, docs/project/merging.md), `build.py lint`, `build.py test`; a capture of the talk (`--talk`); the dashboard republished with the new catalog, and the reviews and directions acted on marked applied (docs/voice/README.md, A voice pass) |
| `difficulty` | Difficulty, encounters, guardians, rewards | `build.py test`, `build.py pacing` (0 past their band, BN5's guardians among them), an autopilot run; where BN5's content changes, over `--net-biome x0`-`x5` and with `--guardian 24`-`29` too, fresh data folders, the run logs looked over |
| `economy` | Drops, prices, Mystery Data, dealers' stock, the economy's curves (`loot.c`'s rolls, `net_gen.c`'s data, `shop.c`, `economy.c`) | The game-design skill first; `build.py economy` (0 of the plan in play outside its bands; a number moved on purpose sets its band's centre in `economy.c`, the report's before and after in the commit), `build.py test` (`test_economy`, `LAYER_MAKE_HASH`), `build.py pacing` where a battle's reward changes |
| `audio` | Audio | `--render-song ID:SECONDS:PATH` (`x0/ID:...` BN5's song) and a listen on a device; where the engine's MP2K changes (`src/audio/mp2k*.c`, `gba_sound.c`), `python3 tools/mp2k_verify.py` (every song PASS against the game in romlab); where its DS sound driver changes (`src/audio/ds_*.c`, `rom_ds_songs.c`), `python3 tools/ds_verify.py all` (every song, effect and rule PASS) and the `xrom-ds-music` and `xrom-ds-effects` scenarios |
| `launcher` | The ROMs screen | `build.py test`, headless captures with `--scene launcher` from 240x160 to a phone's screen (`--size`, `--dpi`) with no ROM, one of the three missing and all three, and on Android and iOS the pickers in an emulator or the Simulator (the packaging rows) |
| `saves` | SAVES | `build.py test`; headless captures of home, compare and result (`--scene saves`) at 240x160, 640x480 and 1080x1920; an export from one data folder imported into a fresh one, CONTINUE on the same layer; UNDO IMPORT puts back the files byte for byte |
| `statistics` | The anonymous statistics | `build.py test` (the answer, the payloads, the queue's cap, the tries); headless captures of the question (`--dev statistics=ask` and a fresh `--data-dir`) and of Options' Statistics line (`--dev statistics=on`, SELECT on the title); runs against a local stand-in for Umami (`--dev statistics=on,statsurl=http://127.0.0.1:PORT/api/send`; Wine's in a container on the host's network), never Umami itself, but for `--dev statscheck`, one `game-dev-check` event to check a system's way there (docs/devtools/statistics.md) |
| `browser` | Browser page or platform code | `build.py serve` and a run in a browser: ROM choice (all three, and a wrong file refused), a new game, a battle in a BN5 area, CONTINUE after a reload |
| `site` | The site | `build.py test` (`tests/test_site.py`); `build.py serve` at desktop and phone widths (agent-browser), the English pages and their Japanese ones; `build.py screenshots` and `build.py clips` again when what they show changed |
| `wiki` | The wiki (`web/wiki/`, `web/ja/wiki/`, `tools/site_wiki.py`) | docs/project/wiki.md's manual of style; `python3 tools/site_wiki.py --check` (the sources whole: each article with its Japanese one in step, no red link outside `planned.txt`, every section linked there), `build.py test` (`tests/test_wiki.py`); where the frame or its look changes, the pages by eye at desktop and phone widths (agent-browser), the English ones and their Japanese ones: an article with infobox, contents, table and navbox, and the Main Page |
| `windows` | Windows packaging | `build.py windows`; the .exe under Wine (a Debian image with `wine`, `wine32:i386` and `xvfb`): a headless `--scene emu` capture with the ROM, a start in a window, the installer's silent install (`/S`), a start and `uninstall.exe /S` |
| `android` | Android packaging | `build.py android`; the APK in an emulator (KVM, the emulator and an image in `.build/android-sdk`; ROM copies pushed with `adb push`): a fresh install opens the ROMs screen, whose BN6 slot asks for the ROM folder; a folder with all three takes them (logcat `-s Cyberworld SDL/APP`: "BN5 found"), one with only a wrong `.gba` refuses it with its reason, one put in the folder after the first start comes in at the next, and ROMs right in Download go through **FILES INSTEAD** (all picked at once) and the icon's **ROMs** shortcut; the saves' copy (`cyberworld-endless.cwsave`) in the folder after the game saved, an uninstall, and a reinstall whose folder chosen again opens SAVES' comparison of that copy, BRING BACK and CONTINUE on the same layer (the files' hashes as before); a new game by touch, the D-pad walking, a turn to landscape, Back twice and the game opened again |
| `macos` | macOS packaging | CI's macOS job (`lipo`, `otool -L`, `codesign --verify`, a ROM-less headless start on the ROMs screen); on a Mac, `build.py macos` and a run with the ROM: the ROMs screen's open panel, a new game, CONTINUE |
| `ios` | iOS packaging | CI's ios job (arm64, iOS 14, only iOS's frameworks, `codesign --verify`, the Simulator's app reaching its ROMs screen: look at the artifact's screenshot); on a Mac, the Simulator with the ROMs: BN6's slot on a folder with all three (each taken, the title's "BN5 found"), on one with only a wrong `.gba` (refused with its reason), one put in the folder after the first start (taken at the next), FILES INSTEAD with all three, the folder's saves' copy opening SAVES' comparison after the app was deleted and installed again, a new game, a turn to landscape, CONTINUE after the app was sent to the background; on an iPhone, AltStore's install from the release's source |
| `3ds` | 3DS build | `build.py 3ds`; `python3 tools/heap3ds.py` where a change allocates more (the 3DS's heap modelled here); on a New 3DS (3ds/README.md): the CIA installed with FBI (its QR code, or from the SD card) and started from the HOME Menu, the .3dsx over ftpd and a start from the Homebrew Launcher, NEW GAME to the first layer and its map on the bottom screen, `log.txt`'s frame lines (`frame_log = on`, the heap's high-water mark among them); with BN5's ROM beside BN6's, 3ds/README.md's BN5 checks (`log.txt`'s BN5 and heap lines, a layer of BN5's areas over 3dslink's `--net-biome x0`-`x5`); the other targets still build, as the 3DS's changes are mostly shared code |
| `switch` | Switch build | `build.py switch`; on a Switch with Atmosphère (switch/README.md, Testing on a Switch): the `.nro` over nxlink or ftpd and a start from the Homebrew Menu, `log.txt`'s `switch:` line, NEW GAME to the first layer, A on the button marked A, docked and handheld, HOME's close and CONTINUE, the gate to the Net Square and a NetBattle (`--dev rollbench`); the other targets still build, the 3DS's above all, whose libcurl stream the Switch shares |
| `vita` | PS Vita build | `build.py vita`; on a Vita with HENkaku or h-encore (vita/README.md, Testing on a Vita): the VPK over VitaShell's FTP and installed, `log.txt`'s `vita:` and `emu:` lines, NEW GAME to the first layer at full speed (`frame_log = on`), Cross as A, the touch controls, a close from the LiveArea and CONTINUE, the gate to the Net Square and a NetBattle's frame times; the other targets still build, the consoles' above all, whose start (`start_console.h`) and curl stream the Vita shares |
| `psp` | PSP build | `build.py psp`, then `tools/psp_play.py`, which plays it in PPSSPP with a PSP's 51 MB and judges its frames, heap and textures: the sessions a change touches while working, all of them once before the merge, each sheet looked at (docs/devtools/psp-play.md, docs/engine/emulation/small-handhelds.md); where the core's side changes (`src/emu/emu_gpsp.c`, `hook_gpsp.c`, `docker/gpsp-cyberworld.patch`), the host built on gpSP too (`CYBERWORLD_CORE=gpsp build.py host`), its autopilot run and the scenarios on it (docs/devtools/psp-play.md, Its core on a computer); on a PSP-2000 or later with custom firmware, `log.txt`'s frames at 333 MHz; the other targets still build, as the PSP's changes are mostly shared code |
| `ps4` | PS4 build | `build.py ps4` (its PKG validated by `PkgTool.Core pkg_validate`); on a PS4 with GoldHEN, and a PS5 with etaHEN (ps4/README.md, Testing on a PS4): the PKG installed, `log.txt`'s `ps4:` and `emu:` lines over FTP, NEW GAME to the first layer at full speed, Cross as A, a close and CONTINUE, the gate to the Net Square and a NetBattle; the other targets still build, as the PS4's changes are mostly shared code |
| `ps5` | PS5 build | `build.py ps5` (its zip's folder, `param.json` and signed `eboot.bin` checked as CI does; `sce_sys/param.json`'s contentVersion raised with each release, `build.py lint` holding it to the CHANGELOG's version); on a jailbroken PS5 with ShadowMountPlus (ps5/README.md, Testing on a PS5): the folder in `/data/homebrew/`, `log.txt`'s `ps5:` and `emu:` lines, NEW GAME to the first layer, Cross as A, the gate to the Net Square and a NetBattle, the statistics' question, an update over the folder keeping the saves; the title ID stays `CWEN00001` |
| `portmaster` | PortMaster port | `build.py package`; `build/port/cyberworld` copied into a PortMaster-New checkout's `ports/` passes its `tools/build_release.py --do-check` and `tools/build_gameinfo.py`; the binary asks for glibc 2.30 at most (CI checks); a device run; a new PortMaster-New pull request needs the testing its template lists (ArkOS, AmberELEC, ROCKNIX, muOS, Knulli; 640x480 and larger) |
| `linux` | Linux packaging | `build.py linux`; the AppImage and the `.deb` in a clean distribution container (first start without a ROM, the menu entry, a start with one); `--add-to-steam` with `HOME` at a made-up Steam folder |
| `release` | Release | A new trailer where the release earns one (Trailers), made before the tag; `sce_sys/param.json`'s contentVersion set to the new version's (ps5/README.md, lint fails until it is); `python3 tools/old_checkpoint.py` (the last two releases' runs continued by this build go on: a battle won, the next layer reached; docs/devtools/old-checkpoint.md); `build.py release`, the Linux AppImage, `.deb` and archive each started fresh; push the annotated `vX.Y.Z` tag at the tip of `main` to start Release automatically; after the release is published, the PS5 zip's update to Prospero Store's catalog (ps5/README.md, Submitting to Prospero Store), the itch.io page in step (docs/project/itch.md, Each release): its files (`python3 tools/itch.py push`), its devlog post (`tools/itch.py devlog`, posted on itch, `tools/itch.py record --post`), and `tools/itch.py check` in step; `build.py lint` fails the next release's work while a release lacks its post; runs on real devices are the owner's, after the release, and no blocker |

## batch

Measured over 50 sessions (2026-11): 184 commands that ran over a minute
took 10 of the 15 hours spent in tools, most of them a `sleep` loop
watching a build's log.

- A command that may run over half a minute (`build.py` and its
  `scenarios`, `tiles`, `xdiff`, a `tools/cw.py` shot or play, anything in
  Docker) runs
  in the harness's background mode, its output in a file under `.build/`.
  The harness reports when it exits: no `sleep` or `until grep` loop
  watching the log.
- While it runs, do what does not depend on it (the next edit, the test,
  the docs). With nothing left, end the turn; the exit starts the next.
- Checks that always follow each other go in one command
  (`build.py scenarios NAMES && build.py tiles`), not a call each, and
  never side by side in one worktree. `build.py test` and `build.py lint`
  are CI's (Push first, above), not a command to wait on here.
- Looks that do not depend on each other (`grep`, `sed -n`, `git log`,
  file reads) go out together in one message.
- Several edits to one file are one script or one message of edits, not a
  call per line.

## shared

Sessions share this machine, its Docker engine and its cores; act only on
what is your own.

- The `cyberworld` MCP tools run from the main checkout and build `dev`'s
  tree there. In a worktree, run that worktree's `python3 tools/cw.py`.
- `build.py shot` (so `tools/xproxy.py` too) rebuilds the host from the
  sources first, and `tools/xdiff.py` at its start: no C edits while a
  batch runs. A batch that must run one build runs a copy of
  `build/host/cyberworld`; a base build is a `git worktree add --detach
  .build/base REF` with `tools/cw.py build host` in it.
- `tools/play.py` alone starts `build/linux/cyberworld`, however old; set
  `CYBERWORLD_PLAY_BIN=$PWD/build/host/cyberworld` to play the tree.
- Name an ad-hoc container (`--name` with a prefix of yours) and stop it
  by name, never `docker ps -q | xargs docker kill`. Read `ps -o args -p
  PID` before killing a qemu (Docker Desktop's VM is one). Never `pkill
  -f` or `pgrep -f` a pattern the same command holds: it matches its own
  shell. Files a container needs are staged under `.build/`.
- Alone, use every core (`build.py xdiff` runs CPUs minus two). With
  several sessions working: at most four heavy at once, `xdiff` at `-j 2`,
  one heavy run per worktree, each under `flock /tmp/cw-heavy.lock nice
  -n 10`. 24 sessions at once ran 46 GB of memory out and the machine
  rebooted (2026-11-15).
- In a worktree, `tests/test_backup.c`'s unversioned check fails alone
  (no tags in the container; CI passes it), and the recipe generators need
  the main checkout's `.build/symbols/match` copied in.
- Tile and floor work writes gigabytes of pictures into a worktree's
  `.build/` (194 GB once): clear it once the PR merges.
- A check's verdict is its exit status or its own verdict line
  (`echo $?`, lint's "lint ok", `gh run watch`'s exit), never the tail of
  its output or a grep of its findings.

## device

Use an existing SSH control socket; do not store device credentials here.
Confirm the device is idle (`curl -s localhost:1234/runningGame`) before
launching. `tools/device_run.py HOST --control-path SOCK --shots 10,30 --
--scene emu` does all of the following. Test builds run from a temporary launcher beside the real one
(`ports/zz-cwtest.sh`, reloaded with `GET localhost:1234/reloadgames` and
started with `POST localhost:1234/launch`) that passes `--data-dir` to a
throwaway directory; remove it and reload the games afterwards. Drive the
game with `tools/uinput_keys.py` and capture with `grim`. Update the
installed port in `/storage/roms/ports/cyberworld/` only when asked, never
overwrite a player's `savedata/`, and compare save hashes before and after.

When handing off, state what changed and what ran. Runs on real devices
are the owner's, after a release: not a blocker, and not listed as open.
