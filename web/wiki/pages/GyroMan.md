---
title: GyroMan
summary: GyroMan of Battle Network 5 as a guardian in a run: where he stands with that game's ROM beside BN6's, how his version and HP are set by the act, and what his Guardian Data holds, GyroSoul with it.
categories: Guardians, BN5_guardians
sources: docs/game/bosses/bn5-navis.md, docs/multirom/navis.md, docs/game/team-protoman.md, docs/game/meta/souls.md, docs/game/bosses/sequence.md, docs/game/meta/what-megaman-knows.md, src/layer/xguardian.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/core/run.c, src/core/pacing.c
infobox:
  Kind: Guardian
  Game: Battle Network 5, Team ProtoMan
  ROM needed: BN6's, and Battle Network 5: Team Colonel (USA)
  Card: Ace of the Skies
  Guards: [[Oran_Area]], for [[Green_Area]]
  Acts: From 2, in his partner's area; the deep acts' pool
  HP as fought:
  Act 2: 600 (V1)
  Act 3: 800 (V2)
  Act 4: 1300 (V3)
  Act 5: 1400 (V3)
  Act 6: 1400 (V3)
  Later cycles: 1800 (SP)
  Soul: GyroSoul
  Navi chip: A Wind chip of BN6's
  Since: {{v|0.24.0}}
---
**GyroMan** is a Navi of [[Team_ProtoMan|Team ProtoMan]], Battle Network 5's other version. In a run with [[Battle_Network_5|Team Colonel's ROM]] he can stand as a [[Guardians|guardian]] in the place of his Team Colonel partner, [[ShadowMan]], at the end of an act that [[Oran_Area]] dresses. His title card calls him "Ace of the Skies", and beaten he gives GyroSoul, a Soul that Team Colonel's MegaMan never had.

## Where he guards

BN5's net records pair each of Team Colonel's six with one of Team ProtoMan's, their SP versions roaming one map, and the pair shares the area here. Where the guardian of an act that [[Oran_Area]] dresses is [[ShadowMan]], from act 2 a second coin of the seed puts GyroMan there in half the runs. Never in act 1. In acts 5 and 6 the six join the one pool those acts draw from, none who already guarded an act of the run. He is no entrant of a [[Tournament|tournament]]'s rounds.

| Act | The act's band | Version | BN5's HP | Fought at |
| --- | --- | --- | --- | --- |
| 2 | 600 to 700 | V1 | 600 | 600 |
| 3 | 800 to 1000 | V2 | 800 | 800 |
| 4 | 1000 to 1300 | V3 | 1400 | 1300 |
| 5 | 1100 to 1500 | V3 | 1400 | 1400 |
| 6 | 1200 to 2000 | V3 | 1400 | 1400 |
| Later cycles | Any | SP | 1800 | 1800 |

He is taken as every Navi of another game is: the lowest of V1 to V3 whose HP reaches the act's band, V2 at least from act 4 (from act 2 on the fourth [[Threat|threat]] rung), SP on later cycles. HP above the band's top is capped as he appears, so the version brings the attacks and the cap keeps the fight's length. Each notch of the Net's clock adds a tenth ([[Guardians#How_one_is_picked|how one is picked]]).

## Behavior

- **The battle.** He fights in BN6's battle engine: his BN5 battle code moved over and held against BN5's own battle frame by frame. So every Cross, Soul, Beast Out and DarkChip of the run comes into it, under the area's boss theme. His attacks and their damage are BN5's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them; in battle he carries BN5's own name for the version.
- **On the net.** Team Colonel's ROM draws nothing of him on the net, so on the arena he stands in a HeelNavi's body and speaks without a face. In battle he is himself.
- **His words.** BN5's text is never copied: he speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Whirrr! Propeller's spinning! Try dodging me from up here!"
- **The net's rumor.** Before a first battle, a bystander on the act's first layer passes on his name and one line: "he fights from up in the sky!"

## Strategy

MegaMan has no battle data in words on him yet: on his layer he names him and no more. The yellow panels that light before an attack, the net's own telegraph, are the guide.

He has no weak element; the Net Dealer stocks a hard hitter.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| A chip | A Wind chip of BN6's, as his own Navi chip is not in BN6's tables yet; the same at every meeting of the run |
| GyroSoul | Unites with a Wind chip; in a SOUL BN5 run, for every battle of the rest of the run ([[Souls]]). In another form, the Cross or Soul of the same kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | |

GyroSoul's charged shot is a tornado three panels wide. What it adds: air and Float shoes; a Wind chip doubles the next chip. A Soul and a Cross are not worn together.

## Notes

- BN5's records pair Oran Area with GridMan too, but GridMan has no Soul and joins the deep acts' pool alone; Oran Area's second guardian is GyroMan.
- With his Soul held he joins a [[Liberation_Missions|Liberation Mission]]'s team with BombLiberation.

## History

- {{v|0.21.0}}: fights in BN6's engine; no run meets him yet.
- {{v|0.24.0}}: guards his partner's area and gives his Soul.
