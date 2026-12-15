---
type: Design
title: "Crosstalk"
description: "A rare Wi-Fi route in the endless net where a cut on the starting island sends two signals through separate relays to a shared fight on the far bank."
tags: [game, design, layers, progression]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-15T17:25:00Z }
sources:
  - id: design
    resource: "Owner's brief and approval, 15 December 2026"
    title: "An optional way on that brings the player's real Wi-Fi link into a layer"
  - id: implementation
    resource: "src/core/run_crosstalk.c, src/core/platform_radio.c, src/core/platform_radio_phone.c, src/net/net_crosstalk.c, src/director/crosstalk.c, src/director/crosstalk_offer.c, src/director/crosstalk_field.c, src/director/crosstalk_draw.c, src/layer/crosstalk_prizes.c, tests/scenarios/extras_crosstalk.py"
    title: "The roll, the radio, the crossing and its live scenarios"
---

# Crosstalk

MegaMan hears Lan three times. On the first island a chip hangs over
each of three pads. Stand on one and the other two light up blue and
pink. The little diagram in the corner is the [ROUTE screen's
bracket](ways-on.md) with those two chips at the ends. Step away or
walk across the three to try another wiring. A fresh press of A cuts
the line underfoot. Its voice drops out of the music.

## What MegaMan hears

At the fork he wonders whether Lan called him. On the island, L at
a pad is his read of that signal. A source and a waveform stand in
for a virus until the PET has [battle data](battle-lab.md) for that
version. Neither the conversation nor the fork announces a prize.
The chips on the pads, the diagram and the chips seen again on the
two servers are how the player makes the connection. This follows
[what MegaMan knows](meta/what-megaman-knows.md). The first win lets
him hear which line is still buzzing. The second lets him hear both
signals moving together.

## The crossing

The ten islands make a circuit. From the hub either coloured path
leads to a relay. Reach the other by the hub or the outer loop. Each
has a spur with one green Mystery Data. The two are ordinary finds,
never the hosts for a Spin, ScrtData or a colour. The keeper stands
on the narrow way to the bridge until both relays answer.

Each relay has a virus group from the act's normal band, built around
the family on its line. On the far bank those two families fight
together at the versions carried by the signals, in the challenge
band. There are no random battles or individual battle drops here.
The last win sends both chips to the Pack and opens the pink pad
to the guardian's layer.

The choice [the core loop](core-loop.md) asks for is whether to press
on or get ready. At the fork it is the ordinary layer's shop and heal
against an unfamiliar signal. On the island a familiar foe may share
the line with a chip the player wants. Nothing carried between runs
gets stronger for finding the crossing.

## The moving pattern

Checked in stationary captures 60 frames apart on the eight ordinary
areas. On Central and Sky the background emblems are 64 pixels apart
in successive columns, staggered by 32 pixels. They moved 30 pixels
right and 15 up while the player stood still. The crossing uses that
spacing and motion for an original radio badge. The arcs light from
the centre out. The moving pattern is independent of the camera.
The tracks and the rising deck follow the floor, with the game's
sprites, chat and HUD in front.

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
each chip. The chips, virus families and layout are independent
of the reading. The seed's low two bits record that rotation. No
network name, device list, hardware address or raw reading is needed.

## A second player in the room

R on a signal pad or at the foot of the raised bridge opens a
temporary button on the player's private Wi-Fi IPv4 address. A phone
on that network can scan the QR code. Taps send flashes along the
lines and down both rails. R there unlinks the phone, and B leaves
the code. Closing the code before pairing, leaving the layer, reaching
the final fight or two minutes of elapsed time ends the link. Pair
again at the bridge if the first link has expired. Someone with the
code can send a flash. No request can move the player or change a
choice or reward. The address and random link stay out of saves and
run logs. A network that keeps clients apart can leave the phone
unable to connect. The crossing works on its own.

## What survives a quit

The rooms, three distinct Standard chips and three virus families
come from the saved seed. The code prefers the folder codes noted on
entry. Each possible final pair must pass the [encounter group's
limits](progression/encounter-groups.md). The relay formations each
exclude both other signal families. If the roll cannot supply every
cut and every formation, keep the ordinary fork.

The two caches use Mystery Data slots 0 and 1. Six flags at the far
end of the same range record the cut, the relays and the keeper.
The Server flags record the last win and the completed two-chip
script. A cut, a win and the award each request a checkpoint.
CONTINUE restores the map and its flags offline. Pairing is temporary.

The [live scenarios](../devtools/scenarios.md) use the development
setting `crosstalk=1` through `crosstalk=3` to supply a reading at
an eligible fork. `side=5` starts right on the crossing with that
reading. These are replay controls, so a recorded test needs no radio.
