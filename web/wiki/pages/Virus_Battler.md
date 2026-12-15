---
title: Virus Battler
summary: The Virus Battler is BN6's own minigame as a wager in a run: a Battler Mr.Prog at a side path's end takes a stake of zenny, and after each round won the player takes the pot or fights on.
categories: Events, Set_pieces
sources: CHANGELOG.md, docs/releases/v0.25.0.md, docs/world/level-design/virus-battler.md, docs/game/economy/virus-battler-stake.md, docs/rom/virus-battler.md, docs/GUIDE.md, src/emu/bn6_battler.h
redirects: Virus_Battlers, BtlrCard
image: clips/vb-fight.gif
caption: A round: the player's viruses fight his pair on their own, MegaMan off the field
infobox:
  Kind: A wager
  Comes: The end of a side path on an act's first layer, from act 2 to the last act before the [[Nest]]
  How often: About half of those acts, and one a run at least
  Needs: The stake in zenny: 500 to 3000 by the Battler
  Pays: The pot; once a run, the Battler's first prize of BN6
  Carries over: The BtlrCard and its viruses, on the profile
  Practice: The sparring HeelNavi in [[Lan's_HP]], no stake
  Since: {{v|0.16.0}}
---
The **Virus Battler** is BN6's own minigame for the rare viruses, set into a [[Run|run]] as a wager. A Battler Mr.Prog waits at the end of a side path; the player stakes [[Zenny|zenny]] on his series of rounds, and after each round won takes the pot or fights on. The rounds are BN6's own, fought by BN6's own code: the stored viruses fight his pair by themselves, MegaMan's HP is never touched, and nothing there ends a run.

## Where he stands

![A red Mr.Prog at the end of a side path](shots/vb-battler.png)

A Battler stands on an [[Acts|act]]'s first [[Layers|layer]], from the second act to the last before the Nest. Each of those acts holds one by a coin of the run's seed, and where no coin came up, one of them holds one anyway: about half the acts (51% of the endless net's five, 63% of the short net's two), and every run meets one. He never stands on a side layer, a trip back, a guardian's layer or a dark one.

He takes the end of a side path, off the way, as BN6's Battlers stand, and he wears his own Mr.Prog: red, blue, orange, yellow or gold, never the green one. The Virus Battler switch on the [[Unlocks#Extras|EXTRAS page]] of the run's setup leaves him out.

## The card

The first Battler a profile meets gives the BtlrCard, with Mettaur's and Gunner's data on it and his rules said once. From then on the card is the profile's, like the [[Library]]: every Rare virus deleted in any run adds its family (BN6's "You got new Virus Data"), and every run after has all of them. The card holds 27 families, so 25 are left to find after the first two. The viruses on it do nothing outside the Battler and the [[#Practice|practice]] at home.

Virus Data comes only from those Rares, met in a run's ordinary battles; the Battler's own rounds add none. Rare viruses come in battles from act 3 on, in about three battles in a hundred ([[Viruses]]).

## A series

![TAKE THE POT or FIGHT ON](shots/vb-choice.png)

He names his first pair and his stake. The question starts on No; Yes takes the stake by BN6's own zenny check. Each round is BN6's own: BATTLE n START!, the VIRUS LIST in the Custom screen's place, the placing, the fight against the time gauge.

- **The pot** starts at the stake, and each win adds the stake again.
- **After a win** he names the next pair and asks: TAKE THE POT, or FIGHT ON.
- **A loss or a draw** (TIME UP) leaves the pot his.
- **The whole series won** pays the pot, and in a run's first series won against that Battler his first prize of BN6.
- **One series a visit:** then he says it is over.

While a series is under way the PET's Save waits, and its rounds count for nothing else: not for a request ([[Jobs]]), not for the run's records.

### The five Battlers

Which of BN6's five Battlers a layer holds follows how far the act is through its net. In the endless net acts 2 to 6 hold Battlers 1 to 5; the short net's second act holds the first and its third the fifth; a later cycle's acts all hold the fifth.

| Battler | Stake, and what a win adds | Rounds | The whole series' pot | First prize |
| --- | --- | --- | --- | --- |
| 1 | 500 | 3 | 2,000 | WindRack \* |
| 2 | 700 | 5 | 4,200 | HP+500 |
| 3 | 1,500 | 5 | 9,000 | BugFix \* |
| 4 | 2,000 | 10 | 22,000 | FldrPak2 |
| 5 | 3,000 | 10 | 33,000 | SuprVulc V |

Each stake is that Battler's repeat prize in BN6, and each round a fixed pair of V1 viruses from BN6's own records.

## Strategy

The next pair is shown before each choice, so the risk is known when it is taken. Cashing out after *w* wins pays *w* + 1 stakes. Fighting on is worth it where the next round is won more often than (*w* + 1) in (*w* + 2): two times in three after the first win, three in four after the second.

A card of Mettaur and Gunner loses more than it wins and should stop early. A card grown over many runs turns the same Battler into a long series' pot, which is what a full card is for: it adds choices to a run, never power outside him.

## Practice

![The sparring HeelNavi's screen: Red Battler's three rounds](shots/spar-screen.png)

Once a profile holds the BtlrCard, a HeelNavi stands in [[Lan's_HP]], up the stairs at the last crossing. In BN6 he sold the card; here he spars. Talked to, he opens a screen of his own: the five Battlers' series, Red's 3 rounds to Gold's 10, turned with L and R (or Left and Right), a round a row with its pair. A fights the round under the cursor, any round of any series, and B leaves.

A round is BN6's own, fought with the card's viruses, but with no stake, no pot and no prize. Each is fought inside a snapshot of the game, as the [[Battle_Lab]]'s test battles are: when it ends, everything is put back, and the screen comes back with the round marked WON, LOST or DRAW, the cursor on the next round after a win. It is the place to learn which of the card's viruses beat a pair before zenny rides on it.

## Differences from Battle Network 6

BN6 pays a first series won with the Battler's prize and a later one with zenny or BugFrags. The stake, the pot and the cash-out are the run's own: the stake is the zenny BN6 pays for a repeat win, and BugFrags are not staked. The BtlrCard is given, not bought as BN6's HeelNavi sells it; that HeelNavi spars at home instead ([[#Practice]]).

## History

- {{v|0.16.0}}: the Virus Battler.
- {{v|0.25.0}}: practice with the sparring HeelNavi in Lan's HP.
- {{v|0.29.0}}: The practice arena moved to the upper garden in Lan’s HP. The BtlrCard also opens the Virus Den.

## Gallery

![The first Battler: MegaMan got: BtlrCard!!](shots/vb-card.png)
![He names his pair](shots/vb-pair.png)
![BN6's VIRUS LIST in the Custom screen's place](shots/vb-list.png)
![The pot taken](shots/vb-cashout.png)

## See also

- [[Set_pieces]], what else a layer's side paths hold
- [[Unlocks]], what a profile keeps between runs
