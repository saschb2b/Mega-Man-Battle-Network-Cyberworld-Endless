---
type: Code Map
title: "The real world"
description: "What `src/world/` holds: the real world and Central Town, BN6's indoor maps taken over as home's places (Lan's house, AsterLand, the Academy), the town's folk and their words."
tags: [code]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T06:30:00Z }
---

# The real world

| Path | Contents |
| --- | --- |
| `src/world/friends.c`, `friends.h` | [Lan's school friends](../game/by-the-ducks.md) at the bus, blue bird, club and shop. The same visits furnish the NetCafe with native talkers and keep an invited guest at the front. |
| `src/world/camp_room.c`, `camp_room.h` | Take over a real-world map for [the base camp](../game/base-camp.md): its people, each with [his own head](../rom/graphics.md), and the poses the scene gives them. |
| `src/world/mom.c`, `mom.h` | [Lan's mother about the house](../world/home/mom.md) and his father at its table: her chores by the hour, the floor as a graph she finds her way on, and how she stops for Lan. |
| `src/world/town_art.c`, `town_art.h` | Install the town's tile map and [December's snow](../game/seasons/december.md) on the ground, roofs, trees and flower beds. |
| `src/world/` | The real world: Central Town, home, learned from its own tiles and planned (`docs/world/overworld.md`), and BN6's own indoor maps taken over as home's places (`indoors.c`, side by side in `home_places.c`): Lan's house and room, where a run begins and his PC jacks in (`lan_house.c`, `docs/world/home/`), AsterLand (`aster_land.c`) and the Cyber Academy (`academy.c`), their people and what they say in `place_lines.c`, the askers' requests in `job_words.c`, posted on BN6's own Request BBS at AsterLand by `request_bbs.c`, a Bring request's chip chosen on BN6's own Chip Trader screen by `bring_choice.c`; the town's folk and what is said there in `town_lines.c`, at each visit home who stands where (`town_folk.c`) and what they say of the run (`town_words.c`); its other ports in `town_ports.c`, for the jobs' errands; AsterLand's clerk selling MegaMan's colors beside his orders in BN6's own chat box (`order_looks.c`, his words in `order_looks_words.c`; [MegaMan's palettes, earned](../game/looks-earning.md)) |
