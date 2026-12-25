---
type: Feature
title: "Guardians"
description: "Guardian Navis' bodies and indexes (`guardian_body`): Gregar's sprites and mugshots, Falzar's Navis in battle sprites with `portrait.c` faces, BN5's copied in, navi indexes 1-29, how an act's HP band picks the guardian, and the field BN6 gives him, BlastMan's metal cubes on it."
tags: [game, bosses]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-25T18:52:00Z }
---

# Guardians

Mugshots share their index with the Navi's overworld sprite in list 6:
HeatMan 0x47, ElecMan 0x49, SlashMan 0x4B, ChargeMan 0x4F, EraseMan 0x50,
BlastMan 0x51, DiveMan 0x52, Colonel 0x53, CircusMan 0x54, JudgeMan 0x55,
ElementMan 0x56, ProtoMan 0x3B, MegaMan 0x37. Every guardian stands on
the net in his own shape (`guardian_body`):

- Gregar's overworld sprite where it has one that faces every way.
- BlastMan's and ElementMan's, which Gregar draws only facing right
  through down-left (animations 2-5; its story never turns them from the
  camera), turned down-right or down-left where the arena would face them
  up into the screen.
- Falzar's Navis (SpoutMan, TomahawkMan, TenguMan, GroundMan, DustMan),
  whom Gregar has no overworld sprite or face of, in their battle sprites
  (sprite list 0, `0x2E` + the navi), standing in animation 0, logging in
  by BN6's battle warp-in (their animation 3) and mirrored to face left on the map
  ([verified on both approaches](../../research/sources.md#which-way-a-guardian-looks)).
  GroundMan needs a second sprite for his treads. The [two parts](../../rom/graphics.md)
  share one origin and turn together through the beam, title and dialogue.
  They speak with a portrait from MegaMan's battle data (`portrait.c`): a
  40 x 48 window of the same battle sprite, in the frame of a BN6 face, on
  a ground of their title card's colour.
- BN5's Navis (below), in their own BN5 overworld sprites and faces, copied
  in from the player's BN5 ROM at Gregar's list-6 and mugshot number 78,
  one guardian at a time (`xnavi_guardian`); their sprites lay out their
  animations as Gregar's Navis' do, so they log in by animation 25 and
  strike their pose, 24, for the title card.

A guardian's navi index is its ai in the enemy table: HeatMan 1 .. ElementMan
16, and Colonel 18. BN5's take 24-29 (Colonel, ShadowMan, NumberMan,
TomahawkMan, KnightMan, ToadMan: their AI index in BN5's table, 7-12, plus
17), each with a rival record of his own. Bass is 19 and the Cybeast
Gregar 20 ([Super bosses](super-bosses.md)).
Index 17 (and 0, 22) is an unnamed navi with 4000 HP at V1, drawn as
MegaMan: the place of a Navi the US version cut (What the ROMs hold,
below), whose SP record a Server's challenge in the Graveyard could roll
until the super bosses held it back; runs saved before Colonel moved to 18
have their 17 changed on loading, and his rival record follows.

Which guardian an area gets depends on its act ([Progression](../progression/overview.md)): from
the area's pool the Navis whose HP at the act's version lies in the act's
band (400-600 in act 1 up to 1200-2000 in act 6), else another Navi in the
band, else the pool's nearest. Acts 1-3 fight V1, acts 4-6 EX where it
fits, the Nest, the Secret Area and later cycles SP.

## His field

One of BN6's Navis is fought on the field BN6 gives him. Where he and
MegaMan stand, and what stands between them, come from BN6's record of a
battle against him alone at that version (`boss_field_set`,
`src/core/boss_field.c`, for every battle `make_boss` or `make_boss_at`
makes): its fixed battles first, then the areas' lists, where the SP Navis
roam. A version no record holds takes the nearest below it. For all but
BlastMan that is the bare field, the Navi at column 5, row 2 and MegaMan
at column 2, row 2.

BlastMan's has two metal cubes, which nothing breaks:

| Version | The cubes | MegaMan | BlastMan | BN6's records |
| --- | --- | --- | --- | --- |
| V1 | column 4, row 1 and column 1, row 3 | column 2, row 2 | column 5, row 2 | `0x41` and `0xCF` of its fixed battles |
| EX | column 2, row 2 and column 5, row 2 | column 1, row 2 | column 6, row 2 | `0x01` and `0x77` |
| SP | as at EX | as at EX | as at EX | `0x080B65AC`, in an area's list |

They are the shelter from his hot wind. It crosses every panel after two
seconds' warning, and only a metal cube stops one of its flames
([BN6's battles](../../rom/battle.md), BlastMan's hot wind). V1's always
blows from his side, so the top row is safe, behind the cube at column 4.
From EX on it also comes from behind MegaMan, from below and from above,
and the safe panel is the one past the cube in the middle of his area.

Until 25 December 2026 a run set every Navi on the bare field, BlastMan
too, and no panel was safe: "BlastMan fight has no metal cubes, so you
can't dodge it" (a player on Discord). A MegaMan standing still at column
1, row 2 took EX's wind four times in two minutes without the cubes, 80 HP
each, and never with them. The test autopilot, which hides from nothing,
won none of four fights with V1 before and two of four after.

It holds wherever one of them is fought: as a guardian, behind a sealed
gate, in a tournament or on a relay, as a dark layer's Darkloid, in
ProtoMan's netbattle and in the [Battle Lab](../battle-lab.md), where a
set that moves him leaves out the cube on his new panel. A Glitch layer's
copy with BlastMan among its forms has the cubes from the start
([Glitch layers](../glitch-layer.md), A form's own field). BN5's and BN4's
Navis stay at column 5, row 2 on a bare field. Their games' records hold no
shelter that leaves out: BN5's set KnightMan and CloudMan a column further
back and ToadMan on a sea panel, and the two rocks BN4 puts on SearchMan's
field change none of his hits. `tests/scenarios/battle_blastman.py` holds
V1's and EX's.
