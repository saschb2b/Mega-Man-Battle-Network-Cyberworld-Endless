/* The fixed floor of Lan's HP (docs/world/home/lans-hp.md). The garden
 * fills in as people move in. The walk to the pink pad stays clear. */
#ifndef CW_HP_GARDEN_H
#define CW_HP_GARDEN_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
	int acts;           /* guardians passed this cycle */
	int pack;           /* archive pack size, -1 while the archive is closed */
	bool lab, spar;
	uint32_t residents; /* family bits on the BtlrCard at this visit */
	bool cafe, meeting;
	bool guest;         /* the other MegaMan comes home with MegaMan, or has (docs/game/both-of-them.md) */
} HpVisit;

/* World positions, shared with the people and their talk scripts. */
enum {
	HP_RISE = 32,
	HP_BLUE_DX = -96, HP_PINK_DX = 96,  /* native pad, trigger and arrival move together */
	HP_MAIL_X = -112, HP_MAIL_Y = -118,
	HP_BOARD_X = -134, HP_BOARD_Y = -148,
	HP_FILE_X = -144, HP_FILE_Y = 104,
	HP_SLOT_X = -114, HP_SLOT_Y = 112,
	HP_LAB_X = 16, HP_LAB_Y = -208,
	HP_TANK_X = 52, HP_TANK_Y = -218,
	HP_SCOPE_X = -8, HP_SCOPE_Y = -232,
	HP_SPARRING_X = 144, HP_SPARRING_Y = -208,
	HP_CAFE_X = 256, HP_CAFE_Y = 96,
	HP_CAFE_START = HP_CAFE_X - 16, HP_CAFE_STEP = HP_CAFE_START - 20, HP_CAFE_RETURN_Y = 80,
	CAFE_HOST_X = 22, CAFE_HOST_Y = -54,
	CAFE_EXIT_X = -112, CAFE_EXIT_Y = 0, CAFE_START = CAFE_EXIT_X + 12, CAFE_STEP = CAFE_START + 20,
	HP_DEN_X = 144, HP_DEN_Y = 112,       /* ring on the last branch */
	/* CONTINUE skips the link's twenty-unit walk off each ring. */
	HP_DEN_START = HP_DEN_Y - 16, HP_DEN_STEP = HP_DEN_START - 20,
	HP_GUIDE_X = 176, HP_GUIDE_Y = 140,
	DEN_EXIT_X = -96, DEN_EXIT_Y = -80,
	DEN_START_X = DEN_EXIT_X + 12, DEN_STEP_X = DEN_START_X + 20,
	DEN_JUKE_X = -32, DEN_JUKE_Y = -96,
	HP_GATE_X = 16, HP_GATE_Y = 72,
	HP_KEEPER_X = -36, HP_KEEPER_Y = 76
};

/* A landing or a length of boardwalk. Origins are the low (x, y)
 * corner in 32-unit panels. At the PC one stands on panel (-8,-1). */
enum HpDeck { HP_PATH, HP_CROSSING, HP_STAIR, HP_BRIDGE, HP_TERRACE, HP_MAIL, HP_FILES, HP_LAB, HP_RING, HP_ONLINE, HP_LAWN, HP_CAFE, HP_ARRIVAL, HP_ROUTE };
typedef struct { int x, y, w, h; enum HpDeck kind; } HpBay;
void hp_garden_begin(const HpVisit *visit);
const HpBay *hp_bay(int index);
enum HpDeck hp_at(int x, int y);
extern const int hp_bay_count;

bool hp_raised(const HpBay *bay);
bool den_floor(int cx, int cy);
bool den_water(int u, int v);
bool hp_floor(int cx, int cy);
int hp_height(int x, int y);
/* The same blue ring on both sides. */
bool hp_cafe_pad(int x, int y, bool in_cafe);
bool cafe_floor(int cx, int cy);
bool hp_den_pad(int x, int y, bool in_den);
bool hp_standable(int x, int y, bool courier);
/* The next turn to the pink pad. Guidance only. */
bool hp_turn(int x, int y, int *tx, int *ty);

#endif
