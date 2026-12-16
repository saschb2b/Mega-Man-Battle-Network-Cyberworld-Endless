---
type: Design
title: "Tree Pinball, Lunch Rush and Buoy Hop"
description: "How Armadill climbs the Judge Tree, OldStov cooks for Class 6-1 and Quaker bounces up the Aquarium Comp."
tags: [game, design, viruses, minigames]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-16T09:52:34Z }
sources:
  - id: direction
    resource: "Owner and community, 16 December 2026"
    title: "Rolling pinball under the Judge Tree, a cooking challenge and a jumping game"
  - id: settings
    resource: "docs/research/sources.md, docs/rom/virus-families.md"
    title: "Where the three live in Gregar and how they move"
  - id: play
    resource: "src/director/den_pinball.c, src/director/den_trip.c, tests/scenarios/den_trips.py"
    title: "Playing, finishing, replaying and keeping a record"
---

# Tree Pinball, Lunch Rush and Buoy Hop

A visit home offers company and a chance to improve. The three
[residents](../virus-partner.md#playing-with-a-resident) have their own
[ways of moving](../virus-partner.md#how-the-residents-move) on the
lawn. Only Play starts a challenge. The resident in the garden holds
its pose while its counterpart in the game moves.
Each borrows a [place from Gregar](../../research/sources.md#story-settings-for-the-den)
and a [motion from its host](../../rom/virus-families.md). All three
activities are original to the den.

## Tree Pinball

The owner's idea was to let Armadill roll through the Judge Tree.
A dot trail sweeps across the launch lane. Commit to an angle and the
shell curls up over 18 ticks. The two flippers can be tried before
launch. A tap completes a stroke, a hold keeps the bat up and release
lets it drop. A rising tip gives a harder return than the hinge.
Each tick has four collision steps. The moving tip and the drawn bat
use the same arc.

Two switches grow near the roots and two in the crown. Spring bumpers
flank the scales between them. The 240 by 160 view travels 116 pixels
up the table. It follows the shell, looks ahead on the descent and
stops at the flippers. The backdrop moves a third as far. Four lights
on the right show which switches still need a hit, even off screen.

- A fresh switch blooms for 50 points. Hit it straight off a moving
  flipper for 60. A spent switch can still deflect the shell and
  cancels the bonus for that return.
- Light all four to open the gate. Shoot up the trunk for 200 and a
  new arrangement. The camera pans back to the roots for the next shot.
- Keep lit switches on a drain. Lose the third ball or pass the fourth
  gate to finish. The next round starts one layout further on. The
  personal challenge is to open more gates with shots off the flippers.

Desticler's pick of Kirby Mass Attack led to
[Kirby Brawlball](https://wikirby.com/wiki/Kirby_Brawlball) and its
collect-then-shoot rhythm. The scrolling reference was
[Pokémon Pinball Ruby & Sapphire](https://gamefaqs.gamespot.com/gba/914978-pokemon-pinball-ruby-and-sapphire/reviews/59899).
[Visual Pinball's contact calculation](https://github.com/vpinball/vpinball/blob/52e2b15a92349b82f6ca2a4db12f9712efacc189/src/physics/hitflipper.cpp#L908-L941)
suggested measuring the closing speed relative to the bat at the point
of contact. This table uses its own two-dimensional collision model.

## Lunch Rush

IronSour liked [BN4's cooking contest](https://www.mmhp.net/GameHints/MMBN4.html)
and rapid tapping. Give OldStov a skillet in Class 6-1. The trick is
knowing when to stop. The first tap opens the door for 30 ticks and
starts one burst. Each burst adds three degrees per tick for eight
ticks. The pan loses one every tick, including the 42 ticks between
plates. Holding the key gives just one burst.

The board names this dish and the next. Egg, grill and soup want 54,
91 and 29 degrees. The scoring band starts at 21 degrees either side
and narrows by two each plate. The pan rim lights when the needle is
in the band. The three bars fill at 36, 80 and 120 good ticks. Each
full bar adds 20 to the count of good ticks, paid when the 180 ticks
of cooking end. Five plates end the school lunch. All eight menus
start with an egg, show both other dishes and avoid adjacent repeats.
Leaving enough time to cool down for soup can save the next plate.

## Buoy Hop

The jumping games pvanstra7285 recalled from [Super Mario 64 DS](https://en.wikibooks.org/wiki/Super_Mario_64_DS/Printable_version)
and Splatoon suggested a climb. Quaker's first jump waits for the
player. Its lift takes 18 ticks. Steer for 60 ticks in the air and
release to brake. A white mark below the shadow shows the landing
point. After a hit the next jump follows the 23-tick landing.

A float catches Quaker up to 26 pixels from its centre at first.
Every three hits that reach shrinks by four. The fourth float starts
drifting up to eight pixels either way, the eighth up to 15. The
water brightens as the surface gets closer. A landing earns ten.
The middle eleven pixels add five times the current chain of centre
hits. A rim landing keeps the climb going and breaks the chain.
After a miss, try the same float again. Two falls or twelve landings
end the climb. Twelve centres earn 510.

## Sound, care and checks

Keep the [garden music](games.md#sound-in-the-garden) on entry, replay
and return. Gregar supplies the charge and dash on launch, recovery
on a bloom and warp at the gate. Listen for the stove's flame and the
plate result, or the throw, shockwave and splash at the tank. The
moving prompts and impacts must also read with the sound off.

Each completed round leaves a blossom, egg or life ring at the pond
and earns the same care activity once, even at zero. A new deal uses
the host's [saved round](../../engine/saves.md), independent of the run.
Quitting early keeps the deal. The next host beyond these eight will
need another keepsake bit in the profile.

Run `python3 build.py scenarios den-trips den-games virus-partner`.
Follow a full four-gate run from the roots to the crown, five perfect
plates and twelve centre landings. Check the three zeroes, a held
input, leaving during play and the return after restarting. The
partner, folder and place on the grass should stay the same.

For the camera check, simulate each of the 65 aim values on each
layout. Tap the nearer flipper on descent past table row 221. Stop
at a drain, a gate or 3,500 ticks. In the 16 December check, the
shell centre stayed between screen rows 37 and 150 over 147,504 live
frames. On all 617 returns from the crown the lower view was back
by table row 211, 26 pixels above the pivots. The largest movement
of the view in one tick was seven pixels.
