---
name: playtest-loop
description: Run a Cyberworld Endless persona playtest, triage its report or continue the playtest loop. Use targeted checks for routine verification.
---

# The playtest loop

Start with `scripts/persona_prompt.py --recent` in this skill. It reads the
latest session and the two prior headings. Search `lessons.md` for specific
history and `recipes.md` for replay, guardian, walking, shop and sweep
commands. Give the player only the generated prompt. Keep developer notes,
source and history out of the player's context.

## One iteration

1. Build with `tools/cw.py build linux` from the checkout. Inspect every
   visual change in play with `tools/verify.py shot ROUTE --ref REF` against
   the last pin. Pin the Linux build with `scripts/pin.sh kai`. Use that
   copy for the whole session and all its replays. If broken, stop the
   agent and game immediately, restore that session's data from data0,
   discard its invalid notes, fix the build and relaunch.
2. Check the profile's act and layer in state.txt. In three short files put
   the previous session in two sentences, player-facing patch notes since
   the last pin (check git log), and reachable goals. Include one-time
   CONTINUE restarts from seed or save changes, replay corrections and
   where to reach the headline, suggesting a new run if necessary.
3. Launch one background persona with the output of
   `scripts/persona_prompt.py N LAST NOTES GOALS [NAME] [--running]`.
   Default name kai. For a fresh profile or special start, start it yourself
   and use `--running`. Allow about 260 input calls, 1–1.5 hours.
4. From launch to report run `scripts/watch_session.py kai --watch` in the
   background. Check its latest picture and the new notes on each return
   (alert, stop or 15 minutes), then restart while playing. Address stalls
   or stop a broken session. For harness problems message about pace only.
   Measure excessive walking with `test_walks`. Work on findings meanwhile
   and sweep ahead for the next new guardian, shops and traders. Compare
   the next guardian's damage to the previous one's at the player's HP.
5. Immediately save the verbatim report in `.build/play/kai/report-sN.md`
   (`scripts/save_report.py AGENT_OUTPUT DEST` for JSONL).
   Triage each finding once. Check for fixes since the pin. Replay possible
   misreads on the pin before editing. Verify vanilla behaviour from the
   sources in docs/research/sources.md or romlab. Only fix what our game
   breaks. Put corrections in the next patch notes. Count generated issues
   over 300 layers and keep the count as a test.
6. Fix real bugs and follow AGENTS.md for design calls, checks, version
   bumps, docs, CHANGELOG and PRs. Keep each bug's sequence as a scenario.
   Verify the actual pictures. Commit each change with behaviour in the
   subject and reasons and evidence in the body. Keep .build/ private.
7. Append a compact entry to `lessons.md` with score, confirmed fixes,
   main problems, misreads, cost and one loop improvement. Put repeated
   misreads in the player hints, script repeated procedures, and sweep
   whole classes of late finds. If scores stall for three sessions, sweep
   further into new ground. Cut steps that cost more than they give.

Repeat alongside other work until the player scores at least 9, wants to
continue for their own reasons, recommends without a major caveat and
two successive sessions have no major issue. Then refresh affected
screenshots and clips.
