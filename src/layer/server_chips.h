/* The three chips a won Server offers (server_chips.c). */
#ifndef CW_SERVER_CHIPS_H
#define CW_SERVER_CHIPS_H

#include "shop.h"

#define SERVER_CHIPS 3

typedef struct {
	int id;
	char code;
} ServerChip;

/* What a Server on layer `depth` offers beside the layer's Net Dealer and his
 * `n` rows of `stock`: a chip that attacks, one that helps and one of either
 * kind, in a code the run's folder plays or * where it comes in one */
void server_chips(int depth, const ShopItem *stock, int n, ServerChip out[SERVER_CHIPS]);

#endif
