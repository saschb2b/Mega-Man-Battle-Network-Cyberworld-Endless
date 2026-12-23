---
type: Feature
title: "The way into the Net"
description: "Our own jack-in in place of BN6's tunnel, in its time and to its song: MegaMan rides ahead as a comet of light, takes shape out of squares of data and falls head first past the areas the run has won to Lan's HP; made of BN5 DS's cels, BN4's airborne frames and the Net's own maps, with its cues, fallback and measures."
tags: [world, home, animation, sound]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T06:34:23Z }
sources:
  - resource: "Owner's calls of 22 and 23 December 2026: a jack-in of our own, no Lan in it, NT Warrior or Digimon as the lead, then sound, and a fall that doesn't look like a Lego figure's"
    author: human:saschb2b
  - resource: "https://www.youtube.com/watch?v=hrWSYIklTg4"
    title: "MegaMan NT Warrior, episode 8, a jack-in"
  - resource: "https://www.youtube.com/watch?v=VQvJCB6n63w"
    title: "The Rockman.EXE film, a jack-in"
  - resource: "https://www.youtube.com/watch?v=B98HAi4IC5k"
    title: "NT Warrior's plug-in scenes one after another"
  - resource: "https://megaman.miraheze.org/wiki/Jack_in"
    title: "MMKB, Jack in, with the manga's panels"
  - resource: "https://www.youtube.com/watch?v=44VW0dW9xL8"
    title: "Digimon Story: Cyber Sleuth, connecting to EDEN"
  - resource: "https://www.youtube.com/watch?v=-H_bKz3d9CA"
    title: "Digimon Adventure 02, into the Digital World"
  - resource: "src/director/jack_in.c, jack_in_art.c, jack_in_diver.c, net_fall.c, src/map/net_picture.c and src/gfx/cel.c"
    title: "The jack-in as built"
---

# The way into the Net

Lan throws the plug, the screen goes white, and BN6 draws a blue tunnel
for two and a half seconds. We draw something else there. Everything
around it is the game's: Lan's line, the throw, the song, the white
before and after, MegaMan's landing on the blue pad of
[Lan's HP](lans-hp.md).

It lasts as long as BN6's tunnel, to the frame, so no dive starts later
than it did.

## What is seen

| Frames | Part | Picture |
| --- | --- | --- |
| 1 to 46 | **The ride** | MegaMan is a comet of light between a floor and a ceiling of circuits. He shoots ahead, weaves between blocks of gold light and turns back at us until he's all the light there is |
| 47 to 91 | **He takes shape** | Squares of data fly out of the light into a wire mesh of him. The colour runs over it, he shouts, and his arm goes past the eye and covers the picture |
| 92 to 161 | **The dive** | The arm draws together into him. We look down after him: he leaps, tucks over, falls head first with kicking legs, flips and lands. White from frame 141 |

Two things in it belong to the player:

- He wears [their colours](../../game/looks.md), close up and in the fall.
- He falls through the great hole of Central Area 3, then past the last
  two acts the run has won (one on a PSP), then onto Lan's HP. The next
  layer lies dark under it. A first run falls past nothing but the hole.
  At layer 13 it's a long way down.

A jack-in into a thing's own comp shows that comp and nothing else.

## Where it comes from

The first version followed Lan's plug down the cable and the owner didn't
want him in it: see how NT Warrior did it, or Digimon. Only the still
previews of those clips were looked at, not the clips at full length.

- **NT Warrior** never cuts back to the operator once the plug is in. The
  Navi is a streak of white light between a floor and a ceiling of
  glowing blocks, then flies at the viewer with one arm out.
- **The manga** draws him whole down to the chest and still a wire mesh
  below it, with data splashing off.
- **Cyber Sleuth** builds its hero of cyan cells with small squares
  drifting away.
- **Adventure 02** lets each of its heroes fall alone and small down a
  dark shaft.

The dive past one's own won areas is ours.

## What it's made of

Nothing is stored in the engine. Each piece is read from the player's
cartridges while Lan throws the plug.

| Piece | From |
| --- | --- |
| Him bursting in, his arm going past, the board of circuits | Double Team DS keeps its opening film as cels of 256 × 192 pixels in 256 colours ([the DS cartridge](../../rom/bn5-ds.md)). `cel.c` reads five of them |
| Him in the air | Battle Network 4's field sprite: a leap, three frames head over heels, a hop's landing ([BN4's cartridge](../../rom/bn4.md)). `jack_in_diver.c` makes each four times as large with its steps rounded off, so it can turn and grow without breaking into blocks |
| The areas | `net_picture.c` puts a Net map together as a picture, from any of the three ROMs or as the core's copy has it installed |
| The blocks, the light, the squares | Drawn by `jack_in_art.c` |

The first dive had one battle pose, blown up and spun. The owner said it
looked like a Lego figure. A pose that was drawn to stand can't fall,
which is why the frames are now ones that were drawn in the air.

## What is heard

BN6's own long rush stays under it. Over it go six of BN6's sounds, each
on the frame it belongs to, and one more for each floor he falls through,
so a deeper run sounds longer.

| Frame | Sound | What it goes with |
| --- | --- | --- |
| 3 | `BN6_SOUND_RUSH` | He shoots ahead |
| 27 | `BN6_SOUND_SWELL` | He turns back at us |
| 49 | `BN6_SOUND_APPEAR` | The squares are thrown |
| 59 | `BN6_SOUND_CHARGED` | He has his colours |
| 82 | `BN6_SOUND_SWISH` | His arm goes past |
| 94 | `BN6_SOUND_GUST` | The wind of the fall |
| Each floor | `BN6_SOUND_PASSES` | He is through it |

The sounds were picked by what BN6 uses them for and by their shape in a
spectrogram. Nobody has judged them by ear but the owner.

## How it hangs on the game

BN6's main mode 8 is its jack-in. In step 4 it draws the tunnel and counts
its frames ([the maps and the jack-in's state](../../rom/net-maps.md)).
`jack_in_see()` copies that count once a frame, and the picture is drawn
over the tunnel from it. The game's own code never notices.

The maps and the art are made a step a frame during the throw, a few
milliseconds each. What isn't whole when the tunnel begins is left out. If
the cels, the airborne frames or the landing's map can't be had, BN6's
tunnel shows as it always did.

`home-jackin/our-own-way-in` in the [scenarios](../../devtools/scenarios.md)
has it drawn over the tunnel with all three ROMs, a floor to fall past,
and all of it let go once he stands in Lan's HP.

## Measured

23 December 2026, on the development laptop:

| What | Figure |
| --- | --- |
| Making the art and the maps | 4 to 7 ms in all, 0.57 ms the longest step |
| Drawing a frame | the ride 0.90 ms, his body 0.48 ms, the dive 0.6 ms |
| The loudest sample | about 24,180 of 32,767, nothing clips |
| Blocks of 40 × 40 pixels that flash more than three times in a second | 2 of 24 on a first run, 9 of 24 at layer 13. BN6's own tunnel: 20 of 24 |

A PSP and a New 3DS draw it in blocks of two to eight pixels, with half as
many of him trailing behind
([Small handhelds](../../engine/emulation/small-handhelds.md)). On a PSP in
PPSSPP a frame of it takes 14 to 17 ms to draw, and BN6's own frame under
it, whose picture nobody sees, 6 to 7. It plays at 54 to 57 frames a second
there, about two in three of them shown. A 3DS hasn't been measured yet.
