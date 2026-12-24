/* ChargeMan by the departure board of his train (train_stop.h): BN6's own
 * board from its station, and the man himself in his overworld sprite,
 * whom a run meets as a copy otherwise. */
#include "train_stop.h"

#include "bn6_train.h"
#include "guardians.h"
#include "net.h"
#include "netmap.h"
#include "npc.h"
#include "train_words.h"

#define LIST_OBJECTS 7

NpcBody train_stop_body(int faces) { return guardian_body(TRAIN_DRIVER, faces == FACES_X ? 3 : 5); }

int train_stop_talk(TextArchive *t) {
	TrainTalk w;
	train_talk(&w);
	return ta_train_stop(t, &w);
}

uint32_t train_stop_board(NpcList *npcs, int faces, int x, int y) {
	if (!npc_need_sprite(npcs, LIST_OBJECTS, BN6_TRAIN_BOARD)) return 0;
	int wx, wy;
	netmap_world(x - (faces == FACES_X), y - (faces == FACES_Y), &wx, &wy);
	return npc_mark(LIST_OBJECTS, BN6_TRAIN_BOARD, wx, wy, 0, faces == FACES_X ? BN6_TRAIN_BOARD_X : BN6_TRAIN_BOARD_Y, -1);
}
