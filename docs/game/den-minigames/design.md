---
type: Design
title: "Designing a Virus Den minigame"
description: "The owner's decisions on building a game around a resident, keeping the lawn quiet and separating care from mastery."
tags: [game, design, viruses, minigames]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-15T16:15:17Z }
sources:
  - id: direction
    resource: "Owner discussion, 15 December 2026"
    title: "Individual games, contextual controls and care for completing a round"
  - id: games
    resource: "src/director/den_game.c, src/director/den_game_draw.c, tests/scenarios/virus_partner.py"
    title: "The first two hosts and their playthroughs"
---

# Designing a Virus Den minigame

## The owner's decisions

A player comes home for company after a Guardian. Sometimes they want
to stay for one more try. Keep both visits possible. A visitor can pet
a resident, watch it doze, toss a toy or dance on the grass without a
clock starting. The [den](../virus-partner.md#playing-with-a-resident)
belongs to the return home. The challenge begins when the player picks
**Play**.

**Finishing a round counts as care, even at zero points.** Quitting
partway gives no credit. Playing again can improve the record. It is
still the same kind of care for this family until it evolves. Keep
rare finds and high scores optional. A player can grow a partner by
petting it and playing fetch, including a family with no game yet.
The [growth rules](../virus-partner.md#growing-up) also require spare
chips and a battle feat. A record changes none of those costs.

## Before building another game

Start with the virus in motion. Watch its windup, action and recovery
in the player's game. Pick the moment a player would like to control.
If its poses are unfamiliar, verify them and record the evidence in
the [ROM map](../../rom/virus-families.md). A new background, faster
clock or different number of hits alone leaves the same game underneath.

Write down these decisions with the pitch. Compare them with
[Gem Dig and Pond Rally](games.md), the [first three story games](story-games.md)
and [Tree Pinball, Lunch Rush and Buoy Hop](trips.md) before choosing
numbers. The first five cover timing, aim, a spatial puzzle, a quick
choice of reach and memory. The next three ask the player to anticipate
a rebound, manage heat across dishes and steer a jump.

A taller arena can follow the action. In Tree Pinball the ball draws
the view up the trunk. The camera leads the descent so the flippers
come back into view before the shell reaches them. Keep progress that
matters off screen visible at the edge. Test the fastest return as
well as the first launch.

| Question | What the answer should tell us |
| --- | --- |
| What does this virus do? | Name the native action, the tell and the visible consequence of the player's input. |
| Where does that make sense? | Pick terrain, light, framing and a prop that explain the action. Explain what moves in the scene. |
| What does the player decide? | Describe a good second of play. Which cue matters, what can the player do and what does a miss look like? |
| What will the player hear? | Name the music, what happens to it on entry and exit, and which sounds separate a tell, a commitment and the result. |
| How does the round change? | Give the player time to learn. Then change what they need to read, choose or anticipate. |
| What ends a round? | Pick an end that fits the activity and remains reachable after a mistake. Identify the first deliberate input and the last scoring event. |
| Why play again? | Name a personal goal and how the player will see their improvement. Explain how it differs from the nearest existing game. |

Try swapping the two hosts. Gunner's barrel explains lining up and
firing across water. Mettaur's pick explains listening for the impact
and digging deeper. If swapping the sprites still makes just as much
sense, revisit the action and the arena together. Reject a shared
three-success finish applied to every host.

## From lawn to game and back

- Keep spontaneous behaviour small. Let a nearby resident offer Play,
  with the same option on its card. The pond invitation is another way
  in. A player can visit a friend while keeping someone else on the
  call chip.
- Use a short transition into a dedicated full-screen scene. Choose
  the camera, scale, palette, rhythm and sounds for that action. Use
  existing ROM art and the learned form. Give the player a safe first
  look. The key that opened the game cannot also take the first turn.
- Follow [Keys in play](../../engine/ui.md#keys-in-play). Anchor legal
  directions to the actor. Put the live bound key by the relevant
  contact point. Use movement as well as colour. Keep prompt boxes
  off the playfield. An attack has to land before it can score.
- Freeze the garden, keep the game's clock and pattern local and leave
  the run's randomness alone. Draw from state. Advance it only on the
  update path. Let the player replay or return to the same spot,
  folder and partner. Guard against a held input on both sides.

## Music and effects

The owner wants the sound of the Mega Man games in the den, including
[evolution](../virus-partner.md#growing-up). Use the player's ROMs for
both music and effects. Leave original compositions and custom samples
out of these scenes. Use the existing music and effects volume settings.

Decide what the music should do across entry, replay and return. The
first two games [keep the garden song going](games.md#sound-in-the-garden).
That lets the pick and the barrel set different rhythms. Anchor each
sound to its event in the update, with a matching cue on screen. Check
that a held key, a skipped reveal or a replay cannot double the cue.
A game must work with an empty Jukebox. Background music grants no
recording or dance credit.

## Review a moving round

Watch whole 240x160 frames on a pad and a keyboard. Include the approach,
the opening, the two busiest moments, a miss, the result and the return.
Check the extremes of motion for clipped arrows, a key hiding its target
or a celebration crossing the score. Watch muted as well. If the
impact, next choice or result is hard to read, revise and play again.

Keep a [scenario](../../devtools/scenarios.md) for what the player did.
Cover a held key, a successful action, an early exit, a low score,
a record, replay and a restart. Confirm care on completion, a single
credit for this activity and no changes to the chosen call.
Document each new host in this folder and link it from
[the playable games](games.md) so the next pitch has something
concrete to compare against.
