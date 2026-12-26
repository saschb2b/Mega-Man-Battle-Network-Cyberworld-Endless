---
type: Design
title: "What a Virus Pet does when it is called"
description: "A called virus strikes at once, deals what its chip says and goes home: the rules, each family's power and reach by form, what the first version got wrong, what this one measured against still foes and Navis, and what was weighed."
tags: [game, design, viruses, battle, balance]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-26T01:00:00Z }
sources:
  - id: reports
    resource: "Two players on the project's Discord, Desticler and another who had raised every Mettaur, December 2026"
    title: "Swordy V3 takes longer than its call, \"basically useless atm\""
  - id: call
    resource: "src/emu/partner_call.c, src/emu/partner_moves.c, src/core/xchips_partner.c and tests/scenarios/virus_partner_calls.py"
    title: "The running call and its scenarios, 24 December 2026"
  - id: measured
    resource: "Every family and form called headless in a run's first layers, BN6 Gregar USA, the shipped 0.29.0 beside this version, 24 December 2026"
    title: "The measurements below"
  - id: skill
    resource: ".claude/skills/game-design/ (critique, systems, patterns)"
    title: "The game-design skill's smells and lens"
---

# What a Virus Pet does when it is called

The [Virus Pet](virus-partner.md) is a chip. MegaMan plays it, his friend
comes out on the front free panel of his row, strikes and goes home. That
is the call the owner approved on 12 December: it "does its form's own
attack (BN6's for that virus), and leaves"
([The call, as a mechanic](virus-partner.md#the-call-as-a-mechanic)).

## What the first version got wrong

The one that shipped in 0.29.0 put the virus on the field with BN6's own
AI and took it away after 240 frames. BN6 makes its viruses slow so that
MegaMan can read them. They hop about, wait for their turn and wind up. A
Swordy V3 hops three times and warps, and its first cut comes 311 frames
after the call. Two players had raised one, and "basically useless" is what
they called it.

It wasn't Swordy alone. Every form called at a virus held still in its row,
and at a HeatMan free to move, for the 240 frames it had, WindBox left out:

| Form | Nothing at the still virus | Median damage there | Nothing at HeatMan |
| --- | --- | --- | --- |
| V1 | 12 of 26 families | 10 | 20 |
| V2 | 9 | 50 | 17 |
| V3 | 11 | 80 | 18 |
| SP | 9 | 130 | 16 |
| Rare | 9 | 65 | 16 |
| Rare 2 | 9 | 140 | 16 |

Eight families never touched the still virus in any form: Piranha, KillrEye,
ScarCrow, BigHat, Shrubby, HonyBmbr, Cragger and Nghtmare
([how long viruses take](../research/sources.md#how-long-viruses-take-to-attack-in-bn6)).
A SnakeArm's bite counted every frame it held, up to 5600 damage. Smaller
things came up on the way:

- A Cragger's fist was credited to nobody, so it could never earn a feat.
- A volley left a Navi flashing after its first hit, and the rest of it and
  MegaMan's next chip went through him.
- A foe that walked into the pet hurt it, and the pet hurt a foe by standing
  there.
- A healthy pet left in the explosion of a deleted virus. BN6 counted it
  towards Double Delete and that family's deletions.
- Neither its HP nor its power was shown, and a feat was earned in silence.

## The rules

The pillar is *your moment, not its noise*. The player decides when and
from which row. The pet does one thing, right away, and the player can tell
what it was worth.

1. **It strikes at once** where its attack reaches a foe. Families that hit
   along their row are aimed as a Cannon is, by where MegaMan stands. With
   nobody in the row they wait for somebody to step in.
2. **A miss is tried again** for five seconds of the fight. A row family
   swings at an empty row in the last of them rather than go home without
   having done anything.
3. **One strike that lands, and it goes home.** The first foe it deletes
   earns it one more, once a call. That keeps Rare 2's two knockouts in one
   battle in reach and three Mettaurs out of one V1's.
4. **Its arrival and its wind-up run at twice BN6's speed.** They are there
   for MegaMan to dodge. Whatever harms (a wave, a shot, a blade) keeps the
   pace BN6 gives it.
5. **The number on the chip is the whole strike's,** shared by its hits.
   Atk+ joins it. The attack's own element and what else it does (paralysis,
   confusion, a bubble, cracked panels) stay BN6's.
6. **None of its hits leaves a foe flashing,** so MegaMan's next chip lands.
7. **It can be hit,** and its HP stands under it. What it runs into while it
   strikes costs it nothing, and no foe scores a counter on it.
8. **The Custom screen and a dimmed screen stop its clock.** With no foe left
   it stays beside MegaMan.
9. **It goes home in white, as it came,** with every part of it and what they
   strike with, and counts as no deletion. Only a pet out of HP explodes.

WindBox takes no HP in BN6 either. Its call is a wind that moves every foe:
V1, V3 and Rare blow them to the back column, V2, SP and Rare 2 pull them
to the front, as BN6's do. It lasts six seconds at V1 and two more with each
form, up to twelve. The card says both, "Blows 6s" or "Pulls 8s". A foe
deleted in the wind is the pet's knockout, whoever landed the hit, and its
goals in Grow say so.

## What a call deals

| Families | Reaches | V1 | V2 | V3 | SP | Rare | Rare 2 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Mettaur, Piranha, HeadyA, KillrEye, Catack, Champy, OldStov, ScarCrow, PulsBulb, Shrubby, FgtrPlne, Armadill | its row | 90 | 120 | 150 | 190 | 150 | 190 |
| Gunner, in 3, 5, 3, 7, 3 and 7 shots | its row | 90 | 120 | 150 | 210 | 150 | 210 |
| StarFish, in three bubbles | its row | 105 | 135 | 165 | 210 | 165 | 210 |
| Swordy | two panels ahead, or the column in front; V3 and Rare 2 any foe | 110 | 130 | 150 | 210 | 160 | 190 |
| Quaker, HntdCndl, Puffy, ErthDrgn, BombCorn, HonyBmbr, DarkMech, SnakeArm, Cragger | any foe | 80 | 110 | 140 | 180 | 140 | 180 |
| BigHat, Nghtmare, a while on their way | any foe | 100 | 130 | 160 | 200 | 160 | 200 |
| WindBox, a wind | every foe | blows 6 s | pulls 8 s | blows 10 s | pulls 12 s | blows 10 s | pulls 12 s |

`src/core/xchips_partner.c` is the table. The card says the reach as BN6's
own cards do: "Hits row", "Range 2", "Finds foe".

The measure is the Navi chip a pet takes the Mega slot from. BN6's V1 Navi
chips that hit once have 100 to 160 power and cost 30 to 52 MB, their EX
versions 120 to 180 at 49 to 75. A pet starts a little under them for 4 MB
and ends a little over for 20, with an HP bar MegaMan has to look after. It
gains 20 to 30 a form on the way up and 30 to 60 with the last. The two
branches are worth about the same, so the choice between them stays one of
taste and feats. What asks more of the player deals more: a sword's two
panels over a row, a row over a strike that finds its own way.

## What it measured

A virus held still in the pet's row, all 162 forms: every form but
WindBox's lands, for exactly the power on its chip. The first hit comes 38
to 108 frames after the call, 59 in the middle, and the pet is on its way
home after 57 to 171.

Navis free to move (HeatMan, ElecMan, SlashMan, EraseMan and JudgeMan, two
fights each), V2 of every family and Swordy in every form: 263 of 310 calls
land. A Navi out of the row the whole time makes up most of the rest.

| Against the Navis | Calls that land, of 10 |
| --- | --- |
| Swordy V3 and Rare 2, Catack, HntdCndl, ErthDrgn, Shrubby, HonyBmbr, DarkMech, SnakeArm, Cragger | 10 |
| StarFish, ScarCrow, BombCorn, Gunner, FgtrPlne | 9 |
| HeadyA, Swordy Rare, Quaker, Champy, OldStov, Puffy, Armadill | 8 |
| Mettaur, Piranha, Swordy V1, V2 and SP, KillrEye, BigHat, Nghtmare | 7 |
| PulsBulb | 6 |

At the virus held still 120 of the 156 forms that do damage deal more than
they did, and 35 less: all of DarkMech's, SnakeArm's bug, and most of the
later HeadyA, Champy, Armadill, StarFish, Swordy and Gunner. A Gunner V3
dealt 250 there and a Rare 2 540, a Swordy Rare 400. At HeatMan ten dealt
more, a StarFish SP 480. They deal what their chip says now. A chip no one
can read the worth of is no choice, and at 20 MB those outdid every Navi
chip.

## What was weighed

- **More seconds for slow families.** Swordy V3 would have cut once in six.
  The player would have watched a virus hop for the other five, and a call
  that misses would still miss. It treats the clock and leaves the rest.
- **A number of attacks a call.** A pet with three attacks in a row nobody
  stands in is as useless as before, and one in front of a paralysed Navi
  worth three chips.
- **BN6's own damage.** It runs from a Mettaur's 10 to 200, and fifteen bees
  sting for each of HonyBmbr's calls. It was made to be survived by MegaMan.
- **No second strike at all.** It would have shut Rare 2's feat for every
  family whose attack hits one panel.
- **One wind for every form.** A WindBox V2 has no more HP than a V1, so the
  same eight seconds would have made growing it cost MB and bring nothing.

The guardian band ([the core loop](core-loop.md), Phase 2) is still to be
read from runs with a partner and runs without.

## How to check it

`tests/scenarios/virus_partner_calls.py` calls one family of each way a
strike comes at a Sniper held on its panel, and reads the damage off its HP.
All of them fail on the call 0.29.0 shipped with. It also holds a row family
to its row, a call to its one extra strike, WindBox to its knockout and a
HeadyA to taking its face's strike home with it.
`test_partner_blows` in `tests/test_core.c` keeps the table in shape: each
form stronger than the one before it (a WindBox's wind longer), even shares
between a strike's hits, nothing past 220, and no family without a number
but WindBox.

In a battle the state says `called CHIP out hp N finishes N`, and `home`
once it has left. With `CYBERWORLD_EMU_DEBUG=1` the log has a line for each
hit of a call and for its end. Where BN6 lets the engine in is in
[the partner's rows](../rom/virus-battler.md), what each family's decision
reads in [A family's attack](../rom/virus-families.md#a-familys-attack).
