---
type: Design
title: "The rescue pack"
description: "The job of Tab's Navi: somebody deep down can't take another step. Turn everything they need until it fits the box, mind the stickers, and Lan's Beat flies it over."
tags: [game, design, events, friends, puzzle, economy]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T00:50:00Z }
sources:
  - resource: "Owner's rework of 23 December 2026: no side-scroller, a packing puzzle with odd shapes that turn, things that can't lie next to each other, something only Lan can put in, and then it flies by itself"
    author: human:saschb2b
  - resource: "Owner's choice of 22 December 2026 for Tab's job: send down a rescue pack"
    author: human:saschb2b
  - resource: "docs/game/last-one-back.md, Tab and his Navi send a pack down"
    title: "A slice of cake or a note, and what became of it"
  - resource: "src/director/duty_tab_rules.c, tests/test_duty_tab.c"
    title: "The stickers, the solver and the check of every box"
---

# The rescue pack

What [the four jobs](four-jobs.md) share is on its own page.

Some of the lost Navis can't walk another step, too deep down for anybody to carry them. Dad asks
Tab what he does when a customer can't come to the shop. ["We deliver!"](../last-one-back.md#tab-and-his-navi-send-a-pack-down)
Only one Navi knows how to send a thing to somebody who doesn't know where they are, and he only
listens to Lan.

The feeling: packing a suitcase for somebody you worry about. It never fits, then you turn one
thing round and all of it does.

## The picture

Tab's counter. Behind it stand MegaMan and Tab's Navi, at the left somebody is on the phone, at the
right are three places for what comes back. The box stands open in the middle and everything they
need lies around it, each thing in a carton of its own shape. Under the box a plate says what the
thing in hand is called and what it puts up with.

## One box

1. **They call.** Who they are and what's wrong with them. "I only sat down for a minute."
   "...That was on Tuesday." Tab's Navi throws everything over the counter, one thing after the other.
2. **Pack.** The pad hops from thing to thing and A picks one up. It's over the box then, moves by the
   square and turns with L and R. A puts it in, B puts it back. It always goes in: whatever was in the way
   hops back onto the counter. While the pad rests on a thing they say why they want it.
3. **It fits.** The last thing goes in, everything in the box gives a jump, and one square is
   left. It has a light in it.
4. **Only Lan.** "Jack in! Beat,Execute!!" His program drops into that square, and out comes Beat, the bird
   from BN6's NaviCust. The lid closes. He takes the box by its handle, flaps until his feathers fly, and
   it comes off the counter.
5. **It flies by itself.** The picture goes up with him to Green Area, the Graveyard or the Undernet, another
   one for each call. Somebody sits on the floor. Beat puts the box down beside them, it opens, and everything
   that was packed jumps up once to be seen. They get up, swing the box on their back and run after him.
6. **He comes back** with a chip in his claws, and the phone rings again.

Up to three calls. B at the ringing phone ends the job with the boxes that got there, and everybody who
got one has sent a picture for the counter. B twice in the middle of a box leaves too. With none sent he
can be asked again, and finds the same boxes.

Nothing hurries. There's no clock and no way to lose, only a box that isn't full yet.

## What they put up with

The stickers are the ones on any parcel, and the plate says them in the same words.

| Sticker | The plate | On |
| --- | --- | --- |
| Flame | KEEP HOT | Tea, soup, pancakes |
| Snowflake | KEEP COLD | Ice pop, cooler |
| Tape round the rim | DO NOT STACK | Goldfish, cake, flower, camera, present |
| Green arrows | THIS WAY UP | Goldfish, cake, flower, lamp, sign, present |

What says this way up can't be turned. Hot and cold can't touch along an edge. Corner to corner is fine.
Beat's square lies between any two of them and on top of anything.

Something that can't lie like that goes in all the same. It trembles, a red mark hops where the two
meet, and whoever is on the phone minds. "You're squashing the cake!!" The plate blinks with
the rule. Nothing is lost by it, and the box isn't done until nobody minds.

## Stuck

After 45 seconds Tab's Navi has an idea, and every 25 after that. SELECT and he puts one thing where it
goes. He looks for the way that has the most right already, so he builds on the player's box and
doesn't start his own. Of two that are the same, like the brothers' cakes, either will do for him.

## Twelve of them

[Tonight's lost Navi](four-jobs.md#the-navi-who-is-lost-tonight) calls first, then two of the others who
aren't home yet. Each wants one thing nobody else would, and some change the puzzle.

| Who | What's different |
| --- | --- |
| Left a warning sign for himself | The sign goes in. It says which way is up |
| His operator fell asleep | Slippers, so nobody hears him |
| A year late with a present | It's in the box already, four squares. It stays, and nothing goes on top |
| A kid's map | A compass, for the dragon |
| Are we there yet? | A comic he hasn't read |
| Only wanted to sit down | A whole chair |
| Photographer | Her camera is glass |
| Just one more | It's all in, one square is empty, and then he asks for one more |
| The two brothers | Two cakes, nothing on top of either, and two of them sit there |
| Sings when she's scared | Tea, and it's hot |
| HeelNavi | A teddy nobody may see. KEEP HIDDEN: something has to lie on it |
| Tour guide | His flag |

If Roll had them on the phone on 1, or Mick's Navi got them out of hiding, they say so. After the box
they walk on by themselves, and [they tell GutsMan about it](four-jobs.md#the-navi-who-is-lost-tonight)
when he finds them a few layers up.

## Every box can be packed

`duty_tab_rules.c` picks things until they fill the box to the last square, then a solver finds every way
they go in. A box is only used if it has the right number of ways, and more of them without the
stickers. Over 300 layers for each of the twelve:

| Box | Things | Ways to pack it | ... if there were no stickers |
| --- | --- | --- | --- |
| 4 by 3 | 4 | 5.7 | 18 |
| 4 by 4 | 5 | 3.8 | 13 |
| 5 by 4 | 6 | 2.4 | 41 |
| 6 by 4 | 7 | 2.0 | 75 |

The first job has the first three sizes. The second starts with 4 by 4, and from the third on the last box
is 6 by 4. `tests/test_duty_tab.c` holds every size of every one of them to it, and counts some of
the small ones the slow way.

## What it's worth

Beat never comes back with empty claws. Every box sent is [a good chip](four-jobs.md#what-they-give-and-for-how-much)
more to choose from, in a code the folder can use. The first one attacks, the second one helps, the third
attacks again. Each is the most [useful](../progression/chip-worth.md) of three. MegaMan buys one of them,
and the Zenny fills the next box. The same layer has the same three.

| Boxes | Chips to choose from | Price against a dealer's |
| --- | --- | --- |
| 1 | 1 | The same |
| 2 | 2 | A seventh off |
| 3 | 3 | A third off |

With a purse too light the chips stay with Tab's Navi for as long as the layer lasts. B on the
pick leaves them there as well.

## Music

BN6's Green Town. It starts with its lead, its bass and a pad. The drums come in as the box fills up, then the
second voice, and with everything in all of the song is there until Beat is back. The win's jingle comes at the end.

## What it isn't

Not [Rush Order](../netcafe.md#what-they-play). There you match a slip against a clock. Not the
NaviCust either: nothing here has a color or a command line, and the box has to be full.

## What it was first

A bag with little room, and then you watched somebody walk home in a picture cut open like a doll's
house, with what you had packed or without. The owner on 23 December 2026: "That game looks honestly
the least good. Why is it a side scroller?" The walk took longer than the packing, and nothing in it was
the player's to do.
