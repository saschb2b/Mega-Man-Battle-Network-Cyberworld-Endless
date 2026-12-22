---
type: Design
title: "The rescue pack"
description: "The job of Tab's Navi: somebody deep down can't take another step and says what's wrong, more or less. Pack the right things into a small bag, then watch them walk up with it."
tags: [game, design, events, friends, puzzle, economy]
status: draft
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T22:30:00Z }
sources:
  - resource: "Owner's choice of 22 December 2026 for Tab's job: each stranded Navi tells you what is wrong, and the right things go into a bag with little room"
    author: human:saschb2b
  - resource: "docs/game/last-one-back.md, Tab and his Navi send a pack down"
    title: "A slice of cake or a note, and what became of it"
  - resource: "src/director/duty_tab_rules.c, tests/test_duty_tab.c"
    title: "The rules the walk and the solver share, and the check of all twelve travellers"
---

# The rescue pack

In the preview (`CYBERWORLD_FRIENDS=1`). What [the four jobs](four-jobs.md) share is on its own page.

Some of the lost Navis are too tired to walk home, too deep down for anybody to carry them. Dad asks
Tab what he does when a customer can't come to the shop. ["We deliver!"](../last-one-back.md#tab-and-his-navi-send-a-pack-down)

The feeling: packing lunch for somebody you worry about. Then you get to see
their face when they open it.

## The picture

Above is the way home, cut open like a doll's house. Somebody sits on a ledge at the far left. Four
places follow, and at the right a warp pad takes them home. In between, three things glitter on the
floor. Below is Tab's shop: his things on two boards, the open pack, and the yellow hatch it goes
down through. Their voice is a bubble between the two, and it points at whoever is talking.

## One pack

1. **Listen.** They say who they are and what's on their mind, and gold corners mark the place
   they mean. "I'm not afraid of the dark!" "...Is it dark up there?"
2. **Pack.** The pad hops from thing to thing. A picks one up, and it's over the first gap it
   fits. The pad moves it from square to square, green where it's free and orange where
   something has to make room. A puts it in, B puts it back. Whatever was in the way hops back
   onto the shelf. Only a birthday present stays where it is.
3. **Hear about it.** While a thing is over the pack they answer. "CAKE!? I'll run up there!"
   "...What's THAT for?" A thing that's good for two places gets two answers, and the corners
   show which place each is about. Nothing at the hatch or on the shelf says what's missing. They do.
4. **Down it goes.** The lid closes, the hatch opens and the pack comes down on a parachute. Under the
   lid is a slice of cake or [the note everybody signed](../last-one-back.md#tab-and-his-navi-send-a-pack-down).
   Then they hold up the first thing that went in.
5. **They walk.** Every thing has its own act. The lamp opens the dark and there are only
   Mettaurs in it. The umbrella fills, and it floats them across the gap. The cake is gone in three
   bites and they run up the stairs. A cheers from the shop floor, and gets them up sooner
   after a rest.
6. **Home.** They warp out, the hatch opens, and up comes the pack. What they found jumps out of it.

Where something is missing they sit down. A thought shows the pale picture of a thing on the
shelf that would have helped, and then they get past on their own, slowly. After the third time they
stay. "OK. It's a really nice blanket." GutsMan is on his way.

Nothing hurries while you pack. B on an empty pack hangs up, the second time it's pressed. They can be
called again, with the same way home and the same shelf.

## Room is worth something

What they find goes into the squares left free, and those glint while you pack. No room, no
find: "Aww... It won't fit!" So a pack full of comfort gets anybody home and brings little back.
Cake leaves its squares free once it's eaten. An empty flask of tea doesn't.

| Thing | Squares | Good for |
| --- | --- | --- |
| Lamp | 2 tall | The dark, cold hands |
| Umbrella | 3 wide | Wind, a gap |
| Cake | 2 wide | Stairs, once |
| Blanket | 2 by 2 | Cold, wind |
| Tea | 2 tall | Cold or stairs, once |
| Rope | 2 wide | A gap, stairs |
| Teddy | 3 in a corner | The dark |
| Radio | 2 wide | The dark, stairs |

The pack has eight to eleven squares of twelve. Nothing can be turned.

## Twelve of them

[Tonight's lost Navi](four-jobs.md#the-navi-who-is-lost-tonight), each with something
that turns the packing around.

| Who | What's different |
| --- | --- |
| Left a warning sign for himself | Walks the first two places twice, and the cake is gone by then. One ball of yarn and he sees where he's been |
| His operator fell asleep | The umbrella goes FWUMP and the radio is a radio. Neither is any good to him |
| A year late with a present | It's in the pack already, four squares of twelve. It can be moved, but it stays |
| A kid's map | One place is a dragon. It's a drawing. He asks for help with it all the same |
| Are we there yet? | Eats everything before the first step. With a comic he waits |
| Only wanted to sit down | A chair is good for any place, once. It's three squares |
| Photographer | Her flash is lamp enough, and she needs both hands in the wind |
| Just one more | Never leaves a find. With no room he throws out the biggest thing he has |
| The two brothers | Both of them walk, one pack. Cake or tea for one is none |
| Sings when she's scared | The dark is no trouble. At the top her throat is dry and only tea helps |
| HeelNavi | Says the opposite of what he means, and a teddy keeps him warm |
| Tour guide | First stop, first thing out. The order counts, so each thing in the pack shows its number |

If Roll had them on the phone on 1, or Mick's Navi got them out of hiding, they say so. Once
they've walked home by themselves [they tell GutsMan about it](four-jobs.md#the-navi-who-is-lost-tonight)
when he finds them a few layers up.

## Every pack was tried

`duty_tab_rules.c` has one walk, and the scene and a solver both use it. The solver tries all 64
sets of the shelf's things, or 128 with a seventh. A layer only gets a deal where

- two or three packs are good: nobody sits down, two finds or more, nothing in it that could stay behind,
- the obvious pack, one thing for each place, isn't one of them,
- the whole shelf doesn't fit.

Over 300 layers for each traveller:

| Traveller | Good packs | The obvious one: sits, finds | A random pack gets home | ... without a sit |
| --- | --- | --- | --- | --- |
| Warning sign | 2.5 | 0.6, 1.4 | 84% | 21% |
| Operator asleep | 2.3 | 0.8, 2.0 | 90% | 19% |
| Late present | 2.2 | 0.9, 0.9 | 98% | 16% |
| Kid's map | 2.6 | 0.4, 1.4 | 99% | 35% |
| Are we there yet? | 2.4 | 1.0, 2.2 | 91% | 21% |
| Wanted to sit | 2.5 | 0.4, 0.7 | 98% | 23% |
| Photographer | 2.4 | 0.6, 1.5 | 99% | 29% |
| Just one more | 2.7 | 1.1, 3.0 | 98% | 18% |
| Two brothers | 2.4 | 0.5, 1.3 | 93% | 29% |
| Sings | 2.5 | 1.1, 1.8 | 95% | 17% |
| HeelNavi | 2.5 | 0.5, 1.2 | 99% | 36% |
| Tour guide | 2.4 | 0.9, 2.4 | 85% | 2% |

`tests/test_duty_tab.c` holds each of them to it.

## What it's worth

The pack comes back up with what they found, from further down than any dealer gets. Every find is
[a good chip](four-jobs.md#what-they-give-and-for-how-much) to choose from, up to three, in a code
the folder can use. The first one hits hard, the second one helps. MegaMan buys one of them, and the
Zenny fills the next pack. The same layer has the same three.

| The walk | Price against a dealer's |
| --- | --- |
| Sat down twice | The same |
| Once | A seventh off |
| Never | A third off |

A purse too light still sees the walk and hears "Next time!", and the finds stay with Tab's Navi for as
long as the layer lasts. B on the finds leaves them there as well. If GutsMan has to go, or nothing
came back, a BugFrag was in the lid.

## Music

BN6's Green Town while the pack is open. Once it's on its way down, "Hope" from BN5 or BN4 if the
player has one of them, else BN6's Good Times, and the win's jingle as the finds come up.

## What it isn't

Not [Rush Order](../netcafe.md#what-they-play). There you pack what's on the slip, against
a clock. Here nobody gives you a list, no picture shows what's needed before they've had to sit down
without it, and nothing hurries.
