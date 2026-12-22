---
type: Design
title: "Stay on the line"
description: "Roll's job: a frightened Navi on the phone whose voice is a song, followed up and down until the song is whole and you see who has been calling."
tags: [game, design, events, friends, music]
status: draft
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T20:40:00Z }
sources:
  - resource: "Owner's requests of 21 and 22 December 2026, quoted in four-jobs.md"
    author: human:saschb2b
  - resource: "docs/game/last-one-back.md, Mayl and Roll answer the night phone"
    title: "The caller who keeps hanging up and the tune Roll hums to him"
  - resource: "src/director/duty_roll.c, duty_roll_call.c, duty_roll_tune.c, duty_roll_draw.c, duty_roll_line.c, duty_roll_words.c, src/audio/mp2k_tune.c and tests/scenarios/duty_roll.py"
    title: "The call as it plays"
---

# Stay on the line

Dad gave Mayl and Roll [the night phone](../last-one-back.md#mayl-and-roll-answer-the-night-phone)
because Mayl said "I'll wait". Somebody lost calls and can't get a word out. They hum,
because they're scared. Go along with them and they stay on. What
[the four jobs](four-jobs.md) share is on its own page.

The feeling: holding somebody's hand over the phone. At the start there's a
thin voice in the dark. A minute later there's a whole song, and a face.

## The picture

Night on the Net. Roll and MegaMan stand on the edge of one island. The
caller is a long way off on another, a black shape in a small round window
of daylight. The two islands are Sky Area's own ground, the night and the day
two of BN6's skies. Between them hangs the line: the voice leaves the caller as a
ribbon of light and travels over to Roll, up where the tune goes up and down where
it goes down. Roll's heart waits where it arrives.

## A call

Up and Down, nothing else. Keep the heart on the ribbon where it comes in. Two small
arrows at the heart say so until the first note is caught.

* **On it.** The heart rings out as the two find each other, and glows. The ribbon turns gold behind it,
  a note goes up with every note of the tune, Roll skips along with it and MegaMan has the beat.
* **Off it.** The ribbon goes grey, the lead drops to a whisper and the band steps back.
  Roll looks round. It never makes an ugly noise.
* **The song grows.** It starts as one lonely part. With every verse another one
  comes in, and at the end the whole band is there.
* **The light is the score.** No bar and no number. The daylight round the
  caller grows with every bar the two of them sang together, and a bit of colour
  comes into the black shape with it. After a verse that was as good as whole a few hearts go up over there.
* **Between two verses they breathe**, and say something. First "...", then
  "Hello?", then why they called.
* **The end.** The heart runs along the line to them. It's day everywhere, they have
  a face, and the whole band plays the last bars while they say how it goes on. Roll says how
  the two of them did. "We didn't miss a note!" takes 97 percent.

Three verses, 35 to 53 seconds with the hello and the good-bye. Stay away too
long and the light draws in. The first time Roll catches them: she hums a bar
herself, and MegaMan does what he did for [the first caller of
all](../last-one-back.md#mayl-and-roll-answer-the-night-phone), the story about Lan getting up early or the tune.
The second time they hang up. The other island is dark, and Roll stays on a
moment longer.

## The voice is the song

The ribbon is the melody of a song on the player's own cartridge, read from
its notes ahead of time ([a song taken
apart](../../engine/emulation/engine-sound.md#a-song-taken-apart)). Nothing of it is
written down in the engine except which song and which of its beats. So an ear helps as
much as an eye. But the ribbon alone is enough: it's in sight for 100 frames before it
arrives, and the game plays the same with the sound off.

It's drawn the way somebody hums. A quick run is one sweep, a grace note
is gone, a leap too wide for one voice comes back by an octave, and no
corner is sharp. How high a step looks depends on how far that verse goes, so
a tune of small steps still moves.

The heart glides. Five fixed heights felt like a lane game. A held key starts at one and
a half pixels a frame and gets up to a bit over three. It lands on the voice instead
of running past it, and leans on it for a fifth of a second before it goes on. Nothing
pulls it: without a key it stays where it is, and a player who does nothing loses the call.
Eight and a half pixels either way still count, and so does a slip of nine frames.

## Twelve callers

It's [tonight's lost Navi](four-jobs.md#the-navi-who-is-lost-tonight), so on 7
the voice has a body. Each has their own song and their own way of being on the
phone. All twelve songs are BN6's, so nobody is ever missing.

| Caller | Song | On the phone |
| --- | --- | --- |
| Left a warning sign for himself | Indoors | Goes round in circles. The same bars three times, each time a little faster |
| His operator fell asleep | Green Town | Whispers. The ribbon is thin and shows late, the band keeps it down |
| A year late with a present | Good Times | In a hurry. Faster, faster, then slow and sorry |
| A kid's map | ACDC Town | Drawn in crayon, a new color every verse. It wobbles and ends on the red dot |
| Are we there yet? | Central Town | Stops in the middle. The song waits, and goes on once you've stayed with him for a second |
| Only wanted to sit down | Graveyard | So tired that the heart sinks by itself and every verse sags |
| Photographer | Sky Town | A flash, and for half a second nobody sees what's coming. Hold still! |
| Just one more | Title theme | Two verses, then just one more. And one more. And one more |
| The two brothers | Judge Tree | Two ribbons. They take turns, so go with the bright one |
| Sings when she's scared | NaviCust | Big leaps, pink and thick. She skips to her own notes |
| HeelNavi | Undernet | Growls down low in jagged purple, and gets smooth and shy when it goes up |
| Tour guide | Seaside Town | Puts up a sign before every big step |

Somebody who hung up rings again the next time it's Roll's turn, whoever is lost
that night, and she says hello like to an old friend. A song they've heard to the end she knows
by the first bar.

## What it's worth

Roll comes along on this dive as [her own chip](four-jobs.md#what-they-give-and-for-how-much).
She hits and heals MegaMan by as much.

| Floor | Roll offers | Instead of |
| --- | --- | --- |
| 1 | Roll `*` | Mr.Prog's Dive Gift |
| 10 | BN6's second Roll, in a code the folder can play, or MegaMan patched up on the spot | One of the two |
| Further down | The same, from 20 on the third Roll | One of the two |

The pick's screen has no row for a heal. So on 10 MegaMan says which one he'd
like before the call: "Come along!" or "Patch me up!".

A line that went dead, or a Dive Gift already taken on 1, leaves a small
thanks: a MiniEnrg, or a BugFrag for somebody who has four of them.

## What was tried first

Bots played all twelve calls by the rules alone, 20 times each where chance is in
it. The one with quick eyes and no mistakes is the ceiling. The two in the middle read the
ribbon ahead of time, look away now and then and press the wrong way sometimes.

| Bot | Sung together | Lines gone dead |
| --- | --- | --- |
| Perfect | 98% | 0 of 12 |
| A person | 96% | 0% |
| Slow: 250 ms late, looks away often | 72% | 0% |
| Presses anything | 45% | 66% |
| Does nothing | 15% | 12 of 12 |

The first version had a soft pull towards the voice. It felt nice and played itself: doing
nothing sang 91% of the song. So the pull went.

## How it's built

`duty_roll_tune.c` has the twelve songs, in beats, and turns their notes into a line.
`duty_roll_call.c` has the rules: the clock, the heart, how close the two are, the band.
The song that sounds leads the clock gently. With no sound the clock goes on alone, so
a headless test plays the same call. `duty_roll_draw.c` draws the night, the islands and the
people, `duty_roll_line.c` the ribbon, the notes and the bubbles. `duty_roll_words.c` has
every line. `duty_roll.c` is the way from the question to the thanks and what Roll remembers:
who hung up, who has been heard to the end, how much of the last call they sang together.

The state's `rollgo` says where the voice goes next, so a scenario can sing along
(`tests/scenarios/duty_roll.py`).
