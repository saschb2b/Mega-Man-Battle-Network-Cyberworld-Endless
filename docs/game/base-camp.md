---
type: Design
title: "Base camp"
description: "Dr. Hikari's night crew at SciLab, seen between Lan's dives: the night the Net was copied, why he calls his two boys, what he watches while they're down there, and a short net whose end opens the endless one."
tags: [game, design, story, friends, home]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T02:30:00Z }
sources:
  - resource: "Owner's request of 22 December 2026 for Dr. Hikari at work before the first dive, his call to Lan, his calls to Lan's friends as the dives go on, and a short net that ends on a cliffhanger"
    author: human:saschb2b
  - resource: "Owner's calls of 22 and 23 December 2026 on what was shown: a lab of its own in place of the Cyber Academy's staff room, Lan half asleep in bed in the dark, the result card told as part of the ending, and the ending seen again by whoever wins another short net"
    author: human:saschb2b
  - resource: "bn6f CompText87B0A9C and CompText87A41C8, https://github.com/dism-exe/bn6f"
    title: "BN6 calls for a base camp of its own, and calls Dr. Hikari a Net specialist"
  - resource: "BN5 Double Team DS's maps 0x01:00, 0x01:03 and 0x01:04, BN4 Red Sun's 0x05:00, read by src/map/area_src.c"
    title: "His lab, the mainframe's room and the lobby at SciLab, and NAXA's control room"
  - resource: "src/director/camp.c, camp_story.c, camp_scenes.c, camp_words.c, src/map/sci_lab.c and tests/scenarios/base_camp.py"
    title: "The scenes, when they play, the lab and what is checked"
---

# Base camp

A run used to begin with two sentences from Dad and a map. They said
where to go. They gave nobody a reason to mind.

Now it begins at 4:12 in the morning at SciLab, with four people who have
just sealed off a piece of the Net and are about to count it twice.

## One question

The copy has copied the seal, too. So whatever the crew sends in comes
back as two.

> **Man in the white coat** · Then what do we send in?
>
> **Dr. Hikari** · ...Something it can't copy.

He opens the closed files. WWW, Gospel, Alpha, Asteroid, Nebula: five
times somebody ended it, and the same name is signed under each. An
Official? He's in sixth grade. And it'll copy his Navi, the woman says.

> **Dr. Hikari** · Not those two.

Every scene after that leans on this line, and the short net's end is
the answer to it. Nobody at the camp ever says what's going on. They say
what they see on the wall. The player, who has just been down there, can
put it together before they do.

## The count

Once an act is won the Net stops being copied and the wall shows a
number with seven blank letters over it. It's how much of MegaMan the
Net has. He takes it down there himself, a dive at a time.

| Seen | On the wall |
| --- | --- |
| The first way home | 12% |
| The evening | 58%, and 61% while Dad stands there |
| The night before the Nest | 97% |
| A deletion | It jumps: past the last number seen, short of the next. The Net keeps what he had on him |
| The Nest fallen | 99%, and it stops |
| Everybody gone home | 100%. **MEGAMAN** |

## What is told, and when

A scene stands where a run already stops: before the first dive, at home
after an act, after its end. Nothing of a dive waits for one.

| Scene | When | What is seen |
| --- | --- | --- |
| **The opening** | Before a profile's first dive | The seal, the second area, the files. Then six in the morning in Lan's room: dark, him in bed, MegaMan shouting from the PET. He's up with "I'M UP!!" and nods off sitting. The sun comes in as Dad says he needs the two of them |
| **One again** | The first act won | One of the two areas goes out. "That's my boys." Then the count, and a call to Chaud that Lan isn't to hear about |
| **The evening** | Home after act 2 | Dad alone in his corner, sent home twice. He calls Lan's mother: he'll be late again |
| **The night before the Nest** | Home after act 3 | The backup checked for the third time. "What happens at a hundred?" "...Lan'll be there first." |
| **The signal** | MegaMan's first deletion, before the run's summary | The other end of Game Over: NO SIGNAL, the backup, "He's home! He's safe!", and the count that moved when he fell |
| **The short net's end** | Every short net won | [Below](#the-short-nets-end) |
| **Two signals** | The endless net, an act won | Two of one name on the wall. "Shouldn't you tell them?" |
| **The second one moves** | The endless net from layer 10 | It isn't running away. "He's looking for someone." |
| **Calling** | The night before the endless net's Nest | "Both. They're both coming home." It leads to [the last command](progression/structure.md#the-last-command), where MegaMan meets him |
| **Before a friend's job** | Home, once a friend is trusted with it | [Below](#the-friends) |

The hours are the [town's own](../world/home/time-of-day.md). The bay
window of the lab shows the same sky as Lan's.

After the opening Lan is out of bed and free to walk, with the first
light still in his room and the town until he first comes home. Dad's
old call isn't said on top of it.

## The short net's end

The result card used to come up after the last battle and list ENDLESS
NET among what's new. The owner called that a letdown after a cinematic,
so the card is a part of the scene now and the net isn't on it.

1. The count climbs to 99 and halts. They cheer. "Go home, everyone. Get
   some sleep." They walk out past him.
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
   to us. "...Lan? Can you hear me?" Something growls. The ground shakes.
   He takes aim at it, large as the screen, and fires.
7. The floor breaks. We go through the hole after him, past one area
   after another, with THE ENDLESS NET standing in the wind of it, and
   out into white.
8. The white is the title's. A line of light draws its mark, and the
   first key leads to the setup with the Endless Net chosen.

So a player who has won isn't told that a mode has been unlocked. They're
left with somebody who has MegaMan's voice, asking for Lan, on a floor
they were standing on a minute ago.

## Who sees it, and who sees it again

| Profile | What it gets |
| --- | --- |
| New | All of it as it happens, each scene once |
| Has dived before the story was there | The opening once, as "The night it all began...". The rest as it comes |
| Has been past the endless net's first Nest | The same opening. The scenes at home only in a short net, until its end has been told: they've met the other MegaMan, so in the endless net it would be told backwards |
| Wins another short net | The ending every time, as "The night it didn't end..." |
| The week's net, a typed seed | Nothing. Someone may be racing it |

START ends a scene's part and never more than that. In the opening it
goes from the lab to Lan's room and from there to the dive. In the ending
it goes to the run's card, and the first time on to what comes after the
card. Looked back on, the card is followed by the title at once. A fifth
win costs a few presses.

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
who can't take another step. They play in the
[friendship preview](../devtools/dev-menu.md#friendship-preview), one a
visit home, once the friend is trusted and the story has nothing of its
own to tell there. In the evening scene he rings Mayl instead of home.

## Where he works

SciLab, since the first game. BN5 draws his own lab there, with the desk,
the chair, the coat over the screen and what he's pinned to the wall. BN6
shows none, so the first version of this used the Cyber Academy's staff
room, and the owner knew it at sight.

The room is now one of our own, made of the player's three games: BN5's
lobby wall with SciLab's sign, its mainframe's console and his whole
corner, BN4's great display and the bay window with the globe from NAXA.
The city outside is ours. It's small and it's lived in, with sofas nobody
has sat on for a while. Lines: `src/map/sci_lab.c`, its format in
[the real world's maps](../rom/world.md).

The people are BN6's own: Dr. Hikari, a man in a white coat, a woman with
him and a clerk at the far end of the console who never says a word. None
of the crew has a name.

## How they talk

[The voice rules](../voice/rules.md) with one more: nobody explains. A box is a
breath, six words or so. A line that says what the scene means is cut,
and the picture has to do it. The jokes are the crew's and MegaMan's.
Dad's are the ones he doesn't notice.

## What it leaves alone

No price, reward, rule or seed knows about the story. The scenes ask
nothing of the player and give nothing but a reason. The
[core loop](core-loop.md) asks each run to end in wanting another, which
a card with a new row on it did by saying so.

Drawing reads what `camp_see()` copied from the game and changes nothing.
A scene that can't be set up (a ROM missing in a developer's build, a room
that won't fit) is skipped and the run goes on as it did before.

## Built and checked

`camp_scenes.c` holds each scene as a list of beats, one a line, and
`camp_words.c` every word. `--dev story=N` rehearses scene N as a run
begins and leaves the profile alone, `story=99` tells a headless run the
story as one of the title's gets it, `storytold=BITS` says what it has
been told. The [state's words](../devtools/scenarios.md#the-screens-lines)
name the scene, its beat, its place and the line in the box.

`tests/scenarios/base_camp.py` plays the opening told, skipped, quit and
looked back on, the homecomings, the deletion, and the ending won once,
twice, by a veteran, skipped and quit.

Measured on 23 December 2026 on the development laptop:

- **The ending's own pictures** take 0.41 ms a frame while he aims and
  0.71 ms in the fall. They're made beforehand, in 122 steps of at most
  1.31 ms.
- **Flashing:** no part of the picture flashes more than three times a
  second in the shot, the fall or the title's arrival.
- **Sound:** the loudest sample is 24,868 of 32,767. Nothing clips.

## Open

- **The other MegaMan is seen early.** The short net's end shows him ten
  layers before anyone meets him. Told to the owner with the storyboard
  on 22 December 2026, no objection so far.
- **On in the same run?** The floor opens under a run that's over. A run
  that could follow him down would be a new rule, so it's the owner's
  call.
- **The scenes on demand.** Lan's bed could play them as dreams. An idea,
  not built.
