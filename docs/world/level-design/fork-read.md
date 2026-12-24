---
type: Feature
title: "A fork's read"
description: "MegaMan reads the layer behind each way at a fork (an exit pad beside a dark warp, the warp itself, Lan's HP's portals): a Server's signal, the NaviCust vendor, a trader, the Net Dealer, a dark board, from the seed before the layer is built (`layer_holds`, `fork_words.c`)."
tags: [world, level-design, design, voice]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T01:07:51Z }
sources:
  - id: core-loop
    resource: "docs/game/core-loop.md, Phase 2: MegaMan reads the next layer at a fork"
    title: "The core loop, reviewed"
  - id: code
    resource: "src/net/net_services.c, src/layer/fork_words.c, src/director/director_way.c (fork_pad_read), tests/test_core.c (test_fork_read)"
    title: "The fork's read as built"
---

# A fork's read

[The core loop's review](../../game/core-loop.md) found the run's choices
sparse between its act-level decisions, and proposed reading the next layer
at the forks a layer already has rather than adding forks (a second exit
pad would double the walking): Hades' doors, which show the kind of reward
behind them, with no new screen. Built 26 October 2026.

## Where he reads

| The fork | Its ways | What MegaMan says, and when |
| --- | --- | --- |
| A layer with a dark warp (from layer 4, 12% of normal layers before a guardian's, 40% in the Graveyard) | The exit pad to the next layer; the warp to an Undernet layer whose exit leads to that same next layer | Within three panels of the exit pad, once a layer: "Where this pad leads..." and the next layer's two strongest calls (`fork_pad_read`, `director_way.c`). At the warp, its own talk adds "And a strong virus signal!" where the Undernet behind it holds a Server (`ta_undernet`, `service_words.c`) |
| Lan's HP after an act | Each lit portal's area, its act's first layer (one way of them may hold the act's [dark layer](../../game/liberation/overview.md) second) | Beside a portal, after the area's feel and its guardian's signal ([Lan's HP](../home/lans-hp.md)): "Out there..." and its first layer's Server, vendor or trader, nothing more where it holds none (`home_port_words`) |

The read at the pad is the exit's next layer: where that layer is its act's
dark board, "Lan... Where this pad leads... It's gone dark! Dark
panels,like Nebula's!", as the portal says of the way that holds one;
where it is the guardian's, "A strong Navi's signal!" first. With nothing
of note: "Where this pad leads... It's quiet."

The opener names where the pad leads, never what lies past it. It read
"Past this pad..." until a playtester (session 76, layer 4 of seed 7707)
took "Someone's selling programs!" for this layer's shop on the far side
of the pad, stepped onto the exit for it and left the layer's own dealer,
heal and Mystery Data behind. The pad "leads" as the game's other lines
say it does ("The pink pad leads into it!"). MegaMan does not add that
this layer still holds a shop or heal not visited: the map marks them,
and he does not coach ([the voice rules](../../voice/rules.md), What
nobody says).

## The design

Run through the game-design skill. The dialectic is the run's own: press on
or get ready (what the next layer offers the folder against what it
costs), restated at the layer's one fork. The loop layer is the session's:
a layer to a layer, where the act's ways are already chosen at home.
Patterns: **branching-dag-map** (Hades' one chamber ahead: the kind of
reward behind each door, never its contents) and an **honest telegraph**
(a read that lies is worse than none).

- **Two calls at most, strongest first**: the guardian's signal, a Server
  (the riskiest optional fight, now a pick of three: [the
  structure](../../game/progression/structure.md), Risk the player
  chooses), the NaviCust vendor, a trader (Chip or BugFrag), the Net
  Dealer. One box, two where a second call follows ("...,too!"). The words
  budget of the main path (Phase 1 cut it) holds.
- **The kind, never the contents**: no chips named, no prices; the Server's
  own talk names its three.
- **At a portal, only what differs**: every act's first layer after the
  first holds the Net Dealer, so the portal reads Server, vendor and trader
  alone, and says nothing more where the layer holds none. The guardian is
  the portal's own line already.
- **Senses, never names** (the fiction's fit, [the voice rules](../../voice/rules.md)):
  signals and calls, as BN6's MegaMan reads a Navi's signal; never a
  place he has not seen.
- **Never promises what is not built**: a guardian's last stop (its dealer
  and heal) is left unread, the last stop telling of them on the layer
  (`last_stop`, `briefing_words.c`): its dealer's counter found no room on
  one guardian layer in a few hundred.

## Known from the seed

A layer stays reproducible from `run.layer_seed`, and generation never
reads the game's RAM (AGENTS.md), so the read must be the roll itself.
`src/net/net_services.c` rolls a layer's services and gates (dealer, heal,
traders, vendor, Server, ProtoMan's duel, the dark warp, the gates) on
numbers of their own, seeded from the layer's seed and its area, with the
generator's numbers put back after; `layer_holds(seed, depth, biome,
kind)` (`net.h`) returns them as `HOLDS_*` bits without building anything.
Before, the rolls followed the floor's in one stream, so nothing short of
building the layer knew them. The area is in the seed's mix so that
Lan's HP's two portals, whose first layers share a depth and seed, read
apart. The director's `fork_holds_in` (`director_layer.c`) adds the run's
side: the layer's seed (`run_layer_seed`, `run.h`), its area, and whether
it is a dark board (`lib_layer_dark_at`), which holds none of a normal
layer's services.

This changed what every seed makes: `LAYER_MAKE` 109 and its hash
(`src/net/layer_make.h`). `tests/test_core.c`'s `test_fork_read` builds
300 layers (normal, Undernet and Glitch, every act) and holds the read to the
objects built: the Server, vendor, traders, dealer and dark warp, none
read and not built, none built and not read. In the game (seed 30 at layer
4; seed 7's Lan's HP before act 3) the Undernet behind the warp held the
Server it read, and the portal's way the trader.

## Its words

`src/layer/fork_words.c` holds the calls and their openers, a words file
of its own ([the voice rules](../../voice/rules.md), Where the lines live);
the Undernet's line is in `service_words.c` with the warp's other words.
Each call is one box of six words or fewer, no flags in the catalog.

## On the ROUTE screen (29 November 2026)

The read was built and the fork was still not shown: a player deep into
the game had not seen that the run branches (issue #922).
[A layer's ways on, chosen at the pad](../../game/ways-on.md) puts every
choice of where the run goes next on one screen at the pink pad, each way
a row, and these lines are MegaMan's word there on the way under the
cursor, in its NAVIGATOR box. What changed here:

- **Where he reads.** No longer within three panels of the exit pad
  (`fork_pad_read` is gone), nor at a dark warp or a link, which stand no
  more: on the screen, at the exit pad of an act's first layer from the
  second act and at the Net link in Lan's HP. Where the link is the one
  way, A facing it still has him read it.
- **The forks.** A layer's fork is no roll of its own (12% of layers)
  but every act's, at its first layer's exit: the act's second layer as
  it is, or a risked layer in its place. The act's fork in Lan's HP no
  longer hides a dark layer behind an area. On the dark row MegaMan
  feels the link go dark and wonders if Nebula is involved.
- **No opener.** "Where this pad leads..." and "Out there..." are cut,
  the owner's direction at the first build
  ([the voice rules](../../voice/rules.md), Directions from the owner):
  the sensation comes first. The row names where the way leads.
- **The same roll.** The rows' own words come from `layer_holds` as the
  read does (`fork_panel_text.c`).

## What reaches MegaMan

On [ROUTE](../../game/ways-on.md) the PET lists stops and costs. The
bracket shows whether the roads meet. MegaMan hears someone call out
or feels a signal drop. He can recognize a guardian he has fought or
remember finding a link behind a barrier. He smells
[Green's vegetables](../../game/field-games.md#greens-kitchen), burns his
feet on [Robot Control's](../../game/field-games.md#behind-the-cube) pad,
feels [the Undernet's](../../game/field-games.md#the-undernets-lookouts)
eyes on him and hears [Sky's patrols](../../game/field-games.md#lights-out),
or can't see a thing up there. Above a Nest [the EvilSpirits](../../game/field-games.md#five-strikes)
make him shiver. With the Cross whose Navi
[knows that floor](../../game/field-games.md#his-cross-is-his-class) he
looks forward to it ("This pad's hot! HeatCross time!"). At home the area's feel and
the guardian leave room for one more call. At an exit he can pick out
two. Each fits one NAVIGATOR page.

The Undernet and Glitch layer can roll a heal. Their rows say "No shop"
when they do, "No shop/heal" otherwise. The dark board and Crosstalk
have neither. Revisit rows use the trip's seed with the next clock
value, including when a later cycle no longer guarantees a heal.
