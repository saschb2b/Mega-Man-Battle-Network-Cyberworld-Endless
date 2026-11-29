---
type: Design
title: "A layer's ways on, chosen at the pad"
description: "Issue #922's design, proposed and not built: the run's branches (an act's other area, a dark layer, the Undernet's detour, the Glitch layer) chosen on a ROUTE panel that opens on the pink pad wherever more than one way leads on, the second pads on a layer and Lan's HP's links as ways on gone; the statistics before it, other run-based games compared, the iterations, the phases and the owner's open calls."
tags: [game, design, ui, progression]
generated: { by: claude-code/claude-fable-5-2, at: 2026-11-29T20:50:00Z }
sources:
  - id: issue
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/922"
    title: "A layer's ways on: the branch shown as a choice (Agergo100's idea on Discord, 25 November 2026, and the owner's answer)"
  - id: umami
    resource: "umami.saschb2b.com, site Cyberworld Endless: the run-choices event, 25 October to 29 November 2026"
    title: "The opt-in statistics: 413 ended runs' choices, builds 0.19.0 to 0.24.1"
  - id: bn6f
    resource: "~/.cache/mmbn-ref/bn6f, data/textscript/compressed/CompText873C0D8.s (the scripts that open with \"Where to?\")"
    title: "bn6f, BN6's own choice of a destination"
  - id: games
    resource: "deadcells.wiki.gg/wiki/Biomes; riskofrain2.wiki.gg/wiki/Teleporter; balatrowiki.org/w/Blinds_and_Antes; enterthegungeon.wiki.gg/wiki/Oubliette; bindingofisaacrebirth.wiki.gg/wiki/Downpour; gamedeveloper.com, Road to the IGF: Mega Crit Games' Slay the Spire; justingarydesign.substack.com, Casey Yano: Designing with Detail"
    title: "How other run-based games show the way on (read 29 November 2026)"
  - id: code
    resource: "src/core/run.h (run_ways, run_dark_area, run_glitch_at), src/net/net.h (OBJ_UNDERNET, LAYER_*, HOLDS_*), src/net/net_services.c, src/director/director_way.c (fork_pad_read), src/map/lanhp.c"
    title: "The branches as built"
---

# A layer's ways on, chosen at the pad

A player deep into the game asked for multiple paths: "The current
progress is straight, so why not let you choose where the portal takes
you?" (Agergo100, Discord, 25 November 2026; issue #922). The run
branches already. He had not seen it. The owner's answer: "That needs
work. Maybe having the branch always on the pink pad as a dialog or
separate screen", and then the brief for this page (29 November 2026):
the additional portals go, a new way comes, perhaps a screen of ours
that fits the style and says the choices well.

This page is the design, run through the game-design skill and checked
against [the core loop's review](core-loop.md). Nothing here is built.
The owner's calls are open, at the end.

## What stands today

| The branch | Where it is chosen | What tells of it |
| --- | --- | --- |
| An act's area and guardian (two ways, three with the dark way or a [special route](liberation/special-routes.md); `run_ways`) | [Lan's HP](../world/home/lans-hp.md) after an act: the pink pad is the act's own way and warps unasked, a link square off the corridor is another and asks "Go this way,Lan?" | MegaMan's words at a portal when A checks it, once a visit ([a fork's read](../world/level-design/fork-read.md)); the second screen's home panel, where a system has one |
| The act's dark layer, a [Liberation Mission](liberation/overview.md) as its second layer (two acts in three that have a fork) | The same fork: the board sits behind one of its ways by a coin of the seed (`run_dark_area`), the pink pad's as often as a link's | The portal's read, "It's gone dark!", on A; the act's card, after the way is taken |
| The Undernet's detour, a side layer that comes out at the same next layer (12% of the layers before a guardian's, from layer 4) | A second pad at a detour's end on the layer (`OBJ_UNDERNET`) | The map's mark; MegaMan's read within three panels of the exit pad |
| The [Glitch layer](glitch-layer.md) (one run in three, an act's first layer) | A glitching warp in the dark warp's place | Its look |

Not branches, and untouched here: the Server, the vault, the gates and
the [Virus Battler](../world/level-design/virus-battler.md) are a layer's
own pieces, taken or left on its floor. The [tournament](tournament.md)
stands in an act's guardian's place by the seed, no choice (call 4,
below). The ways back in Lan's HP are a trip, not a way on.

## What the statistics say

The run-choices event ([the core loop](core-loop.md), Phase 0) over 35
days to 29 November 2026: 413 ended runs, 321 short nets and 92 endless,
builds 0.19.0 to 0.24.1.

| Question | Answer |
| --- | --- |
| How many runs entered the Undernet's detour? | 61 of 413. Of the 126 short nets that ended on layer 10: 20 (16%) |
| How many of those 126 held a dark warp at all? | Not counted. About two in five by the roll (12% on each of four layers: assumed, the offers are not in the event), so about four in ten who had the pad took it |
| How many runs entered a dark layer? | 154 of 413 |
| Do the runs that end early differ? | Yes. Short nets that ended on layers 4 to 6: 45 of 70 had entered a dark layer (64%); on layers 7 to 9: 21 of 37; those that reached layer 10: 42 of 126 (33%) |
| Where do runs end? | Layer 10: 128. Layer 3: 64. Layer 5, act 2's second layer and its board's place: 59. Layer 8: 31 |

What it shows:

- **The detour is a find, not a fork.** People open a median 3.25 of a
  layer's 5 to 8 Mystery Data ([the core loop](core-loop.md), What the
  statistics say), so a pad at a detour's end is met by the players who
  walk the detours. The rest pass a choice they never saw.
- **The board is the run's most costly way, and it can sit behind the
  pad that asks nothing.** A run that ended in act 2 had gone onto a
  board twice as often as one that reached the Nest. That is a lead, not
  a proof (the event does not say what ended the run). But
  [the structure](progression/structure.md)'s third principle is "the
  player sees a threat before committing to it, and extra risk is a
  choice that pays", and a coin behind the default pad is not a choice.
- **The offers are not counted**, so no take rate can be read. The
  design below counts them.

These are the before-values. A low take today is where the screen starts
from, not a reason to keep the branches small.

## The fault, by the lens

- **The dialectic** is the run's own, press on or get ready, restated
  where the run forks: which fight the folder answers (the act's area
  and guardian), and how much risk the next stretch takes for what pay
  (the board, the detour, the Glitch layer).
- **The loop layer** is the session's: a layer to a layer and an act to
  an act, feeding the run's folder.
- **The kind of fault** is usability, not engageability ("I didn't know I
  could", the skill's first question of an interface). The choices are
  worth making; three things hide them:
  1. *No signifier.* A second pad at a spur's end says "a place", not
     "the run forks here". The link squares say it only to a player who
     leaves the corridor.
  2. *Serial reads.* Each way is read alone, at its own pad, on A. A
     choice is a comparison, and a comparison wants both sides in view
     at once (recognition over recall). [The reward pick](reward-pick.md)
     left the chat box for the same reason: "a pick read by its name
     alone was a guess".
  3. *A default that commits.* The pink pad warps unasked, in Lan's HP
     and on a layer, whatever lies behind it.
- **The patterns**: the branching map at one step's horizon (Hades'
  doors: the kind behind each, never the contents), an honest telegraph,
  and bonus with drawback (a way's pay named beside its risk).

## How other run-based games show it

Read on 29 November 2026. "Verified" is a page read; "assumed" is from
memory or a search's snippet, to be checked before it carries a decision.

| Game | Where the way is chosen | How far ahead | What a way says | Ways never offered as a choice |
| --- | --- | --- | --- | --- |
| Slay the Spire | A map screen between rooms | The act (assumed: the whole act from its start) | An icon a room's kind; "?" hides which | None found |
| Hades, Hades II | The cleared chamber's doors | One step | The reward's kind on the door, never its quality; a skull for a miniboss (assumed, from guides) | Chaos Gates and Infernal Gates appear in the room, their price said at the gate (assumed) |
| Monster Train | Between battles, two tracks | One step (assumed) | What each track holds (assumed) | None found |
| One Step From Eden, the nearest relative | A map of paths to the stage's boss (assumed, from guides) | The stage (assumed) | Battle, treasure, shop; a marked harder stage that pays more (assumed) | None found |
| Dead Cells | Exits inside the biome, then a passage between biomes | One step; 1 to 4 exits (verified, its wiki's Biomes) | A world map colours the biomes visited | Most exits need a rune; timed and no-hit doors in the passage (verified) |
| Spelunky 2 | Two doors at 1-4's end (assumed) | One step | Not verified | Whole areas behind chains of items (assumed) |
| Risk of Rain 2 | At the teleporter: it, or a portal beside it | One step | Orbs circle the teleporter before its charge and become portals after (verified, its wiki's Teleporter) | A portal appears only by an altar found on the stage, or by chance (verified) |
| Balatro | The blind's screen | The ante's three blinds | Each blind's score and pay; a skip's tag beside its button (verified, its wiki's Blinds and Antes; the layout assumed) | None |
| Enter the Gungeon | Not a choice | Nothing | Nothing | The Oubliette: douse the Keep's fireplace, two keys at the trapdoor (verified, its wiki) |
| The Binding of Isaac: Repentance | A locked door beside the floor's exit | One step | Its price is its lock: a key, two bombs, two hearts (verified for the key, its wiki's Downpour) | It appears only once Hush has fallen three times (verified) |

What the makers said: Mega Crit added the map "because we wanted to do
more planning ahead" (Casey Yano, in Justin Gary's interview), its paths
after FTL's, a layer of risk and reward over the fights (Anthony
Giovannetti, Game Developer's Road to the IGF). No statement by
Supergiant on its doors was found, and no measured rate of players
missing an unshown route in any game (the search came up empty; forum
threads of players who never found the Oubliette are anecdote).

What Battle Network has: BN6 asks for a destination in its own chat box,
"Where to?" over a list of names (verified in bn6f: the scripts of
`CompText873C0D8.s`, options beside each other, a `ts_select` under
them). Names alone, three lines. BN4's tournament has a bracket's screen
([the tournament](tournament.md), call 6) and BN5 a mission's team pick;
neither lists ways. So no screen of BN6's shows a choice of ways with
what each holds, and this one is ours to draw (AGENTS.md, Rules; assumed
from [the PET's rules](../engine/ui.md)' list of BN6's screens, none of
the kind found).

Where today's branches stand in that table: the Undernet's pad and the
Glitch warp are Risk of Rain 2's portals without its orbs, and the link
squares a door a few rooms off the path. The games players name when
they ask for paths (Hades, in the issue's first comment) put the choice
on the exit, every option in one view.

## The iterations

1. **BN6's own box at the pad** ("Where to?", then the ways' names).
   BN6's code, no new screen, the rule's first choice. It fails the
   ticket's second question: three lines hold names, so what a way holds
   goes back into boxes before the list, read one after another. Kept
   for nothing.
2. **A map of the act** (Slay the Spire's). An act is three layers: a
   map two nodes wide and three deep plans nothing, costs a screen at
   every pad, and shows layers MegaMan "does not know yet" (the owner,
   on Lan's HP's first build). Not taken. One piece of it is: where a
   way comes out.
3. **Two exit pads side by side** (Hades' doors on the floor). The
   review turned a second exit pad down for doubling the walk, BN6's
   pad art carries no emblem, the owner turned text tags over the
   picture down, and the brief sends the extra pads away.
4. **A ROUTE screen in the PET's look**, opened on the pink pad. Both
   ways in view, room for what each holds. Taken, with two changes the
   critique asked of it:
   - *A panel over the field, not a screen of its own.* Two or three
     rows do not fill the Library's layout, and a fade out and in at
     every fork is the frequency budget spent on a transition. BN6's
     small choices open as a pop-up over what is there
     ([the PET's rules](../engine/ui.md), A screen's parts), and the
     PET's start menu of ours stands over the darkened field: so does
     this. MegaMan stays in sight on the pad he is choosing at.
   - *Only where the run forks.* One way: the pad warps as BN6's does,
     nothing asked.

## The panel

Laid out in [the PET's rules](../engine/ui.md)' kinds and colours, from
`pet_look.c`'s pieces; a mock of it is in the pull request that brought
this page.

- **It opens** as MegaMan stands on a pink pad with more than one way
  on: a layer's exit, Lan's HP's. The field darkens as under the PET's
  menu. The pad's warp is held off as a link's is today (`lanhp_lit`).
- **The band**: ROUTE in a screen's heavy capitals, the count of ways in
  FOLDER EDIT's pill.
- **The window, right**: a row a way, the orange arrow on the one under
  the cursor, which starts on the run's own way. A row's first line is
  its name as the PET names places (the second screen's "Sky HP"); a
  way that is not the plain line carries its kind in a pill beside the
  name, a word and never a colour alone (`DETOUR`, `DARK`, `GLITCH`,
  `SPECIAL`). Under the name, in the small letters, what the row is
  worth knowing for: an act's way its guardian ("???", a name, or the
  word on the net's, by [what MegaMan knows](meta/what-megaman-knows.md))
  and the next layer's calls as [the fork's read](../world/level-design/fork-read.md)
  ranks them, two at most; a risked way its risk and its pay in a few
  words each ("Tougher viruses. Better data."), and where it comes out.
- **The slot, left**: the act as a line of its layers from the one
  MegaMan stands on to the guardian's, the way under the cursor drawn
  on it in the cursor's orange, the others pale. A detour leaves the
  line and comes back where it comes out. This is the one thing words
  did not say today: that the Undernet's layer is extra, and returns.
- **The NAVIGATOR box, foot**: MegaMan's read of the row under the
  cursor, the lines `fork_words.c` and `home_port_words` hold already
  ("Whoa,salty data! Like the sea!", "A strong virus signal!"). He
  senses and never names; the names are the PET's, on the rows.
- **Keys**: A takes the row and BN6's warp plays; B closes the panel,
  and the pad asks again when MegaMan has left it and stepped on anew.
  No hint names either. No second question: the panel is the question,
  and it takes an A pressed after it opened, not one held through the
  talk before. On a phone a row is a tap's place: a tap moves the
  cursor, a tap on the row under it takes it.
- **What it never says**: a chip, a price, a count, a guardian's moves.
  The kind, never the contents.

| A way | Its pill | Its small letters | The slot |
| --- | --- | --- | --- |
| The next layer | none | The layer's two strongest calls, or nothing | The line |
| An act's area | none | Its guardian; the first layer's calls | The line of the next act |
| The Undernet's layer | `DETOUR` | Tougher viruses, better data; where it comes out | A loop back to the next layer |
| A dark layer | `DARK` | A board to liberate; its par's prize | The act's second layer, marked |
| The Glitch layer | `GLITCH` | What MegaMan reads and no more; the row's letters break up now and then, as the warp did | A loop that flickers |
| A special route | `SPECIAL` | Its guardian | A third line |

## What goes, what stays

- **The dark warp and the Glitch warp leave the layer's floor.** Their
  ways are rows at the exit pad. The spur that held the pad keeps a
  Mystery Data, as any long detour ([set pieces](../world/level-design/set-pieces.md)).
  The exit pad itself glitches now and then where a Glitch way is behind
  it, so the owner's "what is happening here" still starts on the floor.
- **Lan's HP's link squares stop being ways on.** The pink pad holds
  every way on; a lit link is a way back and nothing else, so the HP's
  two looks mean two things (pink: on, a link: back), and its rooms
  still fill with the areas won.
- **MegaMan's words at the pad and at a portal** move into the NAVIGATOR
  box; "Where this pad leads..." is not said before the panel, the same
  fact once.
- **The second screen's home panel** stays: the same ways, for a
  glance.
- **A layer's own pieces** (the Server, the vault, the Battler, the
  gates) stay on the floor: they are the layer's choices, and people
  price them by walking or not.

## How many, and how often

Hades forks at every chamber because a chamber is its unit of reward. A
layer here holds its choices on its floor already (its data, its
detours, its Server), and BN6's battle is the choice of every minute. So
the run forks by the act, not by the layer: about once in ten minutes.

- **Phase 1, the ticket.** The panel over the branches that exist: the
  two act forks of a short net, the Undernet's detour in about two full
  runs in five, the Glitch layer in one run in three. About three panels
  a short net. No new content.
- **Phase 2, each fork one question** (call 2). The act's fork asks
  which area and guardian, and nothing else. The act's risked way moves
  inside the act, to its first layer's exit pad: the dark layer (it is
  the act's second layer already), or the Undernet's detour, or the
  Glitch layer, one an act at most, from the second act. A short net
  then forks four or five times, each fork a different question, none
  with a risk behind the default.
- **Phase 3, new kinds**, only once phase 2's rates are read: the
  review's "random battles as a choice" as a quiet way (fewer battles,
  fewer finds), and the tournament as a way (call 4).

Against [the core loop](core-loop.md): this adds no system and no meta
axis. Phase 1 is the review's Phase 2 line "MegaMan reads the next layer
at a fork", finished: the read was built, the fork was not shown. It
cuts words on the main path (the pad's opener, the portals' serial
reads) and takes walking out of Lan's HP.

## Checked against the smells

- **Dominant strategy.** The detour and the board are situational by
  HP, folder and time; the act's fork by the guardian the folder
  answers. Watch one: a board that always pays more than it costs, or
  never, shows as a take rate near all or none.
- **No opportunity cost.** A detour's cost is the HP spent on the way to
  the guardian with one heal a layer; an act's way forecloses the other.
- **Lying telegraph.** The rows are the roll itself (`layer_holds`), as
  the read is, held to what is built by a test of its own.
- **Complexity over depth.** One panel, one grammar, four pills. No new
  rule: every way exists today.
- **Ethics.** Nothing timed, nothing sold.

## What it would change in the build

Proposed, to be measured when built:

- A layer's dark warp and Glitch warp are no longer objects, so what a
  seed makes changes: a `LAYER_MAKE` file. The way taken is what the
  warp's step wrote before (a side layer's kind), so phase 1 is assumed
  to leave `Run` alone; phase 2 moves `run_dark_area`'s coin into the
  act and is likely to change it.
- The rows come from `run_ways` and `layer_holds`, before any layer is
  built, as the read does.
- The count: forks offered and taken, by kind, on the run log's choices
  line and the run-choices event, so a take rate can be read.
- A scenario for the walk: the pad, the panel, B, off and on, the
  detour taken, its exit, the next layer; a quit on the panel and a
  CONTINUE.
- A shared dive's crew: whose pad chooses is to be settled with
  [the shared dive](../online/shared-dive.md) before it is built.

## The owner's calls

Open, each with the recommendation:

1. **Lan's HP's links.** Ways back only, every way on at the pink pad
   (recommended); or the ways back in the panel too, on a page of their
   own, and the links dark.
2. **The dark layer inside the act** (phase 2): chosen at the act's
   first layer's exit, whichever area was taken, never behind a default
   (recommended); or left behind one way of the act's fork, named there
   on its row.
3. **How often.** One fork inside each act from the second, beside the
   act's own (recommended); or the rolls as they are.
4. **The tournament.** Left in the guardian's place by the seed, the
   call of 5 November 2026 (recommended for now); or a way at the act's
   last fork against the single guardian, chosen and paid, in phase 3.
5. **The band's name.** ROUTE (recommended; a special route's pill is
   `SPECIAL`), or another.

Mine, made by eye within the rules: the panel over the field, its
layout, the pills' words.
