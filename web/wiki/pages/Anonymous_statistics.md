---
title: Anonymous statistics
summary: Cyberworld Endless asks once, at its first start, whether it may send anonymous play statistics; nothing is sent before a yes. This page lists what a yes sends, what is never sent, and how to change the answer.
categories: Setup, Options
sources: docs/GUIDE.md, docs/code/analytics.md, docs/devtools/statistics.md, src/analytics/analytics_text.c
redirects: Statistics
image: shots/stats-ask.png
caption: The question at the first start, the cursor on No
infobox:
  Asked: Once, at the first start
  As it comes: Nothing is sent
  Goes to: The game's own site on the developer's Umami (`umami.saschb2b.com`)
  Never sent: Names, IDs, ROMs, saves, file paths
  Cookies: None
  Change it: [[Options]] › Game › Statistics
  Since: {{v|0.11.0}}
---
The **anonymous statistics** are counts of how the game is played, which Cyberworld Endless sends only if the player says yes. At its first start the game asks once; the cursor starts on **No**, B or Escape answers no as well, and nothing is sent before a yes.

## Why it asks

A yes helps a free game. The statistics show which systems it runs on, which setups runs take, how far they get and which [[Guardians|guardians]] stop them, so the hard spots are known rather than guessed. They go to the game's own site on the developer's [Umami](https://umami.is) (`umami.saschb2b.com`), kept apart from the project page's.

## What is sent

| When | What is sent |
| --- | --- |
| The game starts | The system (Linux, Windows, Steam Deck, Android, 3DS, Switch, PS Vita, PS5, the browser and so on), the version and the screen's size |
| A [[Run|run]] begins | Its setup (net, folder, MegaMan's form, Cross, threat, helpers, the extras switched off), whether BN5 joins, and how many runs were finished before |
| A guardian's battle ends | The guardian, won, lost or left, the layer, net and threat, MegaMan's HP left in percent, the battle's seconds, and how many times the player has met him |
| A new run finds the game's kept start broken | What it held (it is made again): its zenny, MegaMan's max HP, a run's key items and the pack's chips, as numbers |
| An act ends | The act and cycle, net and threat, whether its guardian fell, and of its random battles how many were fought, won and run from, the HP they cost in percent and the busting levels of those won: the area's own battles, and apart from them those built around the act's signature virus family |
| A run ends | Won or lost, the layer and area, who deleted MegaMan (a guardian, ProtoMan or viruses), the minutes played, its setup, and what it found: how many chips and how many of them good ones, how many Mystery Data opened and how much zenny earned, in the whole run and in its first act; and of how many virus families the battle data is complete |
| ... and beside it, what the run chose | The trips back home, the requests taken, kept and vowed, the orders made, the NaviCust drafts left for their BugFrags, the Undernet's and dark layers entered, ProtoMan's duels and netbattles taken and won, the folder's edits between layers, the Virus Battlers' series begun and pots taken, and the seconds on the net's maps against those in battle |

### Online

Online play's statistics go under the same answer: counts and settings only, so that the [[Net_Square]]'s servers and the [[NetBattles]]' rollback are tuned on real networks.

| When | What is sent |
| --- | --- |
| A visit to a Net Square ends | The system, how it ended (left, no answer, another version, full, the connection lost and so on), the minutes in the Square, and whether the server was the official one, never its address |
| A NetBattle ends | The system, which side of the cable the player was, the input delay and rollback window, the rollbacks and the deepest, the longest tick in milliseconds, the stalls waiting for the other's keys, the frames of delay lent to a slow link, the share of the other's keys that came over UDP, its seconds, and how it ended |
| A trade is done | That one was, and whether it began with a trade board's offer |
| A watched battle is left | How (its end, left, too slow, stopped, the connection lost) and its seconds |
| The week's [[DeepNet|dive]] begins | MegaMan's form, whether its setup was the week's standard one and MegaMan a new game's, and a hash of its starting folder (a number, never the chips) |
| The week's dive is posted | Its layer and act, and whether it reached the end |
| The week's dive ends | How many layers it entered, on how many another diver was too, the most divers on one, the biggest crew, the party fights and the biggest party |

## What is never sent

Names, accounts, an ID of the player, the install or the device, the [[ROMs]] or their hashes, file paths, [[Saves|saves]] or controls. From the Square: no name, the player's or another's, no identity on a server, no server's address, no chips, phrases or anything typed.

Umami sets no cookies. Its server sees the internet address each request comes from, as any website does: it turns it into a country (and a region or city where its location database knows one), counts one player's events together by a one-way hash that changes every month, and does not keep the address.

## How it is sent

Each request goes out once, beside the game's frames, never in their way. With no network it is dropped, and after three failures in a row nothing more is sent until the next start.

A system that cannot send never asks: a handheld without libcurl, or the Flatpak with its network taken away (`flatpak override --unshare=network`), which it has for this alone. The [[PSP]] plays offline.

## Changing the answer

Open Options (on the title's menu, or the PET's in a run): the **Statistics** line on its Game page shows the answer, and A on the line shows what is sent and asks again, on the New 3DS too. `statistics = on` or `off` in `settings.ini` in the data folder sets it as well; without the line the game asks. The answer stays on each device: a save file does not carry it.

## The site's own counts

The project's website counts its own visits and downloads with Umami too, anonymously and without cookies, apart from the game's.

## Other requests

The statistics are not the only time the game uses a network, and each of the others is its own switch or the player's own act: the look for [[Updates|updates]] (one request at each start, which sends nothing about the player), the Net Square, and SAVES' code and cloud saves. [[Discord_presence|Discord's presence]] talks only to the Discord app on the same computer.

## History

- {{v|0.11.0}}: the question at the first start, and the first events.
- {{v|0.13.0}}: online play's events.
