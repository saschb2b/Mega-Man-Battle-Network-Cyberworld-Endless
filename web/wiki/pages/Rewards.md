---
title: Rewards
summary: What a run hands out and where it comes from: BN6's battle rewards, a guardian's Guardian Data, Mystery Data, Servers, vaults, the first layer's gift and the town's requests, and the screen on which one reward is picked among several.
categories: Gameplay, Economy
sources: docs/GUIDE.md, docs/game/reward-pick.md, docs/game/progression/structure.md, docs/game/economy/overview.md, docs/game/economy/opening-plan.md, src/core/jobs.c, src/core/loot.c, src/layer/guardian_objs.c
redirects: Guardian_Data, Reward_pick
image: shots/pick-draft.png
caption: The reward pick's screen: a guardian's draft of NaviCust programs
infobox:
  From battles: BN6's own rows, by Busting Level
  From a guardian: Guardian Data
  Picks: One of three, on a screen of its own
  Kept between runs: None of it but the [[Library]]'s entries
  Since: {{v|0.1.0}}
---
A run's **rewards** are what MegaMan gathers on the way down: chips, zenny, HPMemory, NaviCust programs and BugFrags. All of it is the run's alone; the next run starts as the first did, and only the chips' entries in the [[Library]] stay.

## Sources

| Source | What it hands out |
| --- | --- |
| A random [[Battles|battle]] | BN6's own reward for the Busting Level: a chip or zenny from the enemy's row. A BugFrag a bug level where the [[NaviCust]]'s board is bugged |
| A green Mystery Data on a battlefield | A rare find besides the reward, if it survives the battle |
| [[Mystery_Data]] | Chips, [[Zenny|zenny]], BugFrags; from the rich blue ones an HPMemory now and then; the run's Spin, an Unlocker, ScrtData |
| The gift | On the first layer a Mr.Prog offers one of three: two HPMemory, a ★3 chip or a NaviCust program. If the last run ended before its first guardian, he gives one HPMemory first |
| A [[Guardians|guardian]] | His Guardian Data, below |
| A Server | A pick of one from four: a chip that attacks, a chip that helps, one of either kind and a [[NaviCust]] program that fits the board. Each chip is the most useful of four rolled two layers deeper, where one in the folder's codes or \* counts three times as much |
| A collector's vault | Three rare chips, one to take |
| A sealed gate's SP Navi | His SP chip |
| Bass | One of BN6's GigaChips ([[Super_bosses]]) |
| A RegUp | Reg memory: from 4 MB to about 20 by the third act |
| A [[Jobs|request]] | By its kind: 500 zenny and 250 more an act, 5 BugFrags and 2 more an act, a chip, or two HPMemory for a vow kept |
| A [[Tournament|tournament]] | Nothing for a round; its champion takes Navi chips by its rank and a full heal |
| The [[Virus_Battler]] | The pot, and once a run his BN6 prize |
| A [[Liberation_Missions|Liberation Mission]] | Its par's prize and its item panels' chips |

Chips come from the whole chip library by rarity: Megas deeper down and, rarely, a Giga. From act 2 a share of the finds comes in one of the codes the folder holds most ([[Zenny#The_opening_plan]]).

## Guardian Data

![What a guardian leaves](shots/guardian-memory.png)

Every guardian leaves Guardian Data. Taking it restores MegaMan's HP in full and gives:

- five HPMemory, 100 max HP (four on [[Threat|threat]] 9);
- his own Navi chip at the version beaten (V1, EX or SP), in \* where BN6 has one and the folder doesn't use its letter;
- a [[Crosses|Cross]] or a [[Souls|Soul]], by the run's [[Forms|form]]: his own where his game is the form's, else the one of his kind, else one the run lacks;
- a draft of three [[NaviCust]] programs, one from each of three builds (two programs on threat 8), or BugFrags for taking none.

The second and fourth acts' guardians also grow the NaviCust's board, from 4x4 to 5x4 and then 5x5. Then the data takes MegaMan [[Home|home]].

## The reward pick

BN6 hands its rewards out one at a time and has no screen for a pick of one among several, so this one is the game's own, drawn from BN6's PET pieces and laid out as BN6's Library: the card at the left, the list at the right, the information box under it.

| Pick | Choices | B | Its name |
| --- | --- | --- | --- |
| A guardian's draft | Up to three programs, then BugFrags | Moves to the BugFrags' row | PROGRAM DATA |
| A collector's vault | Three chips | Leaves; the vault keeps them | VAULT |
| An official gate ([[Rival]]) | Three chips | Leaves; the gate keeps them | CHIP ORDER, OFFICIAL VAULT |
| A won Server | Three chips and a program | Leaves; the Server's talk opens the pick again | SERVER DATA |
| A glitch layer's copy | Three chips | Leaves | GLITCH DATA |
| The gift | Two HPMemory, a chip, a program | Nothing: it waits for a pick | GIFT |

A chip's row shows its icon, name and code, and NEW where the Library lacks it; its card shows BN6's picture, element and power, and how many copies the folder and the Pack hold in each code. A program's card shows its shape in its colour and the copies on the board. HPMemory shows the max HP it adds. Up and Down move, A takes, with no confirmation after.

A does nothing until the screen has been up a second and a half, so that a press meant for the talk before it takes nothing unseen: the cursor is held still and faded until A counts, then bobs.

![The gift on the first layer](shots/pick-gift.png)
![A won Server's SERVER DATA](shots/server-data.png)

## History

- {{v|0.1.0}}: a guardian leaves five HPMemory, his Navi chip and a full heal; the gift.
- {{v|0.17.0}}: a won Server pays a pick of three chips.
- {{v|0.21.0}}: reward picks on a screen of their own.
- {{v|0.30.0}}: a Server offers a NaviCust program beside three chips, one that attacks, one that helps and one of either kind.
