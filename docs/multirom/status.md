---
type: Status
title: "Status"
description: "Checklist of what BN5's ROM brings a run: done, its areas dressing BN6's, music, bystanders, battles, chips, Navis and Souls in BN6's engine, the 3DS; open, its towns and Falzar; and BN4 Red Sun or Blue Moon, offered to players, its five net areas dressing BN6's in runs since 5 November 2026 and nine of its Navis guarding them."
tags: [multirom, bn5]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T01:30:00Z }
---

# Status

## Checking a complete set

Run `--headless --launcher off --rom-dir DIR --rom-content -` on a
developer build. With Gregar, Double Team DS and Red Sun on 20 December
2026 the check learned 61 kits (19, 15 and 27). It read all 42
imported maps' backdrops and animations, installed 29 distinct
imported battle backgrounds and checked the four special stages.
All 25 registered BN5 and 17 BN4 virus families loaded, including
two BN4 summon families. The Navi installers covered 22 and 19 entries.

The chip check loads all 315 BN5 and 193 BN4 registry rows. The
[BN4 catalogue](bn4-chips.md) has 139 ordinary rows of its own. The
other 54 cover 27 dark chips, 19 advances, three Lab orders, one
NetBattle loan and four source-only controls. Zero rows are pending.

All 111 Jukebox entries produced sound (37, 40 and 34). The same
playback check covered 361 Gregar, 289 Double Team DS and 357 Red Sun
effects. The assigned mixes matched for 300 frames each, covering
11 DS themes, ten BN4 themes, the tournament song, 37 DS effects
and 92 BN4 effects. Four of the DS effect assignments are tested
separately from the normal installation. The developer sound test
also played all 242 DS voice calls and one stereo stream on demand.
The report lists each pending chip by source id so changes to the
[chip registry](chip-registry.md) can be checked in a running build.

## Cartridge census and generated layers

Build the host and point `tools/rom_census.py` at an uncompressed US
set. The tool checks all three digests and uses the game's C loader
for the DS view and Blue Moon conversion. If both BN4 versions are
present, Red Sun wins. Choose a directory with only Blue Moon as BN4
to check it separately. The December measurement used Red Sun.

```sh
CI=1 python3 tools/cw.py build host
python3 tools/rom_census.py --runs 512 --bn4-baseline '948cc1901^'
```

The default is 16 runs. `--first 173 --runs 1` repeats the cycle containing
the [tile map regression](../world/level-design/generator.md). The optional
baseline is a git revision before the BN4 batch. The local files
under `.build/census/` are `report.md`, `chips.csv`, the actor, map, audio and layer CSV files, and `census.json`.
They carry IDs and measures only. The CSV includes the first seed, depth
and area for each observed channel. The JSON includes every sampled
layer, the actor and map joins, [audio](../rom/bn5-ds.md) assignments,
[animation](../rom/graphics.md) references and physical coverage.

The chip tables comprise 411 Gregar, 424 DS and 389 Red Sun records.
Every row counts, including the sentinel, reused IDs, pseudo-chips,
blank slots and advances. The ordinary catalogues contain 247, 249
and 251 run IDs respectively. The union of the two older catalogues
contains 387. Shared IDs can appear through more than one game. Until
24 December 2026 the two held 269 and 255, 407 together. BN5's 19 DS
chips and BlakWing left the finds that day
([Dark victories](../game/meta/darkchips.md#dark-victories)).

Of the former 82 pending BN4 records, 55 enter ordinary catalogues,
17 are dark-power Navi prizes and two enter the flame. Three are
Real-Op orders in the Battle Lab, one is a NetBattle loan and four
are deliberately excluded. There are ten BN4 flame offers in all.
The catalogue check tests that restricted records stay out. A PA
result paired by name does not assert that every recipe is obtainable
with a particular folder.

The director builds the first 19 depths of each seeded cycle with
the default extras, without simulating player inventory or choices.
The trace reads the installed Mystery Data and only a dealer with
a script, the flame, the first encounter and the guardian. It counts
a placement before pickup or purchase. Older Nets lets the ordinary
pool picker draw half its eligible rolls from the area's game on
older ground, or the combined catalogue in the deep. This percentage
does not apply to every reward or every dealer slot.

With the new rewards installed, 50 complete cycles (indices 0–47,
117 and 199) gave 950 layers and 521 ordinary IDs. Replaying a further
71 individual seed and depth pairs through the same director filled
the gaps. Across the 1,021 distinct layers all 544 eligible IDs appeared,
520 in Mystery Data and 453 in shops, and all 51 ordinary area kits
appeared. The extra layers were chosen to find missing IDs and areas.
Use the full cycles for frequency estimates. That was on 20 December
2026. 524 IDs are eligible without the 20 that left on the 24th, and the
cycles 0–47 alone showed 508 of them.

| Find | Run ID | Seed | Depth | `--first` with `--runs 1` |
| --- | ---: | ---: | ---: | ---: |
| Otenko | 767 | 3960426772 | 19 | 44 |
| GunDelEX | 942 | 3961004859 | 13 | 117 |
| LeaderR | 765 | 3960228797 | 14 | 19 |
| OmegaRkt | 764 | 3961654217 | 14 | 199 |
| ChaosL | 766 | 3960181283 | 17 | 13 |

All five were in Mystery Data. Seed 3960276311 (index 25) gave
[ToyRobo Comp](../world/level-design/identity.md#bn4-maps-in-an-act)
on depths 7–9 without an area override. Its imported index 21
is area 40 in the trace, after Gregar's 19. For the other sightings,
repeat the 50 cycles above and include indices 48, 51, 52, 65, 66,
69, 73, 75, 82, 106, 107, 119, 120, 141, 189, 210, 212, 223, 251,
362, 368, 456, 490 and 506. Compare the union of IDs and area kits.
A full cycle for each includes additional layers.

Before the five additional DS rewards and the new BN4 families,
the December sweep built 9,728 ordinary layers (512 cycles). All
539 distinct ordinary IDs appeared. Of the 55 newly eligible BN4 chips,
55 appeared in Mystery Data (891 placements) and 54 in dealer stocks
(564 entries). JunkMnSP was seen only in Mystery Data. Blizzard (run
ID 635) was in stock at seed 3960141688, depth 3, and in Mystery Data
at seed 3960189202, depth 2. First encounters covered 60 of 65 engine
virus families, including all nine ordinary BN4 families. Guardians
included 42 identities. Every one of the ten BN4 flame offers occurred.
These are measures of seeded placements, independent of how often
players reach, buy or use them.

The 61 kits divide into 51 ordinary, Undernet Zero on the secret
route and nine Liberation boards. Across the two GBA cartridges and
the DS view, 251 maps decode. The kits use 99 floor donors, 22 of 22
Net tile sets, 61 of 61 Net backdrop records and 50 of 54 populated
battle background IDs. Duo and the tournaments use the remaining
four. Of 338 distinct scripts across the map and battle tables,
240 are referenced by kits. There are 67 real-world scripts.
A donor need not lead a layer. Home and town uses are tracked separately.

The 1,106 actor IDs include repeats and player forms. Spidy, Boomer,
Dharma, Weather, Moloko and Gaia now have [battle recipes](families.md)
for all six grades and enter generated encounters. BN5 record 377
and BN4 records 196, 200 and 204 have no independent Navi recipes.
Source lists and translated battles have separate counts.

The physical scan accounts for all 4,478 DS file slots, even the 425
outside the named index. It measures overlaps with loader reads after
merging repeated spans. The two GBA scans examine every aligned word
against the symbol index. Pointer candidates can be unrelated numbers
or code addresses. The final sprite list has an inferred end. Missing
headers in the prepared view need not be missing from the cartridge.
The census covers identified tables. It cannot certify that every
graphic, branch of a script or undocumented data block has been found.

## Checklist

- [x] [Double Team DS](../rom/bn5-ds.md) is the sole BN5 source, the USA
  cartridge or Twin Leaders (Japan).
  Both teams contribute guardians, Souls, portraits and Navi chips.
  Its songs play on [the DS's own sound driver](../rom/ds-sound.md), and so
  do [the effects](music.md#the-sound-effects) assigned to BN5's imported
  attacks.
  One picture shared by three chips differs from the GBA reference.
- [x] BN5's map and coordinate
  tables, its maps drawn through the engine's map reader (`--atlas
  DIR:x0`: ACDC Town, Lan's room, the harbour, the net areas from 0x80).
- [x] One of its net areas drawn in the game: ACDC Area 1 (0x90:0), its
  cyan platforms and green walkways learned, its tile set and palette in
  BN6's free space, taking over Central Area 1 and laid out as Central
  Area (`--net-biome x0`; `--atlas DIR:a0:SEEDS` draws its layers).
- [x] Its ACDC Area in runs. With Older nets enabled, the seed chooses
  its dress for Central Area. The act card, MegaMan, L and the PET use
  the chosen name. All three cartridges are checked before a run starts.
- [x] End Area (7-9, dressing Seaside Area) and Nebula Area (13-14, the
  Graveyard, under Green Area's map: the Graveyard's group sets its own
  palette), each tuned over the atlas's layers (`--atlas DIR:aN:3`);
  Nebula Area's floors told by shape among its hues, its cobbles turning
  purple and teal stone by stone.
- [x] Its net maps' backdrops and animations: each dressed area's layers
  stand on its learned map's own backdrop, scrolled as in BN5, with that
  map's tile animation and colour cycles (ACDC Area's blinking diamonds,
  End Area's red field of diamonds, Nebula Area's flickering static and
  pulsing emblems), where they stood on the BN6 map's backdrop with its
  cycles running over BN5's colours (`xbackdrop_map`, [ROM data](../rom/overview.md)).
- [x] SciLab (maps 4-6) dresses Sky Area, with Sky's layouts as they
  are: its maps hold no platform bigger than a 3 x 3 octagon hub with
  ears at its corners, and Sky's rooms drawn in its tiles met their pale
  middles with no frame, so every room up to 64 panels and the guardian's
  arena are drawn in its hubs' look (`pad_rooms`): their rims and ears
  frame them. Sky's octagon rooms come out as twin-hub outlines; a big
  room of an odd shape can keep a rim line inside it.
- [x] Oran Area (2-3) dresses Green Area: orange octagon hubs and olive
  circuits, told by shape. Its first map's raised cream platforms and
  green walkways are drawn in other colour banks of the same ramps, so
  their tiles are read as the hubs' and circuits' banks (`recolour`);
  off its hubs, its brown planks and its arrow panels lend no tiles
  (`SKIP_OFF_PADS`): one walkway look. Its rooms are drawn as its hubs,
  as SciLab's are.
- [x] Its Undernet (10-12) dresses the Undernet: mauve stone plates with
  lava at their corners on cobbled paths, told by shape; its raised
  courts' pale stone and purple slime read as the plates' bank; its
  plates' purple cross its emblem; BN6's statue and braziers stand on it,
  which the number doors count. Named the Undernet, as BN6's is.
  Over the atlas's layers (`--atlas DIR:aN:3`: 3 seeds a layout and the
  guardian's layers; `build.py tiles` lists them too), seams per 100
  panels:
  ACDC Area 132, SciLab 126 (192 before, held), End Area 172, Oran Area
  168 (480 to 500 as first tuned), the Undernet 167 (310 to 440),
  Nebula Area 205.
- [x] Its arrow lanes: BN5's maps mark their arrow panels as BN6's do
  (section-3 values 0x48-0x4F), so its areas learn them as BN6's
  (`learn_arrows`, `LAYER_MAKE` 113) and lay [arrow lanes](../world/level-design/arrow-lanes.md)
  in their own art where the act's plan has one: SciLab's, the Undernet's
  every way, End Area's and Oran Area's three, Nebula Area's three (none
  found room over 22 seeds at depth 2); ACDC Area's maps have none
  ([BN5's maps, songs, text and objects](../rom/bn5-world.md), Its arrow
  panels and ramps).
- [ ] A dressed layer laid out as the BN6 area's own would be, the rest of
  the kit: the layer generator takes the kit of the area it draws in
  (`netmap_kit`: stairs, arrow lanes, the teleports' gem, the Net
  Dealer's counter, scenery). BN5's ramps are four panels long, under a
  panel wide and 64 units high where BN6's stairs are two panels by two
  (`stairs_learn` takes no other), so its areas have no raised rooms until
  the generator lays a ramp of that shape; the gem is BN6's tile and BN5's
  warp lists were not read for a teleport, nor its maps for a counter, so
  none of those yet.
- [x] Its areas' themes, from its own map-music lists: ACDC Area, Oran
  Area, SciLab and End Area its net theme (song 0x13), its Undernet and
  Nebula Area its Undernet's (0x14). Every chapter's list was read (22
  December 2026): they name no other song for any
  of its net areas. 0x13 plays in ACDC Area, Oran Area, SciLab and End
  Area (groups 0x90-0x93, each from the chapter that opens it), the
  maps of theirs group 0x86 holds (ACDC Area 3, Oran Area 3, SciLab 3,
  End Area 2 and 5), its homepages and its object comps, 0x14 in the
  Undernet and Nebula Area, and each scenario comp has its own (0x10,
  0x11, 0x20, 0x21, 0x12: groups 0x80-0x84). Double Team DS's own lists
  say the same. The rest of its music its scripts and
  code start, every one traced ([BN5's maps, songs, text and objects](../rom/bn5-world.md), Where BN5 plays its
  songs); three of them play in a run where BN5 plays them (BN5's music in
  a run, below).
- [x] Its battle music: its random battles' theme and its bosses' (songs
  0x15 and 0x16, named in its battle records as BN6's are), copied after
  its areas' themes and named in the records of battles on its areas'
  layers, guardians and ProtoMan's netbattle with the boss theme.
- [x] Its battle backgrounds: each area's own (ACDC Area's, Oran Area's,
  SciLab's, End Area's, its Undernet's, Nebula Area's), its record,
  tiles, map, palette and animations copied after BN6's 22 backgrounds,
  in copies of BN6's tables the game's loader is pointed at
  (`src/gfx/xbackdrop.c`), for every battle fought there: its random
  battles, its guardian, ProtoMan's netbattle.
- [ ] Its towns' music. Its lists name ACDC Town's (group 0x00): the
  town 0x03, its houses (maps 1-6) 0x04, Higsby's (map 7) 0x05;
  SciLab's (group 0x01) five maps 0x05; in one story state (its third
  list) 0x0C throughout both. Its other real-world
  groups (0x02-0x05, among them the beach and the old mine, 0x02,
  and Nebula's base, 0x05, seen in romlab) are in no list, and entering one stops the music
  (romlab: the BGM's player paused); their maps' scripts start only their
  scenes' songs. Each of its music songs (0x01-0x24, 0x0A empty) is one
  xsong.c can copy (sequences of 368 to 8324 bytes, no MEMACC, all on
  voice group `0x081547A8`); waiting on a town of its own for the run.
- [x] Its bystanders on its areas' layers: its purple HeelNavi, sprite
  and face, copied into BN6's free space and listed at a number Gregar
  leaves empty in both (`src/layer/xnavi.c`, [ROM data](../rom/overview.md)); it stands,
  turns and speaks as BN6's own bystanders do. On ACDC Area's and End
  Area's layers its orange Navi takes turns with it (`xnavi2`), as both
  stand in those areas in BN5 (Nebula Area's are HeelNavis alone). Its
  Net Dealers are its green NormalNavi, the art of BN6's own Net Dealer
  already (and in Nebula Area a HeelNavi, left out so the dealer stands
  apart from the bystanders); its Mr. Progs are BN6's. Three free numbers
  are left.
- [x] Its map objects in the place of BN6's on its areas' layers
  (`NetAreaDef.xlooks`, `src/layer/xnavi.c`, [ROM data](../rom/overview.md)): its
  Security Cube, the green cube with X eyes that bars the way to a
  friend's homepage in its ACDC Area until MegaMan has that friend's
  P-Code, stands for the security cubes of ACDC Area's and End Area's
  layers (`blockers.c`), and opens as BN5's does; it asks what BN6's
  asks there, a P-Code or a toll. Its wall of dark flames, which bars
  Nebula Area 6 until its flames of darkness' Navis are beaten, stands
  for the pillar of flames on Nebula Area's layers, across the walkway
  either way, and burns out when HeatMan's or ChargeMan's Cross clears
  it. The purple vortex at the [shared dive](../online/shared-dive.md)
  entrance comes from the same game. Its [door flags](../research/sources.md)
  explain why generated floors leave it off their edges. The Security
  Cube, wall and vortex each have a list-7 number Gregar leaves empty.
  The barrier with a skull is BN6's cyberbarrier's own sprite.
- [ ] Its towns. Its real world is groups 0x00-0x05: ACDC Town (0x00:0,
  132 x 72 tiles of 256 colours: Lan's, Mayl's and Dex's houses,
  Higsby's shop, the park with the squirrel statue, the school), Oran
  Isle (0x02:0, beach, mine and dock), the harbour (0x03:0, a raised
  quay and the ship), a castle town on stone terraces (0x04:0) and a
  base's room (0x05:0). ACDC Town is the place BN6's own ACDC Town style
  already is (BN6's prologue map, [The overworld](../world/overworld.md)). Its version would
  take: its tile set and 256 colours copied into a free range of their
  own (the town is built while the first layer's tiles may be another
  game's, at `XGFX_AT`), BN6's interface colours (208-255) kept; the map
  copied whole with its own walls and heights, as Seaside Town is (to be
  cut and stretched, its materials need a colour table of their own);
  its jack-in points, where Lan steps out and the checks' lines for its
  buildings. Oran Isle, the harbour and the castle town would come as
  Seaside and Green Town do, copied whole.
- [x] Its random battles in the areas it dresses: in its own engine on a
  second core at first ([Guest battles](guest-battles.md)), in BN6's engine since D1
  (One net: native territories); the second core left runs in the last
  round, the differential's reference alone.
- [x] Its viruses and BN6's meet: a family of another net comes as an
  act's signature or its partner, in battles built for it
  ([Encounter groups](../game/progression/encounter-groups.md), on since
  12 November 2026). Before that, from act 2 one battle in four took a
  visitor of the other net, and the deep's acts drew on both nets' late
  areas (One net: D1).
- [x] Its chips in runs: half the finds and stock on its areas and in the
  deep, its viruses' own rewards, the Library's count and the second
  screen's list (One net: D1).
- [x] Its guardians, in BN6's engine: KnightMan, ShadowMan, TomahawkMan,
  NumberMan, ToadMan and Colonel guard the acts of the areas BN5 sets
  them in, in half the runs, and share the deep's acts with BN6's Navis
  by band (One net, the last round; [Guardians and super bosses](../game/bosses/overview.md)).
- [x] Their Souls: beaten, each gives his for every battle of the run,
  UNITE on BN6's Custom screen by BN5's rule (Transplanted Souls;
  [The meta layer](../game/meta/overview.md)).
- [x] Its DarkChips in runs: all twelve kinds one chip each, BN5's flame
  on its acts, one price in either net (One net, the last round).
- [x] Its chips in BN6's own chip tables ([The chip registry](chip-registry.md)):
  315 source rows, 128 shared, 158 with active records or code
  and 29 with special handling. Only eligible chips enter the pools.
- [x] Its chips judged against BN5's own ([The chips' code](chips-code.md)): each
  used in both games and compared frame by frame; BN6's own and eight of
  C1's twelve the same as BN5's, DrilArm1-3 and Z Saver BN5's own code
  since (decided).
- [x] No BN5 registry row awaits a move. See [the chips' code](chips-code.md)
  for what each family uses and how its effects were tested.
- [x] Its Navis in BN6's own engine ([Transplanted Navis](navis.md)): Team
  Colonel's six and the Dark Soul moved, each proved against BN5's
  battle frame by frame (ToadMan's SP with BN5's sea's submerge, made
  again in BN6's engine; the Dark Soul with BN5's chip AI, its lists
  empty in BN6 for want of BN5's record of the chips MegaMan uses);
  fought where a battle names their ids, and as the run's guardians
  since the last round.
- [x] On the New 3DS and PSP the game keeps one area's learned map
  at a time. See [the 3DS heap](../engine/emulation/3ds-memory.md)
  and [the PSP measurements](../engine/emulation/psp-and-ds.md).
- [x] Battle Network 4: Red Sun: offered to players on every platform
  since 5 November 2026 ([Battle Network 4 in a run](bn4.md), Turned on,
  whole; [How it is built](how-it-is-built.md), Platforms). In 0.21.0:
  its areas in runs (below), its moved families in the acts' encounter
  groups, nine of its Navis guarding its areas and twelve in the
  tournament, [chips and Program Advances](bn4-chips.md), and 34 songs
  in the Jukebox.
- [x] All 19 BN4 advances have recipes. The Lab and NetBattle cards
  stay in their own modes. The [flame](../game/meta/darkchips.md) on
  a BN4 area offers its own dark chips.
- [x] [BN4 Blue Moon (USA)](../rom/bn4.md#blue-moon) fills the same slot as
  Red Sun with the same content and drops.
- [x] [The Japanese cartridges](../rom/japan.md) of all three games fill the
  slots in any mix: Rockman EXE 6 Gregar, EXE 5 DS Twin Leaders, EXE 4 Red
  Sun and Blue Moon. A seed's run is the same one. Their own text is
  Japanese, the engine's own lines are not translated yet.
- [ ] BN6 Falzar.

## BN4 Red Sun's areas

The [current roster](../world/level-design/identity.md) has 27 Red Sun kits.
The original five large areas dressed BN6's as BN5's do, held out of runs
(`NetAreaDef.held`) until the owner admitted all five at once on 5
November 2026 (over the walk's gate of [the core loop](../game/core-loop.md),
area by area), and how three games share BN6's areas is the owner's call ([Battle Network 4 in a run](bn4.md),
The owner's calls). Their tables in [BN4 Red Sun's tables](../rom/bn4.md).

- [x] Read for review alone: BN4's ROM was read for research
  (`XRomLayout.research`) until the owner turned BN4 on (5 November 2026),
  and its areas were shown only to a dev tool that reviews them
  (`xarea_review`; still so, and in runs now): `--net-biome x15` (ACDC Area) to `x19`
  (the Undernet), numbered after BN5's fifteen, and the atlas
  (`--atlas DIR:a15:3`, `build.py tiles`). A run, or a dev tool reading BN4
  for its families or the differential, meets none of them: no song,
  backdrop or bystander of theirs copied in, frames the same as before
  (autopilot runs from seeds 1 and 3, BN5's ACDC, Oran and Undernet layers,
  a run with `--dev bn4families`, each frame for frame against the build
  before them).
- [x] Their maps in 256 colours: BN4's net maps are 256-colour where BN6's
  and BN5's are 16, and no packing of their tiles fits BN6's banks, so a
  layer in BN4's tiles is shown in 256 colours: the map reader draws a map
  by its tile map's header (`area_src.c`), and while BN6 shows the net's
  map the director sets BG1 and BG2's 256-colour bit (`netmap_colours`;
  [BN4 Red Sun's tables](../rom/bn4.md), Net maps in 256 colours; [The net's
  maps and their pieces](../rom/net-maps.md), the map's BG controls). BN6's chat box,
  its tiles above BN4's and its colours apart from theirs, shows as on any layer.
- [x] Their backdrops and battle backgrounds: each layer stands on its
  learned map's backdrop, animated, and its battles on the map's own
  background (BN4's map backdrops' byte: ACDC Area 4, Town Area 5, Park
  Area 6, the countries' third map 0x14, the Undernet 8), BN4's 9-word
  records copied as BN6's 7 (`XRomLayout.bg_words`) and its LoadBGAnim
  found as its EnterMapGroup's fifth call (`src/gfx/xbackdrop.c`).
- [x] Each tuned over the atlas's layers (`--atlas DIR:aN:3`), its looks
  learned by shape (BN4's floors share hues across looks: the hue buckets
  part few of them), then polished against BN4's own maps drawn beside
  them (`--atlas DIR:x1`). What its first tuning left, area by area: two
  walkway looks laid tile by tile in one (ACDC Area's cyan roads among its
  white paths), pieces of hubs strewn on walkways and room corners (red
  studs, blue and yellow arcs), the walkways' middles in the platforms'
  (the countries' green blotches in their cream), a lattice's hole rims
  laid over every field (Town Area, a tile drawn off for each of its
  panels and more), cushions cut and joints at random along the Undernet's
  paths and its rooms' middles a scatter of cross pieces. Seams per 100
  panels and tiles drawn off (`build.py tiles`' magenta), before and
  after:
  ACDC Area (x15, like Central Area, over 0x90:0) 144 to 106, off 0 to 5:
  its third map, then the first two; white walkways in green rims, rounded
  at their turns; its framed squares of four by four are its pads
  (`TILES_SQUARE_PADS`, islands of 9 to 16 panels), so every room up to
  64 panels and the arena are drawn as one, framed with its arrows; its
  cyan roads, a second walkway look, and its hubs, ringed in azure, lend
  no tiles (`SKIP_ANY_PIXEL`, hue bucket 6).
  Town Area (x16, like Seaside Area, over 0x91:1) 28 to 153, off 168 to
  25: its maps lay no floor wider than a walkway but Town Area 3's
  blue-framed squares (Town Area 1 is a lattice of walkways round holes,
  whose hole rims had filled every field), so it learns Town Area 3 and 1,
  its squares its pads, every room drawn as one and the way kept one wide
  (`TILES_ONE_WIDE`, as End Area's); Town Area 3's yellow roads and lower
  blue paths lend no tiles (hue buckets 2, 3 and 7 in their middles). The
  seams are where the squares meet the walkways, the picture cleaner.
  Park Area (x17, like Green Area, over 0x92:1) 85 to 81: its first map
  alone (its other maps mixed in, 149), pink walkways, peach framed
  platforms, the pale pink walkway floor however wide (`TILES_WALK_HUE`);
  its orange and yellow conveyors lend none.
  The countries (x18, like Sky Area, over 0x94:1) 32 to 40: the four are
  four looks, so one is learned, the third (green floor in red and yellow
  rims, cream framed platforms, drawn apart; the others 50 to 175); the
  green floor walkway however wide (`TILES_WALK_HUE`: its wide stretches'
  middles had stood in the platforms' as green blotches), its cyan arrows
  lending none (hue bucket 6, their specks gone); which country it is is
  not traced, so the area is named the countries.
  The Undernet (x19, like the Undernet, over 0x92:0) 197 to 185: the
  Undernet 5, then 3; orange cushions a panel each on paths a panel wide,
  grey plates framed in steel with orange corners, drawn apart; its steel
  joints, grey among the cushions, in a look of their own at a path's
  ends, turns and crossings (`joint_hues` `JOINT_GREY`, as BN6's Undernet's
  gems), so a straight path is whole cushions; its plates plain as the
  Undernet 5 lays them, and the Undernet 3's blue cross its emblem, set
  whole in the rooms (`emblem` 0x75C0, learned from the map that draws it,
  `netmap_learn.c`); Black Earth (0x94:6-7) not drawn.
  BN6's and BN5's layers are the same as before, byte for byte (the
  atlas's pictures of all 244, `build.py tiles`).
- [ ] What the dressing still misses, which the generator's layouts
  cannot give from BN4's maps alone: BN4's net is one-wide paths between
  small pieces (hubs, studs, squares of four by four), where BN6's
  layouts lay fields and widened ways, so a generated room's edges and a
  walkway's join to it are neighbourhoods BN4 never draws (ACDC Area's and
  Town Area's seams, Park Area's cut joins); ACDC Area's round studs at its
  paths' ends, its ringed hubs and its exit arrows, Town Area's and the
  countries' arrow conveyors, the Undernet's flames and red paths are not
  drawn; a generated pad is three panels a side, BN4's squares four. What
  would draw them: a layout kit of BN4's own, as `netmap_kit` gives BN6's
  areas theirs (one-wide ways ending in studs, rooms of its squares'
  size, hubs on spurs, its exit arrows at the layer's ends), and the hubs,
  studs and squares cut whole as pads are (`props_learn_pad` takes
  islands of three by three); the owner's eye on the pictures first.
- [x] Their themes named: BN4's net theme (song 0x12) for ACDC, Town,
  Park Area and the countries, its Undernet's (0x13) for the Undernet
  (`.xsong`, BN4's map lists, `BN4_MAP_MUSIC`); copied by `xsong.c` as a
  layer of one is reviewed, its one drum kit whole (219 KB where a BN5
  theme is 8: copying the keys played is the music's work, [Music](music.md));
  its battle themes (0x14, 0x15) named once an area is admitted, as a
  game that lends areas has its battle themes copied as a run starts.
- [x] Their guardians (12 November 2026): in half the runs the Navis its
  net's records set in each area (`xguard`), BN4's nine proved Navis in
  their own sprites and faces, at the act's band, their Guardian Data their
  Navi chip or a BN6 kin's ([BN4's Navis as guardians](../game/bosses/bn4-navis.md)).
- [ ] Their battles and bystanders: BN6's (no `xbattles` or `xnavi`).
  BN4's moved families come to them as to any area, as an act's
  signature or its partner
  ([Encounter groups](../game/progression/encounter-groups.md)); its own
  battle records and its bystanders' sprites are still to come
  ([Battle Network 4 in a run](bn4.md), The plan).
- [x] Admitted (5 November 2026, the owner's call 10): all five at once,
  over a review area by area against the core loop's gate; `run_dress`
  gives BN4's areas a coin of a second word of the seed, BN5's first
  where both dress one BN6 area ([Battle Network 4 in a run](bn4.md),
  Turned on, whole).
