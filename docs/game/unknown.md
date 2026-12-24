---
type: Design
title: "Unknown"
description: "What's built of the caller nobody knows, once the other MegaMan is home: what Dad told a new helper the night it began, a wall of everywhere MegaMan has ever been, a light that climbs from layer 34 to 12 and stops, who waits at an act's end then, how Dad ends his sentence, what it draws, the breakfast he owed them, and the last question."
tags: [game, design, story]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T00:45:00Z }
sources:
  - resource: docs/game/unknown-caller.md
    title: "The whole story, which every scene here is checked against"
  - resource: "Owner's answers of 23 December 2026: its name comes from the world of coding and is Unknown, Lan is in the lab only in scenes for now, and the page that says what it is may be public"
    author: human:saschb2b
  - resource: "Owner's call of 23 December 2026 on a picture of what Dad typed: the text ran over the blue page's edge"
    author: human:saschb2b
  - resource: "Owner's call of 23 December 2026 on the same page: numbered lines and a .BAT name are only a script, and it has to read as somebody telling an AI what to do"
    author: human:saschb2b
  - resource: "src/director/camp_unknown.c, camp_album.c, camp_door.c, camp_drawing.c, camp_kitchen.c, boss_caller.c, layer_story.c, call_words.c, src/core/story.c, tests/scenarios/unknown_caller.py, at_the_door.py, what_it_drew.py and is_it_breakfast.py"
    title: "The scenes, the picture book, the last fight, the kitchen, the calls, how far a profile is and what is checked"
---

# Unknown

A PET says UNKNOWN when it can't tell who's calling. From the day
[the other MegaMan](both-of-them.md) lives at the lab it says so more often.

This page is what's built of that caller. Who it is and what becomes of it
is in [the whole story](unknown-caller.md), so read that one second if you
still want to be surprised.

## A step a dive

There are three evenings at the lab. A dive has one of them at most, on a way
home, or after the run for whoever is deleted before the first act is won.
They start once the other MegaMan has rung for the first time. What follows the
third is told [as the next dive begins](#it-stands-there).

| Evening | Waits for | What is seen | What they make of it |
| --- | --- | --- | --- |
| **[What he told it](#what-he-told-it)** | His first call | The game's first picture again, the minute before the ground shook, and this time we stand behind Dad. He tells a new helper what he wants, in plain words, and stops in the middle of a sentence. The small light on his page gets up and hops off it | Somebody took it. "It took yours,too!?" Then who keeps starting the backup? |
| **[Everywhere we've ever been](#the-picture-book)** | [Lan's thanks for the Mr.Prog](base-camp.md#the-mrprog-on-layer-1) | The wall is a picture book, an area a page and the sunny ones on top. One page is grey and shows no place at all. Lan thanks his dad for the gift, and Dad never sent it | It's bait. "...What kind of bait patches you up?" |
| **It comes up** | Lan's word with his dad, below | The light climbs and a number runs with it, from 34 to 12. The phone on the wall rings, and out of it comes what the man shouted after his Navi that first night | It wants the second MegaMan. "...I'll go back. It'll stop." |

They're wrong each time, and the picture is right each time. We see the light
hop off the page. Nobody at the lab did.

The first evening ends on the wall printing BACKUP STARTED BY, and then the
one word it has for such cases. That line has been open since the first
endless loss, when the backup was running before anybody had touched a key.

### What he told it

The page is a talk. A small yellow light sits in a frame, the field for
its name is empty, and a box asks to be told what to do. It says LISTENING.

> Please watch over MegaMan.\
> If he's lost,bring him home.\
> When he's home,

It nods after the first two, with one soft key, and it says THINKING... as
he starts on the third. There he turns to the woman: "...Five more
minutes." While he's talking the page says STARTED. The light jumps out of
its frame, comes down beside his last word, looks for more, and is gone. The
sentence stays open, the mark blinking behind the comma.

It was four numbered lines in capitals at first, with a file's name over
them. That's a script, and a script does what it says. This one understands
you, so what goes wrong is what goes wrong between people. He hadn't
finished, and it was too eager to wait.

### The picture book

The pages come out of the player's own three games: ACDC Area from BN5 and
the park from BN4 are on it because MegaMan has been there, and so are the
Undernet and Nebula, at the bottom. `camp_album.c` makes one after the other
while the scene runs, each at a quarter of its size and turned to the part
that shows most of its paths. A page is laid down as soon as it's done, so
the wall fills the way somebody would fill it.

The grey one is all the others on top of each other with the colour taken
out. It's laid last and without a sound, and it lies somewhere else each time
a box has closed. "...That's not from MY log," says MegaMan, and nobody
answers him. [Nobody will](unknown-caller.md#what-nobody-knows).

### No face

On a layer it fools them with MegaMan's voice, so the box has [his face on
violet](both-of-them.md#the-voice). On the lab's phone it has none. The frame
stays dark, and a small yellow light moves about in it
(`echo_face_light` in `echo_face.c`).

## On the way down

It calls as MegaMan lands on an act's last layer. That's the one with
nothing else to say: the act's card and what the older Net is belong to the
first layer, [Chaud's call](rival.md#the-duel) to the second. Each call comes
once a profile, and never where [the last run was
lost](both-of-them.md#the-voice), which has a call of its own.

The first one is what MegaMan shouted on the first morning, word for word.

> **The voice** · Lan! Wake up! It's your dad!
>
> **Lan** · I'M UP!! ...Huh?
>
> **MegaMan** · ...I didn't say that.
>
> **MegaMan, the other** · Me neither. I'm at the lab.
>
> **Lan** · Then who's calling!?
>
> **MegaMan** · ...It just says UNKNOWN.

Whoever has already had it call from the layer of their loss knows the last
two boxes, so they get "It says UNKNOWN again..." and "...Still not me."
Whoever has met [Bass](bosses/super-bosses.md) hears that he never sounds
that happy.

The second comes a dive or more later. It's what MegaMan told his dad on the
phone the night the short net was won.

> **The voice** · Hi,Dad! Your dinner's getting cold!
>
> **MegaMan** · That's what I said on the phone!
>
> **Lan** · Why's it telling US that?
>
> **MegaMan, the other** · ...It's not talking to us.

It only ever says what somebody has said before. A test holds it to that.

## It stands there

The dive after the third evening begins in the dark. It's five in the morning,
an hour before Dad's very first call, and Lan is asleep. The PET lights up
without a sound, because this one isn't for him.

> **MegaMan, the other** · MegaMan? Is Lan up yet?
>
> **MegaMan** · Lan? Never. ...What's wrong?
>
> **MegaMan, the other** · If it wants me... let it.
>
> **MegaMan** · No way. Who'd I share him with?

Then it rings. Something came up in the night, Dad says, and says so at once
this time. It's on layer 9, in the short net on 6, and it stands there as if it
were waiting. Chaud needs one word from him to cut the line. Lan would rather
go and ask it. "At FIVE in the morning!?" "It's up,too!"

Whoever doesn't get that far, or not past it, hears about it as the next dive
begins: "It's come up to layer 6. It's waiting again." It comes an act higher
every dive and stays on 3. The guardian there is a run's first one, so nobody
misses the rest of the story over a battle that's too hard for them
(`story_stands_on`, `src/core/story.c`).

## The last fight

Nobody stands in that act's arena. A small yellow light hangs over the floor,
and as MegaMan walks up the guardian's body comes down around it.

> **MegaMan** · HeatMan!? ...No. That's somebody else.
>
> **The voice** · ...Lan? Can you hear me?
>
> **Lan** · ...Yeah. We hear you.
>
> **MegaMan** · It's raising its hand! Look out!!

The card says UNKNOWN where the name goes, and under it "Who's in there?" The
battle is the one the dive had for this place anyway: that guardian, with his
HP, his chips and his prize.

After the last hit the body logs out and the light is left. The layer's day goes
down until it's the only lamp there. There's one soft key and no music. It goes
round MegaMan once, behind his back first, and he turns with it.

> **The voice** · Go home,Doctor! You promised your boys breakfast.
>
> **The voice** · ...Five more minutes.
>
> **Woman** · ...That's US,Doctor. BEFORE it came.
>
> **Lan** · It TOLD us,Dad! On layer ONE! "DR.HIKARI SENT ME!"
>
> **Dr. Hikari** · ...I did.

It goes up a little and hangs still.

> **Lan** · ...It's waiting for you,Dad.
>
> **Dr. Hikari** · ...How do you know?
>
> **Lan** · ...I do that,too.

The day comes back, and it goes ahead to the exit pad. The Guardian Data lies
where it always does. When the way opens it drops in before MegaMan does.

### What it keeps to

- **Whoever is bigger comes first.** A [legend](bosses/legends.md), a
  [super boss](bosses/super-bosses.md), a dark layer or the Nest at that act's
  end, and it waits for the next dive.
- **Nobody else speaks on its layer,** neither the voice from the last loss nor
  DarkMegaMan nor a call. MegaMan looks around as they arrive: "...Is it there?"
  "...I can't see anyone." On L he says that somebody's at the end, and it's
  nobody he knows.
- **It counts once its words are read.** A quit before that goes on at the
  arena's door, and it stands there again.
- **Whoever it deletes** is met with "Don't scare me like that!" next time.
  "...It sounds glad,Lan."
- **Nobody is deleted there,** and that's what the run's card says.

`boss_caller.c` draws it into BN6's own picture, before the screen's filter. It
knows MegaMan by the colours of the look he wears, so it goes behind him where
its way does.

## The door

It isn't at Lan's HP. "...It's not here,Lan." "Then where'd it go?"

The lab's evening comes next, and it begins as the first night did. The ground
shakes, the room goes red, the lights go down. At the top edge of the wall
stands the light, and under it on threads hangs every page of the picture book.

> **Man in the white coat** · It's at the door!! With ALL of it!
>
> **Woman** · The lights,Doctor! Just like that night!
>
> **Man in the white coat** · I'm cutting the line!!
>
> **Dr. Hikari** · NO!! ...Leave it open.

That night it was Dad who shouted to cut the line. Now nobody touches a key. He
goes up to the wall alone.

> **Dr. Hikari** · ...Sorry I'm late.
>
> **The voice** · ...Can you hear me?
>
> **Dr. Hikari** · I hear you. ...He's home. He's safe.

[His page](#what-he-told-it) is as he left it, the mark still blinking behind the
comma. He writes the rest.

> Please watch over MegaMan.\
> If he's lost,bring him home.\
> When he's home,come home.

"......Good." It lets the pages go, the lowest first, and carries the last one
down itself: Central Area, which it had taken first. The lights flicker twice and
stay on. Then it comes back up with nothing to carry, the long way round the grey
spot, and gets into its frame. On his desk the lamp goes on.

> **Woman** · Doctor... Who left your lamp on?
>
> **MegaMan, the other** · ...Nobody. I looked.

That's word for word what he said on [his first evening](both-of-them.md#a-body),
when he had looked and found nobody down there.

Whoever is deleted on the way home sees the evening after that run.

### A babysitter

Back at Lan's the word is said, once.

> **MegaMan** · Dad got me a BABYSITTER!?
>
> **Lan** · We're in SIXTH GRADE!!
>
> **Dr. Hikari** · ...It was just for one night.
>
> **MegaMan, the other** · It's leaving the Net up. For you.

The last box is why the dives go on.

### Its name

On a later act's last layer Lan asks what to call it. Dad never got that far, and
the screen says what it always says. "Then that's it! Hi,Unknown!" "Lan,that's
not a NAME!" "It is now!" The word was the worst one to see on a PET at night.
From here on MegaMan shouts it. "Lan! It says UNKNOWN!" "Pick up,pick up!"

## What it drew

The run it got its name on ends at the lab, lost or won. A won short net has
this in the place of the look back. Lan has come up himself for the first
time. There are three names on the wall now: MEGAMAN.EXE twice, a heartbeat
to each, and under them UNKNOWN.EXE. It has no heartbeat, but the light sits
beside it. Then it gets up and draws.

It has copied all its life and never drawn. No line is quite straight, a
circle goes on a bit past where it began, and each stroke has one soft key.
It's the first night for the third time, now as it was there for it.

| It draws | What's on it | What they make of it |
| --- | --- | --- |
| **The crew** | The man with both arms up, the woman at her keys, Dad, who's the largest of them, the clerk and his globe. Between them stands somebody in dots, with a helmet | "It's drawing! That's us!" "...Who's missing?" "...Me. I was asleep at Lan's." |
| **A house** | Lan snores in one bed, and in the other one are the dots again. There's a letterbox nobody empties | "That's our OLD house! We MOVED,Dad!" "...I never changed the address." |
| **A door** | Itself with one hand up, all it has brought home tied up in a sheet behind it, and the door is open | Nobody says a word |
| **The same door, shut** | It's there all at once, with the thud of that night: a hand as large as the door. After a while the light goes back and puts in the one line that's still missing, its mouth. It's straight | "The second one... That was YOU!?" "I am,sir!" "...Then mine's MINE!!" |

> **Dr. Hikari** · ...It was at the door. And I shut it.

The wall has room for four of them. The light goes up to the last corner,
leans in twice, and draws nothing. The grey spot is there. We see it from near
by for the first time, and it's a lot larger than that small light.

> **Lan** · What's that? Is that Unknown,too?

The light is off to the far end of the wall and stays there.

> **MegaMan, the other** · ...That's not Unknown.

Nobody says any more about it, and [neither does this
page](unknown-caller.md#what-nobody-knows). A sheet with the crew on it hangs in
the lab from then on, in crayon, beside the chart over Dad's desk.

### What the hand was

They had fought it because it raised a hand. As the next run begins MegaMan has
thought about that.

> **MegaMan** · Lan... Before that fight,it raised its hand.
>
> **MegaMan** · ...I think it was WAVING.
>
> **Lan** · ...And we HIT it.
>
> **MegaMan, the other** · It liked that. That's how you two say hello.
>
> **Lan** · ...Then let's go say HELLO!!

On an act's last layer after that the other one has seen himself on a new
picture. "I was falling. For a long time," he had told Dad on [his first
evening](both-of-them.md#a-body), and something had been after him.

> **MegaMan, the other** · It drew another one. Me,falling.
>
> **MegaMan** · From that night?
>
> **MegaMan, the other** · There's a floor under me. And one under that.
>
> **MegaMan, the other** · ...It wasn't after me. It was CATCHING me.

## Is it breakfast?

The run after they know what the hand was begins where the game began: at 4:12 in
the morning, on the city in the window, Dad's back and his keys. The woman walks
over to him.

> **Woman** · What did the town say,Doctor?
>
> **Dr. Hikari** · I told them I'm sorry.
>
> **Dr. Hikari** · ...One lady asked if it could do it again.

Then comes the first line of the game, and it isn't hers this time.

> **The small light** · Go home,Doctor! You promised your boys breakfast.
>
> **Woman** · ...That's MY line.
>
> **Dr. Hikari** · ...Five more minutes.

So it turns his lamp off, and the room, and the wall. "DOCTOR!!!" shouts the man,
as he did that night, but nothing shakes. "...Look," says the woman. In the window
the city goes dark street by street, and with every street more stars come out.
Two lights stay on, on the dark glass, far apart and in the same slow beat: one
yellow, one grey.

> **Woman** · UNKNOWN!! Lights ON!

Not one of them. "...I'm going. I'm going."

At 6:00 there's light on the stairs. "Lan! Wake up! It's your dad!" "...Five more
minutes..." "LAN!!! He's in the KITCHEN!" Downstairs the lamp is on, the pan smokes,
and for the first time all three of them are in that room in the morning. "It's
smoking,honey." "...Is it supposed to?"

> **Lan** · ...Is it breakfast?
>
> **Dr. Hikari** · ...It is,Lan. Sorry I'm late.
>
> **Lan** · ...You're not. I overslept!

Lan had asked that on the first morning, too. The answer was "...Not today,Lan."
The last picture is the lab with nobody in it. His lamp goes on by itself and stays
on, and on the dark glass there's the spot.

Then it's day, and nobody rings. "You had FIVE eggs,Lan!" Dad is still by the stove
for whoever goes down, and the seven people in town who had something to say of the
first blackout know whose doing the second was. The old lady had her chair out already.

### Tomorrow's Net

The next run begins with the other MegaMan. He says what goes on down there, and
it's why there's a next run at all, and why no two Nets are the same.

> **MegaMan, the other** · Unknown's way down there,Lan.
>
> **MegaMan, the other** · It's building tomorrow's Net.
>
> **MegaMan** · All by itself?
>
> **MegaMan, the other** · ...Dad says nobody goes down alone.
>
> **Lan** · Then we're going,too!

From then on MegaMan says goodbye at an act's last pad, so that it doesn't think he's
gone. "See you tomorrow,Unknown!" It says so back. On later runs it's the one who
says so first, at the end of one act in every other run (`layer_story_parts`).

The run after that begins with his last call. "Unknown won't go to sleep." "Why not?"
"There's something under the bed." "...It hasn't GOT a bed." "That's what I said."

## Which one?

That run ends with the last evening, before its card. Dad's page is open once more,
and there are four lines on it now.

> Please watch over MegaMan.\
> If he's lost,bring him home.\
> When he's home,come home.\
> Good night.

There's a name in the field, UNKNOWN. The light in the frame gets slower, and the
page says ASLEEP. He turns his lamp off and goes home. The other MegaMan sits on
the floor in front of the wall, and the man comes by.

> **Man in the white coat** · ...Is it asleep?
>
> **MegaMan, the other** · Shh. ...Yeah.

They look up. On the dark glass are the two lights, the yellow one and the grey
one.

> **Man in the white coat** · ...Which one?

The story ends on that, and [nobody answers it](unknown-caller.md#what-nobody-knows).
It goes dark there for longer than anywhere else, and in the dark
[a low note](glitch-layer.md#its-note) sounds twice.

## What everybody says then

Nothing on a layer has changed but how they take it. The same calls come where
they came before, in MegaMan's own words.

| Who | Before | Once it has been at the door |
| --- | --- | --- |
| A Navi on the first layers | "Nobody's found a way back up yet!" | "SOMEBODY found a way up!" "My PET says UNKNOWN!" |
| The Mr.Prog who patches MegaMan up | "DR.HIKARI SENT ME!" | "UNKNOWN SENT ME!", once it has its name |
| Dad, on some days after a won Nest | "But something below it is still awake..." | "It's made you a new one!" |
| The other MegaMan, as it answers out of the Nest's core | "...That wasn't me,Lan." | "It wants to come,too." |
| ... as it asks on 22 whether it can go home, too | "...Don't answer it,Lan." | Lan answers. "Any time!" |
| MegaMan, as it calls from where he fell | "...It just says UNKNOWN." | "I'm not THAT dramatic!" |
| DarkMegaMan's card | "But he's home..." | "Just saying hello" |
| A Navi that [GutsMan](last-one-back.md) went looking for | nothing | "Some little light showed him the way!" |

[The light on the pad](base-camp.md#what-nobody-mentions) used to come a moment
after MegaMan had gone. Now it's there before he goes, and waits beside him. Its
face on the PET is the small light, on the layers as in the lab.

## What's said in between

| Who | When | What |
| --- | --- | --- |
| Dad, as a run begins | It has called, and the picture book has been seen | He'd promised to say so next time. "You said you'd SAY so!" "I didn't want to scare you." "...That's what scares me." |
| Lan's mother | After the picture book | "Mom? What copies everything it sees?" "You did. When you were two." |
| ... | After it has come up | Lan rang her and asked when she'd be home. He didn't. "I asked if you'd washed your hands. You said yes right away." |
| AsterLand's SubChip seller | Between the first evening and the second | "There's a copy of my shop down there!?" "With ME in it!?" "...Is it busy?" |
| ... | After it has drawn | "A letter came. To the RIGHT house." It's a drawing. "Nice duck!" "That's your father,Lan." No letter goes to the old house any more |
| The Archiver | After it has drawn, to whoever knows that nobody ever comes for his chips | "SOMEBODY CAME FOR THEM!" "MY LIST SAYS UNKNOWN!" "HE SAID THANKS!" |
| Yai, in AsterLand | After it has drawn, to whoever has met her there | "An ADDRESS!? That's THREE!" She has caught Dad at two before. "You're COUNTING them!?" "Somebody has to!" |
| Dad, by the stove | The morning he has made breakfast | "How were they,Lan?" "...Black." "The next ones will be better!" And it has rung to ask whether it was breakfast |
| Lan's mother | That morning | "I know. I had two." |
| ... at dinner | The first time he's home for it after that, and the [fifth plate](both-of-them.md#a-fifth-plate) is laid | "...SIX plates!?" "For Unknown,of course." "Your father got you a sitter. To the wrong house." |
| Chaud | At the end of his next call | "...He came home for breakfast?" "Yeah! He burned the eggs!" "...Lucky you." |
| Mayl, at the bus stop | After the breakfast | "It said UNKNOWN,so I picked up!" "It asked if I had a minute!" "I said sure!" "...It was so happy it hung up." |
| MegaMan, at the Nest | After the picture book, once | "What growls down there?" "...The page I keep at the bottom." Whoever has fought the beast asks why it's always at the bottom |
| Dad, as the Cybeast stirs | From the first evening on | "It's awake! Put it back to sleep!" Until then he thought the beast copied everything |

## What it leaves alone

No price, reward, rule or seed. The last fight is the battle its act had anyway,
and losing it costs what a loss costs. The week's net and a typed seed have none of
it, as they have none of the [other scenes](base-camp.md#who-sees-it-and-who-sees-it-again).
The night before a Nest belongs to dinner, so no evening falls on it. Where a
dive has one of these evenings and one of [his calls](both-of-them.md#he-rings)
to tell, the call waits for the next way home.

START ends each of the scenes, but for the breakfast's, where it leads from the lab
to Lan's room first. A quit halfway starts a scene over. The battle and
its words can't be skipped as one, but A and B page them as they do any
guardian's.

## Built and checked

`camp_unknown.c` holds the evenings, the morning and the door as lists of beats,
as [the other scenes](base-camp.md#built-and-checked) are, and `camp_words.c` has
their words. `camp_door.c` hangs the pages on their threads and lets them go.
`camp_drawing.c` has each drawing as a list of strokes. Its pen's way is worked out
a picture a frame before any of it shows, and it's the same each time.
`camp_kitchen.c` is the lamp over the stove and what comes out of the pan. The stars
come out in `camp_wall.c`, a share of the city's windows at a time.
`boss_caller.c` is the last fight on top of [the guardian's own
staging](bosses/sequence.md). `layer_story.c` says which call a layer has,
`call_words.c` what it is. How far a profile is told is asked in `src/core/story.h`, so that the
people in town and the Net's own lines can go by it.

`--dev story=18`, `19` and `20` rehearse the evenings from `--scene town`, `21`
the morning, `22` the door, `23` the drawing, `24` the breakfast and `25` the last
evening.
`storytold=` and `storynoted=` put a run wherever a call needs it
([the switches](../devtools/dev-menu.md#the-storys-scenes)).

`tests/scenarios/unknown_caller.py` plays the three evenings over three
dives with his calls between them, the one after an early deletion, both
calls on the way with a run after each that has none, the Nest's words and
Lan's mother. `tests/scenarios/at_the_door.py` plays the morning and the calls
after it, the last fight with a quit in the middle of its words and one before
its prize, a loss to it and the act it has come up by then, a legend in its
place, the door, and its name. `tests/scenarios/what_it_drew.py` ends runs with the
drawing, a lost one and a won one, with START through it, and plays what's said of
it later. `tests/scenarios/is_it_breakfast.py` plays the breakfast from the lab to
Dad by the stove, with START through it as well, the two calls after it, the last
evening, and what the others have to say. `tests/test_core.c` checks that what Dad writes
fits its page, that his last sentence has no end until he writes it, and that
the voice has said nothing new.

## What comes next

Whoever stops playing here has an ending. It's home, it has a name, and he was home
for breakfast. What's in that corner has [a part of its own](glitch-layer.md#what-is-said-of-it)
for whoever goes and looks, and nobody will explain it.
