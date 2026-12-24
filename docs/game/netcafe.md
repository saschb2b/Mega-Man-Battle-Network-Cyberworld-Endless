---
type: Design
title: "Save me a seat"
description: "A NetCafe off Lan’s HP where MegaMan can drop in on friends, pick a game together and see what they did while he was away."
tags: [game, design, events, home, friends, netcafe]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T07:14:05Z }
sources:
  - id: brief
    resource: "Owner’s request of 21 December 2026 for friendship progression, friends’ own plans and a café through a second portal near the Virus Den"
    author: human:saschb2b
  - resource: "Owner’s decision of 22 December 2026 to dodge each of GutsMan’s punches with one timed step"
    author: human:saschb2b
  - id: review
    resource: "Owner’s review of 22 December 2026: a hazard has to come from somewhere and never pass through MegaMan, nothing counts down in beeps, and every small game needs music"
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

**At the counter**, choose **Coffee break** for cybercoffee or to
hear who's here. **Save a seat** leaves a name for next time.
**Take orders** lets MegaMan run the counter. All the drinks are free. Change the name any time. The PET keeps the
invitation until the two meet. A new homecoming changes the company.
Walking through the link again or continuing a save keeps the visit.

**Talk** to choose a habit. After a trip away, hear what that
friend has been working on. A confidence can lead back to a
particular person in town. Follow through and the friend starts
saving a seat for MegaMan. **Our plans** lets him choose a different
habit, invite the same friend back or talk about his last dive.
A group reunion opens the offer of practice after a loss, subject
to the Lab's normal checks.

## Dex writes to Lan

The two chairs at the back of class 6-1 turn up in three conversations.
This is the first personal invitation after Mayl's walk.

1. **At the table** GutsMan asks whether he and MegaMan are rivals
   or partners today. Choose either. Come home again, find GutsMan
   and listen when he tries to whisper. He sent a message for Dex.
   The news inside is Dex's to tell.
2. **In the PET** Dex asks Lan to come early. A kid ran off when
   Dex asked him to play. When Dex came back for his PET, the kid
   had pulled up a second chair. Dex wonders if he's too loud.
   He ends the letter with “DON'T ANSWER THAT!!”
3. **At school** Lan answers by turning up. If he read the mail,
   Dex catches himself yelling and Lan lets the silence do the work.
   Otherwise Dex shows him the two chairs. Lan can challenge Dex
   to draw the crowd away or quietly sit beside the newcomer.
   Either reply works, regardless of what MegaMan said at the café.
4. **Back on the Net** GutsMan has news of his own. The newcomer
   challenged Dex in front of everyone, or saved GutsMan a seat.
   Changing who teams up next time leaves that memory intact.

Leave the mail unopened or walk away from the desk. Dex can wait.
The [PET](pet.md#letters-from-friends) keeps the original letter.
The whole visit works without playing a round or winning a fight.

Dad asks Dex and GutsMan to bring lost Navis home. His **Rescue duty**
letter points to [Last one back](last-one-back.md), an optional club
exercise near a layer entrance. The new kid volunteers for the drill.
Later GutsMan comes back for MegaMan himself, and they cross paths
again as he guides other travellers up from the depths.

## Catch up after a shift

[Dad calls the other four pairs](last-one-back.md#when-to-look-for-them)
when Lan follows up in person. Listen in on Roll’s night phone,
help Glide check a sign, look away with Mick’s Navi until somebody
comes out of hiding or put something into Tab’s rescue pack. The way
MegaMan helps changes the next meeting deeper down. Finish a conversation at the table to hear
what came of it. A saved seat, a different habit or a new dive
won’t erase the answer. A promised report about a battle comes
first. Talk to the guest again for the rest of the story.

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

**The bookshelves** run along the back wall. Walk along them to
find Cafe Guide, Class 6-1, Joke Books and Odd Books. Each has three
collections of three titles. Read the receipt tucked into Counter
Notes, the folded corner of Mayl's poll or a book in which Lan and
MegaMan argue over the portrait on the left. The *By the Ducks*
album in Dear Reader follows the outings and the reunion. Finishing
a book leaves the cursor on that title. Back returns to its
collection, then to the room. No reading progress goes into a save.

**The teal WC door** between the planters leads to a washroom for
Navis. Try the cache flush and the hand dryer. Only one of MegaMan's
hands fits. Follow the arrow out or press R to return to the café.
The washroom never changes the table, inventory or balance.

**Play** opens the guest's own game. The field waits during the
round. B returns to the table. R takes the link home from the café.
A replay stays with the same friend. The games cost nothing, award
no prizes and never change what friends have promised each other.

| Guest | Game | How to play |
| --- | --- | --- |
| Roll | Net Tag | Watch the heart after Roll’s first step. Pick a side with left or right or the middle jump with up or down. A commits. Meet her at the crossing to tag her, then pick a different crossing from the one she guards. |
| GutsMan | Guts Quake | Start the count with A. The blue panel is the safe one. Tap left or right on STEP to get there before the rocks land. Dodge all five to win. |
| Glide | Wind Patrol | Watch Glide's gate calls. Up or down chooses a bridge. A blows one Catack back three panels. The others advance one. Clear each bridge before a Catack reaches red. |
| Mick's Navi | Fire Crew | Mick’s Navi works the pump. Move with the pad. Face a fire and press A to spray. A rock stops the stream. Put out all three fires to save the Academy Bot. |
| Tab's Navi | Rush Order | Match the icons on the slip with the chips in the case. A covers it. Choose with left and right and pack with A in the order shown. |
| Tab's Navi | Energy Converter | Swap two neighbours under falling jewels. A matching pair clears the pieces between them and charges MegaMan’s shot. |

At AsterLand, Tab's Navi collects the first parcel. The other
friends at the table take turns picking up orders for their
operators. Each brings a different set of chips. MegaMan scans
each one at the register. A rejected chip bounces back beside
the slip so the two symbols can be compared.

### Guts Quake

A practice bout in BN4's Den Dome. One blow takes one bar of
**Tournament Bout**, the song BN4 plays for its matches there.

| Beat | What happens |
| --- | --- |
| **GUTS!** | GutsMan swings the hammer over his head. The panels about to be hit turn yellow. The one beside MegaMan turns blue, with the key to press in front of it. |
| **BAM!** | The hammer comes down. The floor shakes, rocks drop from the roof and their shadows spread over the yellow panels. |
| **STEP!** | The corners closing in on the blue panel meet. Tap now. |
| **CRASH!** | The rocks land beside MegaMan and break in two. |

The song is the only count. No sound counts down to a blow.[^review]
The four words light up in turn, so the picture is enough when the
sound is off.

One fresh tap commits the dodge. It counts within nine frames of the
beat and is PERFECT within three. An early, late or wrong step costs
the lamp and the rock finds his helmet. Keep going. The next blow aims
at the column MegaMan is standing in and always leaves the one beside
it free. GutsMan changes the pattern for a rematch.

The rocks fall down the screen and MegaMan steps across it. None lands
in front of him, so nothing passes through him on its way. If the
touch menu interrupts a blow, it starts over on a new bar line after
two beats of READY and GO. A device too slow for sixty frames a second
skips the ones it missed, so the blows stay on the song's beat.

The hammer, the quake, the rocks and both sounds are
[BN4's own](../rom/bn4.md#gutsmans-hammer).

### Music and wipes

Every small game plays a song of its own from the player's
cartridges.[^review] Pick one for a new game before building it.

| Game | Song | What it has to do with it |
| --- | --- | --- |
| Net Tag | The Net, BN4 | A race across Sky Area |
| Guts Quake | Tournament Bout, BN4 | A match at the Den Dome, and its beat |
| Wind Patrol | Sky Town, BN6 | Bridges high over the Net |
| Fire Crew | Robot Control, BN6 | The Academy Bot's own Comp |
| Rush Order | ElecTown, BN4 | A morning behind the till in a street of shops |
| Cafe Shift | Indoors, BN4 | Everybody at home |
| Energy Converter | BN1 Battle, Double Team DS | An old arcade cabinet |

The scene wipes in over the café as the song starts. The room's own
song waits where it was. A win plays that cartridge's Fanfare while
the winner cheers. Any other result gets a short cue and the song dies
away while the result is up. A or B moves on once it has registered.
Then the café wipes back in with its own music. Between two songs it's
never quiet for longer than that wipe. A song Roll was playing on
request starts again from the top.

Two games end without a verdict. OVERFLOW keeps the cabinet's song on
until A, so there's time to read the score. Cafe Shift plays through
the first sip. Both fade out with the wipe.

The songs follow the music volume, the sounds the effects'. With the
music turned off a win plays the item jingle in place of the Fanfare.
The state's `cafemusic` line names the song, `room` or `request` for
the [scenarios](../devtools/scenarios.md).

## Cafe Shift

Take orders from the friends at the tables and the customers who drop
in between them. The ticket stays beside MegaMan. Choose a base, milk,
sugar and topping with left and right. Confirm each ingredient, then
serve the cup. Up revisits an earlier choice. A mistake takes MegaMan
back to that ingredient and leaves the rest in the cup. There's no
clock or fee. Leaving a drink unfinished keeps that friend next in line.

| Guest | First cup | When they come back |
| --- | --- | --- |
| Roll | Mocha, milk, one sugar and a cocoa heart | Decaf, same heart. The first one ended up on her nose. |
| GutsMan | Black espresso, because tough guys drink it that way | Milk and two sugars. Is Dex looking? |
| Glide | Decaf with oat milk and foam, no sugar | Cocoa in place of foam now that he's off duty. |
| Mick's Navi | Plain mocha with two sugars, one for Mick | Add milk. Mick's idea, of course. |
| Tab's Navi | Espresso with oat milk, one sugar and foam | Decaf. The shop closed early for once. |

These orders belong to Endless. GutsMan's comes from the owner's
Discord conversation. His shock at the first mouthful means you got
it right. The refills last for the current visit. The ideas of
listening to a single guest and making the drink in stages came from
[Coffee Talk](https://store.steampowered.com/app/914800/Coffee_Talk/)
and [Good Coffee, Great Coffee](https://tapblaze.com/gcgc/press/).

## Energy Converter

Choose **Play** with Tab's Navi, then **Energy Converter**.
Move the bracket with the pad. A makes the first swap and starts the
rain. Match a falling jewel to one in its column. A grey block stops
a match, but two grey blocks can clear each other. Keep matching
before the bar empties to add to the chain. When it empties, MegaMan
fires. The fight continues on the same board after each knockout, and
the rain gets faster with every third, up to the ninth. An empty column
still catches what falls on it. Overflow ends the round. The best score
lasts through replays that visit.

The [original matching game](https://news.capcomusa.com/capkel/blog/2019/12/03/original-mini-games-join-brand-new-art-by-keisuke-mizuno-in-mega-man-zerozx-legacy-collection)
and the owner's 30-second clip provided the pattern. At 22 seconds
a pair of grey blocks takes the chain to ten. The next enemy arrives
with 230 HP. The [ZX guide](https://gamefaqs.gamespot.com/ds/931475-mega-man-zx/faqs/71805)
describes the swaps and barriers. Our timing and scoring are an
interpretation. A pair gives two seconds to continue, plus half a
second per trapped piece. Damage is the chain length times the number
of pieces cleared. The first virus has 30 HP and each successor adds
20. Score the damage plus 100 and twice the defeated virus's maximum
HP on a knockout. The opening two swaps can clear nine pieces in four
matches for 36 damage and 196 points. The adventure's random sequence,
chips, HP and friendship stay untouched.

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

A [file of the friends' own](../engine/saves.md#what-travels) keeps these memories across personal dives. A repeat chat, a win, a
gift or another lap through the portal earns no credit. The [Navi Log's
Friends page](meta/achievements.md#lans-friends) keeps the firsts, once
each. Time away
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

Each guest brings a different piece of their history and a game that
goes with it. Tab also brings the arcade game described above.
[`friends=3`](../devtools/dev-menu.md#lans-friends) seats them all for a
test.

* [Roll challenges MegaMan to tag](../research/lan-and-friends.md#what-to-listen-for)
  before a tournament in Red Sun. This time they swap roles.
* [GutsMan's hammer](https://gamefaqs.gamespot.com/pc/402921-mega-man-battle-network-legacy-collection/faqs/49840/boss-data)
  gives the player a reason to watch the ground. His windup and
  strike come from the player’s copy of Red Sun or Blue Moon.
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
heals nothing. Friendship opens up company, games and stories. Nothing
at the café makes MegaMan stronger or tells him about the next layer.
Down on the Net a friend can ask for help and
[thank him with a chip](last-one-back.md#what-its-worth). It costs a real
fight, belongs to that dive and is as good on the first day of a
friendship as after a year. The owner made that call on 22 December
2026. It replaces the earlier rule that friendship gives no battle
advantage. Keep the straight walk from blue to pink, including a
return when every friend has something to say.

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

[^review]: The owner's review of the first rhythm version. Its shockwave appeared at the ropes, slid along the floor and passed through MegaMan while beeps counted down to it.
[^brief]: The owner's idea is a personal meeting place on the Net with casual conversation and games, alongside scripted outings.
[^research]: [Friendships between adventures](../research/friendship-in-games.md) covers the café, ambitions and comparisons. [Lan's friends](../research/lan-and-friends.md) covers Dex's little brother, the two school groups and the Navis' voices.
[^pitch]: Original draft scenes and dialogue. See the first section for the current rules.
[^home]: In `src/map/hp_garden.c` the last crossing reaches panel (4,1) with either lawn. See `hp_turn` and the bay label in `src/director/home_hp.c`.
[^test]: On the 32-unit grid, add (5,1), (6,1), (6,2) and a two by two landing at (7,2). Walk from (144,0) via (144,48), (208,48), (208,80) and (256,80) to the centre. Shifting that path by the same amount on both axes from −15 to +15 cleared the Den's `pad_art_on` and guide radius on all 31 paths. See `tests/scenarios/netcafe.py` for the live route.
