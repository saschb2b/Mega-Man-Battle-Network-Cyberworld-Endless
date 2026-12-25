---
type: Design
title: "Base camp"
description: "Dr. Hikari's night crew at SciLab, seen between Lan's dives: the night the Net was copied, why he calls his two boys, what he watches while they're down there, and a short net whose end opens the endless one."
tags: [game, design, story, friends, home]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T22:45:00Z }
sources:
  - resource: "Owner's request of 22 December 2026 for Dr. Hikari at work before the first dive, his call to Lan, his calls to Lan's friends as the dives go on, and a short net that ends on a cliffhanger"
    author: human:saschb2b
  - resource: "Owner's calls of 22 and 23 December 2026 on what was shown: a lab of its own in place of the Cyber Academy's staff room, Lan half asleep in bed in the dark, the result card told as part of the ending, and the ending seen again by whoever wins another short net"
    author: human:saschb2b
  - resource: "Owner's calls of 23 December 2026 on the opening: the sealed area and the count to two confused, it was too staged and not dynamic, real or dangerous enough, Dr. Hikari should rush between his computer and his team with more camera and walking, what story-driven games do should be looked up first, a grade is no name, and his desk was cut off"
    author: human:saschb2b
  - resource: "docs/research/sources.md, Danger without explaining it"
    title: "The games, films and people the opening's method comes from"
  - resource: "bn6f CompText87B0A9C and CompText87A41C8, https://github.com/dism-exe/bn6f"
    title: "BN6 calls for a base camp of its own, and calls Dr. Hikari a Net specialist"
  - resource: "BN5 Double Team DS's maps 0x01:00, 0x01:03 and 0x01:04, BN4 Red Sun's 0x05:00, read by src/map/area_src.c"
    title: "His lab, the mainframe's room and the lobby at SciLab, and NAXA's control room"
  - resource: "BN5 Double Team DS's data/rom/a/man05.bin, face05, face34 and face43 to face45, read by src/layer/xpeople.c"
    title: "Dr. Hikari's poses and what his face can say"
  - resource: "src/director/camp.c, camp_story.c, camp_scenes.c, camp_words.c, src/map/sci_lab.c and tests/scenarios/base_camp.py"
    title: "The scenes, when they play, the lab and what is checked"
---

# Base camp

A run used to begin with two sentences from Dad and a map. They said
where to go. They gave nobody a reason to mind.

Now it begins at 4:12 in the morning at SciLab. A woman tells Dr. Hikari
to go home, because he has promised his boys breakfast. Five more
minutes, he says.

This page is what's built of it. What those five minutes come to is in
[the whole story](unknown-caller.md), and every scene is checked against
that.

## One question

A second Central Area grows on the wall beside the first. It has the same
name, the same Mr. Progs and the same warps, but its paths won't hold
still. The man at the console sends his Navi in to look, against Dr.
Hikari's shout. The Navi comes out again. Then he comes out again.

> **Man in the white coat** · ...Which one's mine?
>
> **Both of them** · I am,sir!

It takes the two of them back, and the light in the lab and the city
with them. In the dark Dr. Hikari opens the closed files. WWW, Gospel,
Alpha, Asteroid, Nebula: five times somebody ended it, and the same name
is signed under each. His son's. But it'll copy his Navi too, the woman
says.

> **Dr. Hikari** · ...Lan won't have to ask which one's his.

Every scene after that leans on this line. The short net's end puts it to
the test, and the crew asks it again on the evening MegaMan first falls in
the endless net. Somebody with his name stands where he fell, and calls.

> **Man in the white coat** · ...Which one's Lan's?
>
> **Dr. Hikari** · ...Both. They're both coming home.

What comes of that promise is [the next part](both-of-them.md).

Nobody at the camp ever says what's going on. They say what they see on
the wall. The player, who has just been down there, can put it together
before they do.

## How it gets dangerous

The first opening had the crew talk about a sealed area that had been
copied. The owner was confused by the seal, and by the two, and found it
staged. What [story-driven games and films do](../research/sources.md#danger-without-explaining-it-23-december-2026)
came to eight habits:

| Habit | In the opening |
| --- | --- |
| Start with an ordinary night | Breakfast, and five more minutes. Lan asks for the same five at six |
| Show it before anyone names it | The second area grows on the display for nearly five seconds before a word is said |
| One new fact at a time | Two areas, then two Navis. The comparison comes up a row at a time while he mumbles over it |
| Let somebody we've met pay for it | The man's own Navi, and the man goes on typing on the dead console |
| Bring it closer | A rumble far off, a quake, the display torn, the lab's light gone, him on the floor, then the city |
| Don't say what it is | Nobody knows, and nobody guesses |
| Move the people, and the camera for them | It follows whoever runs: the woman to his desk, him to the display, back to his own screen to make sure, and to the display again. The clerk goes to the window, so we see the city |
| Give every sound a cause | Keys, steps, the alarm, a machine running down and the same machine starting up |

The scenes at home keep the seventh habit. He runs in from his desk when
he's called, and it's his running that says how bad it is. In the evening
she puts the light out behind her, his keys stop, and he crosses the dark
lab to stand in front of the number. The night before the Nest he walks
up and down behind them until somebody asks what happens at a hundred,
and then he stands still.

No music plays until the second area is there and none from the moment
the man's Navi goes in. Then it's keys, steps and voices for well over a
minute, until the power comes back and with it
[BN5's Hope](../multirom/music.md), which BN5 plays where MegaMan's voice
is heard again. It goes on over the cut to Lan asleep and has faded by
the first ring.

## The count

Once an act is won the Net lets go of the second area. The wall shows a
number then, with seven blank letters over it. It's how much of MegaMan
the Net has: [its picture of him](unknown-caller.md#what-really-happened),
and how far that is. He takes it down there himself, a dive at a time.

| Seen | On the wall |
| --- | --- |
| The first way home | 12% |
| The evening | 58%, and 61% while Dad stands there |
| The night before the Nest | 97%. Each time the backup has been tried it's 98 for half a second. Only Dad is looking |
| A deletion | It jumps: past the last number seen, short of the next. The Net keeps what he had on him |
| The Nest fallen | 99%, and it stops |
| Everybody gone home | 100%. **MEGAMAN** |

## What is told, and when

A scene stands where a run already stops: before the first dive, at home
after an act, after its end. Nothing of a dive waits for one.

| Scene | When | What is seen |
| --- | --- | --- |
| **The opening** | Before a profile's first dive | The second area, the second Navi, the blackout, the files. Then six in the morning in Lan's room: dark, him in bed, MegaMan shouting from the PET. He's up with "I'M UP!!" and nods off sitting. The sun comes in as Dad says he needs the two of them |
| **One again** | The first act won | The second area goes out, and the man's Navi is home. Just one of him? Just one! "That's my boys." He says nobody was in there. "...Which one says that?" Then the count, and a call to Chaud that Lan isn't to hear about |
| **The evening** | Home after act 2 | Dad alone in his corner, sent home twice. He calls home. He'll be late again, and they're both fine. Then he looks at the wall, and calls Mayl. The scene ends at home, where Lan stands [at his window](#at-the-window) |
| **At the window** | Another evening, for whoever had the last one before it ended there | The window alone |
| **The night before the Nest** | Home after act 3 | The backup checked for the third time, and the number that stirs. "What happens at a hundred?" "...Lan'll be there first." Then he [goes home](#what-is-heard-at-home) for dinner |
| **The signal** | MegaMan's first deletion, before the run's summary | The other end of Game Over: NO SIGNAL, and a backup nobody has ever used. Lan with a dark PET in both hands. "...MegaMan?" It lights up. Then the lab again, and the count that moved when he fell |
| **The short net's end** | Every short net won | [Below](#the-short-nets-end) |
| **Two signals** | The endless net, an act won | Two of one name on the wall. "Shouldn't you tell them?" |
| **The second one moves** | The endless net from layer 10 | It isn't running away. "He's looking for someone." There's a small yellow light a layer above it, and it goes where he goes. "...Then what's looking for HIM?" |
| **Something on the glass** | The short net won, the first way home with nothing else to tell | [Below](#what-nobody-mentions) |
| **Where he waits** | MegaMan's first deletion in the endless net, before the run's summary | The backup, as on any night, and nobody has touched a key. "...Who started it?" Then the second signal, which stands on the layer he fell on. He's calling. "Get the backup ready." "...Which one's Lan's?" |
| **He's home** | The first time home with [the other MegaMan](both-of-them.md) | Both signals at Lan's. A body for him, a name he has already, what he remembers, and Dad's question who's in there. "...Nobody. I looked." And on the wall, a long way down, UNKNOWN |
| **Three more evenings** | Home, one a dive, once the other MegaMan has rung | [Unknown](unknown.md#a-step-a-dive) |
| **Five in the morning** | The dive after them begins | Lan asleep, two of one name on the line, and Dad who says so at once. [What stands there](unknown.md#it-stands-there) |
| **The door** | Home from [the last fight](unknown.md#the-last-fight) | The first night once more, and this time nobody cuts the line. [How he ends his sentence](unknown.md#the-door) |
| **What it drew** | The end of the run it got its name on, lost or won | Lan has come up to the lab. [The first night once more](unknown.md#what-it-drew), in crooked lines, and a corner nobody drew in |
| **Is it breakfast?** | The run after they know [what the hand was](unknown.md#what-the-hand-was) begins | The game's first picture once more, and this time he goes. [Lan's kitchen](unknown.md#is-it-breakfast) with all three of them in it |
| **Which one?** | The end of the run after the next | A night at the lab, and [the story's last question](unknown.md#which-one) |
| **Before a friend's job** | Home, once a friend is trusted with it | [Below](#the-friends) |

The hours are the [town's own](../world/home/time-of-day.md). The bay
window of the lab shows the same sky as Lan's.

After the opening Lan is out of bed and free to walk, with the first
light still in his room and the town until he first comes home. Dad's
old call isn't said on top of it.

Outside they talk about the night. The plaza's Mr.Prog was switched off
and wants to know what he missed, and there's a plate of pancakes left
for Dad. He'll be home for dinner, MegaMan says at the front door. An old
lady has never seen so many stars. She goes on about them all through the
first run.

[SciLab's mail](keynote.md), with Dad in a good mood on a stage, waits
until the first run is over, and for a start that tells no scene. It's
from last week, MegaMan says then, so the show was before all this. It
came minutes after the blackout until the owner let it wait on 24
December 2026.

## At the window

Lan makes a joke of it every time his father doesn't come home. This is
the one time we see him wait.

> **Lan** · ...Is Dad home yet?
>
> **MegaMan** · Not yet. Go to bed,Lan.
>
> **Lan** · I'm not waiting for him!
>
> **Lan** · ...I'm just not tired.
>
> **MegaMan** · ...Good night,Lan.

It's his own room, dark but for the city in the panes, and he has his back
to us. He asks it into the dark, and the PET on the headboard lights up:
MegaMan is awake, too. Between his last line and MegaMan's he falls asleep on
his feet, and the light goes out over him. It says nothing about the Net.
Two of the people in this story have told a small lie that day, and both
of them out of love.

Until 25 December 2026 it was "Bed,Lan. Dad's going to be late." "I'm not
waiting for him!" "...You're at the window." "...It's a nice window." The
owner heard two of those lines in a trailer: "doesn't feel human. nor
something lan would say. not even sure what that line even means." Now he
first says what he wants, so the lie after it can be heard as one.

## The Mr.Prog on layer 1

"DR.HIKARI SENT ME!" says the one with [the gift](meta/design.md), on
every dive now, word for word. A page before, Dad was told that the Net
copies whoever they send. So Lan thanks him for it, once, on his way from
his HP into the next act.

> **Lan** · Thanks for the Mr.Prog,Dad!
>
> **Dr. Hikari** · The Archiver? Sure!
>
> **Lan** · No,the one with the GIFT! On layer 1!
>
> **Dr. Hikari** · ......
>
> **Dr. Hikari** · ...You're welcome.

Whoever took no gift down there thanks him for the one who patched them
up. Asked after that, [the Archiver](meta/archive.md) says something of
his own before he opens his file: nobody has ever come for one of his
chips, and not one is missing.

## What nobody mentions

Two things are only ever seen.

- **The light on the pad.** MegaMan steps on an exit and is gone. As the
  picture goes dark a small yellow light comes in from the side and stops
  on the empty pad. It waits there a moment, then drops after him. It's
  drawn over the dark the next layer is made in, so it costs the dive no
  time (`src/director/leave_light.c`). After [the door](unknown.md#the-door)
  it's there first, and waits beside him.
- **The spot on the wall.** It's grey, and it stands where the second
  area went out. It's there in every scene at the lab after that, a
  little bigger each time. One scene has the man in the white coat at it
  with his sleeve. He has put in new glass already. "Dust that grows when
  nobody's looking?" They all look at it for a while, one after the other
  turns back to their work, and he's the last who looks away. For one
  scene [it's gone](glitch-layer.md#what-is-said-of-it), and he's very
  proud of his other sleeve. The empty Nest has one as well, on its floor,
  and the other MegaMan looks at it before anything growls. Once, much
  later, Lan asks [what it is](unknown.md#what-it-drew).

[The whole story](unknown-caller.md) has what the first one is. Nobody
knows what the second one is, that page says as much, and no code or
document says more.

## What is heard at home

[Lan's mother](../world/home/mom.md) isn't told anything. She asks what
he left out, for whoever comes downstairs and talks to her. The one thing
he does tell her is how many of them are [coming for dinner](both-of-them.md#a-fifth-plate).

| After | What she says |
| --- | --- |
| The opening | "I heard you're up,Lan." "...You heard that?" "The whole street heard that." |
| The evening, once he has rung her | "Your father called. He says you're fine." "We ARE fine,Mom!" "Then why did he call?" |
| The short net's end | "Your father's dinner is still on the table." "He said to start without him." "It's breakfast time,Lan." |
| Any day | "Another letter went to our old house." "Who still writes there?" "Your father." |
| Any other day | "Lan? Did you water my plant?" "Yeah! Every hour!" "...Every hour." "You never said when to stop!" |

He's told to go home at four that first morning and again in the evening,
and says five more minutes each time. The night before the Nest nobody
tells him. He looks at the number and goes.

> **Man in the white coat** · He never goes home.
>
> **Woman** · ...I know.

Then it's dinner time in Lan's house, and [he's there](../world/home/mom.md#the-night-he-is-home).
He's there on the night before the endless net's Nest, too. Nothing else is
told on those two nights, but for the evening the other MegaMan gets to the
lab. A friend's scene waits for the next visit.

MegaMan has a question of his own. On the endless net's layer 22 Lan
[gives the other MegaMan his word](progression/structure.md#the-last-command)
that he'll come and get him. The first time home after that it's the last
thing MegaMan says as he comes in, once.

> **MegaMan** · ...Where's he going to sleep?
>
> **Lan** · Who?
>
> **MegaMan** · ...Me.

## The short net's end

The result card used to come up after the last battle and list ENDLESS
NET among what's new. The owner called that a letdown after a cinematic,
so the card is a part of the scene now and the net isn't on it.

1. Dad walks up and down behind them while the count climbs. At 99 it
   halts, and so does he, and so do their keys. He goes up to the display
   to see for himself. Then they cheer. "Go home, everyone. Get some
   sleep." They walk out past him.
2. The run's card comes up on the dark lab as it does after any run,
   records and all, to BN6's credits.
3. The best layer on it doesn't stop. It runs on past 10, faster and
   faster, while the rest of the card goes out, and is cut off in the
   dark.
4. Dad has stayed. 100%. The letters turn over: MEGAMAN. The display
   looks down under the Nest, and there's more Net below it than above.
5. He rings home. Is MegaMan there with you? He's right here! Dinner's
   getting cold.

   > **Dr. Hikari** · ...Then who's that?

6. The Nest, empty. MegaMan forms on its floor a row at a time and turns
   to us. "...Lan? Can you hear me?" Nobody answers, and he looks at
   something beside him. Something else growls. The ground shakes.
   He takes aim at it, large as the screen, and fires.
7. The floor breaks. We go through the hole after him, past one area
   after another, with THE ENDLESS NET standing in the wind of it, and
   out into white.
8. The white is the title's. A line of light draws its mark, and the
   first key leads to the setup with the Endless Net chosen.

So a player who has won isn't told that a mode has been unlocked. They're
left with somebody who has MegaMan's voice, asking for Lan, on a floor
they were standing on a minute ago.

The run itself doesn't go on down after him. The owner left it that way
on 24 December 2026: the endless net starts afresh, from Lan's room, and
with Dad's own call about it in place of the opening.

## Who sees it, and who sees it again

| Profile | What it gets |
| --- | --- |
| New | All of it as it happens, each scene once |
| Has dived before the story was there | The opening once, as "The night it all began...". The rest as it comes |
| Has been past the endless net's first Nest | The same opening. The scenes at home only in a short net, until its end has been told: they've met the other MegaMan, so in the endless net it would be told backwards. Where he waits they see at their next deletion there. Once he lives at the lab, everything from before him is over |
| Wins another short net | The ending every time, as "The night it didn't end..." |
| Has been told any of it | All of that again, whenever Lan lies down for a nap: his bed has the scenes as [dreams](dream-land.md) |
| The week's net, a typed seed | Nothing. Someone may be racing it |

START ends a scene's part and never more than that. In the opening it
goes from the lab to Lan's room and from there to the dive, and so it does
where [he goes home](unknown.md#is-it-breakfast) after all. In the ending
it goes to the run's card, and the first time on to what comes after the
card. Looked back on, the card is followed by the title at once. A fifth
win costs a few presses.

The START that ends a scene is kept from BN6 until it's let go, and START
and R wait for the picture to come back. The black after a scene lifts on
the map alone, so a PET opened under it stayed black till somebody
pressed B.

Quit in the middle and it's told from its start next time. An ending cut
off that way opens the next run without the card, whose run is over.

## The friends

The owner asked for Dad to run out of hands as the dives go on and to
call up Lan's friends. Each has [a job](last-one-back.md#why-dad-calls-each-friend)
already. The scene before it shows why the camp can't do that one, so
the call that follows is a choice Dad made:

> **Man in the white coat** · HEY!! WE'RE HERE TO HELP!!
>
> **Woman** · ...They hid again.
>
> **Dr. Hikari** · ...I wonder why.

That's Mick's. For Mayl it's a man who has hung up nine times and needs
someone who'll wait, for Dex viruses on both sides of a stranger, for
Yai three rescuers walking in a circle by Dad's own map, for Tab a Navi
who can't take another step. They play one a visit home, once the friend
is trusted and the story has nothing of its own to tell there.

The first of these calls comes earlier, in the evening scene. He has just
told Lan's mother that the two of them are fine.

## Where he works

SciLab, since the first game. BN5 draws his own lab there, with the desk,
the chair, the coat over the screen and what he's pinned to the wall. BN6
shows none, so the first version of this used the Cyber Academy's staff
room, and the owner knew it at sight.

The room is now one of our own, made of the player's three games: BN5's
lobby wall with SciLab's sign, its mainframe's console and his whole
corner, BN4's great display and the bay window with the globe from NAXA,
whose stand is red out of Red Sun and blue out of Blue Moon. The city
outside is ours. It's small and it's lived in, with sofas nobody has sat
on for a while. In BN5 a machine stands before the short side of
his desk, so there was nothing under it. Here that side is finished: its
drawers go on to an end of their own, and his coffee stands on it. So does
a lamp of our own drawing. From the evening on it's the light he sits in,
and when the power goes it goes, too. A last sheet joins what he's pinned up
once [somebody has drawn it](unknown.md#what-it-drew). The city's windows are lit
one by one, so that they can go out a street at a time, and there's a star behind
many of them. It's
built in `src/map/sci_lab.c`, its format in [the real world's maps](../rom/world.md).

The crew are BN6's: a man in a white coat, a woman, and one of SciLab's
staff who never says a word. None of them has a name. By day the man
works at the display, the woman at the keys beside it and the clerk by
the globe, and nobody stands in a row. Dr. Hikari is BN5's,
whose same figure can also be thrown to the floor and get up, and whose
portraits are drawn troubled, shouting, hurt and smiling where BN6's only
smiles. BN5 draws three men with that figure and leaves two heads out of
it each time. Drawn whole he had a pale face that wasn't his, until the
owner saw it ([whose head it is](../rom/bn5-ds.md#people)).
Lan's startled face is from there, too (`src/layer/xpeople.c`,
[BN5 DS's people](../rom/bn5-ds.md#people)).

## How they talk

[The voice rules](../voice/rules.md) with one more: nobody explains. A box is a
breath, six words or so. A line that says what the scene means is cut,
and the picture has to do it. The jokes are the crew's and MegaMan's.
Dad's are the ones he doesn't notice.

A line can carry its speaker's mood, a mark after the speaker's letter:
`@D?` troubled, `@D!` shouting, `@D~` hurt or worn out, `@D+` smiling,
`@L!` Lan startled. Only faces the games have drawn are there to use.

## What it leaves alone

No price, reward, rule or seed knows about the story. The scenes ask
nothing of the player and give nothing but a reason. The
[core loop](core-loop.md) asks each run to end in wanting another, which
a card with a new row on it did by saying so.

Drawing reads what `camp_see()` copied from the game and changes nothing.
A scene that can't be set up (a ROM missing in a developer's build, a room
that won't fit) is skipped and the run goes on as it did before.

## Built and checked

`camp_scenes.c` holds each scene as a list of beats, one a line, those of
the endless net and the friends are in `camp_endless.c`, those [after the
other MegaMan's first call](unknown.md) in `camp_unknown.c`, [the nap's](dream-land.md)
in `dream_scenes.c`, and `camp_words.c` has every word. `--dev story=N` rehearses scene N as a run
begins and leaves the profile alone, `story=99` tells a headless run the
story as one of the title's gets it, `storytold=BITS` says what it has
been told and `storynoted=BITS` what else has been (both numbered in `src/core/story.h`). The [state's words](../devtools/scenarios.md#the-screens-lines)
name the scene, its beat, its place and the line in the box.

`tests/scenarios/base_camp.py` plays the opening told, skipped, quit and
looked back on, the homecomings, the window alone, the call about the
gift, the dinner, a friend's scene that waits for the next visit, the
promise, the deletion, and the ending won once, twice, by a veteran,
skipped and quit. `tests/test_core.c` checks that every line fits its
box.

Measured on 23 December 2026 on the development laptop, each scene filmed
from its first frame to its last:

- **Length:** the opening lasts 3:18 at a reader's pace. Fast forward
  works in it as on a layer, and its mark stands under START's hint.
- **The ending's own pictures** take 0.41 ms a frame while he aims and
  0.71 ms in the fall. They're made beforehand, in 122 steps of at most
  1.31 ms.
- **Flashing:** no part of the picture flashes more than three times a
  second in any scene.
- **Sound:** the loudest sample is 27,701 of 32,767 in the opening and
  24,868 in the ending. Nothing clips.

## Open

- **The other MegaMan is seen early.** The short net's end shows him ten
  layers before anyone meets him. Told to the owner with the storyboard
  on 22 December 2026, no objection so far.
