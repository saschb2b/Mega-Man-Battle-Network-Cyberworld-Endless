---
name: orchestrate
description: Run several sessions or subagents at once on Cyberworld Endless without waste - when to fan out and how far, what every brief carries (claims, time box, the machine's caps, one CI watcher), starting sessions from the right branch, keeping their PRs moving with a sweep of stale ones, checking what each reports, and cleaning up. Use whenever more than one session or agent is to work at a time - a bug hunt, a batch of features, playtesters, a release's media and trailer agents, a wiki or docs fan-out - or when asked to spawn, split off, parallelize, or check on and merge other sessions' PRs.
---

# Orchestrating sessions and agents

The owner pays for every token and waits on the slowest agent. You are the
organizer: the work is split so the pieces never touch, each runs inside a
time box, and their PRs merge as they go green. AGENTS.md's Claims and
Merging sections are the rules this applies; this is how it is run.

## 1. How far to fan out

- **One persona playtester at a time** by default (about 300k tokens a
  session). Many only when the owner asks for it in this request: a bug
  hunt then runs several fresh profiles, each with a beat of its own
  (start, home and PET, a mid-run start, an end-of-run start), and each
  finding gets a worktree session of its own.
- **At most about 15 sessions alive, four heavy at once.** Thirty drove
  the load past 180 on 16 cores; 24 working at once ran out of memory and
  the machine rebooted. Start the rest as others finish. With many at
  once, keep a watchdog that wakes when `MemAvailable` drops under 4 GB.
- **Pieces that share no hand-written file.** Ten wiki PRs made side by
  side met no conflict because none edited a file another did; a list
  they all needed was made first and only read by them.

## 2. Starting them

- A session can only be started on a turn the owner's own message began
  (a sub-session's note, a CI event or a task's end cannot start one).
  Start every session the plan needs in the turn he says go, or put up a
  card for him.
- Write the claims first (AGENTS.md, Claims): one small PR for the batch,
  each branch's file named in its brief.
- **A session's worktree is cut from `main`** unless `source_branch` says
  otherwise, and `main` is far behind `dev`. Pass `source_branch`, or have
  the brief reset the branch onto `origin/dev` before any edit. Agents
  with `isolation: worktree` start on `main`'s tip as well.
- Waiting on a PR still in CI need not hold the batch: a base branch of
  `dev` plus that PR, made without a checkout (`git merge-tree
  --write-tree` and `git commit-tree`), lets the others start from it.

## 3. What every brief carries

- The goal, the files, what done looks like, and what is out of scope.
- **A time box**: about an hour of work, what is core and what is cut,
  and "past the box, commit what works and report what is left".
- The machine's caps (AGENTS.md, One machine, many sessions): `flock
  /tmp/cw-heavy.lock nice -n 10` on every heavy command, `xdiff -j 2`,
  named containers.
- **Push first** (AGENTS.md): no local `build.py test` or `lint` before a
  push; locally only what needs the ROM.
- **One CI watcher**: `gh run watch RUN --interval 180 --exit-status` in
  background mode on its own PR, none on `dev` after a merge (you watch
  `dev` once). Ten sessions watching at the default pace spent the
  account's 5000 API calls in minutes. Nothing wakes a session on green
  (the app's Auto-fix wakes it on red only), so the brief names the watch,
  then the merge as AGENTS.md's Merging says.
- Where the owner's words started it, his words quoted, not your reading
  of them: a relayed "like ProtoMan's challenge" was built as the wrong
  thing (docs/game/tournament.md).

## 4. While they run

- Keep a timer on each. Past its box, message it a 30-minute wrap-up
  (commit what works, one round of checks, report); stop one that
  ignores it.
- **The sweep**, about every half hour while sessions run (a
  session-only cron, set again in a new session): a PR is stale when it
  sat green and unmerged 20 minutes or more, a failed check is untouched,
  it conflicts with `dev`, or it has no checks on its head (a run stuck
  queued: `gh workflow run CI --ref BRANCH`). Message the session that
  owns it directly, found by branch in the linked sessions. Skip the
  owner's drafts, sessions working right now and those waiting on him.
  A green PR of a session you started merges by your hand once that
  session is idle; a PR of a session you did not start is never yours to
  merge.
- Several PRs ready together merge in AGENTS.md's Merging order, all
  merged locally first.

## 5. What comes back

- A session's note is its report, not proof: read the diff, the checks
  and the pictures before calling it done.
- Before a release or a report that rests on a session's work, read its
  last messages: the owner may have gone into it and reversed a fix there
  after its PR merged.
- Then clean up: archive finished sessions (on the owner's yes), delete
  merged branches here and on GitHub, remove their worktrees and the
  `.build/` folders they filled.
