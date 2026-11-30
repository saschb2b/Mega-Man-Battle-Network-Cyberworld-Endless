---
title: Healing
summary: MegaMan's HP carries from battle to battle through a run; a layer's Recovery Mr.Prog patches him once, by half his max HP, the one before a guardian's arena heals him fully, and so does Guardian Data.
categories: Gameplay
sources: docs/GUIDE.md, docs/game/progression/structure.md, docs/game/progression/before.md, docs/world/level-design/way-on-arrow.md, src/layer/layer_heal.c, src/net/net_services.c, src/core/pacing.c
redirects: Recovery_Mr.Prog, Heal
image: shots/heal-once.png
caption: A layer's Recovery Mr.Prog: one patch a layer
infobox:
  A layer's patch: Half of max HP, once
  Before an arena: To full
  Guardian Data: To full
  Sure of one: Each act's middle layer, the run's first layer, the arena's last stop
  Since: {{v|0.1.0}}
---
**Healing** in a run is rationed. MegaMan's HP carries from battle to battle and from layer to layer, as it does between BN6's own net battles, and what restores it is listed here.

## The Recovery Mr.Prog

A Recovery Mr.Prog gives one patch a [[Layers|layer]]. He asks first ("ONE PATCH A LAYER! USE IT NOW?"), so the patch can be kept for later, and he sends an unhurt MegaMan away without spending it.

| Where he stands | What his patch restores |
| --- | --- |
| On a layer of the way | Half of MegaMan's max HP |
| In the room before a guardian's arena | All of it |

Where he stands:

| Layer | A Recovery Mr.Prog |
| --- | --- |
| The run's first layer | Always |
| An act's middle layer | Always, in the first two cycles; none on a risked layer taken in its place |
| A guardian's layer | Always, at the last stop before the arena |
| Any other layer | Three times in ten |

## The way to him

While MegaMan is below three quarters of his HP and the layer's patch is unspent, the way-on arrow is green and leads to the Mr.Prog first, and the map draws its way to the Heal mark in the same green ([[Layers#The_way_on]]). Walking on to the exit turns the arrow back.

![The patch, once spent](shots/heal-spent.png)

## Other heals

- **Guardian Data** restores MegaMan's HP in full ([[Rewards]]).
- **SubChips.** Every [[Shops|Net Dealer]] sells a MiniEnrg, and one of FullEnrg, SneakRun or Untrap.
- **In battle**, BN6's own Recovery chips and whatever else the folder holds.
- **HPMemory** raises max HP: five from each guardian, the Net Dealer's, and now and then a blue [[Mystery_Data]]'s.

A [[Tournament|tournament]]'s rounds are fought on one HP bar: it carries from round to round.

## What changes it

| Setting | Effect |
| --- | --- |
| The Heals helper | A Recovery Mr.Prog on every layer, who heals fully |
| [[Threat]] 2 | Only the heals an act is sure of: no chance heal on the other layers |
| The third cycle of the [[Endless_Net|endless net]] on | The middle layer's heal is no longer certain |
| A vow ([[Jobs]]) | A request to take no patch until the guardian falls: MegaMan warns before a patch breaks it |

The Busting folder opens by clearing an act without a Recovery chip ([[Starting_folders]]).

## History

- {{v|0.1.0}}: Recovery Mr.Progs, and the full heal with Guardian Data.
- {{v|0.9.0}}: one patch a layer, half of max HP, and to full before the arena.
- {{v|0.22.0}}: walking away from the heal turns the arrow back to the exit.
