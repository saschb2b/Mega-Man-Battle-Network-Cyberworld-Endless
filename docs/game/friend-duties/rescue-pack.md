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
---

# The rescue pack

**A design, not built yet.** What [the four jobs](four-jobs.md) share is on its own page.

Some of the lost Navis are too tired to walk home, too deep down for anybody to carry them. Dad asks
Tab what he does when a customer can't come to the shop. ["We deliver!"](../last-one-back.md#tab-and-his-navi-send-a-pack-down)

The feeling: packing lunch for somebody you worry about. Then you get to see
their face when they open it.

## The picture

Above, a long cut through the Net like a doll's house. At the far left somebody sits on the
ground, far down. On the right the stairs up. In between the places they have to get past: a
dark stretch, a windy edge, too many stairs, a gap. Below, Tab's shelf on
one side and the open pack on the other, with its few squares of room.

## One pack

1. **Listen.** They call and tell you what's wrong, a line or two, and the place they mean
   lights up. People say one thing and mean another. "I'm not afraid of the
   dark. ...Is it dark up there?" Tab hears what they meant.
2. **Pack.** Everything on the shelf has a shape, and the pack is small. The pad
   moves a thing, A picks it up or puts it in, B puts it back. Hold something over the
   pack and you hear about it: "Ooh!" "...What's THAT for?" One
   thing can be good for two places. An umbrella keeps off the wind, and it carries you across a gap.
3. **Down it goes.** They open it and hold up the first thing.
4. **They walk.** On their own feet, left to right. In the dark the lamp goes on. On
   the stairs there's cake. The umbrella opens. Where something's missing
   they get there anyway, slower, and sit down for a while. After the third time they stay
   where they are, and GutsMan goes to get them. "OK. It's a really nice blanket."

Nothing hurries while you pack. The walk takes about 15 seconds, and it's what
the whole job is for.

## Room is worth something

On the way up they put what they find into whatever room is left. So a pack full of
comfort gets anybody home and brings nothing back. A lighter one is a harder walk with more to
show for it. What do they need, and what would only be nice?

## Twelve of them

[Tonight's lost Navi](four-jobs.md#the-navi-who-is-lost-tonight), each with something
that turns the packing around.

| Who | What's different |
| --- | --- |
| Left a warning sign for himself | Walks in circles, so every place comes twice. Needs something to leave a trail |
| His operator fell asleep | Whispers all the time. Nothing that makes a noise |
| A year late with a present | The present goes along. Half the pack is full before you start |
| A kid's map | Tells you about places from the map. Some of them aren't there |
| Are we there yet? | Asks at every place. Needs something to do |
| Only wanted to sit down | Sits down everywhere. With a stool he gets up again by himself |
| Photographer | Her flash is lamp enough. She stops for a picture at the windiest spot |
| Just one more | Already at the stairs, goes back for one more thing |
| The two brothers | Two of them and one pack. They share, or they don't |
| Sings when she's scared | Brings her own music. By the last verse she needs tea |
| HeelNavi | Needs NOTHING. Everything he says he doesn't want, he wants |
| Tour guide | Announces every place. In the wrong order |

At the top of the stairs they wave. A few layers up, on 7, there are viruses in the way:

> **Navi** · I got this far on one lunch!

If Roll had them on the phone on 1, or Mick's Navi got them out of hiding, they say so.
Being brave made them tired.

Whoever GutsMan has brought home signs [the note](../last-one-back.md#tab-and-his-navi-send-a-pack-down) that
goes into every pack.

## What it's worth

The pack comes back up with what they found, from further down than any dealer gets. That's why
[the chips are good](four-jobs.md#what-they-give-and-for-how-much). Every find is a chip to choose from, up to
three, in a code the folder can use. MegaMan buys one of them, and the Zenny fills the next pack.

| The walk | Price against a dealer's |
| --- | --- |
| Sat down twice | The same |
| Once | A little less |
| Never | About a third less |

The numbers are checked with `build.py economy` before they stay. A player with an empty
purse still gets to see the walk, and hears "Next time!".

## To prove first

1. Does the walk tell you why? Whoever packed the wrong thing has to see which one was
   missing without a word about it.
2. Is there more than one good pack? Try all of them for each traveller. Two or three
   good ones, none of them obvious, never the one with everything.
3. Do you want to watch it again? Every thing needs a little act of its own when
   it's used.
4. It must not feel like [Rush Order](../netcafe.md#what-they-play). There you pack what's
   on the slip. Here nobody gives you a list.
