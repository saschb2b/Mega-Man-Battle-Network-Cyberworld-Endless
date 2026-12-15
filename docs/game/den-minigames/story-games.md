---
type: Design
title: "Manor Lights, Castle Cut and School Call"
description: "The story settings, controls, scores and replay rules for Haunted Candle, Swordy and Piranha in the Virus Den."
tags: [game, design, viruses, minigames]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-15T15:46:25Z }
sources:
  - id: direction
    resource: "Owner discussion, 15 December 2026"
    title: "Complete the first five games with challenges from the stories of BN4, BN5 and BN6"
  - id: play
    resource: "src/director/den_story.c, src/director/den_story_draw.c, tests/scenarios/den_games.py"
    title: "The three rounds and their playthroughs"
  - id: setting
    resource: "docs/research/sources.md"
    title: "Story settings checked in the guides and attacks observed in Gregar"
---

# Manor Lights, Castle Cut and School Call

These games complete the first five at the owner's request. On the way
home from a Guardian a player can have a quiet visit or take on a
challenge. Put that choice on the resident's card and beside the resident
on the lawn. The [first two games](games.md) ask for timing and aim.
Here the player has time to think through a puzzle, just a moment to
choose between two cuts, or as long as they need to recall a signal.

The [story references](../../research/sources.md#story-settings-for-the-den)
explain the associations. The challenges are original to this den.
All three use the player's BN6 art and the learned form. The other
cartridges are optional. The [garden music](games.md#sound-in-the-garden)
continues under the action. Each challenge has its own sound cues
with a visible counterpart. None needs a recording in the Jukebox.

## Manor Lights

Haunted Candle gets the vampire house at Castillo. A wall of arched
windows sits above Graveyard mist. A closed window has a crossbar.
An open one shines gold with a moving blue flame. The four corners
and the bright frames show exactly what will change.

Move the square in either axis. Casting inverts four windows, so the
corners of overlapping casts can go dark again. The candles below the
host count down the eight casts. The cursor clicks, a charge starts
the bow and the fire sound lands with the flip at tick 16. The last
cast plays through before the round ends. No clock runs while thinking.

Start from sixteen lights and undo three distinct squares on the first
wall. Start with four to six on later walls. The first window touched
by each square is unique in reading order. If two solutions differed,
their first differing square would leave its first window wrong.
Each puzzle therefore has one shortest set of casts, in any order.
Toggling the same square twice repairs a mistake at a cost of two casts.

Each lit window earns ten points at the end. Lighting them all adds
80, less ten per extra cast above that wall's minimum. Every wall
can earn 240. The finished wall stays in sight beside the score.

## Castle Cut

At Gargoyle Castle, Swordy practices under a gate against moving
clouds. The near post belongs to both reaches. Up sweeps the three
posts in the column. Right reaches the distant post across the row.
Show both directions by the rack until a choice commits the blade.
On the first rack the player can study the reach indefinitely.

One swing per rack. The blade lifts on input and cuts on tick 12
with the sword sound. Count the gems on contact at tick 16. The
first four racks teach the two reaches. The next three put gems in
both paths. In the last three a pair can share a post. The strip
below the gate burns down from 103 ticks on the second rack to 47
on the tenth. A missed rack runs out and advances on its own.

Every gem is worth ten. Taking the better group adds twice the length
of the current clean streak. Taking fewer keeps those gems and breaks
the streak, with a guard sound in place of the clean hit. Timeouts
also break it. The same 31 gems and 110 streak points are available
on every perfect route, for 420 in ten clean cuts.

## School Call

In Seaside Aquarium, four Piranhas face a shared target. Start the
demonstration when ready. Each fish thrusts forward in its turn, with
a gold frame and its own menu sound. The fish keep their compass
positions. Wait for the arrows and echo their directions in order.
A held direction counts once. Diagonals make no choice.

The first call has two notes. Add one after each successful reply,
up to seven. The time between signals falls from 40 to 25 ticks.
There is no reply timer. A full answer brings the four sights together
with the wave sound. Later calls can repeat a direction. The row of
lights shows progress. A miss shows the expected fish and costs one
of two hearts. The school demonstrates the same call again after the
first miss. The second miss or the last complete reply ends the round.

Ten points per correct note. Repeating the beginning of a call after
a mistake earns those notes only once. There are 27 notes for 270
points. Recovering from a miss can still earn the full score.

## What stays in the garden

Keep the [completion rule](design.md#the-owners-decisions). Each round
earns the host's play activity even at zero. High scores only change
the record. A flame, a blade and a sight join the two earlier keepsakes
at the pond. After a Guardian the invitation rotates through unlocked
hosts, skipping the active partner when another host is available.
Walking up or opening a card also works without ever floating the toy.

Each host keeps a [record and deal number](../../engine/saves.md).
Advance only at completion. Leaving early and coming back reveals
the same pattern. A replay, a new visit and a restart after a finish
all use the next pattern. The round never touches the run's random
stream, folder or battle timer. Check with
`python3 build.py scenarios den-games`. Include a walk-up, a held
input, contact, a low score, a record, a retry and a restart.
