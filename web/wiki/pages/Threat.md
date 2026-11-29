---
title: Threat
summary: Threat is a run's chosen difficulty: ten rungs that each add one constraint to the net, each opened by winning a run on the rung below.
categories: Gameplay
sources: docs/GUIDE.md, docs/game/meta/design.md, docs/game/meta/decisions.md, docs/game/progression/structure.md, src/core/meta.c, src/core/pacing.c, src/net/net_services.c, src/layer/shop.c, src/layer/guardian_objs.c
redirects: Threat_rungs
image: shots/setup.png
caption: The setup's Threat row
infobox:
  Rungs: 0 to 10
  Chosen: In the run's setup
  Opens: By a win on the highest rung open
  Changes: The net, never BN6's battles
  Top rung's mark: The green disc on the title
  Since: {{v|0.2.0}}
---
**Threat** is the difficulty a [[Run|run]] is started on: a staircase of ten rungs, chosen on the setup's RUN page. Each rung adds one constraint and keeps all those below it. None of them touches BN6's battle itself; they change what the net holds.

## The rungs

| Rung | What it adds | In detail |
| --- | --- | --- |
| 1 | Viruses a version stronger from act 2 | The act's virus versions rise by one from the second act ([[Battles]]) |
| 2 | Heals only mid-act and before guardians | No chance heal on the other layers: only the Recovery Mr.Progs an act is sure of ([[Healing]]) |
| 3 | Net Dealers charge half again | Every price on a Net Dealer's list ([[Shops]]) |
| 4 | Guardians at EX from act 2 | Where acts 2 and 3 fight V1 |
| 5 | Servers may hold SP Navis from act 1 | Where they wait for act 4 |
| 6 | Mystery Data holds chips, never zenny | A chip where a data held zenny; a green one's BugFrags stay ([[Mystery_Data]]) |
| 7 | Chip Traders come half as often | On about one layer in eight, from one in four |
| 8 | Guardian Data drafts two programs | Where it offers three ([[Rewards]]) |
| 9 | Guardian Data gives four HPMemory | Where it gives five |
| 10 | A second guardian waits below the short net's Nest | The short net ends on layer 11 |

## Opening a rung

![The Threat row at 1, open after a first win](shots/setup-threat.png)

A new profile plays on threat 0. Winning a run on the highest rung open opens the next one; a lost run opens none. The run's summary names a new rung among what the run opened, and the setup starts where the last run's did. [[Unlocks]] lists everything a profile opens.

Helpers and threat are set apart: a helped run counts for everything, a rung's opening too.

## In the run

The PET's report says the run's rung ("The threat is 3."), and the second screen names it. The town notices as well: with a threat set, one of its people says the Net is rougher these days.

## What a win on the top rung gives

A win on threat 10 puts the green disc on the title ([[Title_marks]]) and opens a palette ([[Colours]]). Each [[Forms|form]] also keeps the best rung won with it.

## History

- {{v|0.2.0}}: threat rungs 1 to 5.
- {{v|0.3.0}}: rungs 6 to 10.
