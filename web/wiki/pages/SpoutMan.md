---
title: SpoutMan
summary: SpoutMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds (SpoutCross) and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Keeper of Tides
  Element: Aqua
  Weak to: Elec
  In the pools of: Seaside Area, Aquarium Comp
  Acts, first trip: 1, 2, 4, 5 and 6
  HP:
  Act 1: 600 (V1)
  Act 2: 600 (V1)
  Act 4: 1300 (EX)
  Act 5: 1300 (EX)
  Act 6: 1300 (EX)
  Later cycles: 1700 (SP)
  Cross: SpoutCross
  Navi chip: SpoutMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**SpoutMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Aqua Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Keeper of Tides". His 600 HP sits where the first act's band ends and the second's begins, so he can guard either, and his EX fits every act from the fourth.

## Where he guards

SpoutMan is in the pool of [[Seaside_Area]] and [[Aquarium_Comp]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 1 | 400 to 600 | V1 | 600 |
| 2 | 600 to 700 | V1 | 600 |
| 4 | 1000 to 1300 | EX | 1300 |
| 5 | 1100 to 1500 | EX | 1300 |
| 6 | 1200 to 2000 | EX | 1300 |
| Later cycles, the Secret Area | Any | SP | 1700 |

No version of his fits act 3, so he stays out of it while another Navi fits. Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against SpoutMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** Gregar's ROM holds him as a foe but has no overworld sprite and no face of him: he is one of Falzar's five. So he stands on the arena in his battle sprite, mirrored to face MegaMan, logs in by BN6's battle warp-in, and speaks with a portrait the game frames from that same battle sprite on a ground of his title card's colour.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "D-Don't come closer, drip! I-I'll wash you away!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "he floods the whole field!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that SpoutMan can't stand Elec, and keeps two of a chip of that kind first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- His bubbles burst over MegaMan's panels, and his hose sprays the lit ones.
- When he whirls on MegaMan's side, stand two panels away: his arms reach his corners too, and those panels do not light.
- He blows his bubbles from up close. A sword reaches him then.

Elec chips hit him twice as hard.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | SpoutMan at the version beaten (V1, EX or SP) |
| SpoutCross | In a CROSS run, for the rest of the run ([[Crosses]]); if the run holds it already, the next of his kind or one it lacks. In a Soul form, the Soul of his kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to SpoutMan SP, and a win there pays his SP chip ([[Unlocks]]). With the code he also joins the [[Battle_Lab|Battle Lab]]'s list of foes, at the versions beaten. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- Deleting him, an Aqua guardian, opens the Storm [[Starting_folders|starting folder]].
- A [[Glitch_layer|glitch layer]]'s copy can stand in his shape.
- The Japanese games call him AquaMan; Battle Network 4's [[AquaMan]] is a guardian of his own here, and where he guards he leaves SpoutMan's chip.

## History

- {{v|0.1.0}}: joins Seaside Area's guardians.
- {{v|0.6.0}}: MegaMan warns that his whirl reaches his corners.
- {{v|0.9.0}}: he stands in his battle sprite and speaks with a face, where he had stood as a HeelNavi.
- {{v|0.24.0}}: his Guardian Data gives SpoutCross.

## Gallery

![A glitch layer's copy standing as SpoutMan](shots/glitch-copy-spoutman.png)
