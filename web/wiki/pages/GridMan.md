---
title: GridMan
summary: GridMan of Battle Network 5 as a guardian in a run: where he stands with that game's ROM beside BN6's, how his version and HP are set by the act, and what his Guardian Data holds.
categories: Guardians, BN5_guardians
sources: docs/game/bosses/bn5-navis.md, docs/multirom/navis.md, docs/game/team-protoman.md, docs/game/meta/souls.md, docs/game/bosses/sequence.md, docs/game/meta/what-megaman-knows.md, src/layer/xguardian.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/core/run.c, src/core/pacing.c
image: shots/bn5-gridman-card.png
caption: GridMan's card in the Undernet
infobox:
  Kind: Guardian
  Game: Battle Network 5, Nebula
  ROM needed: BN6's, and Battle Network 5: Double Team DS (USA)
  Card: Bulldozer of Nebula
  Guards: The Undernet's and the Graveyard's acts
  Acts: 5 and 6 alone
  HP as fought:
  Act 5: 1500 (V3)
  Act 6: 1600 (V3)
  Later cycles: 2000 (SP)
  Soul: None
  Navi chip: His own (V1, SP)
  Since: {{v|0.21.0}}
---
**GridMan** is one of Nebula's Navis in Battle Network 5's story. In a run with [[Battle_Network_5|BN5's ROM]] he is a [[Guardians|guardian]] of the deep acts alone, the Undernet's and the Graveyard's (acts 5 and 6). His title card calls him "Bulldozer of Nebula". He has no Soul to give: beating him pays his Navi chip.

## Where he guards

BN5's net records set him on Oran Area 2. In a run he joins no surface act's coin, only the deep acts' pool: the Undernet's and the Graveyard's acts (5 and 6) draw their guardian from BN6's own Navis, Team Colonel's six, their partners and BN4's that fit the band, each as likely. A guardian without a Soul in a surface coin would be a worse roll for the same fight and would lower the Souls' odds; in the deep acts, where few battles are left to serve a Soul, he is variety and nothing more. His version follows the band.

| Act | The act's band | Version | BN5's HP | Fought at |
| --- | --- | --- | --- | --- |
| 5 | 1100 to 1500 | V3 | 1600 | 1500 |
| 6 | 1200 to 2000 | V3 | 1600 | 1600 |
| Later cycles | Any | SP | 2000 | 2000 |

He is taken as every Navi of another game is: the lowest of V1 to V3 whose HP reaches the act's band, V2 at least from act 4 (from act 2 on the fourth [[Threat|threat]] rung), SP on later cycles. HP above the band's top is capped as he appears, so the version brings the attacks and the cap keeps the fight's length. Each notch of the Net's clock adds a tenth ([[Guardians#How_one_is_picked|how one is picked]]).

## Behavior

- **The battle.** He fights in BN6's battle engine: his BN5 battle code moved over and held against BN5's own battle frame by frame. So every Cross, Soul, Beast Out and DarkChip of the run comes into it, under the area's boss theme. His attacks and their damage are BN5's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them; in battle he carries BN5's own name for the version.
- **On the net.** His overworld sprite in BN5's lists is not read yet, so on the arena he stands in a HeelNavi's body and speaks without a face. In battle he is himself.
- **His words.** BN5's text is never copied: he speaks lines written for this game, chosen by a record of his own with MegaMan.

## Strategy

MegaMan has no battle data in words on him yet: on his layer he names him and no more. The yellow panels that light before an attack, the net's own telegraph, are the guide.

He has no weak element; the Net Dealer stocks a hard hitter.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | His own, registered in BN6's chip tables: BN5's V1 of him in the first three acts, his SP from the fourth; in the folder's code or `*` |
| A Soul | None |
| A full heal | |
| A draft of three [[NaviCust]] programs | |

## Notes

- He keeps a rival record of his own across runs.

## History

- {{v|0.21.0}}: joins the pool of acts 5 and 6.

## Gallery

![The battle](shots/bn5-gridman.png)
![His Navi chip](shots/bn5-gridman-chip.png)
