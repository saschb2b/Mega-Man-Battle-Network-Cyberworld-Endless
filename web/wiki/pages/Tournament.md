---
title: Tournament
summary: A tournament is a rare event on a layer in Battle Network 4's manner: a Mr.Prog runs one off the way, three Navis in a row on BN4's own bracket screen, entered once or left alone; a loss leaves 1 HP, the prize is the champion's, and each one a run wins makes the next a bigger one.
categories: Events
sources: docs/game/tournament.md, docs/multirom/bn4-tournament.md, docs/multirom/bn4.md, docs/research/sources.md, docs/GUIDE.md, src/core/run_tourney.c, src/layer/bracket.c, src/layer/tourney_words.c, src/director/tourney.c
redirects: Tournaments, Bracket
image: shots/bn4-bracket.png
caption: BN4's bracket before round 1: MegaMan and seven Navis of BN6, BN5 and BN4
infobox:
  Kind: An optional event on a layer, off the way
  Comes: An act's first layer, from act 2
  How often: About one act in four; 4 short runs in 10 hold one
  Needs: [[Battle_Network_4|Battle Network 4: Red Sun or Blue Moon]]
  Pays: Its champion alone: Navi chips by its rank and a full heal
  A loss: 1 HP and out; the run goes on
  Since: {{v|0.20.0}}
---
The **tournament** is a rare event on a layer in *Battle Network 4*'s manner. A Mr.Prog runs it on a ring of its own, off the way, as ProtoMan waits for his [[Rival|duel]]. It is entered once or left alone. Entered, it is three Navis in a row on BN4's own bracket screen, MegaMan's HP carried from round to round. A round lost leaves him with 1 HP and out of it, and the [[Run|run]] goes on. Only its champion is paid, and each tournament a run wins makes the next one bigger. It needs the BN4 ROM beside BN6's ([[Battle_Network_4]]).

## Where one stands

- **An [[Acts|act]]'s first layer**, from act 2 on, on a ring: a small platform by one bridge with BN4's hologram projector at its back, the Mr.Prog and a Navi who came to watch. The rival's duel keeps each act's second layer and the [[Guardians|guardian]] the third.
- **Rarely:** one act in four, by the run's seed. About 4 short runs in 10 hold one, 1 in 16 two; the [[Endless_Net|endless net]] about three in two cycles.
- **Never** at the Nest, on a guardian's layer, on a side layer, or on the layer whose exit pad leads to the run's [[Glitch_layer|Glitch layer]]. It may share its layer with a [[Virus_Battler]].

In [[Lan's_HP]], the ROUTE screen's row of a way whose first layer holds one says "Tournament", and MegaMan's read of it "A crowd of Navis' signals!". The Tournament switch on the [[Unlocks#Extras|EXTRAS page]] of the run's setup leaves it out. Nothing is rolled as the act goes: where it stands and who is in it are the seed's, and a reset or a CONTINUE changes none of it.

## The ring

The ring carries BN4's own tournament venue. Its hologram projector stands at the back, read from the BN4 ROM, and it is the venue's by the tournament's rank: the DenDome's red and yellow machine, the Eagle Tournament's gold one, the Red Sun Tournament's white one. Over it stands a hologram of the first opponent in cyan. Checking the projector opens BN4's bracket with every entrant on it, to study before answering; leaving it enters nothing. BN4's pairings board is not there: it is wall art, and a net layer has no wall.

## The question

The Mr.Prog says its terms: its title, three rounds in a row with no patch-up, who is back for a rematch, what its champion takes, and that there is one try. Then "ENTER THE TOURNAMENT?", with the cursor on No.

- **No** costs nothing and leaves him standing. A later talk on the layer is a box and the question.
- **Yes** saves the run and opens BN4's bracket. From there the tournament is fought to its end, and he asks no second time.

## The rounds

![Round 1's card, then the battle on BN6's Custom screen](clips/bn4-tourney.gif)

BN4's bracket opens with every entrant on it. Then, three times: a title card ("Round 1" over the Navi's name), no words, his battle at once, and the bracket again with the round settled. No Navi of a round stands on the layer's map.

Each round is BN6's own battle with its own Custom screen, so the folder's Recovery chips, a [[Souls|Soul]], a [[Crosses|Cross]] and [[Beast_Out|BeastOut]] come anew each round. They are the only heal there is: MegaMan begins each round with the [[HP]] the last one left him, and the PET does not open between rounds. A round's results screen pays nothing.

### A round lost

A lost round is not the run's end. The blow that would delete MegaMan is taken short of it, as in ProtoMan's netbattle: he keeps 1 HP, the bracket shows his plate dark and the Navi he fell to going through, and he is out with no prize. Leaving a round's battle forfeits the same way, with the HP he has. The run goes on from the layer ([[Deletion]] is for every other battle).

### A quit

The Yes is the tournament's one save. A quit or a crash anywhere in it comes back into it: the bracket, round 1 again with the HP and chips MegaMan walked in with. A loss is kept at once, and a win once its prize is given.

## How it evolves

A run's tournaments climb BN4's own four titles, by the tournaments it has **won**:

| Rank | Title (Red Sun / Blue Moon) | Rounds, of the act's guardian's HP | Its champion takes |
| --- | --- | --- | --- |
| 1 | The Den Battle Tournament / City Battle | about 55%, 75%, 90% | The final's Navi chip, a full heal |
| 2 | The Eagle Tournament / Hawk | about 65%, 85%, 105% | The last two rounds' Navi chips, a full heal |
| 3 | The Red Sun Tournament / Blue Moon | about 75%, 95%, 110% | All three Navi chips, a full heal |
| 4 | The Free Tournament | about 85%, 105%, 125% | All three, a full heal |

- **Only a win moves a run up.** A tournament lost or left alone is the same title again the next time one is found. The Free Tournament repeats.
- **The rematch:** the Navi beaten in the last final won is back in the next bracket's second round, at a stronger version, and the Mr.Prog announces him.
- **The Mr.Prog remembers:** he greets a returning champion by the title held.

A Navi of BN6's comes at the version whose HP fits his round, never with his HP cut. BN5's and BN4's Navis come at the lowest version that reaches the round's floor, held to its top. In later cycles of the endless net the rounds are a version under the guardians' SP.

## The entrants

All three come from the run's seed and the act: every Navi whose HP at some version fits his round is as likely as any other, wherever he is from. None is the act's guardian, who waits in his arena as in any act.

| From | Navis |
| --- | --- |
| BN6 | Its guardian Navis, all but ProtoMan |
| BN5, where its ROM is read | Its six guardian Navis |
| BN4 | GutsMan, ThunderMan, WindMan, FireMan, SearchMan, AquaMan, WoodMan, JunkMan, Roll, BurnerMan, SparkMan, TopMan, ColdMan, MetalMan, KendoMan and VideoMan |

No Navi stands twice in a bracket, and none the run has met as a guardian, nor the act's own, wherever another fits. A round's Navi stays free to guard a later act. ProtoMan is never an entrant (he is the [[Rival|rival]]'s), nor Bass, the Cybeast or a Darkloid.

## The bracket screen

![The bracket after round 1: the winners moved up, the beaten greyed out](shots/bn4-bracket-after.png)

The screen is BN4's own, moved into BN6 and run there, not a copy drawn by the engine. It is BN4's bracket of eight: MegaMan, the three he fights and four more Navis of the pool, who lose their matches as the rounds go. Its title is BN4's by the tournament's rank. After the final it shows MegaMan's plate under the CHAMPION crown: BN4 has no other screen for a winner that the project has found.

BN4's screen has plates for BN4's own Navis and MegaMan alone. The faces of BN6's and BN5's Navis are made for it from the player's ROMs as the game starts; none is in the download.

## What it pays

- **Its champion:** the Navi chips of its rank (the table above), at the versions fought, and a full heal. A round won with [[DarkChips#Dark_victories|dark power]] over a Navi of BN5's or BN4's pays his DS chip.
- **A round:** nothing. Its results screen is BN6's own with its reward held back.
- **Memory:** each Navi fought counts as met, and later cards name him. Winning one also earns MegaMan's Tournament colours.

There is no cash-out between rounds: that is the [[Virus_Battler]]'s verb.

## Differences from Battle Network 4

BN4 sets a scenario before each round (an opponent's trouble, an errand) and draws its brackets at random; players liked the fights and reset to steer the brackets (the project's [sources](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/blob/main/docs/research/sources.md), Battle Network 4). Here only the fights come, one after another, and the bracket is shown whole before round 1. BN4's tournaments are its story's course; here one is a find, and a lost one costs HP, not the run. The same Navis enter with either cartridge.

## History

- {{v|0.20.0}}: the tournament, on BN4's bracket screen, BN4's first Navis among its entrants.
- {{v|0.21.0}}: JunkMan, TopMan, BurnerMan and SparkMan join.
- {{v|0.25.0}}: a rare event on an act's first layer, on a ring of its own with BN4's hologram projector, and no longer in a guardian's place; one try, a lost round leaves 1 HP, only its champion is paid, and it grows through BN4's four titles.
- {{v|0.26.0}}: ColdMan, MetalMan, KendoMan and VideoMan join.

## Gallery

![The bracket after the final: MegaMan under the CHAMPION crown](shots/tourney-champion.png)
![On the ring after the final: the champion's Navi chip](shots/tourney-prize.png)
![Round 1's title card: TopMan, The Whirling Top](shots/bn4-round-topman.png)
![VideoMan's round: his afterimage steps out in front of him](shots/tourney-videoman.png)

## See also

- [[Rival]], whose duel is the run's other event of this kind: off the way, its question on No, a loss spared
- [[Guardians]], whose place it took until it became an event of its own
- [[Glitch_layer]], whose copy also fights as several Navis
