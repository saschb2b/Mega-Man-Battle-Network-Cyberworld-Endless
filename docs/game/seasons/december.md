---
type: Feature
title: "December"
description: "December, the first season: BN6's own snow over Central Town, one random battle in three on BN6's icy battlefields, BlizzardMan the likelier Darkloid, Dad's Holidays mail and his gift of the Holiday colours, and the town's people, the bystanders and Lan and MegaMan in the season's words."
tags: [game, seasons, town, looks, voice]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T06:34:23Z }
sources:
  - id: owner
    resource: "The owner's brief in the project's session of 7 December 2026: \"let's get jolly\", lines from Dad, Lan and MegaMan"
    title: "December, the first seasonal event"
    author: human:saschb2b
  - id: bn6f
    resource: "~/.cache/mmbn-ref/bn6f: maps/CentralTown/data.s (MapScriptOnInitCentralTown, its 0x38 command under event A9B), data/dat24.s (the weather's cutscene), asm/asm03_2.s (sub_804C700, sub_804C71C, sub_804C72C, sub_804C770), asm/asm00_2.s (sub_8016730, the slide on panel type 7)"
    title: "BN6's snow and Ice panels, in its disassembly"
  - id: code
    resource: "src/map/mapslot.c (mapslot_weather), src/world/town_art.c, src/director/snow_steps.c, src/director/home_words.c, src/core/season.c, src/core/group_pool.c (group_snowed_in), src/core/loot.c (loot_random_battle), src/core/run.c (bn5_darkloid), src/director/looks_due.c, src/director/looks_words.c, src/director/pet_text.c (MAIL_HOLIDAY), src/world/town_lines.c, src/world/town_words.c, src/layer/npc_lines.c, src/layer/reward_words.c"
    title: "December as built"
---

# December

A run begun in December ([seasons](overview.md)) brings the following.

## Snow over Central Town

BN6's own snow, the snow that falls on Central Town in its fourth
chapter, falls on the run's home town.

**In BN6.** The town's on-enter map script (bn6f
`MapScriptOnInitCentralTown`) arms it with command `0x38` while event
`0xA9B` is set. The command sets up the map's one effect slot
(`eStruct200a6a0`) with:
- the snow's frame routine (`0x0804D4C5`, Falzar `sub_804C700`);
- its end routine (`0x0804D4E1`);
- a word, 0 on a plain entry.

The frame routine draws it on BG3: its own tiles and palette, scrolled
diagonally a little each frame. BN6 empties the slot at every map
entry, so the script arms it again each time.

**In a run.** The run takes over the town's scripts (`mapslot_install`,
which leaves none). In a December run, `mapslot_weather` writes the
town's on-enter script as BN6's own, its 14 bytes the same as those at
Gregar's `0x0804F8B8`. So the snow falls each time Lan steps outside,
and stops indoors, as in BN6. Now and then it plays BN6's gust of wind
(sound `0x1D9`), as BN6's does. Its rows are in [the net's
maps](../../rom/net-maps.md), The town's snow.

Captured headless with `--dev season=1`: the town under BN6's snow, the
flakes streaking down and across as in its fourth chapter. The
time-of-day tint ([time of day](../../world/home/time-of-day.md)) tints
the snow with the rest of the map.

**Snow on the ground.** We found falling snow in [the town's entry
script](../../research/sources.md#central-town-in-the-snow-15-december-2026).
The snow that stays is ours. At installation `town_art.c` gives the
pavements, plaza, roofs and gardens winter colours and banks up snow
beside the kerbs in the ground tiles. The road stays darker so the
crossings show. The tree crowns and the flowers under the blue bird
have their own sprite palettes. All the changes live in the core's
copy of the game. A town installed out of season takes the original
pointers again.

Lan leaves up to six alternating prints. They follow the ground as the
camera moves and fill in over 90 frames. Only walking lays them down.
They cost no game sprites, change no footing and vanish through a door.
In [3D on a 3DS](../../engine/stereo.md#falling-snow) the prints stay
with the street while the storm crosses both eyes at screen depth.

## Icy battlefields

One random battle in three stands on one of nine of BN6's own
battlefields with Ice panels (`group_snowed_in`, `src/core/group_pool.c`,
called by `loot_random_battle` for the area's own battles, the groups'
and the arc's alike, by its own draw, "SNOW", from the layer's seed and
the battle's index). Only a battle of plain viruses is snowed in: none
with another game's record, field objects, other sides or another place
for MegaMan, and no Navi's. The fields:
- `0x3D`, `0x3E`, `0x3F`, `0x42`, `0x45`, `0x47`, `0x48` and `0x4C`;
- `0xDF`, MegaMan's and the foes' back columns.

Each was chosen for its ice spread evenly over both sides. Each is a
field `group_field_fair` holds fair: the test autopilot won every fight
on it ([encounter groups](../progression/encounter-groups.md)). The first of them
on which every foe stands on a plain panel is taken; where none is, the
battle keeps its field. The foes, every other field and every other
roll stay as they were.

What BN6's ice does (bn6f, verified in its code):
- **A Navi or virus on an Ice panel slides** on in the way it moved
  (`sub_8016730`, panel type 7), unless its element is Aqua.
- **An Aqua hit puts an Ice panel back to plain**
  (`sub_3007460`). Which side's panel it reads is not yet traced:
  assumed the target's.

BN6 has no bonus for Elec on ice: its one panel bonus is Fire on grass.
The fields cost the run no HP that the fairness test sees, and give
MegaMan's Aqua chips a second use.

The fairness test was made for groups, which BN6's areas never
authored. An area's own battle is snowed in on the same terms: its foes
stand on plain panels, and the ice is even on both sides. Measured by an
autopilot run in December ([Checks](#checks)).

## BlizzardMan, the guest

Where BN5's ROM is read and the older nets are on, a dark layer's
Darkloid is drawn from those moved, the act's own twice
([stage 4](../liberation/building/stage-4-darkloids.md)). In December
BlizzardMan, the Darkloid of the Snow, counts twice more
(`bn5_darkloid`). The draw is one roll as before, so the rooms and every
other roll of the layer stay. His V1 or SP then stands as the dark
layer's prize, as any Darkloid's does.

## ColdMan, BN4's guest

Where BN4's ROM is read and the older nets are on, the deep acts (the
Undernet's and the Graveyard's) draw their guardian from one pool of
other games' Navis whose band fits the act, or BN6's own
([BN4's Navis as guardians](../bosses/bn4-navis.md)). In December
ColdMan, BN4 Red Sun's Navi of ice, takes three more places in that
pool wherever his band fits (`deep_xguardian`, `src/core/run.c`), as
BlizzardMan counts twice more on a dark layer. The draw stays one roll
of the seed and the act, so nothing else of the run moves. He comes at
the version the act's band takes, with his ice cubes and his IceCube's
name on BN4's own banner, moved into BN6's engine and proved against
BN4's battle ([ColdMan built](../../multirom/bn4-navis.md#coldman-built)).
His Navi chip stays his Guardian Data's, as every BN4 Navi's is: the
season brings someone to meet, not more power. It is his own ColdMan
from BN4 now, moved and proved (7 December 2026,
[BN4's guardians](../bosses/bn4-navis.md#his-guardian-data)).

## Dad's gift and mail

- **The gift.** At the run's first calm moment at home, the profile is
  given the **Holiday** colours, MegaMan's thirteenth palette
  ([MegaMan's look](../looks.md)): snow white and ice blue, holly's
  reds and greens, a candle's gold and a night sky.
  - MegaMan says "Lan,look! Dad sent me holiday colors!", then BN6's
    "MegaMan got:" box.
  - Once a profile, in any December; a profile that has them hears
    nothing more.
  - Looks alone, as every palette is
    ([MegaMan's palettes, earned](../looks-earning.md)).
- **The mail.** Dad's mail **Holidays** (mail 25) comes into E-Mail,
  NEW, in each December run, as the PET's mails come in on the run's
  first layer. In four pages Dad says:
  - it's snowing, so wear a scarf;
  - he made MegaMan a present, new colours, which MegaMan puts on in
    the PET under Colours;
  - Mom's baking a cake, so be home for dinner.

## What people say

Every line is in a words file and follows the voice rules
([Voice](../../voice/rules.md)).

**Lan's room.** As the run begins, Lan looks out of the window:
> Whoa! MegaMan,it's snowing!

> Hehe. Let's dive before you catch a cold,Lan!

On a profile's first dive [the base camp's opening](../base-camp.md) has
the same moment at its end, once Lan is out of bed: "Whoa! MegaMan,it's
snowing!" and "To your PC,before you catch a cold!"

**Central Town.** The first time Lan steps out into the snow each
December, once per profile, the two have a word.

> Brrr! Glad I wore my thermo shorts!

> What about your knees,Lan?

`Profile.snow_year` records the year when the conversation starts in
the two bytes set aside as `game_pad`. A December run continued in
January still counts for the December just past.

- **The people** (`town_december_folk`) say December's lines in place
  of their own: the cold, AsterLand's lights and presents, the late
  LevBus, winter break, the lab's holiday (but for Dad), the club's
  party.
- **The lines of the run** come first, as ever: the classmate on the
  guardians, the man from the lab on the readings.
- **The news Mr.Prog** at a run's start: "ICE ON THE NET'S
  BATTLEFIELDS! WATCH YOUR STEP! HAPPY HOLIDAYS!"
- **The checks** (`town_lines_of`), where they change:
  - Lan's house: Mom's cake.
  - The flower bed under snowflakes.
  - The bird statue in a little scarf.
  - AsterLand's window in holiday lights.

**The Net.**
- **One bystander in three** says a December line (`npc_lines.c`): the
  iced battlefields, a winter break, an Aqua Navi who doesn't slide, a
  scarf of data.
- **The first layer's dive support Mr.Prog** sends MegaMan off with
  "HAPPY HOLIDAYS,MEGAMAN!" in place of "GOOD LUCK".

## Checks

- `tests/test_core.c`'s seasons check: December's dates, the season
  kept in `extras_off`'s top bits beside the extras, none with Seasonal
  off.
- `tests/scenarios/season_december.py`: a December run from Lan's room
  out to the town, its season and the Holiday colours in the state,
  six prints and their fading, the joke once through a second visit
  and a restart, and quiet streets with Seasonal off or no season.
