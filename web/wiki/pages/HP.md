---
title: HP
summary: MegaMan's HP in a run of Cyberworld Endless starts at 100 and grows by 20 with each HPMemory, five from every guardian, up to 9999; a battle fought with a DarkChip's power costs 20 max HP for the rest of the run.
categories: MegaMan
sources: docs/GUIDE.md, docs/game/progression/structure.md, docs/game/progression/bn6-data.md, docs/game/meta/darkchips.md, docs/game/meta/souls.md, docs/game/navicust.md, docs/game/meta/decisions.md
redirects: HPMemory, Max_HP
hatnote: This page is about MegaMan's maximum HP. For getting lost HP back during a run, see [[Healing]].
image: shots/reward.png
caption: A guardian's five HPMemory
infobox:
  At a run's start: 100
  One HPMemory: +20
  A guardian: 5 HPMemory (+100)
  Most: 9999
  A battle with a DarkChip's power: -20
---
**HP** is [[MegaMan]]'s maximum HP in a run. It starts at BN6's 100 and grows by 20 with every HPMemory, as in BN6; the run decides where HPMemory comes from. It is the plainest of the things he gains, and the one a run can also take back.

## Obtaining

| From | HPMemory |
| --- | --- |
| The gift on the first layer | Two, if that is the pick of its three |
| The same Mr. Prog, when the last run ended before its first guardian | One more, before the gift |
| The HP+ helper on the setup's HELP page | Two at the start |
| Every [[Guardians|guardian]]'s Guardian Data | Five (+100 max HP); four on the [[Threat|threat]] rung that says so |
| The Net Dealer ([[Shops]]) | One for sale: 800 zenny in act 1, 400 more each act |
| Rich blue [[Mystery_Data]], from act 2 | Now and then one |

A run is paced for about 100 max HP more an [[Acts|act]]: the battles of an act are measured against the HP MegaMan is expected to have there.

The NaviCust's HP+ programs add to it too, while they sit on the board ([[NaviCust]]). The guardians' drafts keep them to the small ones (HP+50 to HP+200) in a first cycle of the net, so that they do not outgrow the HPMemory.

Taking Guardian Data also restores his HP to full. In a [[Tournament|tournament]] his HP carries from round to round.

## The cap

BN6 stops counting HPMemory at 1000 max HP. In a long run of the [[Endless_Net|endless net]] a dealer still took zenny for one and a guardian still gave five, and none counted. The game lifts the cap in its copy of the ROM to 9999, the most BN6's four-digit HP display draws. An HPMemory is still 20.

## What DarkChips cost

![MegaMan names the price at a flame of darkness](shots/dark-chip-price.png)

Each battle in which a DarkChip's dark power ran lowers MegaMan's max HP by 20, one HPMemory, for the rest of the run. It is counted once a battle, however many ran, and whichever net the chip is from. BN5's own price, 1 max HP a use (assumed from the community's lists, not read in the ROM), would be nothing at a run's HP, so the run sets its own. MegaMan names the price at the flame before the chip is taken. See [[DarkChips]].

A DarkChip given up for a Chaos Unison costs no max HP: BN5 counts it as no DarkChip used, and the run follows it ([[Souls#Chaos_Unison]]).

Nothing of this carries over. A new run starts at 100 again.

## Notes

- A NaviCust bug can drain HP in battle; it does not lower the maximum. MegaMan says what each bug does when it appears.
- HP is not healed between layers. Where it comes back is on [[Healing]].

## History

- {{v|0.1.0}}: guardians give HPMemory; the Net Dealer sells one.
- {{v|0.9.0}}: DarkChips, and their price of 20 max HP a battle.
- After {{v|0.24.1}}: max HP counts past 1000, to 9999.
