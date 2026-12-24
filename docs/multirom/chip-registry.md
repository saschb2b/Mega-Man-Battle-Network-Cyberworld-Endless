---
type: Engine Mechanism
title: "The chip registry"
description: "How BN5 and BN4 chips share BN6’s expanded chip tables, with stable IDs and an extended pack in EWRAM."
tags: [multirom, bn5]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-22T16:45:00Z }
---

# The chip registry

The Pack, folders, Custom screen and battles use one set of stable ids.
The [required inputs](overview.md) supply Gregar, both BN5 teams from
[Double Team DS](../rom/bn5-ds.md) and either supported BN4 edition.
A source row can point to an existing id. A chip's route determines
where the director may offer it. The [Library](../game/meta/library.md)
counts permanent acquisitions with a number on that game's page.

## Which chips have ids

As of 20 December 2026, `src/core/xchips_registry.c` has 315 DS rows.
187 own their id and 128 share one. The shared rows are 125
`XREG_SAME` and three `XREG_ALIAS` (Attck+10, Attck+30 and PitHoky).
Of the 187, 158 have numbered folder entries, seven are DarkChips,
20 are Program Advances and two are MeddySoul capsules. The shared
rows include 113 numbered Library entries. The rules in `xreg_check`
allow a shared row to point to a BN4 chip as well as a Gregar chip.

| DS source id | Run id | How it enters the run |
| --- | --- | --- |
| 215 Otenko, 219 GunDelEX | 767, 942 | Mega rewards in the DS catalogue |
| 221–223 Roll, RollSP, RollDS | 221, 533, 534 | Gregar's Roll, then BN4's SP and DS. RollDS is earned through a dark victory. |
| 224–241 Team ProtoMan Navi chips | 748–763 and Gregar 224, 226 | All eighteen grades have slots. ProtoMan and ProtoMan SP share Gregar's records. |
| 301 Bass, 302 DeltaRay, 304 MetrKnuk | 301, 303, 307 | Gregar's Gigas by name |
| 303 BugCurse | 730 | The same chip offered by a BN4 flame, with its warning and price |
| 305 OmegaRkt, 311 LeaderR, 312 ChaosL | 764, 765, 766 | Two Gigas and one Mega in the DS catalogue. LeaderR is the Mega. |

`src/core/xchips_registry_bn4.c`, written by `tools/xreg_bn4.py`,
holds 193 BN4 rows with their own ids. Shared chips use their existing
id through `xchips_bn4_paid`. The table has no pending rows. Its
[reward rules](bn4-chips.md) account for every one.

| Route | Rows | Where to check |
| --- | ---: | --- |
| Ordinary BN4 catalogue | 139 | `chip_pool.c`, `xchips.c` and the live content census |
| Flame | 10 | `src/director/darkchips.c` includes Hole, DrkLine, ElemDark, BugCurse and BlakBarr beside the five DarkChips. |
| Navi defeated with dark power | 17 | BN4's own DS grades. The price is 20 max HP once in a battle that uses dark power. |
| NetBattle loan | 1 | BugChain, id 587, in the Net Square's Pack |
| Real-Op editor | 3 | CannMode, SwrdMode and FinalGun in the [Battle Lab](../game/battle-lab.md) |
| Source checks only | 4 | Marking, ThunPlus, AquaPowr and WoodPowr |
| Program Advances | 19 | Results formed from recipes |

The ordinary pool excludes the dark routes, including RollDS and
BugCurse when the lookup starts in BN5, and the 20 of BN5's own that wait
for a dark power: BlakWing and its Navis' DS chips ([Dark
victories](../game/meta/darkchips.md#dark-victories)). `xchips_kept_out`
enforces the same restriction on translated drops. The [one-net design](one-net.md)
describes which catalogue an area draws from.

## Stable numbers and records

- **Gregar's free records.** The first BN5 chips took ids that Gregar
  leaves blank, then ids above its 411 records. Id 511 is reserved
  (`XREG_HELD`) for the Library flag used by a chip past nine bits.
  203-207 and 211-213 are the eight BN6's code already plays under other
  names (AirHoc over AirHocky's family; WideSht1-3 over WideSht's;
  Spreader over Spreadr1's; Geddon1-3 over Geddon's, which cracks, breaks
  or poisons by its first parameter as BN5's three do), 208-210 DrilArm1-3
  (C1 played them over BN6's DrilArm family; BN5's own drill since, moved:
  The chips' code), 214-220 the seven DarkChips, 291-294 the Megas (Z
  Saver among them: BN6's Z Saver is a pseudo-chip of its battles, which
  no folder holds, so BN5's has an id of its own, its code BN5's, moved),
  295-300 the first chips to be moved (Guard1-3, CrakOut, DublCrak,
  TripCrak: the three crack chips moved, [The chips' code](chips-code.md)), 314
  HolyDrem beside BN6's Gigas, 350-364 the fifteen
  Program Advances beside BN6's, 411-504 the rest, the Navi chips last
  (489-504; Colonel and Colonel SP are BN6's), then the Darkloids' first
  batch at 505-510: ShadeMan's and BlizzardMan's V1, SP and DS (BN5's
  260-265), their Navis moved already, their code moved as NumbrMan's
  ([The chips' code](chips-code.md)), and past nine bits the Darkloids'
  and Nebula's other fifteen at 512-526: CloudMan's, CosmoMan's, LarkMan's,
  GridMan's and Django's V1, SP and DS (BN5's 266-280), each with a pack
  entry (ids 512-602 have one). BN5's last five Program Advances take
  365-367 (BigNoise, CsmoPris, WildBird) and, past the ids a pack counts,
  603 and 604 (Football, PileDrvr); 511 is held.
  MeddySoul's two capsules BN6 has no chip of the name of, BN5's
  pseudo-chips YelCapsl and BlkCapsl (380, 381), take 734 and 735, past
  BN4's last (`XREG_CAPSULE`: never a run's find, a reward, a folder or the
  Library, so their pack entries, in the cart's save RAM as every id's
  from 635, stay empty; the Custom screen's capsules alone show them,
  [Transplanted Souls](souls.md), MeddySoul's capsules); the other three are
  BN6's own by name (382-384), WhiCapsl's icon and picture BN5's in the
  image, where Gregar's record shows IceCube's (`chips.c`'s
  `art_borrowed`).
  [Double Team DS](../rom/bn5-ds.md#chips-and-battle-code) adds ids
  748–762 for GyroMan, NapalmMan, SearchMan, MagnetMan and Meddy, three
  consecutive versions each (V1, SP, DS), then 763 for ProtoMan DS.
  BN4 keeps ids 736–747 for names shown on the Navi attack banner
  (`XREG_NAMES_FIRST`). These are names alone, with no Pack or Library
  entry. BN4's own numbered records occupy 527–529, 531–602, 605–623
  and 635–733. The middle range 605–623 is for its advances.
  `xreg_of_bn5` looks up a DS source id. `xreg_at` looks up a DS-owned
  run id. `xreg_named` looks up a shared run id, so a common V1 can
  still lead to a DS grade that uses another game's id.
- **The tables, one place to read them** (`src/core/chips.c`).
  The core builds 1,024 records in memory. Gregar supplies the base
  table, own rows take their ids and unused slots keep blank records.
  Names and descriptions occupy four archives each (BN5's read
  through `xrom_text_bn6`, its descriptions' box commands kept); BN5's
  icons, pictures and palettes, a picture or palette two chips share
  copied once. The same bytes go into the core's copy (below) and are
  what the run's code reads: every reader of a chip's record, name,
  description or art (data.c's chip info, the chip pool, BN6's
  DarkChips' power, the guardians' rarity, the second screen's cards and
  icons, gfx.c's tiles, the All * helper's codes) takes them from
  `chips_record`, `chips_name`, `chips_desc` or `chips_bytes`, never
  from the player's file; what writes into the records in the core's
  copy (the All * helper, BN6's DarkChips) writes where the game reads
  them (`chips_table_bus`). The earlier two-game image took 174560 bytes.
- **A record field by field** (`src/core/xchips_record.c`): BN5's
  record has BN6's layout, its numbers taken as they are (codes,
  elements, rarity, type, MB, parameters, lockout, power, gate) but four:
  its icon element (+6) as BN6's (BN5 numbers its Recovery, Invisible
  and the rest otherwise: measured over the 151 chips both games name
  alike), its lock-on type (+0x17, another meaning in BN5) and its family,
  subfamily and lock-on from its twin (the BN6 chip whose code plays it),
  its Library number and flags 0 (out of BN6's Library screen: the
  finer calls' Library), its ID sort key its own id, its ABC place after
  the BN6 chip whose name comes last before its own, no DarkChipID. A
  power computed in battle follows the [moved chip unit](chips-code.md).
  The icon uses Gregar's palette, with the nearest colours where the
  source outline differs.
- **Isolated fixtures**. Developer tests can start with one game.
  A saved chip from an absent game keeps its ID, codes, library type
  and MB in a placeholder. Players load the [complete set](overview.md)
  before play, including on PSP.
- **The install** (`src/emu/xchips_install.c`), at every start of the
  core before the boot, all or nothing (every word and halfword it
  changes checked against Gregar, its place in free space checked for
  0xFF, repeated calls returning once installed): the image past `EMU_FREE` + `0x400000`
  ([Running the game's own logic](../engine/emulation/overview.md)), getChip's one literal pointed at the expanded records,
  the 23 words that name the four text archives pointed at the new ones,
  and Pack lookups routed through `bn6_pack_entry`. The 192 entries
  in EWRAM (`0x02010CE0`–`0x020115DF`) hold ids 411–602, twelve bytes
  each. Higher folder ids use save RAM as described below. The folder
  editor clears and rebuilds all three parts of the Pack on exit.
  Leaving the extension uncleared would double its counts. The
  support and Navi checks for pseudo-chips stop at Gregar's own ids
  (0x170–0x19A). The [ROM map](../rom/chips-code.md) records each
  write and the original bytes.
- **Dealing a hand.** `sits_make` in `src/core/chips.c` selects which
  records can be dealt directly. Advances form on the Custom screen.
  BN5's DarkChips use the [worried rule](souls.md). MeddySoul's
  capsules and Real-Op orders belong to their own controls. Rows that
  cannot be dealt are removed in order at the end of the deal and
  their Regular and TagChip marks cleared. The complete cartridge set
  is checked before Continue.
- **The ids BN6's code tests**: every literal and immediate of a chip
  bound in Gregar (411, 0x170, 0x140, 0x13F, 0x13A) and every range test
  (221-280, the Navi chips) read in bn6f; the pack's bounds and the
  pseudo-chip test patched, the rest out of the registry's way or out of
  a run's reach (the link battle's copy of the pack), and the tables an id
  indexes (the ownership marks and their keys, the Library's flags) sized
  for nine bits by BN6 itself: [The chip registry and BN5's chips' code](../rom/chips-code.md), The chip registry.

Checked: the unit tests (the registry's rules, records made from made-up
BN5 records, placeholders, the ABC place, the icons' colours, the deck's
sit-out, the image's archives read back); in the game, WideSht1 L on
BN6's Custom screen with BN5's picture (L, Aqua, 70), fired at a Mettaur
(BN5's water wave over WideSht's family, the Mettaur deleted), MrkCan1
(id 411) in the PET's Chip Folder and in the folder editor's pack (its
count in the extension, the same after the editor is left and opened
again) with BN5's description, a folder of 29 MrkCan1 dealing a hand of
its one other chip. In the original check, the autopilot's seeds 1-12 the same, run log for run log, as
before the tables moved.

**Past 511.** After the [census of Gregar's id readers](../rom/chips-code.md),
`src/core/chip_entry.h` and `src/emu/xchips_wide.c` extended the
folder entries to ten-bit ids. The profile's Library and the wire
support ids through 1023. A wide chip goes directly to the Library
through `EV_CHIP_GIVEN_WIDE`. The folder editor uses `id << 6 | code`
and a reward uses `reward_chip`.

`bn6_pack_entry` counts ids 512–602 in the EWRAM entries Gregar
leaves unused for ids 320–410. Ids 603–634 are reserved for advances
and need no Pack entry. The 389 ids from 635 through 1023 have
twelve bytes each in the emulated cartridge's save RAM, including
DS reward ids 764–767 and 942. [The Pack in save RAM](../rom/chips-code.md)
records the range. `ONLINE_PACK_IDS` is the 512-entry snapshot size.
The [Net Square](../online/square/pet.md) manages the BugChain loan separately.

## A name in eight cells

BN6's lists give a chip's name eight cells, a glyph each: the folder
editor's lists draw every glyph of a name and then blanks to the eighth,
and the list goes on by what was drawn, so a ninth glyph stands in the next
row's first cell and every row under it is a cell late (issue #732, a
player's Pack; [the routine](../rom/chips-code.md), A name's cells). BN6's
own names keep to eight, its version marks one glyph each (JudgeMn[EX]).
BN5 writes its DS mark as one glyph too, which BN6's font lacks, so the
install spells it D and S (`src/core/rom_text.c`'s `xrom_text_bn6`), and BN5's
seventeen DS Navi chips came to nine cells; every other moved name, BN5's and
BN4's, is eight or fewer (a scan of the registries' names in the three ROMs,
checked again on 17 December 2026). `src/core/xchips_cells.c` cuts a name past eight as the
install writes it into BN6's archives, so the Pack, the Folder, the Custom
screen, a shop, a trade, the results and the Library all show the cut name.
Which chips are namesakes is written down as numbers read off the USA ROMs
(`src/core/xchips_names.inc`, `tools/chip_namesakes.py`), so neither a cut nor
[a Japanese cartridge](../rom/japan.md) changes a pairing. A cut is the series'
own where it spelt the chip short ([the sources](../research/sources.md),
A chip's name in eight cells), else the smallest:

| BN5's chip | In BN6's lists | The cut |
| --- | --- | --- |
| 226 GyroManDS | GyroMnDS | Keep the name and version in eight cells |
| 229 NaplmMnDS | NaplmMDS | As above |
| 232 SerchMnDS | SrchMnDS | As above |
| 235 MagntMnDS | MagntMDS | As above |
| 241 ProtoMnDS | ProtoMDS | As above |
| 244 NumbrMnDS | NumbMnDS | BN4 Red Sun's own name of it (its chip 244) |
| 247 ColonelDS | ColonlDS | the smallest: Colonel's last vowel |
| 250 ShadoMnDS | ShadoMDS | "Mn" as "M" before the mark, as BN4 writes ProtoMDS (its 241) |
| 253 TmhwkMnDS | TmhkMnDS | BN6's own TmhkMan |
| 256 KnigtMnDS | KnigtMDS | as ProtoMDS |
| 259 ToadManDS | ToadMnDS | "Man" as "Mn", as BN5's NumbrMn[SP] |
| 262 ShadeMnDS | ShadMnDS | BN4 Red Sun's own name of it (its chip 262) |
| 265 BlizManDS | BlizMnDS | as NumbrMn[SP] |
| 268 CloudMnDS | CloudMDS | as ProtoMDS |
| 271 CosmoMnDS | CosmoMDS | as ProtoMDS |
| 274 LarkManDS | LarkMnDS | as NumbrMn[SP] |
| 277 GridManDS | GridMnDS | as NumbrMn[SP] |

A registry row added with a name past eight fails `build.py test`
(test_name_cells reads every row's name from the registries' own comments
and wants its cut listed), and `tools/chip_texts.py` fails a moved name
past eight cells in the core's copy (all three ROMs read). A name past eight
with no listed cut is still cut, by the smallest rule (the last small vowel
past its first letter, then the last small letter), so none reaches a
ninth cell.

The [Virus Pet call](../game/virus-partner.md#choosing-a-partner) keeps
one cell for [V over P](../rom/graphics.md), as the owner requested
after comparing the call with EX. The V1 family name and its ABC
place stay the same across learned forms. Mettaur fits in full.
Only names longer than seven cells need the small-vowel cut. The
chip code has its own field.
In the running game, check the last row of the first folder, the Pack
and the name over the picture in Custom.

All calls share a 16 by 16 heart icon after the other art in the core's
copy (128 bytes). Forms point straight to their own drop's picture
and palette. Where the drop row gives no chip, use V1's. By the
owner's choice the picture stays clear, the list identifies the
partner by its name and the hand by the heart.

The [chip comparisons](chips-code.md) cover CustSwrd's power and
the AntiFire, AntiWatr, AntiElec and AntiWood traps.
## Earlier limits

The first BN5 integration (issue #82) added DarkChips with the Souls
and entered Program Advances in Gregar's lists. Side 0's battle bits
at `0x0203CA48` held ids through 383. Side 1 used Gregar's link list.
The [ROM map](../rom/chips-code.md) covers the later extension for
advances. AntiNavi's original range was 221–280 and the game recorded
the last Navi chip at `0x0203C960`.

The [Library](../game/meta/library.md) gained a page per game on
10 November 2026. At that stage the folder editor could list 1,280
chip and code pairs in 0xA000 bytes, out of 2,044 possible with ids
through 511. Gregar cleared order stamps for its own 320 ids at
NEW GAME and copied 0xF00 bytes of Pack data for a link battle.
Today `xchips_pack.c` also preserves the save RAM entries on rollback.
