---
type: Design
title: "A layer's ways on, chosen at the pad"
description: "Issue #922: the run's branches (an act's other area, a dark layer, the Undernet's detour, the Glitch layer) chosen on a ROUTE panel that opens on the pink pad wherever more than one way leads on, the second pads on a layer and Lan's HP's links as ways on gone (`fork_panel.c`, `director_fork.c`, `home_fork.c`); the statistics before it, other run-based games compared, the iterations, phase 1 as built, the phases to come and the owner's calls."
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
    resource: "src/director/fork_panel.c, fork_panel_draw.c, fork_panel_text.c (the panel), director_fork.c (a layer's exit pad), home_fork.c (Lan's HP's pink pad), src/core/run.h (run_ways, run_dark_area, run_glitch_at), src/net/net_services.c (the rolls), tests/scenarios/layer_way.py, home_hp.py, extras_undernet.py, extras_glitch.py"
    title: "The panel as built, and the branches under it"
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
against [the core loop's review](core-loop.md), and what is built of it:
phase 1, the panel over the branches that exist ([As built](#as-built)).
The owner's calls are at the end.

## What stood before

| The branch | Where it is chosen | What tells of it |
| --- | --- | --- |
| An act's area and guardian (two ways, three with the dark way or a [special route](liberation/special-routes.md); `run_ways`) | [Lan's HP](../world/home/lans-hp.md) after an act: the pink pad is the act's own way and warps unasked, a link square off the corridor is another and asks "Go this way,Lan?" | MegaMan's words at a portal when A checks it, once a visit ([a fork's read](../world/level-design/fork-read.md)); the second screen's home panel, where a system has one |
| The act's dark layer, a [Liberation Mission](liberation/overview.md) as its second layer (two acts in three that have a fork) | The same fork: the board sits behind one of its ways by a coin of the seed (`run_dark_area`), the pink pad's as often as a link's | The portal's read, "It's gone dark!", on A; the act's card, after the way is taken |
| The Undernet's detour, a side layer that comes out at the same next layer (12% of the layers before a guardian's, from layer 4) | A second pad at a detour's end on the layer (`OBJ_UNDERNET`) | The map's mark; MegaMan's read within three panels of the exit pad |
| The [Glitch layer](glitch-layer.md) (one run in three, an act's first layer) | A glitching warp in the dark warp's place | Its look |

(Before 29 November 2026; the first, second and fourth columns still hold.)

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
`pet_look.c`'s pieces (`fork_panel_draw.c`).

- **It opens** as MegaMan stands on, or walks onto, a pink pad with more
  than one way on: a layer's exit, Lan's HP's. The game holds still
  under it and the field darkens. The pad's own warp is off while the
  fork is not chosen.
- **The band**: ROUTE in a screen's heavy capitals, the count of ways at
  its right end.
- **The window, right**: a row a way, the orange arrow on the one under
  the cursor. A row's first line is its name as the PET names places
  (the second screen's "Sky HP"); a way that is not the plain line
  carries its kind in a pill at the row's foot, a word and never a
  colour alone (`DETOUR`, `DARK`, `GLITCH`, `SPECIAL`, `SEALED`). Under
  the name, in small capitals, what the row is worth knowing for: an
  act's way its guardian ("???" or his name, by
  [what MegaMan knows](meta/what-megaman-knows.md); "3 NAVIS IN A ROW" where the
  arena holds a [tournament](tournament.md)) and its first layer's
  strongest call; a layer's next its two strongest calls as
  [the fork's read](../world/level-design/fork-read.md) ranks them; the
  Undernet's "TOUGHER VIRUSES", "RICHER DATA".
- **The cursor never starts on a risked way.** It starts on the first
  plain row, so a dark layer behind the act's own area is a row the
  player moves to ([the structure](progression/structure.md)'s third
  principle).
- **The slot, left**: the act as a line of its layers from the one
  MegaMan stands on to the guardian's, a diamond; the way under the
  cursor in the cursor's orange, the others pale. A detour leaves the
  line as a dashed loop and comes back to it at the next layer; an
  act's ways stand side by side, a dark layer's node in its own colour
  with a light core. This is the one thing words did not say before:
  that the Undernet's layer is extra, and returns.
- **The NAVIGATOR box, foot**: MegaMan's read of the row under the
  cursor, a box of his words at a time: the lines `fork_words.c`,
  `home_words.c`, `service_words.c` and `glitch_words.c` held already
  ("Whoa,salty data! Like the sea!", "A strong virus signal!"). He
  senses and never names; the names are the PET's, on the rows. He says
  it straight: "Where this pad leads..." and "Out there..." opened his
  reads before, and the owner cut them as he saw the first build ("that
  is so ai speak. no way that is how megaman would talk",
  [the voice rules](../voice/rules.md), Directions from the owner).
- **Keys**: A takes the row and BN6's warp plays; B closes the panel,
  and the pad asks again when MegaMan has left it and stepped on anew.
  No hint names either. No second question: the panel is the question.
  An A takes a way only once the panel has been up 50 frames and A was
  let go, the cursor still and faded until then, as
  [the reward pick's](reward-pick.md); an A held from before takes
  nothing.
- **What it never says**: a chip, a price, a count, a guardian's moves.
  The kind, never the contents.

| A way | Its pill | Its small capitals | The slot |
| --- | --- | --- | --- |
| The next layer | none | The layer's two strongest calls, or nothing | The line |
| An act's area | none | Its guardian; its first layer's strongest call | A line of its own |
| The Undernet's layer | `DETOUR` | TOUGHER VIRUSES, RICHER DATA | A loop back to the next layer |
| A dark layer's way | `DARK` | Its guardian; LIBERATION MISSION | Its second node marked |
| The Glitch layer | `GLITCH` | "???" for its name, its letters breaking up now and then; KEEPS CHANGING | A loop that tears |
| A special route | `SPECIAL` | Its guardian | A line of its own |
| The dark way, sealed | `SEALED` | "???"; CLEAR THE SECRET AREA; no A takes it | none |

## What goes, what stays

- **The dark warp and the Glitch warp leave the layer's floor.** Their
  ways are rows at the exit pad; the room each took is free for the
  layer's other pieces ([set pieces](../world/level-design/set-pieces.md)).
  The exit pad itself glitches where a Glitch way is behind it, as the
  warp did (torn rows, another pad's look under BN6's mosaic), so the
  owner's "what is happening here" still starts on the floor.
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
- **Phase 2, each fork one question** (calls 2 and 3, taken). The act's fork asks
  which area and guardian, and nothing else. The act's risked way moves
  inside the act, to its first layer's exit pad: the dark layer (it is
  the act's second layer already), or the Undernet's detour, or the
  Glitch layer, one an act at most, from the second act. A short net
  then forks four or five times, each fork a different question, none
  with a risk behind the default. And the risked way stands **in the
  second layer's place**, not before it. The owner, at the first build:
  "doesn't our detour still progress in the layer depth. so why is it a
  detour? and not just an alternative route?" Today it is a detour by
  what the code does: the Undernet's layer is played at the same depth
  and its exit leads to the layer the pad led to, so the run grows a
  layer and nothing is given up (the smell: no opportunity cost; and the
  walk is the record's first complaint). As an alternative it is the
  dialectic itself: the act's middle layer with its certain Net Dealer,
  heal and NaviCust vendor, or the Undernet's with tougher viruses and
  richer data and none of the three. That changes what an act hands out
  and heals, so it lands alone, through `build.py economy` and
  `build.py pacing`.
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

## As built

Phase 1, 29 November 2026.

- **The panel** is a module of its own (`src/director/fork_panel.c` its
  course, `fork_panel_draw.c` its picture, `fork_panel_text.c` its
  words), opened with up to three ways and answering the row taken.
  The game's scene holds the game under it and gives it the keys, as
  under the reward pick.
- **A layer's fork** (`director_fork.c`): the side way is the roll it
  was (`net_services.c`: the Undernet's on 12% of the layers before a
  guardian's from layer 4, the Glitch layer's in its place where the
  run's seed sets it), read by `layer_holds` once as the layer begins.
  The exit pad's warp-off flag stays set while the fork is not chosen
  (`exit_flag`), the layer's owed battle first (`battle_floor.h`). The
  first row opens the pad and plays its warp; the second is the side
  layer as the old warp's Yes made it (`run.side_kind`,
  `enter_side_layer`), so `Run` is unchanged.
- **Lan's HP's fork** (`home_fork.c`): where `run_ways` gives more than
  one way, the pink pad's own warp is off (`home_lit`) and it opens the
  panel; the row's way is taken as its portal was (`home_take_way`:
  the act's area and guardian set, its first layer built), and the pink
  pad's warp plays to it. No link is lit as a way on; a link is a way
  back. Where one way leads on the pad warps as BN6's does, and A facing
  it still has MegaMan read it.
- **What a seed makes** changed (`LAYER_MAKE` 179): `OBJ_UNDERNET` and
  `OBJ_GLITCH` are gone from the generator, their talks and questions
  with them (`ta_undernet`, `ta_glitch_warp`).
- **The exit pad that glitches** is the pad itself made the old warp's
  kind of object (`install_exit`, `glitch_layer_begin`): its own look
  first, the other pads under BN6's mosaic; A facing it, "It's still
  changing,Lan...".
- **Words**: the arrival in Lan's HP says how many ways are open and no
  longer where ("Two ways open this time!"); "Go this way,Lan?" is gone
  with the links; the reads lost their openers (above).
- **Counted**: the layers whose exit pad showed a side way (`forks`) and
  the Glitch layers entered (`glitch`) join the run log's choices line
  and the run-choices event, so the Undernet's and the Glitch layer's
  take can be read against what was offered (`run.tally`'s "CTL5").
- **The autopilot** takes the first row; with
  `CYBERWORLD_AUTOPILOT_ROUTE` the special route's row in Lan's HP.
- **Tested**: `tests/scenarios/layer_way.py` (the pad asks, B, asked
  again, each row, a held A), `home_hp.py` (the pink pad's panel, both
  rows, the old link takes nobody anywhere), `extras_undernet.py` and
  `extras_glitch.py` (each side layer by its row, a quit and CONTINUE,
  its exit to the same next layer); `tests/test_core.c` holds the Glitch
  layer's fork to its seed.

Not built: a tap on a row (the panel takes the touch controls' keys, as
the reward pick does); the field's darkening is a flat half, near BN6's
own; a shared dive's crew still follows whoever leaves the layer
([the shared dive](../online/shared-dive.md)).

## The owner's calls

Decided, 29 November 2026 ("Yes, build it", to all five as recommended):

1. **Lan's HP's links are ways back only**, every way on at the pink
   pad; over the ways back in the panel too and the links dark.
2. **The dark layer moves inside the act** (phase 2): chosen at the
   act's first layer's exit, whichever area was taken, never behind a
   default; over leaving it behind one way of the act's fork.
3. **One fork inside each act from the second**, beside the act's own
   (phase 2); over the rolls as they are.
4. **The tournament stays in the guardian's place** by the seed for now
   (the call of 5 November 2026); a chosen way against the single
   guardian is phase 3's question.
5. **The band says ROUTE.**

And at the first build, the same day: MegaMan's openers cut (The panel),
and the detour to become an alternative route (How many, and how often,
phase 2).

Mine, made by eye within the rules: the panel over the field, its
layout, the pills' words, the cursor's start on a plain way.
