---
type: Design
title: "A layer's ways on, chosen at the pad"
description: "Issue #922: every choice of where the run goes next made on one ROUTE screen at the portal (`fork_panel.c`, `director_fork.c`, `home_fork.c`): an act's area and guardian and the ways back in Lan's HP, and inside every act from the second its second layer as it is or a risked layer in its place (the Undernet's, a dark layer, the Glitch layer, Crosstalk) and, once a cycle, ChargeMan's train past it; the second pads on a layer and Lan's HP's links gone; the statistics before it, other run-based games compared, the iterations, three rounds of review by players of those games, and the owner's calls."
tags: [game, design, ui, progression]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T20:55:31Z }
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
    resource: "src/director/fork_panel.c, fork_panel_draw.c, fork_panel_text.c (the panel), director_fork.c (a layer's exit pad), home_fork.c (the Net link in Lan's HP), src/core/run.h (run_ways, run_dark_area, run_glitch_at), src/net/net_services.c (the rolls), tests/scenarios/layer_way.py, home_hp.py, extras_undernet.py, extras_glitch.py"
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
all of it but the new kinds ([As built](#as-built)). The owner's calls
are at the end.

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
4. **A ROUTE screen in the PET's look**, opened on the pink pad, only
   where the run forks (one way: the pad warps as BN6's does, nothing
   asked). Every way in view, room for what each holds. Taken, first as
   a panel over the darkened field; the review made it a screen.

## Reading the portal

The link in [Lan's HP](../world/home/lans-hp.md) and the portals leading
deeper have the same spiral. The blue ring marks the trip home. It appears
at the end of a regular act and on a [trip back](../world/home/going-back.md).
The Undernet and other side layers that advance the run keep the spiral.
The short Net's Nest also keeps it, including the first of two guardians
at threat 10. Its final exit ends the run.

`install_exit` follows the destinations in `director_leave.c` through
`guardian_leads_home()` and `LAYER_BACK`. The internal name `OBJ_RETURN`
alone covers both kinds of trip. The [floor sprite](../rom/net-maps.md)
changes only the art. The position, trigger cells, barrier and ROUTE
choices stay the same. The state reports `exitlink net`, `exitlink home`
or `exitlink original` when the game had to use the old pad.

## The screen

A PET screen in [the PET's rules](../engine/ui.md)' kinds and colours,
from `pet_look.c`'s pieces (`fork_panel_draw.c`). It began as a panel
over the darkened field with a row's facts in small capitals and a pill
for its kind; three rounds of review changed it ([The review](#the-review)).

- **It opens** as MegaMan stands on, or walks onto, a portal with more
  than one way: a layer's exit, Lan's HP's. The game holds still under
  it; it fades up as BN6's screens do. The pad's own warp is off while
  the choice is not made.
- **The band** always says ROUTE. When a return trip is available,
  **NEXT ACT** and **REVISIT AREAS** sit above the list. The open tab
  joins the list. The other shows the bound shoulder key that opens it.
  The title and its stripes stay clear.
- **The window** keeps the choices together. Each row has a plate, the
  area's name and its guardian or price. The orange cursor, dark row
  and gold plate move together. The diamond beside a guardian is hollow
  with NEW until MegaMan knows the signal. Then it fills in and the PET
  names the guardian. A long name can use the PET's short area name.
  Where there is room, the line below tells what the way offers. At
  home that is [the area's game](field-games.md), or its first
  layer's call where it has none. What all the ways share drops out. Two trips
  back with the same stops share one line below the rows.
- **The shapes**, each a silhouette of its own and never a colour alone:
  a layer a square, the Undernet's a wedge down, a dark layer's a frame
  round a core, the Glitch layer's a square torn in two, a special
  route's a plus, a way back's an arrowhead, the sealed way's a barred
  frame, a route left unfound a frame's four corners. The same shape
  stands on the way's plate on the slot.
- **The cursor never starts on a risked way.** It starts on the first
  plain row ([the structure](progression/structure.md)'s third
  principle: extra risk is a choice that pays).
- **The slot at the lower left** uses the square turns of BN4's
  tournament bracket. A white spark follows the selected gold trace
  from the spinning Net link to a guardian. EQUIP's corners mark that
  guardian even while the spark is under a plate. A familiar guardian
  has his Navi chip icon. An unknown one has a moving signal.
  Separate routes out of Lan's HP have separate signals. A risked layer
  and the layer it replaces meet again at the same guardian.
- **The light in the link** follows the cursor. The Undernet casts
  amber, a dark layer or legend violet, a route found in the dark
  green. The Glitch layer tears two lines of the opening with the row.
  A sealed or missed way ends short and carries no spark. On REVISIT
  AREAS the spark runs back from the arrowhead into the blue ring.
  The price stays above it in words, "GUARDIANS +10% HP".
- **The NAVIGATOR box** gives MegaMan's impression of the selected
  way. His HP stays in a fixed place and notches show which part of
  his read is playing. Each thought fits one page of three lines in
  the chat font. `tests/test_core.c` checks this at the box's width.
  He hears a splash, picks up a signal or remembers a barrier.
  He can recognize an earlier opponent. The PET supplies the name
  of an unseen place, the stops and the cost. The owner cut the
  openers "Where this pad leads..." and "Out there..." at the first
  build ([the voice rules](../voice/rules.md), Directions from the owner).
- **Keys**: A takes the row and BN6's warp plays; B closes it, and the
  pad asks again when MegaMan has left it and stepped on anew. In
  Lan's HP, Left, Right, L or R switches tabs. There is no
  second question: the screen is the question. An A takes a way only
  once it has been up 50 frames and A was let go, the arrow still and
  faded until then, as [the reward pick's](reward-pick.md); an A held
  from before takes nothing.
- **What it never says**: a chip, a price in zenny, a count, a
  guardian's moves. The kind, never the contents.

| A way | Its shape | Beside its name | Under its name |
| --- | --- | --- | --- |
| An act's second layer as it is | square | nothing | Shop + Heal + NaviCust, using the stops rolled |
| The Undernet's layer in its place | wedge | No shop/heal or No shop, gold | Lookouts,better data ([its area's game](field-games.md#the-undernets-lookouts)); Tough viruses,better data with Area games off |
| A dark layer in its place ("Dark layer") | frame round a core | No shop/heal, gold | Liberation / Par bonus |
| The Glitch layer in its place ("???", its letters breaking up) | torn square | No shop/heal or No shop, gold | Unstable signal |
| [Crosstalk](crosstalk.md) over Wi-Fi in the endless net | three rising bars | No shop/heal, gold | 3 crossed signals |
| An act's area | square | The guardian's diamond and his name, or NEW | [Its game](field-games.md) (Lookouts, Fresh veggies, Firestorm), or its first layer's call, where the ways differ in it |
| A special route | plus | as an act's area | nothing: three rows leave no second line |
| The dark way, sealed ("Sealed") | barred frame | Clear Secret Area | no A takes it |
| A dark layer's route left unfound ("???") | a frame's corners | Signal lost | no A takes it |
| A way back | arrow | The diamond and "+10%", gold on the first trip | Shop + Heal + Data, omitting Heal when absent |
| The older Net's legend's way, the deep forks' ([legends](bosses/legends.md)) | crown | The guardian's diamond and his name, or NEW | Stronger than a guardian, gold |

## The teases

The owner, 30 November 2026, of the sealed dark way's row: "that is a
nice mysterious tease. can we lean further into such things in that
view? So that it doesn't just read like a metro map". A metro map shows
the lines that are open. The sealed row is the one thing on the screen
that is seen and not ridden, with its key named, a run or more before
the key ([the meta layer](meta/phase-two.md) wrote that telegraph for
the link it stood at). Four things lean the picture that way, none a new
system:

- **A signal, where MegaMan cannot name the guardian.** His place on the
  slot held a "?" in a box, which said only that nothing was known. It
  holds his signal now, a wave as a scope draws one, moving: a Navi's
  quick and even; the Cybeast's slow, heavy and red, swelling and
  sinking, whether he has met it or not; one down the dark way Nebula's
  purple and breaking up. MegaMan hears the difference too. "A Navi!
  What a strong signal!" or "That growl... Like the beast in me!"
  (Its first build drew three waves where an act's arena offered [the tournament](tournament.md),
  for his "Three strong signals!"; the tournament left the arena the
  same day, his line with it, and the three waves went too.) A
  guardian he knows keeps his Navi chip's icon.
- **A way no A takes leaves the map.** The sealed dark way had a
  guardian's place like the others, barred. It has none now: its trace
  turns off the stem under the others' and runs to the slot's edge in
  dashes, barred there. What waits down it is not on this map.
- **A route found in the dark comes in from off the map**, where a shut
  way leaves it: dashes from the slot's edge to the stem, and its trace
  on to its guardian, in a liberated panel's green.
- **The Glitch layer's way tears.** Its row's letters broke up already;
  its plate and traces slip sideways and break into dashes with them, a
  moment in every second. It still joins the guardian's place: it does
  lead there, and the picture must not say otherwise.
- **The route left in the dark**, the one new row. A dark layer's board
  from act 3 holds a sealed region with a route behind it
  ([special routes](liberation/special-routes.md)). Left unfound, it
  cost nothing and said nothing: a player who never opened the barrier
  never learned a board could change the run's next fork. Now Lan's HP
  after that act shows a third row, faded, with "???" and "Signal lost".
  Its trace thins to dots and stops. A cannot take it. MegaMan recalls
  only the barrier. "Lan,remember that barrier?" "What was behind it...?"
  It disappears once the fork is passed.

**By the lens.** The dialectic is the screen's, press on or get ready,
restated a run ahead: the row is the price of having pressed on past
the barrier, shown where the next fork is weighed. The pattern is the
honest telegraph, of a lock and its key: every tease names something
that exists, that this profile can reach, and what opens it. The budget
is one: at most one row a page that no A takes, the sealed way before
the lost route. Checked against the smells:

- **A lying telegraph**: the lost route's row stands only where the
  board held a route (`lib_route_hidden`) and it was not found; the
  Glitch way stays joined; a signal is of the guardian that waits.
- **A dangling carrot** (the ethics smell's small cousin): nothing is
  teased that the profile cannot reach, such as another game's ROM that
  is not there, and nothing without a key the player can act on. The
  golden gate and its ScrtData stay off this screen: the gate stands on
  a layer, not on a way.
- **Complexity over depth**: no rule to learn. Three of the four are
  drawing alone; the fourth is a row that does nothing but tell.
- **Screen talk** ([the voice rules](../voice/rules.md)): MegaMan
  wonders about what he saw. He does not say what to do about it.

As built: `ForkWay.signal` (`SIGNAL_NAVI`, `SIGNAL_BEAST`,
`SIGNAL_DARK`), set where the rows are written
(`home_fork.c`, `fork_offer.c`) by the same facts `home_port_words`
reads; `signal_wave`, `off_map` and `slip` in `fork_panel_draw.c`;
`WAY_MISSED` and `WAY_SHUT`. The lost route is a bit of
`run.dark_taken` (`RUN_ROUTE_MISSED`), set as the dark layer is left
with its route hidden (`run_left`, `director_leave.c`), cleared as the fork at home is
passed (`home_route_passed`); `Run` and `RUN_MAGIC` are unchanged, the
byte's other bit the dark layer's choice as before. `--dev missed`
sets it for a look; the state says `route missed`.

## The way taken

The owner, 30 November 2026: "we also need a juicy transition. we
currently just 'plop' into the new layer". On A the screen was gone in
one frame, without a sound; BN6's warp played; the layer stood there.
Nothing tied the row taken to the place arrived at. A transition's job
is to carry a change of place and the feeling of the choice
(the skill's transitions page: emotion first, and its length a budget
spent by how often it is seen). This one is seen about ten times a run,
so it is a second and can be cut short; the plain way is the shortest.
Four beats:

1. **Sound.** The screen was silent. It plays BN6's own sounds now, as
   Options does: the cursor, a page turned, a way taken, B, and BN6's
   refusal on a row no A takes.
2. **The way taken, shown.** On A the row blinks as a list's choice
   does and the other rows and lines go dim. A light runs the route's
   picture from where MegaMan stands along the way's line to where it
   leads. A square opens inside the guardian's frame on arrival. The
   light turns purple on a dark layer and falls back a step on the
   Glitch layer. On a trip back it travels to the plate and home again,
   sending a ripple across the blue ring. The game is still held. 34 frames for a plain way, 44 for a risked one
   or a trip back; a second A cuts it short, and B leaves it no more.
3. **The screen opens onto the warp.** Its halves part from the middle
   over the game in 14 frames, BN6's warp already begun under them: the
   first thing seen through the gap is MegaMan on the pad, going. The
   warp is BN6's own, untouched. B closes the screen the same way.
4. **The card answers the row.** The Undernet's layer and the Glitch
   layer open on the act's card with the row's own words under the
   area's name, in a list's light green: "Lookouts,better data",
   "Unstable signal". Their cards said "Through a dark warp" and
   "Through a glitching warp", warps that left the floor with issue
   #922; they say the act now, as the layer stands in the act's second
   layer's place. A dark layer has no card: Lan's briefing is its
   arrival, and stays.

By the lens: the dialectic is the screen's, and the beat is its
commitment made felt, the moment between weighing and paying. The
pattern is feedback that closes a loop: act (A), feedback (the light on
the way), the reward's promise repeated where it is paid (the card).
Against the smells: over-juice (one light, one sound, no shake, no
flash); a tax on a choice seen often (a second, cut by a second A; fast
forward untouched); a telegraph that lies (the light runs the line the
picture drew, to the place the row named).

As built: `FK.go` and `FK.closing` (`fork_panel_state.h`), `going` and
`keys_sound` in `fork_panel.c`, the scene ticking the close
(`director_fork_tick`); `way_line` keeps the cursor's line, `pulse` runs
it, and `director_draw_fork` draws the closed screen's halves through
`gfx_clip` (`fork_panel_draw.c`); `card_motto` and `area_card`
(`story_words.c`). The state says `waygoing yes` while a way taken is
shown.

## What goes, what stays

- **The dark warp and the Glitch warp leave the layer's floor.** The
  exit pad itself glitches where a Glitch way is behind it, as the warp
  did (torn rows, the current shifting under BN6's mosaic), so the
  owner's "what is happening here" still starts on the floor.
- **No link square in Lan's HP is lit.** The Net link holds every way
  on and, on its second page, every way back (the owner, at the first
  build: "we should also eliminate the other two portals that let one
  redo one with cost and integrate that in this view instead"). A way
  back's row is the question its link asked, its price on the row.
- **MegaMan's words at the pad and at a portal** are his word in the
  NAVIGATOR box; the arrival in Lan's HP says how many ways are open
  and no longer where.
- **The second screen's home panel** stays: the same ways, for a glance.
- **A layer's own pieces** (the Server, the vault, the Battler, the
  gates) stay on the floor: they are the layer's choices, and people
  price them by walking or not.

## How many, and how often

Hades forks at every chamber because a chamber is its unit of reward. A
layer here holds its choices on its floor already (its data, its
detours, its Server), and BN6's battle is the choice of every minute. So
the run forks by the act, about once in ten minutes, and each fork asks
one question:

- **In Lan's HP, which area and guardian** (the fight the folder
  answers), and whether to go back first. Nothing else: the act's dark
  layer is no longer behind one of its ways.
- **Inside every act from the second, at its first layer's exit pad:
  get ready, or press on.** The act's second layer as it is, with its
  Net Dealer, NaviCust vendor and usual heal, or a risked layer in
  its place, one an act: the run's Glitch layer where this is its act,
  else a dark layer where the act offers one (the acts the seed gave
  one, two in three of those with a fork), else the Undernet's. Either
  way's exit leads to the guardian's layer.

A short net forks four times, an act's two each from the second, none
with a risk behind a default.

The risked layer stands **in the second layer's place**, not before it.
The owner, at the first build: "doesn't our detour still progress in the
layer depth. so why is it a detour? and not just an alternative route?"
Until then the Undernet's layer was played at the same depth and its
exit led to the layer the pad led to: a layer more, nothing given up
(the smell: no opportunity cost; and the walk is the record's first
complaint). In its place it is the dialectic itself, and its price is
what the row says: no dealer, no heal.

**Not built: new kinds.** The review's "random battles as a choice" as a
quiet way waits for the rates this build counts. The tournament is no
way at all (call 4).

Against [the core loop](core-loop.md): this adds no system and no meta
axis. It is the review's Phase 2 line "MegaMan reads the next layer at a
fork" finished (the read was built, the fork was not shown) and its
Phase 3 line "risk the player chooses on the layer" given one place. It
cuts words on the main path and takes walking out of Lan's HP.

## Checked against the smells

- **Dominant strategy.** The risked layer is situational by HP, folder
  and what the dealer would have sold; the act's fork by the guardian
  the folder answers. Watch one: a risked layer always taken or never
  shows in the counts as a take rate near all or none.
- **No opportunity cost.** A risked layer gives up the
  dealer and can also cost a heal. A choice of area rules out the
  others. Each trip back advances the clock.
- **Lying telegraph.** The rows are the rolls themselves (`layer_holds`,
  `run_ways`, `run_glitch_at`, `run_dark_act`), before any layer is
  built.
- **Complexity over depth.** One screen, one row layout, a shape for each kind.
  Every way existed.
- **Ethics.** Nothing timed, nothing sold.

## The review

The owner asked for it once the screen played: seasoned players of
other run-based games, each with one game's screens in mind, looking at
captures of every state. Three rounds on 29 November 2026, each a
five-second test first (what does each row offer and cost?) and then
ranked directions; the later rounds blind, the explanation read only
after the test.

| Round | Who | What they found | What changed |
| --- | --- | --- | --- |
| 1 | Hades; Slay the Spire and Monster Train; FTL and Into the Breach; Balatro and Dead Cells; a Battle Network veteran with One Step From Eden | All five: the risked row never says what it gives up; a kind should be a shape on the map and in the row; the pill sat in a different place on every row. Four: Lan's HP's rows read alike. Three: the screen covers the HP a risk is weighed against. The band's hint sliced by its stripes; the field showing through the gaps | The price on the row; a shape a kind; the pill gone; a full PET screen; HP on the NAVIGATOR box; the page's own name on the band |
| - | The owner | "many overlaps and hard to read texts" | Every fact out of the small capitals into the chat font: rows across the screen, the name and its price on one line, what it holds on the next; the slot beside the NAVIGATOR box |
| 2 | Balatro; a Battle Network veteran; a newcomer on a phone | The act's fork read right, blind, by all three, nothing clipped. Lan's HP: NEW read as a new area and gold as its price; the way back's gold line read as a bonus, its gain unsaid; the shapes one square at a phone's size; the sealed row too faint | Gold a price's alone, NEW in white behind the guardian's diamond; a way back laid out as a risked row; silhouettes; the sealed row readable, its arrow never dimmed |
| 3 | Hades; a Battle Network veteran | Both read the act's fork right, blind; nothing clipped or overlapping anywhere. A way back's "+10%" behind its diamond not read alone; Lan's HP's two rows in another form than its three; the Glitch layer's mark read as a letter | The price in words over the slot; one form for Lan's HP's rows; the torn square |
| - | The owner | The route's picture "looks really amateur and not mmbn like", and the layer's map "no good reference either" | Redrawn as a bracket: plates, square traces, the guardian's chip icon, EQUIP's corners |

What every round said to keep: the two lines meeting again at the
guardian's diamond with the cursor's way lit ("one layer swapped, same
boss, without a word"), and MegaMan's line changing with the row.

What they asked for and did not get: contents on a row (a reward's
icon, a tooltip, a beacon's scan), against the kind-only rule; a whole
act's map, for a fork two ways wide and one layer deep.

## As built

29 November 2026.

- **The screen** is a module of its own (`src/director/fork_panel.c` its
  course, `fork_panel_draw.c` its picture, `fork_panel_text.c` its
  words), opened with up to three ways a page and answering the way
  taken. The game's scene holds the game under it and gives it the
  keys, as under the reward pick.
- **An act's fork inside it** (`director_fork.c`): on an act's first
  layer from the second act the exit pad's warp-off flag stays set
  while the choice is not made (`exit_flag`), the layer's owed battle
  first (`battle_floor.h`). The first row opens the pad and plays its
  warp. A dark layer in the second's place is that same warp with the
  choice kept (`run.dark_taken`, cleared as that layer is left;
  `lib_layer_dark_at`). The Undernet's or the Glitch layer is a side
  layer at the second layer's depth (`run.depth` a layer on,
  `run.side_kind`), this layer left for good; its exit leads to the
  guardian's.
- **`Run`** took the byte its end left spare (`dark_taken`), its size
  unchanged; `RUN_MAGIC` is "CWEF", and a "CWEE" run is read by the rule
  it was made by, a dark layer behind the way the seed darkened
  (`save.c`, `read_run`; [portable saves](../engine/saves.md)).
- **The rolls**: the Undernet's 12% roll a layer and the Graveyard's 40%
  are gone (`net_services.c`), `OBJ_UNDERNET` and `OBJ_GLITCH` with
  their talks; the act's risked layer is `run_glitch_at`, then
  `lib_dark_offered` (`run_dark_act`), else the Undernet's. What a seed
  makes changed (`LAYER_MAKE` 179).
- **A third row**, once a cycle (24 December 2026): "Rescue train",
  [ChargeMan's](field-games.md#the-train), past the second layer to the
  guardian's. Its side says "No shop" or "No shop/heal" as a risked layer's
  does, since it gives up the same. Three rows leave no room for a second
  line each, so the cursor's row opens and the others close. The train is
  never beside the Glitch layer or a stray signal, whose rows have enough
  to say (`run_train_at`, `src/core/run_train.c`).
- **Lan's HP** (`home_fork.c`): where `run_ways` gives more than one way
  or a way back waits, the Net link's own warp is off (`home_lit`) and
  it opens the screen; the Net link's warp plays, and the layer it leads
  to is made under its black, a way on's (`home_take_way`) or a way
  back's (`home_go_back`; [Leaving a
  layer](../engine/emulation/layer.md#leaving-a-layer)). Where it is the one
  way the pad warps as BN6's does, and A facing it still has MegaMan
  read it. The portal's tint in BN5's dark colours went with the dark
  way (`liberation_way.c`).
- **The exit pad that glitches** is the pad itself made the old warp's
  kind of object (`install_exit`, `glitch_layer_begin`): its own look
  first, then a reversed or skipping current under BN6's mosaic; A facing it, "It's still
  changing,Lan...".
- **Words**: the arrival in Lan's HP says how many ways are open ("Two
  ways open this time!"); "Go this way,Lan?" and "Go back,Lan?" are
  gone with the links; the reads lost their openers.
- **Counted**: the layers whose exit pad forked (`forks`) and the
  Glitch layers entered (`glitch`) join the run log's choices line and
  the run-choices event beside the Undernet's and dark layers entered,
  so each risked layer's take can be read against what was offered
  (`run.tally`'s "CTL6").
- **The autopilot** takes the first row; with `CYBERWORLD_AUTOPILOT_ALT`
  the risked layer, with it at 2 the train where it stops and drives it,
  with `CYBERWORLD_AUTOPILOT_ROUTE` the special
  route's row in Lan's HP, with `CYBERWORLD_AUTOPILOT_BACK` a way back
  from its page.
- **Tested**: `tests/scenarios/layer_way.py` (the pad asks, B, asked
  again, each row, a held A, the Undernet's layer in the second's place
  and its exit to the guardian's, an act's second layer with one way),
  `home_hp.py` (the Net link's screen, both ways on, the ways back's
  page and a trip, no link a way), `extras_undernet.py`,
  `extras_glitch.py` and `extras_off.py` (each risked layer by its row,
  a quit and CONTINUE, the Undernet's where the others are off),
  `layer_train.py` (the third row and the ride).

Not built: a tap on a row (the screen takes the touch controls' keys,
as the reward pick does); a shared dive's crew still follows whoever
leaves the layer ([the shared dive](../online/shared-dive.md)).

## The owner's calls

29 November 2026.

1. **The Net link holds every way**, on and back; no link square in
   Lan's HP is lit. ("Yes, build it" took the ways back on their links;
   at the first build: "eliminate the other two portals ... and
   integrate that in this view instead".)
2. **The act's risked layer is chosen inside the act**, at its first
   layer's exit, whichever area was taken, never behind a default.
3. **One fork inside each act from the second**, beside the act's own.
4. **The tournament is no way on this screen.** "Forcing it as guardian
   was really a bad idea": it becomes an optional event at the arena's
   door, as ProtoMan's challenge is (its final is the act's guardian,
   so the choice is how to fight the act's climax, asked where HP and
   folder are known), in a pull request of its own
   ([the tournament](tournament.md)).
5. **The band says ROUTE.**
6. **All of it at once**: "you directly build the whole experience.
   from top to bottom", over the phases this page first proposed.
7. **MegaMan's openers cut** (The screen), and **the detour an
   alternative route** (How many, and how often).
8. **Reviewed by players of other run-based games** until it reads
   (The review).
9. **More of the tease, less of the metro map** (30 November 2026): of
   four proposed, "Build all four" (The teases).
10. **A transition from the choice to the arrival** (30 November 2026):
    of four beats proposed, "Build all four" (The way taken).

20 December 2026. The owner preferred tabs to a GO BACK prompt in
the title, asked for MegaMan to speak from what he can know and preferred
the previous bracket to one with extra stops and a labelled start.
The owner asked for the link and time crack's quality of animation in
the bracket, with handheld performance in mind.

Mine, made by eye within the rules: the layout, the shapes, the rows'
words, the cursor's start on a plain way.
