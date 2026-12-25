---
title: Layers
summary: A layer is one generated map of the net, laid out anew for every run in the style of one of the game's areas, with an exit pad that leads one layer deeper.
categories: Gameplay
sources: CHANGELOG.md, docs/releases/v0.28.0.md, docs/releases/v0.27.0.md, docs/releases/v0.25.0.md, docs/releases/v0.24.0.md, docs/releases/v0.22.0.md, docs/releases/v0.20.0.md, docs/GUIDE.md, docs/world/level-design/overview.md, docs/world/level-design/generator.md, docs/world/level-design/way-on-arrow.md, docs/world/level-design/set-pieces.md, docs/game/progression/structure.md, src/net/net_services.c, src/director/director_layer.c
redirects: Layer
image: shots/robot-rows-28.png
caption: Robot Control Comp, with lights under the platform and robots on the grid
infobox:
  Made from: The run's seed, in an area's own tiles
  Leads on: The exit pad, behind a barrier on guardian layers
  An act: Three layers
  The short net: Layers 1 to 10
  The endless net: 19 layers a cycle
  Since: {{v|0.1.0}}
---
A **layer** is one map of the net: platforms and walkways laid out anew in the style of one of the game's [[Areas|areas]], with the area's [[Viruses|viruses]], music and battlefields. Its exit pad leads one layer deeper. Three layers make an [[Acts|act]]. On the third, defeat the [[Guardians|guardian]] and take the Guardian Data to clear the barrier and reach the pad home.

## Layout

MegaMan arrives at one end, and a way of platforms and one-wide walkways leads to the exit pad, as Capcom's own maps are built: straight walkways that meet platforms square on, pads on spurs, many dead ends and few loops, and one landmark a layer. Detours leave the way, and what is worth finding lies at their ends. MegaMan walks as BN6 walks him, with no movement help of any kind.

A layer is made from the run's seed alone, so a CONTINUE finds it as it was. An update that changes what a seed makes starts a saved run's layer afresh.

## What stands on a layer

| Place | What it does |
| --- | --- |
| [[Mystery_Data]] | Green at dead ends and in rooms, blue at the detours' ends, now and then a locked purple one |
| Net Dealer (a green Normal Navi) | The game's [[Shops|shop]]: chips, an HPMemory and SubChips |
| NaviCust vendor (a pink Navi), on every act's middle layer | [[NaviCust]] programs and a rare chip, for BugFrags |
| Chip Trader | Three chips in, one out |
| BugFrag Trader | The game's BugFrag trades |
| Recovery Mr.Prog | Restores HP, once a layer ([[Healing]]) |
| Bystanders | Navis with a word: a rumor, the guardian's name, a [[Starting_folders|folder]]'s deed |
| Server | A strong virus signal: an optional harder [[Battles|battle]] that pays a pick of three better chips or a [[NaviCust]] program, named before the fight. From the fourth act it may hold an SP Navi. Never on a run's first layer |
| Golden gate | Three ScrtData open the Secret Area; once it has been cleared, Bass waits behind it ([[Super_bosses]]) |
| Sealed gate | From the third act: sealed with a Navi's code, earned by deleting him twice as a guardian, in any runs. It opens to his SP, whose chip is the prize |
| Collector's vault | From the second act: its lock opens for a [[Library]] of 30 chips (60 in act 3, 90 later), and it holds three rare chips, one to take |
| [[Virus_Battler]] | At a side path's end on an act's first layer, in about half the acts from the second |
| [[Link_Relay]] | From act 2, a blue Mr.Prog can offer Real Operation on the first layer. A Relay and a Virus Battler never share a layer. |
| [[Tournament]] | With BN4, a Mr.Prog can hold a three-round tournament on a side path from act 2. |
| RegUp | One on each layer before a guardian's, behind a lock or at a detour's end |

BN6's own obstacles stand in the detours' mouths: Rush's gaps, Security Cubes, the Link Navis' obstacles, invisible paths, teleports, arrow lanes and the Undernet's doors. [[Set_pieces]] describes each and its key. Some areas play a game of BN6's on their floor, from the Undernet's lookouts to Sky's dark layer ([[Area_games]]).

## Kinds of layer

| Kind | What differs |
| --- | --- |
| A layer of the way | The first two of an act: an exit pad at the end |
| A guardian's layer | The third of an act: a last stop with a heal and the Net Dealer, then the arena and the sealed exit |
| An Undernet side layer | Chosen at an act's first exit pad in its second layer's place ([[#The_way_on]]): tougher viruses and better data, no shop or heal, and its exit leads to the guardian's layer |
| A trip back | One layer of an area already won, from [[Lan's_HP]], which moves the Net's clock ([[Endless_Net#Going_back]]) |
| A dark layer | A [[Liberation_Missions|Liberation Mission]]'s board |
| A [[Glitch_layer|glitch layer]] | Labelled "Layer 8?" |

## Layer numbers

Layers count from 1 at the first one under Lan's HP. As MegaMan arrives the corner names it ("Layer 4"), the map's head carries it, and MegaMan says it at L: in the short net "You're on layer 4 of 10." The title's CONTINUE shows how deep the saved run is, and the corner the profile's best depth. In the [[Endless_Net|endless net]] the numbers go on through the cycles: layer 20 is the second cycle's first.

## The way on

![The arrow shows the way on along the floor](shots/arrow-below.png)

BN6 has no arrow, since its maps are few and learned. A run's layers are new each time, so the engine draws a cyan arrow by MegaMan that points the way on along the floor: to the exit pad, or to the guardian while he stands. It shows while L's words last and ten seconds after, while MegaMan walks, after the map closes, and after a while of pushing where the pad goes nowhere.

While MegaMan is below three quarters of his HP and the layer's patch is unspent, the arrow is green and leads to the Recovery Mr.Prog first. Walking away from the heal turns it back to the exit for the rest of the layer, until L is pressed again.

From the second [[Acts|act]], every act forks once inside it, at its first layer's exit pad. Stepping on the pad opens the **ROUTE** screen:

![The ROUTE screen at an act's first exit pad: its second layer, or a dark layer in its place](shots/route-act.png)

- **The first row** is the act's second layer as it is: its [[Shops|Net Dealer]], its heal and the NaviCust vendor.
- **The second row** is a risked layer in its place: the [[Undernet]]'s (tougher viruses, richer data), a dark layer ([[Liberation_Missions]]) where the act offers one, or the run's [[Glitch_layer|Glitch layer]]. Its price stands in gold at the row's right end: no shop, no heal.
- **A third row**, once a cycle, is ChargeMan's **Rescue train**, past the act's second layer to the guardian's ([[Area_games#ChargeMan's_train]]).

Either way the next layer is the guardian's. The picture at the foot shows it: the two layers side by side, both traces meeting under the one guardian, his Navi chip's icon where MegaMan knows him and his signal, a moving wave, where he does not. Beside it MegaMan says what he senses of the row under the cursor, with his HP on the box's edge. The cursor starts on the first row. A takes the row; B closes the screen, and the pad asks again when MegaMan steps on it anew. Before this the Undernet's and the Glitch layer were a layer more behind a second pad on the floor, and the dark layer stood behind one of the two ways in [[Lan's_HP]].

Tap SELECT to keep the map open while walking, or hold it for a quick look. It shows the paths MegaMan has explored, raised platforms, ladders and arrow lanes. A moving light traces the way on. Icons mark nearby services and Mystery Data. L asks MegaMan what lies ahead and briefly shows the data counters.

## Battles on a layer

Every layer without a guardian has at least one random battle, but for the areas where HeelNavis take their place ([[Area_games]]). Where BN6's roll has given none by about a quarter of the layer's walk, its odds are read at their best; on the few layers that still miss it, the exit pad stays shut and stepping onto it starts the battle the layer owes. [[Battles]] says how they are chosen.

## History

- {{v|0.1.0}}: generated layers, the way-on arrow.
- {{v|0.3.0}}: collector's vaults.
- {{v|0.17.0}}: a won Server pays a pick of three chips.
- {{v|0.20.0}}: a Glitch warp could lead to a layer that changed as MegaMan took its data.
- {{v|0.22.0}}: the map traces a green path to the heal. Walking away turns the arrow back towards the exit.
- {{v|0.24.0}}: tap SELECT to keep the map open while walking.
- {{v|0.25.0}}: from act 2, the first exit opens ROUTE. The riskier path replaces the middle layer and costs the shop and heal.
- {{v|0.27.0}}: the map shows the height of paths and an animated route. A Link Relay can appear on the first layer of an act.
- {{v|0.28.0}}: areas gained their own landmarks and platform shapes. MegaMan warns of an arena even at full HP after shopping.
- {{v|0.29.0}}: The Glitch layer has a broken circuit. On guardian layers the exit is visible behind a barrier until MegaMan takes the Guardian Data.
- {{v|0.30.0}}: each area plays its own game of BN6's, and ChargeMan's train can skip an act's second layer.

## Gallery

![L: where we are, and the layer's Mystery Data counters](shots/counters-l.png)
![The path across Sky Area on the SELECT map](shots/minimap-sky.png)
![MegaMan senses what a layer holds](shots/sense.png)
![A Chip Trader on a layer, after a trade](shots/trader-after-trade.png)
![What a Server holds, named before the fight](shots/server-names.png)
![The broken circuit leads to the copy on a Glitch layer](clips/glitch-29.gif)
