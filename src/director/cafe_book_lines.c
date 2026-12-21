/* Each bay has three collections. Books, notes and recordings stay
 * on the shelves. Bring back the cursor on the title just read. */
#include "cafe_books.h"

#include <stddef.h>
#include "friends.h"
#include "script_kit.h"
#include "talk.h"

enum { ROWS = 3, COLLECTIONS = ROWS, BOOKS = ROWS };
typedef struct {
	const char *name;
	const char *title[BOOKS];
	const char *pages[BOOKS];
} Collection;

typedef struct {
	int end;
	const char *label;
	Collection set[COLLECTIONS];
} Shelf;

static const Shelf shelves[] = {
	{ -24, "Cafe Guide", {
		{ "Counter Notes", { "The Guest Book", "Net Tag Notes", "A Receipt" }, {
			"Leave a friend's name with Mr.Prog.|He'll keep a seat for next time!|@M Hey,Lan! My name's already here!",
			"Roll can fake you out with her first step.|Watch for the hearts!|@M ...She drew one on every page!",
			"One black coffee.|There's a note on the back...|DON'T TELL DEX HOW MUCH SUGAR I USED!!"
		} },
		{ "The Night Shift", { "Roll's Recipe", "Two Sugars", "Spilled Milk" }, {
			"@N Roll's tips for drawing cocoa hearts...|@R Draw the left half first.|@R Now let him draw the other half!|@M But mine's crooked...|@R That's how I'll know it's yours!",
			"One espresso. Milk. Two sugars.|@M That's the same writing as the receipt!|@L Who signed it?|@M There's a thumbprint...|@M ...right through the next page.",
			"Mr.Prog's first day on the job...|@P I GOT THE MILK WRONG!!|@P BUT I ONLY HAD TO CHANGE THE MILK!|@L How'd he get it out?|@P WITH THIS VERY SMALL SPOON!"
		} },
		{ "Game Tactics", { "Crack Report", "Wind and Tanks", "Rush Order" }, {
			"@N Dex's guide to Guts Quake...|@X Five slams! Stick to the solid row!|@G Lemme show 'em,Dex!|@N The rest of the page is in pieces.",
			"@N Glide's strategy column...|@I Blow one Catack back 3 panels.|@I The others gain one.|@M That's it?|@A You forgot the best part,Glide!|@I ...Miss Yai beat me in 5 turns.",
			"Tab's packing tips...|@T Read the 3 names out loud.|@T Cover the list and pack 'em in order!|@L Cannon! Cannon! Cannon!|@M Lan,you read the same one 3 times!"
		} }
	} },
	{ 8, "Class 6-1", {
		{ "Homework", { "Lan's Report", "Mick's Comic", "Shop Math" }, {
			"This book was very...|...|@M Lan,where's the rest?|@L I said it was a rough draft!",
			"Fire!! Quick! Spray it!|*splash*|@M Oops! There's a rock in the way!|@L Well,the rock's nice and clean!",
			"Tab has 3 chips. He sells 2.|What does Tab have left?|@L One chip!|@M It says here...|@M Enough Zenny for lunch!"
		} },
		{ "Club Notebook", { "One More Desk", "Wait for It", "The Star" }, {
			"Dex's seating chart...|@M Everybody's got a partner!|@L Wait! Where's Dex?|His name's in pencil beside the door.|@X Just in case somebody comes in late.",
			"Mick's lesson plan...|@K Give the kid a whole minute to think!|@M Lan,look at the clock he drew.|@L ...It only goes up to 3.",
			"Tryouts for the club play...|@L Hey,MegaMan! I got the lead!!|@M Lan,why are you wearing a bucket?|@K OK,Mettaur! You're on!"
		} },
		{ "School Paper", { "A Day Off", "Window Shopping", "The Long Way" }, {
			"From Mayl's interview tapes...|@Y What do you do on your day off,Glide?|@I I...|@A Glide! We're going shopping!|@I ...That.",
			"An ad for AsterLand...|@T Come see our new window on the Net!|@Y Tab,I can't see a thing!|@T Oops!|@T I put the ad over the window!",
			"Mayl's poll...|@Y What's the best part of school?|@L Lunch!|@M You wrote walking home with Mayl.|@L Hey! That part's folded over!"
		} }
	} },
	{ 40, "Joke Books", {
		{ "Quick Reads", { "How to Read", "Dry Humor", "Lost Books Vol.2" }, {
			"If you can read this,you're done.|@L That's it!?|@M Want me to read it again?",
			"What's a Navi caught in the rain?|@M A WetNavi!|@L ...|@M ...Lan?",
			"See Vol.1.|@M ...|@M Somebody's been using it as a coaster."
		} },
		{ "Mr.Prog's Best", { "The LevBus Ad", "Handbook", "Quiet,Please" }, {
			"An ad the LevBus turned down...|@P IN A HURRY!?|@P TRY OUR EXPRESSO!!|@L ...I'd rather walk.",
			"How to dry both hands...|@P FIRST,PUT DOWN YOUR BUSTER.|@M ...|@M It's attached.",
			"@P PLEASE BE VERY QUIET!|@P WE HAVE READERS NOW!|@M *whisper* Thanks,Mr.Prog.|@P YOU'RE WELCOME!!!"
		} },
		{ "Lost and Found", { "Lost Books Vol.1", "A Thumbprint", "Missing Duck" }, {
			"A brown ring covers the title.|@M Lan! I found Vol.1!|@L What does it say?|For best results,put your cup here.",
			"A sugar packet. Squashed flat.|@M That print matches the order!|@L Who did it?|Somebody signed it...|@N GUTSMAN|@M ...So much for detective work.",
			"Lost... One blue duck. See Dex.|@L There was only one bird to begin with!|@M Here's the same notice again.|@L Now he's missing TWO!?"
		} }
	} },
	{ 80, "Odd Books", {
		{ "On This Page", { "Mirror Book", "The Arrow", "The Last Page" }, {
			"Whose face goes on the left?|@M Hey! It's me!|@L No,it's me!|@M It's me again!",
			"Psst! Down here in the corner!|I'm the little green arrow.|Can I point up for a change?",
			"This is the last page.|I said the LAST page!!|@M S-Sorry!"
		} },
		{ "Do Not Open", { "A Blank Book", "Read Backwards", "The Spoiler" }, {
			"Somebody wrote on the cover...|Please leave this book blank.|@L ...|@M ...|@L Think he'll notice?",
			"!naMageM,pu ekaW|@M Huh?|@L I can read it! Wake up,MegaMan!|@M Good!|@M Now let's try it with your name.",
			"@N The culprit was the butler!|@I I beg your pardon!?|@A Glide,get your glasses!|@N The culprit was the butter.|@I ...Oh dear."
		} },
		{ "Dear Reader", { "Your Portrait", "A Bookmark", "By the Ducks" }, {
			"A picture of the reader...|@L I can't see anything!|@M Try tilting the PET a little.|@L ...|@L Hey! I've got rice on my cheek!",
			"There's a slip of paper stuck here.|@M It's the end of your report,Lan!|@L Read it!|...very good.|@M That took you all week!?",
			NULL  /* Their photo grows with the walk. */
		} }
	} }
};

/* The last page in Dear Reader changes with Lan's actual visit.
 * Keep even the first photo true if he only met Mayl. */
static const char *album(void) {
	if (friendship.party)
		return "Everybody made it into the picture!|@M Hey,Lan! There's the other duck!|@L Where!?|@M Look at Dex's hand behind your head!";
	if (friendship.visits == (FRIEND_CLUB | FRIEND_STORE))
		return "Two pictures. Half the gang in each.|@L We should get everybody together!|@M Back at the blue bird?";
	if (friendship.visits == FRIEND_CLUB)
		return "A picture of class 6-1...|@M Mick blinked!|@L No,he's winking!|@M With both eyes?";
	if (friendship.visits == FRIEND_STORE)
		return "The gang at AsterLand...|@M Where's Tab?|@L He's in the window!|@M Oh! He's taking the picture!";
	return "Mayl and Lan by the blue bird...|@M Lan,how many times did you take this?|@L Her eyes kept closing!|@M Those are YOUR eyes!";
}

static const Shelf *shelf_at(int x, int y) {
	/* The pots stand at either end. Leave the aisle and table free. */
	if (x < 152 || x >= 176 || y < -64) return NULL;
	for (size_t i = 0; i < sizeof shelves / sizeof shelves[0]; ++i)
		if (y < shelves[i].end) return &shelves[i];
	return NULL;
}

const char *cafe_books_label(int x, int y) {
	const Shelf *shelf = shelf_at(x, y);
	return shelf ? shelf->label : NULL;
}

/* The chat box stays open. Each possible bookmark has its own entry
 * in this conversation, so it needs no flags or save data. */
enum { INDEX = 1, TITLES = INDEX + COLLECTIONS, READ = TITLES + COLLECTIONS * BOOKS,
	LEAVE = READ + COLLECTIONS * BOOKS };

static void lists(TextArchive *t, const char *const *labels, int first, int stride, int back) {
	static const uint8_t no_face[] = { 0xF5, 0x01 }; /* ta_page's FACE_NONE */
	int scripts[ROWS];
	for (int i = 0; i < ROWS; ++i) scripts[i] = first + stride * i;
	for (int row = 0; row < ROWS; ++row) {
		ta_script(t);
		ta_bytes(t, no_face, sizeof no_face);
		ta_clear(t);
		ta_options(t, labels, ROWS);
		ta_choose_at(t, scripts, ROWS, back, row);
	}
}

bool cafe_books_check(int x, int y) {
	const Shelf *shelf = shelf_at(x, y);
	if (!shelf) return false;
	static TextArchive t;
	ta_begin(&t);
	ta_script(&t);
	ta_open(&t);
	ta_jump(&t, INDEX);
	const char *names[COLLECTIONS];
	for (int i = 0; i < COLLECTIONS; ++i) names[i] = shelf->set[i].name;
	lists(&t, names, TITLES, BOOKS, LEAVE);
	for (int i = 0; i < COLLECTIONS; ++i)
		lists(&t, shelf->set[i].title, READ + i * BOOKS, 1, INDEX + i);
	for (int i = 0; i < COLLECTIONS; ++i) {
		for (int j = 0; j < BOOKS; ++j) {
			ta_script(&t);
			bool first = false;
			const char *pages = shelf->set[i].pages[j];
			ta_pages(&t, pages ? pages : album(), FACE_NONE, &first);
			ta_jump(&t, TITLES + i * BOOKS + j);
		}
	}
	ta_script(&t);
	ta_end(&t);
	return !t.full && talk_archive(&t, 0);
}
