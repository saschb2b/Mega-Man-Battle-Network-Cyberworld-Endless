---
type: Research
title: "Which formations players find hard"
description: "BN4–6 player reports on dodging, cover and target order, with the positions and versions that matter in Endless."
tags: [game, progression, multirom]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-21T00:23:33Z }
sources:
  - id: players
    resource: "r/BattleNetwork discussions and Marathon Recaps play reports linked below"
    title: "Which encounters caused trouble and how players responded"
  - id: guides
    resource: "docs/research/sources.md, What an enemy asks the player to do"
    title: "Community guides and limits on original-game claims"
  - id: draws
    resource: "src/core/groups.c, tools/encounter_data/pairs.tsv, tools/encounter_data/pairs_cost.tsv, docs/game/progression/formation-answers.md"
    title: "Opening panels, V1 pair scores and 38,000 saved draws at 2887ceba7"
---

# Which formations players find hard

**Which dodge does the second enemy take away?** A BN5 player could
backstep to punish Flashy until Eleogre covered the retreat. That
description tells us which column to look at even when both enemies
start on different rows.

These are public reports and [community explanations](../../research/sources.md#what-an-enemy-asks-the-player-to-do).
They suggest what to look for in Endless. They cannot rank the whole
roster or establish that a port behaves exactly like its original.

## When the usual dodge stops working

**BN4, CirKill with Spidy or Gaia.** [Players](https://www.reddit.com/r/BattleNetwork/comments/11h82kg/arguably_the_most_annoying_virus_in_the_entire/)
single out CirKill and Spidy. [One names two CirKills and a Spidy](https://www.reddit.com/r/BattleNetwork/comments/1mevs97/these_are_all_the_viruses_in_mmbn_4_who_would_you/).
[Others describe having to move immediately](https://www.reddit.com/r/BattleNetwork/comments/1j8j3ub/whos_your_most_hated_viruses_in_all_the_bn_games/).
[CirKill](https://w.atwiki.jp/www-iris/pages/918.html) fires on row
alignment. At the front its extended arm can hit too. [Spidy](https://w.atwiki.jp/www-iris/pages/917.html)
pursues from the player's side and stronger versions leave webs.
[Gaia](https://gamefaqs.gamespot.com/gba/919000-mega-man-battle-network-4-blue-moon/faqs/31441)
can instead crack the panels needed for the next dodge. A chip that
can hit behind you helps with the spider. Against Gaia there is a
chance to hit during the hammer windup.

In all 67 sampled CirKill and Spidy fights both opened at the rear
on separate rows. The pair is present. The close opening shot and
the second CirKill are missing from those draws.

**BN5, Flashy with Eleogre.** In [Factory Comp](https://marathonrecaps.wordpress.com/2024/02/01/mega-man-battle-network-5-friendship-meat-grinder/),
Eleogre EX interfered with the player's backward dodge against
Flashy's dive. The [Eleogre guide](https://w.atwiki.jp/www-iris/pages/790.html)
recommends drawing the lingering strike away from the middle column.
What matters is where the player stands as Eleogre takes aim. Moving
Eleogre's starting panel alone cannot guarantee this trap.

## When a hit sets up the next attacker

A [BN6 player](https://www.reddit.com/r/BattleNetwork/comments/1karyiv/what_enemies_you_hate_with_your_soul/)
calls out DarkMech with partners including BigHat and PulsBulb.
[The DarkMech guide](https://w.atwiki.jp/www-iris/pages/211.html) and
[Aniwota](https://w.atwiki.jp/aniwotawiki/pages/33242.html) say another
enemy's paralysis can trigger the slash. [Kouryaku](https://kouryakuwiki.com/exe6/45.html)
says DarkMech tries the panel directly in front of the player, then
the one behind. Blocking both can prevent the slash.

Check the version first. [PulsBulb's effects vary](https://mmhp.net/GameHints/MMBN6-Data.html).
The [BigHat guide](https://w.atwiki.jp/www-iris/pages/1121.html) and
Kouryaku disagree over which of BigHat2 and BigHat3 blinds and which
confuses. Both distinguish those effects from paralysis. Of the 36
BigHats paired with DarkMech in the sample, 27 were SP, four were
BigHat3 and five were rare. None was the base version.

In the [four-enemy challenge](formation-answers.md#the-paralysis-example),
a hit that collapses [SkellyEX](https://w.atwiki.jp/www-iris/pages/964.html)
could clear the pursuing bone and buy space. Focusing on [Bladia6](https://w.atwiki.jp/aniwotawiki/pages/24993.html)
instead could save the floor, but it guards between attacks. That is
a real choice even if PulsBulbSP never sets up DarkMechSP. I found
no public confirmation of that exact chain in this mixed fight.

## When placement helps or hurts the enemy

- **Cover depends on the line.** [BN5 players](https://www.reddit.com/r/BattleNetwork/comments/1j7osf8/the_difficulty_of_bn5_viruses/)
  mention Dominerd protecting allies and the time lost waiting for
  openings. The [family guide](https://w.atwiki.jp/www-iris/pages/996.html)
  assigns active interception to BN5 EX versions. A regular Dominerd
  can still start between the player and a shooter.
- **Wind has a direction.** [A BN5 guide](https://w.atwiki.jp/aniwotawiki/pages/24993.html)
  calls out Catack and WindBox. From the [BN6 attack descriptions](https://mmhp.net/GameHints/MMBN6-Data.html),
  a push toward the back can put the player in Catack's blast. The
  same push can help against Swordy while the player still has three
  columns. A [VacuumFan](https://w.atwiki.jp/www-iris/pages/1832.html)
  pulls the other way. A hole in front of the player can even deny
  Champy the landing panel it needs to punch.
- **Three enemies need not mean three simultaneous attacks.**
  [Mettaurs take turns](https://kouryakuwiki.com/exe6/45.html).
  [Piranhas fire together](https://mmhp.net/GameHints/MMBN6-Data.html)
  when one locks on. In one area draw two started at the front on
  the outer rows and the third at the rear in the middle. Watch
  which rows they occupy at lock-on.
- **Spacing can protect a partner.** For level 4 round 9,
  [Buretsu's Virus Battler guide](https://gamefaqs.gamespot.com/gba/929993-mega-man-battle-network-6-cybeast-gregar/faqs/43374)
  recommends Catack in line with FgtrPlne and StarFish two
  panels behind Catack to avoid PulsBulb. Level 5 round 3 puts
  DarkMech in the centre and KillrEye at the bottom rear. These are
  AI opponents fighting each other. Only the positioning lesson carries over.

## What the generator already catches

The [saved draws](formation-answers.md#checking-the-curve) count a pair
once per fight at any version, including trios. They give each sampled
layer equal weight. The last two columns are the [extra HP loss counted
at V1](encounter-groups.md#the-complete-pair-sweep) above the two solo
scores. Zero means no bonus passed the threshold for that test.

| Pair | Draws | Standing pressure added | Autopilot cost added |
| --- | ---: | ---: | ---: |
| CirKill and Spidy | 67 | 0 | 270 |
| CirKill and Gaia | 58 | 0 | 120 |
| Flashy and Eleogre | 71 | 0 | 110 |
| DarkMech and BigHat | 36 | 90 | 380 |
| DarkMech and KillrEye | 64 | 0 | 0 |
| DarkMech and PulsBulb | 0 | 100 | 0 |

The fighting test already catches three pairs the standing test
misses. DarkMech and KillrEye started in the middle column in all
64 draws. The guide puts KillrEye farther back, and the player
chooses a team of viruses to face it. Its difficulty rating
cannot justify adding a bonus here.

DarkMech and PulsBulb both carry `tough`, which excludes the
pair from ordinary rebuilt groups. A measured pair can have no draws.

**Wall and artillery** is the clearest place to check the opening.
In `src/core/groups.c`, `group_place` puts the first member in the
middle row and the second in the top row. Of 6,619 such draws, none
started on a shared row and 909 put both in the rear column. A wall
can demand attention there, but it cannot intercept a straight shot
at its partner on the opening panel.

For example, seed `0xEC0AB99A`, layer 17, draw 2 has an area record
with Dominerd in front of CanGard on the middle row. Seed `0xEC0FEBBF`,
layer 23, draw 1 starts Dominerd at the front in the middle and Catack
at the rear on top. Both use a non-EX Dominerd. Only the first starts
with a body in the firing line. [Separate rows after Gregar](encounter-groups.md#after-gregar)
are intentional. This comparison leaves that rule, caps and counts intact.

## What to look for as the layers get harder

Flashy and Eleogre are a useful example of a harder puzzle with a
visible escape. A familiar dodge fails, but the player can draw the
strike elsewhere. A fast CirKill already lined up at close range
raises a different question. Is there time to choose a move before
the first hit? For each fight, look for the move that still works
and the enemy whose removal gives the player another option.
