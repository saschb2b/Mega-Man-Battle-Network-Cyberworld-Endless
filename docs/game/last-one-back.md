---
type: Design
title: "Last one back"
description: "Dad trusts each of Lan’s friends with a job on the deep Net. Follow the rescue drill, the cornered Navis who pay with GutsMan’s chip on every dive, and four other assignments."
tags: [game, design, events, friends, netcafe]
status: draft
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T22:35:00Z }
sources:
  - resource: "Owner’s request of 21 December 2026 for friends with a purpose on a dive, each taking a part of their own side objective while MegaMan fights"
  - resource: "Owner’s decisions of 21 December 2026 on a safe club exercise, GutsMan’s opening hammer, Dad’s rescue assignment and occasional escorts on deeper layers"
    author: human:saschb2b
  - resource: "Owner’s request of 21 December 2026 for jobs based on the potential Dad sees in each pair and for a link animation in place of a sliding companion"
    author: human:saschb2b
  - resource: "Owner’s choice of optional meetings with a reply that changes the reunion and the next café visit"
    author: human:saschb2b
  - resource: "Owner’s objection of 22 December 2026 to the first jobs of Mick and Tab, a class and a counter: Dr. Hikari wants somebody out of the Endless Net"
    author: human:saschb2b
  - resource: "Owner’s approval of 22 December 2026 of a real fight on 7 and 16 for GutsMan’s chip, for that dive alone, and his reminder that players come back to a finished friendship and still expect something"
    author: human:saschb2b
  - resource: "src/director/patrol.c, patrol_rescue.c, patrol_floor.c, duty_words.c, patrol_words.c, patrol_lines.c, patrol_draw.c and tests/scenarios/netcafe.py"
    title: "The rescue drill, the cornered Navis and the walk back up"
  - resource: "docs/research/lan-and-friends.md and docs/research/friendship-in-games.md"
    title: "ACDC BBS posts, the kids’ plans after graduation and the split fight in BN5"
  - resource: "docs/game/netcafe.md and src/director/friend_words.c"
    title: "The two ways Lan makes room for the newcomer in 6-1"
---

# Last one back

In the [friendship preview](../devtools/dev-menu.md#friendship-preview),
Dad asks Dex and GutsMan to bring lost Navis back up the Endless Net.
Dex has won plenty of battles. Getting somebody else home safely is
new to him. He asks Lan for a practice match.

## The second chair

After [Dex’s invitation](netcafe.md#dex-writes-to-lan), Lan makes
room for a shy club member. He can challenge Dex to draw the crowd
away or sit next to the kid. Either way, the next time we meet the
kid’s Navi, he’s volunteered to play the lost traveller in a drill.
GutsMan is already counting heads. There are two Navis. He gets three.

Dad’s **Rescue duty** letter tells Lan where to find them. Dex says
what the job is in class too. Reading the letter is optional.

GutsMan [recruits a patrol on the ACDC BBS](../research/lan-and-friends.md#lans-friends-in-acdc-town-and-cyber-city)
and Dex [wants to be mayor](../research/friendship-in-games.md#the-netcafe-already-has-regulars).
The rescue duty is our story for them. It gives Dex a neighbour to
look after and GutsMan a reason to be several layers down even when
MegaMan is busy elsewhere.

## Take a side

Look near the entrance of an ordinary layer on a personal dive.
Walk past to leave the invitation open, or talk to GutsMan.

| MegaMan takes | GutsMan takes in the opening exchange |
| --- | --- |
| Front | The Gunner behind MegaMan. Two Mettaurs stand in a row ahead. |
| Back | The Mettaur in front. MegaMan turns to face two Gunners in separate rows. |

GutsMan links up with MegaMan in a flash of gold. They start back
to back in the middle of Liberation’s **Surrounded** field. GutsMan drops in, hammers his flank and gets out of the way.
He uses the same BN4 battle animation as in [Guts Quake](netcafe.md#what-they-play).
That’s his one scripted strike. MegaMan finishes his own side with
the dive folder. The [Battle Lab](battle-lab.md#the-battle) restores
the snapshot after a win, loss or retreat. HP, chips, currency,
battle counts and the route stay as they were. Try again after a
loss or leave the club to it.

L and R turn MegaMan between the two flanks, so no button is left to
ask for the Custom screen. [It opens by itself](liberation/building/battle-field.md)
on a full gauge, as on a dark layer.

After a win, GutsMan immediately loses sight of the volunteer.

> **Navi** · You told me to follow you!
>
> **GutsMan** · ...I did,huh?

Back at school the kid’s drawing a map for the next lost Navi.
At the café GutsMan remembers the end of the line MegaMan took.

## Who comes back for whom?

At a later guardian layer, GutsMan waits near the entrance alone.
He’s already taken the others home.

> **MegaMan** · Then who are you waiting for?
>
> **GutsMan** · ...You gonna make me say it?
>
> **MegaMan** · C’mon,partner.

If they’re rivals GutsMan calls a race in the wrong direction. If
they’re partners he admits why he came back. He links up again.
MegaMan moves freely and fights the guardian himself.

## This isn't practice

Once the club has practised, somebody gets cornered on **7 and 16** of
the 19-layer cycle. Every dive, however long GutsMan has been a friend.
A lost Navi stands on the lip of the arrival platform with a virus on
either side of him. A gold spark arcs out of MegaMan and GutsMan
appears beside him. Before the reunion he’s already there on his own.

> **Navi** · I KNEW I should’ve turned left!
>
> **GutsMan** · Pick a side! I’ll hammer the other one!

Help or walk past. The green arrow over a virus shows which one the
question is about. Two of the chosen kind stand in front of MegaMan and
one of the other behind him. GutsMan hammers that one in the opening
exchange. The rest is MegaMan’s, on the same Surrounded field as the
drill but with the run’s own HP, folder and RESULT.

* **Win.** The Navi jumps for joy, GutsMan counts to three and says
  thanks with a chip.
* **Run.** The viruses stay where they are. GutsMan calls MegaMan back.
* **Get deleted.** The dive’s over. GutsMan gets the others home.

### What it’s worth

| Layer | Against | GutsMan’s punch | Or GutsMan himself |
| --- | --- | --- | --- |
| 7 | Two families at the strength of act 3’s Servers | GutPnch2, 140 | GutsMan, 80 |
| 16 and further down | The same for the act there | GutPnch3, 180 | GutsMnSP, 100 without a deletion time from BN4 |

The first rescue pays with the punch. From the second Navi home on,
GutsMan offers himself beside it. One of the two, on the
[reward pick’s screen](reward-pick.md). Both come from the player’s
BN4 and take a code the folder can use. A folder already full of
GutPnch2 gets GutPnch3.

The chip belongs to this dive like any other found on it. The friendship
decides who turns up. The layer decides how strong his thanks are. That
keeps the [meta to variety](core-loop.md) even though friends stay for
good. Players win 93% of guardian battles, so the chip has a price:
HP, right before act 3’s layers. GutsMan’s Navi chip alone would have
been weaker than BlastMan’s 120 from act 1. That’s why his punch leads.

What it costs, measured on 22 December 2026 with the test autopilot, its
starting folder and 1000 HP, 40 seeds on layer 7:

| Battle | HP lost, median | Mean |
| --- | --- | --- |
| Ordinary | 100 | 224 |
| Rescue, both sides together | 145 | 216 |
| Rescue, the easier side | 45 | 106 |
| Rescue, the harder side | 310 | 326 |
| A Server’s | 180 | 268 |

So a rescue sits between an ordinary battle and a Server’s, and which
flank to leave to GutsMan is a real question. The autopilot is a poor
fighter. Only the order says something about a player.

### Somebody new every time

Twelve Navis take turns, those who aren’t home yet first. Each has a
cry for help, a story on the way back up and a word GutsMan passes on
at the [café](netcafe.md). One put up a warning sign for himself. A
delivery Navi has a birthday present from last year. A HeelNavi offers
his only BugFrag. Once everybody’s home the first gets lost again.

GutsMan also remembers how the last rescue ended.

| Last time | He starts with |
| --- | --- |
| Never been | This isn’t practice! |
| Everybody home | Another one! |
| MegaMan deleted | You’re OK!! |
| Walked past | You ran right past us last time! |

After a rescue he keeps a seat at the café until MegaMan has heard how
it went. Dex keeps the count in class 6-1 and Mick draws a map for each.

### Where they stand

No one appears on side routes, dark layers, duels, typed seeds, or on
shared and weekly dives. The second floor of each act is
[ProtoMan’s](rival.md). On the layer where the last dive ended
[the last run calls first](progression/structure.md#the-fight-he-lost).
Everybody else appears once that’s settled.

`patrol_rescue.c` looks for a corner within two panels of the arrival.
The Navi goes in its tip and the viruses on the two panels beside it, off
MegaMan’s feet, off the services and inside the first picture where the
floor allows it. `patrol_floor.c` floods the floor with and without
them and turns down any corner that would cut off a way. On 600 layers
(seeds 1 to 100 on 7, 16, 26, 35, 45 and 54) it found one every time.
They have no object on the map. MegaMan goes round them, covers them
from the front and disappears behind them. BN6’s own fades take them
along.

The count of Navis, how the last one ended and what GutsMan has yet to
tell live in the friendship file. The layer’s own flags remember the
win and the chip. A CONTINUE in the middle of the thanks picks up with
“Where were we?” and pays once.

A test set without BN4 has no chip to give. There GutsMan has found
his passenger in time and only stops for a chat.

## Why Dad calls each friend

**All five pairs are playable in the friendship preview.** These
assignments and conversations belong to Endless. The links below
give the moments in the games that suggested each job.

Navis get lost on the Endless Net in different ways. Some call, some go in
circles, some are cornered, some hide and some can’t walk any more.
Dad hears what someone did for a friend and thinks of somebody in
the deep Net who needs that same kindness. He calls while Lan is
there. On a dive, MegaMan catches the Navi in the middle of the job.
A little later he finds out how it went. At the café somebody still
remembers exactly what he said.

### When to look for them

Follow through on a confidence in [town](netcafe.md#a-place-to-go-on-an-ordinary-day).
The operator takes Dad’s call at the end of that visit. Friends
who already reached that point in a previous preview can start on
the Net. There’s no need to change a habit or win a game.

| Which assignment | First meeting | Meet again |
| --- | --- | --- |
| Mayl and Roll or Mick and his Navi | 1 | 10 |
| Yai and Glide or Tab and his Navi | 4 | 13 |
| Dex and GutsMan after the drill | 7 | 16 |

These are positions in a 19-layer cycle. One friend can visit an
entrance. The two of a pair take turns from dive to dive, and further
down it’s the other one. A pending reunion takes priority over a later hello,
and a layer keeps whoever was there. The drill can
still take place at an unclaimed ordinary entrance. The same exclusions
as for [the cornered Navis](#where-they-stand) apply.

Walk on or close the question to leave it open. Both replies work.
The answer lives in the friendship preview, so a later dive can pick
up a conversation even after a loss. Another friend can start work
in the meantime. Finishing the reunion frees the early meeting for
the next friend. Their café greetings wait independently until the
two sit down together. After that, a short visit on the deeper floor
shows how the job is going.

For now these four visits leave the battle, route, inventory and
rewards alone. Nobody opens an existing lock. The choices change what
somebody does next and what they remember about MegaMan. A short run
ends at 9 and never sees the second meeting.

### Dex and GutsMan bring people home

> **Dad** · Dex checks who’s missing. GutsMan goes back for them.

Dex noticed the empty chair in 6-1. GutsMan’s strong enough to stand
between a lost Navi and a pack of viruses. Their shy volunteer learns
the way well enough to draw it for somebody else. After the exercise
GutsMan still comes back for MegaMan.

### Mayl and Roll answer the night phone

[Mayl gives Lan time to speak. Roll goes out and gets a pass](../research/lan-and-friends.md#mayl-and-roll-get-tired-of-waiting)
so the two can visit. When Dad mentions a caller who keeps hanging
up, Mayl says she’ll wait. That’s why he called. Roll hums to the
quiet line. This time the caller stays.

* **Tell a story.** MegaMan gets as far as Lan getting up early.
  Somebody laughs. On the way down, the caller still wants to know
  whether Lan got to school on time. At the café it’s MegaMan’s
  turn to be the sleepyhead.
* **Hum it again.** The caller sings the next part. Later he’s
  taking requests with Mayl and Roll. A second heart answers Roll’s
  first. Back at the café, somebody’s requested MegaMan himself.

### Yai and Glide find out where the signs went wrong

[Yai organises an outing. Glide checks the details](../research/lan-and-friends.md#yai-and-glide-make-plans-for-everybody).
Dad trusts Yai to question his map. She’s already corrected him
twice. Glide tries to follow two signs pointing opposite ways home.

* **Take notes.** Glide asks everybody to look away. He finally
  gets lost and catches the tall sign hiding the short one. Yai
  prints his name on the map, along with MegaMan’s sketch of him.
* **Go first.** MegaMan picks the wrong turn. Glide quietly admits
  he did it twice. They lower the arrow and ten travellers get
  home. One comes back for an autograph.

### Mick and his Navi find the ones who hide

[Mick leaves Lan a clue on a wall and his Navi helps with the fire](../research/lan-and-friends.md#mick-and-tab-already-have-a-life-in-central-town).
Some lost Navis go quiet when Dad calls their names, and he asks
Mick what he'd do. Sit down close by, says Mick, and look the other
way. On the Net somebody's hiding right behind his own Navi. He says
he's a wall.

* **Look away.** After a while he asks whether MegaMan's still
  there, and comes out. Next time he's found three more, and nobody
  is allowed to look. At the café somebody's under the table.
* **Hide with him.** Who are they hiding from? From MegaMan. Next
  time he's the one who jumps out. At the café he counts to a
  hundred.

### Tab and his Navi send a pack down

[Tab misses an outing to cover the family shop](../research/lan-and-friends.md#mick-and-tab-already-have-a-life-in-central-town).
Some lost Navis are too tired to walk home. What does he do when a
customer can't come to the shop? He delivers. His Navi packs a lamp
and a blanket for somebody way down there who says she's fine, really.
There's room for one more thing.

* **Pack some cake.** She runs the last two floors and asks for
  more. Every pack gets two slices now. Somebody always finds
  somebody to share with.
* **Write her a note.** One step at a time! She signs it and sends
  it back down with the next pack. So does everybody after her. At
  the café the end of it is still coming up.

### Let their paths cross

After the reunion each of the four has [a job of their own](friend-duties/four-jobs.md)
on every dive they’re on, with something in it for MegaMan. The lost
Navi is the same one for everybody. Whoever Roll has on the phone on 1, or
Mick’s Navi gets out of hiding there, is the one GutsMan finds cornered on 7, and they
know MegaMan.
