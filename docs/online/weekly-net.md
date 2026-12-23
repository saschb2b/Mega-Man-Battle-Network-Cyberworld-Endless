---
type: Feature
title: "The week's net"
description: "The week's net (issue #127): each server's weekly seed (`week.py`), a dive in a save slot of its own from a standard profile (`src/core/weekly.c`), the portal's offer, WEEK_POST and the Board's reported depths, and each dive's start fingerprinted and held to the week's standard (protocol v34)."
tags: [online]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T19:09:14Z }
---

# The week's net

[Issue #127](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/127):
each server gives a net of its own for the week, every player who dives
it dives the same net, and the Board in the welcome plaza lists how deep
they say they got. The owner approved the proposal on 19 October 2026
(each server its own week, the setup locked, as many dives as a player
likes, depths posted as "reported") and decided one thing while it was
built: **a dive keeps a save slot of its own**, so the run in progress
is never touched, and the player goes back to it when the dive ends.
Every diver loads all three ROMs. A shared seed draws from the same
areas, guardians, encounters and chips. A New 3DS can dive and join a
party as a linked fighter ([The shared dive](shared-dive.md)).


## Its design

Through the game-design skill:

- **Dialectic:** the run's integrity against the community's generosity,
  as the Square's own. The week's net is the pattern "a seedable RNG buys
  community" (Slay the Spire's daily climb): the same net for everyone
  this week, so a depth means something when it is compared.
- **Loop layer:** a session goal beside the normal runs, at the meta
  loop's pace (a week), feeding nothing but the Board. A dive never
  makes a normal run stronger and a normal run never makes a dive
  stronger.
- **Patterns:** a diegetic board (the BBS, in posts); a world that
  offers rather than a menu (the greeter Mr.Prog by the Board asks, BN6's
  own Yes/No with the cursor on No); the same contest for everyone (the
  standard setup and a standard profile); honest feedforward (he says the
  dates and that every Navi dives the same net, the Board says the layers
  are as reported).

What the proposal left open, decided the same way:

1. **What a dive shares with the normal runs.** Nothing that changes
   what a run is or how strong it starts. A dive starts from a *standard
   profile*, made from the player's at its start: his settings and what
   he has been told (MegaMan's tips are not said twice; [Voice](../voice/rules.md), a
   button is named once), and none of what runs earned: no threat rungs,
   folders, Cross starts or BeastOut opened, no Spins, programs found or
   compression codes kept, no rival's clearance, no title marks (the
   Secret Area's master follows them, `run_new`, so marks would make
   another net), no BtlrCard, no records. The Virus Den and its partners
   came along until the owner's call of 23 December 2026, which [closed
   the den on a dive](../game/virus-partner.md#closed-on-a-weekly-dive).
   Anything the dive earns stays in its own profile and is let go at the
   next dive: the critique's "no opportunity cost" and "power creep" both
   stay out, and the comparison stays fair. Its end opens nothing
   (`meta_run_quiet`) and counts in no record of the normal runs. Nor does
   a dive trade: on one, Trade Central's clerk says "DIVERS DON'T TRADE!
   SAME NET,SAME CHIPS FOR ALL!", MegaMan's board offer is taken down and
   an offer that comes in is called off unheard of (`trade_central.c`), so
   every dive plays the standard setup's chips and no swap can land in the
   other slot.
2. **How an unfinished dive goes on.** The owner's call of 21 December
   2026 keeps the direct return from issue #759 for a dive played last.
   CONTINUE names its layer (Weekly L3) and resumes at its checkpoint.
   Playing a personal run puts that slot on CONTINUE instead. RUNS
   always offers the unfinished dive, even offline. Both routes use
   `weekly_continue` and try to rejoin the Square as the portal does.
   While the Square is unreachable the dive goes on alone and the link
   retries. A dive past its last week goes on alone and the band says
   so. The portal still offers Keep diving, Start over and Not now.
3. **When the week turns mid-dive.** The dive keeps its week and its
   seed; its end is posted to that week while the server still takes it
   (this week or the last), and is let go after. An unfinished dive of an
   older week gives way: the greeter offers this week's net, which begins
   over it.
4. **Ranking.** By layer, then a win (the short net's Nest), then fewer
   minutes, then the earlier post: a speed tie-break that rewards the
   run's own dialectic, prepare or press on, among the many who win.

## On the server

`server/cyberworld_server/week.py`. A week is numbered from Monday 5
January 1970 (`week_epoch`, 345600 seconds), so every Monday 00:00 UTC
begins one. Its seed is the first four bytes of HMAC-SHA256(the server's
identity secret, "week" and the week's number): each server has its own
week, the same across restarts, and nobody can guess the next. WELCOME
carries the seed and the week's number (protocol v6). WEEK_POST posts a
dive that ended: its week, seed, layer, act, won, minutes and a summary
hash. The server checks only what it can: the week is this one or the
last, the seed is that week's, the layer is 1-10 and the act is that
layer's (three layers an act, the Nest the fourth), a win only on layer
10, the hash not zero; anything else is a NOTICE (23-26). One entry is
kept per identity and week, the best, and each improvement is appended
to the state folder's `weeks.jsonl`, read back at the start. WEEK_BOARD
sends each player this week's top eight, his own best and its place,
and last week's top three, after WELCOME and whenever the Board
changes. A moderator takes an entry down with `--admin hide IDENTITY
[--week N]`, which also refuses that identity's posts for that week.
A depth is a claim: a modified game can post any layer, and nothing is
given for one, so the Board says "as reported".

### The start's fingerprint

Since protocol v34 a dive's end carries how the dive began, 16 bytes at
the end of WEEK_POST and of DIVE end (`ONLINE_START_BYTES`): the build's
version, the game's own flags, the setup (folder, threat, helpers, Cross,
form), MegaMan's max HP and the pack's chips as the boot left them, and an
FNV-1a hash of the starting folder's thirty entries. The game reads them
as the dive's first layer is made (`src/director/dive_start.c`): MegaMan
before the setup reaches the game (`emu_new_game_seen`, the boot's own
reading of a new game, [A new run and boot](../engine/emulation/boot.md)),
the folder after it. They are kept in `weekly.sav` (`WeeklyStart`, the
slot's dive and the end to post) until the next dive begins.

The server (`week.py`'s `start_off`) holds them to the week's standard: the
Standard folder at threat 0, no helper, no Cross brought, the week's form
(`week_form`, `run_week_form`'s), 100 HP, the pack's 30 chips, and no flag
the game raised (`start_setup`, `start_megaman`). A dive off it is kept off
the Board: written to `flagged.jsonl` with what was off and its start,
logged by session number, counted in the day's `dives_flagged`, and a
WEEK_POST of it answered NOTICE 25. Every kept entry of `weeks.jsonl`
keeps its start's summary too (the build and the folder's hash), so a
moderator can set dives side by side. A dive begun by an older build has
none read (`start_none`) and is taken as before.

These are the game's claims, as the depth is: they catch a broken install
(a played game's MegaMan in a fresh dive, as the boot's blank cart fixed:
[A new run and boot](../engine/emulation/boot.md), The power-on's blank
cart) and an edited save, not a modified game. The owner chose this, and
the statistics below, over keeping players' saves on the server
(14 December 2026): the server is ROM-free and cannot replay a dive, and
the Board buys nothing.

The anonymous statistics' `deepnet-start` (src/analytics/analytics_online.h)
tells the same at a dive's start, where the player said yes: its form,
whether the setup was the standard and MegaMan a new game's, and the
folder's hash; `boot-remade` tells when a boot found its kept state
holding a played game.

Over HTTP, beside `/health` and `/stats`, `GET /week` (`Weeks.public`)
says the same to anyone outside the game: the week's number, its first
second and the next week's, how many Navis have a dive on this week's
Board and on last week's, and last week's top three in the Board's order,
each the name the Board shows, its layer, won and minutes. It leaves out
the seed (the Square hands a week's net to the games that join it),
every public identity, and what a moderator hid. It is no message of the wire, so the protocol's version
stands (server/README.md has its JSON).

## On Discord

The week's turn is an event on the project's Discord server: every Monday
shortly after 00:00 UTC a post in `#net-square` says the new week is open
to take and names last week's top three as reported, the mark to beat,
made from the official
server's `/week` by `tools/discord_week.py`
([Discord](../project/discord.md#the-weeks-deepnet-there) has the post,
its settings and what the owner sets up once). It is the Board's words
carried outside the game and no more: nothing is given for a rank there
either, since a layer is still a claim.

## In the game

- **The slot** (`src/core/weekly.c`, [Portable saves](../engine/saves.md#the-weekly-slot), The weekly slot):
  `save_slot(true)` puts every progress file of the run after
  `weekly-` in `savedata/`; `weekly.sav` (the normal slot's) holds the
  dive in the slot and a dive's end to post. Starting a dive clears the
  slot, makes its standard profile and the run with `run_new` on the
  week's seed (not `run_new_varied`, which avoids the last run's first
  guardian), `run_setup(RUN_SHORT, FOLDER_STANDARD, 0, 0, 0)`, and the
  game starts it on the first layer, the portal's warp (Lan's room, as
  NEW GAME does, until 15 November 2026). Continuing it loads the
  slot's checkpoint as CONTINUE loads a run. The title leaves the slot
  first (`weekly_leave`), then reads the dive's layer (`weekly_unfinished`)
  and the [order of play](../engine/saves.md#the-weekly-slot).
- **The portal** (`src/online/square_week.c`, words in
  `square_week_words.c`; the greeter Mr.Prog's place and words until 15
  November 2026, [The shared dive](shared-dive.md)) uses BN5's dark
  hole. Its question has no mugshot: how many dive now and "DIVE IN?",
  the week's dates a page before it on the week's first dive, and before a
  player's first dive of all a page on what a dive is ([Telling a dive
  from a run](#telling-a-dive-from-a-run)). With an unfinished dive of
  this week it is Keep diving, Start over, Not now alone. With a trade
  waiting to go home it asks for the trade home first (the swap is
  settled into the run the gate saved, never a dive). The choice sets the
  Square's free flag `0x14AF` (with the way home's `0x1493` beside it for
  Start over); the visit ends
  (`VISIT_END_DIVE`) without the gate's resume, and the dive begins or
  goes on. The normal run's gate checkpoint stays as the gate wrote it.
- **The post**: a dive's end (`weekly_ended`, after the run's records
  and saves are done in its slot) keeps its layer, act, won, minutes and
  hash, the better of two of the same week. The next visit sends it as
  soon as WELCOME has named the week; the server's answer, a WEEK_BOARD
  or a NOTICE, lets it go. The portal then says "YOUR DIVE TO LAYER 5 IS
  UP ON THE BOARD!".
- **The Board**: after its channel's posts, "DEEP NET" with the week's
  dates, "Deepest layers,as Navis report them.", the top eight three to
  a box ("1.Alpha:5", a "!" for a win), "Your best is layer 5,#1!", and
  last week's best three.
- **The summary**: a dive's shows its layer, the viruses and Navis
  deleted, the Library without a count added, and "This week" with the
  deepest layer of this week's dives in place of the best ever; in the
  goal line's place, that finds stay in the Deep Net and which row of the
  title is the player's own run.

## Telling a dive from a run

On 23 December 2026 a player on a 3DS wrote that they had lost their
virus garden: "I started the run by going to the online server then
started there", then a deletion, and "everything is reset back it didn't
even save what level I went to". The owner read it as a dive: from the
gate to the portal and down. A dive looked like a run to the letter, with
an act's card, "Layer 4", "Run saved" and a BtlrCard with no word on how
long it lasts. After it CONTINUE stands where the gate saved the player's
own run, which for somebody who went online first is before its first
layer. Nothing is lost, but nothing said so.

The owner's call the same day: the dive stays a separate thing, and the
game says so. In the game-design skill's terms this is a fault of
usability, a mode that never named itself, so no rule changes and nothing
comes home. What changes is that every place that lasts says which net
this is, and the few that speak say it once.

| Where | A run of your own | The week's dive |
| --- | --- | --- |
| The portal, a page before a player's first dive | | YOUR OWN NET WAITS. ALL FINDS STAY DOWN THERE! With a Virus Den: YOUR NET AND DEN WAIT. |
| The first layer's card, again on each CONTINUE of a dive | Act 1, the area, its motto | The area, Weekly Dive, "What you find here stays here" |
| The first words | the area's | "So this is the Deep Net!" and "Then our own net can wait!"; from the second week on, that this one is new |
| The map's corner, the PET's PLACE, the second screen | Layer 4 | Deep Net 4 |
| A save, the quit prompt | Run saved | Dive saved |
| The Virus Battler, handing over the BtlrCard | YOURS FOR GOOD! | ONLY FOR THIS DIVE! To a player with a card of their own he lends his, after MegaMan's "It's at home with our viruses!" |
| The Virus Den | A ring in Lan's HP leads there. Grow says KEPT ACROSS RUNS before chips are spent | Closed, and no partner comes along |
| Home after the first act | "Let's catch our breath." | "Quick break,then back to the Deep Net!" |
| CONTINUE, RUNS, SAVES | 01 L4 | Weekly L4; RUNS adds "Apart from your own runs" |
| The end | RESULT | WEEKLY DIVE, and on RECORDS "Finds stay in the Deep Net. CONTINUE is your own run." |

- **Two names, each for one thing.** Weekly Dive is the mode, as the
  dock's sign says WEEKLY. Deep Net is the place, as the Board heads its
  list. No label calls a dive a run, and where MegaMan stands is never
  Layer 4. A depth counted is still in layers (RESULT's Reached, the
  Board), under a heading that says whose. The colour is the portal's
  light (`LOOK_WEEK`).
- **No press more.** The portal's page comes once in a player's life
  (`weekly_told`, `weekly.sav`; a No leaves it for the next time) and also
  to players who dived before there was one. Somebody who has a Virus Den
  by a later dive hears it once more, with the den in it. The card keeps
  to the week's first dive ([The way
  in](shared-dive.md#the-way-in-22-november-2026)). A second dive of the
  week is still three presses from the portal to walking, and names itself
  by its labels alone.
- **Left out:** a mark over the whole picture (the
  [Data Capsule](../game/data-capsule.md) has the top centre, and the
  map's corner already names the place), a second question at the portal,
  and MegaMan reminding Lan along the way.

`python3 tools/cw.py play NAME --start '--scene dive --seed 7'` begins a
dive without its server, `--run-depth N` further down, and `--dev
viruses=1` has a den at home for it to leave there. `weekly-dive`
holds the names against those of a run, a virus won on a dive to the
dive and the den and its partner to home,
`online-week/rule-until-the-first-yes` the portal's page.

`tests/test_backup.c` holds the slot carried and put back byte for byte
in a `.cwsave`, its names (and none else) taken; `tests/test_online.c`
WELCOME's week, WEEK_BOARD read and refused, the post's bytes and the
Board's words and dates; `server/tests/test_week.py` the seed, the best
kept, the refusals, the file read back across a restart and a week's
turn, a moderator's hide, and `/week`'s answer beside the Board's (no
seed, no identity, no hidden entry).
