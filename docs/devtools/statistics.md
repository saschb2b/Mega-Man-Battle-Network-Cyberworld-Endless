---
type: Tool
title: "Statistics: asked, sent and checked"
description: "Only a plain player's start asks about and sends the anonymous statistics; `--dev statistics=ask|on|off` and `statsurl=URL` test the question, Options' line and a local Umami stand-in, and `statscheck` sends one event to Umami itself. What Umami counts as a player, and why the User-Agent holds no version."
tags: [devtools]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T02:45:00Z }
---

# Statistics: asked, sent and checked

A plain start (no `--scene`, `--seed`, `--dev` or a capture's option, not
headless) is a player's: it asks once and sends where the answer is yes.
Any other start neither asks nor sends, but for these switches:

```bash
# the question, as a first start asks it (a fresh --data-dir: the answer is written there)
python3 build.py shot --data-dir /src/.build/ask --dev statistics=ask --frames 120 --shot 100:/src/.build/ask.bmp
# Options' Statistics line (SELECT on the title opens Options too), the answer held
python3 build.py shot --dev statistics=on --input "30:,4:START,70:,4:SELECT,60:" --shot 150:/src/.build/row.bmp
```

`statistics=ask|on|off` holds the session's answer; such a session sends
nothing but to `statsurl=URL`, a local stand-in for Umami's `/api/send`
(any server that logs what it is posted). `statscheck` sends one event,
`game-dev-check` at `/dev-check` (its system as its data), to Umami itself
whatever the answer, and nothing else: on the systems that send from a
thread of the game's (Linux, the handhelds, Windows, the 3DS, the Switch, the Vita, the PS5) the output
says `statistics: taken (2xx) by ...` or `not taken by ...`. It is the
one way a test reaches the real Umami; keep it to a check of a system's
way there.

## What Umami counts as a player

The game sends no ID of a player, so Umami's visitor is a hash of the
address, the User-Agent and the month. The User-Agent
(`analytics_agent`) therefore names the system and never the version. Up
to 0.29.2 it had the version too, and each update counted its player
again. The version is the view's title, which Umami's reports filter by.
A player still counts again from a new address (a phone's changes often)
and in a new month, and two behind one address on one system count as
one.

Read a number of players as a rough one, then, as in [the core loop's
review](../game/core-loop.md). Whether they come back does not hang on
it: a `run-start` says how many runs its player had finished before
(`runs`), and the course check's summary counts by that as `runsBefore`
(`.claude/skills/course-check/scripts/umami_summary.js`).

Keep the User-Agent's parentheses. Umami answers 200 to what its bot
filter (isbot) takes for a tool and records nothing:
`Mozilla/5.0 CyberworldEndless` is one to it,
`Mozilla/5.0 (Nintendo 3DS) CyberworldEndless` is not.

A real Umami shows what it makes of a change: its image
(`ghcr.io/umami-software/umami`) with a Postgres, a website of the
game's ID in it, and two host builds of one player's
(`TAG=v1.0.0 python3 build.py host`, then `v1.0.1`) with `statsurl` on
its `/api/send`. On 3.4.0 they were two visitors with the version in the
User-Agent and are one without.
