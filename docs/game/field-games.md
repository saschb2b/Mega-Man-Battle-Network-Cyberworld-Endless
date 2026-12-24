---
type: Design
title: "Games for a layer's floor"
description: "Each area of a run plays the game BN6 plays on its maps, whenever a run comes through it (the owner's go of 23 December 2026): which area plays what, the rules all of them keep, the Undernet's lookouts, Green's kitchen, Robot Control's firestorm, Sky's patrols in the dark and the EvilSpirits above every Nest as built, the trick each Link Navi's Cross adds, ChargeMan's train past an act's second layer, the others as refined and what was cut."
tags: [game, design, events, world, story]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T01:07:51Z }
sources:
  - id: brief
    resource: "Owner's request of 23 December 2026 for enrichments, mechanics, stories, chains or lore around the doodads the three ROMs still hold, and the go on the proposals the same day"
    author: human:saschb2b
  - id: audit
    resource: "docs/multirom/doodads.md and docs/rom/field-games.md"
    title: "What the ROMs hold and what was seen running"
  - id: loop
    resource: "docs/game/core-loop.md, ways-on.md, event-playbook.md and progression/structure.md at 61a854e95"
    title: "What players asked for, what the forks offer and what an event should do"
  - id: model
    resource: "A model of the SoulWeapons' rules as measured in the lab, 23 December 2026: 400 fields made for each setting, played by two simple rules, and 60 searched for a way through (scratch scripts, not in git)"
    title: "How hard a field of spirits is"
  - id: census
    resource: "build/host/cyberworld --headless --atlas games:games:60, 23 December 2026"
    title: "480 layers of the Undernet built, their lookouts counted"
  - id: fire
    resource: "build/host/cyberworld --headless --net-biome 11 --atlas games:games:300, and the autopilot through the same 20 layers with the game and without, 23 December 2026"
    title: "600 layers of Robot Control built, their cubes counted, and the battles there"
  - id: dark
    resource: "build/host/cyberworld --headless --net-biome 2 --atlas games:games:200, and the autopilot through the same 40 layers with the game and without, 24 December 2026"
    title: "400 layers of Sky built, their rounds, batteries and switches counted, and the battles there"
  - id: haunt
    resource: "build/host/cyberworld --headless --atlas games:games:120, 24 December 2026"
    title: "408 layers above a Nest built, their fields played by the strikes they were made from and by a player who always takes the biggest"
  - id: train
    resource: "tests/test_train.c, 400 courses of each of the three levels; a model of a player's hands on them and on BN6's three (scratch, not in git); build/host/cyberworld --headless --dev train=1 --atlas games:games:100, 24 December 2026"
    title: "The train's courses driven, and its 600 stops counted"
---

# Games for a layer's floor

**You can see the next battle coming.** A HeelNavi stands off the
walkway. His look is a bracket that lies on the panels in front of him
and swings away again. Walk through it and he shouts, and it's a battle.
Wait for the gap and it isn't. Or walk up behind him.

BN6 built that once, for EraseMan's class, and [nine more games](../multirom/doodads.md#bn6s-own-games)
like it, each for a chapter. The first version of this page wanted them
one by one, here and there. The owner said go and named the risk in the
same breath: "not just sprinkled in as a one-time thing".

So they got a home.

## An area plays its own game

BN6 gives every one of its areas a game. **A run's area plays the one BN6
plays there.** It belongs to the area like its tiles, its viruses and its
[signature rooms](../world/level-design/identity.md). It is there every
time a run comes through, in the short net and the endless one. Someone
who picks Sky over Green at the fork picks the dark over the vegetables.

| Area | What you do there | Whose it is in BN6 | In a run |
| --- | --- | --- | --- |
| Undernet, and every fork's Undernet | Get past the lookouts, or don't | EraseMan's class | **Built** |
| Green and its homepage | Cut a vegetable against the clock, six keys, and eat it | SlashMan's class | **Built** |
| Robot Control | Read the embers, get behind a steel cube before the fire comes | Robot Control Comp | **Built** |
| Sky | Dodge Navis on their rounds, in the light and then without it | ElecMan's class | **Built** |
| The act above a Nest, in any other area | Clear a knot of EvilSpirits with a handful of strikes | The last chapter, Central and Seaside | **Built** |
| Aquarium | Bring a lost Mr. Prog past the sharks | Aquarium Comp | Refined |
| Mr. Weather | Rain, and seven colours to collect on the way | Mr. Weather Comp | Refined |
| Judge Tree | Never step back | Judge Tree Comp | Refined, last |
| Central and Seaside elsewhere | Nothing. Theirs [didn't hold](#what-i-cut) | HeatMan's class | |
| CopyBot and the other homepages elsewhere | Nothing. BN6 plays none there | | |

An act dressed as an older net's area keeps the game of the BN6 area it
stands in for. BN5's Undernet has its lookouts, in BN5's own HeelNavis.
**One game belongs to a place in the run** and not to an area. A Nest has
a beast in it, and [what came up with the beast](#five-strikes) is in the
way there.

What all of them keep to:

- **It takes the place of something.** A random battle, a stretch of
  walk, a heal. It never comes on top. [Pace](core-loop.md#what-it-lacks)
  is the first thing players complain about.
- **You see it before it bites.** The first one stands where you can
  watch it work.
- **Gentle on an act's first layer, in full on its second**, or on the
  risked layer in its place. None on the guardian's layer, on a dark
  layer or in the Glitch layer, which have rules of their own. The first
  act only gets the ones that can't hurt a new player.
- **No lock, no gathering, no currency.** [Eight kinds of lock](core-loop.md#what-has-grown-that-should-not-have)
  are enough. You can always walk past.
- **The ROUTE screen says it.** The Undernet's row reads
  "Lookouts,better data". Green and Robot Control have no room left in
  theirs, so MegaMan has it on his nose or under his feet:
  "Sniff,sniff... Fresh veggies!?", "Ouch! This pad's hot,Lan!" Sky's he
  hears or doesn't see: "Footsteps... There's a patrol!", "It's
  pitch-black in there,Lan!" Above a Nest it's "Brr... I feel something
  evil,Lan!" At home, where a way is a whole act, the line under its name
  is the game: "Lookouts", "Fresh veggies", "Firestorm", "HeelNavi
  patrols", "EvilSpirits".
- **Nobody comes while you read the map.** Stand still with it open and
  every lookout, storm and patrol waits. Walk on under it and they don't.
  It isn't a cloak.
- **One switch**, Area games among [the extras](meta/extras.md).

None on [the week's dive](../online/shared-dive.md). A crew shares its
battles there, and that goes through the random roll these games replace.
Whether it could have some of them is issue #1419.

## The Undernet's lookouts

**There are no random battles on their layers.** Four lookouts stand on
an act's first Undernet layer, five on its second and on a fork's. A
battle there is a mistake you made or a fight you picked.

- **He has one line.** Up to four panels, along a walk and not across
  one, because a runner is through a crossing before a look takes hold.
  His post goes where the most walking is: the way to the exit, then the
  walk to blue and purple data, then green. That is why nobody has to
  guard the good data on purpose. The good data's walk is watched.
- **He keeps a beat.** 88 frames on his line, 88 turned away. A runner
  crosses four panels in 64 of them, a walker needs 128 and has to know
  where to stop.
- **Twenty frames in his look and he has you.** BN6's own number. The
  first on a layer shouts ("Heh heh heh... I see you,kid!"). After him
  it's only the mark over his head, and the battle.
- **Seen**, you fight the battle the layer would have rolled next, on
  even ground, for its usual pay.
- **Walk into him from where he doesn't look** and the same battle starts
  with a column of his ground already yours, BN5's wide field. That is
  the third way through, for a folder that wants the fight.
- **He's gone after it.** Beaten once, his line is free for the visit.
- **Nobody sees MegaMan for two seconds** when he comes back from a
  battle or a CONTINUE, or while a box or a choice holds him.
- **A SneakRun hides him** from all of them while its walk lasts, about
  three layers. The SubChip was for sale all along and [did next to
  nothing in a run](economy/subchips.md).

Sneaking past pays nothing but the HP you still have. Someone short of
chips walks into the light on purpose. Someone at 40 HP counts the beat.
Same floor, no menu between them.

So a layer can be left without a battle now, against
[the battle floor](progression/structure.md#the-battle-floor-26-october-2026).
The owner allowed it for these layers.

### Where they stand

Over 60 runs, 480 layers of the Undernet: four of them on most first
layers (67 of 120, 35 with five), five on most of the risked ones (220 of
360). Their lines cover 14 to 15 panels in a hundred of the way. No two
stand closer than five panels. None watches the arrival, a talker's
side, a stair or a pad. The map's build moves floor its tiles can't
draw, so it has to leave a lookout's post and line alone
(`layer_keep_game`). Before it did, 98 of 2,079 stood over nothing.

### The rules under it

`src/net/net_lookouts.c` measures the walks from the arrival and picks
the posts, from the layer's seed on numbers of its own. A layer without
them is the same layer (`tests/test_games.c`). BN6's own object turns
them, draws the bracket and sees MegaMan (`src/layer/lookouts.c`). Its
two scenes are ours, so nothing of EraseMan's story runs. Who is gone
stands in BN6's event flags and so in the run's save. The director
(`src/director/area_game.c`) turns a look into the layer's battle.

One thing had to change in BN6's code. Its class deletes a lookout with
A. MegaMan could run straight through one and nothing happened. Now any
touch counts ([the record](../rom/field-games.md)).

## Green's kitchen

**The Recovery Mr. Prog has no patch here.** He has vegetables. "NO
PATCHES HERE! JUST FRESH VEGGIES!" Two of them stand a few steps from
him, and A in front of one starts BN6's own game: six keys on a band, and
a clock. MegaMan eats what he cut, on the spot.

A patch gives half his HP to anybody who asks for it. This gives what you
can cut.

- **Five grams a key, ten more for all six in time.** A whole one is
  forty grams and a third of MegaMan's max HP. Two clean cuts give him
  more than the patch did, one gives him less, and a vegetable that
  spoils is worth nothing.
- **The keys get harder where the run does.** A cabbage on an act's first
  layer, arrows alone, five seconds. A carrot on its second, A and B with
  them, four seconds. From the second cycle on it's a radish, L and R
  too, in three. BN6's three floors in BN6's order.
- **It waits for you.** At full HP MegaMan leaves it standing ("I'm
  full,Lan! Let's save it."), and what's cut stays cut, through a battle
  and a CONTINUE.
- **You can walk past**, take one, or take both. A cut lasts about eleven
  seconds with BN6's own scene round it.
- **His patch comes back** with the Heals helper on, which promises one
  as often as asked, and while a request's vow forbids it.

A run meets it on every Green act's second layer, where the patch always
was, and on a first one whenever a Recovery Mr. Prog stands there. Not
before the guardian. His patch there is the full bar and the fight is
measured for it. From the third cycle on
[he isn't sure to be there](progression/structure.md#later-cycles), so neither are
they.

Over 60 runs, 26 of 38 layers of Green and its homepage had a Mr. Prog,
and all 26 their two vegetables. `src/net/net_kitchen.c` walks out from
him and takes the nearest panels with room beside them for MegaMan, eight
steps at most, or 24 where his platform is full. They stand two panels
from everybody, or an A meant for a cabbage starts a chat. What's cut
stands in BN6's event flags and the grams in its RAM, both in the run's
save. The scene round the game is ours (`src/layer/kitchen.c`), so
nothing of the class' story runs.

On one layer A did nothing at all. BN6 has 32 places for bodies that can
be touched, fifteen Navis take thirty of them, and the vegetables come
last. The Undernet's lookouts had the same hole. On a crowded layer
MegaMan walked straight through them. Now only what stands near him
takes a place ([the record](../rom/field-games.md),
`src/emu/map_bodies.h`).

## Behind the cube

**Robot Control burns.** MegaMan comes up to a steel cube, the floor goes
red and embers fly in from one side. The fire comes from there. "Quick!
Behind that steel cube!"

It comes in rows, over the whole floor. The cube stops what hits it, and
the panel behind it is the one place on the layer that stays cool.

- **The cube sets it off.** A storm starts when MegaMan is within four
  steps of that panel, so there's always a cube to run to and time to
  get there. One storm a cube. After it the cube is furniture.
- **The embers are the whole puzzle.** They fly the way the fire will.
  The seed picks the side, and it's another one at the next cube.
- **Two and a half seconds** on an act's first layer, two on its second,
  one and a half from the second cycle on. With the fire and the floor
  cooling down a storm takes 4.7, 4.2 or 3.7 seconds.
- **One cube on a first layer, up to three on a second.**
- **One flame and it's over.** It takes a twentieth of max HP and never
  the last one. Reading it wrong is quick.
- **It stands in for battles.** Nothing attacks during a storm, and the
  walk to the next battle begins anew after it. The layer still owes
  [the one every layer owes](progression/structure.md#the-battle-floor-26-october-2026).
- **It never hits a MegaMan who can't move.** A chat holds the fire. A
  shop or a battle ends the storm. A raised floor is above it.

Does it really replace something? The autopilot walked straight to the
exit of the same twenty layers with the game and without. Second layers
had 1.00 battles with it and 1.30 without, first layers 1.05 and 1.20.

### Where they stand

Over 300 runs, second layers had three cubes 177 times, two 70 times and
one 53 times. Robot Control is small platforms on thin bridges, and the
rest have no room for more. None of the 600 layers was left without one.

A cube stands off the way with its cool panel three steps from it at
most, and beside nothing it could hide. Two cool panels are nine steps
apart or more. They have to be. On an early build two cubes stood close
together, only the first ever counted, and MegaMan walked past the other
as if it were painted on.

### The rules under it

`src/net/net_firestorm.c` finds the places from the layer's seed. From
there it is BN6's own storm, its cubes, flames and red floor, fed with
our places (`src/layer/firestorm.c`). An act dressed as one of BN4's
comps stands on another of BN6's maps and burns all the same.

Two things didn't survive the move. BN6 calls MegaMan hit when any flame
is on the screen, unless he stands on a trigger its maps have behind
their cubes. Our floors have none, so the engine looks where the flames
are and where he is. And BN6's embers lie in the tile layer that holds
the upper half of our floors, so the engine draws the same sparks over
the frame (`src/director/embers_draw.c`, [the record](../rom/field-games.md)).

## Lights out

**HeelNavis walk their rounds in Sky, a lantern in hand.** Nothing else
attacks there. On an act's first layer you see them come. On its second
the power goes out, two steps after you arrive, and all you have is the
light MegaMan carries.

- **A round is a line there and back, or a box**, five panels at most
  or four by three, laid where the most walking is. Three of them on a
  first layer, four on a second. Where one walks along with you there is
  always floor beside him, so you can let him by.
- **He has whoever he touches**, and doesn't look ahead. His round is
  the whole puzzle, and it's the same every time. He goes two thirds of
  MegaMan's walk on a first layer and his walk on a second. Running beats
  both.
- **Run into him from behind** and he's the one surprised, with a column
  of his ground yours, like [a lookout](#the-undernets-lookouts). With a
  SneakRun every meeting is one from behind.
- **From the front it's an even battle**, and in the dark it costs you a
  size of light, of five. You arrive with three. The last one stays.
- **A cyberbattery fills it, and the second one brings the power back**,
  for good. They lie a few steps off the way, one in each half of the
  layer.
- **A floor switch lights everything** for as long as MegaMan stands on
  it. It's on the way itself. Stand, look round, remember, walk.

BN6 draws one circle round MegaMan and black round that, and I played it
that way first. Walking into a Navi you couldn't have seen isn't a
mistake, it's luck. **So whatever you decide about shines**: the
lanterns, the batteries, the switches, the pads, everybody who sells or
heals. A lantern coming round a corner in the dark is the best picture
this page has made so far.

What doesn't shine is the Mystery Data. The arrow for the way on stays
and so does the map, which only keeps what your light has touched. The
dark costs you what lies off the way and never the way itself.

Does it replace something? The autopilot dodges nobody and walked
straight to the exit of the same forty layers. First layers cost it 1.75
battles, 1.25 without the game, and dark ones 1.90 and 1.40. That is the
worst a layer does to you, and every Navi you let pass comes off it. I
had four rounds on the first layers too. They came to 2.45, so one went.

### Where they walk

Over 200 runs, 400 layers of Sky: three rounds on most first layers (171
of 200, the rest have two), four on most dark ones. They cover 30 panels
in a hundred of the way. The dark layers all had their two batteries, and
190 two switches. The other ten are too small for a second one worth
standing on. No round goes over the arrival, a talker's side, a stair or a
pad, and no two touch.

### The rules under it

`src/net/net_blackout.c` lays the rounds, the batteries and the switches
from the layer's seed, over the same count of the layer's walking the
lookouts go by (`src/net/net_traffic.c`). BN6 writes a round as a short
list, walk this far, wait, start over, so one follows any floor. Its own
map objects walk it, are picked up and are stood on
(`src/layer/blackout.c`), and its gauge in the corner, a bulb and five
cells, tells the light. Who is beaten, what was taken and whether the
power is back stand in its event flags.

The dark is ours (`src/director/blackout_draw.c`), because BN6's knows
one circle. It lies over the world and under the text, HP and gauge, it
breaks up and fades to white with BN6's own picture on the way into a
battle, and it works over [depth lighting](../engine/voxel.md) and the
3DS's two eyes. An act dressed as one of BN4's or BN5's areas has its
rounds and its dark too, wherever Sky stands in for it.

## Five strikes

**The two layers above every Nest are haunted.** The floor pulses red,
BN6's song for it is on, and off the way a knot of EvilSpirits hovers.
They hold their panels and don't move. MegaMan has the SoulWeapons: a
knife for the panel ahead, a sword for two, an axe for three across, a gun
for the third one ahead. One of each or two, and that's all he gets.

- **A strike takes a level off everyone it covers.** A red one goes in
  one, a yellow one in two, a blue one in three. **From behind any of
  them goes at once.**
- **Whoever is left beside MegaMan bites**, a twentieth of max HP a level
  and never his last one.
- **Six red ones and three strikes** on an act's first layer. Nine and
  five on its second, some of them strong. One knife more than it takes,
  every time.
- **Battles go on until the last one is gone.** Then the floor and the
  song are the area's own again and nothing attacks there any more.
- **They break up into BugFrags**, one each and one for every strike
  left: seven on a full first layer, ten on a second. The act's NaviCust
  vendor stands on that second layer and takes nothing else.
- **Out of strikes?** Whoever is left stays, and so do the battles. The
  exit is where it was.

They're never on the way itself and no floor lies behind them, nor any
Mystery Data. Someone in a hurry walks past a red floor and hears the
song. Someone who stops for them has a puzzle for a minute, a layer
without battles after it, and something to spend.

### Why above a Nest

BN6 lets them out when the beasts wake: "along with the Cybeast,Evil
Spirits and ghosts came up and are blocking the road!" There it is
Central and Seaside, and that was my plan too, from the second cycle on.
It was a bad one. Most runs never see a second cycle, so most players
would never have met them.

**A run has its beast at the bottom of every cycle.** What comes up with
it belongs on the floors right above. That's layers 7 and 8 of the short
net, 16 and 17 of the endless one and of each cycle after, whatever area
the run has there. An area that has a game of its own keeps it. The
Graveyard had none and now has the best reason of all of them to be
creepy.

And it's the first thing on the way down that says a beast is there.

### Nobody asks, nobody cheers

BN6 asks "Attack with this?" before every strike, and after a good one
MegaMan and Lan have a word about it. Five strikes are five decisions and
the aim shows each of them, panel by panel, before it happens. So a
strike is A, A. It takes three seconds from the aim to walking on. One
word when he first comes near, one when they're gone.

An A means a strike when MegaMan looks at one he could hit. Turned to a
Net Dealer beside them it's the dealer's, as ever.

### How hard

A field is made backwards. The last strike comes first and its panels
are filled, then the one before it, from a panel MegaMan can still walk
on from with nobody beside him. So **there's always a way that costs
nothing**, and a knife to spare on top of it.

Over 120 runs, 408 layers above a Nest, one had no room for any. Always
taking the strike that hits the most clears 202 of the 203 first fields.
It clears 98 of the 204 second ones, and whoever plays that way is bitten
for two levels on the way. **The puzzle is the other half.** Before
building it I had two simple players at 400 fields a setting:

| Nine spirits, five strikes, 5 by 5 panels | Takes the biggest hit every time | Wastes no panel |
| --- | ---: | ---: |
| All of them red | clears 79%, bitten for 14 HP | 89%, 6 HP |
| A third of them strong, to be hit from behind | 47%, 26 HP | 62%, 15 HP |

### The rules under it

`src/net/net_spirits.c` makes the fields from the layer's seed. From
there it's BN6's last chapter: its spirits, its aim, its bites, its red
floor and the four counters in the corner, fed with our places and our
strikes (`src/layer/spirits.c`). The scene round a strike is ours, with
our words. A ring of walls round each spirit holds MegaMan off it, the
way BN6's own maps do, and goes when the spirit goes
(`nm_spirits_place`). An act dressed as an older net's area turns red the
same.

Who is gone, the strikes left and whether the field is done stand in
BN6's flags and memory, so a battle and a CONTINUE find them as they
were. The strikes' counter has to be begun before the spirits are. Begun
after them it empties what they were given, and left out the next battle
does ([the record](../rom/field-games.md)).

## The next ones

Refined once and not built. Each has an issue of its own now.

### Bring one back (Aquarium)

A Mr. Prog has lost his way among the canals. He follows once you've
found him. Sharks go round in the water, and one that gets him takes him
back where he was. At the exit he pays. BN6 has the follower, the sharks
and their rounds. He is one of [Dad's lost ones](last-one-back.md) for a
layer. Nobody has met a shark in the lab yet (issue #1411).

### The storm's colours (Mr. Weather)

BN6 gathers seven colours to draw a ring round a typhoon. Here they hang
along the way and down its spurs, and all seven are a bonus at the exit.
Which is gathering, and I cut everything else that was. It needs another
idea, maybe its cloud as a ride, or it goes (issue #1413).

### Court is in session (Judge Tree)

Floor you've stepped off turns to grass, and a step on grass is a crime.
BN6 calls that law "a means to prevent backtracking", which is the thing
our layers are worst at. It needs floors made of loops where ours end in
spurs. The funniest one here and the last I'd start (issue #1414).

## His Cross is his class

In BN6 only the Link Navi can do what his class is about. In a run
MegaMan wears their Crosses, and [the obstacles](../world/level-design/link-navi-obstacles.md)
already ask which ones he has. **So the floor asks too.** Everybody can
play every game. Having the Cross adds a trick.

| The game | Gregar's | Falzar's | The trick |
| --- | --- | --- | --- |
| Lookouts | EraseCross | DustCross | A beside one deletes him. No shout, no battle, no pay |
| Vegetables | SlashCross | TomahawkCross | Half as long again on the clock |
| Firestorm | HeatCross | SpoutCross | Walks through the fire |
| The dark | ElecCross | TenguCross | The light is whole from the start and stays so |
| [The train](#the-train) | ChargeCross | | The engine glows in half the time |

The spirits have none. BN6 puts the SoulWeapons in MegaMan's own hands.
And nobody but ChargeMan drives a train.

Now the guardian you picked at a fork changes what you can do on the
next floors. No path needs one. A Soul run gets the floors without the
tricks, as it gets the obstacles.

A trick is one more thing to choose and takes nothing away. With
EraseCross you can still walk into a lookout and have the battle, a
column of his ground and its pay. A HeatCross can still wait behind the
cube.

You hear about it where it counts. At the pad: "This pad's hot!
HeatCross time!" Among the lookouts: "Then get me close and hit A,Lan!"
From the cook: "OH! SLASHCROSS! TAKE YOUR TIME,CHEF!"

Falzar's Navis come from the other cartridge, which isn't in the
project. Here each stands beside the one who does the same work: an axe
chops too, water is the end of a fire, a tengu is at home up in the sky,
and somebody has to take out the trash.

`src/layer/cross_tricks.c` is the table, by the Crosses the run holds
right now, spares on the Forms screen among them. A lookout deleted this
way goes in BN6's own bursts.

## The train

**Once a cycle ChargeMan's train stops at an act's exit.** You see it
from across the room. BN6's departure board stands past the edge and he
stands in front of it, the man himself for once and not one of the Nest's
copies. "Mr.Progs are stranded all down this line! Step on the pad! You
drive,I'll pull!"

The pad asks as it always does, with a third row: "Rescue train". It
passes the act's second layer, its battles, its data, its dealer and its
heal, and lets you off at the guardian's. **And you drive.** Three
tracks, UP and DOWN, hold A and let go to ram what's in the way.

- **Leave a Mr. Prog behind or hit a rock** and one of four faces turns
  red. The fourth ends the ride and you walk, on the layer you meant to
  skip, everything on it as it would have been.
- **They pay by the faces still green**, all four as much as a blue
  Mystery Data's zenny there. That's less than the layer you gave up has
  lying around.
- **Every course ends on a wall over all three tracks**, the second
  cycle's have another on the way. So nobody gets to the GOAL without
  having rammed once.
- **It stops once a cycle.** The seed picks the act, from the second to
  the sixth, and leaves out the ones whose pad already has the Glitch
  layer or a stray signal. In the short net it's layer 4 or 7.
- **Three levels.** The second and third act's course is rows you see
  coming. Then come the Mettaurs, who hop from track to track. From the
  second cycle on it's faster and the rocks lie two deep.
- **He says the keys in the first cycle** and never again.
- **The sky over it is the layer's own**, the one its battles have.
- **A quit on the way** has you back on the pad. Nothing is kept until
  you get off.

It is [a way on](ways-on.md#as-built) and not an area's game, but it
goes off with the same switch, and the week's dive has none.

### Courses you haven't learned

BN6 has three, written by hand. Somebody who rides every cycle knows them
by the third. So a run lays its own from phrases in the way of BN6's, a
dozen tiles each with one thing to do, drawn, mirrored and ordered by the
seed. A phrase ends on three clear tiles, so any two fit. Whatever comes,
there is a way through it that leaves nobody behind, and the unit test
drives all 1,200 of its courses that way.

BN6's own are hard. I gave a model tired hands, a quarter of a second
late and wrong once in twelve, and put it on both. BN6's three lines
threw it off in 55, 22 and 81 rides of 100, ours in 2, 23 and 46. Fresh
hands are thrown off by ours in one ride of 300, on the last level.

### Who might always ride

One question stayed over this from the first draft: a good folder might
always take it. Now it can't be a habit, it's one layer of nineteen. And
that layer has the act's NaviCust vendor, its dealer, its heal and most
of its data. Whoever rides wants the guardian now and is good for it.
The run log says who rode, so there will be a number.

### The rules under it

`src/core/run_train.c` says where it stops and `src/net/net_train.c` lays
the course from the run's seed. `src/net/net_station.c` finds the board
and ChargeMan their place once everything else on the layer has one.
Over 600 exits all had room for the board and 554 for him too. The other
46 are small platforms with a way in on both back edges, and he'd stand
in one.

The ride is BN6's, down to the smoke (`src/layer/train.c`). It is a mode
of its own beside the map, so it runs in the black between two of them:
the pad's warp takes the screen, the train comes and goes, and in its last
black the next layer is made (`src/director/director_leave.c`). Three things
had to change in it. Its end enters a map of BN6's, and now it doesn't.
It comes up out of white, a flash after the pad's black, and now it comes
up out of black. And it unpacks its sky after its bar, which goes wrong with
BN5's and BN4's bigger skies ([the record](../rom/field-games.md)).

## The beast went by here

Half the props in the audit belong to one story BN6 tells once. In the
endless net [the Cybeast](bosses/super-bosses.md) waits at the bottom of
every cycle, and nothing on the way down said so before
[the red floors](#five-strikes). There are more signs to give it. A
statue of Gregar in a hall. The spirits you left standing, back on the
next layer on top of a Mystery Data, in the colour they had. The
cyberspring before the Nest, where you wash them off.

A player who cleared the floor and one who ran through it would get
different layers after it, and both know why. Not built (issue #1412).

## The mirror

BN4's Mirror of the Heart, once in a while, deep down, off the way. It
looks at the run and says what it sees. *Will you confront the darkness?*
Yes is [DarkMegaMan](../multirom/navis.md). No is "That too is one way to
live!", and it keeps what it saw. Weeks later another dive finds it, and
the MegaMan in it still has that night's form and folder.

It comes back and it remembers, so it isn't a one-time thing. But a run
has DarkMegaMan already and tells the other MegaMan's story, and this one
has to belong to one of them or stay out of both (issue #1415).

## What I cut

- **The two babies** (BN5's VisionBurst). Best story in the three ROMs,
  once a profile, a town the engine has never loaded. That is a week of
  work for one evening, the exact thing the owner warned of. It can come
  back when BN5's town does.
- **Small props on their own**, the bear, the ducks, the coffin, the
  obelisks. They come with something that needs them or not at all.
- The torches that ask for a chip by the shape of its fire. I love them,
  and they are a ninth lock.
- Vegetables carried home for soup, keys dug up, rocks smashed, air
  running out under water. Gathering, or a longer walk.
- **Battles you can see on Central.** HeatMan's class stands burning
  Kettles where everybody can pick one, and I wanted that for the first
  act. Then I fought one. The buster does nothing to it, a Cannon does
  nothing, and it doesn't fight back. Only fire counts. A folder without
  any would stand there for good.
- A guard posted on the good data. The lookouts' own rule does it.
- Django's sun dishes. Konami's hero, in a Capcom game, in ours. The
  owner's to ask for, not mine.

## What could go wrong

- **Everybody sneaks, or nobody does.** Either is a number: the beat, how
  many panels he sees, how many stand there. `build.py atlas`'s [games
  report](../devtools/atlas.md) says what they cover, the run log says
  how many fights a layer had. The anonymous statistics count none of it
  yet (issue #1418).
- **More rules than decisions.** One game a layer, and only in its area.
- **The spirits are only a wall of rules.** The first field is six red
  ones that fall to whatever you try. If the second turns people away,
  how many of them are strong is one number in `make_field`.
- **The dark is only slow.** That's why so much of it shines, why the
  light begins at three of five and why two batteries end it. If it still
  drags, how wide it begins is one number (`BLACKOUT_FIRST`).
- **A way that lies.** The row names the game. Never what's behind it.
- **Everybody rides, or nobody does.** The run log has a line for each
  ride. What it pays is one number (`fares`), how hard it is three
  (`plans` and `speeds` in `net_train.c`).

## The calls

The owner, 23 December 2026: "Sounds good so refine the idea again, go
over it again if it's a good place in our style and if it's good
implemented and not just sprinkled in as a one-time thing", then
"implement your ideas". That settles the seven questions this page
ended on:

1. Lookouts in place of random battles, and the Undernet's layer may be
   crossed without one. **Built.**
2. The haunted net and the other areas' games. Yes, by area, and the
   haunted net above every Nest. **Built.**
3. The train. A way on, after the areas. **Built.**
4. A Cross as its Navi's class. Yes, a trick and never a key. **Built**
   for the four areas that have their game and for the train.
5. What follows you, for the rest of a cycle. Not yet (issue #1412).
6. The mirror. Not yet, and what its fight pays is still open (issue
   #1415).
7. The two babies. Cut by the owner's own measure, above.

Mine, to be told no to: SneakRun hides MegaMan from the lookouts. The
week's dive has none of these games. Green's vegetables stand in for the
Recovery Mr. Prog's patch, a third of max HP each, and its homepage has
them too. The storm's three warnings, a twentieth of max HP for a burn,
and a cube that is always the answer. Home's ROUTE rows name each area's
game, and leave out what every way there has. Falzar's Crosses share
the tricks of Gregar's. In Sky no random battles, three rounds and then
four, a light that begins at three, two batteries for the power, and what
shines. The EvilSpirits above a Nest and not in the second cycle's
Central, battles until they're gone and none after, a BugFrag for each of
them and each strike left, and an A before one of them being the
strike's. The train once a cycle and never a pad with more to say, a third
row for it, its pay, its phrases and how hard they get, and no Cross of
Falzar's beside ChargeMan's. And for all of them, that nobody comes while
MegaMan stands and reads the map.
