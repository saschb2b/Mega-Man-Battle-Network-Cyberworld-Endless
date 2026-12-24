---
type: Feature
title: "12. Lan's mother"
description: "Lan's mother in his house (`src/world/mom.c`, `src/director/home_mom.c`): her chores at each hour of the run's day, how she and Lan keep out of each other's way, what she says asked and unasked, the night his father is home for dinner, with a fifth plate and later a sixth, the one morning he has made breakfast, and her husband's keynote, which she was at."
tags: [world, home, voice, town]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T22:45:00Z }
sources:
  - id: owner
    resource: "The owner's words in the project's session of 23 December 2026: \"she should probably also develop a behavior. maybe in the house. doing mom stuff. feeling like a living character\", and \"at least that she isn't clueless\" on the keynote"
    title: "Lan's mother, asked for"
    author: human:saschb2b
  - resource: src/world/mom.c
  - resource: src/director/home_mom.c
  - resource: src/director/mom_words.c
  - resource: docs/research/lans-mother.md
---

# 12. Lan's mother

Lan's house used to be empty. Now his mother lives in it. She has things to
do at every hour of the run's day and walks from one to the next, whether
he watches or not. The chores are the ones
[BN6 gives her](../../research/lans-mother.md): she cooks, washes up, does
the laundry and the shopping, and waits for a husband who is at the lab.

Nobody has to talk to her. She heals nothing, sells nothing and rewards
nothing, which is what [home's design](design.md#what-must-not-move-home)
asks of the town. What a player gets is somebody at home.

## Her day

The hour is the act's ([time of day](time-of-day.md)). As Lan comes in she
has been at something for a while. Come in twice and it is something else.

| Hour | What she goes round |
| --- | --- |
| Morning | The dishes at the sink, the weather at the garden's door, her plant, dusting the TV |
| Afternoon | The shopping list at the fridge, the shoe rack, her own picture, which won't hang straight, the TV |
| Evening | The stove, the counter, the front door in case it is her husband, the fridge |
| Night | [Dinner](#the-night-he-is-home), behind the counter |
| One morning | The dishes and the garden's door. [He is at the stove](#the-morning-he-is-home) |

BN6 drew her standing and walking and nothing else. So her hands are her
steps: at the stove she shifts between pan and oven, along the TV she
sidles with her face to it, before her picture she steps back, looks, and
steps up again. A chore is a line in a table (`chores`), a corner of the
floor and a few such steps with their pauses.

She walks at 8 sixteenths of a unit a frame, her own pace in a scene of
BN6's, and shuffles at 5.

## In each other's way

A mother who walks through her son, or pins him to the fridge, is worse
than none. The floor is a graph of corners clear of the furniture
(`floors`), and she takes the shortest way over the parts Lan is not on.

- He stands in front of her: she stops 14 units off and looks at him.
  After a second and a half she finds a way round. Where there is none she
  goes for something else, and shut into the kitchen she does the dishes
  again.
- She looks up when he comes in, and now and then when he passes close.
- Walking she is as narrow as BN6's own walkers. Standing she is twice as
  wide, so that A reaches her from any side, and Lan still gets past her
  beside the stove and beside the counter.
- She is never put down where he stands: a run continued by the fridge
  finds her at the shoe rack.

At the front door it is the other way about. Come home from the town in the
evening and she is on her way to the door, thinking it is her husband. In
the afternoon it is the shoes. She stops before Lan and waits there for six
seconds, long enough to be spoken to.

## What she says

**Asked,** she says what is on her mind about the run and what she is at,
by turns. On her mind is the guardian who fell ("That's nice! Did you
eat?"), the last run, or her husband's speech, and before any of them what
[the base camp's story](../../game/base-camp.md#what-is-heard-at-home) let
her hear: Lan shouted out of bed, a call in the evening, a dinner nobody
came to. After all of them comes one small thing she wonders about: a letter
that went to their old house, the plant Lan waters every hour because she
never said when to stop, or that he was up at six and could [take a
nap](../../game/dream-land.md). Three times, once each, it's about [what they can't put a
name to](../../game/unknown.md#whats-said-in-between) at the lab, and she has an
answer each time. With the third a letter comes to the right house, and none goes to
the old one after it. Each chore has two lines,
and which comes first goes by the dives so far. In December there is a cake
in the oven. She never knows more than a mother at home would: a name, that
he was on the news, that her umbrella is gone. The owner took the picture
she painted for a duck, so Lan does too.

**Unasked,** she speaks up for four things, and never in the
[week's dive](../../online/shared-dive.md), whose clock runs:

| When | How often |
| --- | --- |
| Lan has read BN6's own words on the fridge, and she is well away from it. She has heard him | once a visit |
| He has read those on the pan | once a visit |
| He has run about the house for six seconds | once a session |
| Her husband's keynote, or dinner: she calls up the stairs, his name drawn out | once a visit, till he has come |

The words are in `src/director/mom_words.c`, her voice in
[the guide](../../voice/rules.md#mom).

## The night he is home

"Did we miss someone?" was the owner's question. Lan's father, who in BN6
is hardly ever there. He makes it home once a run, for dinner on the night
before the Nest. She calls Lan down, he stands at the bar where BN6 stands
him, and there is a fourth plate. It is for MegaMan. BN6 has both parents
know [who he is](../../research/lans-mother.md#what-she-knows), and the
game says no more about it than that. Whoever is told the story has just
seen him [leave the lab](../../game/base-camp.md#what-is-heard-at-home)
for it.

The first such night is the same for everybody. Later ones differ, and in
December he came for the cake. The first after [the other MegaMan has come
home](../../game/both-of-them.md#a-fifth-plate) has five plates, and one after [that
morning](#the-morning-he-is-home) six. Asked again, she has a word for the two who
leave in the morning, and he would like to measure his dinner.

## The morning he is home

Once in the story he gets home for the breakfast he [owed
them](../../game/unknown.md#is-it-breakfast), and makes it. The scene ends in this
kitchen: Lan on the stool, Dad at the stove, the pan smoking. It borrows her and
him from the house as they are and brings a Lan of its own
(`mom_scene_set`), since the player's stands where the scene began. Lan's room
comes next, by day, and whoever goes down finds the two of them still there.
She had two of the eggs. He asks how they were.

## Her husband's keynote

She was there. In [SciLab's keynote](../../game/keynote.md) it is she who
tells him from the front row that it is evening, not morning, and
"homework", which Dad says to his son before the whole hall, was her idea.

Until the mail comes she tells how he practiced it for a week before the
bathroom mirror.
Once Lan has watched it and is in his room again, she calls him down. She
stands before the TV, which has recorded it, comes to meet him at the
stairs, and they talk it over. That is once in a profile
(`Profile.mom`). From then on it is on again every evening, while she
cooks. The tape is the [living room
TV's](town-remembers.md#what-the-tv-recorded).

Left unwatched, she asks. Skipped, she tells of it all the same, and the
TV has nothing to show.

## In the code

`mom.c` has the two bodies: BN6's own characters as BN6's NPCs, a script
that loops with a frame's pause, and the engine writing her width, her
animation and her place into the loop between frames, with
`emu_write_data` ([The PSP and the DS](../../engine/emulation/psp-and-ds.md)).
A at her or at him sets one of [two flags](../../engine/emulation/layer.md)
and nothing else. `home_mom.c` sees the flag, picks the words at that
moment and starts the talk. So her lines can name what she is doing now.

What a visit has said (`V`) goes with the act, so Lan back from a [trip to
an older area](going-back.md) does not hear it all again. The profile keeps
a bit for each thing said once (`Profile.mom`): told of the keynote, dined with him,
the fifth plate and the sixth, three about what nobody has a name for, and the nap.

The state says `mom fridge busy at 72 -62`, `momasked`, `dad home` and
`tv keynote` ([Scenarios](../../devtools/scenarios.md)). A new chore needs
its corner, its steps, its two lines and its hour, and a look at the whole
picture: her face counts only where the counter does not hide it.

## Checked on 23 December 2026

Twelve scenarios (`tests/scenarios/home_mom.py`): every hour's round with
each place, asked twice, Lan in her way in the kitchen, in the hall and
before the TV, the front door, running, the fridge and the pan, two
dinners in two runs, the keynote watched and skipped, a run continued
beside the fridge. Every place, the table and the keynote's talk by eye on
whole 240 by 160 frames, in December too.

Not on a device yet, and not with a Japanese cartridge.
