---
type: Design
title: "The NaviCust"
description: "The NaviCust as a run's second build axis: fit it or force it, the board grown by ExpMemry at acts 2 and 4, guardian drafts from 42 of BN6's 46 programs and BN5's SoulT+1 while the run holds a Soul, the seven that work on the net (OilBody, Fish, Battery, Jungle, Millions, Humor, Poem), readable bugs, and what is built (`src/layer/navicust.c`)."
tags: [game, navicust]
generated: { by: claude-code/claude-opus-5-5, at: 2026-11-30T19:08:00Z }
---

# The NaviCust

The design that makes BN6's Navi Customizer a run's second build axis
beside the folder, reasoned with the game-design skill
(`.claude/skills/game-design`) from BN6's own rules. The facts about BN6
come from the bn6f disassembly and the Gregar ROM (offsets at the end);
what is built is in [Status](#status).

## Where it stands

Every run plays on BN6's starting 4x4 board with a four-cell command line
on its third row, and never grows: the engine boots a new game and never
gives an ExpMemry. A run meets programs in two places: one of three gifts
on layer 1, and the NaviCust vendor on an act's middle layer in 60% of
acts, with up to four of the 12 programs BN6's shops sell, for zenny. 34 of
BN6's 46 programs never appear.

The playtester in fifteen sessions never had more than one program
installed and never saw a bug. He called one purchase (SuperArmor, 1200 of
his 1330 zenny) a real trade-off, and left 1900 zenny unspent beside an
HP+400 he could not afford. Programs compete with chips and HPMemory for
the one currency, and lose.

Read with the skill's smell catalog:

- **Flat budget.** A 4x4 board holds two or three programs; a run holds
  one. The budget never bites, so the packing puzzle, the command line
  and the colours never come up.
- **Hollow loop.** A program feeds nothing larger: no build forms from
  one piece, and nothing in a run asks for one.
- **Lying signifier.** The vendor sells Reflect, ChpShufl and GigFldr1,
  which cannot sit on a 4x4 board without a bug, and says nothing.
- **Dead options.** Humor and Poem answer the L button, which the engine
  takes; OilBody, Fish, Battery and Jungle steer an encounter roll the
  engine replaces; Rush, Beat and Tango act only in VS battles; Millions
  would hang the game on the engine's Mystery Data. (All but Rush, Beat
  and Tango work in a run since 23 December 2026: 12, below.)

## The experience

The target, from the experience down (MDA): **by the third act, the board
tells the story of the run.** "This is the run where MegaMan never flinched
and threw seven chips a turn", in pieces the player chose, fitted and
sometimes forced. The kinds of fun: Expression first (the build is mine),
Challenge (the packing puzzle and the bugs I chose), Discovery (programs I
have never had).

## The dialectic: fit it, or force it

The game already restates one tension: extra power at a price the player
sees and chooses. A Server challenge fights a harder battle for a better
chip; the dark flame into the Undernet trades safety for better Mystery
Data. BN6's NaviCust has the same tension in its own rules: a program that
fits cleanly costs space; one forced in (off the board's edge, touching
its colour, a fifth colour) runs with a bug. That is the cost-to-exceed-
budget pattern, and BN6 is the catalog's own example of it. The rework
keeps every one of BN6's rules and gives the player enough programs, and a
reason, to meet them.

## The loop stack

| Loop | Where the NaviCust sits |
| --- | --- |
| Battle (seconds) | What the board gives: a buster that matters, seven chips a turn, a shield on B+Left, no flinching, standing over holes |
| Layer (minutes) | Bugs at work: an HP bug in every battle, BugFrags paid for fighting bugged |
| Act (half an hour) | The act card names the guardian; the board is prepared for it, as the folder is with the dealer's answer |
| Run (hours) | The board grows twice and fills; its shape is the run's identity |
| Meta (runs) | Programs found in a run join the pool of later runs |

## The rework

### 1. The board is the budget, and it grows

A run starts on BN6's 4x4 board. The guardians of acts 2 and 4 each give
an ExpMemry, BN6's own key item (0x71): the board grows to 5 wide by 4
tall, then 5x5, and the command line to five cells. Growth at known
milestones gives the budget a rhythm: a cramped first two acts where
every block is a choice, room to build in the middle, and a full 5x5 for
the Undernet and the Graveyard. (The skill: a budget that never expands
feels punishing; one too generous stops biting. BN6 itself stops at 5x5.)

### 2. Programs come at the moments that matter

- **The guardian's draft.** Every Guardian Data adds a choice of three
  programs or none (card-draft-with-skip), but the run's last: nothing is
  left to run with (a playtester took HP+50 after the final fight, and was
  told on the way out to place it). The three are of three builds, from
  the act's tiers, so the choice is a direction, and a build the board has
  begun is among them three times in five. The Field build's leans to the
  floor ahead (below). "None" pays BugFrags, so a thin, clean board is a
  real choice.
- **The layer-1 gift** keeps its program option: one that changes how a
  first act plays at once (SuperArmor, Custom1, Attack+1, Charge+1), in
  one of the colours the ROM's program records give it. MegFldr1 left
  it: room for a Mega chip beside a starting folder was no choice.
- **Blue Mystery Data**, as BN6 hides programs: one on each of the
  Undernet's layers, and one on the table of a Server's prize, where the
  run already takes a risk (both below).

About twelve program choices a cycle against a board that holds three to
six: the budget bites.

**What the Undernet hides** (23 December 2026, `src/layer/layer_programs.c`).
Every layer of the Undernet, the act's three and the one behind a dark
warp, holds one program in a blue Mystery Data. BN6 hides 24 of its own
that way, and 3 in purple ones.

- **In place of a find, not beside it.** It lies in the least of the
  layer's blue data, never the far detour's, the RegUp's, the Spin's or the
  rare find's, and only where blue data are left for the layer's other key
  items. An Undernet act gives three programs for about 2 chips and 1,300
  zenny (`build.py economy`: 16.8 chips to 14.9, 7,139 zenny to 5,807): the
  folder's finds for the board's, and no gift on top.
- **It fits** beside what MegaMan had as the layer was made, as a draft's
  does, and adds something to it. Where nothing would, the data keeps its
  own find. SoulT+1 may lie there while the run holds a Soul (11).
- **Nothing says which data.** It is a find like any other, in BN6's own box.

**A Server's fourth choice** (23 December 2026). A won Server's pick has a
program under its three chips, one of the four to take, named before the
battle as they are. It is of the tier two layers deeper, as the chips are,
fits the board, and is none the layer's vendor sells, who asks BugFrags
alone for his. No chip makes room for it: a chip goes to the Pack, which
has no slot to fill, and a program to the board, which has, so the pick
asks what the run is short of. About 0.2 Servers stand in act 1, 0.5 in acts 2
and 3 and 0.7 in acts 4 to 6.

**The floor ahead** (23 December 2026, `src/core/floors.c`). The draft's
Field program is, one time in two, the shoe the next area's battles ask
for: AirShoes where more than a quarter of them have holes on MegaMan's
side, FlotShoe where more than a quarter have poison, ice, conveyors or
BN5's lava there. The more wanted comes first, the other where the first
is held or doesn't fit. Both are of the middle tier, so it begins with act
3's guardian.

- **The question** is the act card's, what waits there, and the board can
  answer it as the folder does with the dealer's chip.
- **One time in two:** the Undernet asks for FlotShoe in every run. Always,
  and the draft before it would never hold Collect, AutoHeal or a lure.
- **Nothing says why.** A player of BN6 knows the Undernet's floor.
- **The guardian has no answer here.** The first plan had SuprArmr against
  one who flinches MegaMan and Shield or Reflect against one who shoots.
  Nearly any Navi's hit flinches him and most can be shielded (BN6's rule,
  not counted guardian by guardian), so the three would come before each,
  and the Net Dealer's first chip answers the guardian already.
- **How the floors are read:** the area the run has planned for the next
  act, in the look it draws. Half of a layer's battles are the area's own
  records, by their weight, and half the act's beats, on any of its
  battlefields alike. `build.py pacing` prints the estimate beside the
  battles as the engine fights them (The floors a program answers): of a
  hundred for FlotShoe 47 and 24 in BN6's Undernet, 63 and 43 in BN5's.
- **What it comes to in the first cycle:** before act 4 AirShoes for the Sky
  Area, the SciLab Area and Mr. Weather's comp, both shoes for CopyBot's
  comp, neither for ACDC HP; then FlotShoe for the Undernet and the
  Graveyard, and AirShoes for the Nest.

### 3. BugFrags are the NaviCust's currency

Every currency is a verb (the skill). Zenny buys chips, HPMemory and
SubChips from the Net Dealer. BugFrags buy programs and their compression
from the NaviCust vendor, as BN6's own BugFrag shop sold programs. The two
stop competing: a player saving for the guardian's answer chip no longer
walks past every program.

BugFrags come from green Mystery Data (as now), from skipping a draft, and
from **fighting bugged**: each battle won with bugs active pays one BugFrag
per bug level, five at most. A light bug the player chose is an income; a
heavy one is a gamble. This pays risk in resources, not only in survival (the skill's
move from Expedition 33's parry).

### 4. The vendor becomes a workshop

The NaviCust vendor stands on every act's middle layer. He sells three or
four programs of the act's tier for BugFrags, and **compresses** a program
the player owns: BN6's compression code, entered for him, gives it its
compressed shape for good (fusion-economy: the same power in fewer
blocks). He says what fits.

The compression (23 December 2026, `src/director/workshop.c`): "I compress
them,too!" asks Programs or Compression while MegaMan has a program with
blocks to lose, and opens his shop at once while he has none. His
workbench is the [reward pick's page](reward-pick.md#the-workshop).

- **What he offers:** each program MegaMan has whose code the profile
  doesn't know, the most blocks first. A program whose code is known comes
  compressed from the run's start (9), so there is nothing left to sell.
- **The price is 3 BugFrags a block:** 3 to 9, beside a program's 6 to 23.
  One currency then asks the board's own question, another program or
  room for one held. It is flat, as the code it teaches is worth the same
  in every act.
- **Paid once, for good.** The code becomes the profile's, as one entered
  by hand does (9), and MegaMan says so in the same words. That is
  knowledge and no power: the codes are public, and ten buttons enter one
  for nothing.
- **What fits then** is the information box's: "Makes it fit the board."
  for a program off the board, "Makes room for Custom2." where another
  one waits for the blocks. Where nothing waits, it says what the program
  does.
- **On the board** the program loses its blocks where it stands, with no
  trip to the PET. BN6 itself keeps a placed program's old shape until it
  is picked up. A program part whose blocks on the command line are the
  ones that go would then bug, so it moves to the nearest place on the
  line that breaks no rule: SuprArmr standing on the line with its lowest
  row goes a row down. A program the player had forced off the line stays
  where he put it (`navicust_shrink`).

### 5. Bugs are a price the player can read

BN6's rules stay whole: a program part off the command line does nothing
and bugs; a plus part on it works and bugs; same colours touching bug both;
five colours or six bug at random at battle start; a block past the
board's edge bugs. What changes is that the player sees the price the
moment it lands: after the NaviCust runs, MegaMan names each active bug and
what it does in plain words ("An HP bug: I'll lose HP slowly in battle,
faster each time I'm hit"), then which program broke which rule, read
from the game's own board ("HP+100 is a plus part on the command line:
plus parts go anywhere else"). L's briefing and the SELECT map say nothing
of the bugs: the note at the RUN and MegaMan's word as the map is back do,
and the voice sweep keeps L short. A bug the player cannot read is a
punishment; one they can read is a decision.

BugStop, which cancels every bug, is the overcharm of this board: eight
blocks (six compressed) that let a player pack the rest past its edge. It
comes late and rarely.

### 6. The pool, and the builds it makes

The pool holds 42 of BN6's 46 programs, by tier (the act they can appear
from), and leaves out four: Rush, Beat and Tango, which act in a NetBattle
alone, and SneakRun, which judges
BN6's rolled battle before the engine's takes its place and would call off
a layer's every battle, the battle floor's owed one too ([BN6 Gregar's own
gaps](../multirom/bn6-gaps.md), NaviCust programs: the owner's call). Four builds come out of BN6's own
programs, each needing more space than a 4x4 board has:

| Build | Programs | It changes |
| --- | --- | --- |
| Buster | Attack+1, Speed+1, Charge+1, BustPack, AttckMAX, SpeedMAX, ChargMAX | The buster between chips, and a charge shot worth holding |
| Hand | Custom1, Custom2, MegFldr1, MegFldr2, GigFldr1, FldrPak1, FldrPak2, ChpShufl, NumbrOpn | More chips a turn, more Megas and a Giga in the folder, a hand of ten |
| Guard | SuprArmr, FstBarr, Shield, Reflect, AntiDmg, UnderSht, BodyPack | Defense verbs on B+Left, no flinching, a barrier, surviving a lethal hit |
| Field | FlotShoe, AirShoes, AutoHeal, SlipRunr, Collect, BugStop, and the net's seven (12): OilBody, Fish, Battery, Jungle, Millions, Humor, Poem | The panels, the map, what is met and dropped there, the bugs |

HP+50 to HP+500 stay plus parts of every build, held to the early tiers
(+50 to +200 in the first cycle) so they do not outgrow the HPMemory the
guardians give: more HP is magnitude, and the skill's treadmill smell.

Tiers: acts 1 and 2 draw the small programs (Attack+1, Speed+1, Charge+1,
HP+50, HP+100, UnderSht, FstBarr, Shield, SlipRunr, Custom1, MegFldr1,
SuprArmr, the net's seven); acts 3 and 4 add the middle ones (Reflect, AntiDmg, FlotShoe,
AirShoes, AutoHeal, HP+200, Collect, FldrPak1, BustPack, MegFldr2,
ChargMAX, SpeedMAX); from act 5 the large ones (Custom2, GigFldr1,
AttckMAX, BodyPack, FldrPak2, ChpShufl, BugStop, NumbrOpn, HP+300 and up
in later cycles).

NumbrOpn (11 November 2026) is the Hand build's all-in: the Custom
screen's hand of ten chips (BN6's own check, `BN6_NUMBROPN_CHECK`;
`ncp_numbropn` and its control PASS), for a 5x5 block of cells, the whole
of the act 4 guardian's board. The dialectic is the board's budget, a
wider hand against everything else it could hold; the pattern costed
power, its cost every other program. A draft offers it only where it fits
beside what MegaMan holds, so a run that skipped its drafts for BugFrags
meets it; once found, the vendor sells it in later runs (7), a purchase
made knowingly. Beside it Custom1 and Custom2 add nothing (BN6 sets the
hand to ten, not ten and more), so a draft no longer offers them while it
is held.

### 7. Programs found join later runs

Meta-progression unlocks variety, not power. A run starts from the twelve
shop programs and the tutorial's three; any other program a run finds (a
draft, blue Mystery Data) and installs is remembered in the profile and can
be offered in later runs. The first BugStop found in the Undernet is a
story; afterwards it is an option.

Built: the profile keeps a bit per program MegaMan has run with (on the
board, or in the PET where it fits the board), read at every checkpoint and
at the run's end. A NaviCust vendor lists two of them first, shuffled (but
those MegaMan has now), when
the act's tier (6) may offer them, at the price the others have (a quarter
of the game's shop price, or of its tier's where the shops don't sell it),
and his greeting names them: "I hear MegaMan's used Collect and AutoHeal
before. I brought them along!" BN6's own picks fill the rest of his four,
a program once whatever its colour.

### 8. The Spins, found in the net

A program turns on the board with L and R only where its colour's Spin is
held (BN6's key items 0x50-0x55: bn6f `sub_8136364` checks 0x4F + the
program record's colour). A run finds at most one, a colour the profile
lacks, in a blue Mystery Data on a layer of 4-8, and keeps it for good
([The meta layer](meta/overview.md)). The drafts and the vendor's fitting pack each program
turned only where its colour's Spin is held (`navicust_set_spins`).

### 9. Compression codes, kept once entered and applied

BN6's compression code, ten buttons on the NaviCust screen with RIGHT held
on a program, sets the compressed-shape flags of its four colours; a run
starts from a fresh game, its flags clear, and a player looked every code
up again each run (issue #50). The first time a code is entered in any run
the profile keeps it, and Dad's Compression mail lists it; from the next
run on, the program is compressed as the run begins (`codes_bring`, the
flags set as BN6's code input sets them), and the code entered again
undoes it for that run, as in BN6. A compressed shape is always a part of
the full one, so this deletes no decision ([The meta layer](meta/overview.md)); nothing names
or applies a code not yet entered. The vendor enters one for BugFrags (4).
MegaMan's fit checks read the shape the flags choose (issue #54), and the
drafts fit each program by the shape the run gives it: compressed where
the profile knows its code (`navicust_set_codes`, 23 December 2026). They
fitted the full ones before, so a compressed board was offered less than
it held.

### 10. What is held, beside the draft

A player picked UnderSht from a guardian's draft "when I already had it a
few too many times", and asked to see the current setup first, or a
count beside each program. A second UnderSht is a dead option: BN6 sets
UnderSht's flag once, and a copy sets it again to no gain. A draft of
three that holds one is a draft of two (card-draft-with-skip: each of
the three must be worth the slot), and a menu that offers it without a
word is a lying signifier.

What BN6 does with a second copy, verified in bn6f's compile
(`applyNavicustPrograms_813C684`, which calls each placed program's own
`navicust_NCP_*` function, and the program records read from the ROM):

| Programs | A second copy |
| --- | --- |
| SuprArmr, FstBarr, Shield, Reflect, AntiDmg, FlotShoe, AirShoes, UnderSht, ChpShufl, Collect, SlipRunr, AutoHeal, BodyPack, BugStop | Nothing: each sets a flag or a value. BodyPack sets SuprArmr's, FlotShoe's, AirShoes' and UnderSht's |
| AttckMAX, SpeedMAX, ChargMAX | Nothing: each sets its Buster stat to 4, the cap its +1 adds up to |
| Custom1, Custom2 | Adds one or two chips a turn (the stat capped at 8) |
| MegFldr1, MegFldr2, GigFldr1 | Adds one or two Mega chips, or a Giga (each stat capped at 10) |
| FldrPak1, FldrPak2 | Adds as Custom and MegFldr together |
| Attack+1, Speed+1, Charge+1, BustPack | Adds one (BustPack three to each; each stat capped at 4) |
| HP+50 to HP+500 | Adds its HP, with no cap |
| OilBody, Fish, Battery, Jungle, Millions, Humor, Poem | Nothing: each sets a byte |

Programs of one category in their record's first byte run once from the
command line, the rightmost: Shield, Reflect and AntiDmg share one (2),
the four elements' another (3), Humor and Poem theirs (4), ChpShufl and
NumbrOpn theirs (5); SuprArmr has its own (1).

So the draft offers no program that would add nothing to the programs
held (`navicust_adds_nothing`): not one whose effect is set and already
held, not SuprArmr or UnderSht beside BodyPack, not a +1 beside its MAX.
Another program of the build takes its place. Shield beside Reflect is
still offered: it replaces, which is the player's call. A program that
adds shows the copies held beside its colour ("HP+50 (white) Held 1"),
read from the board as the layer was made (`run.programs`: those on it,
and those in the PET that fit beside them). The widest row,
"FldrPak1 (yellow) Held 1", fits BN6's choice box.

A look at the NaviCust from the offer, through BN6's own screen, was
weighed and left: the PET's sub-screen opened from a chat mid-choice,
and the choice taken up again after it, is a larger hook than the
question needs, and with the dead options gone and the count beside the
rest the box answers what the look would have.

### 11. The older Net's program: SoulT+1

BN5 has seven programs BN6 lacks; six are cut with their reasons
([What is missing](../multirom/gaps.md), NaviCust programs) and one is
built: SoulT+1, a plus part of four cells in white, pink or yellow, which
gives a Soul one more turn (three to four). It is BN6's program 48 where
BN5's ROM is read ([The NaviCust's addresses](../rom/navicust.md), Program
48), and no program at all without it. Reasoned with the game-design
skill (10 November 2026):

- **The dialectic** is the board's own, fit it or force it, met by the
  meta layer's, what you bring against what you find: the Soul is found
  ([Souls](meta/souls.md)), and the board brought decides how long it
  stays. Four cells are a quarter of the starting board for one turn.
- **The loop layers:** the battle (the fourth turn of a Soul: its
  abilities, its charge shot, the chips its kind boosts) and the run (the
  board says "this run leans on its Soul"). None reaches the meta loop
  but the profile's memory of programs found (7), which is variety.
- **The patterns:** loadout as budget (cells for turns), costed power
  (each unison still gives up a chip and comes once a battle),
  card-draft-with-skip (it takes one of the draft's three places).
- **No dead option.** A SoulT+1 with no Soul does nothing, and a menu that
  offers it is a lying signifier, as the pool leaves out Rush.
  So it is in the pool only while the run holds a Soul as the layer is
  made, or the layer's guardian gives one. The layer-1 gift never has it,
  nor BN6's own shop lists. By the run's form ([MegaMan's forms](meta/forms.md)):
  - **CROSS** holds no Soul and is given none, so SoulT+1 is never in its
    pool, not even after BN5's or BN4's Navis, who pay a Cross there
    (BN5's ToadMan's draft once listed it beside his SpoutCross).
  - **SOUL BN5 and SOUL BN4**: the Souls held are the form's own
    (`forms_held_layer`, as the layer was made), and the guardian who
    gives one is any whose data pays a Soul the run lacks
    (`forms_pay`), BN6's Navis and the other game's included; the
    Cybeast and Bass pay none. A SOUL BN4 run's Souls count as BN5's do:
    BN4's Souls unite in the Souls' engine BN5's ROM builds and take the
    same turn more ([MegaMan's forms](meta/forms.md), BeastOut only in CROSS).
  - **A run of before the forms** (the mix) keeps the rule it was played
    by: BN5's Souls held, or a guardian of Team Colonel's or Team
    ProtoMan's whose Soul it lacks.
- **Where it comes from: the Soul's own guardian.** A guardian of the
  older Net who gives a Soul the run has none of puts SoulT+1 among his
  draft's three, where it fits the board and is not held, in the place of
  its build's pick (the Hand's: the Soul is paid for from the hand). The
  moment the Soul arrives is the moment the question is real: a turn more
  of it, or one of the two beside it, or the BugFrags. After that, while
  the run holds a Soul and no SoulT+1, any guardian's draft may roll it
  as a Hand program of the first tier, and the workshop's vendor lists it
  among the programs MegaMan has had in earlier runs (7), at the first
  tier's price (7 BugFrags, 2 more an act).
- **One copy.** BN5 lets copies add up, to six; a battle seldom outlasts
  four turns of a Soul, so a second copy is a dead option here and is
  not offered beside the one held (`navicust_adds_nothing`). A player who
  finds two by other means gets BN6's own sum.
- **What it costs the game.** Nothing carries across runs: the program is
  the run's, as every program. It has no compression code, as BN5's
  record gives it one shape.
- **Souls only** (the owner's call, 10 November 2026: "Souls only"). The
  extra turn is a Soul's alone, as the program's is in BN5, and a Beast
  Out lasts its three turns with SoulT+1 on the board. BN6 needs no hook
  for it: it times a Beast Out by a counter of its own (battle NaviStats
  +0x21), and its one read of the byte SoulT+1 sets (`0x0802A118`) fills
  a turns field of the Cross record that no code of Gregar's reads. The
  first write-up of this section said a Beast Out would last four turns;
  that was read off a header's comment and never run, and it was wrong:
  run, a Beast Out ends on the same frame with the program placed as
  without (`beast_out` and `beast_soult`, [The differential](../devtools/differential.md),
  A program on each game's NaviCust).

Built (10 November 2026): `src/emu/xncp.c` (the program in BN6's tables),
`src/core/xprograms.c` (BN5's record, name and lines), `navicust.c`'s pool
entry behind `navicust_set_soul`, which `director_board.c`'s `soult_sync`
sets as each layer is made, by the run's form, from the Souls held then
(`forms_held_layer`, the same on a CONTINUE's rebuild) and what the layer's
guardian pays (`forms_pay`); `tests/scenarios/forms.py` reads the draft of
each form's course. MegaMan's word for
it: "SoulT+1: a Soul stays one more turn." Proved in both games by each
game's own compile and battle (`build.py xdiff soul_soult`).

### 12. The programs that work on the net

Seven of BN6's programs change the net and no battle, and the first pool
left them out, as the engine had taken their places: L was MegaMan's
briefing, a layer's battles the engine's, its Mystery Data of one content
each. On 23 December 2026 a player who had been after Humor for its
emotion bug read here that no run had it. The owner: "not yet", and then
the NaviCust "to its fullest potential". All seven are Field programs of
the first tier now, and each does in a run what BN6 wrote it to do
([The NaviCust's addresses](../rom/navicust.md), The net's programs;
`src/director/director_programs.c`):

| Program | In a run |
| --- | --- |
| OilBody (fire), Fish (aqua), Battery (elec), Jungle (wood) | BN6's roll keeps those of the area's battles that hold a virus of the element, where one does. So do a layer's: the area's own that hold one inside the act's band, and beside the act's signature one of the element in [its beat](progression/encounter-groups.md#a-programs-lure) |
| Millions | Every green Mystery Data on the layer is zenny, as BN6 takes its zenny entry; taken off the board, those left hold their own again |
| Humor, Poem | L, once MegaMan's briefing was heard on the layer: one of BN6's own jokes or poems, read from the player's ROM, the area's six in turn, the arrow's way with it. While the arrow stands (ten seconds) L is the briefing again |

Reasoned with the game-design skill:

- **The dialectic** is the board's, fit it or force it, and with a lure
  the meta layer's too, what you bring against what you find. Five cells
  (four compressed) say what the act's battles will hold: an elec folder's
  targets, a family's chips, or fewer of a kind the folder can't answer.
- **The loop layers:** the layer (its battles, its data) and the act (the
  folder and the board prepared for one element). A battle is untouched.
- **Variety, not power.** A lured battle is one of the same records at the
  same versions, inside the same band and caps (`build.py pacing`, The
  elements' programs: none past it). No battle is added and no drop is
  raised. Millions moves the green data's chips, BugFrags and SubChips into
  zenny: a trade, not a sum.
- **The signature stays** ([Encounter groups](progression/encounter-groups.md),
  the owner's call: "The signature family pays"). A lured beat keeps the
  family the act card named and pays from its row; the element stands
  beside it.
- **What is not lured:** a Server's challenge, a duel, a dark layer's
  board, a Glitch layer's mixed battles, a story echo's, and a personal
  dive's battles, which are the same for everyone: its drafts leave the
  four out (`navicust_set_lures`).
- **Not six places of one draft.** The four elements are one program in
  four colours to a draft, Humor and Poem one in two, so each pair or four
  counts as one candidate of its build (`deal`): act 1's Field build
  chooses among four, from act 3 among eight.
- **Humor and Poem give no power**, and need not: they are BN6's joke, the
  cheapest Expression on the board. Their use to a build is their bug.
- **MegaMan's briefing comes first**, on every layer: L is how a run asks
  where to go, and a joke in its place would take that away.

What a forced one brings, BN6's own bugs, which no program of the pool but
Collect had brought:

| Bug | From | What BN6 does |
| --- | --- | --- |
| Emotion | Humor, Poem | Each second of a fight his emotion is drawn anew, of sixteen: worried 8, calm 6, angry 1, Full Synchro 1, and never the one he is in |
| Encounter | OilBody, Fish, Battery, Jungle | The next battle is met sooner: the odds begin at 0x80 walked, where no layer's map has any before 0x140, and are higher at every step after |
| Reward | Millions, Collect | RESULT pays zenny where it would pay a chip |

The emotion bug is the one a player may want: two of its sixteen are
emotions a fight has to earn otherwise. All three pay BugFrags as every
bug does (3).

How often a battle holds the element, without its program and with it, the
four elements and the act's areas together. Measured over 40 runs an area;
`build.py pacing` prints the same table over 12, so its figures wander by a
few points:

| Act | The area's own battles | The act's beat |
| --- | --- | --- |
| 1 | 8 > 25% | 0 > 0% |
| 2 | 16 > 41% | 17 > 70% |
| 3 | 15 > 53% | 23 > 91% |
| 4 | 15 > 56% | 21 > 70% |
| 5 | 23 > 83% | 27 > 79% |
| 6 | 18 > 58% | 21 > 82% |
| 7 | 36 > 75% | 31 > 100% |

An area that has a virus of the element in the band brings it every time;
one that has none is as it was, as in BN6, so in act 1, whose beats' eased
limits leave no family of an element, a lure works in some areas alone.
The first draft comes with act 1's guardian.

**Rush, Beat and Tango** stay out: each reads the link battle's flag and
acts in a NetBattle alone, once. Their place would be the Arena
([What the Arena has not yet done](../online/arena/not-yet.md)), not a
run's draft. **SneakRun** stays the owner's call (6).

## Teaching it

Introduce, develop, twist, test (the skill's onboarding shape), each at
the moment it is needed:

1. **Introduce:** the layer-1 gift, and MegaMan saying where the NaviCust
   is in the PET.
2. **Develop:** act 1's guardian draft: a second program, and the 4x4
   board starts to ask where things go.
3. **Twist:** the first program that only fits with a bug; the vendor or
   the draft says so, and after the run MegaMan names the bug, and the
   first bugged win pays BugFrags.
4. **Test:** the grown board, the large programs, BugStop.

## What could go wrong

- **Complexity over depth.** BN6's NaviCust has many rules. The rework
  adds no rule to them; it adds supply, a currency and legibility.
- **A dominant build.** UnderSht (two blocks, survive a lethal hit) and
  SuperArmor are strong in any build; HP+ programs scale past everything
  if left in late tiers. Watch the playtests and the pick rates; the
  tiers are the lever.
- **Bugs as a trap.** If fighting bugged pays too little nobody forces a
  program; too much and every board is bugged. One BugFrag per bug level
  a battle is a start.
- **Menus.** Installing takes BN6's PET menus (the playtester: about seven
  calls). That friction is the puzzle's own, and stays.

## Measuring it

- The playtester's reports: does he build, does he force a program, does
  he read the bug line, does he skip a draft.
- `build.py pacing`: programs offered per act, BugFrag income against the
  vendor's prices.
- The run log: the board at each guardian.

## BN6's facts it uses

| What | Where (Gregar) |
| --- | --- |
| Program records, 16 bytes per colour variant (category, part or plus, colour, bug type, shape and compressed shape) | ROM 0x13B22C |
| Board maps for 0, 1 and 2 ExpMemry (4x4, 5x4, 5x5) | ROM 0x13CFCC, 0x13D0AD, 0x13D18E |
| Compression codes, ten bytes a program (0 L, 2 R, 4 A, 6 B; 0xFF none) | ROM 0x13D302 |
| Programs owned (KeyItems 0x90 + variant, cap 9) | RAM 0x020031C4 |
| The board (7x7) and the placed programs (49 x 8 bytes) | RAM 0x0200414C, 0x02004190 |
| Bug counts, one per type | RAM 0x0200431C |
| The counts rewritten: each reload of MegaMan's stats zeroes them and counts again, as a sub-screen such as a Chip Trader's opens and closes, over a frame boundary at times; with BugStop (MegaMan's stat +0x1F) they stay zero | bn6f applyNaviStatsMaybe_813C458, sub_813CBCC, sub_813C490 |
| NaviCust results (MegaMan's stats) | RAM 0x020047CC |
| Compressed shape flags | event flags 0x2660 + program variant |
| Give a program | text command `EF 1B program amount colour` |

A program is given with the game's own command; writing the counts in RAM
reads as none (the game checks each against a mirror). The details and how
each was found go into `docs/rom/` as the parts are built.

## Status

Built (`src/layer/navicust.c`, the Guardian Data script in
`src/layer/scripts.c`, the bug watch in `src/director/director_board.c`):

- The pool of 42 programs with their tiers and builds, and MegaMan's
  words for each.
- A draft offers only programs that fit beside those on MegaMan's board
  (read as each layer is made, kept with the run), on the board its
  Guardian Data leaves, each in a colour that fits too: a playtester's
  draft offered SuprArmr, which could not share the 4x4 board with the
  gift's Custom1. The packing (`navicust_pack`) turns each program as L
  and R do and allows no bug. A program left off because it cannot fit is
  named once a board size ("won't fit ... until the board grows"), not on
  every layer.
- The guardian's draft on every normal layer's guardian: three programs
  of three builds, or B for BugFrags (10, and 5 more an act), in one box
  and the menu, each program's colour beside its name (6 October 2026:
  a box a program said what BN6's programs do, which its players know,
  and the owner found the reward's words far too many). The ask says to
  install one ("Program data! Let's install one! Or B for 10
  BugFrags!"); after the pick BN6's own "MegaMan got:" box alone, a
  program that fits only once one moves left to BN6's NaviCust to show
  (the main path's words cut, [the sweep](../voice/sweep/main-path.md)).
- ExpMemry at the act 2 and act 4 guardians: the board grows to 5x4, then
  5x5 (checked on the NaviCust screen).
- The bug note: at the RUN itself, the PET still open, a red note over the
  screen names the bug's cause for five seconds ("A bug! Attack+1 is a
  plus part on the command line: plus parts go anywhere else."): BN6's
  RUN lists errors only and says "RUN complete!" over a bug, which a
  playtester read as clean twice (sessions 60 and 61). It follows the
  counts while the PET's pages are open (main mode 0x28), changed from
  what they were as it opened and held ten frames.
- The bug line: as the map is back, before a step, MegaMan names each bug
  that changed and what it does. BN6's RUN says OK over a part left past
  the board's edge, which does bug; the line is the only place the player
  learns it. It follows the board, not the counts: only a change of the
  programs' places (a RUN) or of the ExpMemry makes him speak, from
  counts that held ten frames, since BN6 rewrites them on its own (the
  row above; a player heard the bug explained after every Chip Trader
  trade, issue #25).

- The draft offers no program that would add nothing to those held, and
  shows the copies held of the rest (10, above).
- Compression codes kept once entered (issue #50): the profile's codebook,
  Dad's Compression mail, and each known program compressed as a run
  begins (23 October 2026); the fit checks read the compressed shapes
  (issue #54).

- The workshop's shop (26 October 2026; core-loop.md's Phase 2): the
  vendor stands on every act's middle layer (60% of acts before) and
  sells in BugFrags on BN6's own shop screen, shop 3's currency made
  BN6's BugFrag shops' in the core's copy (`shop.c` vendor_bugfrags;
  [Scripts and shops](../rom/scripts-and-shops.md)). A program costs a
  fifth of BN6's zenny price in BugFrags, 2 more and 2 more an act (by
  its tier where BN6's shops don't sell it; HP+200 16, 4 more an act):
  6 to 11 in act 1, 8 to 13 in act 2. The BugFrag Trader is folded in as
  the list's last entry, a chip of its pool (BN6's Undernet 2 machine's,
  3 to 5 stars) named and priced where the machine rolls one for 10: 10
  for 3 stars, 5 more a star, 2 more an act. His machine stays where BN6
  puts it, on the Undernet's layers. A battle won with bugs pays a
  BugFrag a bug level, five at most (`director_board.c` bug_pay_battle),
  and MegaMan says so the first time a session ("Lan,look! Our bugs shed
  2 BugFrags!").
- The numbers (`build.py economy`'s BugFrag table, 300 runs): an act's
  Mystery Data bring about 4 to 10 BugFrags, a skipped draft 10, 5 more
  an act, a bug level about 6 an act; the vendor's programs average 8.5
  in act 1, 10.5 in act 2, 15 in act 3 and 23 in act 6, his chip 15 to
  25. The skip at act 1's guardian, with the data on the way, buys any
  of act 2's four programs with BugFrags to spare (about 14 against
  10.5); his chip wants more data or a second skip. The data alone buy
  about half a program an act, a light bug most of one. Act 1's vendor is a
  window most runs can't buy from yet: he shows what BugFrags buy before
  the first draft asks whether to skip.

- The vendor's compression (4, 23 December 2026): `workshop.c` its course,
  `workshop_draw.c` its picture, `src/layer/vendor_words.c` his talk;
  `tests/scenarios/programs_workshop.py` plays it from his talk to BN6's
  NaviCust.
- The board read whole (23 December 2026): BN6 leaves an empty slot in its
  list where a program is taken off, and the readers here stopped at it. A
  player who set two programs and took the first off again heard that the
  second "isn't on our board!", and the fits and the second screen's
  lists went without it ([ROM data](../rom/navicust.md)).

- The programs that work on the net (12, 23 December 2026): OilBody, Fish,
  Battery and Jungle in a layer's own rolls (`loot.h` `loot_lure`),
  Millions on its green Mystery Data, Humor and Poem on L
  (`src/layer/program_talk.c`). The state tells `lure`, `nextelements`,
  `greenzenny`, `lwords`, `ncpbugs` and `emotion`
  ([Scenarios](../devtools/scenarios.md)); `tests/scenarios/programs_net.py`
  plays each from the PET's NaviCust.

- Programs found beside the drafts (2, 23 December 2026): the Undernet's
  and the Server's in `src/layer/layer_programs.c`, the floor ahead in
  `navicust_draft_fitting`, told by `director_board.c`'s `floor_sync`. The
  state tells `dataprogram`; `tests/scenarios/programs_found.py` plays each,
  and FlotShoe on a field of poison.

- The older Net's program (11, 10 November 2026): BN5's SoulT+1 as BN6's
  program 48 where BN5's ROM is read, on BN6's own NaviCust screen (its
  name, its 2 x 2, BN5's three lines; RUN answers OK), in a Soul's
  guardian's draft and, while the run holds a Soul, in the drafts and the
  vendor's list after it. KnightSoul's counter reads 4, 3, 2, 1 with it
  placed, where it read 3, 2, 1; a Beast Out lasts three turns either
  way.

Left to build: nothing of this page. SneakRun waits for the owner's call
(6).
