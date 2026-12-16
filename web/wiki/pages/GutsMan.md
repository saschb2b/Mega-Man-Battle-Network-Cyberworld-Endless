---
title: GutsMan
summary: GutsMan of Battle Network 4 as a guardian in a run: where he stands with that game's ROM beside BN6's, how his version and HP are set by the act, and what his Guardian Data holds.
categories: Guardians, BN4_guardians
sources: docs/game/bosses/bn4-navis.md, docs/multirom/bn4-navis.md, docs/game/bosses/sequence.md, docs/game/tournament.md, src/layer/xguardian_bn4.c, src/layer/xguardian.c, src/core/run.c, src/core/pacing.c, src/core/rom.c
image: shots/bn4-guardian-card.png
caption: GutsMan's title card in ACDC Area
infobox:
  Kind: Guardian
  Game: Battle Network 4
  ROM needed: BN6's, and Battle Network 4: Red Sun or Blue Moon (USA)
  Card: The Pounding Fist
  Guards: [[ACDC_Area_(BN4)]], for [[Central_Area]]
  Acts: 1 and 2
  HP as fought:
  Act 1: 500 (V1)
  Act 2: 700 (V2)
  Soul: GutsSoul, in a SOUL BN4 run
  Navi chip: His own (V1, SP)
  Since: {{v|0.21.0}}
---
**GutsMan** is a Navi of Battle Network 4 who guards a run where [[Battle_Network_4|BN4's ROM]] is beside BN6's: a [[Guardians|guardian]] at the end of an act that [[ACDC_Area_(BN4)]] dresses, fought in BN6's battle engine. His title card reads "The Pounding Fist". His Guardian Data gives his own Navi chip, and a power by the run's [[Forms|form]]: GutsSoul in SOUL BN4, else the Cross or Soul of his kind.

## Where he guards

BN4's net records place its Navis, and here he guards the area BN4 sets him in. On the guardian layer of an act that [[ACDC_Area_(BN4)]] dresses (acts 1 and 2) he stands in half the runs, by a coin of the run's seed. The area holds [[AquaMan]] too, and a coin picks between them. Without BN4's ROM, or on a New 3DS whose memory leaves it unread, BN6's guardian stands there.

| Act | The act's band | Version | BN4's HP | Fought at |
| --- | --- | --- | --- | --- |
| 1 | 400 to 600 | V1 | 500 | 500 |
| 2 | 600 to 700 | V2 | 900 | 700 |

He is taken as every Navi of another game is: the lowest of V1 to V3 whose HP reaches the act's band, V2 at least from act 4 (from act 2 on the fourth [[Threat|threat]] rung), SP on later cycles. HP above the band's top is capped as he appears, so the version brings the attacks and the cap keeps the fight's length. Each notch of the Net's clock adds a tenth ([[Guardians#How_one_is_picked|how one is picked]]).

## Behavior

- **The battle.** He fights in BN6's battle engine: his BN4 battle code moved over and held against BN4's own battle frame by frame. So every Cross, Soul, Beast Out and DarkChip of the run comes into it, under the area's boss theme. His attacks and their damage are BN4's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them; in battle he carries BN4's own name for the version.
- **On the net.** He stands in his own BN4 overworld sprite and speaks with his own BN4 face, read from the player's BN4 ROM. BN4's sprites hold no log-in animation, so he shows and goes with BN6's beam alone; and BN4 draws its Navis in four diagonals, so he stands in the one nearest MegaMan.
- **His card and words.** The title card carries BN4's mark for his version (V2, V3, SP). He speaks lines written for this game; a first meeting's is the older Net's Navis' line, BN4 being the same older Net as BN5. The battle keeps BN4's backdrop.

## Strategy

MegaMan has no battle data in words on him yet: on his layer he names him and no more. The yellow panels that light before an attack, the net's own telegraph, are the guide.

He has no weak element; the Net Dealer stocks a hard hitter.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | His own, registered in BN6's chip tables: BN4's V1 of him in the first three acts, his SP from the fourth; in the folder's code or `*` |
| A power | By the run's form: GutsSoul in SOUL BN4, else the Cross or Soul of his kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | |

## Notes

- His is the one BN4 Navi chip that plays in BN6's battles so far, so his Guardian Data gives it: his V1 in the first three acts, his SP from the fourth.
- His BN4 sprite has no log-in animation. A CONTINUE at his Guardian Data once waited on one that was not there, and he stood unseen on his data; he now shows and goes with the beam.
- He can also be an entrant in a [[Tournament|tournament]]'s rounds.
- He keeps a record across runs, as every guardian does.

## History

- {{v|0.20.0}}: moved into BN6's battle engine.
- {{v|0.21.0}}: guards his area.
- {{v|0.22.0}}: his Guardian Data can be taken after a CONTINUE; he stands turned to MegaMan.

## Gallery

![On his arena, with his BN4 face](shots/bn4-gutsman-faces.png)
![The battle](shots/bn4-gutsman.png)
![His Guardian Data](shots/bn4-gutsman-data.png)
