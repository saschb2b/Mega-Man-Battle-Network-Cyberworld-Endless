---
type: Design
title: "Viruses on MegaMan's side: a design pass"
description: "The players' wishes for a virus of their own (a partner beside MegaMan, a Pokemon-like team, Digimon-like growth, a Chao Garden, Gotcha Force's box), read from Discord on 12 December 2026 and taken through the game-design skill before any plan: the feeling under each wish, what makes the reference games feel good, the tensions, the partner's verb judged by feel, four concepts, a devil's advocate, the direction (a virus you call, grown by how you fought, remembered by the den), the feel checks, the owner's calls of 12 December 2026 (concept B chosen) and the call worked out as a mechanic: a Mega chip of the player's own, its price in BN6's budgets, growth by battles and finishes along two branches, the den, and the owner's eight calls on it."
tags: [game, design, viruses, meta]
generated: { by: antigravity/claude-opus-5-5, at: 2026-12-12T01:50:00Z }
sources:
  - id: discord
    resource: "https://discord.com/channels/1572977737558265896/1572978639568511006 (the ideas forum: Virus \"Pet\" System, Gotcha Force Style Virus Mode, Greg's idea, Operation Battle Mode) and #general, read through the owner's signed-in browser"
    title: "The players' and the owner's words on Discord, 25 November to 11 December 2026"
  - id: issues
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/1022, /921, /917"
    title: "The virus partner, Virus Battler practice and a run as another Navi"
  - id: games
    resource: "Web searches' excerpts, read 12 December 2026: GameSpot, RPGClassics, Reddit (BN3's Virus Breeder); the Chao wiki on Fandom, Reddit (Sonic Adventure 2's Chao Garden); digiworldwiki.com, GameSpot (Digimon World); PokeRogue guides; StrategyWiki, Fandom (Gotcha Force)"
    title: "How the reference games raise, keep and fight with their creatures"
  - id: skill
    resource: ".claude/skills/game-design/ (method, frameworks, patterns, principles, critique, systems)"
    title: "The game-design skill's lens, patterns and smells"
---

# Viruses on MegaMan's side: a design pass

Players asked, in several threads at once, for viruses on MegaMan's side:
a partner that fights beside him, a team built like Pokemon's, growth like
Digimon's, a place like Sonic Adventure 2's Chao Garden, a box of viruses
like Gotcha Force's. The owner joined in ("I would love to explore such a
direction … beyond Virus Battler") and asked for a design pass through the
game-design skill before any plan: an approach that feels good first. This
is that pass. Nothing here is built or scheduled.

## The wishes

| Who | Where | What |
| --- | --- | --- |
| unprimed_hunter | ideas, Virus "Pet" System, 1 December (#1022) | A virus that fights beside MegaMan on its own AI, grows V1 to V2, V3 and SP as battles are won (BugFrags may feed it), had from the BtlrCard's data or a rare strong virus on a dead end won with an S rank, kept in Lan's PC, one brought. His own costs: it is solid, its hits give bosses invincibility frames, deleted it is out until home |
| | Gotcha Force thread, 10 December | "Quality and not quantity": a crowd of Mettaurs falls to one of Bass's attacks; "a quick and simple palette transition" for evolving; perhaps a mode without Navi bosses |
| pvanstra7285 | ideas, Gotcha Force Style Virus Mode, 10 December | A box of viruses the player controls, the next taking the fallen one's place, using the folder's chips, more viruses in place of HPMemory; then "pet allies … in fixed locations" chosen at the run's start and an ally box that refills; viruses evolving "by adding allies" |
| Saschb2b (the owner) | the same thread | BN3's Virus Breeder, "chao garden vibes", "this pokemon-ish team system"; "I liked virus battler. It felt more like chess than just pure war power"; "we still need to find a reason to … explore all the other overworld maps" |
| AlicafeZ | #general, 29 November | "how to get more virus data for the virus vs virus battle?" |
| Pink5G | ideas, Operation Battle Mode, 10 December | A virus mode "as … a special event like the virus battles" |

What the game already has for them: the BtlrCard's 27 families kept on
the profile, BN6's Virus Battler (two viruses within 50 MB, placed, fighting
on their own) and the HeelNavi's practice in Lan's HP ([The Virus
Battler](../world/level-design/virus-battler.md)), and the battle data on
each family that opens [the Battle Lab](battle-lab.md)'s foes. The Battler's
viruses are spawned by BN6's ordinary enemy spawn on MegaMan's side
([ROM data](../rom/virus-battler.md), `BN6_VB_SPAWN`), which is the lead for
any virus in MegaMan's own battles.

## The feeling under each wish

| What they said | The feeling under it | The need (self-determination, Quantic Foundry) |
| --- | --- | --- |
| A virus beside MegaMan | Someone on my side | Relatedness |
| V2, V3, SP; "grow all the way" | It grew because of me | Competence over time |
| A Pokemon-like team, a box | My squad, my choices | Autonomy, creativity |
| "More like chess" | I won by thinking | Mastery |
| Digimon's evolving | What will it become? | Discovery |
| The Chao Garden | It has a life outside the fight | Relatedness, immersion |
| Gotcha Force | I am them | Fantasy |
| More virus data | I want to fill it and cannot see how | Achievement, frustrated |

Under all of them: **a virus that becomes mine because of how I played,
that I could lose, and that the game remembers.** More power is on no one's
list; unprimed_hunter calls the help itself "questionable".

## What makes the references feel good

- **Pokemon:** expression through a team of favourites and matchups the
  player learns hit by hit (six slots of a large pool, the type chart taught
  by "It's super effective!"). Taken: a small team of a large pool, matchups
  learned by play; BN's are elements and the row a virus attacks along.
- **Digimon World:** nurture and surprise; what the partner becomes follows
  how it was raised, and its death brings an egg that inherits part of it,
  so death is part of the loop. Left: care mistakes on a clock and hidden
  conditions (Numemon).
- **The Chao Garden:** the small animals freed in the action stages feed a
  Chao and graft their parts onto it, so its look shows the player's history;
  a loved Chao reincarnates. Taken: the creature fed by what the main loop
  already does, and changed visibly by it. Left: the real-time lifespan and
  the grind for grades.
- **BN3's Virus Breeder** (assumed, from web searches' excerpts;
  [Sources](../research/sources.md), The Battle Lab): families won on hidden
  panels and fed BugFrags; in battle each is a Standard chip that summons it,
  its versions spun until A stops one. The series' own answer was a summon
  timed by the player, not a standing ally.
- **Gotcha Force:** a box capped by an energy total, one unit steered at a
  time, the next stepping in; odd units force new plans. It replaces the
  hero, which here is BN6's battle, the thing [the core loop](core-loop.md)
  says must not move.
- **Roguelikes and attachment:** Hades keeps relationships and resets power,
  its companions a charged call; Rogue Legacy's heirs inherit traits that
  are side-grades; PokeRogue budgets the starting team by points (and its
  candies grow into power, the warning); The Binding of Isaac's familiars
  are autonomous and forgotten; Fire Emblem's attachment grows with the risk
  of loss.

## The tensions

1. **Attachment against the reset.** Every reference settles it the same
   way: identity and history persist, power resets.
2. **Help against skill.** Guardians already fall 93 times in 100 with about
   85% of MegaMan's HP left ([the core loop](core-loop.md), Lack 2). Help
   that costs nothing deepens that; it must be paid with a decision.
3. **Agency against noise.** An autonomous ally's hits are not the player's:
   weather at best, at worst a weak hit that sets a boss's invincibility
   frames before the player's Program Advance (unprimed_hunter's own warning).
4. **Raising against pace.** Walking is the record's loudest complaint;
   growth must come out of play that exists, never a screen between battles.
5. **Five wishes against one verb.** The partner gets one verb; the rest
   deepens it or waits.
6. **BN6's battle.** The core loop's review lists "any change to BN6's
   battle" as not proposed. Each concept below changes it by a different
   amount; how much is the owner's call.

## The partner's verb, judged by feel

| Verb | The player | In BN6's battle | Verdict |
| --- | --- | --- | --- |
| Steer (Gotcha Force) | Controls the virus | Two bodies at once in real time on a handheld, or MegaMan replaced | An event at most |
| Stand (#1022 as written) | Has it on the field, acting alone | One of nine panels taken, weak hits tripping invincibility, its part hard to read | The strongest picture of a pet, the weakest feel for experts |
| Place | Sets its panel on the Custom screen | Paused and readable; its row and front or back (shield or turret) matter | Chess, still a body in the way |
| Call (BN3's chips, the Navi chips, Hades) | Chooses the moment it appears, acts and leaves | BN's best-loved way a friend helps; timed, so no stray invincibility; every hit the player's | The best feel in battle, a weaker picture of a pet |
| Shape (Chao, Digimon) | Fights; how decides what it grows into | No screen, no upkeep; growth is a result of play | Goes with any of the others, and carries the attachment |

## Four concepts

- **A. The partner on the field** (stand and place). The picture of a pet,
  chess on the Custom screen, BN6's battle changed most, guardians made
  easier, clutter and stray invincibility frames.
- **B. The call** (call and shape). The partner is a Navi chip of the
  player's own in the folder: BN's draw, a code, a slot, held for the moment
  it answers. It grows along BN6's own forms by how it was fought with, and
  goes home after the run with its story. Readable, light on BN6's battle;
  its attachment rests on its growth and the den's memory.
- **C. The league** (BN6's battle untouched). A battle busted well catches
  a family (unprimed_hunter's S rank); the team plays Battlers spread over
  the net like trainers. The owner's chess, grown; but not "beside me",
  watched rather than played, and more encounters cost pace.
- **D. The virus run** (Gotcha Force): a side event with MegaMan off the
  field and the box fighting in BN6's battle mode 6. It needs a box first.

Under any of them, **the den**: each family's runs, the forms reached and
what it finished; a partner home after a run and small again at the next;
perhaps a trait handed down, only a side-grade. No feeding, no clock, no
decay.

| | A field | B call | C league | D virus run |
| --- | --- | --- | --- | --- |
| Feels like mine | high | middle (high with shape and the den) | middle | middle |
| Chess over power | middle | middle | high | middle |
| Each hit the player's | low | high | (none) | high |
| Guardians still a test | no | paid by a slot and timing | yes | yes |
| BN6's battle kept | no | nearly | yes | yes |
| Pace | so-so | yes | no | so-so |
| Beside me (the shared wish) | yes | yes | no | no |
| Complexity added | high | low | middle | high |

## The devil's advocate, against B

- *Nobody loves a chip.* Nobody loves Cannon; players remember their Navi
  chips. A pet differs from a card by identity, history and change, which B
  carries in its growth and the den. To be felt (below) before argued.
- *BN3 did it as a side game.* The Breeder was postgame and its feeding a
  chore; B grows the partner inside the run as a result of play.
- *Shaped growth is Numemon.* Only if hidden: the den shows each family's
  forms and what led to each, and a branch once found stays shown.
- *BN6's viruses only change colour.* BN6 keeps six entries a family (by the
  Battler's spawn's count; which is V1 to V3, SP and the two rares is to be
  read), so branches inside BN6's own forms are faithful and still a
  surprise. A family turning into another is Digimon's and invented: for
  [fidelity](fidelity.md) and the owner.
- *Players asked for a body on the field.* One did, listing its costs; the
  others moved toward fixed allies and chess. B can grow toward A (a call
  that stays longer at a high form); A shipped cannot shrink back.
- *Guardians already do not bite.* B adds damage too. The guardian band
  measures it either way.

B stands on one condition: growth and the den carry the attachment.

## The direction

**A virus you call, grown by how you fought, remembered by the den.** Its
pillars, each with what it refuses:

1. **Your moment, not its noise.** It acts when the player chooses, in BN's
   own idiom; not an autonomous body on the field.
2. **It becomes what you fought like.** Growth along BN6's own forms, shaped
   by play, its rules shown; not feeding, not experience grinding, not
   hidden conditions.
3. **Power lives in the run, memory in the profile.** Small again each run,
   the den keeps who it was; no meta currency, no stats carried over, no
   upkeep, no clock (the meta's rule, [the core loop](core-loop.md), What
   works).
4. **Chess before mass.** One partner first, a team only if one feels good;
   not a swarm.

Grown later only if that core feels good: the team (a box within the
Battler's 50 MB, swapped at home), the den as a place (jacked into from
SciLab, a reason to visit the real world's other maps), unprimed_hunter's
hunt for a rare virus on a dead end, and the virus run as an event.

## Feel checks (what a playtest of B looks at)

1. **The isolation test with what exists:** a few acts with one Navi chip
   played as the partner, held for its moment. Is the call the best second
   of a battle?
2. **The chess test:** the HeelNavi's practice screen; does picking which
   virus against which pair feel like the owner's chess? It says whether a
   team, and C, are worth it.
3. **The attachment test on paper:** a mock of the den's record for three
   families shown in the Discord thread; do players say "mine"?
4. **The expert's test:** whether a call the player times answers
   unprimed_hunter's invincibility-frame worry.

## The owner's calls (12 December 2026)

Asked with a recommended answer each; he took the recommendation on the
first four and chose otherwise on the fifth.

1. **The target is the feeling**: a virus that becomes mine because of how
   I played, that I could lose, and that the game remembers. The chess lives
   inside it, not before it (chosen over concept C first, and over both as
   equals).
2. **BN6's battle changes only by an idiom BN already had**: the partner is
   called, as a Navi chip or BN3's virus chips are (concept B; chosen over no
   change at all, C, and over a body on the field, A).
3. **A partner deleted in a run is out until MegaMan is next home** in
   Lan's HP, then back (unprimed_hunter's own rule; chosen over out for the
   rest of the run and over never deleted).
4. **Growth stays within BN6's own forms of the family** (V1 to V3, SP, the
   two rares), branching by how it was fought with (chosen over changing
   family, Digimon's way, and over a straight line V1 to V3).
5. **No feel checks first: B is chosen now, from this design** (chosen over
   running the four checks and over asking the players first). The checks
   above stay as what a playtest of B looks at.

## The call, as a mechanic

Concept B worked out with the skill's mechanic lens (the problem, the
dialectic, the budget, the telegraph, the pitfalls). Shapes, not numbers:
the numbers come by measuring.

**The call.** The partner is a chip of the player's own in the folder:
Mega class, one copy (BN6's rule for a Navi chip), drawn like any chip and
Reg'd by its MB. Called, it appears on the front free panel of MegaMan's
row, aimed as a Cannon is by where he stands, does its form's own attack
(BN6's for that virus), and leaves; how many attacks a call holds is to be
measured. It can be hit while it is out. The dialectic is the folder's, a
planned hand against a drawn one ([Reg memory and
TagChips](meta/reg-memory-and-tagchips.md)): every decision it adds is one
BN6 already teaches.

**Its price.** A folder slot; one of the five Mega slots, so it takes the
place of a power the run already gives (the guardians' Navi chips) rather
than adding one; the draw; its code against the folder's; Reg memory if it
is to open every battle (4 MB at a run's start, 20 at the short net's end).
Ours on top: its HP lasts from battle to battle until home, and its MB
grows with its form, so a strong partner is harder to Reg, a loop that
holds back a top form as a sure opener in every guardian battle. Its damage
sits about at the Navi chip it pushes out, act for act; the guardian band
([the core loop](core-loop.md), Phase 2) measures runs with a partner and
without.

**Its growth.** Two counters, both of play that happens anyway: *battles*
it was called in and *finishes* (foes its hit deleted). V1 grows to V2 on
battles. At V2 the way it is used steers the branch: called early, as an
opener and bait, battles fill first and lead to V3; kept for the last hit,
finishes fill first and lead to the rares. A guardian finished by it at V3
makes it SP, the Digimon moment on the act's peak. Rare 1 grows to Rare 2
on more finishes. (BN6's six entries a family are taken as V1 to V3, SP and
two rares by the Battler's spawn's count; which is which and how they
differ beyond colour are to be read from the ROM.) The change shows after
the battle's results: a palette flash of about a second and one of BN6's
boxes. Both counters show wherever the chip is looked at; the den shows the
tree, the forms reached lit and the next ones' conditions once a neighbour
is reached. The shape of its pace: V2 within act 1, the branch by act 2's
guardian, a top form possible at act 3's, so the short net sees the arc.

**The den.** Each family's runs brought, calls, finishes, guardians it
finished, forms reached and how its last run ended, on the HeelNavi's
screen in Lan's HP ([The Virus Battler](../world/level-design/virus-battler.md),
his practice), a page a family with its tree. It is chosen on a PARTNER row
of the JACK-IN SETUP beside FORM, each family with its last run's line. It
opens with the BtlrCard and its Mettaur and Gunner; any family on the card
can be picked. Never feeding, a clock, decay or stats carried over; no
trait handed down.

**A run, felt.** Mettaur picked, code A to fit the Cannons. In act 1 it
turns up in the third battle's hand; MegaMan steps into the Canodumb's row
and calls it, and its wave deletes the Canodumb, a finish; after the next
battle it flashes into Mettaur2. Kept for last hits through act 2, it takes
the sharp way to Rare 1, too big for 8 MB of Reg memory. In act 3 it is
Reg'd, opens every battle, is caught by a Gunner's shot on layer 7 and is
gone until home. It lands the last hit on HeatMan. The run ends at the
Nest; the den writes "Rare 2 reached, 31 calls, finished HeatMan", and the
next run's PARTNER row says so, SP still dark.

### The owner's calls on the mechanic (12 December 2026)

Asked with a recommended answer each; he took all eight recommendations
except the last.

1. **A chip of the player's own in the folder**, Mega class, one copy,
   drawn and Reg'd by BN6's rules (chosen over a Custom-screen button and
   over a gauge on L or R).
2. **Its code is picked on the PARTNER row from any letter**, a folder
   decision (chosen over a code fixed by family and over `*`).
3. **Its HP lasts until home** (chosen over full every battle).
4. **Its MB grows with its form** (chosen over a fixed MB).
5. **Two counters and two branches**, SP for a guardian finished at V3
   (chosen over one straight line).
6. **Chosen on a PARTNER row of the JACK-IN SETUP** (chosen over the
   HeelNavi in Lan's HP).
7. **Silent in BN5's battles**, MegaMan saying so once (chosen over holding
   it until BN5's engine is looked into). Nine runs in ten carry BN5
   ([the core loop](core-loop.md), What the statistics say).
8. **In NetBattles and online from the start** (chosen over leaving it out
   at first).

Open after call 8, for the design before any plan: which form and HP a
partner brings to a NetBattle or the Arena, where no run's growth stands
behind it (the run's form in a run's netbattle; V1 or the den's highest in
the Square), and whether the Arena's rollback and its two-a-side
([the Arena](../online/arena/overview.md)) carry a called virus as they carry
a chip.
