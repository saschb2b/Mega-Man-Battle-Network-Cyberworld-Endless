---
type: ROM Map
title: "The games BN6 plays on the map"
description: "Addresses of BN6's games on the overworld (`src/emu/bn6_field_games.h`): the EvilSpirits and SoulWeapons, the Judge Tree's law, ChargeMan's train, ElecMan's dark, EraseMan's lookouts and SlashMan's vegetables, with which of them ran on a device comp's floor."
tags: [rom]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T09:00:00Z }
sources:
  - id: rom
    resource: "Mega Man Battle Network 6: Cybeast Gregar (USA), SHA-1 89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6, disassembled and played in tools/romlab"
    title: "The player's BN6 ROM"
  - id: bn6f
    resource: "https://github.com/dism-exe/bn6f (its map script commands, `include/bytecode/map_script.inc`; Falzar's own classes are other games)"
    title: "bn6f, the Cybeast Falzar disassembly"
---

# The games BN6 plays on the map

Nothing in a run uses these yet. [Doodads nobody has stood yet](../multirom/doodads.md)
says which of the three ROMs' pieces are free and [Games for a layer's floor](../game/field-games.md)
what these six could become.

A map of the internet has two scripts, one run on entering and one run
every frame. `BN6_MAP_SCRIPTS` (`0x08034670`) holds a pair of pointers a
map group from `0x80`, each to a list of a pointer a map. A field game is
two of their commands. `BN6_MS_CALL` (`0x25`) calls its setup from the
first script and its check from the second. `BN6_MS_CUTSCENE` (`0x26`)
starts a scene. `BN6_MS_INIT_EFFECT` (`0x38`, [the town's snow](net-maps.md))
arms the map's one effect. The script a map runs every frame is picked up
as the map is entered. A change to its pointer needs a new entry.

| Data | Offset | How it was found / verified |
| --- | --- | --- |
| EvilSpirits, what starts them (`src/emu/bn6_field_games.h`) | `0x08143A39` (`BN6_SPIRITS_ENTER`), `0x08143B41` (`BN6_SPIRITS_CHECK`), `0x08143C20` (`BN6_SPIRITS_MAPS`), `0x08143834` (`BN6_SPIRITS_LISTS`), `0x08143CC4` (`BN6_SPIRITS_COUNTS`); event flags `0x07F0` (`BN6_FLAG_SPIRITS_UP`), `0x0750` (`BN6_FLAG_SPIRIT_GONE`), `0x0740` (`BN6_FLAG_SPIRITS_NEW`) | The setup looks its map up among eight pairs of group and number (Central Area 1 to 3, Seaside Area 1 to 3, the Underground's two). It stands an object of handler `0x0F` (list 7's `0x4E`) for each entry whose flag is clear, starts song `0x21`, changes the floor's palette before the Underground and writes the talk L gives (`0x08143B38`, a byte a floor). Both calls stand 11 times each in the ROM's map scripts. **On another map**: in romlab give device comp `8C:4` two scripts of ours that make the calls and then jump to its own, write `8C 04` over the first pair, four spirits over the first list and 4 over its count, set `0x07F0` and `0x0740`, enter. The comp takes the haunted colours, the four stand on their tiles and an axe strike on three of them plays through. The walls that hold MegaMan off a spirit are the floor's own (value `0x80` + `0x10` + the spirit's place, off by event `0x1650` + the same), so the comp had none. |
| SoulWeapons: strikes, reach, bites | `0x081437BC` (`BN6_SPIRITS_USES`), `0x08143F54` (`BN6_SPIRITS_KNIFE`), `0x08143F64` (`BN6_SPIRITS_SWORD`), `0x08143F7C` (`BN6_SPIRITS_AXE`), `0x08143F9C` (`BN6_SPIRITS_GUN`), `0x08143748` (`BN6_SPIRITS_BITE`); RAM `0x02000780` (`BN6_SPIRITS_STATE`, its `BN6_SPIRITS_WEAPON`, `BN6_SPIRITS_LEFT`, `BN6_SPIRITS_USES_LEFT`, `BN6_SPIRITS_AIMED`), `0x02006670` (`BN6_SPIRITS_NOW`) | A opens the aim on the knife. DOWN and UP change the weapon, A strikes after a Yes, B leaves. Played on Central Area 1 with each weapon and read back from `BN6_SPIRITS_NOW`: a strike takes one level off each spirit it covers and all of them off one struck from behind. Afterwards each spirit still beside MegaMan (four sides) flashes white and takes HP by its level, 100 to 90 for a red one. The keys do nothing for the aim's first 80 frames. Strikes by floor, knife, sword, axe, gun: 2 2 1 1, 2 2 4 1, 3 4 4 2, 4 4 3 3, 3 3 3 3, 3 5 4 3, 4 6 4 6, 3 4 5 3. Tiles they cover against the spirits' levels together: 10 and 10, 19 and 15, 25 and 21, 24 and 26, 21 and 28, 28 and 32, 34 and 45, 29 and 40. |
| The Judge Tree's law | `0x0808E011` (`BN6_LAW_ENTER`), `0x0808E07D` (`BN6_LAW_RETURN`), `0x0808E0B5` (`BN6_LAW_CHECK`); RAM `0x02000B40` (`BN6_LAW_STATE`, its `BN6_LAW_STEP`, `BN6_LAW_CRIMES`, `BN6_LAW_GRASS`) | The Judge Tree Comp's three rooms and the Pavilion's. A tile is lawful by its floor attribute, `0xC0` to `0xCC` in coordinate section 3. Stepped off, its bit is set and its picture turns to grass (from `0x086158AC`). A step on grass counts a crime. The panels (list 7's `0x56`, handler `0x10`) open the doors. Played in the second room: one step back, the alarm, the gavel (`0x52`, handler `0x11`), the trial with the count read out, HP 100 to 1 and the cell. On `8C:4` with a few cells given the attribute the count and the alarm run and no grass is drawn, the picture's place coming from a table a room. |
| ChargeMan's train | cutscenes `0x080940F4` (`BN6_TRAIN_UNDERNET`), `0x08094298` (`BN6_TRAIN_SKY`), `0x0809443C` (`BN6_TRAIN_CENTRAL`), `0x08094684` (`BN6_TRAIN_FAILED`); arrivals `0x080941CC` and `0x08094370`; station signs list 7's `0x95` | Each departure's scene stands once in the map scripts of 95:2, 94:1 and 90:2 behind two flags (`0x0C84` on). Set them and enter. The scene boards the passengers, runs the whole ride and lets MegaMan off under the sign at the other end, Central Area 3's at Seaside Area 3's beside the cyberspring. Three tracks, UP and DOWN (`0x02011816`, `BN6_TRAIN_TRACK`, 0 to 2, the middle one at the start). Mr. Progs wait on them, boulders and Mettaurs are in the way. One left behind or a boulder struck angers a passenger, one of four faces turning red, counted at `0x02011817` (`BN6_TRAIN_ANGRY`). The fourth stops the ride ("What kind of driving was that!?") and begins it again. A held charges the engine, sparks first and then a pink glow. After 80 frames it is full, after 79 it is not. Let go, the engine runs red and for about 60 frames goes through a boulder with nobody angry. The wall across all three tracks before the GOAL costs a passenger without it and none with it let go 0 to 58 frames before. Driven with the keys alone, seven charges among them, START to GOAL took about 2,300 frames, 38 seconds, and all four faces were green. The tram (list 7's `0x47`) is handler `0x0C`. |
| ElecMan's dark | `0x08144BE1` (`BN6_BLACKOUT_ENTER`), `0x08144CC1` (`BN6_BLACKOUT_CHECK`), `0x0804DAE5` (`BN6_BLACKOUT_FRAME`), `0x0804DB01` (`BN6_BLACKOUT_END`), `0x0814484C` (`BN6_BLACKOUT_BATTERIES`), `0x0814485C` (`BN6_BLACKOUT_PATROLS`); RAM `0x02001018` (`BN6_BLACKOUT_LIGHT`) | Sky Area 1 and 2 at story step `0x49` with event `0x0B01` set. The dark is the map's effect, BG3 black with a round hole (its five maps from `0x0804DB88`), and `BN6_BLACKOUT_LIGHT` picks the hole's size. `0x08144FBC` lowers it as the class goes on. The cyberbatteries are list 7's `0x74` (handler `0x22`), the patrols handler `0x21`. A at a battery gave MegaMan no answer, so it may be ElecMan's to charge (assumed). **On another map**: `38 E5 DA 04 08 01 DB 04 08 00 00 00 00` in `8C:4`'s enter script darkens the comp, and writing 1 to 5 to `BN6_BLACKOUT_LIGHT` shows each size within ten frames. |
| EraseMan's lookouts | `0x0814579D` (`BN6_GAZE_ENTER`), `0x0814585D` (`BN6_GAZE_CHECK`), `0x081458F1` (`BN6_GAZE_SEEN`), map-object handler `0x24` (`BN6_GAZE_OBJECT`, at `0x080AAEEC`) | Undernet 1 and 2 at story step `0x54` with event `0x0D01` set. Each HeelNavi moves a blue bracket over the tiles round him. Standing under one turns it yellow and starts his words ("HEY!! WHO THE HECK'S OVER THERE!?"), then an ordinary virus battle (seen: Armadil2 twice and BigHat3 on Undernet 1). MegaMan's A beside one does nothing. Deleting one from outside his view, the class' purpose, was not played and may be EraseMan's to do (assumed). |
| SlashMan's vegetables | `0x08144415` (`BN6_COOK_ENTER`), `0x0814433C` (`BN6_COOK_PLACES`), `0x08144354` (`BN6_COOK_TIMES`) | Green Area 1 and 2 and the comp 8C:10 at story step `0x34` with event `0x0991` set and `0x0990` clear. List 7's `0x5B` by handler `0x15`. A in front of one starts it. Six keys stand on a band, arrows, A and B, new each time. Each right key takes 5 g. A wrong one loses that cut. The clock starts from 300, 240 or 180 frames by map. All six right with 159 of 240 left gave 10 g more ("GREAT FOOD!"), and the two counts under the first (120 and 60 there) may be the bonus's limits (assumed). When the clock runs out the vegetable has spoiled. Green Area 1 asks for 120 g over its four. Played both ways. |

HeatMan's class fights Kettles that stand on Central Area's floor
(list 7's `0x4C`, "There's a Kettle burning for a fight!"). Their script
was read in the text alone. The other story comps' games
(Robot Control's fireballs, the Aquarium's lost fish, Mr. Weather's
rainbow) are listed with their pieces in
[the audit](../multirom/doodads.md#bn6s-own-games).

The addresses are the USA cartridge's. They were not read against
[the Japanese one](japan.md), whose file was not at hand.
