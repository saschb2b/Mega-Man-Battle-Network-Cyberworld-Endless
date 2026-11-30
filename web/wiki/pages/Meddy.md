---
title: Meddy
summary: Meddy of Battle Network 5 as a guardian in a run: where she stands with that game's ROM beside BN6's, how her version and HP are set by the act, and what her Guardian Data holds, MeddySoul with it.
categories: Guardians, BN5_guardians
sources: docs/game/bosses/bn5-navis.md, docs/multirom/navis.md, docs/game/team-protoman.md, docs/game/meta/souls.md, docs/game/bosses/sequence.md, docs/game/meta/what-megaman-knows.md, src/layer/xguardian.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/core/run.c, src/core/pacing.c
image: shots/team-meddy.png
caption: Meddy in battle
infobox:
  Kind: Guardian
  Game: Battle Network 5, Team ProtoMan
  ROM needed: BN6's, and Battle Network 5: Team Colonel (USA)
  Card: Nurse of the Old Net
  Guards: [[End_Area]], for [[Seaside_Area]]
  Acts: From 2, in her partner's area; the deep acts' pool
  HP as fought:
  Act 2: 700 (V1)
  Act 3: 900 (V1)
  Act 4: 1100 (V2)
  Act 5: 1100 (V2)
  Act 6: 1500 (V3)
  Later cycles: 1800 (SP)
  Soul: MeddySoul
  Navi chip: A Recovery chip of BN6's
  Since: {{v|0.24.0}}
---
**Meddy** is a Navi of [[Team_ProtoMan|Team ProtoMan]], Battle Network 5's other version. In a run with [[Battle_Network_5|Team Colonel's ROM]] she can stand as a [[Guardians|guardian]] in the place of her Team Colonel partner, [[ToadMan]], at the end of an act that [[End_Area]] dresses. Her title card calls her "Nurse of the Old Net", and beaten she gives MeddySoul, a Soul that Team Colonel's MegaMan never had.

## Where she guards

BN5's net records pair each of Team Colonel's six with one of Team ProtoMan's, their SP versions roaming one map, and the pair shares the area here. Where the guardian of an act that [[End_Area]] dresses is [[ToadMan]], from act 2 a second coin of the seed puts Meddy there in half the runs. Never in act 1. In acts 5 and 6 the six join the one pool those acts draw from, none who already guarded an act of the run. She is no entrant of a [[Tournament|tournament]]'s rounds.

| Act | The act's band | Version | BN5's HP | Fought at |
| --- | --- | --- | --- | --- |
| 2 | 600 to 700 | V1 | 900 | 700 |
| 3 | 800 to 1000 | V1 | 900 | 900 |
| 4 | 1000 to 1300 | V2 | 1100 | 1100 |
| 5 | 1100 to 1500 | V2 | 1100 | 1100 |
| 6 | 1200 to 2000 | V3 | 1500 | 1500 |
| Later cycles | Any | SP | 1800 | 1800 |

She is taken as every Navi of another game is: the lowest of V1 to V3 whose HP reaches the act's band, V2 at least from act 4 (from act 2 on the fourth [[Threat|threat]] rung), SP on later cycles. HP above the band's top is capped as she appears, so the version brings the attacks and the cap keeps the fight's length. Each notch of the Net's clock adds a tenth ([[Guardians#How_one_is_picked|how one is picked]]).

## Behavior

- **The battle.** She fights in BN6's battle engine: her BN5 battle code moved over and held against BN5's own battle frame by frame. So every Cross, Soul, Beast Out and DarkChip of the run comes into it, under the area's boss theme. Her attacks and their damage are BN5's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them; in battle she carries BN5's own name for the version.
- **On the net.** Team Colonel's ROM draws nothing of her on the net, so on the arena she stands in a HeelNavi's body and speaks without a face. In battle she is herself.
- **Her words.** BN5's text is never copied: she speaks lines written for this game, chosen by her record with MegaMan. At a first meeting: "Oh my, you look unwell! Time for your treatment!"
- **The net's rumor.** Before a first battle, a bystander on the act's first layer passes on her name and one line: "her medicine is no cure!"

## Strategy

MegaMan has no battle data in words on her yet: on her layer he names her and no more. The yellow panels that light before an attack, the net's own telegraph, are the guide.

She has no weak element; the Net Dealer stocks a hard hitter.

## Rewards

Beaten, she leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| A chip | A Recovery chip of BN6's, as her own Navi chip is not in BN6's tables yet; the same at every meeting of the run |
| MeddySoul | Unites with a Recovery chip; in a SOUL BN5 run, for every battle of the rest of the run ([[Souls]]). In another form, the Cross or Soul of the same kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | |

MeddySoul's charged shot is a capsule bomb. What it adds: two capsules on the Custom screen that add an effect to a chip. A Soul and a Cross are not worn together.

## Notes

- Her Guardian Data's chip is a Recovery chip of BN6's, by the kind of its name in BN5.
- End Area's four (NumberMan, ToadMan, SearchMan, Meddy) are each as likely where a BN5 Navi guards its act 2.
- With her Soul held she joins a [[Liberation_Missions|Liberation Mission]]'s team, with no command of her own yet.

## History

- {{v|0.21.0}}: fights in BN6's engine; no run meets her yet.
- {{v|0.24.0}}: guards her partner's area and gives her Soul.

## Gallery

![On her arena, in a HeelNavi's body](shots/team-meddy-map.png)
![MegaMan in MeddySoul](shots/soul-meddy.png)
![MeddySoul's capsules on the Custom screen](shots/soul-meddy-capsules.png)
