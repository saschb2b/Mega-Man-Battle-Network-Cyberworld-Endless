/* A map script or a scene of BN6's put together byte by byte, for the
 * areas' games (net_games.h; bn6_field_games.h names the commands). Each of
 * these puts its piece at s + n and returns the place after it. */
#ifndef CW_SCENE_BYTES_H
#define CW_SCENE_BYTES_H

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "bn6_field_games.h"
#include "bytes.h"

/* A panel's way (DIR_*) as BN6 counts them: 0 world +x, 1 +y, 2 -x, 3 -y */
static inline int bn6_way(int dir) { return (dir + 1) % 4; }

/* Command `op` with a word */
static inline int scene_word(uint8_t *s, int n, int op, uint32_t word) {
	s[n] = (uint8_t)op;
	put32(s + n + 1, word);
	return n + 5;
}

/* ... with an event flag */
static inline int scene_flag(uint8_t *s, int n, int op, int flag) {
	s[n] = (uint8_t)op;
	s[n + 1] = 0xFF;
	put16(s + n + 2, (uint32_t)flag);
	return n + 4;
}

static inline int scene_bytes(uint8_t *s, int n, const uint8_t *b, int len) {
	memcpy(s + n, b, (size_t)len);
	return n + len;
}

/* A meeting's end, for whoever the scene was started with: `flag` set for
 * the director, and MegaMan let go two frames after it. Held, he stood
 * there for good after the battle; let go with it, he was seen again. */
static inline int scene_met(uint8_t *s, int n, int flag) {
	s[n++] = BN6_CS_PAUSE;
	s[n++] = 0xFF;
	s[n++] = 24;
	n = scene_flag(s, n, BN6_CS_SET_FLAG, flag);
	return scene_bytes(s, n, (const uint8_t[]){ BN6_CS_PAUSE, 0xFF, 2, BN6_CS_PLAYER, 4, BN6_CS_END }, 6);
}

/* ... which begins as they face each other, his mark over him with its
 * sound, or the sound alone where the map has no room for the mark's
 * sprite */
static inline int scene_seen(uint8_t *s, int n, bool mark) {
	n = scene_word(s, n, BN6_CS_CALL, BN6_GAZE_TURN);
	if (mark) return scene_word(s, n, BN6_CS_CALL, BN6_GAZE_MARK);
	return scene_bytes(s, n, (const uint8_t[]){ BN6_CS_SOUND, BN6_GAZE_MARK_SOUND, 0 }, 3);
}

/* A map script's call or scene, `op` BN6_MS_CALL or BN6_MS_CUTSCENE, its
 * word 0 */
static inline int scene_start(uint8_t *s, int n, int op, uint32_t what) {
	n = scene_word(s, n, op, what);
	put32(s + n, 0);
	return n + 4;
}

#endif
