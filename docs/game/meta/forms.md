---
type: Design
title: "MegaMan's forms"
description: "MegaMan's form for a run (issue #774): CROSS, SOUL BN5 or SOUL BN4, one system a run, chosen on the setup's FORM row; every guardian pays in the run's form by his kind, else a power the run lacks; the Soul forms opened by their games' Navis; one power brought; SoulT+1 in place of BeastOut; a Soul form's Standard folder its game's own start; the week's form."
tags: [game, meta]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T01:50:00Z }
---

# MegaMan's forms (22 November 2026, issue #774)

A run plays one of MegaMan's forms: **CROSS** (BN6's ten Crosses and
BeastOut), **SOUL BN5** (BN5's twelve Souls and Chaos Unison) or **SOUL
BN4** (BN4's twelve Souls). The owner's calls of 22 November 2026 are in
the issue; this page is what was built from them and how the open points
were settled with the game-design skill. Built behind a developer's flag
while the Souls were moved, the forms are every new run's since 30
November 2026, once all twenty-four stood in BN6's engine (`--dev form=N`
still picks one for a test); a run saved before them finishes as the mix
below.

## The design

- **The dialectic** is the meta layer's ([The meta layer's design](design.md)),
  what you bring against what you find: the form is the largest thing a
  run brings, and it decides what its guardians can give.
- **The loop layers:** the run (which powers it finds, what the Custom
  screen offers) and the meta (the Soul forms opened across runs, a best
  rung kept per form).
- **The patterns:** meta as variety, not power (one chassis, a kit each);
  a subsystem per character (a Cross's weakness, a Soul's chip given up);
  an opportunity-cost loadout (one system a run, no kitchen sink).

## What a guardian pays

Every guardian pays in the run's form (`src/director/forms.c`,
`forms_pay`):

1. **His own** where his game's form is the run's: a BN6 Navi's Cross in
   CROSS, a BN5 Navi's Soul in SOUL BN5, a BN4 Navi's in SOUL BN4.
2. **Else his kind's**, by #774's table: a BN6 Navi's kind is his Cross's
   element (ProtoMan's and Colonel's, who have no Cross, their Souls' in
   the older games), a BN5 or BN4 Navi's his Soul's. The first of the
   kind's powers the run does not hold: HeatCross before ChargeCross,
   GroundCross before DustCross.
3. **Else one the run lacks**, where his kind has none in the form, or the
   run holds it: one of the form's powers it does not hold, picked by the
   layer's seed and the Navi, so a CONTINUE pays the same.

A form's powers are only those that stand in BN6's engine this session:
Gregar's five Crosses always, Falzar's where CROSSSELECT lists them, a
BN5 Soul where BN5's Souls unite, a BN4 Soul once it is moved
(`forms_ready`). A Soul not yet moved is simply absent; a run holding
every power of its form gets his Navi chip alone.

What the data says is made with the layer, from the powers held as the
layer was made (`run.cross_layer`, `souls_layer_bn5`, `souls_layer_bn4`),
as the Souls' words were. A Cross keeps BN6's "MegaMan got:" box. Where
the power comes in another shape, MegaMan says so ("Whoa... ToadMan's
data is changing!", "It's taking a Cross's shape!"): the fiction is that
he takes a Navi's data in the shape of a form he knows. A BN5 or BN4 Navi
beaten in a CROSS run still gives his Cross by kind, and MegaMan feels
the Soul in his data ("Lan... There's a Soul in his data."), as he does
of a BN4 Navi in SOUL BN5 or a BN5 Navi in SOUL BN4 (`forms_soul_felt`). The lines
are `src/director/forms_words.c`'s.

The super bosses pay as before: Bass his GigaChip, the Cybeast BeastOut
in CROSS. The mix keeps today's rule
([Souls](souls.md), [BeastOut from the Cybeast](beastout-cybeast.md)).

## What a run brings

- **A new profile plays CROSS**, pure BN6; the Soul forms open in later
  runs. The setup's FORM row offers each opened form whose game's ROM is
  read (`meta_form_open`, `forms_offered`): SOUL BN5 once a BN5 Navi fell
  as a guardian in any run (or a Soul was won before forms,
  `profile.soul_taught`), SOUL BN4 once a BN4 Navi did
  (`profile.forms_open`), with BN5's ROM beside BN4's, since the Souls'
  engine BN4's Souls unite in is built from BN5's. A BN4 Soul counts as
  standing once its power attack is placed (`soulpower_bn4`), what UNITE
  asks. Its note names the best
  threat rung won with that form (`profile.form_best`): a record, never a
  key, and no title mark.
- **One opened power brought** (the Cross start widened): in CROSS a
  Cross whose Navi fell, as before; in a Soul form one Soul the profile
  has won in an earlier run (`profile.souls_won`). In any form an earned
  [DS Cross](#double-team-ds-crosses) can take that place. Settled here: the
  brought power is a head start, not the run's only one. Guardians still
  pay, the brought one counting as held, so a guardian of its kind pays
  the next. Today's Cross start kept the Cross alone, a run holding no
  other; under "every guardian pays" that would leave a guardian of a
  brought run with no prize, which #774 names as the thing to avoid. The
  run's ceiling stays the form's set: a start moves when a power comes,
  not how many.
- **BeastOut only in CROSS.** In a Soul form the Cybeast's fall gives
  BN5's SoulT+1 for the rest of the run, a unison lasting four turns
  (`run.soul_turns`), and the fifth helper brings it from the first
  battle. Settled here: it does not stack with the SoulT+1 program on the
  NaviCust board, one turn more at most (MegaMan's NaviStats' extra turns
  raised to 1 as each battle starts, never added to), and BN4's Souls take
  the same turn. In a Soul form the setup names the helper SoulT+1, and
  Dad's call at the run's start says the beast's power is in MegaMan's
  Souls, not that he unlocked the CybeastButton.
- **Every Soul asks for its chips.** The finds and a Net Dealer's fourth
  chip lean to the kinds of every Soul the run holds, Team ProtoMan's and
  BN4's as Team Colonel's did ([A held Soul's kind](../economy/held-soul-kind.md));
  a CROSS run holds none and leans nothing.

## Double Team DS Crosses

Tosm asked for the three Crosses kept separately from the twelve Souls.
The owner's call on 21 December 2026 gives CROSS, SOUL BN5 and SOUL BN4
one shared **Power** row. It takes one earned Cross or Soul from the
selected form, or one of the three special powers below. Switching Form
keeps a special power. The choice leaves the guardian rewards, starting
folder and BeastOut or SoulT+1 helper of that mode intact. An earned
special power is available even before SOUL BN5 opens.

Each uses UNITE once per battle for three turns, with the usual SoulT+1
extension. In CROSS a matching pick changes the BeastOut emblem to UNITE.
The PET's [Forms screen](forms-screen.md) groups the special powers with
the Souls under UNITE. It and setup name the sacrifice.

| Start | Earn it | Give up | Charged attack |
| --- | --- | --- | --- |
| BassCross Gold | Beat [Bass SP at the golden gate](../bosses/super-bosses.md#bass-at-the-golden-gate) | Non-elemental attack | Shooting Buster |
| BassCross Silver | Same victory | Non-elemental attack | Hell's Rolling |
| SolCross | Register Django, DjangoSP and DjangoDS in the Library | GunDelS1, GunDelS2, GunDelS3, GunDelEX or any of the three Django chips | GunDelSol |

DjangoDS comes from BN5's flame of darkness once the run holds a DarkChip
([Dark victories](darkchips.md#dark-victories)). The other two are in the
finds of BN5's areas.

Both Bass forms read the real Bass's record, including earlier victories.
The starting choice already travels in `run.soul_start`. Values 13 to 15
in table order leave all guardian bits intact. In battle the Crosses use
ids 29 to 31, above BN4's Souls and the Chaos Unison bits. A matching
chip offers the chosen Cross first. See the [DS data](../../rom/bn5-ds.md#double-team-ds-crosses)
and the setup, CONTINUE and battle scenarios in `tests/scenarios/forms.py`.

## Each game's start (24 November 2026, issue 865)

The owner's call: BN5's and BN4's NEW GAME folders are no shelf entries;
each is the start a SOUL BN5 or SOUL BN4 run brings where the setup's
FOLDER row says Standard. The other folders (Blade, Storm and the rest)
stay as they are in any form, and CROSS keeps BN6's own Standard.

- **Fidelity, not power.** The dialectic is this page's, what you bring
  against what you find: the folder follows the form, so a Soul run opens
  as its game did. Measured by `tools/folder_hands.py`
  ([Starting folders measured](folders-measured.md), 3), the starts hand
  less than Standard: BN5's 112 damage on turn one and 267 over three
  turns against Standard's 128 and 304 (0.88), BN4's as a run plays it
  (the swap below) 115 and 283 (0.90 and 0.93).
- **Read from the ROMs as the run starts**, where each game's GiveFolder
  finds folder 0 (`BN5_FOLDER_TABLE`'s first, `BN4_FOLDERS`' first;
  `src/core/xchips_folder.c`), each chip the run's chip of it (BN5's by
  the registry, BN4's by `xchips_bn4_paid`: CrakOut is the registry's 298
  in both). No list of theirs is kept in our tables; `test_folders` holds
  the two as numbers. Where the folder cannot be read the run keeps BN6's
  Standard; a Soul form is offered only where its ROMs are read.
- **BN4's two codes BN6 lacks** are swapped to the nearest code BN6's
  record gives, never silently: AirShot A x3 to AirShot \* (its record
  holds \* alone), Vulcan1 V x3 to Vulcan1 S (B D S \*). Moving a BN4
  AirShot and Vulcan1 of their own would be two registry rows, each one
  more chip the loot rolls; the swap moves no band and claims no id. The
  setup's line for Standard says so: "BN4's own starting folder. AirShot
  in \*, Vulcan1 in S".
- **The setup** keeps the word Standard on the FOLDER row (BN6's folder
  screens name a folder, not its game); its line names the game's start,
  and the FORM row's note in a Soul form with Standard chosen reads
  "BN5's Souls and folder" ("BN4's"). The state's `folderline` says it.
- **The pack and the Library** take the start as any starting folder's
  ([The meta layer's design](design.md), 1): its chips counted in the pack
  in place of BN6's Standard, marked as given, in the Library
  (`set_start_folder`, `meta_start_chips`).
- **Old runs and profiles:** the folder is written into the game once, as
  the run begins; a run saved before keeps the folder its state holds, and
  `Run` and the profile are unchanged (the run already holds its folder
  and its form). `tests/scenarios/folders_soul_starts.py` plays each form's
  setup, first Custom screen and CONTINUE.

## The week's net

The week's net names a form each week from its seed, the same for every
diver (`run_week_form`): no change on the wire. Settled here: it plays its
form whether or not the profile has opened it, and opens and counts
nothing ([The week's net and the meta layer](weekly-net.md)); every diver
has every game's ROM, which the Deep Net's dive asks.

## The Souls, all standing

A form's list holds each Soul once it stands in BN6's engine
(`soulunite_has_bn5` for BN5's, `soulpower_bn4` for BN4's), so the Souls
joined as they landed with no change here: Team ProtoMan's six
([Team ProtoMan](../team-protoman.md)) and BN4's twelve
([BN4's Souls on BN6's proxy form](../../multirom/bn4-souls.md)), handed to
UNITE beside Team Colonel's (`soulunite_bn4_bits`, `encounter.c`).
`tests/scenarios/forms.py` plays a guardian of another game beaten in
each form and his power used in the next battle. Where a Soul does not
stand in a session (its game's ROM not read), it is simply absent from
the form's list, and SOUL BN5 or SOUL BN4 is not offered at all.

## Where the run's forms are seen

The PET's forms screen lists the run's Crosses, five marked for
CROSSSELECT (`run.cross_active`), and its Souls with their kind and chip
([The forms screen](forms-screen.md)).

## How it is kept

`run.form` (`RUN_FORM_*`), `run.soul_start`, `run.cross_active`,
`run.cross_held`, `run.cross_layer` and `run.soul_turns` in the `Run`
("CWEE", [Portable saves](../../engine/saves.md)); BN5's and BN4's Souls
held in `run.souls`. A run saved before forms finishes as the mix, every
system at once, and the next run picks a form. The statistics' run event
carries the form ([The anonymous statistics](../../devtools/statistics.md)).
