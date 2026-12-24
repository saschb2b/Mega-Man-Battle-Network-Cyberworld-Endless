---
type: Status
title: "What is not ported yet"
description: "The audit of 9 November 2026: what BN5 Team Colonel's ROM holds that a run does not use yet, kind by kind (areas, families, Navis, Souls, DarkChips, chips and Program Advances, NaviCust programs, Liberation, songs, bystanders and towns, finds), each verified and sized, BN4 Red Sun's open phases beside them, and a ranked list for a content-filler version."
tags: [multirom, bn5, bn4, status]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T01:50:00Z }
sources:
  - id: bn5-rom
    resource: "Mega Man Battle Network 5: Team Colonel (USA), SHA-1 5f472f78d8de2df01d5039e045c043cb40969a39, read through tools/xrecipe.py's readers by scratch scripts (not in git)"
    title: "The owner's BN5 Team Colonel ROM"
  - id: ds
    resource: "Mega Man Battle Network 5 Double Team DS (USA), A5TE, SHA-1 251ac54ed93e680a64b2fc51f2b806d6b768acfc"
    title: "The current BN5 input for both teams"
  - id: registry
    resource: "src/core/xchips_registry.c (its rows and its header comment)"
    title: "The chip registry"
  - id: kb
    resource: "docs/multirom/, docs/game/liberation/, docs/game/core-loop.md, docs/rom/bn5-world.md, docs/rom/bn5-battles.md, CHANGELOG.md 0.20.0"
    title: "The knowledge base as of dev at 3a4309e1"
---

# What is not ported yet

**Current scope, 20 December 2026.** This is the 9 November audit of
the Team Colonel reference cartridge, with later results marked below.
Use the [live census](status.md#cartridge-census-and-generated-layers)
for current coverage. The player supplies [Double Team DS](../rom/bn5-ds.md)
for both BN5 teams. The GBA cartridge used for the original research
is only a reference. A run requires Gregar and one supported edition
of BN4 alongside the DS game.

The original audit covered the gaps after 0.20.0, followed by BN4's
open phases and a ranked list. Every claim names how it was checked: a ROM table read (the
readers of `tools/xrecipe.py` on the owner's ROM, from scratch scripts
that write nothing to git), the code that reads it, or the concept that
records it ([Status](status.md) is the checklist this audit extends). A
negative claim names the search that came up empty. Sizes: **S** a day
or less (data, wiring, a trace), **M** a few days (one recipe or chip
unit proved by `build.py xdiff`, or one generator feature), **L** a week
or more (several M, or a system). Each candidate is checked against [the
core loop](../game/core-loop.md): its lacks (pace, a climax that bites,
variety a veteran feels), what it froze (power meta, any change to BN6's
battle) and the owner's calls.

BN6 Gregar's own content a run leaves out is audited apart, in [BN6
Gregar's own gaps](bn6-gaps.md).

In the October statistics, 147 of 166 release runs carried BN5.
That predates the complete cartridge requirement. Area, music and
town lists below record the November survey.

## Net areas

All six of BN5's net areas dress BN6's (ACDC, Oran, SciLab, End Area, the
Undernet, Nebula Area: [Status](status.md)), with their themes, battle
music, backgrounds, bystanders and map objects. What is left:

| Gap | Verified how | What it takes | What it adds |
| --- | --- | --- | --- |
| **A BN5 layer laid out as its BN6 area's would be**: no stairs or raised rooms, arrow lanes, teleports' gem or Net Dealer's counter on BN5's layers | Status's open row: `netmap_kit` takes the kit of the area it draws in, and BN5's learned maps give none of those pieces | **M**: a kit learned per BN5 area from its own maps (Oran Area's arrow panels and planks lend no tiles today), `LAYER_MAKE` bumped, `build.py tiles` and a walk measure per area | The set pieces BN6's layers have, on nine runs in ten. Lack 5 (variety); must not lengthen the walk (lack 1: the [generator](../world/level-design/generator.md)'s gate) |
| **BN5's comps and homepages** (net groups 0x80-0x8F) dress none of BN6's comp and homepage layers | Status lists the six areas only; the atlas (`--atlas DIR:x0`) draws the groups from 0x80, so their maps are read | **M** per look: learned and tuned as an area's tiles are, under the atlas | "The same town, comp and guardian four runs running" (lack 5) |

## Virus families

None left. Every family BN5 has and BN6 lacks is moved and proved (25:
[Transplanted families](families.md), BN5's families, all of them). Tuby
and the unnamed AI 31-33 are left out because no battle record of BN5's
names them (all 386 of its enemy lists read; AI 31 and 32 have no ids).

## Navis

BN5's Navi ids are its id table's type 1 (`0x08014C8C`, 0x191 ids), an
AI each with six versions (V1, V2, V3, SP, DS, a blank), named by the
archive at `0x0873C978`. Read for this audit: every AI from 1 to 22 has
its own state table in BN5's Navi tables (`0x080F2374`, each pointing
past the generic states 0-5 into its own routines), so each Navi's
battle code is in Team Colonel's ROM. Which the story fights: a byte
scan of the 0x69 story records' enemy lists (`0x08113CD8`, 48 bytes read
past each pointer, so a record's number is approximate and the ids'
presence is what counts) for each Navi's ids.

| AI | Navi | In the story's records | In a run | Gap |
| --- | --- | --- | --- | --- |
| 1-6 | ProtoMan, GyroMan, SearchMan, NapalmMan, MagnetMan, Meddy | V1, V2 and DS of each | [All six as guardians](../game/team-protoman.md) since 23 November 2026 | All six Souls and eighteen Navi chips are in the run. |
| 7-12 | Team Colonel's six | V1, V2, V3 and DS | Guardians of BN5's areas, V1 to SP by band | DS left out by design ([Transplanted Navis](navis.md)) |
| 13-14 | ShadeMan, BlizzardMan | V2, V3 | Dark layers' Darkloids ([Stage 4](../game/liberation/building/stage-4-darkloids.md)) | Their chips are registered (Chips, below). |
| 15-16 | CloudMan, CosmoMan | V2, V3 | Dark layers' Darkloids, both moved and proved (CosmoMan 9 November, CloudMan 12 November 2026: [Transplanted Navis](navis.md)) | None |
| 17-18 | LarkMan, GridMan | V1, V2, V3 | [The deep acts’ guardian pool](../game/bosses/bn5-navis.md) | Their Guardian Data gives Navi chips. |
| 19 | Bass (V1-V3, SP, DS, BassXX) | V1-V3 | Moved and proved (7 December 2026, [Transplanted Navis](navis.md)); the older Net's legend of act 5 where BN5 dresses the Undernet ([Legends](../game/bosses/legends.md)); BN6's own Bass stays the super boss | DS and BassXX left out, as every DS ([Transplanted Navis](navis.md)) |
| 20 | Nebula Grey | Its two records, music 0x17 | Moved and proved (7 December 2026, [Transplanted Navis](navis.md)); the run's last act's guardian where BN5 dresses the Graveyard as its Nebula Area, in half those runs, to BN5's Final Battle ([BN5's Navis](../game/bosses/bn5-navis.md)) | V2 and V3 (records 0x50, 0x51) fought by the band's rule as the six's; DS left out, as every DS |
| 22 | The Dark Soul | | Chaos Unison's failure | None |
| type 2, 23 | DarkMegaMan (`0x18F`), mission 4's Darkloid | | Dark layers' Darkloid of the deep acts, provisional (December 2026: [Transplanted Navis](navis.md), DarkMegaMan) | None: moved as one of BN6's player kind, AI 23, the DS version's chip AI with him |

## Souls

[Team Colonel's six](souls.md) and [Team ProtoMan's six](../game/team-protoman.md)
all unite. A guardian's defeat gives the Soul. The DS cartridge supplies
both teams. The November audit began by checking the twelve form rows
and their loadouts, elements and passives. Later battle and Custom
screen checks are recorded on the two linked pages.

## DarkChips

None left: all twelve kinds one chip each, BN5's own seven by its rule
([Status](status.md); [The chips' code](chips-code.md), Their rules in
place). The DS Navi chips of the six play behind BN5's dark gate, and a
[dark victory](../game/meta/darkchips.md#dark-victories) over the Navi is
where they come from. The Darkloids' DS chips are dark-gated too: ShadeMan's and BlizzardMan's play
since 9 November 2026 (Chips, below), CloudMan's and CosmoMan's with
their chips (512-517), and both Navis are moved now.

## Chips and Program Advances

The 9 November survey found 257 registered ids in the 424 source
slots. The [registry](chip-registry.md) now holds 315 DS rows, 187
with their own ids and 128 shared. The [Library](../game/meta/library.md)
has 271 numbered BN5 slots. The remaining registry rows are advances,
DarkChips and MeddySoul capsules. The table keeps the source ids from
the audit and records the routes as of 20 December.

| Group | Ids (BN5's) | Verified how | What it takes |
| --- | --- | --- | --- |
| The Darkloids' and Nebula's Navi chips: ShadeMan, BlizMan, CloudMan, CosmoMan, LarkMan, GridMan, Django, each V1, SP and DS | 260-280 | Their records: Mega, attack family 0x41 (the Navi chips'), subfamilies 0x01, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13; the SP's power computed (1014-1019, 1022), the DS dark-gated (+0x15 = 2) | **None left** (9 November 2026): ShadeMan's and BlizzardMan's at 505-510, the other fifteen at 512-526, each unit moved, 28 `chip_*` specs PASS ([The chips' code](chips-code.md)). Their Navis also fight in Gregar's engine. |
| Team ProtoMan's Navi chips, Roll, Otenko, GunDelEX | 215, 219, 221–241 | `xreg_rows` and `library_bn5_rows` | All eighteen Team ProtoMan grades are registered. Roll shares Gregar's id. RollSP and RollDS share BN4's, including the dark victory for RollDS. Otenko and GunDelEX enter the DS Mega rewards. |
| Program Advances: BigNoise, CsmoPris, WildBird, Football, PileDrvr | 343-349 | BN5's list of recipes (`0x08028020`): each is two of a standard chip and a Navi chip's SP or DS (Pulsar3 and ShadeMan's, Astroid3 and CosmoMan's, Katana1 and LarkMan's, MrkCan2 and GridMan's, GunDelS3 and Django's) | **Built** (9 November 2026): a unit each, at 365-367, 603 and 604, five `pa_*` specs PASS ([The chips' code](chips-code.md)). PileDrvr forms only with every chip in \* (BN6's GunDelS3 shares no code with Django): the owner's call whether that stands |
| Team ProtoMan Gigas and the remaining cuts | 290, 301–305, 310, 313–314 | [Version marks](../rom/chips.md) and `xreg_rows` | Bass, DeltaRay and MetrKnuk share Gregar ids. BugCurse uses the BN4 flame. OmegaRkt has run id 764. BugCharg, Phoenix and DethPhnx remain outside the registry. BN5 FinalGun is a battle record. The Real-Op order uses BN4's row. |
| LeaderR and ChaosL | 311, 312 | DS records and `library_bn5_rows` | LeaderR is Mega 61, id 765. ChaosL is Giga 8, id 766. Both enter ordinary DS rewards. |
| Pseudo-chips no folder holds: the Mode chips and their like, BatCan1-4, the capsules and other copies, the Liberation teammates' chips (C-Cannon, T-Swing, S-Melody, KCrusher, NumTrap, DieBomb, SplitUp, Team ProtoMan's seven) | 281-289, 315-318, 369-388, 401-422 | Library type 3 or codes A, B, C and * alike; read by name, what each runs not traced (Soul charged shots and Liberation pieces, assumed) | Only 401-422 are felt: Liberation, below |

- **Ids.** The nine-bit limit from the first survey has gone.
  [Ten-bit ids](chip-registry.md) cover the Pack, folder editor,
  names, Library and rewards. Ids 512–602 use work RAM, 603–634
  are reserved for advances and 635–1023 use emulated save RAM.
- **Capsules.** MeddySoul's YelCapsl and BlkCapsl take 734 and
  735 for the Custom screen alone. Gregar has the other three by
  name.
- **Formed or not.** InfVulc2-3 and Boxer1-3 never form under BN6's codes
  and recipes, by decision ([The chips' code](chips-code.md)); not a gap.

## NaviCust programs

Traced on 9 November 2026 ([The NaviCust](../rom/navicust.md), BN5's
NaviCust programs: the records, the names, the effects' table, each
program's routine and what reads the byte it sets; `bn5_navicust.h`'s
`BN5_NCP_*`), read in the ROM; SoulT+1's run since, by BN5's own compile
on the differential's guest core. Seven programs are BN5's alone
(BN6's alone: ChpShufl, NumbrOpn, Poem, SlipRunr, FldrPak1-2), and BN5's
shapes are 5 x 5 where BN6's are 7 x 7. What each does, and where it
stands:

| Program | What it does in BN5 (verified in its code) | In a run |
| --- | --- | --- |
| SoulT+1 (38, a plus part of four cells) | NaviStats +0x32 one more, 6 at most; a Soul's turns are 3 + it | **Built** (10 November 2026): BN6's program 48 where BN5's ROM is read, every table a program's number indexes grown by one in the core's copy (47 is the NaviCust's list's own RUN item; [The NaviCust](../rom/navicust.md), Program 48), its effect the engine's own routine on the byte BN6 keeps (`BN6_NAVI_TURN_EXTRA`), which the engine's Souls read (`src/emu/soulunite.c`); a Beast Out lasts its three turns all the same (the owner's call, Souls only; BN6 times it by another counter, `beast_soult`). On BN6's own NaviCust screen with BN5's name and lines; in a Soul's guardian's draft, and while the run holds a Soul in the drafts and the workshop's list after it ([The NaviCust](../game/navicust.md), 11). Proved by each game's own compile and battle: `soul_soult` and `beast_soult` PASS, five mutations caught |
| MegaVirs (33), GigaVirs (34) | Every enemy of a battle one version higher, or two (a virus two ids a tier to its family's last, a Navi one to its third), as BN5's own later levels do | **Cut, the owner's call** (11 November 2026, asked whether to build them after all: "cut them"): a harder battle for a better chip is the run's own tension already, chosen battle by battle at a Server challenge and run by run on the threat's rungs ([The meta layer](../game/meta/design.md)); a program that raises every battle while it sits on the board is a third lever on the same curve, and the pacing's and the economy's bands are measured without it |
| HubBatc (27, thirteen cells) | The routines of SprArmr, Custom1, MegFldr1, FstBarr, Shield, FlotShoe, AirShoes and UnderSht in turn, and a flag of its own | **Cut**: eight of the pool's programs, of three of its four builds, in thirteen cells: the board stops being a budget, and it would be the pick whenever it is offered. BN6 dropped the program and kept the name as a Giga chip, which a run hands out |
| SoulClen (29) | The dark meter's change at a battle's end 1 or 3 up in place of its plain rule | **Cut**: no run has BN5's dark meter (a DarkChip's price in a run is max HP, the owner's call) |
| Chivalry (22) | Picks the L button's talk, another archive of BN5's text, as Humor does | **Cut**: the L button's talk in a run is the run's own; inert, as Humor and Poem, which the pool leaves out |
| AutoRun (23) | On the net MegaMan runs with B unheld (a flag set each frame) | **Cut, the owner's call** (11 November 2026: "cut them"): it changes how he moves, and MegaMan walks as BN6 walks him ([What is original](../game/fidelity.md)) |

## Liberation Missions

Built after BN5 ([Liberation Missions](../game/liberation/overview.md)):
the board, every panel kind BN5 places, its items (hearts, Order Points,
keys, chips, zenny), traps, the BonusPanel's roulette, the guardians'
strikes and returns, Team Colonel's commands, BN6's Cross Navis with
Team ProtoMan's commands, the par's tiers, the music and each mission's
look. Left, from the stages' own "Left for later":

| Gap | Where it is recorded | Size |
| --- | --- | --- |
| CloudMan and CosmoMan as Darkloids | Stage 4 | **Built** (12 November 2026: CloudMan act 4's own, CosmoMan the later acts') |
| The par's chips as BN5's for CloudMan and CosmoMan | [The par's prize](../game/liberation/building/par-prize.md) | **Built**: every moved Darkloid's board pays his SP two under par and his V1 at par (CloudMan's since 12 November 2026); a BN6 Darkloid's a Server's chip and one a tier lower |
| Each teammate's own chip on his Custom screen (Colonel's C-Cannon and the rest, BN5's ids 401-422) and his own folder | [Stage 3](../game/liberation/building/stage-3-team.md) | **M**: pseudo-chips traced and moved; ids (above) |
| Colonel's Save and TwinLiberation not traced; SneakAttack on the Darkloid; BombLiberation onto BonusPanels | Stage 3; [The Cross Navis](../game/liberation/building/cross-navis-team.md) | **S** each to trace, **S-M** to build |
| DarkMegaMan, mission 4's Darkloid | Stage 4 | Done (December 2026) |
| Acts 5 and 6 tuned for their teams (the owner's decision 5); an AreaGrab freezing a Surrounded battle | Stage 3; The Cross Navis | **M**; a bug, **S** |

## Songs

A run plays BN5's 0x13 and 0x14 (its areas' themes), 0x15 and 0x16
(battle and boss), 0x18, 0x1C and 0x24 (a dark layer's and a guardian's
cues) and 0x22 (the board), and the Jukebox all of them ([BN5's music in
a run](music.md); [the PET](../game/pet.md)). Not in a run, by BN5's
own callers ([BN5's maps, songs, text and
objects](../rom/bn5-world.md), Where BN5 plays its songs):

- the towns' 0x03, 0x04, 0x05, 0x07, 0x08, 0x09, 0x0B and 0x0C, waiting
  on a town (below);
- weighed and left out: 0x02, 0x06, 0x0D, 0x0E, 0x17, 0x23;
- started by BN5 and never weighed: 0x19 and 0x1F (a battle's win, 0x19
  where the options' bit 2 is set), its five comps' 0x10, 0x11, 0x12,
  0x20 and 0x21,
  0x01, 0x0F, 0x1A, 0x1B, 0x1D, 0x1E. The win's song after a battle
  on BN5's areas is the felt one: **S**, a hook like the one-turn win's
  (`BN6_WIN_SONG`); the comps' come with BN5's comps.

## Bystanders and towns

Bystanders: none felt missing. Its HeelNavi and orange Navi stand on its
areas, its dealers are the art BN6's dealer already shares, its Mr.Progs
are BN6's; Nebula Area's HeelNavi dealer is left out on purpose
([BN5's maps, songs, text and objects](../rom/bn5-world.md)).

Towns: none. ACDC Town (0x00:0), Oran Isle (0x02:0), the harbour
(0x03:0), the castle town (0x04:0) and the base's room (0x05:0) are
drawn by the atlas and described in [Status](status.md) (Its towns), with
what each would take. **L**: ACDC Town's 256 colours in a range of their
own, its map copied whole with walls and heights, jack-in points and the
buildings' checks; the others as Seaside and Green Town came. Where a
BN5 town stands in a run is the owner's call (below).

## Mystery Data and shop stock

A run reads BN5's battlefield Mystery Data rows (`BN5_FIND_ROWS`) for its
own records; on its areas half the finds and the dealers' stock are BN5's
chips, drawn from the chip pool by tier (`loot.c`'s older share,
[One net](one-net.md)). BN5's own per-area Mystery Data contents and its
dealers' lists are not read (no name in `bn5.h`, no row in `docs/rom/`).
Not recommended: the run's finds follow the economy's plan and bands by
act ([The economy](../game/economy/overview.md)), which BN5's own tables
would fight. More of BN5's chips reach these pools only by the Chips
section above.

## Anything else a BN5 player would miss

- **Team ProtoMan** was the November survey's largest gap. The
  [six guardians and Souls](../game/team-protoman.md) and their
  Navi chips are now available from Double Team DS.
- **The DS Navis** (version 4 of each), BN5's post-game: left out by
  design. Their chip AI is moved (the Dark Soul's), so they would cost an
  M each if the design changed; not proposed.

## BN4 Red Sun's gaps

These are the November candidates. Red Sun and Blue Moon now
supply the same run through the BN4 reader. The [chip routes](bn4-chips.md)
and [encounter groups](../game/progression/encounter-groups.md)
supersede the early estimates.

| Gap | State | Size |
| --- | --- | --- |
| [BN4 chips](bn4-chips.md) | All 193 own rows have a route. The 139 ordinary entries, ten flame offers, 17 dark Navi rewards and 19 advances account for 185. BugChain is a NetBattle loan, three commands are Real-Op only and four controls stay in source tests. | Complete under the owner's rules |
| Its Navis | **18 of 18 moved** (GutsMan, ThunderMan, WindMan, FireMan, SearchMan, AquaMan, WoodMan, Roll, JunkMan, TopMan, SparkMan, BurnerMan, ColdMan, MetalMan, his MetalGears the first obstacles of BN4's obstacles' runner, LaserMan, KendoMan, Duo and VideoMan, the last on 8 December 2026: [MetalMan built](bn4-navis.md#metalman-built), [LaserMan built](bn4-navis.md#laserman-built), [KendoMan built](bn4-navis.md#kendoman-built), [Duo built](bn4-navis.md#duo-built), [VideoMan built](bn4-navis.md#videoman-built)), and Bass past BN4's seats on BN4's ShadeMan's ([Bass built](bn4-navis.md#bass-built), #1067); the attack-name banner they share built with ColdMan's IceCube, each further attack's name an id of `xreg4_names` ([ColdMan built](bn4-navis.md#coldman-built)) | done |
| Its [guardians](../game/bosses/bn4-navis.md) | The initial nine received Guardian Data in November. The chip registry now includes their own grades. | See the guardian rules for the current roster. |
| [Virus families](families.md) | VolGear, MagTect and Kilby were joined by Gaia, Boomer, Dharma, Weather, Spidy and Moloko. All 17 recipes load. Fifteen families enter encounters and two remain summons. | All six added families appeared in the first battles of the 48-cycle sample. |
| [The twelve Souls](bn4-souls.md) | All twelve forms have battle implementations, from ThunSoul to JunkSoul. | See each form's checks. |
| Its areas: a layout kit of its own (one-wide ways ending in studs, squares four by four, hubs on spurs, conveyors, exit arrows), Black Earth not drawn, its bystanders BN6's | [Status](status.md), BN4 Red Sun's areas | **M** |
| The Undernet's faint pale marks | Named in this audit's brief; no concept records them yet (a search of `docs/` for "faint" and "pale mark" found none) | **S** |
| Its music: the boss theme's swell and its mixing level | Call 10 | **S** |

## For a content-filler version

This ranking records the priorities of 9 November 2026. Check the
updated sections above before taking one as open. The estimates
weighed what a player would feel, on how many runs, for the cost. A
filler adds variety and choices at the same power: none of these is
meta power, and none touches BN6's battle (the core loop's "Not
proposed").

1. **The Darkloids' chips and BN5's par prize** (**M**, built 9 November
   2026: all seven Navis' chips, CosmoMan's board paying his own, and
   the five Program Advances made with them). ShadeMan's and
   BlizzardMan's V1, SP and DS registered in the ten free ids, their two
   Navi chip units moved and proved, the dark layer's par paying his SP
   two under par and his V1 at par as BN5's did. Depends on nothing
   open. With BN5, two forks in three hold a dark layer: today its win
   pays a stand-in chosen when the Darkloid was a BN6 Navi.
2. **CloudMan and CosmoMan** (**M**, built: CosmoMan 9 November,
   CloudMan 12 November 2026). The three decisions taken, both moved and
   proved; acts 4 and on get their own Darkloids instead of repeating the
   first two, and their boards pay their own chips.
3. **BN4's Navis guard BN4's areas** (**S-M**, built 12 November 2026:
   [BN4's Navis as guardians](../game/bosses/bn4-navis.md)). Eight Navis
   already proved met a player only in a tournament past the Nest; a
   BN4-dressed act ended at a BN6 guardian.
4. **LarkMan and GridMan as BN5 guardians** (**M** each). A second
   guardian for BN5's areas, which now hold one each (End Area two);
   lack 5's "the same guardian four runs running". Depends on their
   recipes and where BN5's records set their SP; WildBird and Football
   after the ids.
5. **BN5's layers with their area's kit** (**M**). Stairs, arrow lanes,
   teleports and the counter on the layers nine runs in ten walk.
   Depends on the generator's kit per area and a `LAYER_MAKE` bump; held
   to the walk's measure (lack 1).
6. **BN5's comps** (**M**, with BN5's comp theme 0x10). Variety where a
   run's comps repeat. Depends on the tile learning per look.
7. ~~**BN5's NaviCust program SoulT+1**~~ **Built** (10 November 2026;
   NaviCust programs above): BN6's program 48, in a Soul's guardian's
   draft and the workshop's list while the run holds a Soul. All seven
   traced, the other six cut.
8. **The teammates' own chips on a dark board** (**M**), with Colonel's
   Save traced (**S**). A teammate's battle as BN5's, his Soul and his
   chip. Depends on tracing the pseudo-chips and on ids.
9. **BN4's remaining families** (**L**, M each). Visitors a quarter as
   repetitive, and the way to BN4's areas fighting their own battles.
10. **ThunSoul** (**M**). The first BN4 Soul, proving the path for the
    eleven others.
11. **BN5's win song on its areas** (**S**). A small cue a BN5 player
    hears after every battle there.
12. **Team ProtoMan's Navis and Souls** (then **L** each). All six
    guardians, Souls and their Navi chips are now available.

## The owner's calls

Asked and answered on 9 November 2026:

- **Team ProtoMan from Team Colonel's ROM: as enemies and with their
  Souls.** Their six Navis come as foes, and beating one gives his Soul,
  beyond what Team Colonel's MegaMan takes. How BN5's ProtoMan stands
  beside the run's rival ([The rival](../game/rival.md)) is left to that
  work's design.
- **A BN5 town: a place visited.** Not a dressing of home, which stays
  BN6's town after every act ([Home](../world/home/overview.md)), but a
  stop on the way, as a side path is.
