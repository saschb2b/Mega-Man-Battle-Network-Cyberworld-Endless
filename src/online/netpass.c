/* netpass.h. */
#include "netpass.h"

#include <stddef.h>

#include "bn6_chips.h"
#include "protocol.h"
#include "rom.h"

/* the full set: every game this build supports for online play */
static const NetPassGame set[] = {
	{ "BN6", "Cybeast Gregar", 0, -1 },
	{ "BN5", "Double Team DS", ONLINE_ROMS_BN5, XROM_BN5_DS_US },
	{ "BN4", "BN4", ONLINE_ROMS_BN4, XROM_BN4_RED_SUN_US },   /* (protocol v17, the owner's call of 9 November 2026) */
};
#define SET_GAMES ((int)(sizeof set / sizeof *set))

int netpass_games(void) { return SET_GAMES; }

const NetPassGame *netpass_game(int i) {
	return i >= 0 && i < SET_GAMES ? &set[i] : NULL;
}

bool netpass_game_in(int i) {
	const NetPassGame *g = netpass_game(i);
	if (!g) return false;
	return g->xrom < 0 || xrom_loaded(g->xrom);
}

/* every game of the set in */
bool netpass_full(void) {
	for (int i = 0; i < SET_GAMES; ++i)
		if (!netpass_game_in(i)) return false;
	return true;
}

/* The server still sees older peers and headless tests with partial
 * sets. Only grant our own stamps for games actually loaded. */
bool netpass_has(NetStamp stamp) {
	return stamp == STAMP_SQUARE || ((unsigned)stamp < STAMP_COUNT && netpass_full());
}

int netpass_stamps(void) { return netpass_full() ? STAMP_COUNT : 1; }

bool netpass_peer_full(uint8_t roms) {
	return (roms & ONLINE_ROMS_FULL) == ONLINE_ROMS_FULL || ((roms & ONLINE_ROMS_ONE_EXTRA) && (roms & ONLINE_ROMS_FULL));
}

bool netpass_peer_has(uint8_t roms, NetStamp stamp) {
	if (stamp == STAMP_SQUARE) return true;
	if (stamp == STAMP_TRADE) return netpass_peer_full(roms);
	return stamp < STAMP_COUNT && (roms & ONLINE_ROMS_FULL) == ONLINE_ROMS_FULL;
}

/* (the bit of the game whose ROM chip `id` takes, 0 for one of BN6's) */
static uint8_t chip_game(unsigned id) {
	if (id >= ONLINE_BN5_TEAM_FIRST && id <= ONLINE_BN5_TEAM_LAST) return ONLINE_ROMS_BN5;
	if (id >= ONLINE_BN4_CHIP_FIRST) return ONLINE_ROMS_BN4;
	return id > ONLINE_BN6_CHIP_LAST || BN6_CHIP_BLANK(id) ? ONLINE_ROMS_BN5 : 0;
}

bool netpass_peer_holds(uint8_t roms, unsigned id) {
	uint8_t game = chip_game(id);
	return !game || (roms & game);
}
