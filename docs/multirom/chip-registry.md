---
type: Engine Mechanism
title: "The chip registry"
description: "BN5's 303 chips in BN6's chip tables grown to 1024 (`src/core/xchips_registry.c`, `chips.c`): a chip both games name stays BN6's, the rest take free ids, with placeholders without BN5's ROM and the pack extended in EWRAM."
tags: [multirom, bn5]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-15T15:15:06Z }
---

# The chip registry

Issue #82's C1, the ground call 4 stands on: both teams' chips in
BN6's own chip tables, so the pack, the folder, the Custom screen and
BN6's battles take them by their ids as they take BN6's, the same ids at
every boot, with BN5's ROM or without it. What is registered is the
finer calls' subset ([One net](one-net.md)). Those that play in BN6's battles
come into runs' finds, shops, traders and rewards since D1 (One net); the
chip step gives any one ([Dev tools](../devtools/overview.md)).

- **BN4's rows** (`src/core/xchips_registry_bn4.c`, written by
  `tools/xreg_bn4.py`; [BN4's chips in a run](bn4-chips.md), unit 2): 193
  chips of BN4 Red Sun's a run has none of, a table of their own
  (`XChipReg4`) at ids 527-733, each sitting out until its code plays,
  its record, name, description and art made from BN4's ROM as BN5's are
  below, a placeholder without it. A row on BN6's own code (`XREG_RECORD`)
  names its twin, the BN6 chip whose family, subfamily and lock-on its
  record takes, its parameters BN4's: Invis, on Invisibl's, the first
  (`bn4_chip_invis`).
- **The registry** (`src/core/xchips_registry.c`, numbers only): 303 of
  BN5's chips, each with its id in BN6's tables and how it comes in. One
  chip per name: the 118 BN6 has by name are BN6's own (its id, record
  and code), and so are three its US release names otherwise (Attck+10
  and Attck+30, BN6's Atk+10 and Atk+30, which BN6's hand merges into the
  chip before them by their ids; PitHoky, BN6's PitHocky). The other 182
  take ids of their own: BN6's records no chip uses (203-220, 291-300,
  314 and 350-367: blank-named, named by none of its tables, docs/
  [The chip registry and BN5's chips' code](../rom/chips-code.md), The chip registry) and 411-510, past its 411 records (511 held, no chip's, `XREG_HELD`: the id whose Library flag a chip past 511 sets in BN6's block of them; [BN4's chips in a run](bn4-chips.md), Past 511).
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
  BN5 records 239 and 240 use Gregar's 224 and 226. BN4 keeps 736–747
  and its own SearchMan records. The registry now has 118 SAME, 3 ALIAS,
  145 MOVED, 8 RECORD, 7 DARK, 20 PA and 2 CAPSULE rows.
  A row of its own keeps its codes, library type and MB: what its
  placeholder needs. The pairs were made by name from both ROMs, which
  their SHA-1s fix; the unit tests hold the table to its rules
  (`xreg_check`: every BN5 id once, every own id once and free, every
  BN6 id one of BN6's folder chips or Program Advances, every twin one of
  BN6's records). Of BN5's other chips of a name BN6 has, none is in the
  subset (Team ProtoMan's GunDelEX and Otenko, the Navi chips of Navis
  who guard no run, BN5's pseudo-chips).
- **The tables, one place to read them** (`src/core/chips.c`): BN6's
  records cannot grow where they are (other data follows them), so all
  512 are made anew from the player's ROMs: BN6's 411 as they are, the
  registry's at their ids, a blank record at every id past them; the
  names' and the descriptions' text archives for ids 0-511, BN6's own
  entries copied and the registry's in BN6's text codes (BN5's read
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
  them (`chips_table_bus`). 174560 bytes with BN5's ROM, 69632 without.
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
  power BN5 computes (1001 and up, an index into BN5's own table, past
  BN6's) is shown as none. A chip whose code BN6 lacks keeps an inert
  family (BN6's blank records', 0x1C sub 3), no lock-on and no
  parameters. Its icon is drawn in BN6's icons' palette (BN5's outline is
  grey where BN6's is teal; its other colours the same or BN6's nearest).
- **Without BN5's ROM, placeholders**: the registry's chips keep their
  ids, codes, library type and MB, so a saved folder or pack never names
  garbage and the folder's rules (MB, Mega and Giga counts) still hold;
  each reads "BN5-<its BN5 number>", its card "Needs BN5 / ROM back / to
  battle", Null, BN6's blank art. BN5's ROM put in later (the ROMs
  screen) brings its chips in for theirs as a game is next entered: the
  image is made again and written over the placeholders'.
- **The install** (`src/emu/xchips_install.c`), at every start of the
  core before the boot, all or nothing (every word and halfword it
  changes read first and BN6's own or already its; its place in the free
  space 0xFF or already its): the image past `EMU_FREE` + `0x400000`
  ([Running the game's own logic](../engine/emulation/overview.md)), getChip's one literal pointed at the 512 records,
  the 23 words that name the four text archives pointed at the new ones,
  and BN6's pack routines split so ids 320-511 count in an extension of
  the pack in EWRAM BN6 leaves alone (`0x02010CE0`-`0x020115DF`, 12 bytes
  an id: cleared at power-on with the rest of EWRAM, held by every state
  and so by `run.state`): the count's and the total's lookups, the pack's
  totals, its list in the folder editor (to id 511) and its clear (the
  folder editor's exit clears the pack and gives its list back: a clear
  that left the extension counted it twice). BN6's support and Navi
  chips tested a pseudo-chip by its id (every id from 0x170): the test is
  kept to its own (0x170-0x19A), so a chip from 411 is none. Every write
  and its original bytes: [The chip registry and BN5's chips' code](../rom/chips-code.md), The chip registry.
- **Sitting out** (a hook at the end of the battle deck's deal, bn6f
  `sub_800A3E4`): the chips that sit out are taken out of the deck, the
  rest kept in their order (the Regular chip's and the TagChips' marks
  cleared where theirs went). They are the registry's chips whose code is
  not moved yet (pending; a moved chip, `XREG_MOVED`, plays where BN5's
  ROM is read, its code installed; none pending since issue #82's final
  engine round), BN5's DarkChips but where BN5's dark rule runs (the
  Souls installed: shelved, and dealt by the worried rule, Transplanted
  Souls, S7), its Program Advances (formed on the Custom screen from
  BN6's list grown with their recipes, never dealt, as BN6's own), and
  every one of BN5's where its ROM is not read. A run
  continued without BN5's ROM whose folder holds one of BN5's chips hears
  MegaMan say so once, as he stands free on the map ("Some of our chips
  came from the older Net...", `nets_words.c`).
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
its one other chip, and a run saved with BN5's chips continued without BN5's ROM
(its placeholders in the folder, three sitting out of a battle, MegaMan's
words); the autopilot's seeds 1-12 the same, run log for run log, as
before the tables moved.

Past 511: the registry's ids end at BN6's nine bits, every free one
taken but ten; [BN4's chips in a run](bn4-chips.md) answers both older
games' remaining chips with ten-bit ids. Where it stands: the census of
BN6's code that takes an id in nine bits (`tools/chip_ids.py`, [The chip
registry and BN5's chips' code](../rom/chips-code.md), Ten-bit chip ids),
every C reader and writer of a folder entry through
`src/core/chip_entry.h`, the profile's Library to 1023 and the wire's
chips to 1023 (protocol v16), and BN6's code patched (`src/emu/xchips_wide.c`):
ten bits are live. The image holds 1024 records and four archives of
names and of descriptions (`CHIPS_TABLES` their words), ids 512-1023
free for the registry, blank records until a row takes one (`--dev
alias=ID` makes one a copy of Cannon, the proof of an id past 511). An
id from 512 is whole since ([The chip registry and BN5's chips'
code](../rom/chips-code.md), The pack past 511): the pack counts ids
512-602 in the extension's entries of ids 320-410, which no pack ever
counted (Program Advances and BN6's pseudo-chips; `bn6_pack_entry`), the
folder editor's items hold ten bits (id << 6 | code), every reader of a
name or a description takes one of the four archives, a chip given goes
into the profile's Library without a flag of BN6's (`EV_CHIP_GIVEN_WIDE`),
and a reward names it in a wide form BN6's split is hooked to read
(`reward_chip`, `chip_entry.h`). Open: the ids from 603 have no pack
entry until more RAM is found (91 serve BN5's remaining chips and BN4's
first units; a Program Advance needs none), and a NetBattle's loadout
carries the pack to 511 (`ONLINE_PACK_IDS`, with BN4's chips' online
rule).

## A name in eight cells

BN6's lists give a chip's name eight cells, a glyph each: the folder
editor's lists draw every glyph of a name and then blanks to the eighth,
and the list goes on by what was drawn, so a ninth glyph stands in the next
row's first cell and every row under it is a cell late (issue #732, a
player's Pack; [the routine](../rom/chips-code.md), A name's cells). BN6's
own names keep to eight, its version marks one glyph each (JudgeMn[EX]).
BN5 writes its DS mark as one glyph too, which BN6's font lacks, so the
install spells it D and S (`src/core/rom.c`'s `xrom_text_bn6`), and BN5's
seventeen DS Navi chips came to nine cells; every other moved name, BN5's and
BN4's, is eight or fewer (a scan of the registries' names in the three ROMs,
checked again on 17 December 2026). `src/core/xchips_cells.c` cuts a name past eight as the
install writes it into BN6's archives, so the Pack, the Folder, the Custom
screen, a shop, a trade, the results and the Library all show the cut name;
the pairing by name still reads the games' own names. A cut is the series'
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

Not yet, each its later milestone's: CustSwrd's power (BN5's computed power 44,
past BN6's table) and the AntiFire, AntiWatr, AntiElec and AntiWood
traps (BN6's traps trigger by chip id and it has no elemental kinds);
BN5's DarkChips and its Program Advances came in issue #82's final
engine round (the dark rule with the Souls, the recipes in BN6's list:
the battle's Program Advance bits at `0x0203CA48` hold ids to 383 on
side 0, the link list, side 1's, BN6's own: [The chip registry and BN5's chips' code](../rom/chips-code.md), BN5's
Program Advances in BN6's lists); its Navi chips (M7: AntiNavi's
range, 221-280, and the battle's record of the last Navi chip at
`0x0203C960`); the Library came as a screen of ours with a page per
entry, BN5's its own Library in its own numbers
([The Library, a page per entry](../game/meta/library.md), 10 November 2026); the folder editor's pack list, 0xA000 bytes, holds
1280 chip-codes where ids to 511 could make 2044 (no run comes near); the
order stamps' clear at a NEW GAME covers BN6's 320 ids (the extension's
start at 0 from the power-on clear); the link battle's copy of the pack
(0xF00 bytes, no run reaches it).
