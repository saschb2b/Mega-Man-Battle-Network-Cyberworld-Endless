---
title: DarkProto
summary: DarkProto of Battle Network 5 as a guardian in a run: where he stands with that game's ROM beside BN6's, how his version and HP are set by the act, and what his Guardian Data holds, ProtoSoul with it.
categories: Guardians, BN5_guardians
sources: docs/game/bosses/bn5-navis.md, docs/multirom/navis.md, docs/game/team-protoman.md, docs/game/meta/souls.md, docs/game/bosses/sequence.md, docs/game/meta/what-megaman-knows.md, src/layer/xguardian.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/core/run.c, src/core/pacing.c
hatnote: For Chaud's ProtoMan, see [[Rival]]; for BN6's guardian, see [[ProtoMan]].
image: shots/team-darkproto-card.png
caption: DarkProto's card in the Undernet
infobox:
  Kind: Guardian
  Game: Battle Network 5, Team ProtoMan
  ROM needed: BN6's, and Battle Network 5: Team Colonel (USA)
  Card: Blade of the Old Dark
  Guards: [[Undernet_(BN5)]]
  Acts: 5, and the deep acts' pool
  HP as fought:
  Act 5: 1500 (V3)
  Act 6: 1600 (V3)
  Later cycles: 1800 (SP)
  Soul: ProtoSoul
  Navi chip: A Sword chip of BN6's
  Since: {{v|0.24.0}}
---
**DarkProto** is a Navi of [[Team_ProtoMan|Team ProtoMan]], Battle Network 5's other version. In a run with [[Battle_Network_5|Team Colonel's ROM]] he can stand as a [[Guardians|guardian]] in the place of his Team Colonel partner, [[Colonel_(BN5)|Colonel]], at the end of an act that [[Undernet_(BN5)]] dresses. His title card calls him "Blade of the Old Dark", and beaten he gives ProtoSoul, a Soul that Team Colonel's MegaMan never had.

## Where he guards

BN5's net records pair each of Team Colonel's six with one of Team ProtoMan's, their SP versions roaming one map, and the pair shares the area here. Where the guardian of an act that [[Undernet_(BN5)]] dresses is [[Colonel_(BN5)|Colonel]], from act 2 a second coin of the seed puts DarkProto there in half the runs. BN5's Undernet is a deep act, so he comes from the deep acts' pool (acts 5 and 6), where every game's Navis that fit share the odds. He is no entrant of a [[Tournament|tournament]]'s rounds.

| Act | The act's band | Version | BN5's HP | Fought at |
| --- | --- | --- | --- | --- |
| 5 | 1100 to 1500 | V3 | 1600 | 1500 |
| 6 | 1200 to 2000 | V3 | 1600 | 1600 |
| Later cycles | Any | SP | 1800 | 1800 |

He is taken as every Navi of another game is: the lowest of V1 to V3 whose HP reaches the act's band, V2 at least from act 4 (from act 2 on the fourth [[Threat|threat]] rung), SP on later cycles. HP above the band's top is capped as he appears, so the version brings the attacks and the cap keeps the fight's length. Each notch of the Net's clock adds a tenth ([[Guardians#How_one_is_picked|how one is picked]]).

## Behavior

- **The battle.** He fights in BN6's battle engine: his BN5 battle code moved over and held against BN5's own battle frame by frame. So every Cross, Soul, Beast Out and DarkChip of the run comes into it, under the area's boss theme. His attacks and their damage are BN5's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them; in battle he carries BN5's own name for the version.
- **His words.** BN5's text is never copied: he speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "...So you're the one. Draw. This won't take long."
- **The net's rumor.** Before a first battle, a bystander on the act's first layer passes on his name and one line: "he's the old Net's ProtoMan, gone dark!"

## Strategy

MegaMan has no battle data in words on him yet: on his layer he names him and no more. The yellow panels that light before an attack, the net's own telegraph, are the guide.

He has no weak element; the Net Dealer stocks a hard hitter.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| A chip | A Sword chip of BN6's, as his own Navi chip is not in BN6's tables yet; the same at every meeting of the run |
| ProtoSoul | Unites with a Sword chip; in a SOUL BN5 run, for every battle of the rest of the run ([[Souls]]). In another form, the Cross or Soul of the same kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | |

ProtoSoul's charged shot is a WideSword. What it adds: reflect on B and Back; a charged Sword chip hits twice as hard and steps in. A Soul and a Cross are not worn together.

## Notes

- He is BN5's ProtoMan. The run calls him DarkProto, BN5's own name for his V2 (DarkProt in battle), at every version, to tell him from Chaud's ProtoMan, the run's [[Rival|rival]], and from BN6's guardian [[ProtoMan]].
- He was the last of the six moved into BN6's engine: his shield and blade are the chips' copies there.
- With his Soul held, ProtoMan joins a [[Liberation_Missions|Liberation Mission]]'s team with WideSwrd, and stands on the board in BN6's own body.

## History

- {{v|0.24.0}}: moved into BN6's engine; guards the Undernet and gives ProtoSoul.

## Gallery

![The battle](shots/team-darkproto.png)
![MegaMan in ProtoSoul](shots/soul-proto.png)
![ProtoSoul's charged sword](shots/soul-proto-slash.png)
