---
title: HeatMan
summary: HeatMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds (HeatCross) and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
image: shots/heatman-29.png
caption: HeatMan in Seaside Area
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Flame of the Expo
  Element: Fire
  Weak to: Aqua
  In the pools of: Seaside Area, Undernet, Robot Control Comp, ACDC HP
  Acts, first trip: 2, 5 and 6
  HP:
  Act 2: 700 (V1)
  Act 5: 1500 (EX)
  Act 6: 1500 (EX)
  Later cycles: 1900 (SP)
  Cross: HeatCross
  Navi chip: HeatMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**HeatMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Fire Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Flame of the Expo". He guards a second act at 700 HP; his EX, at 1500, is too heavy for the fourth and returns in the fifth and sixth.

## Where he guards

HeatMan is in the pool of [[Seaside_Area]], [[Undernet]], [[Robot_Control_Comp]] and [[ACDC_HP]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 2 | 600 to 700 | V1 | 700 |
| 5 | 1100 to 1500 | EX | 1500 |
| 6 | 1200 to 2000 | EX | 1500 |
| Later cycles, the Secret Area | Any | SP | 1900 |

No version of his fits acts 3 and 4, so he stays out of them while another Navi fits. Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against HeatMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. He logs in as BN6's Navis do on the net, BN6's beam rising beside his sprite's own log-in, and strikes his signature pose under the title card.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Hoo! I'm all fired up! C'mon, MegaMan! Take the heat!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "his fire never goes out!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that HeatMan can't stand Aqua, and keeps two of a chip of that kind first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- His fire tower comes with no yellow warning and turns into MegaMan's row: sidestep it late.
- His flamethrower sweeps the lit row.
- A shadow under MegaMan means he is leaping there.
- He stays at the back while his fire burns, which is the time to strike.

Aqua chips hit him twice as hard.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | HeatMan at the version beaten (V1, EX or SP) |
| HeatCross | In a CROSS run, for the rest of the run ([[Crosses]]); if the run holds it already, the next of his kind or one it lacks. In a Soul form, the Soul of his kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to HeatMan SP, and a win there pays his SP chip ([[Unlocks]]). The [[Battle_Lab|Battle Lab]] can copy each version as soon as MegaMan faces it, even on a loss. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- Deleting him, a Fire guardian, opens the Tide [[Starting_folders|starting folder]]; deleting any guardian in his Cross opens Ember.
- With HeatCross held he joins a [[Liberation_Missions|Liberation Mission]]'s team with the command Napalm.
- Once he has fallen as a guardian in any run, the setup's Cross row can start a run in HeatCross ([[Crosses#Starting_in_a_Cross]]).

## History

- {{v|0.1.0}}: a guardian; act 2 takes one of 600 to 700 HP (him, SpoutMan or CircusMan).
- {{v|0.2.0}}: his battle data says his fire tower crawls in unlit and turns into the row.
- {{v|0.3.0}}: the Cross start: a run can begin in HeatCross once he has fallen.
- {{v|0.16.0}}: he joins a Liberation Mission's team with Napalm.
- {{v|0.24.0}}: his fall opens the Tide folder, a win in his Cross the Ember folder.
