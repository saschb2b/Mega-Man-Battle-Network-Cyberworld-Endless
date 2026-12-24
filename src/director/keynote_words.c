/* keynote_words.h. Dad shows the new PET as a maker of phones shows its
 * new one each autumn: he loves every bit of it, the hall loves all of it,
 * and what he shows is really there. A box is one beat, and the joke is in
 * what the hall does with it. */
#include "keynote_words.h"

#include <stdio.h>
#include <string.h>

#include "achievement_view.h"
#include "album.h"
#include "rom.h"

void keynote_counted(char *out, size_t n, const char *words, KeynoteCount what) {
	int count = what == KEYNOTE_SONGS ? album_count(NULL, roms_loaded()) : what == KEYNOTE_EMBLEMS ? achievement_total() : 0;
	size_t len = 0;
	out[0] = 0;
	while (*words && len + 1 < n) {
		size_t plain = strcspn(words, "#");
		if (plain) len += (size_t)snprintf(out + len, n - len, "%.*s", (int)plain, words);
		else len += (size_t)snprintf(out + len, n - len, "%d", count);
		words += plain ? plain : 1;
	}
}

/* He is late, as ever, and he worked through the night */
const char keynote_morning[] = "@D Sorry! I'm late!|@D Good morning!|@D ...It is morning,right?|@O It's evening,honey.|@D Good evening!",
	keynote_changes[] = "@D Today changes everything!|@D Again.",
	keynote_new_pet[] = "@D This is PET 27!|@C ...It looks like PET 26.|@D It's bluer!";

/* Fast forward: an old man crosses the stage, and then he does it again */
const char keynote_walking[] = "@D You said walking takes time.",
	keynote_slowly[] = "@J Don't... mind... me...",
	keynote_time[] = "@D So we fixed time.|@J Whoooooa!!|@D Never in battle. We tried.";

/* The map, and who it finds */
const char keynote_next[] = "@D Next is something nobody has ever seen.",
	keynote_map[] = "@D A map.|@P IT SHOWS WHERE THINGS ARE!!|@D Look! There's everybody!|@D ...And who's that in the back?",
	keynote_back_row[] = "@W ...Just looking.";

/* MegaMan's colours */
const char keynote_megaman[] = "@D You all know MegaMan.",
	keynote_blue[] = "@M Hi,everybody!|@D He's blue.|@D Not anymore!",
	keynote_pink[] = "@M ...What was wrong with blue?|@Y Pink looks great on you!";

/* The Virus Den */
const char keynote_virus[] = "@X W-W-What's that!?|@D A virus. It's in your PET.|@X WHAT!?|@D We put it there.",
	keynote_feed[] = "@D You can feed it!|@Y ...Aww!";

/* The Jukebox, the Emblems: # is how many there are as the show is on */
const char keynote_songs[] = "@D And 1,000 songs in your pocket!|@C I counted #.|@D And # songs in your pocket!",
	keynote_emblems[] = "@D And Emblems! # of them!|@A What do they do?|@D Nothing!|@A I want them all!!";

/* The Net Square: everybody else's MegaMan */
const char keynote_square[] = "@D Now meet everybody else's MegaMan!",
	keynote_everybody[] = "@M I'm MegaMan!|@M No,I am!|@M Me,too!|@M ...I need to sit down.";

/* What there is no time for */
const char keynote_more[] = "@D There's so much more!|@D But it's late. Look faster!",
	keynote_bye[] = "@D Oh,and we kept the jack.|@D That's all! Good night!";

/* One more thing: the Data Capsule */
const char keynote_one_more[] = "@D ...One more thing.",
	keynote_look_up[] = "@D It's small. It's round.|@D Look up!",
	keynote_capsule[] = "@M Whoa! What is it?|@D The Data Capsule!|@D It tells you what's new.|@D And it plays your songs.|@C ...It's a box.|@D It's a round box!",
	keynote_price[] = "@D What would you pay for this?|@A Everything!!|@D It's free!|@A I'll take ten!!|@D It's already on your PET.|@D We didn't ask.",
	keynote_please[] = "@M Can I be blue again?|@D Coming later this year!",
	keynote_lan[] = "@D ...Oh,and Lan?", keynote_homework[] = "@D Homework.";

const char keynote_skip[] = "SKIP";

/* ---- its mail ---- */

const char keynote_rings[] = "*beep beep!*",
	/* (before the night the Net was copied, docs/game/base-camp.md: Dad is up at SciLab now) */
	keynote_mailed[] = "@M Lan,you've got mail!|@L From who?|@M SciLab! It's a video!|@M ...It's from last week.|@M They still had our old address!";
/* ... on the Data Capsule, its subject as E-Mail has it (pet_text.c) */
const char keynote_new_mail[] = "NEW MAIL", keynote_subject[] = "The new PET", keynote_does[] = "WATCH",
	keynote_at_home[] = "Watch it back home", keynote_no_room[] = "Not enough memory";

/* ---- on the screen ---- */

const char slide_pet[] = "PET", slide_number[] = "27",
	slide_fast[] = "FAST FORWARD", slide_map[] = "MAP",
	slide_colours[] = "COLOURS", slide_colours_where[] = "PET > COLOURS",
	slide_den[] = "VIRUS DEN", slide_den_where[] = "LAN'S HP > BLUE RING",
	slide_thousand[] = "1,000", slide_counted[] = "#", slide_songs[] = "SONGS", slide_songs_where[] = "KEYITEM > JUKEBOX",
	slide_emblems_where[] = "PET > NAVI LOG",
	slide_square[] = "NET SQUARE", slide_square_where[] = "LAN'S HP > GATE",
	slide_good[] = "Good", slide_night[] = "night!", slide_thing[] = "One more thing...",
	slide_capsule[] = "DATA CAPSULE",
	slide_price[] = "9,999 Z", slide_free[] = "FREE";

const char *const slide_cards[SLIDE_CARDS][2] = {
	{ "ALWAYS RUN", "OPTIONS > RUN" },
	{ "A REACHES FAR", "OPTIONS > A'S REACH" },
	{ "QUIT ANYWHERE", "IT IS SAVED" },
	{ "THREE RUNS", "TITLE > RUNS" },
	{ "CHIP ARCHIVE", "LAN'S HP" },
	{ "BATTLE LAB", "LAN'S HP" },
	{ "THE JACK", "STILL HERE" },
};
