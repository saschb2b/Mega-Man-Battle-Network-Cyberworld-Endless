---
type: Engine Mechanism
title: "A layer"
description: "How a layer is built into the game (`net_gen.c`, `netmap.c`, `layer_objs.c`, `mapslot.c`), its exit pad's warp, what `director.c` watches, checkpoints and CONTINUE, the engine's event flags and `talk.c`'s conversations."
tags: [engine, emulation]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T22:45:00Z }
---

# A layer

1. `net_gen.c` generates rooms, walkways and objects from the run seed.
2. `netmap.c` builds the area's tile map from tiles learned per class from
   one original map (`area_src.c`), and its wall list, and points the map's
   descriptor and coordinate data at them.
3. `layer_objs.c` turns the objects into NPC scripts (`npc.c`), text
   (`text.c`, `scripts.c`), Mystery Data and shop stock, and `mapslot.c`
   points the map's NPC list, scripts, objects, Mystery Data and sprite list
   at them.
4. `gamecall.c` warps MegaMan in with the game's own warp routine.

The exit pad is the game's own warp pad: trigger cells that take warp 1 of
the map's warp list. When MegaMan steps on it, the game starts its jack-out,
and the director makes the next layer once that has the screen black and
points warp 1 at its start, so the game jacks him in there ([Leaving a
layer](#leaving-a-layer)). A guardian keeps the pad hidden and shut
(flag `0x16F1`) until its Guardian Data is taken ([Guardians and super bosses](../../game/bosses/overview.md)). A Yes to the Undernet or the Secret Area
starts the same departure (`0x080059B5`) to a side layer.
On an act's last layer the pad leads home instead ([Home](../../world/home/overview.md),
`director_home.c`): the next layer is made as ever, Lan's HP is
installed (`lanhp.c`) with that layer behind its first portal, and warp 1
points at its arrival, BN6's blue pad, where Lan's PC's jack-in lands. In
Lan's HP the director holds the open links' story flags every frame (BN6's
link markers lock the others), and where the way out forks, the way taken
has its layer made, and the pink pad's warp entry pointed at it, under that
warp's black. The run's town
stays installed, its jack-in to Lan's HP's arrival, and GameState's saved
real-world place at its port, so BN6's own jack-out from Lan's HP (R, or
the blue pad's warp) sets Lan down there.

## Leaving a layer

`director_leave.c` follows every way on: the exit pad, a side layer's way
in, the ways out of Lan's HP. A layer takes a computer 50 to 150 ms to
make, most of it the tiles' choice, and the first of an area 100 to 400
more, whose original maps are read for it. A handheld takes many times that
(a run's first about 20 seconds on the New 3DS, [The PSP and the DS,
measured](psp-and-ds.md)). It was made as MegaMan stepped on the pad, the
map still on the screen: the picture stood, the music with it, and only
then did he jack out. That was the largest part of a player's "it lags a
tiny bit exploring", who had put it down to the layout being generated, and
was right ([The loop's pacing](../frame-pacing.md), The three causes).

BN6 has the place for it. A pad's departure ends in a sub-mode of its own
(`BN6_SUB_WARP`, bn6f `sub_800536E`) that waits for the fade, then for a
count of frames (`BN6_WARP_WAIT`, none by a pad), and only then reads where
the warp leads. The director sees the fade done, holds the count up for the
two frames the black takes to reach the screen (three with [Smooth
motion](../../GUIDE.md#screen), which mixes in the frame before), makes the
layer there, points warp 1 at it and lets the count go. The core stands
still while a layer is made, so the engine plays the song on meanwhile and
gives it back ([The engine's own sound](engine-sound.md), The game's music
under the engine's screens). Where making the last one took 300 ms or more
the black says "Building the next layer...".

In the runs that tell [the story](../../game/base-camp.md#what-nobody-mentions)
a small light comes to the empty pad during the fade, stands on it in the
black while the next layer is made, and drops out of the picture before the
next one comes up. It's drawn over the game's picture and waits for nothing,
so the way takes the same number of frames with it and without. Only the
train below waits for it, some fifteen frames, or it would come up over the
light still standing there.

[ChargeMan's train](../../game/field-games.md#the-train) runs in that same
dark. BN6's ride is a main mode of its own that clears the map, so once the
screen has shown the pad's black the warp's count is held, the mode set to
the ride and left alone until its last fade is black. Then the mode is the
map's again, the next layer is made and the warp goes on
(`src/layer/train.c`). A checkpoint is saved on the pad before it, so a quit
on the way has the ways up again.

What leaving does to the run (its depth, what the layer left had found and
earned) is done there too, not on the pad (`director_next.c`). A quit during the fade runs the
game on through it, as below; on the way home, where the run's last save is
kept, it does not. A warp that ends with no layer made is forgotten and
MegaMan has the map back.

The new layer's frames (`D.frame`) go on from the step on the pad. What
waits by them (Chaud's call, the checkpoint, a liberation board's opening)
comes as MegaMan is let go. Counted from the making it came a third of a
second later, and Chaud called him back from his first steps.

In the state, `leaving` is `fade` from the pad to the black (`home` where
the way leads home), `ride` on the train, `made` until he has arrived, else `no`, and `fade` how
much of the picture BN6's fade has taken:
`tests/scenarios/next_layer_in_the_dark.py` holds the making to `fade 100%`.

## What the director watches

`director.c` then watches the game: the exit pad's warp, choices made in text (event flags set by
Yes), battles won (viruses counted, bosses beaten), the game's GAME OVER
(the run ends), MegaMan on any other map for 90 frames (warped back to
the layer's start), and a checkpoint shortly after each arrival (`run.sav` plus
the core's `run.state`), once MegaMan is free to move: free as BN6 tests it
before the pad and START (`src/director/director_hold.c`: no fade, cutscene,
chat, lock, scripted walk, conveyor, NPC chat, warp, PET or pause), as every
save waits (the arena door's, home's, the PET's Save's, the quit's; issue
#23: a state written while BN6 held him came back held). A CONTINUE is
watched until MegaMan first walks: held from its load on with nothing of the
director's under way for two seconds, or the pad pushed three seconds with
no step taken (the player object's `BN6_PLAYER_PAD`), BN6's holds are let go
as its own routines let go of them and the map is entered again (then the
layer's start); a map's entry waiting on a fade's mark no fade runs is let
go too. The dev step `stuck NAME` (play.py, `--input "0:stuck conveyor"`) saves
the run held so, to test it. Quitting (Escape
twice, SIGTERM or SIGINT from a launcher) saves the run once more where he
stands if he is free on the layer's map with nothing of the guardian under
way. On a won battle's way back to the map (its RESULT, the fade, the
map's entry, where BN6 still holds him) the game is run on to him free
first, unseen, A paging the RESULT and the director's talks waiting
(`src/director/director_settle.c`, `scene_emu.c`'s `emu_keep_run`): a
playtester's quit in that fade had gone back to the layer's start, the
battle, its reward and the map walked since lost (session 76). A layer's
exit taken is run on the same way, through its warp and the jack-in to
MegaMan free on the next layer (`arriving`): until that layer's
checkpoint, some two seconds, a quit had kept the layer left from its
last checkpoint, its battles and what they paid lost
([the fuzz of quits](../../devtools/scenarios.md)' first find). A battle
under way is never run on, nor a guardian's, which [the arena's
door](../../game/meta/arena-door.md) keeps. A quit with a chat box, a
shop or the PET open keeps the run as it stood before it opened: no state
is saved under a box (the talk slot's text is not in a state, and BN6's
own scripts are not safe to take up mid-box), so on the last frame
MegaMan is free before one opens (A or START pressed afresh, or a talk of
the director's begun) the checkpoint's files are made and held back in
memory (`save_queue.h`'s held set); a quit before he is free again writes
them, and the CONTINUE says "From before that talk" (or "From before the
PET"), the quit prompt "Run saved before this talk". A battle, a warp, a
guardian's staging or eight frames of him free let them go. The director's
talks due on the map (Chaud's verdict, a Server's prize, Dad's mail, the
lessons) begin once he is free, so each has its set: Chaud's verdict, begun
in the fade back from ProtoMan's race, had none, and a quit in it went back
to the layer's start (session 78, kai13: a purchase, two Mystery Data, the
race won and a Chip Order's chip lost under "From where you left off").
Confirming a [gift reroll](../../game/reward-pick.md#dive-gift) commits
the held set from before Mr.Prog's talk and marks the reroll spent in
`run.act`. CONTINUE rebuilds both offers and opens the second. It never
needs to restore a live gift script.

The set is what a quit a frame sooner would have saved, so it opens
nothing to roll again; the profile's records a talk writes (the Library,
the programs found, lines heard) are the same when it is heard again, and
the duel's record, written after its battle, is one the run takes back on
a CONTINUE before it (`resume_duel`: ProtoMan gone, the gate as the
verdict left it). Loading it restores the guardian's state from its flags. The shops'
stock is written again after the load (the ROM copy the shop screen checks
the list against is not in a state), each entry the saved list holds
keeping its stock there. BN6 checks the list it shows against the ROM
copy on every frame the list is open and clears it whole at one entry the
copy lacks ([Scripts, text and shops](../../rom/scripts-and-shops.md)), so
a dealer's list opened empty where the two parted (issue #929). They
parted at a CONTINUE in Lan's HP: the state brought back the shop data the
quit kept while the layer rebuilt for the way in wrote its own to the ROM
copy, and the resume at home returned before it wrote the stock again, so
the next act's dealer, its layer the one rebuilt, opened on no rows
(`tests/scenarios/home_continue_shops.py`); the stock is now written again
before the home's resume as before any other. As a guard for a way not
found, the director compares the shops the layers and home
write with their ROM copy each eighth frame and every frame a shop is
open (`shop_keep_in_step`, from `director_hp_cap_frame`), sets the copy
to the shop data where they differ, makes an open list again, and says
so in the log (`shop: shop N's entries out of step with the ROM
copy's`), which names the way in where it happens next. Every keeper's
script asks BN6 whether his shop has stock left before its screen (the
dealer's and the vendor's as before, the home's counters since #929) and
says his sold-out line where it has none; and `run.make` records the build's `LAYER_MAKE`: a run saved by a
build that makes layers otherwise continues its layer from the start, with
the layer's flags and Mystery Data picks cleared (its RAM would not match
this build's objects). `battle.sav` keeps what the random battles
remember of the last two (their virus families, 128 bits a battle so BN4's families from 64 are among them, loot.h), so the first after
a CONTINUE brings none of them either. `run.seen` beside it keeps the map's panels seen so
far, and event flag `0x144E` in the state that L has told where they are,
which CONTINUE clears so that L starts over (`0x144F`: that the Net
Dealer has said his words, so a later talk is a line and the list;
`0x1450` the same for the NaviCust vendor, whose talk offers his
compression while `0x14FF` is set, the director's on his layer while
MegaMan has a program with blocks to lose (`workshop.c`), `0x1451` for a
Recovery Mr. Prog, whose heal is then one box, and `0x1464` that
MegaMan's HP is full, the director's each frame on the map, so he keeps
his patch; `0x1452` that a super
boss's staging has Bass's stone shake and crack (it was the Guardian
Data's second way on, until the act's ways became ports at home, issue
#86; [Super bosses](../../game/bosses/super-bosses.md)).
On the layer of a guardian who has a DS chip (`xguardian_ds_chip`: BN5's
and BN4's, no legend) the same flag is `LAYER_DS_FLAG`. It selects that
chip in the Guardian Data script after a win with dark power. The script holds both prizes
from generation, sharing the HP cap and the draft. The flag survives
a Continue with the data still there. A super boss's seal and this
choice never share a layer.
`0x1453` records
that the layer's collector's vault gave its chip; `0x1454` that the super
boss strikes his pose out of the white (it was the Guardian Data's dark
way into the Undernet); `0x1455` that the
layer's official gate gave its chip, `0x1456` that Chaud's clearance
opens it, `0x1457` that Chaud's call on a duel layer was made.
On a duel layer the two Server flags `0x147E` and `0x147F` instead
record that ProtoMan logged in towards the left or the right. The layer
plan in `net_services.c` excludes Servers on those layers. The two
flags clear with the layer and a return to the map skips his entrance.

`0x14DF` that MegaMan's HPMemory is at BN6's cap (`0x14DD` is the sparring HeelNavi's in Lan's HP, the two met at one number as #980 and #981 merged), which the director keeps each frame and a Guardian Data's script reads to give its heal alone (issue 967, [Max HP](../../game/progression/structure.md)); `0x14E0` that the layer's tournament was entered, `0x14E1` that it was won and its prize given, `0x14E2` that it was lost; and, kept through the whole run and cleared by no layer, `0x14EB`-`0x14EC` the tournaments the run has won (0 to 3) and `0x14ED`-`0x14F3` the Navi the last one ended on ([the tournament](../../game/tournament.md), A rare event on a layer); `0x14D1`-`0x14D8` that choice 0-7's words were said and `0x14D9` the
flame of darkness's, so a later talk is a box and the question (session
78; past the Net Square's own, cleared as a layer begins and by a
CONTINUE of another build's layer. BN6 names none of them in its code,
text, map or NPC scripts, nor in its map objects' records (bn6f has
only their `EVENT_14D1`-`EVENT_14D9` enums; Gregar's 86 records at
`0x080A6144` checked); its one use is Mystery Data's: group `0x96` map
2's lists at `0x0A484C` hold `0x14D1`-`0x14D4`, two blue and two green,
lists no run shows, every map's pointed elsewhere as a layer installs,
and a jack-in's roll only clears a green one's flag, as BN6's lists
hold `0x144A` and `0x1462` too: [net maps](../../rom/net-maps.md)),
[The rival: Chaud and ProtoMan](../../game/rival.md) (`0x146E` named the chips that sat out of the
guest core's battles until they left runs, and is the Battle Lab's since: `LANHP_LAB_GONE_FLAG`, set while its keeper is not in Lan's HP, [The Battle Lab](../../game/battle-lab.md)); at home `0x1460`-`0x1462` that request 0-2 was taken, `0x1463`
that one is held and `0x146A` that the held one was settled, which the
askers' scripts set and the director keeps as each visit's places are
installed, [5. Jobs (the Request BBS)](../../world/home/jobs.md); `0x146C` that the town holds nothing
more for this visit, which the director keeps every frame at home and
which sends Lan's HP's courier and his mark off, piece 2; `0x1470` the
Yes to a nap at Lan's bed ([Dream Land](../../game/dream-land.md), `NAP_FLAG` in `home_bed.c`), which the director clears
before it asks and reads as the talk closes (`0x146F` and `0x1471` are free
again: with it they were Lan's HP's links', until its ways became one
ROUTE screen); `0x1472` that the
courier has been heard, which his words set and which sends his burst
off, piece 2; `0x146B` that this visit's order was
made at AsterLand's counter, piece 6, and `0x14F4` that its list can order
nothing (no chip it lists held with stock left), which the director keeps
in AsterLand and the clerk's script asks before his screen; `0x147A` that a Glitch layer's
copy was deleted and `0x147B` that its pick gave its chip ([the Glitch
layer](../../game/glitch-layer.md)); taken too, each named where its code defines it: `0x1458` (`BLOCK_PRESENT_FLAG`, `blockers.h`), `0x1465`, `0x1466`, `0x146D`, `0x147E` and `0x147F` (`LAYER_PCODE_FLAG`, `LAYER_NUMBER_SEALED_FLAG`, `LAYER_DARK_TAKEN_FLAG`, `LAYER_SERVER_WON_FLAG`, `LAYER_SERVER_TAKEN_FLAG`, `layer_objs.h`), `0x1467`-`0x1469` and `0x147C` (`REWARD_KIND_FLAG`, `REWARD_PICK_FLAG`, `reward_pick.h`), `0x1477`-`0x1479` (the Virus Battler's, `battler.h`), `0x147D` (`LAB_OPEN_FLAG`, `lab_keeper.h`), `0x14A5`-`0x14AE` (Trade Central's board and an offer answered for each of seven peers, `trade_central.c`), `0x14DA` (`LOOKS_SOLD_FLAG`, `order_looks.h`), `0x14DE` (`SPAR_OPEN_FLAG`, `spar.c`), `0x14E3` (`LANHP_ARCHIVE_GONE_FLAG`, `lanhp.h`), `0x14E8` and `0x14E9` ([a cornered Navi](../../game/last-one-back.md#this-isnt-practice) freed and GutsMan's chip taken: `LAYER_RESCUE_WON_FLAG`, `LAYER_RESCUE_PAID_FLAG`, `layer_objs.h`), `0x14E4`-`0x14E7` ([a friend's job](../../game/friend-duties/four-jobs.md) on this layer, `layer_objs.h`: two of the job's own, `LAYER_DUTY_FLAG`, then `LAYER_DUTY_KEPT_FLAG`, MegaMan left the thanks with them, and `LAYER_DUTY_SHORT_FLAG`, it fell short; the two of the cornered Navi then say that it's over and that nothing is left here), `0x14EA` (heard the introduction or report: `ARCHIVE_HEARD_FLAG`, `archive_screen.h`), and on a layer AsterLand's `0x14F4` (`LAYER_VOICE_FACE_FLAG`, `layer_objs.h`: the face in the box is [the voice](../../game/both-of-them.md#the-voice)'s, as `0x147B` says on such a layer that it's the other MegaMan's); `0x1473` the Yes of the Net
Square's gate's questions and `0x1474`-`0x1476` its keeper's options,
the official Square, another server and the name, piece 11, which the
director clears as each visit home begins). In the Net Square itself,
whose RAM is thrown away on the way home, `0x1480`-`0x14D0` are its own:
the phrases and emotes asked for (`0x1480`-`0x148D`, and emotes 6-11's
`0x14CA`-`0x14CF`, issue #176), the channel
keeper's next and last (`0x148E`, `0x148F`), a peer's wave, mute and
block (`0x1490`-`0x1492`), the way home (`0x1493`), Trade Central's
options and the Navi picked (`0x1494`-`0x149F`), a NetBattle asked for
and the Yes to one (`0x14A0`, `0x14A1`), the folder a NetBattle carries
(`0x14A2`-`0x14A4`), the greeter's dive into the week's net (`0x14AF`;
with the way home's `0x1493` set beside it, the unfinished dive begun
again; issue #127), the spare picked from the clerk's chat-box list
(`0x14B0`-`0x14C3`), and the referee's Yes to watching a NetBattle from
the stands (`0x14C4`, issue #128), L's Look around (`0x14C5`), a team
asked for, its Yes and its order or a team challenge's format (`0x14C6`-`0x14C9`), and L's quiet
(`0x14D0`, issue #176);
[Online: the Net Square](../../online/overview.md). Its life
(`square_life.c`: the walkers, the log-in beam, the cheer, the greeter's
and the referee's words) takes none. In Lan's house, which never meets the
Square's RAM, `0x1480` and `0x1481` are A at [his
mother](../../world/home/mom.md) and at his father (`MOM_FLAG`,
`DAD_FLAG`, `mom.h`), cleared as the director reads them.
CONTINUE loads the state and enters the map again, so the game reloads it
from the current build's tables.

It also starts conversations of its own (`talk.c`): Lan and MegaMan on
arriving somewhere new (the first layer, the Undernet and the Graveyard,
the Nest, a side layer, a net rebuilt after the Nest), Chaud's call after
the Secret Area's guardian, and MegaMan's word on where they are when L is
pressed on the map (in battle L still opens the Custom screen). Each is
built into the talk slot and run by the game's chat box
(`BN6_CHAT_RUN_SCRIPT`), once the area card has gone and no guardian scene
is playing; the player's keys only page it until the box closes. In the
town the first conversation is the town's own (its text archive, Dad's
call on the very first run).
