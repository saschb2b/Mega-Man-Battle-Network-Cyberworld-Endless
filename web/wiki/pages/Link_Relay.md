---
title: Link Relay
summary: SciLab's Link Relay is an optional event on a layer from act 2 that runs Operation Battle (Real Operation) inside BN6's engine: MegaMan fights autonomously while the player slots chips live, cycles slots, and shifts his tactical column across Protocols 1 to 3.
categories: Events
sources: docs/releases/v0.28.0.md, docs/releases/v0.27.0.md, docs/game/real-op.md, docs/game/battle-lab.md, docs/GUIDE.md, src/core/run_relay.c, src/director/op_battle.c, src/director/link_relay.c, src/layer/relay_words.c
redirects: SciLab_Link_Relay, Real_Operation, Operation_Battle
image: shots/realop-detailed.png
caption: The Detailed dock shows three chips with MegaMan in MID stance
infobox:
  Kind: An optional event on a layer, off the way
  Comes: An act's first layer, from act 2
  How often: About one act in three; at least once per Endless cycle
  Needs: BN6 alone (no extra ROM)
  Pays: A 1-of-3 Synchro Data pick, plus Full Synchro or a full heal
  A loss: 1 HP and out; the run goes on
  Since: {{v|0.27.0}}
---
The **Link Relay** (SciLab Link Relay) is an optional event on a layer inspired by *Battle Network 4.5: Real Operation* and *Battle Network 5*'s Operation Battle. A blue SciLab Mr.Prog stands off the main path running Dad's live link test directly inside BN6's battle engine, with no second ROM needed. In it, MegaMan dodges and fires on his own while the player operates him in real time from a three-chip bar at the bottom of the screen. Each relay won in a [[Run|run]] steps the test up through three protocols, and meeting a Relay once opens Real Operation as a toggle in the [[Battle_Lab]].

## Where one stands

- **An [[Acts|act]]'s first layer**, from act 2 on, at the end of a side detour, marked by a blue SciLab Mr.Prog.
- **About one act in three**, decided by the run's seed, and guaranteed at least once per cycle of the [[Endless_Net|endless net]].
- **Never** at the Nest, on a guardian's layer, on a side layer, or on a layer that already holds a [[Glitch_layer|Glitch]] warp, a [[Tournament|tournament]] or a [[Virus_Battler]] (whose Mr.Prog is blue too).

In [[Lan's_HP]], the ROUTE screen lists "Link Relay" on a way whose first layer holds one, and MegaMan senses SciLab's live link signal. The Link Relay switch on the [[Unlocks#Extras|EXTRAS page]] of the run's setup leaves it out.

## How Operation Battle works

When the test begins, the Custom screen is skipped and BN6's Custom Gauge fills continuously during combat. MegaMan reads incoming attacks and panels on his own, dodging threats, charging his buster, and firing whatever chip is slotted in. The player operates him live:

| Input | Action | Gauge cost |
| --- | --- | --- |
| Left / Right | Move cursor across the 3 live chip slots | None |
| A | Slot in the highlighted chip (or trigger a ready Program Advance) | 50% Standard, 100% Mega / Giga / P.A., 25% Atk+10 / Atk+30 / Navi+20 |
| B | Discard the highlighted slot and draw the next chip from the deck | 25% |
| L / R | Shift MegaMan's preferred column (`BACK`, `MID`, `FRONT`) | None |
| Start | Pause the battle normally | None |

- **Live deck and reshuffle.** Chips draw from MegaMan's current [[Folder|folder]]; the top-right HP-box counter shows how many chips remain. If the deck empties during a long fight, Standard chips reshuffle back in so the battle never stalls.
- **Modifier chips.** Slotting `Atk+10`, `Atk+30`, or `Navi+20` arms the bonus (shown in gold battle digits below the stance badge) onto the next attack chip slotted in.
- **[[Program_Advances]] on the fly.** When the three live slots hold a valid BN6, BN5, or BN4 Program Advance recipe in any order, all three capsules turn gold and a gold P.A. banner appears; pressing A at 100% gauge consumes all three slots and fires the Program Advance.
- **Defeat is spared.** As in ProtoMan's [[Rival|duel]] and the [[Tournament|tournament]], a blow that would delete MegaMan stops at 1 [[HP]] and closes the Relay without ending the run ([[Deletion]] applies to normal battles). Running from the fight closes the Relay the same way.

In [[Options]] → Game, Real-Op HUD switches between Detailed, with the element and gauge cost, and Simple, with the code and damage still visible.

## Protocols 1 to 3

The first time a profile speaks to a Link Relay, Dad calls over the PET to explain SciLab's Real Operation test before the Mr.Prog states the protocol's terms. Each win in the same run advances the Relay's rank; a loss or skipped Relay leaves the rank where it was.

| Protocol | Title | Opponent | Reward |
| --- | --- | --- | --- |
| 1 | Sync Check | Act-band virus squad | 1-of-3 Synchro Data pick (slot 0 targets a missing 3rd chip for any 2-of-3 Program Advance in the live folder) and Full Synchro for the next battle |
| 2 | Live Fire | Seeded Rogue Navi in the act's band | 1-of-3 pick of 2 rare/Mega chips and 1 operator [[NaviCust]] program (`Custom1`, `SuperArmor`, `ChpShufl`, `MegFldr1`, `FldrPak1`, or `Custom2`), plus Full Synchro |
| 3 | Full Synchro | Seeded EX/SP-band Rogue Navi with Overclock (FastGauge + 25% gauge on Counter-Hit) | 1-of-3 pick featuring the defeated Navi's chip and 2 high-tier chips, plus a full heal |

![Protocol 1's Synchro Data pick offering LongSwrd S to complete LifeSword](shots/realop-synchro.png)

## In the Battle Lab

Meeting a Link Relay once in any run permanently unlocks a **Real-Op** (`Off` / `On`) row on the STAGE tab of the [[Battle_Lab]]. Turning it On lets any saved or custom test battle run under Operation Battle rules with any unlocked virus formation, Navi, and folder; pressing `SELECT` leaves the test and puts RAM back byte for byte.

![Battle Lab STAGE with Real-Op switched On](shots/realop-lab.png)

## History

- {{v|0.27.0}}: SciLab Link Relay (Protocols 1–3), live Operation Battle engine inside BN6, and the Battle Lab Real-Op toggle. The idea came from a player on the game's Discord ([[Community]]).
- {{v|0.28.0}}: the gauge keeps charging after a full-cost chip or a slot change. A Relay no longer shares a layer with a Virus Battler.

## See also

- [[Tournament]], an act's other optional off-path event on a first layer
- [[Battle_Lab]], where Real Operation can be practised on any unlocked battle once met
- [[Program_Advances]], which can be assembled live across the 3-chip bar
