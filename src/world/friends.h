/* The meeting places on either side of Lan's PC. A native NPC or
 * scenery check hands a conversation to the director with one flag. */
#ifndef CW_FRIENDS_H
#define CW_FRIENDS_H

#include <stdbool.h>
#include "mapslot.h"
#include "text.h"

enum { FRIEND_ROLL, FRIEND_GUTS, FRIEND_GLIDE, FRIEND_MICK, FRIEND_TAB, FRIEND_COUNT };
enum { FRIEND_BUS, FRIEND_BIRD, FRIEND_SCHOOL, FRIEND_SHOP };
enum { FRIEND_CLUB = 1, FRIEND_STORE = 2 };
enum { FRIEND_FLAG = 0x14FC, FRIEND_SEATS = 3 };
/* The old preview's spare byte. Reading the mail is optional.
 * The two replies match the choices at Dex's desk. */
enum { CLUB_UNOPENED, CLUB_CHALLENGE, CLUB_PARTNERS, CLUB_READ };

/* GutsMan's project continues after the usual two homecomings.
 * Front/back remember the group MegaMan took. The next pair
 * remembers the same choice after GutsMan waited at the turn. */
enum { CLUB_BRIEFED = 3, CLUB_FRONT, CLUB_BACK, CLUB_HOME, CLUB_HOME_BACK };

/* The other four projects keep the reply (0 or 1) beside each
 * milestone. Values 0..2 still belong to ordinary homecomings. */
enum { DUTY_CHOICE = 3, DUTY_REUNION = 5, DUTY_CAFE = 7 };

/* How the last dive with somebody to bring back ended. GutsMan
 * remembers it for his next hello, and at the cafe while `news` waits. */
enum { NO_RESCUE, HOME_SAFE, SENT_BACK, WALKED_BY };

/* The preview has its own file. Never extend the release Profile or
 * Run, and never write a preview file while playing without the flag. */
typedef struct {
	uint8_t walk, visits, invited, seat, turn, shared, told, party;
	uint8_t habit[FRIEND_COUNT], close[FRIEND_COUNT], first[FRIEND_COUNT], project[FRIEND_COUNT];
	uint8_t lost, version, follow, answer;
	uint8_t song, coffee, club;
	/* (appended: an older file reads them as zero) Navis brought home,
	 * how the last try ended, what GutsMan has yet to tell, and the
	 * layer the last one was counted on, so a reload counts it once */
	uint8_t rescues, rescued, news;
	uint32_t rescue_layer;
} FriendProgress;
extern FriendProgress friendship;
void friends_load(bool enabled);
bool friends_enabled(void);
void friends_save(void);
void friends_result(int foe, int version, int result);

void friends_prepare(bool daytime, bool invited);
bool friends_invited(void);
bool friends_day(void);
bool friend_known(int who);
int friend_face(int who);
int friend_seated(int place);
bool friends_furnish(void);
bool friends_safe(int x, int y);
void friends_indoors(NpcList *npcs, int group, int number);
bool friends_bus(NpcList *npcs, int x, int y);
int friends_check(TextArchive *text, int k, const char *line);

#endif
