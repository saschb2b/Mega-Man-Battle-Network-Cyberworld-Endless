---
type: Design
title: "Save me a seat"
description: "A NetCafe off Lan’s HP where MegaMan can drop in on friends, pick a game together and see what they did while he was away."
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

**Development preview.** This is off by default. Published builds
cannot open it. See [the development flag](../devtools/dev-menu.md#friendship-preview)
for the opt-in and test starts.

## A place to go on an ordinary day

After a guardian encounter, look for **The ducks!** from Mayl
in the PET. A loss counts on the next visit home. During the day,
talk to her at the LevBus in Central Town, then check the blue bird.
Choose which group to see first. Roll opens the NetCafe right away.
From the boardwalk in [Lan's HP](../world/home/lans-hp.md#what-the-pads-do)
take the last turn down, then the path off the side before the lawn.
Look for a steaming cup beside the spinning coffee ring. The café
stays open at night and offline. It needs neither a BtlrCard
nor news of Bass.[^brief]

| Stop in town | Company on the Net | What to come back for |
| --- | --- | --- |
| Mayl at the bus | Roll | An interview or a music request |
| Dex in class 6-1 | GutsMan and Mick's Navi | A shy club member and Mick's first lesson |
| Yai at AsterLand | Glide and Tab's Navi | A chance to play and a second shop window |

After both stops, Lan can call everyone to the bird. See
[By the Ducks](by-the-ducks.md) for the story behind the walk.
The [BN6 NetCafe regulars](../research/friendship-in-games.md#the-netcafe-already-has-regulars)
gave us the idea for friends with a regular table.[^research]

**At the counter**, ask Mr.Prog for cybercoffee, find out who's
here or leave a name for next time. The first cup is free and so
is every other one. Change the name any time. The PET keeps the
invitation until the two meet. A new homecoming changes the company.
Walking through the link again or continuing a save keeps the visit.

**Talk** to choose a habit. After a trip away, hear what that
friend has been working on. A confidence can lead back to a
particular person in town. Follow through and the friend starts
saving a seat for MegaMan. **Our plans** lets him choose a different
habit, invite the same friend back or talk about his last dive.
A group reunion opens the offer of practice after a loss, subject
to the Lab's normal checks.

## The room

From the blue ring, walk straight along the wood floor to the reading
corner. Mr.Prog serves cybercoffee on one side of the aisle. Two
small tables face the counter. The friends can spread out around
the low table in the lounge. The motorcycle print on the wall comes
from Lan's bedroom. The room takes its seating and woodwork from
the school and its counter and stools from the Hikari house. Tall
leaves from Green Town frame the books at the end wall. A flowering
plant and a trailing vine mark the opening into the lounge. Beyond
the boardwalk, steam rises from cups on a pale coffee background.

[Starbucks’ coffeehouse photos](https://about.starbucks.com/stories/2025/starbucks-coffeehouse-designs-enter-a-new-era-take-a-look/)
suggested using rugs to group different kinds of seating. The floor
plans in [ArchDaily's café survey](https://www.archdaily.com/980157/beans-and-beams-17-projects-that-explore-the-design-elements-of-coffee-shops)
helped separate the route through the room from the people queuing
at the counter.

**Play** opens the guest's own game. The field waits during the
round. B returns to the table. R takes the link home from the café.
A replay stays with the same friend. The games cost nothing, award
nothing and never change what friends have promised each other.

| Guest | Game | How to play |
| --- | --- | --- |
| Roll | Net Tag | Watch her glance. Pick a stair with left or right, or the bridge with up or down. A commits. Guard first, then run past her. She can bluff. |
| GutsMan | Guts Quake | A starts five slams. Move up or down to the row without cracks. The arrows point to it. |
| Glide | Wind Patrol | Choose a row with up or down. A blows one Catack back three panels. The others advance one. Push all three off the far side before one reaches red. |
| Mick's Navi | Fire Crew | Move with the pad. Press toward a fire to face it and A to spray. A rock stops the stream. Clear all three fires. |
| Tab's Navi | Rush Order | Read the request, then press A to cover it. Choose chips with left and right and pack them with A in the order shown. |

## Story treatment and ideas for later

The following sketches give the characters' reasons and examples
of how to develop them further.[^pitch] The current room uses
BN6's own furniture, plants and field actors. The invitation
lives in the mail. A physical chair with a name on it and a race on
the outdoor stairs are future ideas.

## What changes between friends

Lan and Dex are already old friends. The question is what they can
count on each other for **now**. I'd let a player see that in the
last thing they agreed to and who takes the next step. These are
writing cues for one friendship, with examples of what the player
could read in the [PET](pet.md#e-mail-dads-lab).

| What changed | What the player did | What comes back |
| --- | --- | --- |
| Back in touch | Brought Dex to club with Mayl | GutsMan invites MegaMan to the big table. |
| A habit together | Agreed to a rematch or a partnership in a chat | He sets it up next time. His note reads “Rematch at our table!” |
| In confidence | Stayed to hear why Dex is hanging around after club and made a plan together | Dex asks Lan to come early. His note reads “Just us first,OK?” |
| Both take the lead | Turned up for that plan and saw Dex take it further | GutsMan saves the seat. Now MegaMan can ask him to bring a newcomer or keep the table for two. |

Each step shows **how close** they are. Their plans for club say
**what kind of friends** they've become. A regular game could mean
a challenge or a partnership. Either can
lead to the same confidence. Give the player a natural way to ask
for a change next time. Remember the first choice.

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

A preview file keeps these memories across personal dives. A repeat chat, a win, a
gift or another lap through the portal earns no credit. Time away
costs nothing. There is no romance route, daily obligation or
competition for a best friend. Favouring one person changes whose
story you know best and who comes looking for you.

## Two players come back to Dex

After the [school visit](by-the-ducks.md#school-first-gives-megaman-a-teammate),
GutsMan asks whether they're playing against each other or on
the same side. Either answer sticks. A player can make that
choice without ever trying Guts Quake.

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
  let their new partner pick the next game. Glide's already pulled
  up a third chair.

Let the table suggest the plan and Dex ask Lan if he wants to try
the other way. The choice at school is Lan's. Either way, when the
kid comes back of his own accord, Dex spots somebody else standing
by the door and goes over. There's the first hint of the mayor
he'd like to be.

A few visits later, MegaMan has a lousy dive. GutsMan offers a
rematch or saves a seat beside him, whichever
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

Each guest brings a different piece of their history. The five
rounds and their rules are original to this preview.

* [Roll challenges MegaMan to tag](../research/lan-and-friends.md#what-to-listen-for)
  before a tournament in Red Sun. This time they swap roles.
* [GutsMan's hammer](https://gamefaqs.gamespot.com/pc/402921-mega-man-battle-network-legacy-collection/faqs/49840/boss-data)
  gives the player a reason to watch the ground. With BN4 alongside
  Gregar he winds up and strikes in person. With Gregar alone,
  he calls the same waves from a portrait.
* Glide gets to try his [advice on the ACDC BBS](../research/lan-and-friends.md)
  about using Wind on Catacks. Nobody has to rush an answer.
* [Mick's Navi worries about Mick in the fire](../research/lan-and-friends.md#mick-and-tab-already-have-a-life-in-central-town)
  and denies helping afterwards. See how quickly he comes up with
  a drill for next time.
* Tab once missed an outing to cover the shop. His Navi has a
  reason to ask MegaMan for help with a customer's order.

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

## Where the link fits

At world y = 80 a direct crossing clears the Den. At y = 85 it
fires the warp. The earlier fork gives a whole panel to turn in
and replaces the planter at the bend.[^home][^test] The eighth
warp takes MegaMan to a separate room. Its walls follow the
furniture. The house counter keeps its foreground over Mr.Prog.
The cups, beans and steam outside use BG3. The map keeps Lan’s
two pad animations and cycles the backdrop’s own bank separately.
See [map graphics](../rom/graphics.md) for the original records.

## What I'd try first

Try the club story twice, once each way. After a gap, can the player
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

[^brief]: The owner's idea is a personal meeting place on the Net with casual conversation and games, alongside scripted outings.
[^research]: [Friendships between adventures](../research/friendship-in-games.md) covers the café, ambitions and comparisons. [Lan's friends](../research/lan-and-friends.md) covers Dex's little brother, the two school groups and the Navis' voices.
[^pitch]: Original draft scenes and dialogue. See the first section for the current rules.
[^home]: In `src/map/hp_garden.c` the last crossing reaches panel (4,1) with either lawn. See `hp_turn` and the bay label in `src/director/home_hp.c`.
[^test]: On the 32-unit grid, add (5,1), (6,1), (6,2) and a two by two landing at (7,2). Walk from (144,0) via (144,48), (208,48), (208,80) and (256,80) to the centre. Shifting that path by the same amount on both axes from −15 to +15 cleared the Den's `pad_art_on` and guide radius on all 31 paths. See `tests/scenarios/netcafe.py` for the live route.
