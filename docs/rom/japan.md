---
type: ROM Map
title: "The Japanese cartridges"
description: "How Rockman EXE 6 Gregar, EXE 5 DS Twin Leaders and EXE 4 Red Sun and Blue Moon (Japan) fill the three ROM slots: each laid out in memory at the addresses of its USA build, what a run takes as the USA build has it, how their letters are read and drawn, and how to check all of it."
tags: [rom, bn6, bn5, bn4, multirom, text]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T00:40:00Z }
sources:
  - id: exe6
    resource: "Rockman EXE 6: Dennoujuu Gregar (Japan), BR5J, SHA-1 48472efa4657db47cd3b6d146d9fe9fe730c4439"
    title: "The player's Japanese BN6 cartridge"
  - id: exe5ds
    resource: "Rockman EXE 5 DS: Twin Leaders (Japan), A5TJ, SHA-1 91c0e8cbab2b1887e73f9f0275514965f51f29b8"
    title: "The player's Japanese BN5 DS cartridge"
  - id: exe4rs
    resource: "Rockman EXE 4: Tournament Red Sun (Japan), B4WJ, SHA-1 7efe1b77c39b58e1400af5392bec313003fa7861"
    title: "The player's Japanese Red Sun cartridge"
  - id: exe4bm
    resource: "Rockman EXE 4: Tournament Blue Moon (Japan), B4BJ, SHA-1 c4302ada1ff652c740dff51df6dec801fd5b7854"
    title: "The player's Japanese Blue Moon cartridge"
  - id: gregar
    resource: "Mega Man Battle Network 6: Cybeast Gregar (USA), BR5E, SHA-1 89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6"
    title: "The USA build every address on this map is of"
---

# The Japanese cartridges

Each of the three ROM slots takes the USA cartridge or the Japanese one, in
any mix ([the slots](../multirom/overview.md)).

| Slot | Japanese title | Code | Size | SHA-1 | CRC32 |
| --- | --- | --- | --- | --- | --- |
| BN6 | ロックマンエグゼ6 電脳獣グレイガ | `BR5J` | 8 MiB | `48472efa4657db47cd3b6d146d9fe9fe730c4439` | `6285918a` |
| BN5 | ロックマンエグゼ5 DS ツインリーダーズ | `A5TJ` | 32 MiB | `91c0e8cbab2b1887e73f9f0275514965f51f29b8` | `9fdf2ece` |
| BN4 | ロックマンエグゼ4 トーナメント レッドサン | `B4WJ` | 8 MiB | `7efe1b77c39b58e1400af5392bec313003fa7861` | `6a51907d` |
| BN4 | ロックマンエグゼ4 トーナメント ブルームーン | `B4BJ` | 8 MiB | `c4302ada1ff652c740dff51df6dec801fd5b7854` | `ed7c5b50` |

Both BN4 dumps have the header's revision byte 0. A second revision of
either is assumed to exist and has not been seen: it would be refused as a
changed copy, since only these digests are taken.

## One set of addresses

Every address in the engine and on this map is the USA build's. The Japanese
build holds nearly the same code and data at other places: BN6's first
region runs to `0x1D55F4` there and to `0x1C8BC4` in the USA build, its
pictures and sounds from `0x1D8000` to `0x2EF3C0` are byte for byte the same,
and the archives after them differ in length. So a verified Japanese
cartridge is laid out in memory, once as it is read, with each routine and
table where the USA build keeps the one that does the same (`rom_jp.h`,
`rom_jp_prepare`). From there on nothing asks which cartridge it is but the
letters, a few widths and the online identity.

It stays the player's Japanese game: its code, art, sound and text are the
file's own, moved. The tables are places, lengths and operands. They hold no
byte of either ROM's content, the file on disk is never written, and the
result exists only in memory. No second copy is needed: a piece that another
would overwrite waits in a buffer, 230 KB for BN6 and 2.3 MB for BN4, which is
freed at once.

| Table (`src/core/rom_jp_*.inc`) | What it says | How to check it |
| --- | --- | --- |
| `bn6_part`, `bn4rs_part`, `bn4bm_part` | A piece's place on the cartridge, its place in the USA build, its length. BN6's are 506, the first 484 the ones a pointer is looked up in. What is between them is zero but for `0x0F80B0`, a 7 in both builds, which ChargeMan's nameless sixth version reads past the end of a table. BN4's titles (`0x7D9C0C`, `0x7D976C`) stay where the cartridge has them, since only [the ROMs screen](bn4.md) reads them. | `tools/rom_jp.py where ROM 0xADDRESS` gives a USA address's place on the cartridge, `where -c` the other way. Compare both sides' disassembly. |
| `*_call_skip` | Thumb BLs are aimed again by one rule: read against the cartridge's place, written against the new one. Listed are halfwords that only look like a BL, and three calls aimed by hand. | Disassemble the listed place: data, or one of the three below. |
| `*_ptr_skip`, `*_ptr_odd` | Aligned words that point into the ROM are aimed again by one rule. Listed are the words that only look like it, and the scripts' pointers at odd places. | Read the word's table or script by the USA build's row on this map. |
| `*_ram` | Work RAM the USA build keeps lower: `0x400` below `0x02014000`, `0x600` from there to `0x02034000`. Listed are the literals that move with it. | Both builds agree below `0x02011800` but in the save block (below), and from `0x02034000` on. |
| `*_half` | What no rule gives: branches and loads whose distance changed, one halfword each. | Disassemble the place in the view and on the cartridge. |

The finished image of each is pinned by its SHA-1 in the table's head:
`28a926bf6b2e4b7e6c267985b6ca575ddc846e0f` (BN6),
`728ca25d7909435f392a69d07cb4863eb6ed33b1` (Red Sun) and
`5e08c1394f2064b96025ff4ceb9e854c7c98a5a8` (Blue Moon).
`python3 tools/rom_jp.py check ROM...` builds it with the engine's own code
and with the tool's, and compares both with the pin. A pointer the tables
missed is added with `rom_jp.py fix`, which writes the table and the new pin.

Four things have no counterpart to move and are put together from the
cartridge's own code. Three branches (`0x02A486`, `0x0C5EC8`, `0x10CF76`)
lead over code only the USA build has. The obstacles' runner (`0x01B878`),
which the Japanese build lacks, is its actors' runner again with the three
tests the obstacles' one adds. The request boards' comments
(`0x14B13A`, `0x14C4F2`, `0x14C958`) run from the boards' own buffer. And
Rush's steps in his cutscene call the routines where the USA build moved
them.

**Twin Leaders** goes through the DS loader like Double Team, with its own
list of pieces, texts and shifts ([the BN5 slot](bn5-ds.md)).

**BN4's** two are laid out for what the installers read, not for a core:
where the engine reads BN4, the result is the USA build's byte for byte, but
for names and descriptions, each chip's place in the alphabet, the
tournament bracket's screen and its art, and BugCharg's picture (310).
`python3 tools/bn4_blue.py CARTRIDGE RED_SUN_USA` lists it.

## A run is the same run

A seed must give one run whichever cartridge the player owns, or codes,
the weekly net and dives in company would part. What the generator and the
economy read is therefore the USA build's in the Japanese view too: numbers
of tables, no text, art or code.

| Taken as the USA build has it | Where | Why, and how to check |
| --- | --- | --- |
| Chip records | 411 rows of `0x2C` from `0x021DA8`, all but the alphabet place (`+0x18`) and the picture's pointers (`+0x24`, `+0x28`) | The USA build cut 15 chips: 18, 153, 275–280, 311–313 and 315–318. They keep their records without a picture, which is how the engine tells a chip the game never shows, so the view takes theirs away too. Beside them only flags differ (`+0x07` and `+0x09` of the cut ones, `+0x16` of 281–289, `+0x04` of 329–331), no damage, code or MB. Compare the rows with those at `0x0221BC` on the cartridge. |
| A full Library's marks | `cmp r0, #0x27` for its Mega chips and `#0x0F` for its Giga chips, 20 places: `0x000F10`, `0x000F30`, `0x126AFC`–`0x127E16` | The Japanese build waits for 45 and 17, which those records no longer give. Its 30 Program Advances stay: both ROMs can form them all. |
| Shop rows and the Chip Order's | `0x047D70`–`0x048BB0`; the Order's rows from `0x0481F0` | The Order leaves out eight of those chips (18, 153, 275–280) and closes up. |
| Reward rows | `0x0AC718`, `0x191` rows of `0x28` | What a battle pays by rank: five rows differ (`0x11`, `0x12`, `0x53`, `0x54`, `0x5A`). |
| Random battles | the lists from `0x0B4340` to `0x0B9A5C` | Which viruses stand where. The USA build's lists are longer than any of the Japanese build's. |
| The battle picker's stack | `0x0ABE64`: `sub sp` and three offsets (`0x0ABE66`, `0x0ABE68`, `0x0ABEB6`, `0x0ABEFE`) | It copies a list's candidates onto the stack: room for `0x1D`, where the Japanese build has `0x10`. With the longer lists and the short frame the routine returned into data and the game stood still (`echo-rebuild/trace` is the scenario). |
| Two free map objects | list 7, numbers `0x21` and `0x7D`, at `0x032314` | The USA build points them at its placeholder sprite (`0x084DC040`), and the engine puts its own objects there ([the venue's projector](graphics.md)); the Japanese build keeps sprites of content it alone has. |
| Three mugshots | `0x34`–`0x36`, their pointers at `0x032668` | The same: the USA build points them at its black face (`0x084F6BBC`), and the engine draws TenguMan's, GroundMan's and DustMan's there ([Mugshots](graphics.md)). |
| Two net maps' floor | Underground 2 (`0x93`, map 1) and Graveyard 1 (`0x96`, map 1), corrected as they are read (`src/map/area_jp.c`) | The Japanese build has a path and a court more there, for its own events. A layer's floor is learned from its area's maps, so one seed laid other floors in both areas. The atlas is equal on both sets ([Checks](#checks)). The other net maps differ in a few event triggers alone. |
| The save block's layout | `0x02001B80`, `0x35BC` bytes (`0x357C` there), its parts at `0x006CAC` | The USA build has one shop more (row `0x11`, empty in the view), so what follows the shops' stock is `0x40` further. |
| The start routine's copy | the length word at `0x000210`, `0x1ED0` | The USA build's code for the inner memory is `0x2C` longer. |

The Japanese build's own chips, events and battles that the USA version
left out are not in runs.

**The dice are the cartridge's own.** BN6 draws its random numbers as frames
pass, and the Japanese build is two lag frames faster while a map loads. The
net, its battles, its data and its shops are the same from one seed. Which
chips are dealt first and what a virus does next are not, just as they
differ between two devices that lag differently.

## What stays different

| | |
| --- | --- |
| Text | Everything BN6, BN5 and BN4 say themselves is Japanese: names, descriptions, dialogue, menus, the title and its START screen. The engine's own lines are English on every set. |
| A saved run | Its checkpoint is the core's state, which belongs to one BN6 cartridge: mGBA reads the header's game code there, the PSP's core its own mark (`STATE_MAGIC_J`). With the other cartridge CONTINUE goes back to the title and keeps the run ([a checkpoint that does not load](../engine/saves.md#a-checkpoint-that-does-not-load)). The profile is the engine's own and either cartridge reads it, and BN5's and BN4's can change region under a saved run. |
| RushFood | Rush eats it as his cutscene starts, the USA build as it ends. |
| Title | Its own logo, エグゼ6's name for the game, with other colours and rows for the parts the engine changes (`art_j`, `src/scenes/scene_title.c`). |
| An empty shop | One AsterLand script (`0x783670`) opens row `0x11`, which has no goods here. No run reaches it. |
| Reviewed, no change needed | Object types renumbered in the Japanese build, effects 29 and 106, chip routine kind 34, the preset folders' second table, the battle lists' flag byte and the trader tables' map key: each side's code agrees with its own data. The small text engine's table (`0x1D7018`) has no `0xEC`, a step to the right in the USA build; the engine sends that command to the chat box alone, whose table (`0x040DF8`) has it. One battle object has 300 HP, the USA build's 400 (`0x0DA4B0`). |

## The letters

The engine's strings are ASCII with the version marks as bytes 1 to 6, and a
Japanese letter joins them in UTF-8 (`rom_text.h`). Each cartridge's codes
were read off its own chat font glyph by glyph, `0x1C9` of them, and are
written down as characters in `rom_text.c`.

| Font (USA address) | Japanese build | Used for |
| --- | --- | --- |
| Chat font `0x6AACAC`, widths `0x043C74` | Kana and kanji to `0x1D0`, every letter eleven pixels wide. The USA build's font has the same kana and kanji at other codes: katakana `0x3A` further, hiragana `0x1A`, from `0x107` on alike. The two kanji of Lan's name stand among the katakana (`0x37` and `0x38`) and move with them. | Dialogue, and the engine's English on every set |
| Menu font `0x6A3CAC` | The same letters thin, 8x16 | Running Japanese text in the engine's panels |
| Chip font `0x6B5A2C` | Bold, 8x16, without small Latin letters | Names |

- A code from `0xE4` on is two bytes in game text (`0xE4` and the rest). The
  small Latin letters lie there in the Japanese build and below it in the
  USA one, so an English word can take twice the room.
- The Japanese chat font's Latin letters are eleven pixels wide each, made
  for a grid. In the core's copy they are replaced by the same ROM's menu
  letters at their own widths, and the chip font gets small letters the
  engine draws itself (`rom_letters`).
- The Japanese chat box draws a letter in one row more than it is wide,
  twelve for its own. Narrow letters lost their lower rows, so the count is
  fixed as in the USA build: `movs r6, #11` at `0x1D74D0`
  (`BN6_CHAT_LETTER_ROWS`).
- The engine's small fonts (`pixfont.c`, `minifont.c`) have a katakana set
  of their own, drawn for the project like their Latin letters.
- Names and descriptions between two games go by the character, not the
  code, so a Japanese BN4 beside a USA BN6 reads right.
- Longest texts met: chip names eight cells, foes' and items' nine,
  programs' eight, descriptions three lines of nine.

Three screens name another buffer than on the cartridge, because the USA
build keeps apart what the Japanese one shares: the request boards' comments
(above), the PET menu's load list (`0x129BD0`) and the emblems'
(`0x11C2BC`, `0x09B8E4`). On the shared one the engine's own lines were
written over.

Two more change places. A map's backdrop and a cutscene's text are unpacked
at `0x02034A00`, as in the USA build (literals `0x03053C`, `0x030578` and
`0x037AE8`). The cartridge has them at `0x0203E000`, 8 KB before the work
RAM's end: BN4's Meteor Comp, larger than any backdrop of BN6's, ran past it
and MegaMan stood far off his layer. The L talk goes there instead
(`0x03FD14`, read at `0x040354`). The Japanese build unpacks it once as a map
is entered and trusts it to stay, where the USA build reads it again at each
press (`0x03FD10`), so it cannot share the backdrops' room: L opened a box of
rubbish. The longest is 4,199 bytes, and nothing but a battle uses that much
from `0x0203E000` on, after which the map is entered anew.

## Namesakes

Which chip of BN5 or BN4 is one of BN6's was read from their names. In two
languages they never match, so every chip has a number
(`src/core/xchips_names.inc`, `xchips_name_no`): the same one where the USA
ROMs spell two names alike. `tools/chip_namesakes.py --check` makes them
again from the three USA ROMs. The [chip registry](../multirom/chip-registry.md)
pairs by these numbers on every set.

## Checks

Each needs the player's own files; the tool refuses others by digest.

| Check | Shows |
| --- | --- |
| `tools/rom_jp.py check ROM...` | Tool and engine make the same image, and it is the pinned one. |
| `tools/rom_lockstep.py JAPANESE.gba [USA.gba]` | The cartridge as it was sold and its new layout run side by side on the same buttons ([in lockstep](../devtools/romlab.md#two-roms-in-lockstep)): 70,000 frames from power-on, each page of the PET, L on a map of each kind (as it is entered, after the PET, after a battle) and a battle against each of 286 enemies. Pictures, random numbers, HP and work RAM are equal, but where an enemy reckons with an address: the BX versions of six Navis read past their tables, and a part of Falzar is placed by a buffer's address. With the USA file too, those battles and all others play as they do there. |
| `tools/rom_jp_audit.py JAPANESE.gba USA.gba` | What play does not reach, read against the USA ROM word by word: no pointer, call or work RAM address left as on the cartridge, none altered that both ROMs have alike, a reason for every halfword set by hand, every routine followed over its pieces' edges, every BN6 address the engine names, and the tables a run is made from byte for byte. |
| `tools/bn4_blue.py`, `tools/bn5_ds.py` | BN4's and BN5's tables, art, code ranges by their CRC and digests. |
| `--rom-content -` on the full Japanese set | 61 area kits, 42 imported maps, all viruses, Navis and chips install as on the USA set. |
| `--atlas DIR:all:1`, `--economy FILE` and `--pacing FILE` on both sets | The same run: 1,959 pictures and tile files of every area's layers are equal, and so are both reports but for names. |
| `tools/verify.py scenarios` with `CYBERWORLD_ROM_DIR` on a Japanese set | The game's scenarios ([what fails there without a fault](../devtools/scenarios.md#on-a-japanese-set)). |

The lockstep and the audit answer for each other. Of 70 faults put into the tables on purpose
the lockstep's shorter script met 45, and all but one of the others lay where
the cartridge's words are the USA ROM's, which the audit compares. The audit
found what play had not come by: 44 of 273 dialogue pointers in story
cutscenes, a song's third track, a map script, a sound's three literals and
two commands of the small text engine. A new BN6 address in the engine is
checked by it too: a place that differs in the Japanese build needs its
reason in the tool (`NAMED`).

To add a revision or another edition, start with its digest and header, build
its map with the lockstep run and the audit as the judges, then pin the
image.
