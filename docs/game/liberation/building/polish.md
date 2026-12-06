---
type: Feature
title: "Polished by play"
description: "The Liberation Missions played whole from the fork to the prize in December 2026 (acts 2 to 6, BN6's and BN5's areas, MegaMan alone, a Soul's Navi, a Cross, ProtoMan): the faults a player meets, what was fixed and what was left, and why."
tags: [game, liberation, bn5, playtest]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-06T15:30:00Z }
sources:
  - src/director/liberation_draw.c
  - src/director/liberation_battle.c
  - src/director/liberation_words.c
  - src/director/liberation_sound.c
  - src/director/liberation_bonus.c
  - src/director/liberation_save.c
  - tests/scenarios/liberation_quits.py
---

# Polished by play (December 2026)

The polish pass of issue #1023: the missions played whole, headless
through `tools/play.py`, from the ROUTE fork to the prize or the failure,
looking at what a player sees, hears and reads on each step; then the
faults fixed from the one a player feels most. The board's making
([its generator](../generator.md)) and its numbers ([the board's
HP](board-hp.md), [the par's prize](par-prize.md)) were other lanes',
and what was found there is handed on below rather than changed.

## Played

| Mission | Act | Area | Team | Ended |
| --- | --- | --- | --- | --- |
| seed 5, `--run-depth 5 --dev dark` | 2 | Oran Area (BN5's look) | MegaMan alone | ShadeMan deleted, the prize |
| seed 5, `souls=3` | 2 | Oran Area | MegaMan, Colonel or ShadowMan picked | the team's turns, a teammate struck down |
| seed 2, `--run-depth 8`, HeatCross | 3 | BN6's area | MegaMan in HeatCross | |
| (the quit probes, below) | 2 | Oran Area | alone, Colonel | each step quit and continued |

## Fixed

Ordered by what a player feels most:

1. **Pieces over the words.** An item popped at MegaMan's feet (a heart,
   Order Points, a chip) and the units' HP digits were drawn over the
   open chat box, across MegaMan's line about them. The board's pieces
   are now clipped above the box while it is open
   (`director_draw_board`, `liberation_draw.c`).
2. **The stakes over the Navi.** The stakes box ([the battle's
   stakes](stage-2-battle.md)) stood above BN5's command window, at the
   picture's middle where BN6's camera holds the Navi in play: on seed
   5's first board only MegaMan's head showed. It stands at the top left
   under BN5's HP box now.
3. **The fallback entrance.** ShadeMan, BlizzardMan, CloudMan and CosmoMan
   (BN5's, from act 2 with its ROM) and ProtoMan said the fallback
   "This area's mine now!" at the first Darkloids' phase, and CloudMan,
   CosmoMan and ProtoMan struck with "You're in my reach!". Each has his
   own line in his habit of speech now ([the board's
   words](words-and-banners.md); [Voice](../../../voice/rules.md)'s
   guardians).
4. **A silent menu.** The command window and the team's pick played no
   sound: the cursor, a line taken, B, A on a grey line or a full team,
   GO! with a place empty. They play BN6's own menu sounds now
   (`lib_menu_sound`, `liberation_sound.c`).
5. **A BonusPanel lost to a quit.** Quit while its roulette spun, the
   board came back with the panel spent and nothing given: the panel
   turns clean as it dissolves, and the gift comes only where the
   roulette stops. The save keeps it a BonusPanel while its gift is still
   to come (`lib_bonus_unopened`, `liberation_save.c`), so CONTINUE
   offers it again.
6. **"L/R TURNS".** The stakes box's Surrounded line stood under "3
   TURNS", the battle's turns; it says "SURROUNDED: L/R FACE BACK".
7. **"HP full! That's better."** said where the roulette's HP slot met an
   unhurt Navi; he says his HP was full already now.
8. **"He's down".** A teammate struck down was "he", and Meddy can be on
   the team: he or she is named again.

## Quit and CONTINUE at each step

`tests/scenarios/liberation_quits.py` quits as a player quits (the game
closed, CONTINUE from the title) at each kind of step: the Darkloids'
phase under its banner and the entrance, the roulette spinning, the
team's pick, a liberation's battle, a teammate in play, and the board
won under its SUCCESS! and tally. Each comes back as [the board's
save](stage-1.md) kept it and goes on to the next move; the roulette's
was the one fault (5 above).

## Left, and why

- **A dark layer with no board comes out plain.** With BN6's ROM alone a
  dark layer whose board finds no room on the map is made plain
  (`dark_again`, `director_layer.c`: no BN5 mission map to try again on),
  after the fork promised "A layer here has gone dark": 5 of 24 forced
  dark layers, seeds 1 to 6 at depths 5, 8, 11 and 14 (seed 3 at depth
  11: "no board for 1 Navis in 16 tries"). A board on BN6's own maps is
  [the generator's](../generator.md) guarantee, and handed to it.
- **Major Hit cut short by a quit.** Quit between the roulette stopping
  on it and its blow, the blow is not struck after CONTINUE. Its window
  is a second, and keeping it would mean saving the roulette's own state.
- **"A BonusPanel!"** says what the screen shows; BN5's says nothing
  there, but the line holds the panel's flashes for the player to see,
  and is kept.
- **Pass needs a panel in front.** The window opens only facing a panel
  a command can be taken on, so Pass is reached there; BN5 asks a
  question where ours has no screen for it. By design
  ([Stage 1](stage-1.md)).
- **A board battle is hard for MegaMan at 100 HP** in act 2's dark, three
  turns against a BigBrute: the numbers' lane's ([the board's
  HP](board-hp.md)).
