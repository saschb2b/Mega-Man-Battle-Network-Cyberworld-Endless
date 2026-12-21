---
type: Design
title: "By the Ducks"
description: "Lan meets Mayl at the LevBus and visits both groups of school friends, bringing their Navis to the NetCafe."
tags: [game, design, events, home, friends, story]
status: draft
generated: { by: codex/gpt-6.3-astra, at: 2026-12-21T18:49:58Z }
sources:
  - id: brief
    resource: "Owner's request of 21 December 2026 to explore Lan's school friends, their shared history and how their Navis could help MegaMan"
    author: human:saschb2b
  - id: games
    resource: "docs/research/lan-and-friends.md"
    title: "The original scenes behind the visits, with English sources for BN1 to BN6"
  - id: home
    resource: "src/world/town_lines.c (central_checks), src/world/place_lines.c (place_folk), src/layer/layer_objs.c (list 6), docs/world/home/lans-hp.md at d8f8dd2c9"
    title: "The blue bird, LevBus stop, club member, visiting Navi sprites and upper bridge"
  - id: pitch
    resource: "Design proposal and original dialogue sketches for discussion, 21 December 2026"
---

# By the Ducks

**Development preview.** This is off by default. Published builds
cannot open it. See [the development flag](../devtools/dev-menu.md#friendship-preview)
for the opt-in and test starts.

Mayl gets off the LevBus. Lan's already there.

> **Mayl** · Was I on the wrong bus!?
>
> **Lan** · Huh? Why?
>
> **Mayl** · You're here first!

In the first Battle Network, Mayl waits for Lan so they can talk on
the way to school. Give the player the other end of that walk. Let
Lan show her where he goes now. **Where he takes her decides who
comes to play with MegaMan next.**

**In the game**, read Mayl's message, check the LevBus stop or
talk to her there, then check the blue bird. Choose the first outing.
Talk to Dex in class 6-1 or Yai at AsterLand. After both visits,
check the bird to call everybody over. [The café](netcafe.md) holds
the repeat invitations, five friends’ games and Tab’s arcade machine.
Look in the album on the back shelf to see which pictures Lan kept.
[Dex's letter](netcafe.md#dex-writes-to-lan) brings Lan back to the
desks, this time to meet someone who would rather play in private.
The scenes below are the
original story treatment, including ideas for future outdoor games. The [original scenes](../research/lan-and-friends.md)
give the relationships. Endless keeps Lan in sixth grade in Central
Town, with room for memories from the games without fixing a date
relative to the Expo.[^games]

[Save me a seat](netcafe.md) follows the friends home after the walk.
It explores a NetCafe off Lan's HP where the Navis can meet between
outings, and how the friendship changes when somebody keeps coming back.

## When to invite them

I'd open one invitation on the first ordinary return home after a
guardian encounter, win or loss. After a loss, that means the next
ordinary start. Count earlier meetings on an existing profile. Let
Mayl's note say where she'll be. Roll can also point MegaMan to the
LevBus from the foot of the garden stairs. Either clue works alone.
Leave both out of the first jack-in tour.

That first trip gives Lan something to tell Mayl, even if it went
badly. Waiting for Bass would put a school friend behind a secret.
The [event playbook](event-playbook.md) shows how rarely some events
come around twice in a short net. Keep a promised visit easy to find.
I'd keep Bass's story independent. Coming home to a friend can be
the whole point of walking away from the darker places in the Net.

Use [daytime visits](../world/home/time-of-day.md) for trips from
ACDC. Keep the Net open to friends at night. A missed invitation
stays open. Nobody waits all night at a bus stop or scolds Lan for
being away.

## The walk

**Start at the LevBus.** Mayl has heard so much about Cyber City.
Which part does Lan actually like? At the blue bird statue she calls
it the ducks. Lan points out there's only one bird. She knows. In
BN6, Dex used to tell everyone to meet by the ducks in ACDC Area.
Now these two have a name for their own meeting place.[^games]

At the statue let the player pick **School** or **AsterLand**. Mayl
asks to bring Dex to club or to show Yai the chip shop. That word
from Mayl tells Lan whom to expect on their next trip. If he walks
away before answering, they can pick up the conversation later.

**Jack in at Lan's PC.** Roll is already on the upper bridge.
MegaMan thinks there's another delivery. In BN6 the package he
fetched turned out to be his own pass to visit her. This time
she came to play.[^games]

> **MegaMan** · What'd you bring,Roll?
>
> **Roll** · A head start!
>
> **MegaMan** · For me?
>
> **Roll** · For me!

She takes off. Offer a quick game of tag around the garden. Give
the player a chance to cut her off by taking the other stair.
Anyone who takes the pink pad instead can find her again.

On the next daytime homecoming, go to the agreed place. After that
visit Mayl suggests the other outing. Let each invitation name the
meeting place and remain readable in the [PET](pet.md#e-mail-dads-lab).
The visits advance the story. Every round of tag is optional.

## Two visits, either order

### School first gives MegaMan a teammate

In [class 6-1](../world/home/asterland-and-academy.md), a club member
already admits in confidence that his Navi lost to a Mettaur.[^home]
Mick has stayed after club to help. He won't say who needs the practice.
Mayl brings Dex along. By the time Lan arrives, Mick and Dex are
arguing about whose turn it is to **be the Mettaur**.

> **Mick** · Your turn.
>
> **Dex** · I was the Mettaur last time!!
>
> **Mayl** · He's getting pretty good at it.

Let Lan take a turn, facing the kid across the desks. When the kid
gets the timing right, Dex keeps cheering long after the lesson's over.
Nobody repeats the boy's secret. On the way out, Dex starts to ask
about their unfinished match. What comes out is a question about
the two moves.[^games]

> **Dex** · Hey,Lan... If you move again...
>
> **Lan** · I'll tell you.
>
> **Dex** · Good.
>
> **Lan** · You too,OK?

**On the Net**, GutsMan picks MegaMan for his team. Roll has been
getting past him at the far stair. Mick's Navi insists he's only
watching, then tells MegaMan which way she went. Send GutsMan to
cover one landing and walk MegaMan around the other way. Roll turns
back when she sees GutsMan. This time the two rivals get to set a
trap together. When Roll asks for another round, let GutsMan
volunteer to run.

> **GutsMan** · Both of you! Come get me!!
>
> **MegaMan** · Uh... You're in a corner.
>
> **GutsMan** · ...Lemme start over.

### AsterLand first lets MegaMan set the game

Yai's planning an outing. Tab has a shift. In BN6 he missed a day
out for the same reason. Yai starts to rearrange everybody's plans
before Tab can finish his sentence.[^games]

> **Tab** · I can't leave the store...
>
> **Yai** · Who said we're leaving?
>
> **Mayl** · You did.
>
> **Yai** · Well,I've changed my mind!

Lan goes to the shop window to flag down Mick. Put the others around
Tab's counter, out of the clerk's way. Let the player catch Yai
quietly helping with the last shelf. Tab's Navi can step away from
work long enough to ask MegaMan what they're playing.

**On the Net**, Glide has worked out exactly how Roll gets away.
He asks to see MegaMan try it. This time MegaMan runs. Pick a stair,
let Roll commit to following him, then double back or cross the
bridge. Glide calls when she passes his lookout. If Roll catches
MegaMan, she's delighted to tell him which way he gave himself away.

### What changes on a later dive

Two players can beat the same guardian and come home to different
games. The one who took Mayl to club can corner Roll with GutsMan.
The one who took her shopping can run from Roll with Glide watching
the stairs. After the second outing both games stay available. A
miss can end in a laugh. There's no prize to farm.

After both outings, **let Lan send the invitation**. Back in his room,
give him the chance to call everyone. All he sends is "By the ducks."
Mick gets to the bird first. Now the kid from Cyber City knows what
it means, too.

Yai has included everyone on the list except the person keeping
score. Lan takes the score sheet. For once she gets to play.

> **MegaMan** · Glide,you're it!
>
> **Glide** · Shall I start the clock?
>
> **Roll** · Catch me!!
>
> **Glide** · Oh! I see!

Then let him beat her to the bridge. On later visits the player
might find Mick and Dex mid-argument at the bird, Mayl and Yai at
the shop, or two Navis playing without MegaMan. If the player walks
past, they keep playing. The place has become theirs.

For players who seldom jack out, let the [Endless Net BBS](meta/rumors.md)
carry a little of this. After the first walk, Mick can ask why Mayl
wants him to meet a duck. Tab tells him which statue. Dex wants to
know what happened to the other ducks. That explains how Mick finds
the bird later. Let the thread sit there for the curious, with no
extra alert or requirement to read it.

## When a dive goes badly

I'd try one practical favour after the reunion. Let the player
**ask for company against a guardian they've already lost to**.
Roll meets MegaMan on the bridge after the loss and asks whether
he wants to show them what happened. He can also just play tag.

* If he shares the fight, Glide finds the exact version in the
  [Battle Lab](battle-lab.md#navis) and brings up the practice offer.
  Only offer it when the Lab is open and that copy is available.
  Use the existing practice rules and leave the player's saved sets
  and folder alone.
* GutsMan volunteers to watch the practice. After the next real
  fight with that guardian, he asks how it went when MegaMan comes
  home, even after another loss. If MegaMan picked tag, Roll has the
  next game ready instead.
* If the Lab is locked or that version is unavailable, keep the
  company. Roll stays on the bridge with MegaMan. The story can
  finish in full on Gregar alone.

The [choice at home](../world/home/design.md) is **prepare or press on**.
The player can practise a fight or head straight out. The help costs
no HP, adds no attack and supplies no advance information. Only use
[data MegaMan shared](meta/what-megaman-knows.md). Keep the real
friends distinct from [BN4 guardian copies](bosses/bn4-navis.md).
A proper NetBattle with Dex would be a separate decision. Tag settles
who can catch Roll. It leaves the score between Lan and Dex open.

## What I'd try first

Start with **the bus stop, the walk and Roll**. Use the existing
[Central Town](../world/home/central-town.md) and the two stairs in
[Lan's HP](../world/home/lans-hp.md). Let the first choice determine
which friend answers Roll's invitation on the next visit. That is
enough to test whether players go looking for someone between dives.
Leave the extra rounds and the Lab favour for a second pass.

* **Play both walks.** After a gap, can the player tell who will be
  there and why? Does anyone go looking for Mayl just to talk? If
  the walk feels like collecting errands, let the two places carry
  the conversations and drop the intermediate stops.
* **Try the chase on the actual map.** Can a player see Roll commit
  to a stair, turn and intercept her with normal movement? Try it
  with the empty lookouts and with both practice rooms open. If
  the view hides the decision, stage the turn on the bridge. Check
  that an NPC can never block an exit, a service or either stair.
* **Skip everything.** The [core loop](core-loop.md) still takes the
  same inputs from blue pad to pink. No forced boxes, camera pans,
  town trip or visit between acts. Keep the PC as Lan's jack-in.
  Let the Academy stay open for club on a day without class.
* **Come back another evening.** A loss, a missed visit or CONTINUE
  keeps the invitation and chosen stop without repeating a completed
  meeting. Personal history stays local and out of map generation,
  [typed seeds](meta/seeded-runs.md) and [the weekly competition](meta/weekly-net.md).

The open calls are when the first note arrives, whether the walk
chooses the order and how far the Navis should help. I'd test the
invitation and the change of playmates before adding anything to a
live dive.

[^games]: [Lan's friends in the original games](../research/lan-and-friends.md) covers the walk, the pass, the ducks, the two moves, the Expo and Tab's shift.
[^home]: Central Town's checks and the club members in `src/world/town_lines.c` and `src/world/place_lines.c`. The bridge exists before either practice room opens. List 6 in `src/layer/layer_objs.c` identifies the three Navi sprites. The upper-bridge chase remains a sketch.
