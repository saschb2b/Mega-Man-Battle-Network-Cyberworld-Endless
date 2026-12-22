---
type: Design
title: "The way home"
description: "Glide's job: a few signs for this layer's own forks, a group of lost Navis with a habit of their own, and everybody home by the way you pointed out."
tags: [game, design, events, friends, puzzle, map]
status: draft
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T20:45:00Z }
sources:
  - resource: "Owner's requests of 21 and 22 December 2026, quoted in four-jobs.md"
    author: human:saschb2b
  - resource: "docs/game/last-one-back.md, Yai and Glide find out where the signs went wrong"
    title: "Two signs that point opposite ways home"
  - resource: "src/director/duty_glide.c, duty_glide_map.c, duty_glide_walk.c, duty_glide_draw.c, duty_glide_words.c, duty_glide_after.c and tests/scenarios/duty_glide.py"
    title: "The map, the walk, the picture, the words and what stays"
---

# The way home

What [the four jobs](four-jobs.md) share is on its own page.

Dad's directions led three Navis in circles, so [Yai and Glide check the
way home](../last-one-back.md#yai-and-glide-find-out-where-the-signs-went-wrong).
Yai has the map. Glide has the signs. There are never enough signs.

The feeling: planning something carefully, then watching people do what
people do. Laugh, move one sign, and see all of them come home.

## The picture

Yai's map of this very layer, the real one MegaMan is standing on, drawn in the
[PET's own look](../../engine/ui.md) and in the layer's own colors. The entrance
is HOME. Somewhere down the lanes a little group of Navis waits, on their own
feet and in their own colors. Every fork is a round spot where a sign can stand. Glide
waits in the emptier corner at the foot with the signs that are left, and they are what he
holds, not a number. Yai has the emptier corner at the top and says what she thinks of it.

She shows their home first, then where they are. A map larger than the
screen goes along with the cursor and then with them, with room for heads at the top
and for the keys at the foot. Whoever speaks gets a bubble where it hides the
least: no fork, no sign, not the cursor, not Yai.

## A round

1. **Plan.** The pad hops from fork to fork, always to the nearest one that way. A
   puts up a sign, and it flies there from Glide's hands. It already points home the short
   way, which is often not what this group needs. A turns it, B takes it down, and the lane it sends
   them down lights up in gold. Nothing hurries. Green Town plays.
2. **Send them.** START, or A on the group. Glide says so once if he still has a sign. They
   set off in a row and Castillo starts (The Expo in a test set without BN4). At a sign they stop and read it, at a fork without one
   they do what they always do. Holding A hurries them.
3. **Everybody home?** Each one who arrives is counted in, they hop, and Yai's marks
   pop up all over her map. Or somebody runs into a dead end, walks in circles or
   sits down. They say what they think of that, Yai says what she thinks of that, Glide notes
   it down, and they run back. The signs stay as they were and their footprints
   show where they went. You change something. Up to three walks.

On the last walk Yai points at a fork that helps. After it GutsMan beams in and takes them all
home at once.

There are fewer signs than forks. So the question isn't which way is home, that's
easy to see. It's where these particular Navis need telling.

## Every group has a habit

What they do at a fork without a sign, or with one, is the puzzle. They
say so themselves in one line, before they start and for as long as you plan.
`friendship.duty` remembers who came last, and the next one after them comes.

| Group | At a fork |
| --- | --- |
| Almost there since breakfast | Straight on, unless a sign says otherwise |
| The two brothers | Always right. "I'm right!" "No,I'M right!" |
| The kid's map | They hold signs upside down, so each one sends them the opposite way |
| Just one more | Off to anything shiny at the end of a lane they can see from there, then back and on |
| The singer | Always left. "Exit,stage left!" |
| The sign guy | Reads every second sign. He's been fooled before |
| Four sore feet | Straight on, and they sit down where the way gets much longer than the shortest one |
| Sleepwalker | Walks on past any sign as long as it goes straight on. Only a wall wakes him up enough to read |
| The parcel | To its address first, then home. The same signs both times |
| The HeelNavis | Anywhere but where the sign points |
| Two photographers | The same as "Just one more", and they are never done either |
| The tour | Five guests. One stays behind at each fork without a sign |

## On this layer, with this map

`duty_glide_map.c` reads the floor MegaMan can walk to from the arrival, without what
is locked away or secret, and makes lanes and spots of it. `duty_glide_walk.c` lets a group walk. The solver
tries its signs with that very walk, so what the player watches is what the puzzle was made for.
All of it comes from the layer's seed: the same puzzle after a CONTINUE.

A round is never solved by doing nothing, and one that the first idea solves (a sign on each of the
first forks, pointing home) counts for less. Where a layer has no good question for a group the
next one comes. Where it has none for any of them Yai tests him on yesterday's map, one of three, and
says so afterwards. "That was yesterday's map,sir." "WHAT!?"

Measured over 300 layers each of floors 4 and 13: 86% and 98% of them have a
good round of their own, half of them for six habits or more. On the other 41 and 7 it's yesterday's map, and
no sign stays there. Nobody gets home without a sign, every answer the
solver found brings everybody home, and of all the ways to put the signs up 6% work on floor 4 and 2% on floor 13.
Three made-up players walked them all. One does nothing and never gets anybody home. One sees the answer and needs one walk.
One starts with the first idea, now and then sees the answer and otherwise moves one sign after a walk: half
of the rounds in one walk, a quarter in two, and one in eight not at all.

## Afterwards

Whoever got home stands beside Glide on the layer, still talking about it, until all of them leave.
The signs stay. Walk on, and at that fork there's your own signpost with
your own arrow, pointing home. Whoever put it there knows what it means.

`own` in `friendship.duty` holds the act they were in, the group, the signs and what the marks are worth, so
a CONTINUE puts them all back. Another run or act has nothing of it.

## What it's worth

Yai marks [this act's Mystery Data](four-jobs.md#what-they-give-and-for-how-much) on MegaMan's map:
the layer they're on and the next two. Everybody home on the first walk, and
she writes what's inside beside each of them (`director_map_finds.c`). It costs a minute of thought and saves a lot
of walking.

She marks only what lies on the open floor. A red one and the end of an
[invisible path](../../world/level-design/invisible-paths.md) stay out, since that's a trap to weigh and a
[rumor](../meta/rumors.md) to follow. A purple one still needs its key,
and nothing in any of them changes. There's nothing to pick, so Mr.Prog's Dive Gift stays as it is.

Three walks and somebody's still out there? Yai marks
this layer's anyway, "Everybody makes mistakes. Glide made two."

## Next time

Glide starts with the last one: "Everybody home on the first try!" "It took us a few tries last time!" or
GutsMan, or that MegaMan was in a hurry. At the café and in town the two of them
have a word about it as well.

## What changed from the plan

- The photographer who made the ones behind him walk past the signs, the hero behind the HeelNavi and
  Glide testing his own signs needed two kinds of walk at once, and nobody could tell from watching. The singer, the sore feet and the photographers came
  instead.
- The tour is five and not twelve. Twelve on a map this small are one blob.
- A walk that ends in a wall ends there. Turning back on their own made them find home by accident.
