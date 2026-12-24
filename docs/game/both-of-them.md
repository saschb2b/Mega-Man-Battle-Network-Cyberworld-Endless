---
type: Design
title: "Both of them"
description: "The other MegaMan comes home: he waits where the last endless run was lost, HP or no HP decides how he's met, he lands behind MegaMan at Lan's HP, lives at Dad's lab and rings now and then, and from that day whoever calls down there isn't him."
tags: [game, design, story, friends, home]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T00:00:00Z }
sources:
  - id: brief
    resource: "Owner's question of 23 December 2026 on the night crew's last line: with both coming home there are two MegaMen at the end, so what comes of it? Good as a hook, but the story can't end there and it mustn't go to waste"
    author: human:saschb2b
  - id: answers
    resource: "Owner's answers of 23 December 2026: he's good in Dad's hand and bound to Lan, so the two are in touch now and then, he's Dad's assistant with the endless net as his home, and nobody plays as him"
    author: human:saschb2b
  - id: branch
    resource: "Owner's question of 23 December 2026: we either help the copied MegaMan or we meet him as DarkMegaMan, so is he still there to be taken home?"
    author: human:saschb2b
  - id: code
    resource: "src/director/other_mega.c, other_words.c, home_other.c, echo_words.c, camp_endless.c and tests/scenarios/both_of_them.py"
    title: "What the profile keeps of him, what is said, and what is checked"
  - id: copybot
    resource: "bn6f CompText8781048, CompText8773730 and CompText8758D98, https://github.com/dism-exe/bn6f"
    title: "BN6's CopyBot: Lan sends MegaMan into one, its battery runs flat, and there's a charger at the foot of its stand"
  - id: depth
    resource: "docs/game/core-loop.md, the players' statistics of 6 to 26 October 2026"
    title: "How deep players get"
---

# Both of them

> **Man in the white coat** · ...Which one's Lan's?
>
> **Dr. Hikari** · ...Both. They're both coming home.

This used to be the last thing [the night crew](base-camp.md) said, and
the owner asked what comes of it. Two MegaMen, and then?

**He comes home, he stays himself, and he goes to work with Dad.**

## There is one of him

The game shows another MegaMan in five places and never said whether it's
the same one.

| Where | What he says |
| --- | --- |
| The short net's end, on the Nest's floor | "...Lan? Can you hear me?" |
| [Where the last endless run was lost](progression/structure.md#the-fight-he-lost) | "Lan! I've only got 12 HP left!" |
| In a guardian's place, [as DarkMegaMan](progression/structure.md#the-voice-the-core-kept), if he got no HP | "...I was gone. Then I wasn't." |
| [Layer 20](progression/structure.md#the-last-command) | "How long have you been waiting!?" "...Since you went home." |
| Layer 38 | "...Both of us?" |

A run forgot him when it was over, so it couldn't be one story. Now it's
him each time, and he remembers. He wakes up at the short net's end and
falls, and whatever MegaMan has lived through up to the battle he's found in
is his as well: "That was us back home!" From there on he has a life of
his own. [Who made him](unknown-caller.md#what-really-happened) comes out
later.

Two endings come to mind for him, and both break Dad's promise. If the two
become one, one of them is gone and nobody will say which. BN6 has [told
that story](../research/sources.md#two-megamen-and-the-series-endings-23-december-2026)
with Colonel and Iris. If he gives himself up, as BN3 ends, he was the
spare one.

## Where he waits

An endless run ends somewhere, and he goes there. The lab sees it on the
night of the first one, before the run's summary.

> **Woman** · Doctor. The other one's stopped walking.
>
> **Man in the white coat** · That's where MegaMan fell! What's he doing
> there?
>
> **Dr. Hikari** · ...Calling.

"Get the backup ready," he says, and then come the two lines at the top.
The layer's number stands on the wall. The player has just lost there. A
run lost in its first act shows the lab [the second signal](base-camp.md#what-is-told-and-when)
for the first time.

Dad is on the phone as the next run begins. "Someone's calling. From layer
4." "That's where we lost!" "Who is it,Dad?" "...It's you,MegaMan." After
that it's MegaMan who says how deep. Before the first endless run Dad had
only heard a voice, and wasn't sure whose.

"Both" used to be said on the night before the endless net's Nest, and few
get there: of 43 endless runs that ended in October 2026 three ended at its
Gregar. Now everyone hears it who has lost an endless run.

## HP or no HP

He calls from the fight he's about to lose and MegaMan can send him a
quarter of his own HP. The question and its price are what they were. Both
answers lead home.

| | MegaMan sends it | MegaMan doesn't |
| --- | --- | --- |
| There | "Lan! We did it!!" "Wait for us at the exit!" | "...Lan? Can you hear me?" The core pulls him in |
| After that | He goes on ahead and once sends HP back | Two layers down or more he stands in the guardian's place. That's DarkMegaMan. Beaten, he has his own face again |
| At the end of that act | He stands at the exit and walks out with them | The same |
| MegaMan falls first | He waits where MegaMan fell this time | The same. If it was DarkMegaMan who beat him, he calls about that: "I can't stop it!" "My arm... It's moving by itself!" |

Nobody is locked out by a No. It costs a fight against somebody stronger
than the guardian whose place he takes. And he has counted.

> **MegaMan, the other** · You didn't send me any HP.
>
> **Lan** · ...No.
>
> **MegaMan, the other** · ...I was so angry,Lan.
>
> **MegaMan, the other** · But you came back.

Whoever sent some hears their own numbers.

> **MegaMan, the other** · You had 60 HP left. You sent me 15.
>
> **MegaMan** · ...You counted?
>
> **MegaMan, the other** · I counted.

A run that gets past the Nest without him meets him on layer 20, and he
walks out of the second Nest with them.

## Two at the gate

That act's exit leads to [Lan's HP](../world/home/lans-hp.md), as always.
This time a second beam comes down on the blue pad, behind MegaMan.

> **MegaMan, the other** · ...Lan? Which one of us is yours?
>
> **Lan** · Him.
>
> **MegaMan** · You didn't even look!
>
> **Lan** · I don't have to!

Dad said so on the first night: Lan won't have to ask. "Go on,then. I'll
wait here," says the other one, and Lan takes him along as well.
"Lan,you've only got one PET!" "I've got two hands!"

## A body

The next thing we see is the lab. BN6 has the CopyBot, a machine a Navi can
jump into and walk about in the real world. The cartridge draws MegaMan for
it, and [SciLab's keynote](keynote.md) uses that figure already. Dad has
one. His MegaMan walks about in it and Lan's stays in the PET, so nobody on
the screen can take one for the other.

He gets into it and falls over, because everything's so heavy up here. Then
somebody has to ask.

> **Man in the white coat** · Doctor... What do we call him?
>
> **Dr. Hikari** · MegaMan.
>
> **Woman** · And the other one?
>
> **Dr. Hikari** · ...MegaMan.

Then Dad asks him what he remembers, and he says once what he is.

> **MegaMan, the other** · Everything he does.
>
> **MegaMan, the other** · Then I was falling. For a long time.
>
> **MegaMan, the other** · And then the battle you lost was all around me.

Lan is still on the line. "...Since WHEN did you know,Dad!?" "...Since the
Nest." "Next time just SAY so!" Dad says he will.

From then on he's in the lab's scenes, on the CopyBot's stand beside Dad's
desk. In a dive nothing changes. One MegaMan stands at Lan's side, and
every line and every battle of the game is made for that. The one at the
lab gives no HP, no chip and no easier layer.

## He rings

Once a run at most, at Lan's HP, when nobody is saying anything else. There
are seven calls and each is told once.

Whoever sent him HP hears the PET ring a single time. He has hung up again,
so Lan calls back.

> **MegaMan, the other** · ...Lan? The coffee here's really bad.
>
> **Lan** · Is that why you called?
>
> **MegaMan, the other** · ...Yeah.
>
> **MegaMan** · He just wanted to hear you,Lan.

Whoever didn't hears nothing. "He hasn't called,Lan," says MegaMan, and
it's Lan who has to.

The second call is about the one evening they don't share. The two are the
same up to MegaMan's fall. One was home a moment later. The other still had
the hit to come, and it hadn't looked like one to him.

> **MegaMan** · What's the last thing you remember?
>
> **MegaMan, the other** · He raised his hand,so I waved back.
>
> **MegaMan, the other** · ...It hurt. And then?
>
> **MegaMan** · ...Then I was home.
>
> **MegaMan, the other** · ...Oh.

The other five are what living with Dad does to him.

## A fifth plate

On the night Dad is [home for dinner](../world/home/mom.md#the-night-he-is-home)
Lan's mother lays a fourth plate, for MegaMan. The first such night after
the other one is back there are five.

> **Mom** · Your father said BOTH of them.
>
> **MegaMan** · He's still up at the lab,Mom...
>
> **Mom** · Then your father can carry it up there.

## The voice

He's home, and somebody still calls from where the last run was lost, with
the words he had there. He hears it, up at the lab.

> **Lan** · It's him!
>
> **MegaMan, the other** · ...Lan? I'm at the lab.
>
> **Lan** · Then who's calling!?
>
> **MegaMan** · ...It just says UNKNOWN.

Everything he was out on the layers is somebody else's from then on: the
call from the loss, the figure that walks along on layers 20 to 22, the
answer out of the core on 38, and DarkMegaMan, whose card reads "But he's
home...". HP can still be sent, to "it". The face in the box has its
scanlines on violet, where his are on blue. On 22 nobody promises anything.
BN6 shows a page the frame after its script has run, so the mark that lights
the face is read a frame late (`talk_voice`, `src/director/talk.c`), and his
last page keeps it until the box has closed.

> **MegaMan, the other** · ...Don't answer it,Lan.
>
> **Lan** · ...Where's home?
>
> **The voice** · ......

Nobody says who it is, because nobody knows. It uses the words he had there
and no others. Later it calls [from other layers, too](unknown.md#on-the-way-down),
with words of somebody else's.

One day they do know, and then [they answer it](unknown.md#what-everybody-says-then).
It says and does the same as ever.

## What it leaves alone

No rule, number, price or seed. The call from the loss, the loan,
DarkMegaMan and the walk after the rebuild come where they always came, and
missing him costs a run nothing.

| Profile | What it gets |
| --- | --- |
| Hasn't lost an endless run since the short net's end | Nothing of this yet |
| Has lost one since | Where he waits, Dad's call, and the way home in any later run |
| Was past the first Nest before this was there | The same, from its next loss on |
| The week's net, a typed seed, [Gentle](meta/decisions.md)'s rebuilt layers | The words they had. Someone may be racing the first two, and Gentle leaves the meeting out |

## Built and checked

`other_mega.c` says whether he's out there, at the gate or at the lab. Six
fields at the end of the profile keep it: how he came home, how often he
has rung and in which run last, whether MegaMan fell to him, and the HP
MegaMan had and sent. What he says is in `other_words.c` (the exit, the
gate, the phone) and `echo_words.c` (on a layer), where each line has a
twin for the voice. The two scenes at the lab are lists of beats in
`camp_endless.c`.

`--dev otherhome=1` or `2` puts him at the lab, by whether MegaMan had sent
him HP. `story=9` rehearses the night the lab sees him wait and `story=15`
the one he gets his body.

`tests/scenarios/both_of_them.py` plays the loss, Dad's call, both ways
home, a quit on his first evening, the calls, the fifth plate and the call
that isn't his. `tests/test_other.c` checks every line in every state he
can be met in, and that the voice is never heard while he's still out
there.

## What comes next

"...Nobody. I looked," he says on his first evening, and a long way down on
the wall there's a small light. The two signals above it have a name beside
them, so the wall gives this one the name it has for such cases: UNKNOWN.
His first call from the lab opens the next part, [three evenings, what calls
in between, and who stands at the lab's door in the end](unknown.md). [The whole story](unknown-caller.md) has who
that is, what it wants, and what the two of them have to do with it.

Lan sees the lab only in scenes. Walking about in it was left out for now
([the owner's answer](unknown-caller.md) of 23 December 2026).
