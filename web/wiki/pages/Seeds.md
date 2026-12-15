---
title: Seeds
summary: A run's seed is the number its net is made from; the setup's Seed row leaves it Random or takes eight hex digits, so that players with the same seed, setup, ROMs and version walk the same net, for races, while a typed seed's run opens nothing and sets no record.
categories: Gameplay
sources: docs/releases/v0.25.0.md, docs/game/meta/seeded-runs.md, docs/GUIDE.md, docs/game/meta/weekly-net.md, src/scenes/title_setup.c
redirects: Seed, Seeded_runs, Seeded_run, Races
image: shots/setup-seed.png
caption: The Seed row with 2F000000 typed
infobox:
  Kind: A setting of the run's setup
  Where: The RUN page's last row
  Choices: Random, or eight digits from 0-9 and A-F
  As it comes: Random
  Same net for: The same seed, setup, ROMs and version
  Opens: Nothing; no record
  Since: {{v|0.25.0}}
---
A run's **seed** is the number its whole net is made from: its [[Areas|areas]] in order, its [[Guardians|guardians]], the shape and contents of every [[Layers|layer]]. Each run takes a new one by chance. The setup's **Seed** row lets a player type one instead, so that friends can race the same net without playing it together.

## The Seed row

The [[Run|run]]'s setup, the JACK-IN SETUP, ends its RUN page on **Seed**, after Threat. It shows **Random**: a new net each time, as every run was made before the row came.

- **A** on the row types a seed: eight hex digits (0-9, A-F), the run's whole seed, one digit under an orange bar. Up and Down turn the digit, Left and Right move along, **A** keeps the seed, **B** puts the row back as it was.
- **Left and Right** on the row turn between Random and the seed typed last, which the profile keeps.
- The setup always opens on Random, so a seed is never kept by mistake into a run meant to count.

Every run's seed, a random one's too, stands on its summary's RECORDS band ("SEED 2F000000"), so a good run can be passed on and raced.

## The same net

Two players who type the same seed walk the same net when everything else that shapes it is the same too:

- **the setup**: the net, the [[Starting_folders|folder]], MegaMan's [[Forms|form]], the [[Crosses|Cross]] or Soul, the [[Threat|threat]] rung, the helpers and the extras;
- **the ROMs**: [[Battle_Network_5|BN5]]'s and [[Battle_Network_4|BN4]]'s areas join the net only where their ROM is read;
- **the version**: a version that changes how layers are made makes another net from the same seed.

A few finds read the player's own [[Profiles|profile]], as they do in every run, so they can differ inside the same net: [[Mystery_Data]]'s chips lean towards the [[Library]]'s gaps, a Spin comes in a colour the profile lacks, and the [[Secret_Area]] is Bass's once a profile has cleared it.

## What a typed seed's run counts for

A known seed can be learned by heart: it shows where the guardians stand and what the dealers sell. So a run on a typed seed is kept apart from what carries over, as the week's [[DeepNet]] is:

- its end opens nothing: no threat rung, starting folder, Cross or Soul start, form, BeastOut, title mark or colours ([[Unlocks]]);
- it keeps no record: the best layer, the totals of Navis and viruses, and the Secret Area and Nest clears stay as they were, and the summary marks no new best;
- what it collects stays collected, as in any run: the Library's entries, the battle data on virus families, programs found.

The summary says so in its information box: "A typed seed's net. It opens nothing and sets no record".

## Notes

- A random run's seed is not quite a dice roll: the game skips a seed whose first act's guardian or area is the last run's. A typed seed is taken as it is.
- The week's DeepNet gives everyone on a server one seed a week, from a standard profile; its seed is not shown.
- A run continued with CONTINUE ends as it began, typed or random.

## History

- {{v|0.25.0}}: the Seed row, and every run's seed on its summary. The idea came from a player on the game's Discord ([[Community]]).

## See also

- [[Run]], the setup's other rows
- [[DeepNet]], one net a week for everyone on a server
