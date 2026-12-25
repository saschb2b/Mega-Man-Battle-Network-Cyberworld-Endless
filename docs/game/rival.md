---
type: Design
title: "The rival: Chaud and ProtoMan"
description: "The rival Chaud and ProtoMan: busting duels against ProtoMan's DeleteTime on each act's duel layer, terms by rung, a netbattle after two duels won, the record, and Chaud's clearance opening official gates."
tags: [game, rival]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-25T18:52:00Z }
---

# The rival: Chaud and ProtoMan

A run's guardians are the Nest's copies. [ChargeMan at his
train](field-games.md#the-train) isn't one, and neither is the
real ProtoMan, with Chaud behind him, who hears Lan is diving the
Cyberworld and wants to see how good he is. He does not fight MegaMan at
first. He races him, on BN6's own verb: busting viruses, timed by BN6's own
DeleteTime. Reasoned with the game-design skill; the owner chose a rival
netbattler (over license exams and the Nest's trials) and access as what
his respect opens.

## The experience

"Someone out there is faster than me, and he is keeping score." A duel is
not a fight dressed up with a prize: it is a time to beat, set by a rival
who remembers every duel, gets faster when he loses, and opens doors when
he is beaten. A player seeks ProtoMan out because the record is theirs and
visible, the target is concrete before they commit, and every win moves
the rivalry toward something they can see coming: the next rung, the next
door, and at the top ProtoMan himself.

Aesthetics (the eight kinds of fun): Challenge first, then Narrative and
Fantasy (BN's own rival, Chaud, keeping Lan honest) and Achievement.
Motivation: competence (a time certified by BN6's own results screen),
autonomy (take the duel or not, with the folder you built), relatedness
(Chaud reacts to your record, not to a script).

Not: a Server with a prize, another battle to farm, or a rival who is
just a harder guardian.

## The dialectic

The run's, restated: **prepare or press on**. A duel costs HP and a hand
of chips in the middle of a layer and gives nothing that makes MegaMan
stronger. It pays in standing (the record) and access (what Chaud's
clearance opens), which only matter to a player who plays on.

## The loop

| Loop | What the rival adds |
| --- | --- |
| Moment | A busting duel: one squad, ProtoMan's time, one term |
| Session | At most one duel an act, announced as its layer begins (Chaud's call), ProtoMan waiting on the layer |
| Meta | The head-to-head record, ProtoMan's times (faster each time he loses), Chaud's clearance, and at the top a netbattle with ProtoMan |

## Patterns

- **The rival as a relationship** (Hades' Thanatos, who turns up in a
  chamber and competes for the same kills, his record and his words
  growing across runs): the rival competes on the core verb, not a new
  one, and the relationship is the reward the player feels first.
- **The staircase, one lesson a rung** (Ascension, Heat): each rung of the
  rivalry adds one term, so each duel teaches one thing.
- **Telegraph honestly**: the squad, ProtoMan's time and the term are said
  before the player accepts; the verdict is BN6's own DeleteTime.
- **Fair challenge, cheap retry**: missing the time costs only the HP spent.
  The viruses can still delete MegaMan. ProtoMan comes back.
- **Meta as variety, not power**: Chaud's clearance opens places, not
  stats: official gates, whose chips are a pick of three, not a stat.
- **The risky elite** (Hades' Charon, Slay the Spire's burning elites):
  the top rung is optional, telegraphed and sharp, its prize permanent;
  its loss costs MegaMan's HP and the clearance, never the run (The
  netbattle, below).
- **Name failure in the fiction's voice**: "Too slow, Lan." "Log out,
  ProtoMan."

## The duel

1. **Chaud's call.** After the arrival, Chaud gives Lan a target or
   challenges him to a NetBattle. The first call distinguishes the real
   ProtoMan from the Nest's copies. Hearing it sets `HEARD_CHAUD` even if
   Lan walks away. A later call can pick up the last result. After a
   tie Chaud wants to settle it. After Lan stopped the fight he asks
   about a rematch. The total score alone could never tell those apart.
   L and the map still help the player find ProtoMan.
   On approach the beam rises on his actual platform. He logs in and
   steps towards the side MegaMan came from. BN5 also stages ProtoMan's
   [arrivals with a jack-in](https://gamefaqs.gamespot.com/ps4/371763-mega-man-battle-network-legacy-collection/faqs/38674).
   Here the step stays inside one panel, even on a raised platform with
   a gap beside it. There is no forced walk. When the player talks to
   him, the camera frames both Navis above the box. It returns for the
   invitation. Coming back after **Later** skips both moves.

2. **The invitation.** On the first visit ProtoMan names the size of the
   squad and MegaMan recognises real viruses. For the NetBattle, Lan
   says what he intends to do if the fight goes badly. The [voice
   rule](../voice/rules.md#directions-from-the-owner) applies to menu
   text too. Nobody predicts a rescue.

   The field holds under one PET window. ProtoMan faces his time, his
   portrait and a single red stripe on the right. He sets the target
   in his own voice. The prize sits below it. The only bright green mark
   is the choice triangle. **Later** starts selected. B leaves too.
   A single press on MegaMan’s last line closes the greeting. The
   script ends there. The offer opens when the box closes, even if
   A is still down. Release A before answering. The first and return
   visits are checked in `tests/scenarios/battle_duel.py`.
   Talking again goes straight to the same invitation. Only **Race** or
   **Battle** spends the attempt. The clock comes from the same roll as
   Chaud's call. A first race on a vault layer can earn clearance for
   Chip Orders while that vault stays sealed.
3. **The squad.** One of the act's own formations, in its band: the same
   viruses ProtoMan busted, fixed by the layer's seed alone. Not by the
   battles fought before it, which keep the random battles from
   repeating themselves: a CONTINUE brings those back as the quit left
   them, and a playtester's "pair of viruses in 0:12.00" came back as
   three in 0:14.50 (session 64). The time is the test, not the squad's
   strength (one above the band deleted a playtester at 100 of 140 HP on
   layer 2, his run over). And no virus that decides when it can be hit:
   a squad with BN6's Quaker or BN5's Powie is rolled again among the
   act's battles (up to eight times, from the duel's own seeded roll). A
   Quaker is out of reach in the air until it lands ("a Quaker lottery",
   three of a playtester's four duels); a Powie stands two seconds on its
   panel between jumps, out of reach in each (BN5's own timer, frame for
   frame in BN6's engine: `build.py xdiff powie_v1`), and two of them made
   an act 1 race "mostly luck", 0:20.85 against 0:10.00 (session 76). The
   race without a hit has no WuNote beside ice or a conveyor on MegaMan's
   side either ([MegaMan's panel](progression/encounter-groups.md#megamans-panel)):
   a step slides him into its bushes, and that lost a player the race (25
   December 2026). BN5's Undernet sets every WuNote of its middle layer on
   ice, and 17 of 40 such races there had one.
4. **ProtoMan's time.** Set from the squad's HP so that a good hand beats
   it and a slow one does not (4 s and one for each 20 HP: a playtester's
   act 1 hand took 27.5 s to the 11 s of 3 s and one for each 30), then
   eight percent faster for each duel he has lost at that rung, never
   under a floor, then give or take half a second from the layer's seed,
   the same on average: a time run to the hundredth (flat seconds,
   0:10.00 and 0:11.00, read as made up beside a playtester's 0:20.85,
   session 76). Tuned by playtests. In the battle, under the Custom
   gauge, MegaMan's time so far against ProtoMan's (and on the second
   rung whether MegaMan has been hit), hidden while BN6's clock holds.
5. **The terms, by rung** (the rivalry's wins, in any run):
   - rung 0: beat his time;
   - rung 1: beat his time without taking a hit. MegaMan can still lose
     HP to a NaviCust bug or a poison panel and win. A hit in the first
     second is forgiven because a virus can ram MegaMan as BATTLE START
     leaves the screen, before the player can act;
   - rung 2: the netbattle: ProtoMan faces MegaMan himself (below);
   - after it, the rungs again, tighter.
6. **The verdict.** After BN6's results, a small window beside the HP
   shows both times during Chaud's reply. A tie goes to ProtoMan. A
   faster time with a hit on the second rung reads HIT. A NetBattle has
   no clock. The line below the result names the gate opened or what
   was earned when the gate stayed shut. The [Emblem
   notice](meta/achievements.md#the-emblem-as-a-shortcut) waits for the
   field to be free, including the first announcement of ProtoMan's
   colours.
7. **The record.** Dad's Records mail gives the score and next challenge.
   If the last duel was a completed race, another page compares its
   times. The Navi Log keeps the score beside Quick draw and Clearance.
   CHAT is MegaMan's recollection. A race lost to deletion skips the
   reply on the field but still gives Chaud something to remember.

   A duel counts once: the profile keeps the last one's run and layer and
   its result, and a CONTINUE from the layer's checkpoint, made before it,
   finds it fought: ProtoMan gone, Chaud's call made, the gate beside him
   as the verdict left it (a player's CONTINUE had met him again, and each
   win anew counted in the record: issue #20).

## The netbattle

The third rung, after two duels won: "Enough racing, MegaMan." No time to
beat: ProtoMan in battle, his own AI and his attacks, to BN6's Showdown
(song 0x22, `BN6_SONG_SHOWDOWN`), a battle theme no other battle of a run
plays: the rivalry's top rung sounds like none of its races or guardians
([BN6 Gregar's own gaps](../multirom/bn6-gaps.md), Music).

- **From the third act.** His attacks are his 1800 HP version's: his first
  slash deleted a 100 HP MegaMan. Before the third act (a later run's
  first acts), Chaud's call and ProtoMan's words say where he will wait,
  in the net's own words ("past the next two guardians"). The invitation
  waits until then. The official gate on that layer opens to
  Chaud's clearance, as any other does, having no duel to be the prize
  of. From it on, his HP is half the act's guardian band's top at most
  (500 in act 3), given as he spawns (a hook on BN6's spawn, docs/
  [Running the game's own logic](../engine/emulation/overview.md)): his attacks
  stay his 1800 HP version's, some ten times a guardian's damage a
  second, and at the band's top (1000) a playtester's act-3 MegaMan, 460
  HP and chips of 120 at most, ran after one hand (session 50). His tells
  (his shield and what gets past it, the panels he lights before he
  dashes in to slash, the one panel, MegaMan's own, that stands for a
  WideSword down its whole column: a playtester asked for them, then met
  the cross, a diagonal, a row and that one panel) are MegaMan's battle
  data on ProtoMan's copy, in Dad's mail once it has been fought; MegaMan
  no longer recites them as the netbattle is offered (the voice sweep of
  19 October 2026: MegaMan never coaches, [Voice](../voice/rules.md#what-nobody-says), What nobody
  says; docs/voice/sweep/story.md).
- **A real fight, never the last.** BN6 deletes MegaMan in a netbattle
  as anywhere: its GAME OVER starts inside the battle, as he falls
  (tried: the battle options' bit 0x08 is a link battle, which waits for
  a partner; bit 0x800000 makes his HP full after a lost battle, too
  late; clearing `EVENT_1733`, which the deletion sets, changes nothing).
  So the blow that would delete him is taken short of it: he keeps 1 HP,
  and the battle ends at once as BN6's draw ends one, its DRAW! not shown,
  as an escape ends (result 3, no reward, his HP as it stands;
  `src/director/battle_spare.c`; [BN6's battles, the battle loop and
  banners](../rom/battle.md)). Lan stopped the battle. The duel is lost.
  Lan can promise to stop it beforehand. MegaMan can thank him when it
  actually happens. Running from the fight counts as a loss too.
  Until 0.15.1 the deletion ended the run, the stake said ("If ProtoMan
  deletes us, the dive's over."). The statistics of 6 to 26 October 2026
  had it ending 30 of 88 lost runs, for 24 players, 12 of them on layer 8,
  the third act's duel layer where it first stands, against one on the
  races' layers ([the core loop reviewed](core-loop.md)): the rivalry's top rung was the
  game's most common death, an hour's run lost to one optional fight, and
  its own "fair challenge, cheap retry" broken. A 400 HP MegaMan standing
  still lasted 12 seconds, 90 to 150 a hit. The owner's call, 26 October
  2026: a lost netbattle costs the HP and the clearance, never the run.
  A race's squad (rungs 0 and 1) deletes as any battle does.
- **Won**, Chaud: "...Jack out, ProtoMan. You beat him, Lan." and his full
  clearance.

## Chaud's clearance

Level one after the first duel won, level two after the third (the
netbattle). Official gates stand on normal layers from the second act,
one layer in four (from the layer's seed, not its rolls), never with a
Navi gate, a vault or a dark warp; each is level one or two. And one
stands on every act's duel layer, beside ProtoMan, the only gate there:
level one in the first two acts, two from the third. A gate elsewhere opens once
the clearance reaches its level. Beside ProtoMan it takes a win on this
layer as well. The director sets `LAYER_CLEARED_FLAG` (0x1456) for the
[capsule](reward-pick.md#capsule-access). An invitation names the
reward within reach. A player with
full clearance can still win the local gate after the rivalry cycles
back to a race.

- **Sealed.** The PET shows a Security Cube. The readout
  distinguishes a missing clearance from a duel still to win here and
  a lost duel. It reads the result again on arrival at the capsule.
  No choice appears while the lock holds.
- **Level one also brings the TagChip system** (issue #51, [The meta layer](meta/overview.md)):
  BN6's TagChip key item in every run after, the folder EDIT's "Choose
  TagChip"; Chaud says so with the clearance, naming it, not explaining
  BN6's own system or its button ([Voice](../voice/rules.md#what-nobody-says), What nobody says).
- **Level one: an official Chip Order.** Three standard chips the Library
  holds (held in any run), as BN6's Chip Order orders only chips seen,
  one to take, in the folder's codes where they come in them: its
  uncommon and rare ones, the common ones only while it holds too few (a
  playtester's order offered IceSeed at 10). Each shows what it hits for.
- **Level two: the official vault.** Three Mega chips, one to take.
- Chaud names the clearance when Lan earns it. After the second win he
  offers full clearance for beating ProtoMan himself.

## What BN6 gives it

- The DeleteTime: a u32 at `0x020348C0`, frames the battle has run (it
  holds on the Custom screen and in the pause), which the results screen
  shows as seconds and hundredths, cut (616 frames: "0:10:26").
  [ROM data](../rom/overview.md).
- The [battle hook](../engine/emulation/hooks.md) counts only
  [BN6's hit damage](../rom/battle.md) to MegaMan. Even a shot that
  costs just 1 HP through UnderSht counts. The live clock and Chaud's
  verdict use the same record.
- The white circle on ProtoMan's helmet is in the original portrait.
  Comparing the field greeting to Gregar's own chat at the same blink
  matched all 1,920 pixels of the 40 by 48 face.
- Chaud's face (the chat's `@C`), ProtoMan's overworld sprite (`0x3B`)
  and his navi (`11`, for the netbattle): his AI and attacks BN6's, but
  for his cross, which in BN6 can leave him untouchable for the rest of
  the fight and here gives him his panel back as he lands (docs/
  [Fidelity](fidelity.md), issue #55).

## Phases

1. The duel: the call, ProtoMan on the layer, the terms of rungs 0 and 1,
   the battle, the verdict, the record. LAYER_MAKE (a new object). Done.
2. The netbattle rung, and Chaud's clearance: official gates on later
   layers, sealed for a Netbattler without it, each holding what only an
   official's pass reaches. Done.
3. Tuning with the playtest loop: ProtoMan's times against real hands,
   and his netbattle against a third act's MegaMan.

## What could go wrong

- **Times that are not fair**: a squad whose time depends on a lucky
  draw. The squad is fixed and its time set from its HP; the first duels
  stay loose until playtests set them.
- **A duel that reads as a chore**: one an act at most, never on a
  guardian's layer, and never forced.
- **A netbattle that ends a run unfairly**: it did, a third of lost runs
  (The netbattle, above); now his deleting blow ends the battle, not the
  run. Optional, starting on Later, its stake said, a run from it allowed,
  from the third act only, with his HP at half the act's guardian band's
  top and his tells in Dad's mail. What to watch now is the other side: a
  loss too cheap to fear. It leaves MegaMan at 1 HP with a layer's heal
  to find and the clearance unearned; if the statistics show players
  taking it without a plan, the next lever is what a loss costs (the
  layer's heal spent, or the next duel's rung), not the run.
- **The copy and the real ProtoMan**: the Nest copies ProtoMan as a
  guardian too. Chaud says so ("A copy. It'll never match the real
  thing.") the first time the copy is met.
