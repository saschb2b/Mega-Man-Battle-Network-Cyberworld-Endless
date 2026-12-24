---
type: Style Guide
title: "Voice"
description: "Voice guide for every character line, measured from BN6's script: about six words a box, how BN6's people talk, the cast, what reads machine-written, what nobody says, where lines live, checks before committing."
tags: [voice]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T02:37:00Z }
---

# Voice

Every line a character says in Cyberworld Endless is read in BN6's own chat
box, beside BN6's own face for that character. It has to sound like BN6.
A player wrote in October 2026 that our dialogue "sometimes feels like I'm
reading a summary of a regular sentence". They were right: our boxes held too
much, said it flatly, and explained where BN6's people just talk.

This page is the measure for all of it: MegaMan, Lan, Mr.Prog, the shops,
the bystanders, the guardians, Dad, Mom, Chaud, ProtoMan, the townsfolk, the
rumors, the PET's mails and the BBS. Read it before writing or changing any
of them (AGENTS.md points here). Menus, labels, the README and the site
keep their own plain style.

It was made by reading BN6's whole English script: the 916 text files of
the bn6f disassembly ([Sources](../research/sources.md)), about 25,500 boxes, sorted by
speaker and by situation. That script is Capcom's and stays out of this
repository: what follows describes it, and every example line on this page
is ours.

## The numbers

| Speaker | Words a box | "!!" a box | "..." a box | Stutters ("W-what") | Most used openers |
| --- | --- | --- | --- | --- | --- |
| Lan | 6.0 | 0.13 | 0.40 | 1 box in 30 | OK, Yeah, Alright, Ah, Hey, Huh |
| MegaMan | 5.9 | 0.13 | 0.31 | 1 in 70 | Lan, Let's, OK, Yeah, Roger |
| Mr.Prog | 6.6 | 0.17 | 0.32 | rare | (ALL CAPITALS) WELCOME, HELLO |
| Navis (bosses, bystanders) | 6.2 | 0.20 | 0.39 | 1 in 70 | Hey, Hmm, C'mon, Heh |
| Dad | 7.4 | 0.03 | 0.33 | rare | OK, Now, now |
| Mom | 7.2 | 0.04 | 0.38 | never | Lan, Oh, Welcome home |
| Chaud | 6.7 | 0.05 | 0.41 | never | Hmph, Lan |
| **Ours, before this page** | **8.8** | rare | rare | never | facts |

Across the script, a box ends in "!" about 2 times in 5, in "..." 1 time
in 6, in "?" 1 time in 9. Colons, semicolons and parentheses almost never
appear in anyone's mouth (inner thoughts in parentheses are a rare joke).
A comma takes no space after it, everywhere: `Lan,look!`.

## How BN6's people talk

### One beat a box

A box is one breath: a reaction, one fact, or a call to act. Six words is
normal, twelve the most. Two short sentences can share a box when they are
one beat ("Whoa! That's huge!"). More to say means another box; three
boxes is a lot for one person at once.

### Feeling comes first

BN6's people react, then inform. A box very often opens with a sound or a
word of feeling, and the fact follows in the next box or not at all.

- Surprise: "Whoa!", "Huh!?", "What!?", "No way!"
- Joy: "Alright!", "Yeah!", "We did it!!"
- Relief: "Phew...", "Whew!"
- Doubt: "Hmm...", "Um...", "...Huh?"
- Annoyance: "Geez...", "C'mon!", "Hmph."

### Questions

Short, and often bare: "Huh?", "What's that?", "Lan?". A question that
trails off ends in "...?", one asked in shock in "!?", one shouted in
"?!". Characters ask each other things instead of stating them: "Did you
hear that?" before "Something's coming."

### Fright

Fear stammers and stretches: "W-What was that!?", "N-No way...", "L-Lan!",
"Waaaah!!", "Yikes!". It cuts sentences off with "...!" and doubles the
marks. A frightened Navi may squeak a word twice: "Help! Help!".

### Jokes and fooling around

BN6 is funny, and MegaMan is the comedian as often as Lan.

- **MegaMan teases Lan like a brother:** his homework, his grades,
  oversleeping, bedtime, his appetite. He reads awful poems aloud, runs a
  quiz show, and is proud of bad jokes.
- **Lan fires back:** mock outrage ("Cut it out!!"), groans, a bad joke of
  his own, or he just laughs: "Hahaha! Not bad!!"
- **Actions go in asterisks:** \*gulp\*, \*yawn\*, \*sigh\*, \*grin\*,
  \*huff,huff\*. Use them for a moment of body language, rarely.
- **Navis are silly too:** a Mr.Prog plays a car ("VROOM! VROOM!") or a
  dog, a bystander laughs too long, a tough HeelNavi cackles.
- The humor is warm, never mean, never winking at the player.

### Banter

Lan and MegaMan talk in quick turns, one box each: MegaMan notices or
warns, Lan reacts and decides, and both cheer. A battle opens with Lan's
call and MegaMan's answer, the series' own call and response. A long
explanation from one of them reads wrong; split it between them, or cut
it.

### Resolve

"Let's go!", "Leave it to me!", "We've gotta stop him!", "Don't give up,
MegaMan!". Short, with an exclamation, naming the goal.

### Worry and sadness

"...", "I wonder...", a sentence left unfinished. Quiet lines are short
too: "...Dad..." can be a whole box.

### Teaching how something works

BN6 explains its systems, but plainly and in the speaker's voice: one fact
a box, as an instruction or a promise, never a list. "Press L to look
around." "If it hits 0, he changes back." Dad and Mr.Prog teach most; a
Mr.Prog does it in capitals. MegaMan reminds, he doesn't lecture.

### How it looks

- A comma has no space after it: `Lan,let's go!`
- `Mr.Prog`, `Zenny`, `NetBattle`, `NaviCust`, `BugFrag`, `HPMemory`,
  `Pack`, `Folder`, `PET`, `Buster`, `Custom Screen`, `GigaChip`,
  `LevBus` are written as BN6 writes them, and so is `the Net`, with its
  capital (172 times against 4 in BN6's script): "the older Net", "down
  in the Net".
- Directions are words, never hyphens: "to the lower left", "up ahead",
  "straight down".
- "!!" for big moments, "!?" for shocked questions, "..." for pauses,
  trails and silence, stretched vowels for shouts ("Laaaan!").
- Stutters with a hyphen: "W-Wait!", "I-I'm fine..."
- Mr.Prog speaks in ALL CAPITALS.
- A strong feeling can show on the face, where the games have drawn one:
  a mark after the speaker's letter, `@D?` Dad troubled, `@D!` shouting,
  `@D~` hurt or worn out, `@D+` smiling, `@L!` Lan startled
  (`src/layer/xpeople.c`). `@Z` is Lan with his eyes shut.

## The cast

Each entry: who they are, how they talk, and lines of ours in their voice.

### MegaMan

Lan's Navi and brother: earnest, warm, brave, a little careful, and a big
tease. He says "Lan" constantly, usually first ("Lan,look!"), and "we" and
"let's". He warns ("Watch out!"), cheers ("We can do it!"), reports what
he sees in one box, and nags about homework and sleep.

> Lan,look! A Mystery Data!
> Whoa... This place is huge.
> Lan,are you even listening? \*sigh\*
> Phew... That was close!
> W-Wait! Something's here!
> Hehe. You're hungry again,aren't you?

### Lan

A sixth grader: energetic, impulsive, cheerful, easily scared for a
moment, never for long. Short bursts, lots of "Alright!", "Let's go,
MegaMan!", "Huh?", "No way!". He decides fast, groans at homework and
laughs at himself.

> Alright! Let's go,MegaMan!
> Huh? What's that over there?
> N-No way...!
> Leave it to us!
> Ugh... I'm starving.
> Hahaha! Okay,okay!

### Mr.Prog

The net's helper programs: ALL CAPITALS, cheerful, a bit dramatic, simple
words, now and then a word said twice. They greet, explain one thing, and
fuss.

> HELLO! WELCOME,WELCOME!
> I'LL PATCH YOU UP! HOLD STILL!
> OH NO,OH NO! VIRUSES EVERYWHERE!
> THAT'S ALL I CAN DO TODAY!

### The Net Dealer and shop Navis

Friendly sellers: "Welcome!", "Take a look!", "Come again!". One short
line about what's special, no explaining.

> Welcome! Need chips?
> Thanks! Come back anytime!
> Sorry,that's sold out!

### Bystander Navis

Normal Navis chatter, gossip and complain: "Did you hear?", "This area's
tough...", "Hey,hey!". HeelNavis talk tough and cackle ("Heh heh heh...").
GirlNavis gush ("Sooo cute!"). A tip is told as gossip, never as a manual.

> Did you hear? There's a shop near every guardian!
> Ugh,these viruses are way too strong...
> Heh heh... You lost,kid?

### Townsfolk

Ordinary people: kids, parents, shopkeepers, old folks. Small talk, a bit
of humor, a rumor.

> My mom says I play too many NetBattles.
> Back in my day,the net was just one big room!

### Dad

Kind, calm, proud of Lan and MegaMan. He explains in plain steps, a little
longer than the others (7 words a box), and fusses like a father: "Now,
now.", "Be careful,OK?".

> MegaMan,Lan... Be careful down there.
> I'll keep a backup of MegaMan,just in case.
> Now,now. Don't look so down.

### Dad's crew

A man and a woman in lab coats on [the base camp's](../game/base-camp.md)
night shift. They have no names. They say what they see on the wall and
never what it means, loudly when it goes wrong and tired when it doesn't.
He worries about his Navi. She worries about Dr. Hikari.

> There's two of them!
> With the same name!?
> You too,Doctor!

### Mom

Keeps the house while the other two save the world, and is not impressed.
She asks about hands, shoes, dinner and homework, answers her own
questions, and says the driest thing in the room without noticing. She
calls Lan with his name drawn out, her husband "honey", and speaks to
MegaMan as to a son: BN6 has her
[know who he is](../research/lans-mother.md#what-she-knows). She learns of
the Net from the news and from the phone, so she never explains it. What
she does all day: [Lan's mother](../world/home/mom.md).

> Laaan! Dinner!
> That's nice! Did you eat?
> He said he'd be home at seven. ...I didn't ask which day.
> MegaMan has such nice manners.

### Chaud

An official NetBattler: cool, terse, competitive, secretly respects Lan.
Few exclamations, many "Hmph." and "...", orders and challenges.

> Hmph. Still in one piece,Lan?
> Don't get careless.
> ...Not bad.

### ProtoMan

Chaud's Navi: a stern swordsman of few words. "Roger." "Leave this to me."

> ...You're slow,MegaMan.
> Leave this to me.

### The guardians

Proud, theatrical, each with his own tic. A taunt as he meets MegaMan, a
groan or a grudging word as he falls: one or two boxes each, never more.
BN6 gives each Navi a habit of speech, and we keep it:

| Navi | How he talks | A line of ours |
| --- | --- | --- |
| HeatMan | Hot-blooded, fire puns, "C'mon!" | "I'm all fired up! Let's go!" |
| ElecMan | Calm, formal, crackles ("tzz...") | "...tzz. You will not pass." |
| SlashMan | Wild, "Slash!", cutting puns | "Slaaash! You're mine!" |
| EraseMan | Creepy, cackles "Hyahaha!", his scythe | "My scythe wants you... Hyahaha!" |
| ChargeMan | A train: "Choo,choo!", station calls | "Choo,choo! Next stop,your deletion!" |
| SpoutMan | Timid, ends lines with "drip" | "D-Don't come closer,drip!" |
| TomahawkMan | Friendly, a saying for everything | "There's a saying: the bold win!" |
| TenguMan | A proud master: "Hmph!", "grasshopper", wind | "Hmph! Show me your skill,grasshopper!" |
| GroundMan | A drill: "Whiiir!", folksy | "Whiiir! I'll dig you right under!" |
| DustMan | Laughs "Gahaha!", trash and vacuum puns | "Gahaha! Into the trash with ya!" |
| BlastMan | Arrogant, "Kwohohoho...", ashes | "Kwohohoho... Burn to cinders!" |
| DiveMan | A submarine: "Awooga!", "Dive! Dive!", "Roger,Capt'n!" (the pirate talk is his operator's) | "Awooga! Intruder in my waters!" |
| CircusMan | A creepy clown: "Ahoo,hoo,hoo!" | "Ahoo,hoo,hoo! Showtime!" |
| JudgeMan | A judge of old: "thou", court words, verdicts | "Order! Thou art guilty!" |
| ElementMan | Speaks in beeps ("PIKIRA..."), BN6 adds the meaning after them; we keep the beeps and say the meaning plainly in the next box | "PIKIRARA!" / "...You will be deleted." |
| Colonel | A soldier: terse, commands | "Stand down. This ends here." |

BN5's Navis (KnightMan, ShadowMan, NumberMan, ToadMan, TomahawkMan's BN5
self and the others) take a habit from their look, as BN6 does with its
own: KnightMan a noble knight's courtesy, ShadowMan a ninja's few words,
ToadMan's croak, NumberMan's numbers. These come from their look and
role, not from a measured script: BN5's isn't read here.

A Navi's tic goes in about every other box, not every one.

### The super bosses

Bass is no copy, and the Cybeast none of a guardian ([Super
bosses](../game/bosses/super-bosses.md)): it's [the page MegaMan keeps at the
bottom](../game/unknown.md#what-everybody-says-then). They talk like no guardian.

- **Bass**: BN6's legend, cold and short. "...Hmph." more than any
  exclamation, MegaMan by his name, the strong his prey, never a joke or
  a tic; beaten, a vow, not a groan. Two boxes at most before the battle
  call.

  > ...Hmph. You again.
  > Copy or not... I delete the strong.

- **The older Net's legends** ([legends](../game/bosses/legends.md)) are
  copies that know it. BN5's Bass and BN4's talk as BN6's Bass, cold and
  short, BN4's the older and prouder; Nebula Grey is the dark itself,
  never a Navi; Duo a judge from far away, formal, no contractions.
  MegaMan senses them before they have met ("An old signal waits at the
  end..."), never their names.

- **The Cybeast** never speaks: it roars with its own face ("GRRRAAAAH!!"),
  and MegaMan, Lan and Dad say what it is. MegaMan feels it as the beast
  inside him, and senses either of them before he has met them, never
  naming what he has not met: "Something huge waits at the end...", "A
  dark signal".

## Our recurring lines

How each kind of line in this game should go. The facts stay; the voice
changes.

| Line | Who | Too much (avoid) | Right |
| --- | --- | --- | --- |
| Arriving on a layer | MegaMan | "We're on Central Area's layer 3. A guardian waits at its end, and a Mr.Prog stands to the north." | "Lan,we're in!" / "A guardian's waiting up ahead!" |
| L, the way on | MegaMan | "The exit lies down and to the left, but the way winds: follow the arrow." | "The exit's down-left!" / "It winds,though. Follow the arrow!" |
| A shop | Net Dealer | "Welcome to the Net Dealer! Divers need chips, and I've got 'em, in your folder's codes when I can!" | "Welcome! Chips for sale!" / "I've got your codes,too!" |
| A heal | Mr.Prog | "I can restore half of your maximum HP once on this layer." | "LET ME PATCH YOU UP!" / "ONCE PER LAYER,OK?" |
| A gift or reward | MegaMan | "It went to our Pack. We can put it in the folder through the PET." | "Got it! It's in our Pack." / "Let's add it in the Folder!" |
| A guardian, met | the guardian | a speech with his rules | "So you're the one... Come on!" |
| A guardian, beaten | the guardian | a summary of what he leaves | "Ngh... Not bad..." |
| A rumor | bystander | "BN6's table holds a Program Advance: Sword, WideSwrd and LongSwrd make LifeSword." | "Psst! Sword,WideSwrd,LongSwrd..." / "In a row! A secret move!" |
| A PET mail | Dad | a report in paragraphs | short paragraphs, warm, one subject each |
| A warning | MegaMan | "This battle's viruses outclass the layer." | "Lan,careful! These viruses are strong!" |

## What makes a line read "written by a machine"

Check for these before committing a line:

- **The summary voice:** a sentence that states several facts at once,
  joined by colons, semicolons, dashes or "which/whose/where".
- **Formal glue words:** "however", "additionally", "therefore", "in
  order to", "currently". BN6 says "But", "So", "And".
- **Explaining the screen:** telling the player what they can see.
- **Rule talk:** "this layer", "this run", "the player", numbers that
  read like a stat sheet. Characters speak in their world: "down here",
  "this time", "our PET", "the net".
- **Every box the same shape:** vary openers; let some boxes be a single
  word or a sound.
- **No feeling at all:** a box with no reaction, no warmth, no humor,
  where BN6 would put one.
- **An opener that sets the scene before the fact:** "Where this pad
  leads... A strong virus signal!" BN6's MegaMan says what he senses and
  nothing before it: "Lan! A strong virus signal!"
- **Hedging and politeness padding:** "it seems that", "you might want
  to". BN6's people say it straight.

## What nobody says

The owner, 19 October 2026: lines that explain a mechanic, state the
obvious or know the game is a game break the world, as "press START to
save" does in any RPG. A line that does not need to be said is cut, not
rewritten. Measured in BN6's own script (bn6f's 963 text scripts, Falzar's
US text; counted, never copied): its 477 goal lines (where to go next,
MegaMan's in the real world and Lan's in the Net, about 8 words) explain
no mechanic at all; field chat never says save, continue, game over,
level, stats or "player"; a button is named once, at its first use, by
whoever needs it; battle systems are taught in a tutorial battle that
forces them, new powers by whoever gave them, upgrades by mail, strategy
on the BBS.

1. **Nobody knows the game is a game.** No one says save, continue, game
   over, a run, a checkpoint, level up or stats. BN6's one exception is
   the PET: MegaMan offers to save "what happened today" at bedtime, as a
   Yes or No. A save the run needs is the PET's, never a character's line.
2. **A button is named once.** Whoever needs it says it at its first use
   (BN6: MegaMan at the first RoboDog, R to jack in; Lan at the Aquarium,
   L to call him), never again, never by a bystander. Menu legends ("B
   BUTTON:BACK") stay in the menu's own text, as BN6's shop legends do.
3. **Nobody explains BN6.** Warp pads, jacking in and out, the Pack, the
   folder, the Custom Screen, HP, Zenny, chips, codes, Program Advances,
   Mystery Data: the audience knows them (BN6 explains them once, in its
   opening hours, or never). Only what the run adds may be taught.
4. **What the run adds is taught where BN6 teaches.** A system: by mail
   from whoever provides it (BN6's NaviCust Support Center, the Aquarium
   Director's TagChip mail). A power: once, by whoever gave it. A place's
   own rule: by a Mr.Prog posted there, once, with a reason in the world.
   Strategy: on the BBS, in its posters' voices.
5. **MegaMan never coaches.** He reacts, worries, jokes, senses and says
   where to go, with feeling (VOICE's cast). He does not explain what the
   screen shows or how a system works, outside a tutorial battle.
6. **The goal line explains nothing.** Who, where and why, about eight
   words, never past two dozen.
7. **Bystanders never tutor.** At most one tip each, as their own
   experience or a rumor, in their own voice.
8. **Words of the world.** Virus busting, NetBattle, deleted, jack in and
   out, the Net. Never die, level up, stats, game over (BN6 has "Game
   Over" once, as a villain's taunt).

The catalog flags the mechanical tells (`meta`, `button`, `rule-talk`,
`screen-talk`; docs/voice/README.md); the rest is judgment, line by line.

## Where the lines live

Every line lives in a words file beside the code that decides when it is
said (AGENTS.md, Code structure): `*_words.c` where a feature composes its
lines from the run's facts, `*_lines.c` for tables of lines, `*_text.c`
for the PET's. The code around them holds none, and `build.py lint` counts
any that creep back (`words` in `tests/lint/smells.txt`).

| Who speaks, and when | File |
| --- | --- |
| L's briefing: where they are, what is here, the way on; the last stop before an arena | `src/director/briefing_words.c` |
| Arriving somewhere new, Dad's calls and mail, the act's cards, the short net's end, Chaud after the Secret Area | `src/director/story_words.c` |
| The base camp: Dr. Hikari and his crew, his calls home, the one down there, and what their screens say | `src/director/camp_words.c` |
| The other MegaMan and whoever has his words: on a layer; at the exit, the gate and on the phone | `src/director/echo_words.c`, `src/director/other_words.c` |
| The story's calls between two dives and on the way down, and whose page growls in the Nest | `src/director/call_words.c` |
| Chaud's duel call and verdict | `src/director/duel_words.c` |
| MegaMan on the NaviCust: programs off the board, no room, compression, Reg memory | `src/director/board_words.c`, `src/layer/navicust_words.c` (what each program does, which turn, its bugs) |
| MegaMan on DarkChips: a price paid, a DarkChip run as its base chip | `src/director/dark_words.c` |
| Where the nets meet (an older net's area fought our way, the first visitor, the deep); after a CONTINUE without BN5's ROM, its chips and Souls that wait for it | `src/director/nets_words.c` |
| R in the town away from the port: where the PC is; R on a layer: the way home, past the guardian | `src/director/lesson_words.c` |
| A Cross won, one the run can't carry, the Graveyard's call to the beast, Dad's CybeastButton after the Cybeast | `src/director/powers_words.c` |
| The PET: mails, BBS, records, the Library's words | `src/director/pet_text.c` |
| The colours screen: its labels, the channels, the look worn, where a palette comes from | `src/looks/looks_screen_text.c` |
| The guardians: meeting, rematch, revenge, defeat, their tips, rumors, Souls | `src/layer/guardian_lines.c` |
| The super bosses: Bass's and the Cybeast's meetings by their record, last words, tips, their data's words and title cards | `src/layer/super_lines.c` |
| The older Net's legends (Nebula Grey, Duo, BN5's and BN4's Bass): the fork's warning, the act's arrival, L's word, the last stop, their meetings by record, last words, cards and data | `src/layer/legend_lines.c` |
| The Net Dealer, ProtoMan's terms, a rumor, the invisible path's hint, a ScrtData, a Spin | `src/layer/layer_words.c` |
| The NaviCust vendor: his greeting, his programs, his compression | `src/layer/vendor_words.c` |
| Services' chats: Mr.Prog's heal, shops, a Server, flames of darkness, the duel, dark warps, the golden gate | `src/layer/service_words.c` |
| A Virus Battler Mr.Prog: the BtlrCard and his rules (once a profile; on a weekly dive his own card lent, in short to a player who has one at home), his pair and stake, a round's result, the pot, TAKE THE POT or FIGHT ON, a series won and his prize | `src/layer/battler_words.c` |
| Rewards' chats: Guardian Data and its draft, a Navi gate, a vault, an official gate, the gift | `src/layer/reward_words.c` |
| Locks: security cubes, skull and number doors, the P-Code's teller, a Link Navi's obstacle | `src/layer/lock_words.c` |
| Bystanders' small talk; the net's whispers | `src/layer/npc_lines.c`; `src/layer/rumor_lines.c` |
| The towns' folk, their checks, the start's words | `src/world/town_lines.c` |
| Central Town's people on the run and the runs: the news, Lan's classmate, the neighbor, the lab, the gossip | `src/world/town_words.c` |
| The people of AsterLand and the Cyber Academy (the clerk, the NetBattle club), and the Number Trader's sign | `src/world/place_lines.c` |
| Requests at home: the askers' offers, waits and pay, the board's post, MegaMan on a request in the Net and at home | `src/world/job_words.c` |
| MegaMan and Lan coming home to Lan's HP after an act; MegaMan at its portals; the courier Mr.Prog there | `src/director/home_words.c` |
| The chip archive's Mr.Prog introduces himself at the first jack-in and keeps the report at his desk | `src/director/home_words.c`, `src/director/archive_text.c` |
| The Net Square's gate in Lan's HP: its keeper Mr.Prog, MegaMan before and after a visit | `src/director/gate_words.c` |
| The Net Square: MegaMan's menu, another player's card, the channel keeper | `src/online/square_words.c` |
| The Net Square's life: the greeter and the referee Mr.Progs (the referee's call on a bout and its count), the walking GreenNavi and GirlNavi, the Board's posts (the trade board's offers among them), what a prop is | `src/online/square_life_words.c` |
| The Net Square's week's net (issue #127): the greeter Mr.Prog's post on it and his offer (a new dive, the unfinished one, a trade to take home first, MegaMan on one), his word as MegaMan goes, and the Board's dives as reported | `src/online/square_week_words.c` |
| Trade Central: its clerk, MegaMan on a trade (an offer heard, an answer, his board offer taken, a deal, a trade off); the trade board (the wants, the clerk reading the offers, a post, an answer, one trade a visit); the spares list's and the chip trade's PET text (issue #145: headings, notes, keys, You and Them, No deal and Deal!) | `src/online/trade_words.c`, `src/online/trade_screen_text.c` |
| The jack-in setup's menu words: its tabs, rows and notes; the starting folders' names, styles and how each opens; the extras' names and what each brings | `src/scenes/title_setup_text.c`, `src/core/meta_text.c`, `src/core/extras_text.c` |
| The title's summary of a run: MegaMan in its NAVIGATOR box (how he came home, his word); its PET text (the screens' names, the rows, how the run ended) | `src/scenes/title_lines.c`, `src/scenes/title_summary_text.c` |
| The stands in the Net Square (issue #128): the referee Mr.Prog calling the channel's NetBattle (who fights whom, the HP, the last chips, who watches, the winner, the cheers) and his "WANNA WATCH?", the Board's posts on it; the watching screen's heading, keys and end | `src/online/stands_words.c`, `src/online/stands_text.c` |
| MegaMan on a Practice NetBattle in the Net Square: the challenge sent, a challenge refused (busy, gone, the Arena closed, the stamp), the question a challenge asks, the folder he carries, a MegaMan who can't go, the word after the battle | `src/online/arena_words.c` |
| SciLab's keynote: Dad on its stage, the hall's answers, what the screen behind him says; MegaMan and Lan on its mail | `src/director/keynote_words.c` |
| Lan's mother at home, asked and unasked; his father at dinner; Lan and MegaMan before the TV that recorded him | `src/director/mom_words.c` |
| A NetBattle's PET screens (issue #167): the way in's panel, the result card and the rematch asked on it with the other's answer, the stall's note, a stop's line | `src/online/arena_text.c` |

## The voice review

Every line of the words files is read into `docs/voice/catalog.json`
(`tools/voice_catalog.py`, kept in step by `build.py lint`) with its
speaker, its boxes as the chat box pages them, the comments around it and
the flags of this page's checks a machine can make. The owner reads it on
the review dashboard, gives each line a verdict (OK, Change, Cut), a note
and a wording, and leaves directions for everyone, one speaker or one
area. Claude reads them back in a voice pass, rewrites here and marks
them applied: docs/voice/README.md says how.

### Directions from the owner

Standing directions from the dashboard land here, in the owner's words
with the date, and outrank the rest of this page where they differ.

- **20 December 2026, on ProtoMan's invitation.** Check [what the speaker
  can know](../game/meta/what-megaman-knows.md) at that moment. This applies to descriptions and the Navi Log
  as well as dialogue. Lan can promise to stop a dangerous NetBattle.
  MegaMan cannot predict the rescue or the HP he would have left. He
  can thank Lan after it happens. See [the duel](../game/rival.md#the-duel).

- **29 November 2026, on MegaMan's read at a fork** ("Where this pad
  leads... Someone's selling programs!"): "that is so ai speak. no way
  that is how megaman would talk". He says what he senses, straight; no
  phrase before it that points at the place or frames the sentence
  ("Where this pad leads...", "Out there..."). Both openers are gone
  (`fork_words.c`); the same shape in any line is cut the same way.

## Before you commit a line

1. Read it aloud as the character. If it sounds like a manual or a news
   report, rewrite it.
2. Count the words in each box: around six, never past twelve.
3. Does it need to be said at all? If the screen or a menu already says
   it, cut it.
4. Look at it in the game (`--talk`, [Dev tools](../devtools/overview.md)): BN6's box is three
   lines of about twenty characters. A box that pages on for one word is
   too long.
5. Run `python3 tools/voice_catalog.py` and read the flags of the lines you
   touched in `docs/voice/catalog.json` (their codes in its `flags`):
   fix each, or know why it stands. The catalog itself is committed by
   `dev`'s workflow (`python3 tools/generated.py restore` puts yours back;
   [the voice review](README.md), In step);
   `build.py lint` fails while it is stale.
