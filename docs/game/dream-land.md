---
type: Design
title: "Dream Land"
description: "Lan's bed plays the story again: a nap at any hour of a run, a night sky with a figure of stars for each scene he has been told, Mettaurs to count them by, who it is that tells him, and what he still mumbles when he wakes."
tags: [game, design, story, home]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T22:45:00Z }
sources:
  - id: again
    resource: "Owner's question of 22 December 2026, whether veterans and players who want to see it again can see the story's scenes"
    author: human:saschb2b
  - id: name
    resource: "Owner's answer of 24 December 2026 to Lan's bed playing the scenes as dreams: 'sound cool. dream land'"
    author: human:saschb2b
  - resource: "src/director/dream_land.c, dream_sky.c, dream_stars.c, dream_scenes.c, dream_words.c, camp_dreamt.c, home_bed.c and tests/scenarios/dream_land.py"
    title: "The nap, the sky, what a dream knows, and what is checked"
---

# Dream Land

Each scene of [the story](base-camp.md) plays once. Miss a line and it's gone.
The only one that came back was the short net's end.

BN6 has a bed for it already. Press A there and MegaMan says it's too early to
sleep. In a run that tells the story Lan has an answer now, and it's his
father's.

> **MegaMan** · Lan. It's the middle of the DAY.
>
> **Lan** · ...Five more minutes.

MegaMan has a word for each hour: that he got up an HOUR ago, that it's the middle of
the DAY, whether he's tired, and that tomorrow's a big day. Lan's answer is always the
same.

## A nap

1. "Take a nap?" The cursor stands on No, because A is how the box before it was
   left.
2. He leaps into bed and nods off. The light in his room goes from the day to the
   run's own hour. Then his PET lights up. Nobody has rung.
3. The room's song gets slower and lower until it's gone, and comes back as a music
   box over a meadow at night. DREAM LAND stands in the sky for a moment.
4. Lan can't sleep, so he counts. They're Mettaurs, one hops on the fence before
   the moon, and its number is on the moon. A small yellow light flies up and draws
   a figure between the stars. That's a scene, and its name is under it.
5. Left and right have the next one hop. Those he has counted sleep under their
   helmets. A picks this one: the picture closes on the light, and the scene plays.
   Its end leads back here, and so does START.
6. B wakes him. He still has a line of what he saw, and MegaMan makes something of
   it. "I'M UP!!"

   > **Lan, asleep** · ...What happens at a hundred?
   >
   > **MegaMan** · ...A hundred WHAT? Mettaurs?

It costs nothing and gives nothing. The hour is the act's, so he gets up when he
lay down.

## Why it isn't a list

The PET could have had a page of scenes, as the Jukebox has songs. A list has
gaps, though, and a gap says that something is missing and how much. Here the
row ends with the last thing he was told. Nobody counts what isn't there.

And a player who tries the bed has asked for it already. BN6 lets you press A there,
only to say no.

| Where | What A at the bed does |
| --- | --- |
| Any run begun from the title, with a scene told | The nap, before the first dive and at any homecoming |
| The morning [the opening](base-camp.md#what-is-told-and-when) ends on | "You JUST got up,Lan!" |
| The week's net, a typed seed | BN6's own words. Someone may be racing it |

Lan's mother brings it up once, when nothing else is on her mind. She has heard
him shout at six that morning ([what she says](../world/home/mom.md#what-she-says)).

## The dreams

They stand in the order of the story, whichever way a player came by them. The first
deletion is the second in the row, even for somebody who fell for the first time weeks
later.

| Dream | In the stars | The scene |
| --- | --- | --- |
| Five more minutes | An alarm clock | [The opening](base-camp.md#one-question) |
| No signal | A heartbeat, and then a line | The first deletion |
| One again | A floor of the Net | The first way home |
| Late again | A phone | The evening, Lan's window at its end |
| At the window | That window | For whoever saw the window alone |
| The third time | Three ticks | The night before the Nest |
| Then who's that? | A question mark | [The short net's end](base-camp.md#the-short-nets-end), without the card |
| Dust | A broom, and what it doesn't get | [Something on the glass](base-camp.md#what-nobody-mentions) |
| Somebody who'll wait, I know a club, Who drew that map?, We're here to help, Almost home | A heart, a club, a map, a megaphone, a boot | [The friends'](base-camp.md#the-friends) |
| Two signals, The second one, Calling | Two hand in hand, one who runs, a bell | The endless net's |
| He's home | A house | [The other MegaMan](both-of-them.md)'s first evening |
| What he told it, Everywhere we've been, It's coming up, Five in the morning | A speech bubble, a book, a ladder, the sun before it's up | [Unknown](unknown.md#a-step-a-dive) |
| At the door, What it drew, Is it breakfast?, Which one? | An open door, a duck, a pan, a bed | How that ends |

## As it was

A dream is the scene as it was first told, and by now the lab knows more than it did.
`camp_dreamt.c` stands between the two: everything a scene asks about the profile it
asks there, and in a dream the answer is the one of that evening. So the wall has
no name for the light before it had one, nobody stands beside Dad who came home
later, the backup has never been used the first time MegaMan falls, the count begins
where it stood, and the hour is the scene's. The grey spot has the size it had, and in
a dream the glass is [never clean](glitch-layer.md#what-is-said-of-it).

Nothing goes into the profile. A dream is never "told", so it can't use up a scene
that's still to come, and quitting in the middle of one leaves nothing to finish.

## Who tells him

This part gives the end away.

Lan wasn't there. Most of these scenes happen at the lab while he's asleep or on
the Net, and he dreams them word for word. Somebody tells him.

It's [the one they call Unknown](unknown-caller.md). It hears what's said at the
lab, its line to his PET is open at night, and it was there for all of it. The
first scene is from when it was a minute old. It does what it does down on the
Net: it has found something Lan likes and gives it to him. Every sentence of it is
one it has heard, as always.

What the player gets to see of that:

| When | What's there |
| --- | --- |
| From the first nap on | His PET is on before the dream begins, and still on as he wakes. The light between the stars is the one that waits on the pads |
| Once it has [shown them what it draws](unknown.md#what-it-drew) | The figures are in its own lines, thick and crooked and yellow |
| The first dream after [it has a name](unknown.md#the-last-fight) | They find out. Once a profile |
| Once [the last of the story](unknown.md#which-one) is told | It lies asleep in the grass beside the fence. The figures are all finished |

> **MegaMan** · Your PET was on all that time,Lan.
>
> **Lan** · Huh? Who called?
>
> **MegaMan** · Nobody. ...Unknown.
>
> **Lan** · ...It tells me STORIES!?

There's no grey spot in Dream Land. It draws this, and [it goes the long way
round that one](unknown-caller.md#what-nobody-knows).

## In the code

The nap and Dream Land are two scenes of the base camp's own kind (`dream_scenes.c`,
a beat a line), numbers the profile keeps nothing of. `camp_way.c` leads from one to
the next: a dream needs the lab or the kitchen built, and both can only be built while
Lan stands somewhere else, so every dream begins and ends in his room under the
black.

- `dream_sky.c` paints the night and the meadow, `dream_stars.c` has each figure as the
  pen's way and draws it so far as it has come, `dream_land.c` moves the row and reads
  the pad.
- The Mettaurs are BN6's, and walk as [the Virus Den's](virus-partner.md#how-the-residents-move) do.
- The music is Lan's house's own song on BN6's own player: 148 of 256 of its tempo, an
  octave up, without its drums (`camp_music.c`, [the player's
  fields](../rom/sound.md)).
- `home_bed.c` knows the bed by [BN6's own check](../rom/world.md) and asks.

A new scene needs its place and hour in `camp_dreamt.c`, a figure, a name and a line
to mumble. The unit test fails until it has all four, and the line has to be one of the
scene's own, word for word.

## Built and checked

`tests/scenarios/dream_land.py` plays a nap from the question to the jack-in after it,
all 24 dreams one after the other, the kitchen left by START and seen to its end, START
at every step of the way, a nap between two acts, the first morning, a run without the
story, Lan's mother, and [SciLab's mail](keynote.md#its-mail) after a nap.
`tests/test_dream.c` holds each dream to its scene.

Measured on 24 December 2026 on the development laptop, from a nap filmed whole:

- **The music box:** its onsets fit the song's best at 0.58 of its tempo, and the notes
  that lead are the song's an octave up (A#1 to A#2, D5 to D6).
- **All 24 dreams** played through with every line left at once, each back at its own place.
- **The PSP's build in PPSSPP** ([`dream`](../devtools/psp-play.md)): 60 frames in every second, 8.6 ms of
  work in one of Dream Land's own on average, and 2.3 MB of the heap free at the least.

Nobody has listened to it yet.
