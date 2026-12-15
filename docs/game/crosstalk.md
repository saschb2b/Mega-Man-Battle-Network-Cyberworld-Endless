---
type: Design
title: "Crosstalk"
description: "A rare Wi-Fi route in the endless net where one of three signals becomes a bridge and the two left carry both the fight and the chips it pays."
tags: [game, design, layers, progression]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-15T17:25:00Z }
sources:
  - id: design
    resource: "Owner's brief and approval, 15 December 2026"
    title: "An optional way on that brings the player's real Wi-Fi link into a layer"
  - id: implementation
    resource: "src/core/run_crosstalk.c, src/core/platform_radio.c, src/core/platform_radio_phone.c, src/net/net_crosstalk.c, src/director/crosstalk.c, src/director/crosstalk_offer.c, src/layer/crosstalk_prizes.c, tests/scenarios/extras_crosstalk.py"
    title: "The roll, the radio, the crossing and its live scenarios"
---

# Crosstalk

At the edge of the first island, three signals reach across the gap.
Each carries a chip and a virus. Follow the line down from the chip
to see which virus comes with it. Move left or right to try a cut.
The gold line shows the chip that will be spent and the virus that
will go with it. A turns that line into a bridge.

Two lights travel beside the player. At the other bank their viruses
arrive together. Win the battle and the two chips shown, with the
codes shown, go to the Pack. The pink pad leads straight to the
guardian's layer. The muted line stays silent in the music as well.

## Why take it

The choice [the core loop](core-loop.md) asks for here is whether to
press on or get ready. It comes twice. At the [ROUTE screen](ways-on.md)
the player can take the shop and heal as usual, or cross in one fight.
On the island, cutting the enemy their folder handles least well can
cost them the very chip they wanted for the guardian. All three trades
are visible before the cut. No currency, permanent advantage or
completion mark depends on finding the layer.

## When it appears

One endless cycle in five by seed can offer a crossing. Pick one of
the first layers of acts two through six left to the Undernet after
the dark and Glitch ways have had their turns. If there are none, the
cycle passes. The plain way remains first. Short runs, runs with a
seed entered in setup and weekly dives keep their usual ways.

Check the player's own Wi-Fi link at the offer and when the player
takes it. Losing the link in the menu brings back the ordinary fork
with its cursor on the first row. After entry the crossing is local.
The device and router stand for the two ends of the player's link.
The tower is part of the Net.

* On PortMaster handhelds and Linux the local driver's wireless
  counters, carrier and an IPv4 address identify a connected interface.
* On Android the active network must report Wi-Fi. The app reads
  network state. It asks for no location permission.
* On Windows the adapter must report an active Wi-Fi connection and
  IPv4. Use the middle wiring when strength is unavailable.
* Where the game cannot confirm Wi-Fi it leaves the fork alone. Any
  build can continue a crossing.

A reading of −75 dBm or lower, a middle reading and one of −55 dBm
or higher give the three wirings. Each rotates which virus goes with
each chip. The chips, viruses, crossing length and price are independent
of the reading. The seed's low two bits record that rotation. No
network name, device list, hardware address or raw reading is needed.

## A second player in the room

R at the picker opens a temporary button on the player's private
Wi-Fi IPv4 address. A phone on that network can scan the QR code to
replace the tower. Taps send flashes down both rails. R unlinks the
phone, and B leaves the code. Closing the code before pairing, leaving
the layer, reaching the fight or two minutes of elapsed time ends the
link. Someone with the code can send a flash. No request can move
the player or change a choice or reward. The address and random link
are transient, outside the save and the run log. A network that keeps
clients apart can leave the phone unable to connect. The tower works
on its own.

## What survives a quit

The bank spacing, three distinct Standard chips and three virus
families are generated from the saved layer seed. The code prefers
the folder codes noted on entry. Every surviving pair passes the
[encounter group's limits](progression/encounter-groups.md) at the
versions shown. If no trio fits, try again with the lower bound on
total HP lifted. If the upper bounds still leave no trio, keep the
ordinary fork.

This map only needs its two pads. Three unused Mystery Data flags
record the cut. The unused Server flags record the win and the end
of the two-chip script. CONTINUE restores them along with the map.
A fresh choice and a fresh award each request a checkpoint. The phone
is optional again after a restart.

The [live scenarios](../devtools/scenarios.md) use the development
setting `crosstalk=1` through `crosstalk=3` to supply a reading at
an eligible fork. `side=5` starts right on the crossing with that
reading. These are replay controls, so a recorded test needs no radio.
