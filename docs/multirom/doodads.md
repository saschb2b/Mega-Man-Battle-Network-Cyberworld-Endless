---
type: Status
title: "Doodads nobody has stood yet"
description: "The audit of 23 December 2026: every map object of BN6 Gregar, BN5 and BN4 looked at, BN6's ten games on the map found among them and all ten seen in the lab, four of them now on a run's layers, and what is left standing in each ROM, what it did there and what it costs to bring."
tags: [multirom, world, status]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T17:33:31Z }
sources:
  - id: brief
    resource: "Owner's request of 23 December 2026 to go through the three required ROMs for doodads a run does not use and what could grow around them"
    author: human:saschb2b
  - id: roms
    resource: "BN6 Cybeast Gregar (USA), BN5 Double Team DS and Team Colonel (USA), BN4 Red Sun and Blue Moon (USA): sprite list 7, the object tables, the spawn lists and the map texts, read by scratch scripts (not in git) and drawn"
    title: "The cartridges"
  - id: lab
    resource: "tools/romlab on the plain BN6 and its records in docs/rom/field-games.md"
    title: "The games played and moved"
  - id: web
    resource: "https://mmhp.net/GameHints/MMBN6.html, https://mmhp.net/GameHints/MMBN5.html, https://tartarus.rpgclassics.com/mmbn4/walkthrough25a.shtml"
    title: "Walkthroughs, for what play looks like where no lab run was made"
---

# Doodads nobody has stood yet

**BN6 has ten small games on its maps, and a run played none of them.**
All ten have been seen in the lab since, six of them played through. Two,
the EvilSpirits and the dark, were started on a device comp that never
had them, by data alone. EraseMan's lookouts now stand on a run's
Undernet, SlashMan's vegetables on its Green, Robot Control's cubes on
its own floors and ElecMan's patrols in its Sky. They need no other
game's ROM. The rest of the haul is props
with a story attached, and three pieces of BN4 and BN5 that deserve
better than a corner.

A doodad here is a map object, a sprite of list 7 in all three games.
BN6 has 161 entries, about 140 of them drawn. A run stands some three
dozen. BN5 has 126, BN4 110. All of them were drawn and looked at, their
places read from each map's spawn list and their purpose from the text
beside them. The [earlier audits](gaps.md) covered chips, Navis, songs
and areas and never this list. What the finds become is a separate
page, [Games for a layer's floor](../game/field-games.md). The owner said
go to it the same day.

**S** is a day or less, **M** a few days, **L** a week or more.

## BN6's own games

Addresses and how each was checked are in
[the ROM's record](../rom/field-games.md).

| Game | What MegaMan does | Its pieces (list 7) | Checked | On a layer |
| --- | --- | --- | --- | --- |
| EvilSpirits, SoulWeapons | Clears a floor of spirits with a handful of strikes: knife, sword, axe, gun, each its own tiles. From behind a hit takes all of a spirit's levels. One left beside him bites | `0x4E` in red, yellow, blue | Played with every weapon, then on comp 8C:4 | **M**. Its data takes any map. Needs walls round each spirit and a field that can be won |
| Judge Tree's law | Never steps back. Floor behind him turns to grass, a step on it is a crime, the exit holds a trial | `0x56` panels, `0x52` gavel, `0x55` and `0x57` officials, `0x59` book, `0x5A` benches, `0x5D` throne | Played through alarm, trial and cell. The count runs on 8C:4, the grass is not drawn there | **M to L**. Needs its own grass and a layout with no forced way back |
| ChargeMan's train | Drives on three tracks, picks up Mr. Progs, goes round boulders or charges and rams them. Four angry passengers end it | `0x47` tram, `0x95` station signs | Played from Central Area 3 to Seaside Area 3 without an angry passenger, and to failure | **M**. A whole scene with its own picture, started by one command. Where it lets MegaMan off needs a change |
| ElecMan's dark | Walks in a circle of light, picks up cyberbatteries, keeps clear of HeelNavis on their rounds. One who walks into him costs a size of light | `0x74` batteries, `0x73` floor switch, BG3's black with a hole | Looked round in Sky Area, a battery picked up. All five sizes of light shown on 8C:4 | **In a run**, [Sky's](../game/field-games.md#lights-out) |
| EraseMan's lookouts | Crosses the Undernet unseen. Each HeelNavi's look is a bracket on the floor. Being seen is a battle, A beside one deletes him | Handler `0x24` round a HeelNavi | Played, seen and deleted | **In a run**, [the Undernet's](../game/field-games.md#the-undernets-lookouts) |
| SlashMan's vegetables | Cuts a carrot, radish or cabbage by six keys against the clock, for grams | `0x5B`, `0x61`, `0x6D` | Played, won and lost | **In a run**, [Green's](../game/field-games.md#greens-kitchen) |
| HeatMan's Kettles | Fights the burning Kettles on Central Area's floor, each after a Yes | `0x4C` | Seen standing, asked. One fought in the engine: only fire heats it up, and it never attacks | **Cut**. A folder without fire can't win it |
| Robot Control Comp | Crosses under fireballs, hides behind steel cubes, reads the embers for where the next comes from | `0x0B` fireballs, `0x0C` cube, `0x10` | Played through one storm, its code read, then every side of it from a cube | **In a run**, [Robot Control's](../game/field-games.md#behind-the-cube) |
| Aquarium Comp | Leads lost FishPrgms to the right tank by hints. A shark in the water carries them off | `0x2F` sharks, `0x35`, `0x45`, `0x46` | One followed, no shark met. Its calls and objects read | **M to L** |
| Mr. Weather Comp | Rides a cloud, gathers seven colours, draws a ring round the typhoon | `0x6C` cloud, `0x6B` arc, `0x69` machines, `0x65` Mr. Weather | Looked round in the rain. The ring is from a walkthrough | **L** |

The Pavilion's comps repeat four of them. The five classes belong to
Gregar. Falzar has five of its own, in a cartridge no run asks for.

**Shown in the lab, not in a run.** The spirits ran in the plain ROM
with a map script of ours written into its memory. No layer was made with
them, and none of the engine's own checks (the exit's lock, saves, random
battles, the shared dive) met them. The four that are in a run did all of
that.

## BN6's props with a story

| Piece | Where BN6 stands it and what it says there | What it is good for |
| --- | --- | --- |
| `0x27`, `0x28`, statues of Gregar and Falzar | Central Area 3 beside the monument that tells the legend, and Undernet 1: "There is an ominous power coming from them..." | A true sign that the beast is near. **S** |
| `0x38`, the cyberspring | Seaside Area 3: "People say this water has the power to get rid of evil." | The one friendly landmark in a haunted chain. **S** |
| `0x39`, `0x3A`, `0x89`, `0x8D` the Cybeasts as spirits, `0x83`, `0x84` their bodies, `0x94`, `0x97` their machine heads | The last chapter's scenes | The Nest, where [Gregar](../game/bosses/super-bosses.md) already waits. **S to M** |
| `0x7E` shogi piece, `0x7F` pink bear, `0x80` two ducks | ACDC Area, as Dex's, Mayl's and Yai's favourites | [By the Ducks](../game/by-the-ducks.md) talks about them and cannot show them on the Net. **S** |
| `0x95` orange station signs | Four areas | A stop someone could wait at. **S** |
| `0x8F` six blue obelisks | Graveyard 1 | Six of anything, once [the RV six](bn6-gaps.md) have a home. **S** |
| `0x9C` violet portal with runes | Undernet Zero and the Graveyard | Close to [the purple vortex](../research/sources.md#the-purple-vortex-at-the-edge-of-a-platform) the owner keeps off layers. Left alone |
| `0x73` floor switch | ElecMan's dark, three on each of its maps. Stood on, it puts the lights on, and stepped off, out again | **In a run**, with the dark |
| `0x26` skull panel | The last room of each story comp | Marks a boss's floor. **S** |
| `0x8C` laser fence, `0x90` ice, `0x91` gust, `0x41` spout, `0x58` fires | Barriers of the real world and the Expo | Need a reason to open. [Eight locks](../game/core-loop.md#what-has-grown-that-should-not-have) are enough |

## BN5's

| Piece | What it did | Verdict |
| --- | --- | --- |
| VisionBurst (`0x45`) | A step through the shimmer into ACDC Town of years ago. In one house "There are actually 2 babies crying". Next door the ground where Yai's family will build. The old SciLab | The best story in the three ROMs. **M to L**, the past towns are BN5 maps no run loads |
| VacuProg and cyber clouds (`0x2C`) | Sucks up clouds until full: white 1, grey 3, thunder 5, gold 1 and something hidden | A small tank and a big fog. **M**, BN5's code to read first |
| Voice doors in the last areas | "Show your power!" A door that asks for forty MegaFrags, for MegaMan at his last HP, for the darkness in him | One of the four, the last HP, is a dare worth stealing. **M** |
| Gargoyle Castle's traps (`0x55` spears, `0x56` ceiling, `0x57` mines) with their ninja programs | A tail of up to three helpers whose order must match the traps ahead | A friend's job rather than a layer. **M to L** |
| Wisps (`0x5B`), red spirit (`0x67`, `0x73`, `0x74`), golden dragon (`0x5E`) | The last areas | Looks. **S** each |
| Rock smashing, conveyors with a StopKey, the Ship's oxygen | Errands that add a walk | Left out. Pace is the first complaint |

## BN4's

| Piece | What it did | Verdict |
| --- | --- | --- |
| **The Mirror of the Heart** (`0x69`), the community's Mirror of Truth | A black mirror framed in ice, deep in the Undernet. It reads a Soul in MegaMan's heart (twelve lines, six a version) and asks "Will you confront the darkness?" Yes is a fight. No is "That too is one way to live!" | The second best story, and small. **S to M**, its fight can be [BN5's DarkMegaMan](navis.md), who runs in BN6's engine |
| CyberTorches (`0x5A`, `0x58`) and CyberSnowmen (`0x59`) | A riddle names a chip by the shape of its fire, "Raise a wall of flame!", and the chip lights the torch | Asks what a fan knows by heart. Collides with "no more kinds of locks". **M** |
| ShadeMan's coffin (`0x60`), sun dishes (`0x5F`, `0x66`) | "The lid's closed, but you can sense a huge power within". The dishes are Django's | The coffin is ours to use at a ShadeMan fight. **S**. The dishes come with Konami's hero, the owner's call |
| Higsby's crates (`0x3D`) | Ten labels in a warehouse, from "Unsold Chips" to someone's diary | Read the labels, open one. **S to M** |
| Bombs (`0x0E`, `0x0F`), junk piles (`0x44`), bones in a row for buried keys | Clear them, dig them up. Chaud says which bone by counting | The hint by landmark is good, the digging is a chore |
| Boulders (`0x47`), planets (`0x2B`), laser posts (`0x34`), turning mirrors (`0x68`) | Scenery, or not found in any spawn list (`0x68`) | Looks |

## What it costs to stand one

- **BN6's own** need no slot and no import. A layer lists its compressed
  sprites, at most 12 of them in 0x8800 bytes, and holds 56 map objects
  and 16 NPCs at a time. The object ids are full. A new prop stands as an
  NPC with the script command that picks its sprite, as today's do.
- **An import** needs one of Gregar's eleven empty list-7 numbers, and all
  eleven are taken ([the venue's took two of the last three](../rom/bn4.md)).
  Two imports that never share a layer can share a number. Growing the
  list is the other way.
- **BN4's sprites** are the same in both versions. 26 of those worth
  having were compared in Red Sun and Blue Moon, byte for byte.
- **BN5's sprites** have to be on [the DS card](../rom/bn5-ds.md). It
  keeps each in a file of its own, some packed again. All of those named
  here unpack to Team Colonel's bytes. Each needs its range added to the
  engine's view of the card.
- Unpacked sizes: the mirror 11,380 bytes, the coffin 3,288, a torch 880,
  VisionBurst's shimmer 3,276, a cyber cloud 4,112.

## What was not checked

The text dump behind the quotes is incomplete. The train's own lines are
missing from it, so a line not found there proves nothing. Handler
`0x0B` and the purposes of `0x6D` and `0x26` were not followed. Nothing was read in the Japanese cartridges.
