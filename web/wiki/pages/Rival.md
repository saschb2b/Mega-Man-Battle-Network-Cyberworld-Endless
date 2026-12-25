---
title: Rival
summary: The rival is Chaud with the real ProtoMan, who races MegaMan at busting viruses on each act's second layer, keeps the record across runs, and opens official gates to whoever beats him.
categories: Events
sources: docs/game/rival.md, docs/game/meta/reg-memory-and-tagchips.md, docs/GUIDE.md, src/net/net_services.c
redirects: Chaud, Duel, Chaud's_clearance
image: shots/rival.png
caption: Chaud's call on a duel's layer
infobox:
  Kind: A duel, taken or left
  Comes: Each act's second layer, where it is a normal layer
  How often: One an act at most
  Needs: Nothing for a race; two duels won and act 3 for the netbattle
  Pays: Chaud's clearance: the TagChip system, official Chip Orders, the official vaults
  A loss: A race's viruses delete as any; the netbattle leaves 1 HP
  Since: {{v|0.4.0}}
---
The **rival** is Chaud, with the real ProtoMan. A [[Run|run]]'s [[Guardians|guardians]] are the Nest's copies; ProtoMan is not, and he does not fight MegaMan at first. He races him at busting viruses, timed by BN6's own DeleteTime, on each [[Acts|act]]'s second [[Layers|layer]]. The record is kept across runs: he gets faster when he loses, and what his respect opens is access, never power.

## The duel

![Lan's "Huh!? Chaud!?", the first time he calls](shots/chaud-surprise.png)

On a duel's layer, after the arrival words, Lan's PET rings: Chaud names ProtoMan's time on a squad of viruses on this layer and asks whether MegaMan can do better. ProtoMan stands on the layer, off the way on, and the map marks him. Talking to him gives the terms; the choice starts on No, and a duel is never forced.

- **The squad** is one of the act's own battles, fixed by the layer's seed: the same viruses ProtoMan busted. The time is the test, not the squad's strength. A squad with a virus that decides when it can be hit (BN6's Quaker, BN5's Powie) is rolled again. In the race without a hit, so is one with a WuNote beside ice: a step there would slide MegaMan into its bushes.
- **ProtoMan's time** is set from the squad's HP: four seconds and one more for each 20 HP, then eight percent faster for each duel he has lost at that rung (never under a floor), and half a second either way from the layer's seed.
- **In the battle,** under the Custom gauge, MegaMan's time so far stands against ProtoMan's, held while BN6's clock holds (the Custom screen, a pause).
- **The verdict** is BN6's results screen and its DeleteTime, then Chaud's word.

The squad is real: its viruses delete MegaMan as any battle does, and that ends the run ([[Deletion]]). A duel counts once. A CONTINUE from the layer's checkpoint finds it fought, ProtoMan gone.

A dark layer ([[Liberation_Missions]]) takes the second layer's place, so its act holds no duel.

### The rungs

The terms follow the rivalry's wins, in any run:

| Wins | The terms |
| --- | --- |
| 0 | Beat his time |
| 1 | Beat his time without taking a hit. A hit in the fight's first second does not count |
| 2 | The netbattle: ProtoMan faces MegaMan himself |
| After it | The rungs again, tighter |

## The netbattle

After two duels won there is no time to beat: ProtoMan fights, with his own AI and his attacks, to BN6's Showdown theme, which no other battle of a run plays.

- **From the third act.** Before it (a later run's first acts) Chaud and ProtoMan say where he will wait, and nothing is asked.
- **His HP** is half the top of the act's guardian band at most: 500 in act 3. His attacks stay those of his 1800 HP version, some ten times a guardian's damage a second.
- **Never the run's end.** The blow that would delete MegaMan is taken short of it: he keeps 1 HP, the battle ends at once, and Chaud says Lan stopped it. The duel is lost and the clearance not given. Running from it is a loss too.
- **Won,** Chaud gives his full clearance.

His tells are in MegaMan's battle data on ProtoMan's copy, in Dad's mail once the copy has been fought.

## Chaud's clearance

![Chaud's first clearance brings the TagChip system](shots/tagchip.png)

| Level | Earned by | What it brings |
| --- | --- | --- |
| One | The first duel won | The TagChip system in every run after; official Chip Orders |
| Two | The netbattle won, the third win | The official vaults |

**Official gates** stand on normal layers from the second act, one layer in four, never with a Navi gate or a vault; each is level one or two and opens as soon as the clearance reaches its level. One more stands on every act's duel layer, beside ProtoMan: level one in the first two acts, level two from the third. That one is the duel's prize and opens to its winner alone. Sealed, a gate says which clearance opens it.

- **An official Chip Order** (level one): three standard chips the [[Library]] holds, one to take, in the [[Folder|folder]]'s codes where they come in them.
- **An official vault** (level two): three Mega chips, one to take.
- **The TagChip system** (level one): BN6's TagChip key item in every run after, under the folder's EDIT.

## The record

Wins and losses stay on the profile. Dad's Records mail lists them ("Chaud and ProtoMan 2-1"), the run's summary names a duel won, and Chaud opens his next call with the record. Who he is, he says the first time alone.

## Notes

- ProtoMan is never in a [[Tournament|tournament]]'s bracket, so the record stays the real one's.
- The Nest copies ProtoMan as a guardian too; Chaud calls it a copy.
- In BN6 ProtoMan's cross can leave him untouchable for the rest of a fight. Here he gets his panel back as he lands ([[Fidelity]]).

## History

- {{v|0.4.0}}: the duel on every act's second layer, the netbattle rung, Chaud's clearance and the official gates.
- {{v|0.6.0}}: the netbattle's HP held to the act, so that it can be won.
- {{v|0.8.0}}: the first clearance brings the TagChip system.
- {{v|0.17.0}}: a lost netbattle costs the HP and the clearance, never the run.
- {{v|0.30.0}}: no WuNote beside ice in the race without a hit.

## Gallery

![The netbattle begins: ProtoMan at 500 HP in act 3](shots/showdown-netbattle.png)
![The race: ProtoMan's time to beat under the Custom gauge, the clock running](shots/race-start.png)

## See also

- [[Guardians]], the Nest's copies
- [[Unlocks]], what stays on a profile
