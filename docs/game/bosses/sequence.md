---
type: Feature
title: "The sequence (src/director/boss.c)"
description: "How the guardian holds the exit behind a cyberbarrier, from the walk into the arena through the battle, Guardian Data and the opening of the path, including the camera and CONTINUE."
tags: [game, bosses]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T00:00:00Z }
---

# The sequence (`src/director/boss.c`)

The opening and closing shots look down the same path. The pad is already
there when MegaMan arrives. Between him and it stands BN6's striped
[cyberbarrier](../../world/level-design/security-cubes.md). The guardian
holds the one way through. His Guardian Data opens it.

| State | What happens |
| --- | --- |
| Wait | A checkpoint at the arena door, before the staging takes the pad. The save notice fades out of the lower bar by the login beam. |
| Enter | MegaMan walks to his mark. The theme fades and falls silent. The camera travels past him to the barrier. A rumble there, then back to the guardian for BN6's login beam and its sound (0x76). His own login where his sprite has one (`0x19` plus his facing). The prelude lands on his arrival. |
| Title | Both rivals stay in view. The area appears above, the guardian's name, version and epithet below. His pose (animation 24 for Gregar's Navis) has the field to itself. The first meeting gets 154 frames, a rematch 88. |
| Talk | His words and MegaMan's answer. A and B page the boxes. B held to run when the scene began must be released first. Pressing B during the card still hurries the first box (session 77). |
| Fight | The game starts the Navi battle after the last line. No random battle is rolled over it. |
| After and last word | The camera returns to the guardian in silence. He gets the last word. |
| Log out | His own log-out (`0x21` plus his facing, a frame in lighter colours) beside BN6's beam and its sound, about a quarter second. A sprite without that animation takes the beam alone. The old alpha fade read as a "blup" to the owner. |
| Crystal | On frame 24 of an ordinary log-out the Guardian Data appears on his panel, BN6's turning Mystery Data crystal (animation 0, sound 0x94). The camera gives the field back to MegaMan over 24 frames. The checkpoint here keeps the win and the data waiting. The area's theme returns, except after the Cybeast. |
| Reward | The map replaces the red Boss mark with the crystal. The route and L lead to it. For the first second of control (`REWARD_SEEN`) no A takes it. An A held then must be released. When the exit leads [home](../../world/home/lans-hp.md), only max HP rises here. The full heal comes after the greeting. Two players paging the last word had taken it from a panel and a half away after only 5 and 14 frames (session 78). |
| Unlock and open | Once the pick and its last box finish, the camera looks back down the path. On frame 36 BN6 opens the barrier with its own sound and the warp is enabled. The camera holds on the clear path, then returns control on frame 84. Calls and mail wait until then. The player walks onto the pad. |

The first step inside the room starts the encounter. The extra panel
in `near_arena(1)` keeps random encounters away on the approach.
During the greeting and last word, `CINEMA_LINES` passes only A and B.
The direction keys used for questions let MegaMan walk out of the
shot while a guardian spoke (#1327, #1331). In
`tests/scenarios/guardian_position.py` neither DiveMan nor SpoutMan
speaks while MegaMan waits on the bridge. Once inside, MegaMan stays
beside the guardian through the conversation.

[Legends](legends.md) and [super bosses](super-bosses.md) have their own
approaches, poses and departures. They share the passage, the crystal and
the opening. The [tournament](../tournament.md) has its own ring and
round cards in `tourney.c` and `boss_rounds.c`. Its rounds were part of
the guardian's sequence only from 5 to 30 November 2026.

`boss_stage.c` borrows [BN6's camera](../../rom/liberation.md) only while
it follows MegaMan. Its follow pointer stays in place. The field keeps its own light through the
approach to the barrier, the face-off, the crystal and the opening.
Only [Nebula Grey](legends.md) pulls the edges into shadow, in time
with the tremors around his flame. BN6 draws the beam, barrier, warp and map
actors. For GroundMan, the four legends and Gregar, `boss_actor.c` plays the
parts of the battle sprite at the panel's position on the screen.
An early pose flag at login keeps the small actor out of the beam.
Grey keeps his flame. If the sprite is unavailable the map actor
still appears. The full figure stays for the chat and gives way to
BN6 at the first streak of the battle transition. On return it leaves
before the crystal comes up.

The pad stays above the second floor layer and under
MegaMan (priority 2). BN4's Town Area and BN5's floors had hidden it
at priority 3 (session 78).

Flags `0x1448` through `0x144C` record the guardian gone, login, crystal
shown, data taken and exit open. The pickup clears the shown flag as
its chat begins. BN6 resumes the crystal's script when the box closes,
so it goes before the draft. The warp stays disabled by `0x16F1` until
the opening. The [map object](../../rom/net-maps.md) has its own present
flag, `BLOCK_PRESENT_FLAG + ARENA_SLOT`, separate from the pocket locks.

CONTINUE starts the NPCs again. The guardian and beam end at once if
he is gone (issue #614, GutsMan waiting on an animation he lacked once
blocked his data). With the crystal waiting the barrier stands again.
A quit during the opening already owns the pick, even before the
barrier lifts. CONTINUE opens the path and resumes with the camera on
MegaMan. The [scenarios](../../devtools/scenarios.md) check both sides
of that handoff.

The silence is BN6's own "no song", 0x63, which its `PlayMusic` stops
every song for, as its scripts hush a scene. Until 6 October 2026 the
hush played song 0xFF, which stopped nothing: the area's theme played on
as MegaMan stepped in, and after the battle, where the game starts the
map's theme a frame after the battle anyway, under the guardian's last
word (the music's status read each frame, `BN6_MUSIC_STATUS`). The hush
after the battle now runs while a song plays, in the 40 frames before the
last word.

MegaMan meets the guardian beside him (the owner's call, 6 October 2026):
BN6's camera follows MegaMan and the chat box fills the picture's lower
third, so where the arena lay below its way in, a guardian he walked
straight at stood half behind the box through the talk. Now he steps up
to a place at the guardian's height on the screen, on the side the
bridge comes in from, and turns to him (`guardian_stand`: 24 world units
off on both axes, 48 pixels across the picture). The three Basses
take 28, Duo 44, Nebula Grey and Gregar 54 to clear the reach of
the fist or jaws. The camera looks up as they rise, then eases down
to keep MegaMan above the chat box. The
guardian logs in facing him (BlastMan, ElementMan
and Bass, drawn only towards the camera, turned down-left where he stands
on their left). The camera leaves space on the side the guardian looks
towards. A flourish lasts 72 frames before he faces MegaMan in his
standing animation. [The sprite's own direction](../../rom/graphics.md)
decides which way to turn a fixed pose. Bass changes to his open-cloak
view at the throw. Gregar and Falzar's five Navis turn from the start.
The steps are the staging's own, as BN6's cutscenes walk
MegaMan (`cs_move_player_in_facing_direction`: as if the player walked,
the pad the cutscene's): the player's pad is held from the step in to
the battle, as before, and his own walking is BN6's everywhere else. The
place is worked out from the arena's way in, so it holds whichever side
a layer brings MegaMan in from; `tests/test_core.c` checks it on every
generated arena (floor under his feet, the bridge's side). Every guardian's
layer has one: where no try of its layout gives room for it, the layer is made
again from another seed (issue 932, `layer_generate` in `src/net/net_gen.c`);
the old meeting, straight at the guardian, is left for a layer none of those
makes gives one.

A slide ends at the arena's door (issue #697). SlipRunr on the NaviCust
slides MegaMan on B until a wall or an object stops him, and a slide
reads no pad, so the staging's steps never reached him: a player slid
in, stopped on the guardian's own spot, met him there and stood on his
Guardian Data. BN6's own scenes never begin mid-slide (its triggers wait
for its end, bn6f `sub_8034C36`); this one ends it as a wall does
(`sub_809DE30`: flags `0x173D` and `0x173E` cleared, `0x173F` set until
B is let go, [the game's state](../../rom/game-state.md)), on the frame
he steps in and before the door's save, so he stops on the step in and
walks up to his place as a walker does. The state's `met beside` or
`met astray` says where the steps left him, from the card to the
battle; `tests/scenarios/battle_guardian_slide.py` slides in
(`--dev sliprun`, the `by arena` step: [Scenarios](../../devtools/scenarios.md)).

## The empty arena

When the core has [taken the copy](../progression/structure.md#the-voice-the-core-kept),
the first ordinary guardian on the main path at least two layers below
the loss gives up his place. A refusal at 2 leaves 3 untouched. Even
after the trip home, 6 is the first place the copy can cross. A Nest,
a super boss, a legend and a side route keep their own fights.

Keep the door save, the barrier and the quiet walk. Give the player
another 32 world units inside the empty arena before taking the keys.
After 90 frames there, begin even if he has stopped on his mark.
The guardian's login flag stays down. A tear opens across the whole
arena. The copy comes through, the cut closes behind him and his card
gives the layer where he fell. His portrait has turned violet.

The owner chose a single fight and the area's usual Guardian Data.
Use the higher of the lost run's maximum HP and the scheduled guardian's
HP with the clock, then add a quarter rounded up, within the guardian
limit of 9,999. This one exception is decided at the door, after the
usual encounter bands have picked the guardian and version.

- With the [DarkMegaMan battle](../../multirom/navis.md) installed,
  use that opponent and record his result. He is a player object.
  The normal guardian HP change alone left him at 800 in the Custom
  screen when the director requested 1,250. Apply the amount to the
  first full enemy object with his name id, once, in the existing HP
  and MaxHP fields. The ambush scenarios check both the requested HP
  and the HP the game reports, at 1,250 and 875. The other Darkloid
  battles keep their own rules.
- With the base game, the same visitor takes the missing guardian's
  body in front of MegaMan. The guardian's own battle and moves follow
  with the same rule for HP.

After the battle the copy has his own face again. Lan answers him.
The strips that fell through the split now rise into light. The crystal
comes up on the same panel and the run remembers that he is free.
CONTINUE at the door repeats the ambush. CONTINUE at the crystal keeps
the victory and leaves only the pick and the usual opening.

## A light in the arena

One dive of a profile has [somebody else in the guardian's body](../unknown.md#the-last-fight),
at the end of the act the story says. The battle, the HP and the prize are the
guardian's, and the states above run as they do for him. What's different is on
the screen (`src/director/boss_caller.c`).

| State | Here |
| --- | --- |
| Wait and enter | A small light over the panel he'd stand on. His beam comes down around it, and it glows on in his chest |
| Title | "Layer 9", UNKNOWN and "Who's in there?" in the first meeting's 154 frames |
| Talk | Four boxes of the story's, or three for whoever it has deleted before |
| After and last word | None of his |
| Log out | His own, then the light alone. The field goes darker over 70 frames, but for 45 pixels around it. It goes round MegaMan in 160 frames, has its say in three parts, and leaves for the pad as the field comes back. The camera leans half of the way to him while it's there |
| Crystal and reward | The guardian's. The light stands on the pad |
| Open | It drops in ten frames after the barrier is up |

CONTINUE at the door has it all again, CONTINUE at the crystal has the light on
the pad.
