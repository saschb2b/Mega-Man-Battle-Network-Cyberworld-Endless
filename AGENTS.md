# Cyberworld Endless

C11 and SDL2 direct the player's BN6 Gregar ROM on mGBA. BN5 (Double Team DS)
and BN4 are required beside it, each USA or Japan. Take maps, art, music and
code from all three, not from BN6 alone. PortMaster handhelds are the primary
target. Work autonomously through merge. Ask before gameplay decisions (rules,
balance, caps), reversing an owner call, risky changes or public actions
outside the PR workflow.

## Start here

The [task instructions and check table](docs/project/agent-guide.md) are
part of these rules. Read just the applicable sections before work.
`tools/guide.py` lists keys. Combine them, e.g. `tools/guide.py code engine
maps seeds`. On Windows prefix Python scripts with `python3`.

Start from [the knowledge base](docs/index.md) or search its indexes with
`tools/guide.py find WORD ...`. Open the relevant concept and its owner's
calls. Search by heading or symbol before reading long files. Keep scratch
work under `.build/`. Batch independent reads and edits. Report new evidence
and decisions briefly. Avoid repeating plans, logs, code or unchanged results.

## Build and verify

- Reuse the smallest check that reproduces the problem. Keep sequence bugs
  as scenarios, failing before and passing after (`tools/guide.py bug`).
  Use the affected names while iterating. For engine changes run the full
  scenarios once on the merge candidate, repeating only for relevant changes.
- In worktrees use the local tools. The MCP server may run the main checkout.
  `tools/verify.py scenarios NAME + shot ROUTE` runs checks in order.
  `tools/verify.py -` repeats the batch on current sources. Omit NAME for
  all scenarios. Logs and arguments stay in `.build/verify/`.
- For state alone use `tools/verify.py probe layer --expect 'layer=1' --state hp,layer`.
  For visuals inspect the actual full frames, use `shot ROUTE --ref REF`
  for comparisons and `--every N` for motion. With `python3 tools/cw.py play
  NAME --start ROUTE --do 'press A; wait 60'`, omit start to continue,
  use `--do stop` to finish. See [agent tools](docs/devtools/agents-tools.md).
- Background long commands, log locally, work while they run, no polling.
  Trust exit status or the check's verdict. Report skips and gaps. With
  concurrent sessions read `shared`, use `flock /tmp/cw-heavy.lock nice -n 10`
  for heavy work, one per worktree. Only touch your own jobs and files.
- **Push first.** Leave `build.py test`, `lint` and platform builds to CI
  except when they are the work itself (see `push`). Do local ROM, visual
  and change-specific checks. Real device runs are the owner's after release.

## Rules by task

- Never write the player's ROM or overwrite saves. Never commit or publish
  ROMs, saves, states, disassemblies or extracted assets. No embedded or
  generated Capcom content. Only whole gameplay frames and approved clips
  for docs, site and PRs. Keep the online reference engine unnamed everywhere.
- C changes read `code engine`. Build warning-free. Lint baselines only
  shrink. Read input once in `platform_poll`. Drawing cannot change state.
  No movement assist. Never drop a handheld for being old or small: cut
  fluff there, behind `src/core/lean.h`'s gates, and nowhere else
  (docs/engine/emulation/small-handhelds.md). Adapt tiles to layouts. Read `seeds` for saves or
  generation. Keep generation independent of RAM. Bump `RUN_MAGIC` for
  `Run` changes and add a `LAYER_MAKE` file for changed seed results.
- Read `rom` before ROM work. Use the reverse-engineering skill before new
  investigations. Check original-game claims against docs/research/sources.md.
  Patch only in memory. Document offsets, use named addresses and claims.
- Gameplay, menus and balance require `design` and the game-design skill
  first. Check new systems against docs/game/core-loop.md. Meta unlocks
  give variety only. Never teach BN6 basics. Read `display` and start UI and
  controls work in the [PET design system](docs/design/index.md).
  Use `python3 build.py ui-atlas --list` to find related examples.
  Drive BN6's own screens with the documented exceptions.
  Check 240x160 by eye, explain visual choices. Read `lines` for dialogue,
  `public` for public writing and `trailers release` for releases.
- Read `docs` for OKF edits. Add new files to the relevant docs/code/
  concept. Record changes in docs/log.d/ only. Leave existing stamps,
  docs/log.md, generated files and the layer hash to dev's workflow.
- Use project skills in `.claude/skills/` for their tasks, including
  playtest-loop for persona sessions. Read `claims shared` before launching
  parallel sessions, `device` before device tests and the matching check
  rows for every affected area or platform.

## Pull requests and merging

Check `git status` before committing. Author only. Push once demonstrated,
open a PR to `dev` (draft while unfinished). Read `pr` for evidence and
media, `merge` for conflicts and cleanup, `multi` for several PRs. Bring in
dev only for a conflict or dependency. Resolve review threads, finish local
checks, then merge the ready PR at its pushed SHA and delete the branch.
CI is advisory. Do not wait on Actions or dispatch builds for merge. Full
checks and platform builds must pass before publication. Hand off the change
and what ran.
