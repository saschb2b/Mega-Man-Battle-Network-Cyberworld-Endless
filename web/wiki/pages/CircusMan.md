---
title: CircusMan
summary: CircusMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Ringmaster of Fear
  Element: None
  Weak to: Nothing
  In the pools of: RoboDog Comp, Aquarium HP, CopyBot's Comp
  Acts, first trip: 2, 4, 5 and 6
  HP:
  Act 2: 700 (V1)
  Act 4: 1200 (EX)
  Act 5: 1200 (EX)
  Act 6: 1200 (EX)
  Later cycles: 1600 (SP)
  Cross: None
  Navi chip: CircusMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**CircusMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Ringmaster of Fear". He guards a second act at 700 HP, and his EX, at 1200, fits every act from the fourth.

## Where he guards

CircusMan is in the pool of [[RoboDog_Comp]], [[Aquarium_HP]] and [[CopyBot's_Comp]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 2 | 600 to 700 | V1 | 700 |
| 4 | 1000 to 1300 | EX | 1200 |
| 5 | 1100 to 1500 | EX | 1200 |
| 6 | 1200 to 2000 | EX | 1200 |
| Later cycles, the Secret Area | Any | SP | 1600 |

No version of his fits act 3, so he stays out of it while another Navi fits. Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against CircusMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. He logs in as BN6's Navis do on the net, BN6's beam rising beside his sprite's own log-in.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Ahoo, hoo, hoo! Welcome, welcome! You're the star of my show!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "he runs his show from the back!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that he has no weak element, and keeps two of a hard hitter first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- He claps down on a lit column, and his lion leaps down the row of the burning hoop.
- If the panel under MegaMan lights, his tent is coming: it falls in half a second, and there is no way out once it has. The game marks that panel over MegaMan, whose feet would hide it.
- A chip used while he is gone finds no target. Do not start a chip that keeps firing as he fades.
- He stays at the back, so bring chips that reach.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | CircusMan at the version beaten (V1, EX or SP) |
| A Cross or a Soul | None of his own: by the run's form, the one of his kind, else one the run lacks ([[Forms#The_FORM_row]]) |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to CircusMan SP, and a win there pays his SP chip ([[Unlocks]]). With the code he also joins the [[Battle_Lab|Battle Lab]]'s list of foes, at the versions beaten. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- He has no weak element. The Net Dealer says so and stocks a hard hitter; where the act's viruses share a weakness, he names that too.
- He is one of the six Navis a [[Battles|Server]] can hold at SP from act 4, and his Navi chip is one of the three in the Navi [[Starting_folders|starting folder]].
- Where BN4's [[Roll]] guards, her Guardian Data leaves CircusMan's chip: a summoner's for a summoner.

## History

- {{v|0.1.0}}: a guardian of the second act.
- {{v|0.5.0}}: his battle data names the tell that shows: he fades from his panel before the tent.
- {{v|0.6.0}}: the tent's panel is marked over MegaMan as it comes.
- {{v|0.8.0}}: the tent's marker stays on the field.
- {{v|0.9.0}}: his battle data says how fast the tent falls.
- {{v|0.24.0}}: his chip in the Navi starting folder.
