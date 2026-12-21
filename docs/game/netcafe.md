---
type: Design
title: "Save me a seat"
description: "A proposed NetCafe off Lan’s HP where MegaMan can drop in on friends, pick a game together and see what they did while he was away."
tags: [game, design, events, home, friends, netcafe]
status: draft
generated: { by: codex/gpt-6.3-astra, at: 2026-12-21T18:49:58Z }
sources:
  - id: brief
    resource: "Owner’s request of 21 December 2026 for friendship progression, friends’ own plans and a café through a second portal near the Virus Den"
    author: human:saschb2b
  - id: research
    resource: "docs/research/friendship-in-games.md and docs/research/lan-and-friends.md"
    title: "BN6 NetCafes, the school friends and their ambitions, and how other games develop friendships"
  - id: home
    resource: "src/map/hp_garden.c, src/map/hp_garden.h, src/map/hp_tiles.c, src/map/pad_art.c and src/director/home_hp.c at 8e7a4af46"
    title: "Existing bays, planter, pad triggers and return directions in Lan’s HP"
  - id: test
    resource: "Local geometry check on 21 December 2026 with the existing pad_art_on and hypothetical extra floor, method below"
  - id: pitch
    resource: "Proposed friendship stories, dialogue, activities and placement for discussion, 21 December 2026"
---

# Save me a seat

The first time MegaMan steps into the NetCafe, Roll is dragging a
chair over. He's the only other customer.

Later, after a long stretch away, both tables are full. GutsMan's
got his foot on the last chair.

> **MegaMan** · Somebody sitting there?
>
> **GutsMan** · Yeah!
>
> **MegaMan** · Oh. Sorry...
>
> **GutsMan** · You!!

**Let the player pick who to save a seat for. Eventually that friend
does it for them.** Give the Navis a place of their own through a
second portal near the Virus Den. Come in for a word, stay for a
game or sit and listen while the others finish theirs.[^brief]

This is an extension of [By the Ducks](by-the-ducks.md) for
discussion. The walk still brings Lan's friends together in town.
This version moves the repeat invitations and quiet conversations
off the upper bridge. Roll can still race MegaMan across it when
they both feel like a run. All the scenes and rules here are
proposals.[^pitch]

## A place to go on an ordinary day

I'd have Roll open the link when Mayl and Lan name the blue bird
on their first walk. She tells MegaMan where to turn. His first
guest already knows him, and the place works with just the two of
them. The school visit brings GutsMan and Mick's Navi. The visit
to AsterLand brings Glide and Tab's Navi. Either group can come
first. Keep the link open at night and offline, independent of
the BtlrCard, the Online Gate and Bass.

**At the counter**, the host remembers who's usually with you.
Stop for cybercoffee and one short exchange. A cup can be the
whole visit. Let the player linger with the room's music, or
leave straight away. BN6 already has [NetCafe regulars](../research/friendship-in-games.md#the-netcafe-already-has-regulars).
Here the host can put out your friend's cup when you arrive.[^research]

**At the little table**, pull out a chair for someone you've met.
If they're here, they'll join you. If they're out, let MegaMan
leave an invitation for the next ordinary homecoming. Show
their name on the saved seat and let him change the invitation.
Keep the promise until they meet, even if he passes the entrance
several times. If that Navi has company, let them wave MegaMan over.
He can ask for a quiet word once they're done.

**At the big table**, let the others get started without him.
He can watch, join when offered or walk away. A spare coaster,
a game left half finished or a handwritten draw for the next match
shows who uses this place. Put the things they use back on the
table when those friends return. Give the first guest room to
leave a mark even if the player never gathers the whole class.

Let the company change when MegaMan comes home from the Net. Keep
the promised guest and give the other seats to friends with plans
together. On a quiet visit, bring back someone he's seen less of
lately. Stepping out and straight back in finds the same crowd.
Entering the room starts no conversation. A visit can end with
nobody asking MegaMan to do a thing.

## What changes between friends

Lan and Dex are already old friends. The question is what they can
count on each other for **now**. I'd let a player see that in the
last thing they agreed to and who takes the next step. These are
writing cues for one friendship, with examples of what the player
could read in the [PET](pet.md#e-mail-dads-lab).

| What changed | What the player did | What comes back |
| --- | --- | --- |
| Back in touch | Brought Dex to club with Mayl | GutsMan invites MegaMan to the big table. |
| A habit together | Picked a regular game with GutsMan over a chat or a round | He sets it up next time. His note reads “Rematch at our table!” |
| In confidence | Stayed to hear why Dex is hanging around after club and made a plan together | Dex asks Lan to come early. His note reads “Just us first,OK?” |
| Both take the lead | Turned up for that plan and saw Dex take it further | GutsMan saves the seat. Now MegaMan can ask him to bring a newcomer or keep the table for two. |

Each step shows **how close** they are. Their choice of game says
**what kind of friends** they've become. A regular game could mean
a challenge or a partnership. Either can
lead to the same confidence. Give the player a natural way to ask
for a change next time. Keep the memory of the first game.

The third thing to remember is **what the friend is doing**. Let
the club carry on while Lan's away. Catch up on it through a
familiar face or the table itself. Hold the parts that need Lan's
answer for him. A player who spends every visit with Roll should
still find a different club when they finally drop in on Dex.

Keep the invitation with the sender, the place and what they agreed
to do. Opening it again should answer “Where were we?” A promise
on the Net can lead to a conversation in town and back again.
Only pass along what the pair agreed to share. GutsMan can know to
set up a game without hearing what Dex told Lan over the desks.

I'd save these memories with the profile. A repeat chat, a win, a
gift or another lap through the portal earns no credit. Time away
costs nothing. There is no romance route, daily obligation or
competition for a best friend. Favouring one person changes whose
story you know best and who comes looking for you.

## Two players come back to Dex

After the [school visit](by-the-ducks.md#school-first-gives-megaman-a-teammate),
GutsMan wants a game. He puts his coaster on the table and aims
at a cup. MegaMan can slide his own beside it or try to knock it
away. When GutsMan asks what they should play next time, either
answer sticks. A player who'd rather watch can pick too.

GutsMan asks if Lan can get to club early. Dex is there setting out
chairs. He's worried the new kid only plays when the others have
gone home. He remembers how everyone watched him battle for his
little brother. He asks Lan for help getting the kid into a game
without making everyone turn and look at him.[^research]

* **Rematch.** Lan challenges Dex in front of the room. Everybody's
  watching the two loudest kids in school. At the back, Mick slides
  a chair out for the newcomer. On the Net, GutsMan starts a
  challenger's table. His first rule is that the last player gets
  to pick the next opponent. One day he picks the kid's Navi.
* **Same side.** Lan takes a seat beside the newcomer. Dex deals
  everyone into pairs and swaps partners after each round. The kid
  gets to show Mick a trick. At the café GutsMan asks MegaMan to
  leave the last shot to their new partner. Glide's already pulled
  up a third chair.

Let the table suggest the plan and Dex ask Lan if he wants to try
the other way. The choice at school is Lan's. Either way, when the
kid comes back of his own accord, Dex spots somebody else standing
by the door and goes over. There's the first hint of the mayor
he'd like to be.

A few visits later, MegaMan has a lousy dive. GutsMan offers a
rematch or slides his coaster over to MegaMan's side, whichever
is their habit. If MegaMan told him about the fight, he can also
ask how it went. If he didn't, the chair's still there.

## What the others bring

Use the [kids' own ambitions](../research/friendship-in-games.md#the-netcafe-already-has-regulars)
as starting points. Let their Navis have opinions about the plans.[^research]

### Mayl and Roll try something new

Mayl has a question for Lan. Does he ever try something he expects
to be bad at? She wants to try interviewing people for the school
paper. Lan can let her interview him or offer to sit with her and
pick the music for a little radio show. Let her try the other job
later. Finding out what she likes is the point.

If they try the interview, Roll puts a spare chair opposite hers.
She asks MegaMan what he'd like to be asked after a bad day. Let
him choose whether to talk about it or have her tell him about
hers. Remember that preference next time. Keep their answers
between them.

If they pick music, Roll gives MegaMan the first request. Use a
tune they have in the [Jukebox](pet.md#the-jukebox), with the
room's own song available from the start. The next time they sit
down, Roll starts his choice before he asks.

Either way, eventually **Roll wants a turn**. Her favourite bit of
the day was convincing Glide to put down the score sheet. This
time she wants MegaMan to ask how she did it. Later Mayl shows
Lan her first piece. It's about the person who always keeps score.
She asked Glide if she could print it.

### Yai wants to play, too

At AsterLand, Tab's working through the party. Yai starts planning
another one. Lan can offer to cover the guest list or ask Tab to
show them how to run it from the shop window. Give Yai the choice
she missed last time. She signs herself up to play.

Glide would love an afternoon off. Tab's Navi offers to take the
draw if Glide shows him how. Catch them together struggling to
leave room for a late arrival. Come back after a dive and hear
the end of their conversation.

> **Glide** · You've left me off the list.
>
> **Tab's Navi** · That's the list of helpers.
>
> **Glide** · Where's the other one?
>
> **Tab's Navi** · You're playing me!
>
> **Glide** · I should warn you...
>
> **Tab's Navi** · Huh?
>
> **Glide** · I wrote the rules.

The last line of the draw is still blank.
They kept it for whoever comes in. This can happen even if MegaMan
has been spending all his afternoons with Roll.

### Mick and Tab start things of their own

Mick keeps his after-school lesson going. His Navi has noticed
that Mick gives away the answer when the room goes quiet. Ask
him to wait. Come back to find the newest player explaining the
move while Mick sits on his hands. A player who likes Mick can
join the next lesson as the pupil and let Mick teach Lan.

Tab wants another shop someday. For now he tries a second window
on the Net. Ask Tab's Navi to put the club's invitation there or
offer the spot to Mayl for her first interview. The next time Lan
passes AsterLand, Tab's comparing which window actually got people
to stop. Give him his own choice of what goes up next.

## What they play

Keep the quiet visit and the invitation to **Play** separate, as in
the [Virus Den](den-minigames/design.md). A short round should be
enough for one joke or a change of partners. Return to the same
table after a miss or on quitting. The conversation remains open.

**Slide it!** GutsMan takes the first shot. Pick a lane with the
pad, hold A to set the strength and release to slide a coaster.
In a duel, finish nearer the cup without touching it. A bump can
clear the way or send both coasters too far. As partners, try to
leave both inside the ring around the cup. A soft nudge can rescue
GutsMan's short shot. Let him take the last shot on a replay so
the player can set him up.

**Napkin tag.** Roll draws the two stairs and bridge on a napkin.
She covers her route with her hand. Watch which stair she looks
at, then choose a stair to guard or wait on the bridge. A guard
catches a straight run on that side. Waiting catches a double
back. She can bluff. Swap roles and see if she falls for the same
trick. Offer to take the chase outside on the real stairs after
the round. The [original game of tag](by-the-ducks.md#when-to-invite-them)
still works for a player who skips the table game.

Neither score buys a closer friendship. A favourite can remember
an especially bad shot. It's a much better story to tell when
somebody else hits the cup.

## When somebody offers to help

Let a friend who heard about a loss offer to stay. If MegaMan
wants to practise, Glide can look for the exact fight in the
[Battle Lab](battle-lab.md#navis) under its usual unlocks. Leave
the [earlier offer of company](by-the-ducks.md#when-a-dive-goes-badly)
open to everybody after the reunion. Closeness changes who starts
the conversation and what they remember. When practice is unavailable
they can still spend time together. Keep [what MegaMan knows](meta/what-megaman-knows.md)
private until he shares it.

Keep the [run](core-loop.md) intact. A coffee costs nothing and
heals nothing. Friendship opens up company, games and stories.
It gives no battle advantage or advance news of the next layer.
Keep the straight walk from blue to pink, including a return when
every friend has something to say.

## Where the link could fit

On [the last lower turn](../world/home/lans-hp.md), let the player
keep walking to the [Virus Den](virus-partner.md#the-clearing) or
turn off **one panel before the lawn** for the café. Give each a
separate landing. Keep the Mettaur by the Den. Put a familiar face
on the café side and change the approach name to **To NetCafe**.
Walk MegaMan back off the café pad to the bend facing home,
clear of both triggers.
Leave the blue pad and the pink route exactly where they are.

I tried a direct crossing of the lawn first. At world y = 80 the
straight line clears the Den. At y = 85 it fires the warp. The
earlier fork gives a whole panel to turn in. It would displace a
planter when the Den is open.[^home][^test]

Inside, try the [Green Area 2 NetCafe desk](../world/level-design/props.md#counters-built)
at the back. Endless already uses it for the Net Dealer in Green.
Put friends facing each other in front of it so the eye goes to
them first. Check the room at 240×160 with both tables busy. Can
someone spot the empty chair, tell who's talking and get back to
the exit without opening a shop or starting a game? The floor,
seating, cast and counter still need a live check with the player's
ROM. Check that the new link has room for a warp of its own.
The Den already uses the seventh entry, after jack-out and the
five [route entries](../world/home/lans-hp.md#what-the-pads-do).

## What I'd try first

Start with Roll, GutsMan, the chair and one coaster game. Try the
same club story twice, once each way. After a gap, can the player
say why GutsMan has set the table that way? Do they want to go in
just to see who's there? If taking away all scores makes the visit
pointless, work on the company before adding another game.

* **Only chat.** Never play a round. Ask for the same friend, then
  change plans. The friend can still make the first move. With
  the shop group present, look for Glide and Tab's Navi setting
  up their own match.
* **Leave it for later.** Pass the link, lose, save and continue.
  The promised meeting survives exactly once. Re-entering the
  room leaves the same people there. A missed invitation never
  blocks another friendship.
* **Walk past.** Try an existing profile and a new one, with and
  without the Den. Check both landings, the guide, direction home
  and the full route to pink. Check that the ordinary dive,
  [typed seeds](meta/seeded-runs.md) and [weekly competition](meta/weekly-net.md)
  play the same with a full café and an empty one.

The open calls are when Roll opens the link, how to show a saved
invitation and whether the player wants a regular game to shape
a later visit to school. I'd settle those from the first return
to a table somebody else has already set.

[^brief]: The owner's idea is a personal meeting place on the Net with casual conversation and games, alongside scripted outings.
[^research]: [Friendships between adventures](../research/friendship-in-games.md) covers the café, ambitions and comparisons. [Lan's friends](../research/lan-and-friends.md) covers Dex's little brother, the two school groups and the Navis' voices.
[^pitch]: Original draft scenes and dialogue. No progression rule, portal location or minigame is settled.
[^home]: In `src/map/hp_garden.c` the last crossing reaches panel (4,1) with either lawn. Check `hp_turn` at x ≥ 256 and the lawn label in `src/director/home_hp.c` before adding the bay. The planter in `src/map/hp_tiles.c` sits at (208,48).
[^test]: On the 32-unit grid, add (5,1), (6,1), (6,2) and a two by two landing at (7,2). Model a second pad like the Den at (256,96). Walk from (144,0) via (144,48), (208,48), (208,80) and (256,80) to its centre. Shifting that path by the same amount on both axes from −15 to +15 cleared the Den's `pad_art_on` and guide radius on all 31 paths. Return at (208,80) clears both pads. This checks sampled coordinates only. Movement, tile budgets, art, return hints and saves remain untested.
