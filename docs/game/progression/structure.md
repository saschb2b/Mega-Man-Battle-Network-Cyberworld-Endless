---
type: Design
title: "The structure"
description: "The progression structure: depth decides difficulty, the short and endless nets, per-act HP and damage targets, how battles, BN5's records, areas and guardians are chosen, the battle floor, growth, risk the player chooses, the Cybeast, later cycles."
tags: [game, progression]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T01:07:51Z }
---

# The structure

## Principles

1. Depth decides how hard a battle is. The area decides which viruses and
   which Navi, within that limit.
2. Every limit is measured against the max HP MegaMan is expected to have
   at that depth.
3. The player sees a threat before committing to it, and extra risk is a
   choice that pays.
4. Everything is decided from the run and layer seeds, before the game's
   RAM is involved, so layers stay reproducible.

## The short net and the endless net

A new run is the short net ([The meta layer](../meta/overview.md)): layers 1-9 are the endless
net's first three acts, as they are below, and layer 10 is the Cybeast
Nest, paced as a fourth act (its battles in act 4's band, its guardian,
one of the Nest's own, picked and versioned as a fourth act's, never SP).
Its fall wins the run. The endless net, opened by a win, is the whole
structure below. A threat rung ([The meta layer](../meta/overview.md)) adds one constraint to
either: a virus version up from act 2, heals only where an act is sure of
one, dealers half again, guardians at EX from act 2, SP Navis in Servers
from act 1.

## The act

Each three-layer act starts with this rhythm. On the main path of a
personal Endless run, [later cycles](#later-cycles) change its battles.

| Layer | Battles | Services |
| --- | --- | --- |
| First | The easier half of the act's band (the run's first layer: its first two battles) | Mystery Data; a Net Dealer from act 2 on (a shop at 50% on the run's first layer) |
| Second | The full band; a marked Server challenge may appear | Net Dealer and Recovery Mr. Prog, always (in Green [his vegetables](../field-games.md#greens-kitchen) in place of his patch) |
| Third | The full band | Heal and Net Dealer before the arena, then the guardian |

The guardian leaves its reward (see [Growth](#growth)). A trip to
[Lan's HP](../../world/home/lans-hp.md) after the act restores MegaMan
to full HP. The act card names the area and its guardian, so the player
can prepare the folder for it.

## Targets per act

For the first cycle. MegaMan's HP assumes the growth below and no HPMemory
bought; the value before this structure is in brackets.

| Act | Layers | MegaMan max HP | HP per battle | Hardest hit | Versions | Guardian |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1-3 | 100 (100) | 90-160 | 30 | V1 | 400-600 V1 |
| 2 | 4-6 | 200 (160) | 150-280 | 80 | V1 | 600-700 V1 |
| 3 | 7-9 | 300 (220) | 200-360 | 120 | V1-V2 | 800-1000 V1 |
| 4 | 10-12 | 400 (280) | 280-420 | 160 | V2 | 1100-1300 (Colonel V1, EX of the 800s) |
| 5 | 13-15 | 500 (340) | 350-500 | 200 | V2-V3 | 1100-1500 EX (the Undernet) |
| 6 | 16-18 | 600 (400) | 400-580 | 240 | V3 | 1200-2000 EX (the Graveyard) |
| Nest | 19 | 700 (460) | 450-650 | 280 | V3, SP | SP |

"Hardest hit" is the damage value of the strongest virus in a formation,
kept to about 40% of MegaMan's HP, so no single hit takes more than half.
At act 1 that keeps Puffy, Trumpy, WindBox and ScarCrow (80-100 damage)
out until MegaMan has grown. The first act allows a third of MegaMan's HP:
with the starting folder a playtester lost the run's first battle to two
viruses hitting for 20.

## Choosing battles

For each formation the area offers, the engine sums its viruses' HP and
takes the highest damage value, reading both from the ROM's enemy table for
each version. It then picks the highest version, up to the act's, at which
the formation fits the act's HP band and damage cap. A formation that does
not fit even at V1 is left out on that layer. If an area leaves nothing,
the band widens by one step before any formation is allowed.

Two more rules from Slay the Spire: the first two battles of a run, and
every battle on the first layer after each guardian, come from the lower
half of the band (a new act eases in: its viruses hit harder and the step
from the last act's easiest is large), with
two thirds of its hardest hit and two viruses at most where the area has
such battles (the run's very first battle keeps the formation's first virus
alone), and the same formation does not come twice in a row.

No battle before the Undernet (act 5) holds two DarkMechs: they teleport
beside MegaMan and slash for more than their damage value says, and a
pair took a playtester from 480 HP to 20 in act 3. CopyBot's comps hold
them only in pairs, so DarkMechs now first come in the Undernet, their
own area in BN6.

A rare virus (one, the others unchanged) may come from act 3 on, 3% of
battles and 2% more each later cycle, and only when the battle still fits
the band with it. BN6's own rare battles (byte 7 of a BattleSettings record)
are left out: the game holds them back until a family has been deleted 16
or 32 times.

Sky HP and Green HP each have a single random battle of their own: every
act 2 battle on Sky HP was Gunner and FgtrPlne. Two battles in three there
come from the area each homepage stands in (the Sky, the Green Area),
inside the act's limits as always; the report shows Sky HP's act 2 battles
across nine kinds of virus since. Two more areas bring too few kinds of
virus: the Aquarium Comp's Piranhas and Quakers take 70% of its battles (a
playtester met nothing else in seven fights) and the ACDC HP has three
kinds, 85% of them two. One battle in three there comes from the town's
other area (the Aquarium HP, Central Area): 11 and 9 kinds of virus in the
report, the two commonest about half. And a battle that shares a family
with the last one is a third as likely as it would be (six of a
playtester's seven act 1 battles in the RoboDog Comp held Gunners): the
area keeps its viruses, but not the same ones fight after fight.

## The battle floor (26 October 2026)

Every layer without a guardian has at least one random battle, Phase 1 of
[the core loop](../core-loop.md) ("A battle floor"): 43% of the layers of
seeds 1-12 had none, and an act could be a walk to its guardian. It serves
the run's own dialectic, preparing for the act's guardian against the walk
that costs time: a layer's battle is where the folder is tested and chips,
zenny and busting levels come from, so a layer without one is all price
and no find. The pattern is bad-luck protection (pity), as loot systems
bias a drop upward after a dry spell, on BN6's own roll and never in its
battle:

- BN6's roll ([BN6's battles](../../rom/battle.md), Encounter odds and classes) checks once
  each 0x40 of the walk since the last battle, its odds rising with that
  walk, scaled by the map's class; the maps the layers take over have
  classes 3, 5 and 6, and class 6 gives nothing before 0x380, longer than
  many a layer's walk. On a layer still without a battle, past 0x100 of
  the walk (about a quarter of a layer's), the walk reads 0x400, BN6's
  best row, so its roll comes at its own moment with its best odds
  (`src/director/battle_floor.c`). Once a battle has been fought there,
  BN6's walk counts as BN6 counts it.
- The few layers it misses hold their exit pad shut, and stepping onto it
  starts the battle the layer owes, the same roll; the pad opens after it.
  Over seeds 1-12 that was 1 layer of 92.
- Not on a guardian's layer (his battle is its own), a dark layer's board
  (its battles are the board's), a trip back (the player's errand home),
  or where BN6's random battles are off: the Undernet's and Sky's, whose
  HeelNavis start the battles there ([the lookouts](../field-games.md#the-undernets-lookouts),
  [the patrols](../field-games.md#lights-out), 23 December 2026). Those
  layers can be crossed without one. A layer haunted by
  [EvilSpirits](../field-games.md#five-strikes) owes its battle until
  they're all gone, and has none after that.

The battles are the roll's as ever, so the first act keeps its gentler
openings (the run's first two battles and the first layer after each
guardian from the lower half of the band, above). MegaMan's walk and BN6's
battles are untouched; what a layer seed makes is too (no `LAYER_MAKE`).
With it, over seeds 1-12 (the autopilot, `--dev god,onehit`, 60000
frames), layers without a guardian went from 0.27-1.00 random battles a
layer by act and 41 of 106 without one to 1.23-1.50 and none, acts from
1-4 to 2-5; on act 1 played as it is (30000 frames) viruses ended 3 runs
of 12 (2 before) and the guardian 7 (10 before), two runs still going.
`build.py pacing` holds every layer to it ([Measuring it](measuring.md)).

## BN5's battles: one band, floor and cap (4 October 2026)

Where Battle Network 5's areas dress an act, its random battles are BN5's
own records, fought in BN6's engine since issue #82's D1 ([One net: the design](../../multirom/one-net.md),
One net: `xterritory_encounter`, BN6's step counter rolling them as its
own; before it in BN5's engine on a second core, Guest battles; where a
family of its could not be moved in, the BN6 area's own battles).
They were held to the act's band from above only: a record's viruses' HP
together at most the band's top, its strongest hit at most the cap. BN5
places its records by its story, so from act 2 its early areas fell far
under the band: ACDC Area's own at act 2 were 80 to 200 HP against 150 to
280, Oran Area's at act 3 100 to 230 against 200 to 360. The owner's call:
a band with a floor and a cap, as BN6's battles have.

What scaling means here, measured on both games' data:

- **BN6 scales by choice, not by multiplying.** The engine never raises a
  virus's numbers. Depth sets the act; the act sets the band (HP from its
  floor to its top, a cap on one hit) and the versions allowed (V1 to V3,
  one more on later cycles and from threat 1). Each formation an area
  offers is taken at the highest version that keeps it under the band, and
  those that reach the floor are preferred: the formation and its viruses
  stay BN6's own; only which of BN6's own versions comes changes.
- **BN5's viruses come in families of versions too.** Its ids table gives
  each enemy its version, type and AI index, as BN6's does: one AI index
  is one family, six versions each, its ids in a row (the Mettaur's 1 to
  6: 40, 70, 100, 150, 200 and 300 HP, hits of 10 to 200). A record is a
  formation whose viruses can be taken up their families the same way.
- **So BN5's battles scale as BN6's.** Each record of the map's is taken
  at the most versions up (to the act's version, never below its own)
  that keep it under the band's top and cap; those that reach its floor
  are the pool; fewer than four there, the area's other maps' and then
  BN5's other areas' join, each record once; none inside the band at all,
  the same three under the floor; nothing under the cap anywhere, the
  map's own weakest. The battle's copy of the record carries the raised
  viruses (their ids in a copied entity list), so its results screen's
  rewards are theirs. Nothing is multiplied: every virus is one of BN5's
  own, at a version BN5 has.
- **The dialectic** stays BN6's fair challenge against the area's
  identity: a territory's battles are its own formations first, grown to
  the act, and only a thin pool borrows from BN5's other maps.
- **In BN6's engine (D1)** the same pool, the act's version by tier (BN6's
  V1 lets BN5's records go to V1EX, V2 to V2EX, V3 to V3EX), BN6's easing
  (an opening battle the band's lower half, two viruses at most, the run's
  first one virus), BN6's repeat rule and its random numbers; a family
  both games have is BN6's at the tier of its version, measured by BN6's
  stats.
- **Encounter groups** ([Encounter groups](encounter-groups.md), on since
  12 November 2026): each act has a signature family by the run's seed,
  and one battle a layer is its beat, the family alone, in a pair, in its
  constellation, built from every ROM's families inside the band, the cap
  on one hit, a cap on pressure and one on cost; the Server's challenge is
  the signature's hardest constellation. A layer's other battles are the
  area's own. They replace the one-in-four visitor of the other net and
  the deep's coin between the nets ([One net: the design](../../multirom/one-net.md)):
  a layer's own battles are its area's, an older net's area's its own
  records, in the deep too.

`build.py pacing` measures it: every act's territory battles as BN6's
engine fights them (native, opening and challenge rows, with how many of
the older net's), the
deep's acts, and every act's arcs and group battles against their limits
([the pacing report](../../devtools/pacing-report.md)): none past the
band, at threat 0, over every territory and cycle.

## Choosing areas

Areas fall into three tiers by their own battles:

| Tier | Areas |
| --- | --- |
| Opening | Central, the first home computers (0x8C), Seaside |
| Middle | Judge Tree Comp, Green, Green HP, the homepages (0x88, Aquarium HP's battles among them), the second home computers (0x8D), Sky HP (its battles all 200 HP), Aquarium Comp (its pools and water mazes a hard first map), Robot Control Comp (the battles that fit act 1 are all OldStove and Mettaur; from act 2 Champy and Gunner join them) |
| Late | Sky, Mr. Weather Comp, ACDC HP, CopyBot's comp |

Act 1 draws from the opening tier, act 2 from opening or middle, act 3 from
middle or late, act 4 from late. Every run still varies, and the areas
whose viruses are late in BN6 come late in the run. The battle budget above
keeps any area safe even when a tier runs short.

Acts 5 and 6 changed places: the Undernet's battles are lighter than the
Graveyard's, and BN6 keeps the Graveyard for after the story. Beast Out then
came from the last guardian before the Nest (since issue #109, from the
Cybeast at the Nest itself). Runs saved before keep their order.

## Choosing guardians

Each area keeps its pool of Navis. A guardian is drawn from the Navis of
the area's pool whose HP at the act's version falls in the act's band;
when none does, from all Navis in the band; only then the pool's nearest.
Acts 1-3 fight V1, acts 4-6 EX where it fits and V1 otherwise. Act 1 meets
BlastMan, DiveMan or SpoutMan, alike, and a new run from the title draws
the next seed's run where its act 1 guardian is the last run's (the
profile keeps it). Act 2 meets HeatMan, SpoutMan and CircusMan at their own
HP, and SlashMan, TenguMan and JudgeMan, 800 at V1, at its band's top, 700
(`pacing_guardian_hp`; on later cycles and in every other act a guardian of
BN6's has his own HP). A later act draws again where it met an earlier act's
guardian and another fits (SpoutMan lies in both of the first two bands).
Colonel appears from act 4 on. Over 500
drawn runs every guardian lies in its act's band (`build.py pacing`).

## Growth

MegaMan reaches about 100 HP more per act:

- A guardian gives 5 HPMemory (+100 max HP) in place of 3. On an act
  clear the crystal leaves current HP alone. The greeting at home ends
  with a full heal, before the checkpoint. A guardian on a route that
  continues directly, like the first of two in the short Nest, still
  heals at the crystal. The run's last guardian gives only his chip.
- A guardian also gives its own Navi chip at the version fought (V1, EX,
  SP). Beating a Navi and getting its chip is Battle Network's own reward.
- From act 2 on, 15% of the rich Mystery Data (the best of three
  qualities) hold an HPMemory, blue as the game keeps them.
- The Net Dealer's HPMemory costs 800 zenny in act 1 and 400 more each
  act, not more each layer. The NaviCust vendor's programs cost a quarter
  of the game's prices (its endgame's) plus 200, and 200 more each act:
  SuperArmor 1000 zenny in act 1, Attack+1 700.
- Every Net Dealer stocks a chip of the element that answers its act: the
  one that hits the act's guardian twice as hard, or with a guardian weak
  to none, the one half or more of the kinds of virus the area's battles
  can hold at that depth are weak to, two kinds at least, each at every
  version the act's battles can roll (Swordy2 is Fire, Swordy3 Aqua;
  `counter_element` in `loot.c`; a mixed area such as CopyBot's comps gets
  no word, and `build.py pacing` lists each act's areas), and says so,
  naming the guardian ("Word is, BlastMan can't stand Aqua chips"). Both
  of BN6's wheels count: Aqua beats Fire, Elec Aqua, Wood Elec and Fire
  Wood; Sword beats Wind, Wind Cursor, Cursor Breaker and Breaker Sword
  (an enemy's traits, `enemy_weakness` in `data.c`; a chip's icon,
  `chip_hits_with`). SlashMan can't stand Breaker chips, EraseMan Wind,
  TenguMan Sword, GroundMan and DustMan Cursor: the dealers had said they
  had no weak element (issue #39), and a Sword's 80 took 160 of
  TenguMan's HP. A guardian weak to none (ProtoMan, CircusMan, JudgeMan,
  Colonel; ElementMan, whose element changes as he fights) is answered
  by the hardest hit on the list instead, and the dealer says so, and
  names the viruses' weakness. The answer is a sword only where Sword is
  the weakness (swords did not reach CircusMan at his back column;
  TenguMan hovers right in front between his dashes).
  It is the hardest hitting of the first eight Standard chips of that
  element the depth rolls that strike outright (the cheapest was
  IceSeed, 10 damage; a Mega chip like DiveMan goes one to a folder) and
  hit the act's guardian for at most a third of its HP, doubled (an
  AquaSwrd, 160 doubled, took 320 of BlastMan's 400 in the first hand),
  and two are in stock: one in a 30-chip folder missed a whole guardian
  fight. Where no chip of the element is that light (act 1's Elec pool
  has Thunder alone), the lightest over it, and only one; the dealer
  says which. `build.py pacing` lists every act's answers per element.
  Reading the act card, buying for it and winning with it is the loop a
  playtester called the best moment of the game.

A start gift adds a choice before the first battle: on layer 1 a Mr. Prog
offers [one of three gifts](../reward-pick.md#dive-gift). The opening
offer has two HPMemory, a fitting attack or a NaviCust program. A single
reroll replaces all three on a personal dive. If the
last run ended before the first guardian, he gives an HPMemory first
(`Profile.last_depth`, which took the place of an unused field).

## Max HP: a soft cap at 1000 (issue 934, the owner's call of 29 November 2026)

HPMemory's count into max HP has a soft cap at 1000, BN6's own. Past it,
HPMemory counts for nothing; max HP grows past 1000 only through NaviCust's
HP+ parts (HP+50 to HP+500, no cap, held to their tiers in
[navicust.md](../navicust.md)). This replaces the 29 November reading that
lifted the cap to 9999: the owner's reason was power creep, and an endless
HPMemory counter is linear growth bought with zenny.

Why 1000 and not none. A dark battle costs MegaMan 20 max HP
([DarkChips](../meta/darkchips.md)), and HPMemory is the price's refund.
Below the soft cap that refund is full, so a dark power is paid for one
HPMemory a battle and no more. Past it a refund would only raise the
ceiling, so the cost of a dark battle there is permanent until a NaviCust
part covers it. Overuse is corrected by the player's choice, not by a rule:
a player who wants unlimited dark chips pays HPMemory each time, and one who
does not takes the lower max.

Research: Destiny 2 gates power with a soft cap (below it, most drops raise
power; past it, gains are limited), a powerful cap (reached only through
weekly, limited Powerful rewards), and a pinnacle or hard cap (only Pinnacle
rewards, weekly and limited). The numbers move every season (Shadowkeep 900,
950, 960; Lightfall 1750, 1800, 1810), so none is copied. What we take is
the shape: past the soft cap growth is not linear, and it needs a scarcer
source than the ordinary drop. Sources, as snippets only, not read whole:
[Gamerant on Powerful rewards](https://gamerant.com/destiny-2-tier-1-2-powerful-rewards/),
[GamesRadar on Bright Dust and Powerful rewards](https://gamesradar.com/bungie-explains-destiny-2s-new-bright-dust-and-powerful-reward-economies),
[GamingBolt on Shadowkeep's power progression](https://gamingbolt.com/?p=417625).
Our scarcer source is NaviCust: a part's HP is a chip-slot trade-off, so its
growth is bounded by the build and not by the number of HPMemory bought.

Consequences. The uncapping of 29 November (the count lifted to 9999 in the
core's copy) is withdrawn: BN6's cap stays, read and not patched. At the cap
the Net Dealer's HPMemory row is not on his list (BN6's list leaves out an
entry with no stock; the row's stock is held aside in its entry's spare
byte, so a row bought is never given back), zenny is not taken for it, and
the reward pick drops its HPMemory choice and offers the other two. Below
the cap all of it is as before. The acts' HP budgets and damage caps were
measured below 1000 and are not changed here; no price, drop rate or battle
moved.

The other three givers (issue 967). A guardian's five, a rich Mystery
Data's one and the NetBattler's vow (two) were still given and named at the
cap, and BN6's cap cut them to nothing: a line that said more than happened.
Their scripts and contents are made with the layer or the visit, before a
CONTINUE's state is loaded, so the director reads the cap as the game runs
(`src/director/director_hp_cap.c`, each frame):

- **Guardian Data** skips HPMemory. The full heal at home still applies.
  The script holds two sets of boxes and reads an event flag the director keeps
  (`LAYER_HP_CAPPED_FLAG`, as the Recovery Mr.Prog's `LAYER_HP_FULL_FLAG`).
  Nothing stands in: the Cross, the chip, the ExpMemry and the program draft
  are the reward, and anything more past the cap would be the power creep
  the cap is there to stop.
- **A rich Mystery Data** that rolled an HPMemory holds what a rich data
  holds otherwise, a chip three tiers up (`loot_rich_chip`, rolled aside
  as the layer is made, so the layer's other rolls are as they were). The
  director writes it over the HPMemory in the data's content in the core's
  ROM copy, and the HPMemory back if max HP falls under the cap again (a
  dark battle's 20).
- **The vow** pays the original act's [cash request rate](../economy/overview.md)
  at a visit begun at the cap. This replaces the two HPMemory's retail
  price from issue 967. The cap as the visit began stays in the act's
  note, so a CONTINUE at home offers and pays the same. [Jobs](../../world/home/jobs.md)
  keeps an accepted cash amount even when the next visit begins below the cap.

These are the game-design lens's hollow reward: a reward named that feeds
nothing. A reward of a kind the find already holds keeps each giver what it
was, and none of them is made larger than below the cap.

## The economy (issue #154)

What a run finds opens act by act ([Economy](../economy/overview.md), `src/core/economy.c`):
the first act lays half the green Mystery Data, a green data keeps its
chip six times in ten (zenny in its place), the plain finds (green and
blue data, a dealer's shelf, a request) hold a quarter of the good chips'
weight and fewer extra rich data, finds hold half the zenny (a guardian's
chip-entry zenny too) and none leans to the folder's codes; each opens on
a logarithm to what it was by the endless net's sixth act (the short
net's third), never past it. Act 1 gives about 9.5 chips and 2,630 zenny
where it gave 12 and 3,550: at its dealer a run has 930 zenny, the
answer's two copies or the HPMemory. The far detour's rich data, purple
data, Servers' prizes, the gift, the Guardian Data, the dealer's answer
and BN6's own battle rewards are as they were. The traders pick a
prize's code as BN6 does, three in four one the pack lacks.

## Risk the player chooses

- The Server challenge never appears on layer 1 and fights the next act's
  band one version up, at the layer's own depth (not three layers deeper).
  A win pays a pick of one chip from three on top of the game's own
  reward, on the collector's vault's screen: one that attacks, one that
  helps and one of either kind, each [worth the most](chip-worth.md) of four
  rolled two layers deeper: the ones the layer's Net Dealer doesn't sell
  first, and one in the folder's codes or \* counts three times its worth.
  All three are named in the offer. Beside them stands a NaviCust program, one of the four to take
  ([The NaviCust](../navicust.md), 2). B leaves them at the Server, whose talk opens the pick again
  until one is taken. From act 4 it may hold the area's SP Navi, who keeps his own
  HP: never Bass BX, MegaMan's beast or the place of the Navi the US
  version cut, whose records the Graveyard's and the Nest's tables hold
  beside the story's SP Navis (`navi_challenge`, `super_reserved_ai`): the
  super bosses come at their own places ([Super bosses](../bosses/super-bosses.md)).
- Why a pick, and no skip that pays (the game-design skill, 26 October
  2026; [the core loop](../core-loop.md), Phase 2): the run's dialectic is
  press on or hold back, and the Server is its sharpest "press on", so
  its pay is a decision about the run's build (Hades' boon draft, pick
  one of three), not a roll. A chip goes to the Pack, which has no slot
  to fill, so the cost of a pick is the two left behind, and a skip that
  paid (BugFrags, as the NaviCust draft's does, where programs fight for
  the board's cells) would be a second faucet without a budget behind
  it. The tier stays the old prize's (two layers deeper, four rolls of
  its kind a chip): `build.py economy` finds a good chip among the
  three at 99 to 100% of Servers by act.
- **A run from its battle leaves the Server standing** (the game-design
  skill, 15 November 2026): its talk asks again, the same viruses, one
  box naming its three chips and the question. kai11 ran from one, and
  its talk said "The signal's quiet now,Lan." with the viruses still
  there and no way back to them (session 78). Only a win pays, so a
  second try costs what the first did: the HP spent stays spent, the
  layer's one heal with it, and running pays nothing to farm. "Quiet" is
  the won Server's word, once its chip is taken. A Navi gate's SP and
  the Glitch layer's copy stand again after a run the same way
  (`choice_again` in `src/director/director.c`); ProtoMan's race does
  not, a run from it a loss ([the rival](../rival.md)).
- Every act from the second forks at its first layer's exit pad: its
  second layer as it is, or a risked layer in its place, the Undernet's
  (tougher viruses and better Mystery Data), a dark layer or the run's
  Glitch layer, at the price of the second layer's Net Dealer and heal
  ([A layer's ways on, chosen at the pad](../ways-on.md)). Before 29
  November 2026 the Undernet's was a layer more behind a dark flame.
- Busting Level stays the game's: a clean, fast battle already earns better
  drops.
- At the endless net's deep forks (before acts 5 and 6), where the area's
  dress is BN5's or BN4's, a second way leads to [the older Net's
  legend](../bosses/legends.md) in the guardian's place: Nebula Grey,
  Duo, BN5's or BN4's Bass, 2000 to 4000 HP above the band, his data a
  GigaChip in place of a Navi chip beside the form's power; the row and MegaMan's read
  say so before the choice.
- Bass, once the Secret Area has been cleared in any run, waits behind its
  golden gate, and says so before it opens: Bass 1800 HP, Bass SP 2700
  once beaten, Bass BX 3400 once beaten twice with the Cybeast fallen,
  BN6's own records, above every act's band.

## The Cybeast at the bottom of each Net (issue #100)

The endless net's Nest is the Cybeast's den: BN6's own final battle,
Gregar at 2500 HP on the first Net and Gregar SP at 4000 on every Net
after it, where the Nest's SP guardians stood at 1500 to 2000 (SlashMan
SP half the runs, EraseMan SP and ProtoMan SP a quarter each). It stands
above the bands by design, the capstone the Net was built down to, met
with everything the run has gathered: every Cross and GigaChip, five
HPMemory a guardian; BeastOut is its own fall's, for the Nets after
(issue #109), but in a run that brought it. The Net's clock adds its
tenth a notch to it as to any guardian. The short net's Nest keeps its
guardian, paced as a fourth act. `build.py pacing` shows them beside act
6's band.

## Later cycles

Each new Net adds a quarter of the original band and damage cap, and one
virus version up to SP. Guardians are SP. The chance of a rare virus rises
two percentage points per cycle. From the third cycle the middle layer's
heal is no longer certain. The run's first layer always has a heal.

The area comes back. Its opening difficulty lasts for the first ordinary
fight of the rebuild. From the next fight, even on that same layer, the
Net [changes partners](encounter-groups.md#after-gregar) around a familiar
virus. A wall can cover a rear attacker one fight and a panel breaker
can make it hard to keep moving the next. The deeper the dive, the more
often a third family joins them and the stronger the combinations the
Net can choose. Each virus keeps the HP and damage of its own version.

## The last command

[Dr. Hikari's night crew](../base-camp.md) sees him first, at the end of
the short net and between the endless net's acts: a second signal of
MegaMan's name that isn't running away. It's one MegaMan in all of this,
who remembers from run to run until [he's brought home](../both-of-them.md).
From then on it's [somebody else](../both-of-them.md#the-voice) in his
words, and the scenes below have a second set of lines for that.

When the Net rebuilds, one of the things it copies is Lan's last few
commands. The other MegaMan remembers walking the path. He can still
call Lan. Can Lan get a new command through to him?

A folder that clears the field in one go has a reason to take aim again.
That is the [core loop's](../core-loop.md) choice between pressing on and
holding back, made in a battle and felt on the next layer. The other
MegaMan is a projection. He has no collision, takes no turn in the fight
and can never block the walk.

- **Before the Nest.** On layer 17, keep the first two seconds of walking
  from the first step, sampled every five frames. Remember the families
  in that layer's first ordinary fight if fought, including all three
  in a trio. A later Net takes a fresh record.
- **Layer 20.** The Net plays back the last two boxes from
  [Lan's HP](../../world/home/lans-hp.md), down to Lan asking if MegaMan
  is ready. The projection replays the player's turns and pauses on a
  piece of the pink pad. At the page turn the image splits. Neither of
  them spoke. MegaMan sees a virus in the other one's path and calls
  out. He can't get through. The signal is in the green Mystery Data.
- **The reply.** The first ordinary fight puts a lone attacker on plain
  panels with one piece of green [Mystery Data](../../rom/battle.md).
  Win with the data intact and the other MegaMan can finally answer
  Lan's question. Both MegaMen shout the same warning. MegaMan thinks
  the Net is repeating his words again until the other one names a
  different virus, the one on *his* path. They cover each other.
  Losing the data or fleeing cuts the warning short. The data pays its
  usual bonus. The call adds none.
- **Layer 21.** A stronger version of that attacker has a guard.
  When the two heard each other, the other MegaMan takes the guard and
  we face the one that changes panels. If the line broke, we meet the
  guard and MegaMan finally understands the warning. The projection
  follows the player's walk 24 frames behind. Side routes keep their
  own battles.
- **Layer 22.** The delay falls to six frames. The other MegaMan asks if
  he can come home too. He turns to hear Lan's promise, even if the data
  broke or the player got here without a virus fight. The profile keeps
  the promise, and [at home MegaMan asks about it](../base-camp.md#what-is-heard-at-home).
  A first ordinary fight here takes the family's pincer where one fits.
  The guardian keeps its own battle.
- **The second Nest.** Dad picks up a signal from the core. Lan asks
  again. This time both MegaMen answer and Lan calls them both home.
  On the way out the two walk in step until the copy stops and looks
  back. Once the lab has seen him wait he [comes along](../both-of-them.md#two-at-the-gate).
  The next Net plays their last words back. A third voice wants to know
  which two Lan meant.

The two conversations share their lines with the places the Net copied.
The game's chat script marks the pages on the other line and clears the
mark on the page turn. The projection follows that mark however long
the player takes to read. Saving the data is the decision. There is
no second question about which fight to take.

The portrait tells who is speaking. The Net plays both sides of a
recording in cool colours with faint scanlines. In a live conversation
only the other MegaMan has them. When both answer in turn at the Nest,
the first face has its usual colours and the second carries the lines.
The game still animates the face. The effect stays inside its 40 by 48
pixels, before [screen colour and blending](../../engine/lcd.md).

The break in the map runs between the two figures. Bands of the same
map slip sideways on the far side. Fragments travel in opposite
directions along the edges. The green glint in the break is the data
they need to save. As HP crosses, the edges turn green and the pulse
breaks into small pluses over the one it reaches. The picture changes
only above the dialogue and clear of the HP plate. Both figures keep
their positions and the map beneath them stays playable.

The [encounter rules](encounter-groups.md#the-pair-after-a-rebuild) apply
to the first act after each Nest on the main path of a personal Endless
run. The short Net, the week's dive, typed seeds and Gentle keep their
fights.

### The fight he lost

The Net copied a moment before deletion, too. The owner's call is to
let two personal Endless runs touch at the exact depth of the last loss.
Without a loss, the first rebuild introduces the other MegaMan. An early
loss can send a distress call before then. If the depths coincide, the
two finish their first exchange before the distress call. A dark layer
waits until its mission ends. GutsMan, a cornered Navi or another
[friend at work](../last-one-back.md#where-they-stand) on that layer
appears once the line is quiet again.

- The signal breaks up in the other MegaMan's last pose. Where the
  record has them, he names the foe from the defeat screen and calls
  out his last HP. MegaMan recognizes the fight. The last hit has yet
  to land on the other side. The copy can live past it without changing
  the player's record. This is a scene built from the loss, with no
  second battle running.
- Keep the HP for the next fight or send him a quarter of current HP,
  rounded down. The question shows the cost and both HP values and
  opens on No. Below 4 HP it waits for a recovery on this layer. Decline
  and the line breaks. Accept and a pulse travels from MegaMan to the
  other side. The copy survives. At the first rebuild he can recognize
  the voice of the one who saved him. Once the lab has seen him wait he
  stands at this act's exit and [comes along](../both-of-them.md#two-at-the-gate).
- On the next main layer he takes the step he never got to take. Only
  then can he help. After a later ordinary victory that leaves MegaMan
  down HP from the start of that fight, the pulse can travel back once.
  His growth follows ours. He sends a quarter of current **maximum** HP
  rounded down, or one and a half times the loan rounded up, whichever
  is greater. Wait for a fight that leaves room for it all. A loan of
  25 brings back 38 at 100 maximum, 50 at 200. It cannot revive MegaMan.
- Only the memory of the loss crosses runs. The [checkpoint](../../engine/saves.md)
  keeps the loan and where the two left off. A quit in the question asks
  again. A quit in either reply cannot spend or receive the HP twice.

### The voice the core kept

Keep your HP and the other MegaMan calls for Lan as the signal dies.
The core takes his data. He cannot take another step or call home.
The choice is between risking HP now to save him and facing him later.
The lost run gives him a voice and a former maximum HP. The stronger
opponent, like the loan, belongs only to the run that made the decision.

The owner chose [the empty arena](../bosses/sequence.md#the-empty-arena)
for his return. Leave a layer clear, then take the place of the first
ordinary guardian. His question to Lan is word for word the last thing
he said before he fell. When MegaMan wins, the line clears and Lan can
finally answer. This ends the ambush, and he [comes along](../both-of-them.md#two-at-the-gate)
from the act's exit. A later rebuild can make a new recording, but the core
never sends this one twice.
