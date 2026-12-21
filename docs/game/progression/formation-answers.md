---
type: Research
title: "How a formation changes the answer"
description: "The attacks and decisions behind all 71 installed families, with movement tests that isolate what changes when a partner joins."
tags: [game, progression, multirom]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-21T00:02:26Z }
sources:
  - id: card
    resource: "Gregar USA, BtlrCard descriptions and the card flags in docs/rom/virus-battler.md"
    title: "The 27 in-game family descriptions"
  - id: leads
    resource: "docs/research/sources.md, What an enemy asks the player to do"
    title: "Official manuals, family ports and community behavior guides"
  - id: inputs
    resource: "tools/encounter_danger.py, tools/encounter_data/formation_probes.tsv"
    title: "Fixed inputs on the same panels with and without partners, 21 December 2026"
---

# How a formation changes the answer

On layer 12, changing rows helped against TinHawk and Boomer. Add
KillrEye on the bottom row and the same move crosses its line.
A stationary target took exactly the same damage either way. That
is a reason to test **what happens to a working answer** when the
formation changes.

[Encounter groups](encounter-groups.md) already use position, elements,
area theft, changes to panels, summons, difficulty finishing a fight
and the measured excess of each pair. A hidden target and a slow fight
can both get the same `tough` tag. The draw has no separate rule for
an enemy that needs to be baited, a support that should die first,
a retaliator best left alone, or a shot that punishes a particular
dodge. The following tests inform review. They do not change the draw.
For the encounters players single out and how they deal with them,
see [Which formations players find hard](formation-reports.md).

## Hold the position and remove a partner

The [test inputs](../../devtools/encounter-tags.md#testing-a-dodge)
replay the enemies in their original slots, including the field, then
remove one or more enemies. Each number is the HP lost in 20 seconds
with **no attacks**. The four scripts stand still, change rows, change
columns or step out and back along both axes. Hits, pulls and holes
can interrupt movement. The scripts do not react. Read across one
fight, then compare it with its partners removed.

| Layer and test | Still | Rows | Columns | Both axes |
| --- | ---: | ---: | ---: | ---: |
| 12 · TinHawk and Boomer | 300 | 90 | 225 | 180 |
| 12 · KillrEye alone | 0 | 100 | 0 | 0 |
| 12 · All three | 300 | 220 | 225 | 310 |
| 15 · PulsBulb and Billy | 300 | 260 | 360 | 360 |
| 15 · BigHat alone | 0 | 0 | 0 | 0 |
| 15 · All three | 340 | 310 | 300 | 200 |
| 42 · Catack and Spidy | 350 | 320 | 350 | 275 |
| 42 · All three with KillrEye | 320 | 500 | 320 | 380 |
| 42 · Same three on plain panels | 320 | 380 | 1,310 | 390 |

- **Layer 12, `aim`.** None of the three pairs earns an excess in
  the V1 tables. The formation uses the second version of KillrEye.
  Changing rows saves 210 HP against two and 80 against three.
  Clearing the eye first is a way to buy back the row change.
- **Layer 15, `bind`.** BigHat alone deals zero in these tests.
  Add it to the pair and the least costly script switches from rows
  to both axes. An enemy can change the best response without
  dealing direct damage. These results do not identify which attack
  caused each hit.
- **Layer 42, `chase`.** The advancing tank, pursuer and watched
  line compete for the same space. The three on field 27 and on
  plain panels cost the standing target 320 in both cases. With
  repeated column changes the plain field cost 990 more. Even a
  field that passed the [field check](encounter-groups-measured.md#the-fields)
  for a different pair can change the answer here. Watch the clock
  as well. On field 27 the column test rose from 320 to 1,230 in the
  last 90 frames of the recording.

I repeated 11 setups across all four inputs with seeds 3, 5 and 7.
All 44 readings repeated exactly on seed 3. The layer 12 pair and
trio gave the same results on all three seeds. In the layer 15 trio,
using both axes cost 200 on seeds 3 and 5 but 360 on seed 7, when
rows cost 290. A single run can identify an interaction worth testing.
It cannot establish one best dodge.

### When an extra enemy helps

In `crack` on layer 18 the fifth Boomer version alone dealt 1,800 to
the stationary target. With Bladia and Piranha present that fell to
150. Switching rows reversed the direction of the change, from 450
to 600. The [Boomer entry](https://megaman.fandom.com/wiki/Boomer)
suggests that the last survivor can shoot straight down the middle.
Removing an enemy can also free a lane, change attack timing or change
which hit lands first. The comparison cannot identify the cause.
Recheck a formation after the first deletion.

### The paralysis example

The [card](../../rom/virus-battler.md) describes a wide disabling
pulse and a paralysis followed by a slash. A natural question is
whether avoiding PulsBulb consumes the escape from DarkMech while
Bladia is cracking the floor. In the deliberately forced `test`
control at V1, repeated column changes cost 650 against the first two
and 390 with Bladia present. Row changes went from 520 to 560. The
card alone cannot tell us whether DarkMech uses another enemy's stun.
Two [community guides](formation-reports.md#when-a-hit-sets-up-the-next-attacker)
say it can. The specific interaction with PulsBulbSP remains uncertain.
All three have the `tough` tag, so the normal rebuilt Net's rule
against repeating a trick prevents that draw.

The `blade` and `bone` controls use the versions in the four-enemy
reference, three enemies at a time. Both use a plain field and put
the third enemy in the same position. The pair stays in place. These
are forced tests outside the normal draw. Here is the lowest HP loss
among the same four scripts, without attacking, over 20 seconds.

| Enemies | Combined HP | Seed 3 | Seed 7 |
| --- | ---: | --- | --- |
| PulsBulbSP and DarkMechSP | 540 | 1,030 changing rows | 830 both axes |
| Pair with Bladia6 | 940 | 1,540 both axes | 1,250 both axes |
| Pair with SkellyEX | 880 | 1,870 changing columns | 1,710 both axes |

On seed 3, changing rows helped against PulsBulbSP alone (450 lost)
while changing columns helped against DarkMechSP alone (570 lost).
Changing columns against both cost 1,590. Once SkellyEX was present,
even the best of these four inputs cost 330 more than with Bladia6,
despite 60 less enemy HP. That difference was 460 on seed 7.
Testing slow, fixed inputs cannot establish that the attacks are
unavoidable or that the two games handle this fight identically.

## What to check as the player descends

1. **Introduction.** Which tell makes a response learnable? For a
   guard, show the moment it opens. For a lane attack, show where to
   stand after the dodge.
2. **Pair.** Keep that response possible and ask for a second decision.
   Can the player still land a shot while avoiding the next attack?
   Check who needs to die first and whether the other enemy blocks it.
3. **Trio.** Try the pair's best response with the third enemy present,
   then remove each enemy in turn. Look for an alternative route,
   timing window, or target order available to an ordinary folder.
   A trio can be easier when attacks obstruct one another.
4. **Rebuild.** Vary which response is under pressure. Test the actual
   grade and field, especially a new status effect, a long guard,
   terrain changes or a pursuit pattern. An increasing score alone
   cannot show whether the player is making new decisions.

These are review questions. No new weights, mandatory counters,
exclusions or limits follow from one script. A claim that there is
no playable answer needs a real folder and a responsive playtest.

## Reading the family list

Each family name links to a community entry. Some of these cover
several games, while others list little beyond variants. The
[source notes](../../research/sources.md#what-an-enemy-asks-the-player-to-do)
distinguish the game's own card from guide leads. The questions are
design interpretations. The three readings are **still / rows /
columns** on the plain field, V1 at column 5 row 2. They use seed 3
and the same scripts as above. Zero can mean support, an unmet trigger,
a missed target or an attack that needs a different setup. Special-panel
and summon-only enemies are forced here for comparison.


The last column is the earliest layer seen in the first Net sample
described [below](#checking-the-roster). It is not a minimum depth
in the rules. A dash means the family was absent from those draws.

### BN6

The card covers 27 families. Trumpy and Kettle are guide leads.
The card describes families, so check the version before applying a cue.

| ID | Family | Attack cue | What does a partner change? | HP lost | First layer |
| ---: | --- | --- | --- | ---: | ---: |
| 1 | [Mettaur](https://megaman.fandom.com/wiki/Mettaur_(virus)) | Straight ground wave | Can I step out of the row and back before a second attack? | 70 / 50 / 80 | 1 |
| 2 | [Piranha](https://megaman.fandom.com/wiki/Piranha) | Target lock and arrow | Can I break the lock without stepping into another sight line? | 40 / 0 / 20 | 2 |
| 3 | [HeadyA](https://megaman.fandom.com/wiki/Megalian) | Head thrust, aura (guide) | Can I get through the aura before the other enemy closes my firing lane? | 240 / 160 / 160 | 13 |
| 4 | [Swordy](https://megaman.fandom.com/wiki/Swordy) | Wide or long sword, area theft observed | Which retreat still leaves a shot at its partner? | 150 / 60 / 30 | 2 |
| 5 | [KillrEye](https://megaman.fandom.com/wiki/Killer_Eye) | Watched line and beam | Will dodging the other attack make me cross the sensor? | 100 / 100 / 100 | 7 |
| 6 | [Quaker](https://megaman.fandom.com/wiki/Quaker) | Leap and landing wave | Where can I wait for the landing and still escape the wave? | 120 / 60 / 140 | 2 |
| 7 | [Catack](https://megaman.fandom.com/wiki/Catack) | Advancing cannon, area theft observed | Should I hold this column to stop the advance or yield it to dodge? | 210 / 0 / 210 | 4 |
| 8 | [Champy](https://megaman.fandom.com/wiki/Champy) | Diving punch | Can I provoke the punch where I have room to sidestep? | 160 / 60 / 120 | 4 |
| 9 | [WindBox](https://megaman.fandom.com/wiki/Wind_Box) | Push, pull on other versions (guide) | Is the panel the wind moves me onto safe? Native records only. | 0 / 0 / 0 | 9 |
| 10 | [Trumpy](https://megaman.fandom.com/wiki/Trumpy) | Songs protect allies or interfere with play (guide) | Can I reach the support first, or wait out the song without losing ground? | 0 / 0 / 0 | 8 |
| 11 | [OldStov](https://megaman.fandom.com/wiki/Old_Stove) | Fire along three panels | Can I leave the row without giving up a firing angle? | 60 / 60 / 60 | 1 |
| 12 | [HntdCndl](https://megaman.fandom.com/wiki/Haunted_Candle) | Flames around the target | Can I bait the attack away from the space I need next? | 200 / 200 / 200 | 7 |
| 13 | [Kettle](https://megaman.fandom.com/wiki/Kettle) | Cooling heat gauge (guide) | Can I build heat fast enough while another enemy demands immediate damage? | 0 / 0 / 0 | 13 |
| 14 | [Puffy](https://megaman.fandom.com/wiki/Puffy_(Diodon)) | Aimed needles, more after hits (guide) | Is it worth starting an attack I cannot finish in one opening? | 50 / 20 / 20 | 5 |
| 15 | [StarFish](https://megaman.fandom.com/wiki/StarFish) | Bubbles stop movement | What attack lands if the bubble holds me in place? | 320 / 320 / 340 | 2 |
| 16 | [ErthDrgn](https://megaman.fandom.com/wiki/Earth_Dragon) | Flight through the player's area | How much room must I reserve for the next pass? | 300 / 300 / 200 | 16 |
| 17 | [ScarCrow](https://megaman.fandom.com/wiki/ScareCrow) | Lightning | Can I keep a way off the firing line while attacking the other enemy? | 90 / 90 / 90 | 5 |
| 18 | [PulsBulb](https://megaman.fandom.com/wiki/Pulse_Bulb) | Wide paralyzing pulse | Can I draw the pulse, avoid it and punish the opening? | 120 / 40 / 240 | 7 |
| 19 | [BigHat](https://megaman.fandom.com/wiki/Big_Hat) | Paralyzing bomb | Do I clear the bomb first or spend that shot on its partner? | 0 / 0 / 0 | 7 |
| 20 | [BombCorn](https://megaman.fandom.com/wiki/Bomb_Corn) | Two bombs | Can I route around both targets and end in the right row? | 180 / 0 / 120 | 4 |
| 21 | [Shrubby](https://megaman.fandom.com/wiki/Shrubby) | Attack from cover | Can I remove the cover, or can my attack pass it? | 0 / 0 / 10 | 13 |
| 22 | [HonyBmbr](https://megaman.fandom.com/wiki/Honey_Bomber) | Retaliation on taking damage | Will a stray hit wake up a threat I meant to leave for last? | 0 / 0 / 0 | 4 |
| 23 | [Gunner](https://megaman.fandom.com/wiki/Gunner) | Scan and burst | Can I draw the scan away from my next firing position? | 80 / 40 / 20 | 1 |
| 24 | [FgtrPlne](https://megaman.fandom.com/wiki/Fighter_Plane) | Forward flight and gunfire | Will a short step clear both the flyby and the follow-up? | 100 / 100 / 120 | 4 |
| 25 | [DarkMech](https://megaman.fandom.com/wiki/Dark_Mech) | Paralysis followed by a slash | Can I sidestep the tracking shot and still hit its partner? | 440 / 450 / 330 | 13 |
| 26 | [SnakeArm](https://megaman.fandom.com/wiki/Snake_Arm) | Emergence from below | What will block the panel I need when it surfaces? | 180 / 60 / 180 | 7 |
| 27 | [Armadill](https://megaman.fandom.com/wiki/Armadill) | Charge after acquisition | Can I bait the charge before the other enemy takes my exit? | 200 / 160 / 200 | 2 |
| 28 | [Cragger](https://megaman.fandom.com/wiki/Cragger) | Punch from above, cracked and missing panels observed | Which panel can I afford to lose? | 150 / 100 / 50 | 13 |
| 29 | [Nightmare](https://megaman.fandom.com/wiki/Nightmare_(virus)) | Attack from behind | Can I leave space behind me without exposing my front? Native records only. | 80 / 80 / 40 | 17 |

### BN5

Treat the cues as guide leads. The [port checks](../../multirom/families.md)
provide evidence for individual actions such as Zomon's area theft.

| ID | Family | Attack cue | What does a partner change? | HP lost | First layer |
| ---: | --- | --- | --- | ---: | ---: |
| 32 | [CanGard](https://megaman.fandom.com/wiki/CanGuard) | Row marker, guard on later versions | Can I draw the sight out and still shoot during the opening? | 60 / 20 / 10 | 1 |
| 33 | [Handi](https://megaman.fandom.com/wiki/Handy) | Timed bomb or a decoy triggered by damage | Can I read the timer before a shot intended for its partner hits the bomb? | 150 / 150 / 150 | 8 |
| 34 | [Powie](https://megaman.fandom.com/wiki/Powie) | Landing cracks panels | Can I spend this panel now and still get back across the field? | 40 / 20 / 20 | 1 |
| 35 | [Bugtank](https://megaman.fandom.com/wiki/Beetank) | Bombs with different blast patterns | Which escape stays clear of the blast and the other shot? | 150 / 120 / 30 | 1 |
| 36 | [Dominerd](https://megaman.fandom.com/wiki/Dominerd) | Armored until it bites | Can I bait the bite before the other attack lands? | 540 / 60 / 540 | 13 |
| 37 | [MetFire](https://megaman.fandom.com/wiki/MetFire) | Warps, then calls down meteors | How many clear panels do I have to lead the next strikes away? | 180 / 90 / 120 | 4 |
| 38 | [Shakey](https://megaman.fandom.com/wiki/Sparky) | Zigzag approach, circles obstacles | Can I put an obstacle between us without blocking my own shot? | 200 / 200 / 160 | 7 |
| 39 | [NinJoy](https://megaman.fandom.com/wiki/NinJoy) | Kunai from cover | Can I get a clear angle without crossing its partner's line? | 90 / 90 / 30 | 9 |
| 40 | [Lark](https://megaman.fandom.com/wiki/Lark) | Two-row shot from an edge | Can I reach the opposite edge when the middle row is unsafe? | 60 / 40 / 60 | 7 |
| 41 | [BomBoy](https://megaman.fandom.com/wiki/BomBoy) | Pushed explosive | Do I have time to push it back or a clear angle to hit the source? | 60 / 60 / 60 | 4 |
| 42 | [Zomon](https://megaman.fandom.com/wiki/Zomon) | Area theft confirmed, two sword ranges | Which retreat still works against the second swing? | 240 / 210 / 210 | 5 |
| 43 | [Drixol](https://megaman.fandom.com/wiki/Drixol) | Rush along a row, then dive from above | Can I dodge the rush without cornering myself for the dive? | 150 / 120 / 180 | 6 |
| 44 | [Batty](https://megaman.fandom.com/wiki/Batty_(virus)) | Low shot can spread from an object | Does cover against one attacker amplify the other's shot? | 100 / 80 / 100 | 4 |
| 45 | [Skarab](https://megaman.fandom.com/wiki/Skarab) | Slow returning bone | Can I leave the row and get back before the return pass? | 160 / 120 / 160 | 7 |
| 46 | [Draggin](https://megaman.fandom.com/wiki/Draggin) | Stops warping to breathe fire | Is the firing angle safe for long enough to punish that stop? | 210 / 120 / 120 | 8 |
| 47 | [Whirly](https://megaman.fandom.com/wiki/Whirly) | Rush turns at the target's column | Can I draw the turn early without stepping into its partner's shot? | 60 / 60 / 40 | 4 |
| 48 | [Marina](https://megaman.fandom.com/wiki/Marina) | Submerges, fires diagonal bubbles | Can I hit it between dives without crossing a bubble? Native records only. | 150 / 150 / 150 | 6 |
| 49 | [Flashy](https://megaman.fandom.com/wiki/Flashy) | Adjacent shocks then diagonals | Which step avoids the second pattern as well as the first? | 90 / 60 / 90 | 13 |
| 50 | [Eleogre](https://megaman.fandom.com/wiki/Eleogre) | Marks a column for repeated lightning | Can I leave that column while its partner pushes me to change rows? | 90 / 90 / 90 | 7 |
| 51 | [Cactikil](https://megaman.fandom.com/wiki/Cactikil) | Bouncing head is the target | Will another enemy block my shot at the head before it returns? | 60 / 60 / 80 | 1 |
| 52 | [WuNote](https://megaman.fandom.com/wiki/WuNote) | Bush traps and a short thrust, extra object observed | Can I clear a safe route before an attack forces me onto a trap? | 60 / 20 / 60 | 7 |
| 53 | [Appley](https://megaman.fandom.com/wiki/Appley) | Guard, can heal a survivor on deletion | Should I finish Appley first so the heal is wasted? | 60 / 90 / 60 | 7 |
| 54 | [BigBrute](https://megaman.fandom.com/wiki/BigBrute) | Cross-shaped flame | Will the other enemy push me away from the back? | 120 / 90 / 120 | 8 |
| 55 | [TinHawk](https://megaman.fandom.com/wiki/TinHawk) | Airborne between dives | Can I hold a shot for the dive without standing in another attack? | 300 / 120 / 210 | 8 |
| 56 | [Bladia](https://megaman.fandom.com/wiki/Bladia) | Frontal guard and a slash that cracks a column | Can I draw the slash before I lose my last return path? | 150 / 150 / 150 | 8 |

### BN4

Treat the cues as guide leads. The [port checks](../../multirom/families.md)
cover specific details such as which Spidy versions leave webs.

| ID | Family | Attack cue | What does a partner change? | HP lost | First layer |
| ---: | --- | --- | --- | ---: | ---: |
| 64 | [Billy](https://megaman.fandom.com/wiki/Billy_(virus)) | Tracking spark | Can I move long enough to lose it while preserving a line of fire? | 15 / 15 / 30 | 4 |
| 65 | [Spikey](https://megaman.fandom.com/wiki/Spikey) | Teleport and fireball | Can I punish a stop without crossing the incoming shot? | 90 / 60 / 90 | 4 |
| 66 | [Shrimpy](https://megaman.fandom.com/wiki/Shrimpy) | Moves vertically and fires down a row | Which splash panel do I need to keep clear? | 60 / 90 / 60 | 6 |
| 67 | [Walla](https://megaman.fandom.com/wiki/Walla) | Row trigger, fangs across two rows | Can I cross its row and still reach the row the fangs miss? | 140 / 120 / 140 | 4 |
| 68 | [Elmperor](https://megaman.fandom.com/wiki/Elemperor) | Terrain can heal it and spread | Is changing the panel a better first move than attacking an enemy? | 210 / 210 / 120 | 8 |
| 69 | [CirKill](https://megaman.fandom.com/wiki/CirKill) | Circles, fires on alignment | When can I cross its row to line up a shot at the other enemy? | 210 / 150 / 210 | 7 |
| 70 | [Mettaur](https://megaman.fandom.com/wiki/Mettaur_(virus)) | Wave from a summoned body | Does the extra body block my shot at its caller? Summon only. | 80 / 40 / 80 | - |
| 71 | [Melody](https://megaman.fandom.com/wiki/Melody) | Repeated landings | Where can I lead it without losing my return path? Summon only. | 45 / 15 / 15 | - |
| 72 | [VolGear](https://megaman.fandom.com/wiki/VolGear) | Tracking or marked fire | Can I wait to see which pattern this version uses before I move? | 80 / 40 / 80 | 5 |
| 73 | [Kilby](https://megaman.fandom.com/wiki/Kilby) | Strikes a column from above | Can I hold the top row while its partner attacks? | 120 / 140 / 30 | 8 |
| 74 | [MagTect](https://megaman.fandom.com/wiki/MagTect) | Pull toward the front | Can I change rows in time when I cannot retreat? | 120 / 30 / 60 | 4 |
| 75 | [Spidy](https://megaman.fandom.com/wiki/Spidy) | Incursion and pursuit, webs at higher versions | Can I keep a connected escape route as the arena shrinks? | 320 / 240 / 280 | 16 |
| 76 | [Boomer](https://megaman.fandom.com/wiki/Boomer) | Guard and perimeter shot, straight shot when alone | Should I leave it for last if that puts the middle in danger? | 0 / 0 / 30 | 6 |
| 77 | [Dharma](https://megaman.fandom.com/wiki/Dharma) | Ricocheting puck, mines on later versions | Which way will the puck return after the first dodge? | 60 / 45 / 75 | 4 |
| 78 | [Weather](https://megaman.fandom.com/wiki/Weather_(virus)) | Elemental breath, ice and grass observed | Can I still reach the back column after the terrain changes? | 80 / 80 / 20 | 4 |
| 79 | [Moloko](https://megaman.fandom.com/wiki/Moloko) | Rush resets its protection | Can I land the second hit before its guard comes back? | 160 / 60 / 160 | 4 |
| 80 | [Gaia](https://megaman.fandom.com/wiki/Gaia) | Hammer with an opening to hit back | Can I wait for the opening when another enemy wants me moving? | 60 / 40 / 60 | 4 |

## Checking the roster

The [actor census](../../multirom/status.md) distinguishes a source
entry from an enemy the generator can place. Counting six-version
families, the community lists supplied for the review agree with the
source count of 29 in BN6, 30 in BN5 and 21 in BN4. A list can omit
individual slots, as it does for Kettle. Match the names to the game
and version, including the alternating base and EX versions in BN4.

- All 29 BN6 families are native. Of the 30 BN5 families, 25 have
  their own implementation. Mettaur, Champy, WindBox, Trumpy and
  Catack use BN6 equivalents under the area's translation rules.
- Of 21 BN4 families, 17 have implementations. BomBoy, Lark, Trumpy
  and WindBox have counterparts only. The BN4 Mettaur and Melody
  can appear through summons. The separate Black Earth entries
  [NavShado and NavBlack](https://megaman.fandom.com/wiki/Navi_Shadow)
  have no installed implementation. Their
  records are outside the 126 regular BN4 virus slots.
- In the four-enemy reference, SkellyEX belongs to Skarab and
  Bladia6 to Bladia. Both are the sixth BN5 version. DarkMechSP
  and PulsBulbSP are fourth versions in BN6. Their combined 1,280 HP
  says little about pursuit, guard timing and paralysis. The regular
  generator allows at most three. No change to that limit.

Of the supplied numeric damage entries for installed versions,
108 of 160 in BN6, 31 of 150 in BN5 and 27 of 102 in BN4 differ
from the stat the engine reads. For example, the list gives BigHat
zero and the V1 record gives 10. The actor census checks the raw
stat against each source ROM. It need not describe the damage of
a particular attack. Use the list for names and clues, the installed
records for generation, and the battles for what actually landed.

### Checking the curve

Sampled the first two ordinary draws on all 19 layers of Nets 1, 2,
3, 4, 5, 9, 11, 21, 50 and 101. The run seeds were
`0xEC0A0000 + 7919 * i` for `i` from 0 to 99. These were 38,000
draws with all three games, equal weight per layer and no player
progression between Nets. They do not measure encounter frequency
on a played route. The medians below use the largest hit field in
a fight and the whole group's estimated pressure. The percentage is
the share of fights with three enemies.

| First Net | Hit field | Pressure | Trios |
| --- | ---: | ---: | ---: |
| Act 1 | 10 | 80 | 12.7% |
| Act 2 | 20 | 190 | 28.0% |
| Act 3 | 40 | 310 | 31.8% |
| Act 4 | 80 | 420 | 38.3% |
| Act 5 | 100 | 682 | 34.5% |
| Act 6 | 140 | 860 | 37.2% |
| Nest | 120 | 625 | 50.0% |

A harder act can start with one enemy after a trio. The Nest also
eases off after act 6. Rebuilt Nets can keep increasing group pressure
after the median hit field reaches 200 on Net 3. By Net 4 about 94%
of these draws were trios. By Net 21 it was 97%. From there, study
what the combinations ask the player to do. The stationary pressure
estimate can exceed the test character's entire health at that depth.

All 69 ordinary families appeared in the first Net sample. Across the full
sample, mixed groups included all 66 eligible families and all 36
versions of the six newest families. The sample contained 398 of
414 ordinary version slots. Installation alone does not ensure every
version is rolled.

The absent slots, numbered from one in engine order, were HeadyA 5,
KillrEye 5, WindBox 3–6, Trumpy 5–6, Shrubby 6, Nightmare 2–3 and
Marina 2–6. None is eligible for a plain first-Net group. WindBox
3–4 and Nightmare 2–3 have placements in the area's source records.
The census found none for the other twelve in the lists it scanned.
The game can still scale a placed enemy to a different version.
[Template coverage](encounter-groups.md#the-complete-pair-sweep)
answers a different question about what fits under each act's limits.

Rescoring the original signature fights put 52 of 1,900 past a cap.
The sample includes the second draw on layer 1 and the first on
layers 2–19. Regenerating the same seeds left zero over the cap.
The rules for adding a third enemy stayed the same. Different choices
changed the actual count on 55 of 3,800 first Net draws and 872 of
34,200 rebuilt draws.

### Limits of the measurements

The new V1 stationary checks differed from the saved family pass for
Piranha, Swordy, MetFire, Marina, Appley, Billy and Shrimpy. The cause
is unresolved. The six new families agreed. Substituting the new solo
readings in a separate calculation changed none of the 378 new pair
pressure adjustments. It would change some older pairs. The existing
family scores and previous pair scores are unchanged. Before recalibrating
those families, repeat the solo and pair passes together on one build.
