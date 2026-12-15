/* The radio crossing. Two banks on one axis. Their middle cells and
 * the first and last panel of the span are the director's landmarks.
 * The bridge is always real floor. Its light and the packets run over
 * it in crosstalk_field.c, never moving MegaMan. */
#include "net_gen.h"

void ng_crosstalk(uint32_t seed) {
	int reach = 5 + (int)(seed >> 8 & 1);
	for (int i = 0; i < 2; ++i) {
		int y = WIN_C + (i ? -reach : reach);
		carve_shape(SHAPE_OCTAGON, WIN_C - 2, y - 2, 5, 5);
		add_room(WIN_C - 2, y - 2, 5, 5, ROOM_PLATFORM);
	}
	bridge_line(WIN_C, WIN_C + reach - 2, DIR_N, 2 * reach - 5);
	layer.exit_room = 1;
	layer.arrive_side = SIDE_LEFT;
	layer.sig_room = -1;
}
