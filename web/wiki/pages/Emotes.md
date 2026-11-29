---
title: Emotes
summary: Emotes are how players speak in the Net Square: twelve poses MegaMan performs himself and eight fixed phrases, sent from a strip on SELECT or with one press, never free text.
categories: Online
sources: docs/GUIDE.md, docs/online/square/emotes.md, docs/online/not-yet.md, docs/rom/online.md, server/README.md, src/online/online_text.c
redirects: Emote, Phrases
image: clips/emote-strip.gif
caption: The emote strip: the tray, and MegaMan playing the emote under the cursor
infobox:
  Kind: Social
  Reached: **SELECT** in the [[Net_Square]]; **L** held with a direction for a favourite
  Needs: The Square stamp, which every [[NetPass]] holds
  Emotes: 12
  Phrases: 8
  Free text: None
  Since: {{v|0.13.0}}; performed since {{v|0.14.0}}
---
**Emotes** are how players speak in the [[Net_Square]]: MegaMan performs one himself, with BN6's own poses and sounds, the same on every screen, and a phrase goes over his head. Both come from fixed lists. There is no free text, and no one can type at you.

## The emotes

| Emote | What MegaMan does | Over his head | Aimed |
| --- | --- | --- | --- |
| Wave | Raises a hand | | Yes |
| Cheer | Throws both arms up | | Yes |
| Laugh | Hunches and shakes | "Haha!" | |
| Surprised | Takes a step back | "!!" | |
| Thinking | Crouches and looks about | "Hmm..." | |
| Bow | Goes down on one knee | | Yes |
| Got it! | Holds his find up | | |
| Buster | Holds the buster out | | |
| Phew... | Pants on one knee | | |
| I'm beat | Stands, kneels, goes down | | |
| Spin | Turns through his eight facings | | |
| Zapped | Sparks beside him | | |

Only the three warm ones can be aimed at a player, so no Laugh lands on someone who just lost. An emote never moves a MegaMan.

## Phrases

Eight phrases, said in a caption over MegaMan's head:

"Hello!", "Nice build!", "Good luck!", "Thanks!", "Let's explore!", "Great job!", "One moment!", "See you!"

On a dive of the week's [[DeepNet]], **R** opens the same phrases, and **A** leaves one on your panel for everyone diving after you.

## Sending one

### The emote strip

**SELECT** opens the strip: the twelve emotes in two rows, each as MegaMan's own pose, the one under the cursor played by MegaMan in the window above with its name and whom it goes to ("AT ALPHA" when you face that player, "TO EVERYONE" else).

| Button | On the strip |
| --- | --- |
| **A** | Sends it and closes the strip |
| **L**, **R** | Turn to the phrases and back |
| **B**, **SELECT** | Close it |
| **SELECT** held, and a direction | Keeps the one under the cursor as a favourite on that direction |

The strip opens on the last one you sent, so SELECT, A sends it again. The Square goes on behind it. On a phone, SELECT's touch button opens it, a tap on an emote or a phrase sends it, and a tap on the window closes it.

### Favourites

**Hold L and press a direction** for one of four favourites at once: up Wave, right Cheer, down Bow, left Laugh at first. Emotes and phrases can both be favourites; the game keeps them in `network.ini` in its data folder.

### On a second screen

![The palette on a second screen](clips/emote-palette.gif)

On a [[Second_screen|second screen]] (the 3DS's bottom screen, an Android handheld's lower one) every emote and phrase is a button: one tap sends it. The favourites are marked with their direction, and its **NETPASS** tab shows the pass.

## Waving back

![A wave answered](clips/wave-back.gif)

A Wave, Cheer or Bow sent facing another MegaMan is aimed at that player, and so is **Wave** on their card. They are told quietly: a hand blinks over your name for five seconds, with no box and no sound but the emote's. Their next Wave, Cheer or Bow answers you, whichever way they face. An answer within the five seconds puts a "!!" and a sparkle between the two of you, on every screen.

## Together

Every emote starts on the server's beat, so emotes sent together start together on every screen, and a group's Cheer is one gesture. Emote together with other players round the landmark or on the stage and the Square cheers, the louder the more join.

A phrase or an emote sent while a [[NetBattles|NetBattle]] is on in the channel is a cheer for it: the two players hear the cheers from the referee after their battle.

## Limits

- A burst of three phrases or emotes, then one a second.
- Two aimed emotes at one player who has not answered in 30 seconds are the cap: past it, yours are shown to you alone, so a wave cannot be spammed at anyone. An answer starts both ways afresh.
- A sound plays only from a MegaMan in view, your own, or one aimed at you.

## Quiet, mute and block

Tap **L** and pick **Quiet please** to hide everyone else's phrases and emotes until **Let them talk**; their names stay. **Mute** on a player's card hides that player's alone, and **Block** takes the player out of your Square altogether. A moderator's mute takes a player's phrases and emotes away for everyone ([[Servers#Rules_and_moderation]]).

## Notes

- Not yet: emotes earned from a run's milestones.
- Not yet: chip stickers (Have, Want, Fave).
- Not yet: a leap. Its pose is in BN6, but the hop that goes with it does not run on another player's MegaMan yet.
- BN6 has no set of emotion bubbles (a heart, a note, a sweat drop over a head), so none is drawn: a caption stands only where a pose cannot carry the meaning. This was verified in the ROM.
- A player whose chat box is open at the moment of their own emote does not see the pose; the others do.
- The first time **L**'s chat opens in the Square, MegaMan names SELECT once.

## History

- {{v|0.13.0}}: phrases and emotes as captions over a head, picked from L's chat.
- {{v|0.14.0}}: emotes performed by MegaMan with BN6's poses and sounds; aimed emotes and the wave back; emotes in step; the emote strip on SELECT, the favourites on L, the palette on a second screen; Quiet please.

## Gallery

![A group's Cheer](clips/cheer.gif)
![Phrases over the welcome plaza](shots/online-square.png)
