---
type: Playbook
title: "How an event grows"
description: "A proposal for making a decision on one dive matter hours later, with a playbook for new events and a first experiment at the Virus Battler's practice court."
tags: [game, design, events, home, progression, online]
status: draft
generated: { by: codex/gpt-6.3-astra, at: 2026-12-18T01:20:59Z }
sources:
  - id: brief
    resource: "Owner's request for a varied event playbook, 18 December 2026"
    author: human:saschb2b
  - id: incursion
    resource: "https://www.pathofexile.com/incursion"
    title: "Grinding Gear Games, Incursion"
  - id: betrayal
    resource: "https://www.pathofexile.com/betrayal"
    title: "Grinding Gear Games, Betrayal"
  - id: heist
    resource: "https://www.pathofexile.com/heist"
    title: "Grinding Gear Games, Heist"
  - id: delirium
    resource: "https://www.pathofexile.com/delirium"
    title: "Grinding Gear Games, Delirium"
  - id: blight
    resource: "https://www.pathofexile.com/blight"
    title: "Grinding Gear Games, Blight, Manage Your Master Missions"
  - id: offers
    resource: "src/core/run_glitch.c, src/core/run_tourney.c, src/core/run_relay.c and src/core/run_battler.c at a3fb9bb06"
    title: "Which acts can hold each event, sampled on 18 December 2026"
  - id: square
    resource: "server/cyberworld_server/traces.py (Traces.split and fastest), protocol.py (week_splits) at a3fb9bb06"
    title: "What the weekly Board can currently compare"
  - id: people
    resource: "src/layer/tourney_words.c, src/world/place_lines.c, src/director/spar.c and src/layer/glitch_words.c at a3fb9bb06"
    title: "The spectator, the classmate, the practice court and the copy"
  - id: proposals
    resource: "Design hypotheses from the owner's brief, the league comparisons and the game's current encounters, 18 December 2026"
---

# How an event grows

**Start with the round you walked away from.** You beat the Red Battler's
first pair. He shows you the next two. You take the pot. Back at home the
HeelNavi has *that pair* lined up on the practice court. You play out the
bet you passed up. A few dives later, you walk up those
stairs and find yourself playing **against the team you taught him**.

That's the test I'd use for a big event. **What can I do tonight because
of a choice I remember making yesterday?** A different player at the
same depth, with the same number of wins, should have a different answer.

This is a design proposal. The experiments below need the owner's call
before implementation. The [calendar seasons](seasons/overview.md) can
keep dressing the world. There's no expiry date on learning to beat
your own team.

## The playbook for a new pitch

Write the story a player could tell a friend. Then cover the names,
the loot and the difficulty numbers. Can you still tell which event
they played? Use these questions in any order.

| Question | A useful answer |
| --- | --- |
| What's fun the first time, even if it ends here? | Show one moment of *prepare or press on*. Name what I can see before committing, what I give up and how I can walk away. |
| What did **I** put into the world? | A team in particular positions, the breach my teammate made, the opponent I refused to risk my pot against. Keep the smallest fact that distinguishes two players. |
| Who or what acts on it? | Give a person a desire of their own and something they can actually do. A place can remember through its shape. Another player can pick up a challenge while I'm away. |
| What can I choose later that I couldn't choose before? | Write two plausible histories and play out both returns. If the sole difference is a line of thanks, the mechanical part still needs work. |
| Where can I pursue it on purpose? | Try a regular fight, the next fork, a practice court or the Square. For a rare roll, describe the next evening **without** that roll. |
| How does my role change with experience? | A pupil sets the test. A frightened spectator enters. An explorer decides which road others can take. Name the moment the relationship pays off. |
| When is it enough? | A story can end. A good match can stay available forever. Say what survives defeat, what resets and why a veteran might still choose it with every prize removed. |

**Vary the starting point.** Before adding an event, compare it with
its nearest neighbour on these dimensions. If the same actions still
work after swapping the characters, change the design or fold it into
that neighbour.

| Start from | What changes with play | Where the player feels it | Natural ending |
| --- | --- | --- | --- |
| A bet I refused | Who sets the opposing formation | The court, then my next wager | I can beat my own best idea |
| A signal I answered | Which voice initiates the exchange | An ordinary layer | We recognise each other |
| A road I fought for | Which places I can connect | The next fork, then a map I build | I clear my own mission |
| A spectator's ambition | Who teaches whom | A challenge during normal battles | He enters his own tournament |
| A class project | Which chips work together | A folder assembled from many dives | One folder answers the whole class |
| Another diver's record | Whose time everyone is chasing | The Square | A different course next week |

When a release focuses on events, I'd pick one to develop deeply. Let other
encounters stay brief or show a consequence of that one. If the
court is the focus, a Rare joining the Den is already part of its next
chapter. Give the player a reason to try that resident against the
HeelNavi before designing another kind of encounter.

## Why the next encounter is often too late

[Chaud and ProtoMan](rival.md#the-duel) already do something special.
Chaud sets a time, then cares whether you got hit, then puts ProtoMan on
the field himself. Winning changes what he's willing to do with you.
His clearance matters away from him. Compare the
[tournament](tournament.md#the-ranks-how-it-evolves). Beat a finalist
and he comes back in round two of the next bracket. That's a great
relationship if the run has another bracket.

I counted eligible acts in 65,536 seeds with every extra on and BN4
available. These are opportunities on the route through every act.
A player still has to get there, notice the event and choose it.

| Event | Short net with an offer | Short net with another | First endless cycle with another |
| --- | ---: | ---: | ---: |
| Glitch | 21,831 (33.3%) | 0 | 0 |
| Tournament | 25,471 (38.9%) | 1,879 (2.9%) | 20,913 (31.9%) |
| SciLab Link Relay | 10,284 (15.7%) | 0 | 6,711 (10.2%) |
| Virus Battler | 65,536 (100%) | 16,158 (24.7%) | 53,173 (81.1%) |

All columns count nets out of 65,536. “Another” means at least two
eligible acts. For each mode, set the run seed to the low 32 bits of
`i × 0x9E3779B9` for `i` from 1 through 65,536. Count true or nonzero
results from `run_glitch_at`, `run_tourney_at`, `run_relay_at` and
`run_battler_at` at depths 4 and 7, adding 10, 13 and 16 for endless.
This checks the rolls before map placement, without playing a ROM.[^offers]

So a second appearance is a poor place to hide the best idea. Give the first
meeting a satisfying end and let something more common pick up the
thread. [SciLab](real-op.md#battle-lab-real-op-toggle) already does
this. Meeting a Relay opens Real Operation in the Battle Lab. You can
spend an evening trying different folders even if you never roll
Protocol 2.

## What to borrow from Path of Exile 1

These are Grinding Gear Games' descriptions at release, read on
18 December 2026. They explain the designs. They can't tell us which
ones our players would enjoy.

| What grows | What the player actually does | What that suggests here |
| --- | --- | --- |
| A place in [Incursion](https://www.pathofexile.com/incursion) | Choose which architect dies and open doors in the past. Later, walk the temple those decisions produced.[^incursion] | Make the player recognise their own route in the place they reach. |
| Relationships in [Betrayal](https://www.pathofexile.com/betrayal) | Deals change loyalties. Friends can intervene and enemies can sabotage one another. The people in a safehouse determine what's there.[^betrayal] | Someone remembers you most convincingly when they take a side. |
| A crew in [Heist](https://www.pathofexile.com/heist) | Protect a specialist on a job. At the Rogue Harbour, plan a Grand Heist that needs several specialists together.[^heist] | Let a finale ask players to combine skills they used separately. |
| Familiar fights in [Delirium](https://www.pathofexile.com/delirium) | Walk deeper into the mist, then choose how much of its danger to put on a whole map. Old encounters play differently inside it.[^delirium] | A strange rule learned in one place can change how you read an ordinary fight. |
| Control over time in [Blight's Master changes](https://www.pathofexile.com/blight) | Save missions earned while mapping and later ask a Master in the hideout to run one on a chosen map.[^blight] | Home lets me pursue an interest when I have time. |

The distinction I would keep is **finding something by chance and
coming back to it on purpose**. Let players build up something they can
use directly, like a set of opposing lineups, a route they made or a
time somebody else is trying to beat. A pile of interchangeable tokens
would erase the part that makes it theirs. The [core loop](core-loop.md#what-works-and-must-not-move)
also rules out a new meta currency and crafting gates.

## The first experiment, the team he kept

Today the [Virus Battler](../world/level-design/virus-battler.md) gives
you a BtlrCard even if you refuse the stake. It opens both the
[Den](virus-partner.md#joining-the-den) and a court where a former card
seller lets you spar against any round for free. The court forgets its
results when you leave. The wager has a particularly good story to tell
him, because you saw the next pair *before* walking away.

**Try the smallest part first.** Let the card remember the Battler,
round and outcome at the end of a real series. When you visit the
HeelNavi, his practice list opens on the round he wants to talk about.

| How it ended | What he wants to know | What I can try now |
| --- | --- | --- |
| Took the pot | Were you right to stop? | The next pair I saw and declined. I can try moving my front virus back. |
| Lost or drew | Was it the team or where you put them? | The exact round that cost me the pot. I can keep the families and change their positions. |
| Cleared the series | Could anybody else have done it? | The final pair again, with a different member of my card if I like. |
| Passed on the stake | Nothing yet. | Browse every round as today. |

The old seller likes to think he can spot a winner. Let him back the
two starters he used to sell even after the player has a garden full
of Rares. His favourite is easy to understand and sometimes wrong.
He only knows what the card brings back. A practice win can make him
change his mind. It can never tell you how an unplayed bet *would*
have ended.

Put a small court mark beside the settled result, then the same mark
beside the round at home. No call on the boardwalk. Keep the latest
settled series until another replaces it, including if the dive ends
before the next visit. Leave every other row playable. A player who
walks straight to the pink pad misses no pay.

**If people go back to settle the question, let the HeelNavi learn.**
After solving that round at home, offer to show him the winning
formation. He sets up those same families on the opposite side, in
the same rows and at the same distance from the centre. Beat them
with anything legal on your card. You can let him keep his favourites
or teach him the formation that finally broke through.

Now a Rare in an ordinary fight means something specific. Yesterday I
couldn't get through my own Mettaur and Gunner. Today I caught a family
I want to try against them. If it wins, do I give away my answer?
The first time he turns it against me is the payoff. The Den can stay
a place to care for that resident. The ex-seller has become a rival
with a style I recognise.

**Bring it back to the wager.** On the next real series the card
identifies his current team. Try to back them against the pair on
offer, change the lineup or bank the pot. If they go down, the court
has its next argument. That works even if the next Battler is a
different colour. The live opponents, budget, [stake and prizes](economy/virus-battler-stake.md)
stay put. No training bonus or partner growth for doing this.

The first experiment only needs a remembered round. Fielding a
player's formation as opposition is a separate feasibility question.
Check legal placement, side behaviour and whether there's a credible
counter with just the starters before promising it. If that fails,
try his challenge on the existing round with one family changed.
If everyone solves it once and leaves, keep the useful shortcut and
spend the next design pass elsewhere.

## Give each event a different future

### Glitch can learn your knock

Today the [copy](glitch-layer.md#the-copy-at-its-heart) asks to be
deleted. It says *us*. Its forms can include a guardian who ended an
earlier dive. Mystery Data makes the layer come apart, defeating the
copy quiets it, and the same Glitch never comes up twice in a run.

I'd give the two broken columns at the heart a use. Each sends a
distinct pulse to the copy. Answer from either arm and the copy
imitates you. Alternate sides or repeat one and it plays back your
little knock. Give it a visible shape as well as a sound. Anyone
going straight up the middle gets the fight and chip choice as today.

Then let the recording outlive the floor.

* **At home**, the same knock comes from an unsigned message in the
  [Endless Net BBS](meta/rumors.md). It stops one beat early.
  Finish it and two garbled voices separate. One wanted the noise to
  stop. The other was afraid both would disappear. Leave it unread
  and it waits. The useful discovery is that the two columns can
  carry different voices.
* **On an ordinary dive**, an optional bystander with a bad connection
  taps out *your* ending. This time the copy starts a new phrase and
  leaves you the other half. Choose which voice to answer. That
  voice leads the next call. The moment it calls first, unprompted,
  should settle whether anybody survived. This exchange can finish
  in runs with no Glitch roll. Leave the bystander's usual rumour
  available.
* **At a later heart**, make the difference playable. With three
  valid forms, the leading voice shows which of the last two comes
  next. Answer the other arm to reverse those two. The same opening
  form, HP pool and prizes stand. If a form with a shot still in
  flight comes before a close attacker, I might hold my finishing
  chip until the shot passes. [Shots already fired](glitch-layer.md#the-copy-at-its-heart)
  can survive a swap. That makes order worth testing.

Both arms should work on the first visit too. The history gives the
signal meaning. It buys no control over the roll. Preview only known
faces and use distinct pulses for the rest. Omit the order choice
when the fight can't support it. The hard test is whether players
recognise their knock on a perfectly healthy layer. If they think the
save is damaged, move the reply entirely into the BBS.

### A tournament spectator gets the nerve to enter

One [spectator at the ring](tournament.md#the-venues-pieces) already
doubts he can last three rounds. After the bracket, let him ask
Lan which moment he should study. Pick a quick
win or a round survived by a sliver of HP. Only offer things that
happened. If you went out in round one, you can still show him where
you got caught.

He sends his own attempt to the [Academy club](../world/home/asterland-and-academy.md).
Give Lan the other end of the exchange. In ordinary virus fights, can
he put together three fast wins, or three clean ones? Borrow the
[club's existing challenges](../world/home/jobs.md) as ways of
demonstrating the lesson. Let the spectator acknowledge the battles
he was sent, with no second job slot or second payment.

His first bracket is a short report from *his* side, available through
the BBS even if another tournament never appears. He tries Lan's
lesson, gets through the round that frightened him and chooses his own
style for the next. Now he can set Lan a challenge in the discipline
Lan neglected. Let the report end there if the player is done.
The tournament keeps its one try, run ranks, actual rematch and
champion's prize. No extra entrant has to displace a seeded opponent.

### Liberation can become a map you make

[Finding the sealed route](liberation/special-routes.md) already costs
phases that might have earned a better par prize. It changes what you
can choose at home, sometimes even who waits at the Nest. Keep that
choice and its consequences inside the run.

Make the [green line at the fork](ways-on.md#the-teases) retrace the
actual breach, with the teammate who took the route panel at its tip.
If MegaMan did it alone, that's his mark. Carry the turn in that line
through the transition when you take the way. It should be possible to
point at it and remember spending a phase on the wrong side of that
barrier.

For the longer game, keep a sketch of the pocket you opened whether
or not you took its road. The sketch records the shape of the barrier,
where the key was and how you got in. At home lay sketches from
different dives around a Darkloid to make a mission of your own.
Putting a narrow breach next to an open field gives the team room to
fan out. Join two narrow ones and the same teammate may have to be
in two places at once. Try both arrangements, then play the board.

That is the most expensive pitch here. Try joining a pair of existing
pockets on paper first. If rotating them never changes which teammate
you want or where to spend an Order Point, stop at the fork. A playable
version would need the [board's solvability checks](liberation/quality-bar.md),
including for MegaMan alone. Keep the [team and prize rules](liberation/decisions.md)
on live boards. At home there is no payout and no route back into the run.

### Let some events finish

Keep [Crosstalk](crosstalk.md) short. The chip you leave behind decides
which two signals reach the far bank together. You fight your own
choice while you can still remember the alternative. That is a complete
event. Giving every encounter a long tail would leave the player with
a list of unfinished business after every act.

## Two pitches for future events

### The class folder starts at school

There's a kid in class 6-1 whose Navi keeps losing to a Mettaur.
Suppose the class passes around a folder. Everyone gets to make
one substitution and has to leave it good enough for the next kid.
You try it against the Mettaur at school. Easy. Then another kid
adds the fight *they* keep losing. Can the same folder answer both?

During ordinary dives, look for a play worth showing the class.
At home, propose one Standard chip you actually used that act and
choose which chip in the class folder it replaces. Try the swap
before keeping it. Nothing leaves the Pack. A modest chip in a code
that fits several hands might do more for the class than the biggest
hit Lan landed all night.

Let each pupil keep their favourite chip in the folder when they
pass it on. The finale is a club exhibition against the class's
trouble spots with the same thirty chips. Passing it retires that
edition of the folder. The club can start fresh with different
favourites. This is a shared project among fictional classmates,
playable offline. Keep the tests isolated like the
[Battle Lab](battle-lab.md#built), leaving both the player's Lab
folder and the next dive untouched. Test the puzzle with a few
handmade fights before attempting to track chip use.

### The week's DeepNet starts with somebody else's time

**Can one diver beat a whole week's worth of specialists?** The
[shared dive](../online/shared-dive.md) already reports the week's
fastest guardian fights by party size. Let a player on the Square's
Board take a copy of the current solo times into a dive. Each split
belongs to the diver who set it. Freeze the targets for that attempt.

At first the Board has gaps. Be the first to put up a time for a
guardian. Later an early specialist can try to win back the lead
at that fight while somebody else works on the Nest. By the weekend
you might recognise the same two names trading places. Try to beat
their combined battle time on one dive. A folder built to burst down
the first guardian could cost the lead at the last one. At the next
visit to the Square, see whose time you took and who took yours.

There is a catch. The server groups the Board's guardian times by
week, act and party size. The broadcast lacks the guardian and the
branch.[^square] Start with the common first guardian alone. A full
course would need matching opponents and a route one player can
actually take. A party fight, different branch or missing time leaves
the individual targets available. With a quiet Board, race your
earlier self.

The Board is home for this one. The [week's boundaries](meta/weekly-net.md)
hold. No reserved crew spot, changed opponent, new ranking prize or
progress on a normal profile. A late arrival gets the most interesting
challenge immediately. The next week starts with a different course.

## How to decide whether to keep going

Start with the practice court. The Battler is eligible even in short
nets, the court already runs every round and a loss gives us as good
a reason to return as a win. Test the risky assumption first. Does
recognising your own unfinished business change what you do?

1. **Play the same wager both ways.** Cash out before a pair, then in
   another session lose to that pair. Have the HeelNavi respond to
   the reason you came back. A player should be able to say why that
   pair is waiting without a recap. Try a sweep and a refusal too.
2. **Leave a gap.** Finish the act or lose the run, skip home once,
   then return on another evening. Compare a marked round with the
   current free choice of any round. Watch for an unprompted return,
   a change in formation and a different decision at a later wager.
   Ask what they expect the HeelNavi to do next.
3. **Try to break the idea.** Run with only the starters and again
   with a large card. Remove new prizes. If one formation answers
   everything, fix the challenge before adding a history. If a
   player visits once for the mark and never experiments, we've
   improved navigation. We haven't established a relationship.
4. **Watch the players who skip it.** Compare time and required
   inputs from the blue pad to the pink one. Protect the straight
   walk through [Lan's HP](../world/home/lans-hp.md). If an event
   needs an errand every act, move the decision to where it matters.

The [run log](../devtools/run-log.md) already counts series, decisions
to fight on and pots taken. For this test, tally separately who was
offered a return, who noticed, who tried it and who changed their play
afterwards. Compare only players who had the relevant opportunity.
A higher rate of gambling isn't the goal. Knowing exactly why you took
the money this time is a good outcome.

Keep new memories local to ordinary profiles. Check a loss before
home, a quit and CONTINUE, an old save, an absent optional ROM,
[extras switched off](meta/extras.md) and a [typed seed](meta/seeded-runs.md).
A disabled event can wait quietly. A replay should never count twice.
Keep personal history out of generation and out of the week's contest.
Keep the [partner's approved exception](virus-partner.md#growing-up)
specific to that bond.

The first owner decision would be whether a wager can leave that
single round on the card across dives. Mirrored teams, a different
order for the copy's forms and changes to online comparisons are
separate calls.

[^offers]: The eligibility functions in `src/core/run_glitch.c`, `run_tourney.c`, `run_relay.c` and `run_battler.c` at `a3fb9bb06`. The probe set the BN4 availability flag and used no cartridge data.
[^incursion]: See the sections on changing history and exploring the ruins in the linked Incursion announcement.
[^betrayal]: See the Syndicate encounter, negotiation and safehouse sections in Betrayal.
[^heist]: See the Rogue Harbour, specialist and Grand Heist sections in Heist.
[^delirium]: See the effects on earlier encounters and the map orbs in Delirium.
[^blight]: The Master Mission change was part of the Blight update, separate from Sister Cassia's tower defence encounter.
[^square]: `Traces.split` and `Traces.fastest` in `server/cyberworld_server/traces.py` and `week_splits` in the same folder's `protocol.py` at `a3fb9bb06`. The server also keeps individual layer records.
