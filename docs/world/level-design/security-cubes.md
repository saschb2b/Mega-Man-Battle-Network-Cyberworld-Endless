---
type: Feature
title: "Security cubes"
description: "Security Cubes and cyberbarriers (issue #45): BN6's gold Security Cube in a pocket's mouth, opened by a P-Code one bystander knows, or its striped cyberbarrier taking a zenny toll in Seaside (`layer_cube_kind`, `ng_place_teller`); no navi within three panels of any piece's A."
tags: [world, level-design]
generated: { by: claude-code/claude-opus-5-5, at: 2026-11-21T21:40:00Z }
---

# Security cubes (built, issue #45)

Two of BN6's map objects (handler 3) stand across a walkway and vanish
when their condition is met, and BN6's own text names them apart
([The net's maps and their pieces](../../rom/net-maps.md), Link Navi obstacles): the **Security
Cube**, the gold cube with X faces (sprite 7:0x01), "A Security Cube that
protects Cyber Academy. It can't be unlocked without its P-Code" in
Central Area 1 and the Aquarium's in Seaside Area 2; and the
**cyberbarrier**, the striped wall (sprite 7:0x03, its records looking
the four ways), the 37 blocks BN6's story raises and lifts ("I have to get
the Mayor to get rid of the cyberbarrier"). A P-Code's lock is the
Security Cube, standing on the middle of the walkway's panel as BN6's own
stand in their walls' box, sunk to z -12 as Central Area 1's is (its sprite
draws its foot that far over its origin; at the flames' spot and z 0 it
floated over the panel's far edge, issue #735; its walls a cell nearer the
room than an obstacle's, on the panel's edge, where MegaMan stops; [the records](../../rom/net-maps.md),
Link Navi obstacles); a
toll's and the Undernet's doors are the cyberbarrier (BN6's own skull
doors are its records too). Until 15 November 2026 every one was the
cyberbarrier, MegaMan calling it a security cube. A layer sets one where
the act's plan calls for it, in every comp and
homepage, Central and Seaside (`layer_cube_kind` in `net_pieces.c`), in a
pocket's mouth as an obstacle stands (`plan_obstacle`), or in a pocket
carved for it where the floor has none ([Link Navi obstacles](link-navi-obstacles.md), Its
pocket), its one thing a blue data of the best quality:

- **A P-Code** (comps, homepages, Central): four digits from the layer's
  seed, which one bystander knows (`ng_place_teller` in `net_set_pieces.c`). He
  stands a walk of eight panels or more from the cube and apart from
  anything else, so the key lies on another way than the lock: at the cube
  without it, MegaMan says somebody on this layer must know it, ask
  around; told it, A at the cube enters it and the cube opens. A layer
  with no such place for him takes a toll instead (a lock no one can open
  would close its pocket for good). If he also has a
  [guardian rumor](../../game/meta/what-megaman-knows.md), he gives the
  P-Code in the same conversation, after the rumor. Turning off the
  [Virus Battler](virus-battler.md) keeps the code with the same Navi.
  `drop_battler` adjusts his place in the object list as it closes the gap.
- **A toll** (Seaside): 200 zenny in act 1 and 100 more an act, half the
  Net Dealer's answer chip: the run's dialectic, prepare or press on, in
  zenny. The game's own zenny check takes it, or MegaMan says they don't
  have that much.

Where BN5 dresses the area ([Other games' ROMs](../../multirom/overview.md)), the cube is BN5's Security
Cube, ACDC Area's lock on a friend's homepage: a green cube with X eyes in
the walkway's mouth, centred on it as BN6's obstacles are, that opens its
eyes and flickers out. Only the look changes: the same lock, the same key.

Two rules came from the cube and hold for every piece spoken to:

- **No navi within three panels of a piece's A** (a cube's or an
  obstacle's mouth, a Rush stand; `navi_near`, `hush`): the engine's A
  turns to a navi within 52 units before a map's check, and a teller two
  panels from his cube took the cube's A. A piece is planned away from the
  navis standing, and the bystanders and the teller placed after it keep
  off the panels round it.
- **A mouth stays one panel wide:** the map's floor fix (`legal.c`), which
  toggles cells for the tiles, widened a cube's mouth on a comp to three
  panels, and MegaMan walked round the cube. The mouth, the void beside it
  and the floor before and after it are locked (`lock_pieces` in
  `netmap.c`).

The 300 test layers have 24 P-Code cubes and 8 tolls. For every P-Code
cube, `blocks_check` closes the cube and checks that MegaMan can reach
the teller from the entrance. Each teller stands at least eight panels'
walk from his cube. No Navi stands within three panels of a piece's A.
