---
type: Feature
title: "The week's net"
description: "The week's net (issue #127): each server's weekly seed (`week.py`), a dive in a save slot of its own from a standard profile (`src/core/weekly.c`), the portal's offer, WEEK_POST and the Board's reported depths, and each dive's start fingerprinted and held to the week's standard (protocol v34)."
tags: [online]
generated: { by: claude-code/claude-fable-5-2, at: 2026-11-29T20:40:00Z }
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
Diving takes the NetPass's DeepNet stamp (above); the Board's ranking
reads on every game. Every diver has every game of the set, BN5's ROM
and BN4's, so what a seed makes by the ROMs read (the areas `run_dress`
dresses in BN5's and BN4's, their guardians, the encounter groups'
families, the chips found) is the same on every dive. That is why a
system that reads one extra ROM at most (the New 3DS until 0.24.0) holds
no DeepNet stamp though its pass is full and trades
([A system with room for one game](netpass.md#a-system-with-room-for-one-game)); a 3DS that reads both dives as everyone does, a linked fighter in a party's battles ([The shared dive](shared-dive.md)).

A proposal to dive it together, every diver on the seed seen live and the
guardians fought by parties of up to four, is [The shared dive](shared-dive.md)
(15 November 2026, unbuilt).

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
   another net), no records. Anything the dive earns stays in its own
   profile and is let go at the next dive: the critique's "no opportunity
   cost" and "power creep" both stay out, and the comparison stays fair.
   Its end opens nothing (`meta_run_quiet`) and counts in no record of
   the normal runs. Nor does a dive trade: on one, Trade Central's clerk
   says "DIVERS DON'T TRADE! SAME NET,SAME CHIPS FOR ALL!", MegaMan's
   board offer is taken down and an offer that comes in is called off
   unheard of (`trade_central.c`), so every dive plays the standard
   setup's chips and no swap can land in the other slot.
2. **How an unfinished dive goes on.** Since 22 November 2026 (the
   owner's call on issue #759, after a play of the shared dive with
   several games): the title's CONTINUE goes straight back into an
   unfinished dive, at its checkpoint, its link to the Square taken up
   as the portal takes it (`weekly_unfinished`, `weekly_continue`;
   `dive_link.c`'s call), and is the normal run's again once the dive
   ends; its label says "Dive L3". The portal still offers it too (Keep
   diving, Start over, Not now; B is Not now). Chosen over a question at
   the title and over the way it was: CONTINUE always the normal run's,
   the dive taken up from the portal, which cost a diver who quit the
   title, Lan's HP, the gate, the Square, the walk to the portal and four
   boxes of words, his crew told nothing meanwhile. The Square not
   answering is a dropped link, tried again while the dive goes on
   alone; on a week past the dive's last, the dive goes on alone and the
   band says so.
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
  first (`weekly_normal_saved`) and looks into it (`weekly_unfinished`):
  its CONTINUE is an unfinished dive's, else the normal run's.
- **The portal** (`src/online/square_week.c`, words in
  `square_week_words.c`; the greeter Mr.Prog's place and words until 15
  November 2026, [The shared dive](shared-dive.md)): BN5's dark hole, or
  BN6's exit pad where BN5's ROM is not read, spoken to as the greeter
  was, with no mugshot. To a pass with the DeepNet stamp it says the
  week's post: the net shifted, this week's deep net open, its dates, every Navi
  dives the same net, and "DIVE IN NOW?" (Yes/No, the cursor on No). With
  an unfinished dive of this week, "YOUR DIVE INTO THE DEEP NET ISN'T
  OVER!" and Keep diving, Start over, Not now. On a dive, he wishes
  MegaMan luck; with a trade waiting to go home, he asks for the trade
  home first (the swap is settled into the run the gate saved, never a
  dive). His choice sets the Square's free flag `0x14AF` (with the way
  home's `0x1493` beside it for Start over); the visit ends
  (`VISIT_END_DIVE`) without the gate's resume, and the dive begins or
  goes on. The normal run's gate checkpoint stays as the gate wrote it.
  A game without the stamp is offered no dive, and the server refuses its
  WEEK_POST (NOTICE 28).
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
  deepest layer of this week's dives in place of the best ever; no goal
  line.

`tests/test_backup.c` holds the slot carried and put back byte for byte
in a `.cwsave`, its names (and none else) taken; `tests/test_online.c`
WELCOME's week, WEEK_BOARD read and refused, the post's bytes and the
Board's words and dates; `server/tests/test_week.py` the seed, the best
kept, the refusals, the file read back across a restart and a week's
turn, a moderator's hide, and `/week`'s answer beside the Board's (no
seed, no identity, no hidden entry).
