---
type: Design
title: "Decisions and phase one"
description: "The meta layer's decisions (options only, a short net by default, helpers counting toward unlocks, a setup screen), phase one as built (unlocks, threat rungs 1-5, helpers, the Blade and Storm folders) and the designed Z-Canon, Busting and Lean folders."
tags: [game, meta]
generated: { by: claude-code/claude-opus-5-5, at: 2026-11-30T20:00:00Z }
sources:
  - id: owner
    resource: "The owner's decisions, given in the project's sessions and written down here"
    title: "The owner's decisions"
    author: human:saschb2b
---

# Decisions and phase one

## Decisions (28 September 2026)

1. **Stance: options only.** Unlocks add folders, Crosses, routes and
   threat rungs; MegaMan's strength resets every run.
2. **Run length: a short net by default.** Three acts and the Nest, about
   an hour; the endless cycle unlocks after a first clear.
3. **Helpers count toward unlocks.** They are an accessibility dial; the
   summary names them.
4. **Phase one starts with a setup screen** after NEW GAME, in the PET's
   style; the town hub comes later.

## Phase one, in order (built)

1. Returning players hear less: the arrival's words, the town's opening
   and the gift's offers shorten after the first runs (a playtester called
   a restart after a long run a chore).
2. The profile's unlocks and the run's setup (folder, threat, helpers,
   short or endless), saved with the run (`RUN_MAGIC` changes once).
3. The short net: three acts and the Nest, paced in [Progression](../progression/overview.md)'s
   bands; the endless cycle once the Nest has fallen.
4. Threat rungs 1 to 5 and three helpers, on the engine's pacing knobs.
5. Starting folders: Standard and two to unlock, written into the game's
   folder at the run's start (its RAM layout from bn6f, noted in
   [ROM data](../../rom/overview.md)).
6. The setup screen after NEW GAME, and the summary's line for what a run
   unlocked and what is closest.

Built as planned, with these particulars:

- The setup screen is skipped on a profile's very first run, and remembers
  the last run's choices. With a [saved run](../../engine/saves.md#personal-runs)
  the setup opens even before a first win or loss. Only an explicit
  abandonment gives up a saved run. It counts no run and has no summary,
  but what it opened opens the setup, marked NEW. A first
  run that deleted ElecMan, given up, had jacked in with no setup, so
  neither his Cross nor the Blade folder could be chosen.
- The two folders to unlock are Blade, once any guardian falls, and
  Storm, once an Aqua guardian (DiveMan, SpoutMan) does, in any run. They
  first opened with SlashMan and ElecMan, whom the net brings in act 3 or
  the Nest: a playtester's setup offered nothing to choose until a first
  win. The milestones now come in the first or second run and still
  teach the folder's style (Storm's Elec answers Aqua). BN6's five other preset folders ([ROM data](../../rom/overview.md)) wait for later
  phases: one is a Program Advance folder, one a Navi-chip folder.
- The design's other three, Z-Canon, Busting and Lean, came on 26
  October 2026 ([the core loop](../core-loop.md), Phase 2: folders are
  the meta axis players name most, and of 251 runs the statistics saw
  135 brought Standard, 76 Storm, 40 Blade). Below.
- The helpers are two more HPMemory from the gift, a heal on every layer,
  and gentle battles (the lower half of the band all run); since issue
  #18 a fourth, All *, every chip in * (below).
- `--setup NET,FOLDER,THREAT,HELPERS` sets a headless run's (HELPERS a bit
  each: 1 HP+, 2 Heals, 4 Gentle, 8 All *, 16 BeastOut); the weak
  autopilot wins a short net (layers 1-10).
- Since 5 November 2026 the setup is three pages under tabs, RUN, HELP
  and EXTRAS, the last holding what the run adds to BN6, each on or off
  ([the extras](extras.md)).

## The designed three (26 October 2026)

Each a different way to play, none a stronger one (the design's stance):
its chips are BN6's commonest, in codes BN6's records give them (read at
`0x021DA8` + id x 0x2C, [ROM data](../../rom/overview.md); `test_folders`
holds each folder to them, five of a chip at most), and each gives up
something Standard keeps.

| Folder | Its 30 | What it plays like | What it gives up | Opens |
| --- | --- | --- | --- | --- |
| Z-Canon (rebuilt 24 November 2026, below) | Cannon A A B B C, FireBrn1 F G G H H, FireHit1 D D E E F, Sword S, WideSwrd S, LongSwrd S, AreaGrab \* x2, Barrier \* x2, Recov10 \* x4, Atk+10 \* x4 | Three Program Advances of codes in a row (GigaCan1, WideBrn1, FlmHook1) and LifeSrd's three once each; a hand holds a recipe's part or two and waits for the rest | Reach and codes: FireBrn1 and FireHit1 hit close, nothing throws over cover, and nine codes split its hands where Standard's five join | A Program Advance used, any, in any run |
| Busting | TankCan1 R x4, HiCannon L x3, WideSwrd L x3, Sword L x3, MiniBomb L x3 R x2, Thunder R x3, Barrier R x2, AreaGrab * x2, PanlGrab *, Atk+10 * x4 | The heaviest chips act 1 allows, in two codes; Thunder holds a foe for TankCan1's wind-up | No Recovery chip: every heal is the net's (a Mr.Prog's, a find's). No LongSwrd, so LifeSword stays Blade's | An act cleared with no Recovery chip used in it (its guardian deleted; the Secret Area's master ends no act) |
| Lean | Cannon B x5, MiniBomb B x5, Vulcan1 B x5, Thunder B x5, AreaGrab B x4, Atk+10 * x3, Recov10 * x3 | Seven kinds, all in B or *: any five chips make a hand, every turn | Every chip weak and near the same; and the code lean (phase two) brings its finds in B too, so a strong find off B breaks the hands it is built on | Layer 10 reached in any run (the best depth, so a veteran's profile has it) |

On the setup all six stand on one shelf, the locked ones with a hint at
their milestone rather than the milestone itself, which a rumor in the net
or the BBS's late post tells ([The shelf of starting folders](shelf.md), 24
November 2026).

The game-design reasoning, the part the design left open:

- **The dialectic** is the meta layer's, what you bring against what you
  find: Z-Canon brings a combo and finds cover; Busting brings damage and
  finds its heals in the net, which sharpens the run's prepare or press on
  (a Mr.Prog's heal is worth a detour); Lean brings whole hands and finds
  chips that would break them, a loadout as budget where the budget is
  the code.
- **Costed power, not more of it.** Standard's Recov10s heal 40 HP a
  battle at most, so Busting's cost is in its chips too: TankCan1's
  wind-up, Sword and WideSwrd's reach, and no LongSwrd. Lean's chips are
  Standard's weakest kinds; its five-chip turns are the power, its lack
  of anything sharp the cost. Z-Canon's parts are 40 to 70 each, a
  Program Advance (300) the payoff of a hand held for it.
- **Milestones that teach the style** (the design's rule, never a count):
  a Program Advance is what Z-Canon is for, a dry act is Busting's whole
  run, and layer 10 is the middle of the net, where Lean's weak chips
  begin to need the finds it leans.
- **Measured:** the statistics' `folder` (the run's start event) names
  each; a folder nobody brings needs a reason to exist (the design's
  Measuring it).

Two milestones are seen in battle: BN6's chip use's last step
(`BN6_DARK_AFTER`, `src/director/darkbn6.c`, its one hook there) reports
MegaMan's Program Advances and Recovery chips (`meta_chip_watched`) to
`meta_chip_used`, which keeps them in the profile (`folder_feats`, and the
act of the last Recovery chip with its run's seed); a guardian deleted
asks `meta_guardian_deleted` whether its act had one. Checked in the game
with a folder of GigaCan1 and one of Recov10 (`--dev folder=320`,
`folder=154`): the profile's bit and act written as each ran. `--dev
folders` opens every folder for a capture of the setup
([the dev menu](../../devtools/dev-menu.md)).

## Issue 865's archetypes (24 November 2026)

The owner's calls of 24 November 2026 on issue #865 put two folders of
ours on the shelf first, Ember and Tide (Breaker after, Kindred only with
Soul runs, Grove cut). Each is held to the designed three's rules above:
BN6's commons in codes its records give, five of a chip at most, a cost
against Standard, and a milestone that teaches the style. Their ids are 9
and 10 (6-8 BN6's presets', 11 kept for Breaker), and a profile's
`folder_feats` bit 0x20 is Ember's; Tide needs none.

BN6's rules they lean on are read in its battle code
([Sources](../../research/sources.md), the archetypes' element rules):
a Fire hit on a body standing on grass adds its damage once more and burns
the grass plain; Aqua hits a Fire body for double (BN6's weakness table:
Fire takes double from Aqua, Aqua from Elec, Elec from Wood, Wood from
Fire); an Aqua hit on a body on ice freezes it and the ice turns plain,
and a Break hit on a frozen body does double; an Elec hit on a bubbled
body does double.

| Folder | Its 30 | What it plays like | What it gives up | Opens |
| --- | --- | --- | --- | --- |
| Ember | GrasSeed F x4 \*, FireBrn1 F x2 G H \*, FireHit1 D E F x2, BurnSqr1 H x2, Cannon \* x2, AirShot \*, MiniBomb \* x2, AreaGrab F x2, Barrier F x2, Recov10 \* x3, Atk+10 \* x2 | Grass laid under a foe, then fire on it for double; F's hands hold both halves. WideBrn1 (FireBrn1 F G H) and FlmHook1 (FireHit1 D E F) in reach. HeatCross's partner: its charge feeds Fire chips | A pick spent on the seed before the payoff, and the grass burns with the first Fire hit; FireBrn1, FireHit1 and BurnSqr1 reach a panel or two ahead, so only the Cannons, the AirShot and the bombs reach the back | A guardian deleted in HeatCross, or Beast Out in it, in any run |
| Tide | TrnArrw1 A x4, BblStar1 T x4, IceSeed A x2 \*, Cannon A x3, CrakShot T x2 A, AirShot \* x2, MiniBomb \* x2, AreaGrab \* x2, Barrier A x2, Recov10 A x3, Atk+10 \* x2 | Storm's counterpart: Aqua in two codes, double on a Fire body (BlastMan, HeatMan, the Fire viruses). A bubble holds a foe for the next shot, an Aqua hit on IceSeed's ice freezes it | One element: everything else takes plain hits, near Standard's; an Elec guardian hits its Navi's weak side as hard as ever | A Fire guardian deleted (HeatMan or BlastMan), in any run |

The game-design reasoning:

- **One dialectic, the meta layer's,** what you bring against what you
  find. Ember brings a two-step turn and finds foes that will not stand
  on its grass; Tide brings one element and finds whatever element the
  net sends. A first act with each plays unlike the six: Ember's opening
  turn is a seed before any damage, Tide's best turns hang on a Fire foe
  or a held one.
- **Costed power, not more of it.** Modelled as Standard is
  ([Starting folders measured](folders-measured.md), Ember and Tide), Tide's
  hands are Standard's and Ember's lie between Standard's and Blade's,
  until a seed lands under the foe: the grass's double is its payoff and
  its whole cost is to set it first.
- **Milestones that teach the style.** Tide's mirrors Storm's: the element
  that its chips answer, met as a guardian (BlastMan, a common act-1
  guardian, makes it a first or second run's). Ember's is the Cross whose
  charge its Fire chips feed: HeatMan falls in act 2, his Cross comes
  with the next run, and a guardian deleted in it opens the folder that
  makes HeatCross a plan. Of the proposal's two, WideBrn1 formed was
  passed over: three FireBrn1 in F, G and H in one hand before Ember
  exists is rarer than GigaCan1 was in the old Z-Canon built for it (1
  battle in 100). Z-Canon's rebuild (below) holds the same two Fire
  recipes; Ember's own is the grass, which no other folder lays.
- **Old profiles:** Tide reads the guardians' records, so a profile that
  deleted HeatMan or BlastMan has it at its next start. Ember reads the
  form each guardian's last battle was won in (`rivals.sav` keeps it), so
  a profile whose HeatCross win is still that guardian's last has it too;
  from this build the profile keeps the bit once any guardian falls.
- **The code lean** ([Phase two](phase-two.md)) brings finds in a folder's
  codes. Ember's F brings Fire again (FireBrn1, FireHit1, FireSwrd) and
  Vulcan2, WaveArm1, LilBolr1, Recov120; its H brings Sword and WideSwrd.
  Tide's A brings Cannon, TankCan1, Rflectr1 and Elec (DolThdr1,
  ElcPuls2), which a bubble doubles; its T brings MachGun1 and BN6's
  second Fire tier (FireBrn2, FireHit2, BurnSqr2), off its element.

## Each game's start (24 November 2026)

The owner's call on issue 865: BN5's and BN4's NEW GAME folders
([Starting folders measured](folders-measured.md), 3) are not shelf
entries. With FORM on SOUL BN5 or SOUL BN4 the Standard folder is that
game's start, read from its ROM; the other folders are the same in every
form. Built in [MegaMan's forms](forms.md), Each game's start.

## Z-Canon rebuilt (24 November 2026)

The first Z-Canon (Cannon A A B B C and shots in their codes) almost
never showed what it was for: GigaCan1 formed in 1 battle in 100, and its
hand was the weakest of the six ([Starting folders measured](folders-measured.md)).
The owner's call on issue #865 rebuilt it from BN6's own Program Advance
preset (its fifth, given by a Soul Injection's script) one tier down.

- **What BN6's preset holds:** M-Cannon R S T, FireBrn2 S T U, FireHit2
  R S T (GigaCan3, WideBrn2, FlmHook2), Sword, WideSwrd and LongSwrd S
  three times each (LifeSrd), GrasSeed \* x3, AreaGrab S x2, BusterUp \*
  x4, Roll R, Roll2 R, Roll3 R: twice Standard's hand.
- **Taken a tier down:** Cannon A B C (GigaCan1), FireBrn1 F G H
  (WideBrn1), FireHit1 D E F (FlmHook1), each recipe checked in BN6's
  table (`0x02BA60`: kind 0, one chip three times in codes in a row) and
  each code in the chips' records (`0x021DA8`). Two of every code but the
  last of each line, so five of a kind stay the most, and a hand holding
  two parts finds the third more often.
- **Left out of the preset:** the GrasSeeds (grass then fire is the
  Ember sketch's, an archetype of ours, so the two stay apart), Roll's
  three (a Navi chip a folder may hold once; Roll alone is no recipe),
  BusterUp, and LifeSrd's nine swords cut to three: with nine in S, LifeSrd
  formed in 5% of battles and the folder played as Blade with fire. In
  their place the support Standard keeps, in \* so any recipe's part makes
  a hand with them: Recov10 x4, Atk+10 x4, Barrier x2, AreaGrab x2.
- **Measured** (`tools/folder_hands.py`, 4000 draws): turn 1 113 (Standard
  128), three turns 324 (303), a Program Advance in 9 battles in 100 (the
  first Z-Canon 1): GigaCan1 3.6, FlmHook1 2.5, WideBrn1 2.4, LifeSrd
  0.3. Under the greedy pick that holds nothing back; a player who keeps
  his parts forms more.
- **Through the lens.** The dialectic stays the meta layer's, what you
  bring against what you find: Z-Canon brings a combo and finds reach.
  Its cost is now honest in the hand rather than in rarity: nine codes,
  so a turn spent waiting for a recipe's last part is a turn of small
  hits, and its close chips leave a foe behind cover to the Cannons. A
  promise of a combo, not a habit: one battle in eleven, which the shelf's
  words say ("Three Program Advances", never "every draw").

## The presets' folders: Steady and Navi (24 November 2026)

Two more of BN6's preset folders, taken to a start's level on the
owner's calls of issue #865 (Extra with its Recov50 down to Recov30; Navi
rebuilt with V1 Navi chips in a support shell; nothing as it is behind a
deep milestone). Each is checked by `test_folders` against BN6's rules
(30 chips, five of a kind, a Navi chip once and five Megas at most, codes
the records give) and played by the autopilot ([Starting folders
measured](folders-measured.md), 5).

| Folder | Its 30 | What it plays like | What it gives up | Opens |
| --- | --- | --- | --- | --- |
| Steady (id 6) | Cannon A B C \*, HiCannon L x3, Vulcan2 D x3, EnergBom K x4, Sword S x3, WideSwrd S x2, LongSwrd S, DublShot \* x2, Recov30 L x4, AreaGrab S, BusterUp \*, Atk+10 \* x2 | Standard's shape a step up (HiCannon, Vulcan2, EnergBom, LifeSrd's three in S) with four heals of its own | Codes: seven, few in \*, so its hands are as thin as Standard's; its Recov30s share HiCannon's L, so a heal is a cannon not fired | Act 3 reached (layer 7), in any run |
| Navi (id 7) | BlastMan B, DiveMan D, CircusMan C, BblStar1 B x3, MiniBomb B x3, Cannon B x2 C x2, Vulcan1 D x3, Recov10 D x2 \* x2, WhiCapsl \* x2, AreaGrab \* x2, ComingRd \*, Navi+20 \* x3, Atk+10 \* x2 | Each Navi chip the centre of a hand in its code, the small chips beside it, BblStar1 and WhiCapsl to hold a foe in place for it, Navi+20 for it alone | Little else hits hard: with a Navi chip out of the draw its hands are Cannons and bombs | A Navi chip used, any, in any run |

- **Steady, from BN6's ExtraFolder** (a qualifier's prize in BN6's
  story). Its four Recov50 C, 200 HP of heals against Standard's 40, made
  Recov30; Recov30's records give E L Q \*, not C, so they went to L,
  HiCannon's code. The rest is BN6's. The name is ours: BN6 calls the
  folder ExtraFolder, which beside the setup's EXTRAS page would read as
  something else.
- **Navi, from BN6's Navi preset** (transmitted in a script that names
  Mr.Famous): BlastMan EX, DiveMan EX and CircusMan EX made V1 (120, 130
  and 20 with its stun); WideBlde, LongBlde, VarSwrd, DolThdr2, GolmHit2,
  WideSht and BblStar2, each rarity 1 to 3 and 100 to 190, left out for
  small chips in the Navis' codes (B, D, C) and BblStar1; IceSeed, the
  Sword and the WhiCapsl beyond two out for Navi+20.
- **Measured** (`tools/folder_hands.py`, 4000 draws, one hit each; a
  Navi chip's whole attack and the shell's holds not modelled): Steady
  148 on turn 1 and 359 in three (Standard 128 and 303), 120 HP of heals
  in its 30; Navi 124 and 302 with 3.1 chips a turn.
- **Through the lens.** The meta layer's dialectic, what you bring
  against what you find: Steady brings its heals and finds its damage in
  the net's chips, which its few codes take in badly; Navi brings three
  strong chips and must find the rest. **Smells checked:** Steady is the
  one folder above Standard on every count but codes, which is why it
  opens late (act 3, the net's last third, where its heals meet the act's
  bands), never in a first run; it sits under Blade and Busting's damage
  and is watched in the statistics as a dominant-strategy candidate. Navi
  stays under Standard's damage, its Navi chips the reason to bring it.
  None of the seven plays like another: Steady's cushion is the only one
  of heals, Navi's the only one built on Megas.
- **Milestones that teach the style.** Act 3 is where a run lasts or
  does not: Steady's heals are what lasting takes. A Navi chip used is
  the folder's whole idea met once, in any folder: a guardian's chip or
  a find. Both are seen without a battle read: the best depth, as
  Lean's, and the chip-use hook Z-Canon's Program Advance already rides
  (`meta_chip_used`; a Navi chip by number, Roll to Django3 221-280, or
  by its record's family 27 where another game's or a Giga).
- **Their words:** the shelf's hint, plain line and NEW, a bystander's
  rumor and the floor's BBS post each (`meta_text.c`, `rumor_lines.c`,
  `pet_text.c`), read against [the voice rules](../../voice/rules.md);
  a rumor tells each, as for the six.

## Support, BN6's fourth preset: not taken (24 November 2026)

BN6's Support preset (GunDelS1 C x4, GunDelS2 R x3, WaveArm1 F x3,
AirRaid1 R x3, Boomer J x3, TimeBom1 F x3, Fanfare \* x3, Recov80 \* x4,
Invisibl \* x3, Barr100 O) was the one that plays unlike all six, and the
hand model cannot see its delayed chips, so it was played by hand first
with Recov80 made Recov30 (`tools/cw.py play`, act 1's first layer,
seed 1): a lone Mettaur deleted by WaveArm1 at once; the next lone
Mettaur took 1500 frames and 50 HP, GunDelS1's and GunDelS2's sun cursor
missing it and AirRaid1 doing 10; a pair of Piranhas left untouched by
two GunDelS1 while MegaMan fell from 90 to 30 HP. Its damage is aimed or
delayed (the sun's roaming cursor, TimeBom's countdown, Boomer's path
round the field) where act 1's battles do not wait, and its milestone (a
foe deleted by a TimeBom) needs a battle read the engine does not have.
**Not on the shelf:** at a start's level it is a wall for the player it
would be new to, and above it the owner's call keeps nothing behind a
deep milestone. Its id (8) stays free; the idea is kept for a later look
once the Battle Lab can teach its chips.

## Breaker, issue 865's last archetype (30 November 2026)

The panel game, in A and B: AreaGrab B x4 and \*, CrakShot A x4, Geddon
A x2, SandWrm1 A x3, HolyPanl A and B, Cannon A x2 and B x2, MiniBomb B
x2, Vulcan1 B x2, Recov10 A x4, Barrier A, Atk+10 \* (id 11, two chips
in \*). AreaGrab takes the enemies' front column, CrakShot throws the
panel before MegaMan at them and leaves a hole on his side, Geddon turns
every empty panel of the field into a hole for ten to fifteen seconds
and cracks the ones under a body (each played in BN6's battle code:
[Sources](../../research/sources.md), Breaker's panel rules).

- **Cost:** little damage (SandWrm1's 130 and the Cannons are its
  punch), and its holes are MegaMan's too: a CrakShot's on his own row,
  Geddon's everywhere. Measured in
  [Starting folders measured](folders-measured.md), 7.
- **Milestone:** a battle won with three of the enemies' panels standing
  or fewer (theirs, not holes), read at the battle's last frame
  (`folder_foe_ground`, `meta_battle_won`, `folder_feats` 0x40). Two
  AreaGrabs or a Geddon found in the net can do it in any folder; it
  teaches the style, shrinking their ground before the kill.
- **Changed from the sketch:** the owner's note on the sketch was too
  many chips in \* (18 of 30); its two codes come from the records
  (AreaGrab and HolyPanl in B, CrakShot, Geddon and SandWrm1 in A).
  PanlGrab (\* only), RockCube (\* only), GolmHit1 (I K Y) and PnlRetrn
  (\*, and it mends no hole) left; GrabBnsh, played, only answers the
  enemies' grabs.

**Kindred, not built.** The owner's call kept it for Soul runs only. A
SOUL BN5 or SOUL BN4 run already starts with that game's own NEW GAME
folder (Each game's start, above), and a
shelf entry shown in one form alone is a second rule for the one row the
shelf turns through (the issue's "complexity over depth"). It stays a
sketch in [Starting folders measured](folders-measured.md), 4, should
the Soul forms want a second start. Grove is cut, Support's id 8 waits
for the Battle Lab (above).

## The players' numbers, per folder (30 November 2026)

Read on the owner's Umami ([Starting folders
measured](folders-measured.md), The players): 458 finished runs of
released builds, 7 October to 30 November 2026. They settle the calls
that waited on them:

- **Standard stays BN6's own.** Its runs die in act 1 far more often
  (37% in sessions that brought nothing else), but those are new
  players: 192 of its 222 runs were at threat 0. In the 43 sessions that
  brought Standard and another folder, act 1 ended 19% of Standard's
  runs and 16% of the others', its guardian 14% and 11%. The owner's
  condition for a rebuild, new players dying at act 1's guardian far
  more with it, is not met.
- **Busting is not trimmed.** It wins 65% of its short-net runs (20 of
  31) where Storm wins 54% and Blade 37%; at threat 1 and above, where
  experienced players bring both, Busting wins 72% (13 of 18) and Storm
  76% (22 of 29). Its edge at threat 0 (7 of 13 against Storm's 11 of
  32) rests on 13 runs. Players bring it half as often as Storm. On the
  watch list still.
- **The 0.24.0 folders have too few runs to judge** (Steady 7, Z-Canon
  rebuilt 7, Tide 6, Navi 5, Ember 3). Tide's watch item stays open; the
  next course check reads them again.
