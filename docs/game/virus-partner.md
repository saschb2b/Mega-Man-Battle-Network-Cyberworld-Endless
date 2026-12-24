---
type: Design
title: "The Virus Den and MegaMan's partner"
description: "The Virus Den, the BtlrCard families you can bring on a run, how a call chip works and grows, what the den remembers, and the design choices behind it."
tags: [game, design, viruses, meta]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T20:23:00Z }
sources:
  - id: discord
    resource: "https://discord.com/channels/1572977737558265896/1572978639568511006 (the ideas forum: Virus \"Pet\" System, Gotcha Force Style Virus Mode, Greg's idea, Operation Battle Mode) and #general, read through the owner's signed-in browser"
    title: "The players' and the owner's words on Discord, 25 November to 11 December 2026"
  - id: issues
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/1022, /921, /917"
    title: "The virus partner, Virus Battler practice and a run as another Navi"
  - id: games
    resource: "Web searches' excerpts, read 12 December 2026: GameSpot, RPGClassics, Reddit (BN3's Virus Breeder); the Chao wiki on Fandom, Reddit (Sonic Adventure 2's Chao Garden); digiworldwiki.com, GameSpot (Digimon World); PokeRogue guides; StrategyWiki, Fandom (Gotcha Force)"
    title: "How the reference games raise, keep and fight with their creatures"
  - id: den
    resource: "src/map/den_habitat.c, src/map/den_tiles.c, src/map/den_meadow.c, src/director/den_walk.c, src/director/den_motion.c, src/director/den_music.c, src/director/den_pond.c, src/director/den_team.c, src/director/partner_folder.c, src/core/partner.c, src/emu/partner_call.c and tests/scenarios/virus_partner.py"
    title: "The running garden and calls, 16 December 2026"
  - id: garden
    resource: "https://sonic.sega.jp/sonicadv2/0601/shots_e.html and https://chao-island.com/wiki/Actions"
    title: "SEGA's Chao World pictures and Chao Island's account of actions"
  - id: skill
    resource: ".claude/skills/game-design/ (method, frameworks, patterns, principles, critique, systems)"
    title: "The game-design skill's lens, patterns and smells"
---

# The Virus Den and MegaMan's partner

## Joining the den

The first [Virus Battler](../world/level-design/virus-battler.md)
gives the BtlrCard with Mettaur and Gunner before asking for the stake.
With the card, winning a battle against a new eligible Rare or Rare 2
adds its family to the profile. The next visit includes that resident
at V1. Recruit once per family, then [raise its forms](#growing-up).

The owner's call on 15 December is to show where the virus goes and
keep the dive moving. The tension is the pride of finding a Rare against
the wish to get on with the run. [Waddle Dee Town](https://www.nintendo.com/my/switch/arzg/town/index.html)
connects rescues to a home that grows. [Microsoft's guidance on notifications](https://learn.microsoft.com/en-us/xbox/game-bar/designguide/notifications)
pairs a short message with an image. Here the same portrait connects
two places.

BN6 gives its Virus Data message in the battle results. Once the layer
is clear, the [Data Capsule](data-capsule.md) grows into a little window
with the new family and the BtlrCard's count. A shaft of light takes the
virus off the grid and puts it on the grass
by the trees. The landing names the new habitat under the family name.
A hop and a heart finish the arrival. The card cue, warp and landing sound come from BN6. The player
can walk the whole time.

The sequence takes 148 visible frames, about two and a half seconds.
The map, a conversation or a battle can take the picture back. Before the
landing it then plays again from the card once MegaMan is free. Only newly
set family bits queue a visit. The two starters, a repeat Rare and a
restored card skip it.
The profile already has the family when the picture starts. A quit
during the warp keeps the resident without replaying the animation.

## Kept across runs

The den belongs to the player, not to a run. The BtlrCard and its
families, each one's forms, care, meals, feats and diary, the songs and
the games' best scores are on the profile, which all of a player's own
runs share. A run holds only who travels with it, under which code, and
the HP each family has left. Raising a virus takes many visits home,
which is why it lasts.

On 23 December 2026 a 3DS player asked whether the garden is kept.
Nothing on the way had told them. Now it is said where it matters, once
each:

- The Virus Battler hands over the card with YOURS FOR GOOD!
- Grow's strip reads KEPT ACROSS RUNS before a chip is spent.
- RECORDS lists "a virus partner" after the first run with the card.
- The next run's setup opens on its Partner row, marked NEW: "Bring one
  from your card". Somebody who has brought one on two runs already has
  found the row and is told neither.

### Closed on a weekly dive

The viruses this player missed were on [the week's
dive](../online/weekly-net.md#telling-a-dive-from-a-run), which had a
copy of the den. A player could spend visits and chips on a virus there
and lose it with the dive a few layers later. A partner raised at home
came along, so a V2 owner started ahead of everyone else on the Board.
The owner's call the same day closes both: **the den stays home on a
weekly dive, and so does every partner.**

A dive's profile starts with no card (`standard_profile`,
`src/core/weekly.c`). Lan's HP then has no ring to the clearing and no
HeelNavi to practise with, and the folder has no VP chip. The
[Virus Battler](../world/level-design/virus-battler.md) lends a card of
his own for his series. It has Mettaur and Gunner on it and takes the
Rares deleted on that dive. `partner_card` (`src/core/partner.c`) tells
it from the player's: `BTLR_CARD_LENT` opens no den and no partner.

A dive must not look like a lost den again, so a player who has one hears
where it is. The portal says YOUR NET AND DEN WAIT before the first dive
with it. The Battler asks for the card, MegaMan answers "It's at home
with our viruses!" and the Battler lends his.

A dive begun before this change keeps its card, den and partner until it
ends. Only there does Grow still read THIS DIVE ONLY.

`virus-partner/kept-across-runs` wins the card and a Rare in one run,
cares for one at home, is deleted and finds all of it in the next run.
`weekly-dive/den-stays-home` picks a partner, dives without it and has it
back in the next run. `weekly-dive/viruses-stay-down-there` wins a virus
on the lent card and loses it with the dive.

## The clearing

Walking in the Den never starts a random battle. Desticler reported
ProtoMan SP on the lawn. The same walk beside the pond in the test
started a BomBoyEX fight. The Den borrows a homepage that can roll
battles, so `home_update` sets `BN6_FLAG_NO_ENCOUNTERS` while MegaMan
is there. Entering the next map clears it. The `virus-partner/quiet-lawn`
scenario walks beside the pond, returns to Lan's HP and walks until a
random battle starts on the next layer.

With the BtlrCard, follow the last lower branch in [Lan's HP](../world/home/lans-hp.md)
to the blue ring beside Mettaur. Walking onto the ring and talking
to Mettaur both take MegaMan to the clearing. The tree line, flowers
and lily pond come from Green Town in the player's ROM. The same
blue ring on the grass leads back to that branch. R takes the same
link from anywhere on the grass. Residents cross the pad but pick
places to nap or answer a whistle off it. A partner chasing a toy gets the
same room as a dancer approaching the Jukebox, so another resident
at the entrance can step aside for the handoff. The brief changed on
15 December.
The garden should feel inhabited even if MegaMan never opens the card.
[SEGA's pictures](https://sonic.sega.jp/sonicadv2/0601/shots_e.html) informed
the open ground and water, and [the Chao's actions](https://chao-island.com/wiki/Actions)
informed the decision to let residents initiate visits and take naps.

The owner's [DigiFarm reference](https://digimon.fandom.com/wiki/DigiFarm)
led to a place that changes while MegaMan is away. An act gives the
residents time to do something of their own. Finding a song on the Net
gives the player a reason to take the long way home. The memories of a dive
have no upkeep or deadline. A dance or a game can now count as care.

- Mettaur and Gunner share the lawn. Each new family on the BtlrCard
  opens its own stretch of ground on the next visit. The pond, cabinet
  and way home stay put. All 27 families fit at once.
- A on open grass calls up to five nearby friends. A beside one pets
  it. It follows MegaMan, then a second A throws a piece of Mystery
  Data to fetch. The toy comes back to wherever MegaMan has gone.
- L opens a friend's card. Left and Right or L and R turn the families.
  Play calls one to MegaMan. Diary shows the branches and last trip.
  Team picks the code and partner for this run, even after jack-in.
  Switching back restores that family's progress. The HeelNavi still
  runs practice separately.
- A PET save in the clearing restores the place and partner. The residents
  start roaming afresh. Their choices never advance the run's RNG.

### Habitats

When Piranha comes home first, the player should be able to follow a
sandy path around the cabinet and find it by the water. When Cragger
comes home first, the new walk should lead out to the rocks. This is
the owner's direction of 16 December. A familiar landing makes the
change easy to spot. A detour on a dive pays off in a place to visit
across runs, with no second unlock, upkeep or battle bonus.

| Where to look from the ring | Residents | What grows there |
| --- | --- | --- |
| The lawn by the pond | Mettaur, Gunner | Flowers around the landing and the Jukebox |
| Quarry, up and left | Quaker, Cragger, Armadill | Rock faces and a low outcrop in the path |
| Tide Pools, behind the Jukebox | Piranha, Puffy, StarFish | Sand, palms and another raft of lilies for each arrival |
| Wind Ridge, around the right shore | WindBox, FgtrPlne, ScarCrow, PulsBulb, Catack | A turquoise path with Sky Town's wind streaks |
| Night Grove, east | KillrEye, DarkMech, SnakeArm, HeadyA, Nghtmare, BigHat | Violet trees and glints among the flowers |
| Ember Vale, south | Swordy, ErthDrgn, HntdCndl, OldStov, Champy | Warm ground and little flames over the rocks |
| Orchard, down and left | BombCorn, Shrubby, HonyBmbr | Fruit trees and flower beds |

These are homes imagined for the den. [Encounter groups](progression/bn6-data.md)
suggested neighbours such as the Aquarium families. The family numbers
were checked against the V1 triples and names with `tools/virus_battler.py`
in Gregar USA. Each home has a permanent position. The travelling partner
meets MegaMan at the ring first. Others visit their neighbours, head for
the water, ride the ridge or stop by a tree or outcrop. They can come round
the pond to dance while the toy invitation stays on the near bank.

`src/map/den_habitat.c` opens a path from the lawn to each home. The paths
share their inner stretches. The outer banks leave space for the last
arrival, and the two shores eventually meet. The same plan supplies the
walls, scenery and detours for residents. A whistle moves residents only.
The location on a resident's card and the area name on the walk use the
same names as the arrival. The BtlrCard alone rebuilds the plan on a visit
or CONTINUE. On an old save outside the new paths MegaMan lands beside
the return ring.

`src/map/den_tiles.c` reads [map artwork](../rom/net-maps.md) from the
player's ROM, one map at a time. Green Town supplies the grass, sand,
canopy and lilies. The Aquarium supplies the rocks and palms, ACDC Town
the round trees and Sky Town the streaks. The banks meet on the lower
plane. Plants and the return ring share the upper one. Colour banks let
one tree grow in different light across the garden.

### How the residents move

The aim is to recognise a friend from across the grass, while keeping
the den quiet enough to tell when one answers MegaMan. The
[battle observations](../research/sources.md#how-viruses-move-in-bn6)
guide the movement. The distances, pauses and greetings are the den's.

- Watch Quaker gather itself, jump and settle, then watch BombCorn cover
  the same ground in short hops. Armadill curls before a roll. Catack
  trundles along while Champy darts a few steps and waits. A grounded
  shadow narrows as the body rises. SnakeArm's links trail its head.
- Piranha swims out from the Tide Pools, turns by the lilies and
  comes back to the sand. The water stops MegaMan on both shores.
  KillrEye, WindBox, Haunted Candle, ScarCrow, HonyBmbr, Gunner and
  Cragger can keep watch from one spot. A call gets them moving too.
- Approach a resting friend to see it look up. Give it room and come
  back for another greeting. A visitor that reaches a resting neighbour
  turns to face it and gets an answer a moment later. Petting or bringing
  back the toy can earn a bigger gesture. The [poses](../rom/virus-families.md#the-meadow)
  play without firing projectiles or starting a battle.
- A whistle, a dance and fetch have their own pace so a slow resident can
  keep up. Each step still checks the ground and the crowd. The card and
  games pause the lawn. Only the frame update advances the residents.

The card fits both pieces of a resident together and shows SnakeArm's
head and Nghtmare's floating form. The scenarios `gaits`, `parts`, `swim`
and `swim-bank` check the poses, pause, fetch and landing at a busy bank.
In the live state, `resident6` gives Quaker's position, facing, body pose,
frame, second part (−1 for none), stride, height, nap and swim state.

### By the trees

With BN5 installed, [Beach Day](../multirom/music.md) plays as the
garden opens. The den uses The Net with BN6 alone. The background
tune awards neither a recording nor care.

The owner wanted to see who likes a song by watching the viruses themselves.
Use A at the cabinet with the floating note to pick a [recording](pet.md#the-jukebox).
The list closes. The nearby listeners bob and the biggest fan, if home,
comes running, leaps higher and sends up hearts. The eight music tracks'
levels feed the bounce. Left and Right or L and R change the tune on
the lawn. B stops it. L at the cabinet then opens the dancer's card.

A family has a signature tune on BN6 alone. Every recording, including
the other cartridges', has one fan. Mettaur likes Green Town and Gunner
likes Virus Busting. After the fan joins in, its Diary shows the last
tune under the forms. Just scrolling past a title never writes a memory.

### Playing with a resident

The choice is between quiet company and a game that asks for attention.
Keep the lawn a place to wander. A Mettaur can tuck into its helmet for
a nap and a Gunner can perk up when petted. Neither gesture starts a
game. Use the Play shortcut beside a host (Select), or choose Play on
its card from anywhere in the garden. Switching cards leaves the folder
alone. A family without a game offers Pet.

[Nintendo's Waddle Dee Town](https://www.nintendo.com/sg/switch/arzg/town/index.html)
ties each activity to a place. [The Gold Saucer](https://na.finalfantasyxiv.com/lodestone/playguide/contentsguide/goldsaucer/minigames/)
mixes timing, aiming and searching. Here the resident is the way in.
A brief wipe opens its own full-screen view. The camera, toys, input
windows and sounds run on a local clock. The garden holds still.

In [Gem Dig and Pond Rally](den-minigames/games.md), Mettaur digs
for a buried crystal over six swings and Gunner shoots across three
currents against the clock. In [the three story games](den-minigames/story-games.md),
Haunted Candle lights the windows of Castillo, Swordy practices two
cuts at Gargoyle Castle and Piranha leads a call and response in
Seaside Aquarium. In [three more visits](den-minigames/trips.md),
Armadill rolls up the Judge Tree, OldStov cooks for the class and
Quaker jumps from float to float in the Aquarium Comp.
[Designing a Virus Den minigame](den-minigames/design.md)
records the owner's decisions for future hosts.

Finishing a round at any score earns that host's care activity and
leaves its keepsake bobbing at the pond. Rare finds and personal bests
are optional. Replay, or leave with B to stand exactly where the visit
began. The first toy left at the bank still brings an invitation after
a Guardian. Hosts take turns, skipping the travelling partner if another
can invite MegaMan. The bank names the game on offer. Each game is also
available directly as soon as its host joins the BtlrCard.

## The owner's decisions on 15 December 2026

### Choosing a partner

The player wants a friend along and has a folder built around particular
codes. Team connects those choices. JACK-IN SETUP shows the resident
and form before the dive. At home, open a resident's card and pick Team.
The arrows move to the letter. Each change shows how many other chips in
the receiving folder share that exact letter. Wildcards pair with any
letter. All * shows the override and keeps the chosen letter for later.

The owner's call is to choose a friend and a letter here. ChipFolder
owns placement. The preview names the chip about to move. The first
assignment takes one Mega slot and moves the last unmarked Standard
to the Pack when there is room. Otherwise the call waits in the Pack.
Cancel leaves both alone. A later change of form, family or code
follows the chip wherever the player put it, including the Pack.

Confirming writes the choice immediately. The resident jumps into the
chip on the select sound. The card lights up on the chip confirmation
sound. If that folder is equipped, the resident appears beside MegaMan.
Otherwise it stays on the lawn and the card says where the chip went.
The player can move on at any point in the sequence.

**VP** means **Virus Pet**. The [eight-cell name](../multirom/chip-registry.md#a-name-in-eight-cells)
has V above P in one cell, like ProtoMn's EX. The family has seven cells
and the code keeps its own column in ChipFolder, the Pack and battle.
A heart marks the chip in the list and the hand. Its picture stays clear.
The card says the form, its power, how it reaches a foe and the HP it has
left, or Resting while the partner is down. Its history lives in Diary.
Team shows the same power and reach before a friend is picked, and Grow on
its Evolve row before a form is raised, so two friends or two branches can be
weighed first.

The call takes the frontmost free panel of the caller's row. The partner
strikes once and goes home. [What a Virus Pet does when it is
called](virus-partner-call.md) has the rules and each family's numbers. It
replaced a stay of 240 frames on 24 December, in which a Swordy V3 never got
to its first cut.

### Returning home

Each family keeps its own HP for the run. At zero, MegaMan and Lan
check on the partner after battle. The VP chip stays in its chosen
place and sits out future draws. Only a pet that lost its last HP goes in
an explosion. One that has struck turns white and is gone, as it came.

Returning to Lan's HP from a layer restores all travelling families
immediately. Let the player hear the recovery without holding up the
trip home. After the greeting, the healed partner hops beside MegaMan's
HP. Its heart rises and its green bar fills from the HP it had left.
A glint marks full HP. The whole motion takes 72 display frames and
accepts no input of its own.

After an act MegaMan's HP counts up in green alongside it. They share
the game's recovery sound (`SFX_RECOVER`) as the greeting closes.
One trip gets one sound, with the active family in view if it healed.
No change in HP means no cue. Walking back from the den and loading a
checkpoint skip it too. Visiting the den is never required to heal.

### Growing up

The owner's exception to the [meta rule](core-loop.md) is one lasting
bond. A chosen form joins the next dive at full strength in that same
Mega slot. Older diaries start with the best recorded form. In the
[Square](../online/arena/overview.md) the highest tier comes at full HP,
the current one winning a tie. A weekly dive has [no
partner](#closed-on-a-weekly-dive).

The tension is attachment across runs against mastery on a fresh dive.
Care makes the return home matter. A feat asks the player to time the
call in battle. [Chao evolution](https://chao-island.com/wiki/Evolution)
suggested divergent paths. [DigiFarm's meals and training](https://www.bandainamcoent.com/news/digimon-story-time-stranger-what-you-need-to-know)
and [Digimon Pendulum's conditions](https://humulos.com/digimon/pen/)
suggested separating attention from combat. Here each goal is visible,
the two branches stay open and a long absence costs nothing.

- Two different kinds of care per evolution. Pet it, finish fetch, dance
  to a favorite or finish a round of its game. Petting and fetch are
  enough even with an empty Jukebox.
- Spare Standard chips give one point. A family's preferred drop gives
  two. Use its current form's drop, cycling to the next eligible one
  when needed. The Pack lists that chip first and protects all three
  folders by chip and code. Confirm each gift. The home checkpoint saves
  the new count. The [Chip Archive](meta/archive.md) leaves food for
  the active partner's next form when filing a batch. It checks how
  much you have already given and keeps preferred chips first. You can
  still send a reserved chip by hand or feed it to another family.
- A feat needs a successful call and a win. Only deleting hits credited
  to the partner count. A WindBox deals no damage, so what is deleted while
  it blows is its KO. The family remembers each feat, care activity
  and meal across runs. Playing a learned form again is free.
- MegaMan and Lan notice a new feat after the battle's results. They say so
  too when it was the last thing the next form waited for. In 0.29.0 Grow
  alone told it, at home.

| Form | Feat for this branch | Food | MB |
| --- | --- | --- | --- |
| V1 | Family joins the BtlrCard | 0 | 4 |
| V2 | At V1, score a KO or survive a Guardian win | 4 | 8 |
| V3 | At V2 or higher, win against a Guardian with full partner HP | 6 | 12 |
| Rare | Three partner KOs at V2 or higher | 6 | 12 |
| SP | As V3, land the final hit on a Guardian | 8 | 20 |
| Rare 2 | As Rare, score two KOs in one win | 8 | 20 |

Grow shows the requirements. Left and Right browse reachable forms and stay
on the row, so one branch reads against the other.
Evolve spends the food shown and clears care for the next form. The
family and the call change before the reveal starts. The owner's
[opening sequence reference](https://www.youtube.com/watch?v=P2J0Lvs1rMM&t=15s)
at 15 to 20 seconds suggested the rhythm. Contacts wrap behind and in
front, colour drains, the palette turns under the silhouette, then
the contacts fly apart. The new form lands and its name stays up.
Start skips to that last pose.

[The den's music](den-minigames/games.md#sound-in-the-garden) carries
through the transformation. The short build and release come from
BN6 effects. The charge starts on confirmation. Materialization at
frame 34 and full charge at 78 lead into the warp at 119, shockwave
at 170 and reward sound on landing at 209. Skipping goes straight to
the reward cue. Changing to a familiar form uses a confirmation sound.

### How to check it

`tests/scenarios/virus_partner.py` enters through the guide, tests both
exits, changes partners and saves on the lawn. Two wins leave Mettaur
at V1, the first a feat that MegaMan and Lan talk about and the second none.
Care and gifts on another visit unlock its V2 reveal. Check the
Pack, CONTINUE and a fresh start. The suite also checks two different first
arrivals, the full garden, a toy left through a Guardian fight and two
dances. `tests/test_den.c` checks each family as the first and last
addition. Walk from the landing to every resident without crossing the
return ring, then trace each resident's route to the Jukebox.
In `recovery`, Gunner puts Mettaur at zero. Check the return from
0/40 to 40/40, then a second trip at full HP. With `CYBERWORLD_SFX_LOG`
set, only the first homecoming should log the recovery sound.
`team-editor` moves Mettaur[VP] B into the Pack and back to the top of
the folder through the native editor. Switching to Gunner[VP] C keeps
its place and leaves the total at 31 chips. `team-pack` fills the Mega
slots. `team-star` checks the wildcard choice across runs.
`tests/test_core.c` exercises both evolution branches and the VP card.
The map uses a spare homepage with a working arrival table
(88:01, or 88:05 when the layer occupies 01). The [battle hooks](../rom/virus-battler.md)
track who made each attack. The deck carries one id per form starting
at 768, six per family in card order with gaps for 10 and 13. The
new attack family is 0x5F. Its art is the family's drop art. The
profile keeps its permanent records apart from the [checkpoint](../engine/saves.md).

## The design pass of 12 December

Players asked, in several threads at once, for viruses on MegaMan's side:
a partner that fights beside him, a team built like Pokemon's, growth like
Digimon's, a place like Sonic Adventure 2's Chao Garden, a box of viruses
like Gotcha Force's. The owner joined in ("I would love to explore such a
direction … beyond Virus Battler") and asked for a design pass through the
game-design skill before any plan: an approach that feels good first. This
is that pass. The decisions above supersede the early sketch below.

## The wishes

| Who | Where | What |
| --- | --- | --- |
| unprimed_hunter | ideas, Virus "Pet" System, 1 December (#1022) | A virus that fights beside MegaMan on its own AI, grows V1 to V2, V3 and SP as battles are won (BugFrags may feed it), had from the BtlrCard's data or a rare strong virus on a dead end won with an S rank, kept in Lan's PC, one brought. His own costs: it is solid, its hits give bosses invincibility frames, deleted it is out until home |
| | Gotcha Force thread, 10 December | "Quality and not quantity": a crowd of Mettaurs falls to one of Bass's attacks; "a quick and simple palette transition" for evolving; perhaps a mode without Navi bosses |
| pvanstra7285 | ideas, Gotcha Force Style Virus Mode, 10 December | A box of viruses the player controls, the next taking the fallen one's place, using the folder's chips, more viruses in place of HPMemory; then "pet allies … in fixed locations" chosen at the run's start and an ally box that refills; viruses evolving "by adding allies" |
| Saschb2b (the owner) | the same thread | BN3's Virus Breeder, "chao garden vibes", "this pokemon-ish team system"; "I liked virus battler. It felt more like chess than just pure war power"; "we still need to find a reason to … explore all the other overworld maps" |
| AlicafeZ | #general, 29 November | "how to get more virus data for the virus vs virus battle?" |
| Pink5G | ideas, Operation Battle Mode, 10 December | A virus mode "as … a special event like the virus battles" |

What the game already has for them: the BtlrCard's 27 families kept on
the profile, BN6's Virus Battler (two viruses within 50 MB, placed, fighting
on their own) and the HeelNavi's practice in Lan's HP ([The Virus
Battler](../world/level-design/virus-battler.md)), and the battle data on
each family that opens [the Battle Lab](battle-lab.md)'s foes. The Battler's
viruses are spawned by BN6's ordinary enemy spawn on MegaMan's side
([ROM data](../rom/virus-battler.md), `BN6_VB_SPAWN`), which is the lead for
any virus in MegaMan's own battles.

## The feeling under each wish

| What they said | The feeling under it | The need (self-determination, Quantic Foundry) |
| --- | --- | --- |
| A virus beside MegaMan | Someone on my side | Relatedness |
| V2, V3, SP; "grow all the way" | It grew because of me | Competence over time |
| A Pokemon-like team, a box | My squad, my choices | Autonomy, creativity |
| "More like chess" | I won by thinking | Mastery |
| Digimon's evolving | What will it become? | Discovery |
| The Chao Garden | It has a life outside the fight | Relatedness, immersion |
| Gotcha Force | I am them | Fantasy |
| More virus data | I want to fill it and cannot see how | Achievement, frustrated |

Under all of them: **a virus that becomes mine because of how I played,
that I could lose, and that the game remembers.** More power is on no one's
list; unprimed_hunter calls the help itself "questionable".

## What makes the references feel good

- **Pokemon:** expression through a team of favourites and matchups the
  player learns hit by hit (six slots of a large pool, the type chart taught
  by "It's super effective!"). Taken: a small team of a large pool, matchups
  learned by play; BN's are elements and the row a virus attacks along.
- **Digimon World:** nurture and surprise; what the partner becomes follows
  how it was raised, and its death brings an egg that inherits part of it,
  so death is part of the loop. Left: care mistakes on a clock and hidden
  conditions (Numemon).
- **The Chao Garden:** the small animals freed in the action stages feed a
  Chao and graft their parts onto it, so its look shows the player's history;
  a loved Chao reincarnates. Taken: the creature fed by what the main loop
  already does, and changed visibly by it. Left: the real-time lifespan and
  the grind for grades.
- **BN3's Virus Breeder** (assumed, from web searches' excerpts;
  [Sources](../research/sources.md), The Battle Lab): families won on hidden
  panels and fed BugFrags; in battle each is a Standard chip that summons it,
  its versions spun until A stops one. The series' own answer was a summon
  timed by the player, not a standing ally.
- **Gotcha Force:** a box capped by an energy total, one unit steered at a
  time, the next stepping in; odd units force new plans. It replaces the
  hero, which here is BN6's battle, the thing [the core loop](core-loop.md)
  says must not move.
- **Roguelikes and attachment:** Hades keeps relationships and resets power,
  its companions a charged call; Rogue Legacy's heirs inherit traits that
  are side-grades; PokeRogue budgets the starting team by points (and its
  candies grow into power, the warning); The Binding of Isaac's familiars
  are autonomous and forgotten; Fire Emblem's attachment grows with the risk
  of loss.

## The tensions

1. **Attachment against the reset.** Every reference settles it the same
   way: identity and history persist, power resets.
2. **Help against skill.** Guardians already fall 93 times in 100 with about
   85% of MegaMan's HP left ([the core loop](core-loop.md), Lack 2). Help
   that costs nothing deepens that; it must be paid with a decision.
3. **Agency against noise.** An autonomous ally's hits are not the player's:
   weather at best, at worst a weak hit that sets a boss's invincibility
   frames before the player's Program Advance (unprimed_hunter's own warning).
4. **Raising against pace.** Walking is the record's loudest complaint;
   growth must come out of play that exists, never a screen between battles.
5. **Five wishes against one verb.** The partner gets one verb; the rest
   deepens it or waits.
6. **BN6's battle.** The core loop's review lists "any change to BN6's
   battle" as not proposed. Each concept below changes it by a different
   amount; how much is the owner's call.

## The partner's verb, judged by feel

| Verb | The player | In BN6's battle | Verdict |
| --- | --- | --- | --- |
| Steer (Gotcha Force) | Controls the virus | Two bodies at once in real time on a handheld, or MegaMan replaced | An event at most |
| Stand (#1022 as written) | Has it on the field, acting alone | One of nine panels taken, weak hits tripping invincibility, its part hard to read | The strongest picture of a pet, the weakest feel for experts |
| Place | Sets its panel on the Custom screen | Paused and readable; its row and front or back (shield or turret) matter | Chess, still a body in the way |
| Call (BN3's chips, the Navi chips, Hades) | Chooses the moment it appears, acts and leaves | BN's best-loved way a friend helps; timed, so no stray invincibility; every hit the player's | The best feel in battle, a weaker picture of a pet |
| Shape (Chao, Digimon) | Fights; how decides what it grows into | No screen, no upkeep; growth is a result of play | Goes with any of the others, and carries the attachment |

## Four concepts

- **A. The partner on the field** (stand and place). The picture of a pet,
  chess on the Custom screen, BN6's battle changed most, guardians made
  easier, clutter and stray invincibility frames.
- **B. The call** (call and shape). The partner is a Navi chip of the
  player's own in the folder: BN's draw, a code, a slot, held for the moment
  it answers. It grows along BN6's own forms by how it was fought with, and
  goes home after the run with its story. Readable, light on BN6's battle;
  its attachment rests on its growth and the den's memory.
- **C. The league** (BN6's battle untouched). A battle busted well catches
  a family (unprimed_hunter's S rank); the team plays Battlers spread over
  the net like trainers. The owner's chess, grown; but not "beside me",
  watched rather than played, and more encounters cost pace.
- **D. The virus run** (Gotcha Force): a side event with MegaMan off the
  field and the box fighting in BN6's battle mode 6. It needs a box first.

Under any of them, **the den**: each family's runs, the forms reached and
what it finished; a partner home after a run and small again at the next;
perhaps a trait handed down, only a side-grade. No feeding, no clock, no
decay.

| | A field | B call | C league | D virus run |
| --- | --- | --- | --- | --- |
| Feels like mine | high | middle (high with shape and the den) | middle | middle |
| Chess over power | middle | middle | high | middle |
| Each hit the player's | low | high | (none) | high |
| Guardians still a test | no | paid by a slot and timing | yes | yes |
| BN6's battle kept | no | nearly | yes | yes |
| Pace | so-so | yes | no | so-so |
| Beside me (the shared wish) | yes | yes | no | no |
| Complexity added | high | low | middle | high |

## The devil's advocate, against B

- *Nobody loves a chip.* Nobody loves Cannon; players remember their Navi
  chips. A pet differs from a card by identity, history and change, which B
  carries in its growth and the den. To be felt (below) before argued.
- *BN3 did it as a side game.* The Breeder was postgame and its feeding a
  chore; B grows the partner inside the run as a result of play.
- *Shaped growth is Numemon.* Only if hidden: the den shows each family's
  forms and what led to each, and a branch once found stays shown.
- *BN6's viruses only change colour.* BN6 keeps six entries a family (by the
  Battler's spawn's count; which is V1 to V3, SP and the two rares is to be
  read), so branches inside BN6's own forms are faithful and still a
  surprise. A family turning into another is Digimon's and invented: for
  [fidelity](fidelity.md) and the owner.
- *Players asked for a body on the field.* One did, listing its costs; the
  others moved toward fixed allies and chess. B can grow toward A (a call
  that stays longer at a high form); A shipped cannot shrink back.
- *Guardians already do not bite.* B adds damage too. The guardian band
  measures it either way.

B stands on one condition: growth and the den carry the attachment.

## The direction

**A virus you call, grown by how you fought, remembered by the den.** Its
pillars, each with what it refuses:

1. **Your moment, not its noise.** It acts when the player chooses, in BN's
   own idiom; not an autonomous body on the field.
2. **It becomes what you fought like.** Growth along BN6's own forms, shaped
   by play, its rules shown; not feeding, not experience grinding, not
   hidden conditions.
3. **Power lives in the run, memory in the profile.** Small again each run,
   the den keeps who it was; no meta currency, no stats carried over, no
   upkeep, no clock (the meta's rule, [the core loop](core-loop.md), What
   works).
4. **Chess before mass.** One partner first, a team only if one feels good;
   not a swarm.

Grown later only if that core feels good: the team (a box within the
Battler's 50 MB, swapped at home), the den as a place (jacked into from
SciLab, a reason to visit the real world's other maps), unprimed_hunter's
hunt for a rare virus on a dead end, and the virus run as an event.

## Feel checks (what a playtest of B looks at)

1. **The isolation test with what exists:** a few acts with one Navi chip
   played as the partner, held for its moment. Is the call the best second
   of a battle?
2. **The chess test:** the HeelNavi's practice screen; does picking which
   virus against which pair feel like the owner's chess? It says whether a
   team, and C, are worth it.
3. **The attachment test on paper:** a mock of the den's record for three
   families shown in the Discord thread; do players say "mine"?
4. **The expert's test:** whether a call the player times answers
   unprimed_hunter's invincibility-frame worry.

## The owner's calls (12 December 2026)

Asked with a recommended answer each; he took the recommendation on the
first four and chose otherwise on the fifth.

1. **The target is the feeling**: a virus that becomes mine because of how
   I played, that I could lose, and that the game remembers. The chess lives
   inside it, not before it (chosen over concept C first, and over both as
   equals).
2. **BN6's battle changes only by an idiom BN already had**: the partner is
   called, as a Navi chip or BN3's virus chips are (concept B; chosen over no
   change at all, C, and over a body on the field, A).
3. **A partner deleted in a run is out until MegaMan is next home** in
   Lan's HP, then back (unprimed_hunter's own rule; chosen over out for the
   rest of the run and over never deleted).
4. **Growth stays within BN6's own forms of the family** (V1 to V3, SP, the
   two rares), branching by how it was fought with (chosen over changing
   family, Digimon's way, and over a straight line V1 to V3).
5. **No feel checks first: B is chosen now, from this design** (chosen over
   running the four checks and over asking the players first). The checks
   above stay as what a playtest of B looks at.

## The call, as a mechanic

Concept B worked out with the skill's mechanic lens (the problem, the
dialectic, the budget, the telegraph, the pitfalls). Shapes, not numbers:
the numbers come by measuring. [What a Virus Pet does when it is
called](virus-partner-call.md) is where they went.

**The call.** The partner is a chip of the player's own in the folder:
Mega class, one copy (BN6's rule for a Navi chip), drawn like any chip and
Reg'd by its MB. Called, it appears on the front free panel of MegaMan's
row, aimed as a Cannon is by where he stands, does its form's own attack
(BN6's for that virus), and leaves; how many attacks a call holds is to be
measured (since then: one that lands). It can be hit while it is out. The
dialectic is the folder's, a planned hand against a drawn one ([Reg memory
and TagChips](meta/reg-memory-and-tagchips.md)): every decision it adds is
one BN6 already teaches.

**Its price.** A folder slot; one of the five Mega slots, so it takes the
place of a power the run already gives (the guardians' Navi chips) rather
than adding one; the draw; its code against the folder's; Reg memory if it
is to open every battle (4 MB at a run's start, 20 at the short net's end).
Ours on top: its HP lasts from battle to battle until home, and its MB
grows with its form, so a strong partner is harder to Reg, a loop that
holds back a top form as a sure opener in every guardian battle. Its damage
sits about at the Navi chip it pushes out, act for act; the guardian band
([the core loop](core-loop.md), Phase 2) measures runs with a partner and
without.

**Its growth.** Two counters, both of play that happens anyway: *battles*
it was called in and *finishes* (foes its hit deleted). V1 grows to V2 on
battles. At V2 the way it is used steers the branch: called early, as an
opener and bait, battles fill first and lead to V3; kept for the last hit,
finishes fill first and lead to the rares. A guardian finished by it at V3
makes it SP, the Digimon moment on the act's peak. Rare 1 grows to Rare 2
on more finishes. (BN6's six entries a family are taken as V1 to V3, SP and
two rares by the Battler's spawn's count; which is which and how they
differ beyond colour are to be read from the ROM.) The change shows after
the battle's results: a palette flash of about a second and one of BN6's
boxes. Both counters show wherever the chip is looked at; the den shows the
tree, the forms reached lit and the next ones' conditions once a neighbour
is reached. The shape of its pace: V2 within act 1, the branch by act 2's
guardian, a top form possible at act 3's, so the short net sees the arc.

**The den.** Each family's runs brought, calls, finishes, guardians it
finished, forms reached and how its last run ended, on the HeelNavi's
screen in Lan's HP ([The Virus Battler](../world/level-design/virus-battler.md),
his practice), a page a family with its tree. It is chosen on a PARTNER row
of the JACK-IN SETUP beside FORM, each family with its last run's line. It
opens with the BtlrCard and its Mettaur and Gunner; any family on the card
can be picked. Never feeding, a clock, decay or stats carried over; no
trait handed down.

**A run, felt.** Mettaur picked, code A to fit the Cannons. In act 1 it
turns up in the third battle's hand; MegaMan steps into the Canodumb's row
and calls it, and its wave deletes the Canodumb, a finish; after the next
battle it flashes into Mettaur2. Kept for last hits through act 2, it takes
the sharp way to Rare 1, too big for 8 MB of Reg memory. In act 3 it is
Reg'd, opens every battle, is caught by a Gunner's shot on layer 7 and is
gone until home. It lands the last hit on HeatMan. The run ends at the
Nest; the den writes "Rare 2 reached, 31 calls, finished HeatMan", and the
next run's PARTNER row says so, SP still dark.

### The owner's calls on the mechanic (12 December 2026)

Asked with a recommended answer each; he took all eight recommendations
except the last.

1. **A chip of the player's own in the folder**, Mega class, one copy,
   drawn and Reg'd by BN6's rules (chosen over a Custom-screen button and
   over a gauge on L or R).
2. **Its code is picked on the PARTNER row from any letter**, a folder
   decision (chosen over a code fixed by family and over `*`).
3. **Its HP lasts until home** (chosen over full every battle).
4. **Its MB grows with its form** (chosen over a fixed MB).
5. **Two counters and two branches**, SP for a guardian finished at V3
   (chosen over one straight line).
6. **Chosen on a PARTNER row of the JACK-IN SETUP** (chosen over the
   HeelNavi in Lan's HP).
7. **Silent in BN5's battles**, MegaMan saying so once (chosen over holding
   it until BN5's engine is looked into). Nine runs in ten carry BN5
   ([the core loop](core-loop.md), What the statistics say).
8. **In NetBattles and online from the start** (chosen over leaving it out
   at first). The week's dive went the other way on 23 December 2026:
   [no partner there](#closed-on-a-weekly-dive).
