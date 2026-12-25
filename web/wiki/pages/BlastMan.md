---
title: BlastMan
summary: BlastMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
image: shots/guardian.png
caption: BlastMan's title card in Robot Control Comp
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: The Living Blast
  Element: Fire
  Weak to: Aqua
  In the pools of: Central Area, RoboDog Comp, Lab Comps, Robot Control Comp, ACDC HP
  Acts, first trip: 1
  HP:
  Act 1: 400 (V1)
  Later cycles: 1400 (SP)
  Cross: None
  Navi chip: BlastMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**BlastMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Fire Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "The Living Blast". With 400 HP he is the lightest of the seventeen, and a first trip through the Net meets him in its first act alone.

## Where he guards

BlastMan is in the pool of [[Central_Area]], [[RoboDog_Comp]], [[Lab_Comps]], [[Robot_Control_Comp]] and [[ACDC_HP]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 1 | 400 to 600 | V1 | 400 |
| Later cycles, the Secret Area | Any | SP | 1400 |

No version of his fits acts 2, 3, 4, 5 and 6, so he stays out of them while another Navi fits. Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against BlastMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. BN6's two metal cubes stand on the field, and the only shelter from his hot wind is behind one. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. Gregar draws that sprite only towards the camera (its story never turns him away), so where the arena would face him up into the screen he stands turned down-left or down-right instead. His sprite has no log-in: he shows with the beam and leaves by his own log-out.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Kwohohoho... A visitor! I'll burn you to cinders!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "he leaves nothing but craters!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that BlastMan can't stand Aqua, and keeps two of a chip of that kind first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- His bombs roll down MegaMan's row and burst, and his flames dash along it.
- His fire wall sweeps MegaMan's side column by column: step off the yellow panels.
- He hovers still while he throws bombs. That is the time to strike.

Aqua chips hit him twice as hard.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | BlastMan at the version beaten (V1, EX or SP) |
| A Cross or a Soul | None of his own: by the run's form, the one of his kind, else one the run lacks ([[Forms#The_FORM_row]]) |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to BlastMan SP, and a win there pays his SP chip ([[Unlocks]]). The [[Battle_Lab|Battle Lab]] can copy each version as soon as MegaMan faces it, even on a loss. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- He is one of the six Navis a [[Battles|Server]] can hold at SP from act 4.
- His Navi chip is one of the three in the Navi [[Starting_folders|starting folder]]. Deleting him, a Fire guardian, opens the Tide folder.
- Act 1 takes BlastMan, DiveMan or SpoutMan, each as likely. The opening areas' own pool had made him a playtester's first guardian six runs running.

## History

- {{v|0.1.0}}: a guardian; act 1 takes him, DiveMan or SpoutMan alike.
- {{v|0.9.0}}: he stands in his own sprite, turned towards the camera, where he had stood in a HeelNavi's body.
- {{v|0.24.0}}: his chip in the Navi starting folder; his fall opens the Tide folder.
- {{v|0.30.0}}: BN6's two metal cubes stand on his field, where it had been bare.

## Gallery

![On his arena, the run saved at its door](shots/guardian-blastman.png)
![His first words](shots/guardian-talk.png)
![MegaMan steps up beside him](shots/guardian-meet.png)
![CONTINUE from the arena's door shows his card again](shots/continue-door-card.png)
