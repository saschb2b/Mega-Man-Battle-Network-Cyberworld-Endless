---
title: ChargeMan
summary: ChargeMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds (ChargeCross) and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Engine of Ruin
  Element: Fire
  Weak to: Aqua
  In the pools of: Central Area, Green Area, Robot Control Comp, ACDC HP
  Acts, first trip: 3, 4, 5 and 6
  HP:
  Act 3: 1000 (V1)
  Act 4: 1000 (V1)
  Act 5: 1500 (EX)
  Act 6: 1500 (EX)
  Later cycles: 2000 (SP)
  Cross: ChargeCross
  Navi chip: ChargeMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**ChargeMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Fire Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Engine of Ruin". His 1000 HP closes the third act's band and opens the fourth's, so he guards both at V1; in the fifth and sixth he comes at EX, 1500.

## Where he guards

ChargeMan is in the pool of [[Central_Area]], [[Green_Area]], [[Robot_Control_Comp]] and [[ACDC_HP]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 3 | 800 to 1000 | V1 | 1000 |
| 4 | 1000 to 1300 | V1 | 1000 |
| 5 | 1100 to 1500 | EX | 1500 |
| 6 | 1200 to 2000 | EX | 1500 |
| Later cycles, the Secret Area | Any | SP | 2000 |

Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against ChargeMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. He logs in as BN6's Navis do on the net, BN6's beam rising beside his sprite's own log-in, and strikes his signature pose under the title card.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Choo, choo!! Departure time! Next stop, your deletion!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "he flattens anything on his tracks!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that ChargeMan can't stand Aqua, and keeps two of a chip of that kind first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- He rams down MegaMan's row like a train, and his coal bombs burst on the lit panels.
- His freight cars follow in the other two rows, a column or two behind, and block chips.
- Once he has passed, step into his row: the cars never follow there.
- Hit him as he pulls back in.

Aqua chips hit him twice as hard.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | ChargeMan at the version beaten (V1, EX or SP) |
| ChargeCross | In a CROSS run, for the rest of the run ([[Crosses]]); if the run holds it already, the next of his kind or one it lacks. In a Soul form, the Soul of his kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to ChargeMan SP, and a win there pays his SP chip ([[Unlocks]]). The [[Battle_Lab|Battle Lab]] can copy each version as soon as MegaMan faces it, even on a loss. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- With ChargeCross held he joins a [[Liberation_Missions|Liberation Mission]]'s team with the command BombLiberation.
- Once he has fallen as a guardian in any run, a run can start in ChargeCross ([[Crosses#Starting_in_a_Cross]]).
- Once a cycle he stands at an act's first exit pad himself, no copy, with BN6's train, and MegaMan drives it to the guardian's layer ([[Area_games#ChargeMan's_train]]).
- A playtester stepped into another row as the train passed, ran into a car and was deleted by him twice; the battle data's line on the cars is for that.

## History

- {{v|0.1.0}}: a guardian.
- {{v|0.3.0}}: the Cross start; his battle data says where to stand when his train comes.
- {{v|0.16.0}}: he joins a Liberation Mission's team with BombLiberation.
- {{v|0.30.0}}: his train stops once a cycle.

## Gallery

![ChargeMan on a Liberation Mission's board](shots/liberation-chargeman.png)
