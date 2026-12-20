---
type: Feature
title: "The layout"
description: "The Net Square's layout on a 26 x 39 grid: the welcome plaza and its landmark, Trade Central, the Arena and the stage as warped parts, Sky's raised floors, walk times (`tools/square_tour.py`), the unit tests."
tags: [online]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T03:46:06Z }
---

# The layout

The [shared hub](hub.md) fits a 26 by 39 grid. The landmark is at
(17, 20). Its circuit, four departures and three destinations use the
same map on every client. All coordinates below count from the landmark.
Grid x goes down and right on the screen, y down and left.

| Place | How it reads on foot |
| --- | --- |
| Promenade | Two clear lanes all round the plinth. The statue's long base occupies three panels along x. The monument and giant cybertree each take one. The four former corner obstacles stand clear of the circuit. |
| Arrival | Eight positions wind round the open side of the landmark. Successive player IDs prefer different panels. When the game knows who is already here, it skips occupied spots and gives a lone arrival the first view. The log-in step finishes on the chosen panel. The keeper stands at (4, -3) on the Board's balcony, clear of the welcome sign. |
| Arena Folder | Mr.Prog at (2, -2) faces down-left toward the plaza. His sign is visible on the walk in from all eight arrival spots. He opens the editor setup even in an empty channel. |
| Weekly dock | The portal at (5, 4) has eight open neighbours. A party can wait round it on all four sides. The return pad is centred on a separate two-by-two pier beginning at (6, -1). |
| Trade Central | The upper left gem leads to an aisle with two side bays. The reception desk stands at (-14, 0). Both the board at the entrance and the one in the market show the offers. |
| Arena | The upper right gem leads to the stands. The referee at (2, -12) faces the approach to the ring. Braziers flank the route and two colours of lights mark the sides of the ring. |
| Stage | The lower left gem leads into the audience. A row of footlights runs along the front of the stage, with a cybertree backdrop and the GirlNavi on the audience floor. |

The area supplies the floor. `NetLayout.inlay` asks the map builder
for walkway material inside a platform. It picks from that area's
available tiles, so Central has blue paths and Green has wooden ones.
Sky keeps its pale glass field. The [lights and signs](life.md) give
the routes their colours on every floor. The inlay changes no walls
and ordinary layers leave it unset.

Green's landmark is its giant cybertree. Central and Sky alternate
between the Undernet's statue and the Graveyard's monument by seed.
Only Sky among the three supplies the two-wide stair used here
([Heights](../../world/level-design/heights.md)). The stage and ring
rise 32 units above the floor there. They stand level with the approach
in Central and Green. `layer_prop_objects` places the props at the
height of each room. The map uses all sixteen NPC slots for seven
peers, four ambient actors, three Mr.Progs, the weekly portal and
Trade Central's desk. The return pad uses [map object 0xAF](../../rom/net-maps.md)
on the same four panels, leaving the attendant his own slot.

**Walking the Square.** `tools/square_tour.py` runs three games on a
local server. Mira waits in the stands and Dex at the counter. Kei runs
by the pad with B held. In Sky (seed 121), Trade Central took 290 frames
from the arrival, the Arena 218 and the stage 336, including each beam
and camera ride. The previous walks took 396, 294 and 300 frames.
The stage is the longer trip now. The gem back took 168 to 174 frames,
under three seconds. The tour also walks to the desk, up to both
platforms and back down, then out to the weekly dock.

`tests/test_online.c` holds, over 64 seeds: every floor panel reached
from the arrival by walking and the warps, a step between heights only
on a stair, and from part to part only by a warp (each part's floor two
void panels or more from another's); each stair from ground floor up to
raised floor, no floor where a raised room is drawn; each gem on ground
floor with its pad all round it, no place nor walker's waypoint on it,
its landing on a screen diagonal, the plaza's a short walk from the
arrival; every place and every walker's waypoint on the floor, no
walker's leg over a pad. It also checks the clear lanes, the eight
arrival spots, the room around the dive, both ends of each sign and
the inlays. Moving a fixture or the arrival spots changes the
[plan hash](dropped-link.md).
