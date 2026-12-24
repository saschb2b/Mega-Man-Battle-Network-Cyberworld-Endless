---
type: Research
title: "What Hades does, and what was taken"
description: "What was taken from Hades' boss staging: safe antechamber, locked arena, the music's drop, intro lines by history, title card, log-out, Guardian Data, area-clear card, `rivals.sav`; changing arenas and extra phases left out."
tags: [game, bosses]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T00:57:51Z }
---

# What Hades does, and what was taken

| Hades | Here |
| --- | --- |
| The room before a boss is safe: Charon's shop, often a fountain | The antechamber, the room the arena's bridge leaves from, holds a heal and the Net Dealer (or a room near it, where it has no counter's place); on the way in, the arena eight panels' walk off or nearer (the arrow's walk: said on stepping into an 8x8 antechamber, fourteen panels from the arena, it was heard as far off, session 77) and nobody in A's reach (it took the A a playtester pressed for the Net Dealer), MegaMan names those not yet used and which way each is, since the arrow leads past them: "Let's get ready first!", never a question it takes no answer to; with none left to name (the dealer visited, HP full) he still says whose arena is just ahead and "Let's do this!", where he had said nothing and a player met CircusMan unwarned (issue #1123). While the guardian waits no random battle starts there, on the bridge or a panel round the arena (a playtester met one on the bridge, right after MegaMan's "no running from a guardian", session 64) |
| The boss chamber is an arena of its own, locked until the fight is over | One bridge in and a narrow way out. BN6's cyberbarrier stands across the path to the visible pad. |
| The music drops to ambience on approach, the boss theme starts with the fight | Entering the arena silences the area's theme; the boss prelude (song 0x1C) plays through the intro, the game's boss theme in the battle |
| Short intro dialogue with portraits, chosen by history (first meeting, who won last) | Lines with the guardian's mugshot for a first meeting (Lan or MegaMan naming the copy first), a rematch, revenge after beating MegaMan, a stronger version, and grudging respect after many losses; after the first meeting, what the last battle left him to say in place of his line's second box, as Hades keys a boss's words to how the last fight went ("died to Megaera three times", not "you died"): the closest call first (the winner left an eighth of his HP or less: "You came close,though. Too close.", "You barely made it,though!"), then his own Cross worn against him ("You wore my power,and still fell!"), a Beast Out, a Cross by name ("Not even ElecCross saved you!", "Your HeatCross won't work twice!": Gregar's five and Falzar's; a Soul shares TenguCross's form in BN6's engine and is left out, `RIVAL_FORM_TENGU`), and three runs or more since they fought ("It's been a long time,MegaMan."), each in both directions; MegaMan answers now and then; the Nest's own guardian says what it is; Lan's "Battle routine, set!" and MegaMan's "Execute!" close it |
| The boss's name and epithet on its health bar | The area above the pose, the name with its version and epithet below. The game's battle shows its name too. |
| No question before the fight | The battle starts after the last line |
| A defeat line, a flash, the boss leaves | A last word, and the guardian logs out as BN6's Navis do on the net: his sprite's own log-out beside BN6's beam and its sound |
| A reward to walk up to; the exit opens | Its Guardian Data materializes where it stood (its Cross with MegaMan's words, at the first Graveyard the beast stirring in him, five HPMemory, its own Navi chip at the version fought). Taking it lifts the cyberbarrier on the path to the exit. The act's full heal comes at [home](../../world/home/lans-hp.md) |
| Stairs into the next region, its name on screen | An area-clear card (guardian, viruses, time) over the jack-out, then the next area's title card |
| Bosses remember runs | `rivals.sav` counts meetings and who won each battle, per Navi, and since its second version (`CWR2`, 26 October 2026; a first version's file loads whole, its battles' endings unknown) how the last one ended: MegaMan's form in it (`BN6_BATTLE_FORM`, sampled each frame while he stands), the winner's HP left in 64ths of his max, and the run it was fought in; since its third (`CWR3`, 5 November 2026) for every navi number to BN4's last seat (59, `RIVAL_NAVIS`), a second version's 32 records read whole into it (`tests/test_legacy.c`) |
| The Codex fills as you meet things | MegaMan briefs a guardian's moves, and when a hit lands, only once they have fought that copy in any run (its `rivals.sav` record); a first meeting says they have no battle data, and to watch the yellow panels ([What MegaMan knows](../meta/what-megaman-knows.md)) |

Not taken: arenas that change during the fight and extra phases, which
would mean changing the game's battles themselves.
