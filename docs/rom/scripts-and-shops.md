---
type: ROM Map
title: "Scripts, text and shops"
description: "Addresses of BN6's NPC and text scripts, its shops and the talking reach that the engine's layer objects use (`src/layer/npc.c`, `text.c`, `shop.c`)."
tags: [rom]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T02:24:00Z }
sources:
  - id: rom
    resource: "Mega Man Battle Network 6: Cybeast Gregar (USA), SHA-1 89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6, read in tools/romlab and the engine"
    title: "The player's BN6 ROM"
  - id: bn6f
    resource: "https://github.com/dism-exe/bn6f"
    title: "bn6f, the Cybeast Falzar disassembly"
---

# Scripts, text and shops

| Data | Offset | How it was found / verified |
| --- | --- | --- |
| NPC and text scripts (`src/layer/npc.c`, `text.c`) | charmap and commands per bn6f `text_script_commands.inc` | NPCs are bn6f NPC bytecode (0x08 visible, 0x09 hidden, 0x25 sprite `index, category * 4`, 0x17 a sprite of list 6 as BN6 dresses it, its palette set and the pieces of it that are another's hidden by the table at `0x0809FA68` (three bytes each: the sprite, a bit a piece from 0x80 down, the palette; 0xFF its end): Dr. Hikari's `0x05` is also `0x15`, a SciLab scientist, whose head lies over his with 0x25, 0x14 position, 0x16 animation, 0x2B a shade (`0x8000` and what it takes off each channel, BGR555; 0 none), 0x44 text script and archive, 0x10 pause, 0x02 jump). Layer dialogue is a text archive (u16 offsets, then scripts) using E8 open, E7 wait, F2 clear, E6 end, FC 03 13 full HP, FB 05 shop, FB 06 01 BugFrag trader, FB 06 03 Chip Trader. NPC command 0x13 keeps an object from turning to MegaMan when spoken to; objects have no such frames and would vanish. |
| Shops (`src/layer/shop.c`) | `0x046B68` shop descriptors, `0x047D70` initial shop data, eToolkit+0x54 ShopDataPtr | A descriptor is 16 bytes: currency (0 zenny, 1 BugFrags, 2 Chip Order), keeper text, offset into the shop data, entries. Entries are 8 bytes: kind (1 item: 0x70 HPMemory, 0x80+ SubChips; 2 chip; 3 NaviCust program), stock (0xFF unlimited), u16 id, code (program color), 0, u16 price in hundreds. The shop screen lists the entries with stock left (a last one bought, the keeper says "We're all sold out!" over an empty list), and empties the list unless each entry's id and code appear among that shop's entries in the ROM's initial data (bn6f `sub_80473E6`), so layers write their stock to both. Measured in Gregar (disassembled with capstone, 6 December 2026, issue #929): the check is `0x080473B6`, run on every frame of the list from `0x08047104` (bn6f `sub_8047134`, `BN6_SHOP_REDRAW`'s); for an order shop (currency 2) it does nothing, else for each of the descriptor's entries it reads the list as shown (`0x02019A00`, `BN6_SHOP_LIST`), skips an empty one, and asks whether its id is among the ROM copy's entries' ids and, apart, its code among their codes; one miss clears the list (16 entries) and its count (`BN6_SHOP_COUNT`), and nothing makes it again until a redraw, so the screen stands open on no rows. The list is made at `0x08047B58` (bn6f `sub_8047B88`): its 16 entries cleared, then each entry of the shop data copied that has a kind and stock and is not the one before it again, HPMemory left out while the game state's byte (toolkit +0x3C, +1) is set. Verify: disassemble those addresses as Thumb in the player's Gregar ROM (capstone's `CS_MODE_THUMB`): the check's literals are `0x02019A00` and `0x08047D70`, its clear a call to `0x080008E0` of 0x80 bytes. The engine keeps the two in step each few frames (`shop_keep_in_step`, `src/layer/shop.c`), its log saying where they were not; the text command `EF 22 shop stocked soldout` (ts_check_shop_stock) jumps by whether any entry has stock left; an order shop's (currency 2) list is made as its screen opens from the entries whose chip one of three event flags holds, `0x1E20`, `0x2020` or `0x2220` plus the entry's id (`BN6_ORDER_HELD_FLAGS`, `src/emu/bn6_shop.h`; the first the Library's, `BN6_FLAG_LIBRARY`), the others left out, so `EF 22` counts stock the list does not show and the Order Service's counter asks the engine's flag instead (`shop_order_orderable`, [the home shop](../world/home/home-shop.md)). Measured in Gregar (capstone, 6 December 2026): bn6f `sub_8048DF8` at `0x08048DC8` returns at once unless the descriptor's currency is 2, clears its two lists, then for each entry with a kind calls the flag test `0x0802F168` with its id plus the literals `0x1E20`, `0x2020` and `0x2220` (`0x08048F28`-`0x08048F30`) and copies the entry into one list where one is set (`BN6_SHOP_SOURCE`, the one the screen shows), into the other where none is. Verify: disassemble `0x08048DC8` as Thumb and read the three literals; in play, scenario `home-order-stock/one-held` (Cannon's `0x1E21` alone set: a list of its one row); shops 0 (the Net Dealer, keeper face 0x3E) and 3 (the NaviCust vendor, keeper face 0x42, zenny, 8 entries: descriptor `0x046B98`) are taken over. Shops 6 and 7 (Undernet 2's, BN6's BugFrag shops: chips, and programs at 20 to 100) have currency 1, their prices a count of BugFrags where currency 0's are hundreds of zenny; the NaviCust vendor's shop 3 is given currency 1 in the core's copy (`shop.c` vendor_bugfrags, the descriptor's first byte at `0x046B98`, where the player's ROM holds 0), and BN6's screen then shows his prices and the BugFrags held and takes BugFrags (`SHOP_BUGFRAGS` in `src/layer/shop.h`; verify: `python3 tools/play.py start v --fresh --seed 2640393 -- --scene emu --run-depth 2 --dev quiet --talk bugfrags:1900,programs:2500`, then `do v "mash A 1200; wait 1150; press A; wait 40; press A; wait 40; press A; wait 40; press A; wait 60"`: his list priced in BugFrags beside the 50 held (SuprArmr 9, MegFldr1 8, Custom1 11, Attack+1 6, BlzrdBal H 15, checked 26 October 2026), SuprArmr bought leaving 41, the chip 26). Shop 3's keeper text (`0x7F0420`, its descriptor's text pointer) is LZ77; its decompressed text says `F5 00 42` (the orange technician navi's face) seven times, the first from a literal at `0x7F046A` (`BN6_VENDOR_FACE`), the other six back-references that copy it, so that one byte, 0x45 in the core's copy, gives the window the vendor's own GirlNavi face (`vendor_face`). Verify: decompress the text with and without the byte changed: exactly seven bytes differ, each a face; a program shop's window then shows the face its chat does. The layers' picks come from the initial data as the player's ROM holds it, never from the core's rewritten copy, so a layer's stock does not depend on the layers built before it. Traced in `tools/romlab`. |
| Talking reach (`src/layer/npc.c`) | `0x0809F164` the player's 8 facing probes (bn6f `byte_809DC2C`) | 24 bytes each: s32 x, y, z offsets (16.16), u8 radius, u8 z reach, two u32 flags; in the order UP, UP+RIGHT, RIGHT, DOWN+RIGHT, DOWN, DOWN+LEFT, LEFT, UP+LEFT, 8 units ahead with a radius of 8. Located by the first entry's offsets (0x0005A826, 0xFFFA57DA), the only match; verify: the next entry reads 0x00080000, 0. With Options' A's reach on Wide ([what is original](../game/fidelity.md), A's reach; BN6's own as it comes) the engine makes them 24 ahead and 20 wide in the Net, and puts BN6's own back in the real world: A's checks look along the same records (bn6f `sub_809D9E0`: on A, the record of Lan's facing, its offsets added to his place, then `checkCoordinateTrigger_8031a7a`), and 24 ahead read past a check a cell deep (AsterLand's request board, every check in Lan's room: issue #96). Verify: in Lan's room `0:place -16 -12 7`, a step up and A, BN6's line on the pajamas. |

## Healing SubChips

Checked on 21 December 2026 against the Gregar USA image identified
above, using the shop layout in the table. Read the row counts of
`SHOP_DEALER` and `SHOP_SUBS_HOME` in `BN6_SHOP_DESCS`. Both have eight
slots. Repeat `find_item` in `src/layer/shop.c` by walking
`BN6_SHOP_INIT` in steps of `BN6_SHOP_ENTRY` up to the start of
`SHOP_ORDER`. Take the first item of each kind below.

| Item | Stock byte | Price in hundreds of zenny |
| --- | ---: | ---: |
| `SUB_MINI_ENERGY` | 255 | 1 |
| `SUB_FULL_ENERGY` | 255 | 10 |

The first `0x84` row, LocEnemy, also has stock 255 and costs 70 hundreds.
Endless never offered it. [The PET](pet-and-second-screen.md#healing-subchips)
uses that slot for Heal50%. Both sellers replace the three rows' prices
and stock in `add_sub`. One purchase empties the remaining heal rows.
While max HP is 100 or lower, byte 5 holds the half heal's unsold stock,
as it does for a capped HPMemory. A sale clears this byte too.
The [shop rules](../game/economy/subchips.md) leave carry limits alone.
