---
title: ElecMan
summary: ElecMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds (ElecCross) and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Master of Current
  Element: Elec
  Weak to: Wood
  In the pools of: Central Area, Seaside Area, Sky Area, Aquarium Comp
  Acts, first trip: 3, 5 and 6
  HP:
  Act 3: 900 (V1)
  Act 5: 1400 (EX)
  Act 6: 1400 (EX)
  Later cycles: 1800 (SP)
  Cross: ElecCross
  Navi chip: ElecMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**ElecMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Elec Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Master of Current". He guards the third act at 900 HP; his EX, at 1400, is past the fourth act's band and returns in the fifth and sixth. Four areas hold him, more than any other guardian.

## Where he guards

ElecMan is in the pool of [[Central_Area]], [[Seaside_Area]], [[Sky_Area]] and [[Aquarium_Comp]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 3 | 800 to 1000 | V1 | 900 |
| 5 | 1100 to 1500 | EX | 1400 |
| 6 | 1200 to 2000 | EX | 1400 |
| Later cycles, the Secret Area | Any | SP | 1800 |

No version of his fits act 4, so he stays out of it while another Navi fits. Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against ElecMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. He logs in as BN6's Navis do on the net, BN6's beam rising beside his sprite's own log-in, and strikes his signature pose under the title card.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "...tzz. I have been waiting. One jolt will be enough." There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "his lightning strikes out of nowhere!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that ElecMan can't stand Wood, and keeps two of a chip of that kind first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- His current runs straight down MegaMan's row, and his lightning strikes the yellow panels.
- He warps in close to slash: keep moving.
- The opening is while his lightning falls.

Wood chips hit him twice as hard.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | ElecMan at the version beaten (V1, EX or SP) |
| ElecCross | In a CROSS run, for the rest of the run ([[Crosses]]); if the run holds it already, the next of his kind or one it lacks. In a Soul form, the Soul of his kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to ElecMan SP, and a win there pays his SP chip ([[Unlocks]]). With the code he also joins the [[Battle_Lab|Battle Lab]]'s list of foes, at the versions beaten. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- With ElecCross held he joins a [[Liberation_Missions|Liberation Mission]]'s team with the command MagnetBarrier.
- Once he has fallen as a guardian in any run, a run can start in ElecCross ([[Crosses#Starting_in_a_Cross]]).
- Where BN4's [[ThunderMan]] guards, his Guardian Data leaves ElecMan's chip.

## History

- {{v|0.1.0}}: a guardian.
- {{v|0.3.0}}: the Cross start: a run can begin in ElecCross once he has fallen.
- {{v|0.16.0}}: he joins a Liberation Mission's team with MagnetBarrier.
