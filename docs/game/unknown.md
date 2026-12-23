---
type: Design
title: "Unknown"
description: "What's built of the caller nobody knows, once the other MegaMan is home: what Dad told a new helper the night it began, a wall of everywhere MegaMan has ever been, a light that climbs from layer 34 to 12, and what it says on the way down."
tags: [game, design, story]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T21:55:00Z }
sources:
  - resource: docs/game/unknown-caller.md
    title: "The whole story, which every scene here is checked against"
  - resource: "Owner's answers of 23 December 2026: its name comes from the world of coding and is Unknown, Lan is in the lab only in scenes for now, and the page that says what it is may be public"
    author: human:saschb2b
  - resource: "Owner's call of 23 December 2026 on a picture of what Dad typed: the text ran over the blue page's edge"
    author: human:saschb2b
  - resource: "Owner's call of 23 December 2026 on the same page: numbered lines and a .BAT name are only a script, and it has to read as somebody telling an AI what to do"
    author: human:saschb2b
  - resource: "src/director/camp_unknown.c, camp_album.c, layer_story.c, call_words.c, src/core/story.c and tests/scenarios/unknown_caller.py"
    title: "The scenes, the picture book, the calls, how far a profile is and what is checked"
---

# Unknown

A PET says UNKNOWN when it can't tell who's calling. From the day
[the other MegaMan](both-of-them.md) lives at the lab it says so more often.

This page is what's built of that caller. Who it is and what becomes of it
is in [the whole story](unknown-caller.md), so read that one second if you
still want to be surprised.

## A step a dive

There are three evenings at the lab. A dive has one of them at most, on a way
home, or after the run for whoever is deleted before the first act is won.
They start once the other MegaMan has rung for the first time.

| Evening | Waits for | What is seen | What they make of it |
| --- | --- | --- | --- |
| **[What he told it](#what-he-told-it)** | His first call | The game's first picture again, the minute before the ground shook, and this time we stand behind Dad. He tells a new helper what he wants, in plain words, and stops in the middle of a sentence. The small light on his page gets up and hops off it | Somebody took it. "It took yours,too!?" Then who keeps starting the backup? |
| **[Everywhere we've ever been](#the-picture-book)** | [Lan's thanks for the Mr.Prog](base-camp.md#the-mrprog-on-layer-1) | The wall is a picture book, an area a page and the sunny ones on top. One page is grey and shows no place at all. Lan thanks his dad for the gift, and Dad never sent it | It's bait. "...What kind of bait patches you up?" |
| **It comes up** | Lan's word with his dad, below | The light climbs and a number runs with it, from 34 to 12. The phone on the wall rings, and out of it comes what the man shouted after his Navi that first night | It wants the second MegaMan. "...I'll go back. It'll stop." |

They're wrong each time, and the picture is right each time. We see the light
hop off the page. Nobody at the lab did.

The first evening ends on the wall printing BACKUP STARTED BY, and then the
one word it has for such cases. That line has been open since the first
endless loss, when the backup was running before anybody had touched a key.

### What he told it

The page is a talk. A small yellow light sits in a frame, the field for
its name is empty, and a box asks to be told what to do. It says LISTENING.

> Please watch over MegaMan.\
> If he's lost,bring him home.\
> When he's home,

It nods after the first two, with one soft key, and it says THINKING... as
he starts on the third. There he turns to the woman: "...Five more
minutes." While he's talking the page says STARTED. The light jumps out of
its frame, comes down beside his last word, looks for more, and is gone. The
sentence stays open, the mark blinking behind the comma.

It was four numbered lines in capitals at first, with a file's name over
them. That's a script, and a script does what it says. This one understands
you, so what goes wrong is what goes wrong between people. He hadn't
finished, and it was too eager to wait.

### The picture book

The pages come out of the player's own three games: ACDC Area from BN5 and
the park from BN4 are on it because MegaMan has been there, and so are the
Undernet and Nebula, at the bottom. `camp_album.c` makes one after the other
while the scene runs, each at a quarter of its size and turned to the part
that shows most of its paths. A page is laid down as soon as it's done, so
the wall fills the way somebody would fill it.

The grey one is all the others on top of each other with the colour taken
out. It's laid last and without a sound, and it lies somewhere else each time
a box has closed. "...That's not from MY log," says MegaMan, and nobody
answers him. [Nobody will](unknown-caller.md#what-nobody-knows).

### No face

On a layer it fools them with MegaMan's voice, so the box has [his face on
violet](both-of-them.md#the-voice). On the lab's phone it has none. The frame
stays dark, and a small yellow light moves about in it
(`echo_face_light` in `echo_field.c`).

## On the way down

It calls as MegaMan lands on an act's last layer. That's the one with
nothing else to say: the act's card and what the older Net is belong to the
first layer, [Chaud's call](rival.md#the-duel) to the second. Each call comes
once a profile, and never where [the last run was
lost](both-of-them.md#the-voice), which has a call of its own.

The first one is what MegaMan shouted on the first morning, word for word.

> **The voice** · Lan! Wake up! It's your dad!
>
> **Lan** · I'M UP!! ...Huh?
>
> **MegaMan** · ...I didn't say that.
>
> **MegaMan, the other** · Me neither. I'm at the lab.
>
> **Lan** · Then who's calling!?
>
> **MegaMan** · ...It just says UNKNOWN.

Whoever has already had it call from the layer of their loss knows the last
two boxes, so they get "It says UNKNOWN again..." and "...Still not me."
Whoever has met [Bass](bosses/super-bosses.md) hears that he never sounds
that happy.

The second comes a dive or more later. It's what MegaMan told his dad on the
phone the night the short net was won.

> **The voice** · Hi,Dad! Your dinner's getting cold!
>
> **MegaMan** · That's what I said on the phone!
>
> **Lan** · Why's it telling US that?
>
> **MegaMan, the other** · ...It's not talking to us.

It only ever says what somebody has said before. A test holds it to that.

## What's said in between

| Who | When | What |
| --- | --- | --- |
| Dad, as a run begins | It has called, and the picture book has been seen | He'd promised to say so next time. "You said you'd SAY so!" "I didn't want to scare you." "...That's what scares me." |
| Lan's mother | After the picture book | "Mom? What copies everything it sees?" "You did. When you were two." |
| ... | After it has come up | Lan rang her and asked when she'd be home. He didn't. "I asked if you'd washed your hands. You said yes right away." |
| AsterLand's SubChip seller | Between the first evening and the second | "There's a copy of my shop down there!?" "With ME in it!?" "...Is it busy?" |
| MegaMan, at the Nest | After the picture book, once | "What growls down there?" "...The page I keep at the bottom." Whoever has fought the beast asks why it's always at the bottom |
| Dad, as the Cybeast stirs | From the first evening on | "It's awake! Put it back to sleep!" Until then he thought the beast copied everything |

## What it leaves alone

No price, reward, rule or seed. The week's net and a typed seed have none of
it, as they have none of the [other scenes](base-camp.md#who-sees-it-and-who-sees-it-again).
The night before a Nest belongs to dinner, so no evening falls on it. Where a
dive has one of these evenings and one of [his calls](both-of-them.md#he-rings)
to tell, the call waits for the next way home.

START ends each of the evenings, and a quit halfway starts it over.

## Built and checked

`camp_unknown.c` holds the three evenings as lists of beats, as
[the other scenes](base-camp.md#built-and-checked) are, and `camp_words.c` has
their words. `layer_story.c` says which call a layer has, `call_words.c` what
it is. How far a profile is told is asked in `src/core/story.h`, so that the
people in town and the Net's own lines can go by it.

`--dev story=18`, `19` and `20` rehearse the evenings from `--scene town`.
`storytold=` and `storynoted=` put a run wherever a call needs it
([the switches](../devtools/dev-menu.md#the-storys-scenes)).

`tests/scenarios/unknown_caller.py` plays the three evenings over three
dives with his calls between them, the one after an early deletion, both
calls on the way with a run after each that has none, the Nest's words and
Lan's mother. `tests/test_core.c` checks that what Dad writes fits its page,
that his last sentence has no end, and that the voice has said nothing new.

## What comes next

It has stopped at 12 as the picture goes dark. [The whole story](unknown-caller.md#still-to-build)
says who's waiting at the end of the next act.
