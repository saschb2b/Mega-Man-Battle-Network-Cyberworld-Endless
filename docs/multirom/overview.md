---
type: Overview
title: "Other games' ROMs"
description: "The required BN5 and BN4 ROMs, the PSP exception and what their data lends a run (net areas, music, virus families, Navis, chips, Souls), how it moves into BN6's engine, and where it stands."
tags: [multirom, bn5]
generated: { by: claude-code/unrecorded, at: 2026-09-30T23:07:06Z }
---

# Other games' ROMs

Cyberworld Endless runs Battle Network 6: Cybeast Gregar in mGBA and
directs it. On every system except PSP, starting or continuing also needs
Battle Network 5: Double Team DS and one edition of Battle Network 4, Red
Sun or Blue Moon. All three are unmodified US dumps. See [What you need](../GUIDE.md#what-you-need)
for the hashes and [How it is built](how-it-is-built.md) for the checks.

PSP runs on Gregar alone. Its roughly 27 MB heap cannot hold the measured
BN6 run and two more 8 MB buffers. It skips both files even when they are
beside Gregar.

## Contents

- [Data, not code](data-not-code.md)
- [How it is built](how-it-is-built.md)
- [Guest battles](guest-battles.md)
- [One net: the design](one-net.md)
- [Transplanted families](families.md)
- [Transplanted Navis](navis.md)
- [The chip registry](chip-registry.md)
- [The chips' code](chips-code.md)
- [Transplanted Souls](souls.md)
- [BN5's music in a run](music.md)
- [Battle Network 4 in a run](bn4.md)
- [Status](status.md)
