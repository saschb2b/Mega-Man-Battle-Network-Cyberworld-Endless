---
type: Feature
title: "Red Data"
description: "A red crystal hides a high-rarity chip or a local virus fight. One Untrap guarantees the chip."
tags: [world, level-design, economy]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-21T18:16:29Z }
sources:
  - resource: "Argiargo 100 on Discord, relayed by the owner on 21 December 2026"
  - resource: "Owner approval and request to hide the prize, 21 December 2026"
  - resource: src/layer/red_data.c
  - resource: src/layer/red_data_words.c
  - resource: tests/scenarios/red_data.py
  - resource: https://slaythespire.wiki.gg/wiki/Dead_Adventurer
  - resource: https://darksouls.wikidot.com/mimic
  - resource: https://deadcells.wiki.gg/wiki/Colourless
---

# Red Data

With 30 HP left before the exit, is a mystery chip worth another
battle? Argiargo 100 suggested a 50/50 crystal on Discord and a use for
Untrap. The owner approved the rules on 21 December 2026 and asked for
one short choice that keeps the contents secret.

## At the crystal

- **Leave it** starts selected. B leaves from any row. Return later
  with more HP or an Untrap. The offer stays the same.
- **Open** has a 50% chance of a four- or five-star Standard chip or
  a Mega. The other half starts a virus fight at the area's
  challenge difficulty. Either outcome uses up the crystal. The battle
  pays its normal drops. A Server keeps its own prize and SP Navi roll.
- **Use Untrap** appears when one is in stock. Spend one for the same
  chip immediately. If Untrap is already active from the PET, A gives
  the chip and clears the effect. No choice or second charge.

The chip and code first appear on the receipt. Green can already give
three-star Standards, so the owner raised the reward after hiding it.
Tier 3 excludes both those Standards and Gigas. Use the first of the
folder's three main codes the chip supports, then a star if available,
then a random legal code. The run records those codes on layer entry.
[Purple](purple-data.md) still takes
an Unlocker and can hold a Spin or a Mega. Shop prices stay the same.

## Where and why

Starting on layer 2, each ordinary layer with a spare green crystal has
a one-in-three chance to turn one red. Skip guardians, dark boards and
side trips. Keep the same panel and collection flag. Place the RegUp,
Spin, ScrtData, ColrData, keys and set-piece rewards first. Prefer
replacing a green chip. Only replace zenny or BugFrags when no plain
green holds a chip. The owner chose this after the first eligible
crystal cost too much shopping money in act 3. The layer seed rolls
the risk before the chip, independently of other finds.
CONTINUE preserves both the outcome and whether the crystal is gone.

The [core loop](../../game/core-loop.md) puts preparation and pressing
on in tension. Three games informed this choice.

| Reference | What carries over |
| --- | --- |
| [Slay the Spire, Dead Adventurer](https://slaythespire.wiki.gg/wiki/Dead_Adventurer) shows the chance of an Elite returning and lets the player leave between searches. | Put the odds on Open. One roll per crystal keeps the choice short. |
| [Dark Souls, Mimics](https://darksouls.wikidot.com/mimic) can be looted safely with Lloyd's Talisman. | The consumable secures the same contents without combat. |
| [Dead Cells, colourless gear](https://deadcells.wiki.gg/wiki/Colourless) from cursed chests scales with the strongest stat. | Give the unknown reward a dependable minimum. Red draws from tier 3, including the older catalogue where it applies. |

See the [map and flag evidence](../../rom/net-maps.md), [economy measurement](../../game/economy/measuring.md)
and [regression scenarios](../../../tests/scenarios/red_data.py).
