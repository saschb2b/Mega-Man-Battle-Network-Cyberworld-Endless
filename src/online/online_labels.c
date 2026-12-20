#include "online_labels.h"

#include <stdlib.h>
#include <string.h>

#include "bn6_fields.h"
#include "chatbox.h"
#include "gfx.h"
#include "map_label.h"
#include "online_people.h"
#include "online_text.h"
#include "pixfont.h"
#include "pet_look.h"
#include "square_arena.h"
#include "square_ask.h"
#include "square_emote.h"
#include "square_life.h"
#include "square_life_words.h"
#include "square_lights.h"
#include "platform.h"

/* (a mark over a name, epic #167: what he is busy with, or his challenge
 * to this game waiting) */
enum { MARK_NONE, MARK_BATTLE, MARK_WATCH, MARK_TRADE, MARK_ASKS, MARK_WAVED };
static SquareGuide guides[SQUARE_GUIDES];
static struct { int x, y, w; } boards[SQUARE_GUIDES];
static int nboards;
static int folder_x, folder_y;   /* leave the attendant's face clear of other signs */

/* (a peer's or MegaMan's label: his name, or the phrase he said; the
 * caption of an emote his pose cannot carry; a mark; then the Square's
 * own words: a walker's or a Mr.Prog's, the greeter's call) */
static struct { int x, y; char name[ONLINE_NAME_BYTES + 1]; const char *phrase, *caption; uint8_t mark; } labels[ONLINE_MAX_PLAYERS + 2];
static unsigned count;
static const OnlineSnapshot *drawn;   /* the snapshot shown, for the open challenge's strip (square_ask.h) */
static uint32_t drawn_at;

/* The marks, the project's own 7x7 pictures a row a byte (bit 6 the
 * leftmost): crossed blades in a NetBattle, an eye watching one, a chip at
 * a trade, "!" over a player whose challenge waits for Lan, and a raised
 * hand over one whose emote at MegaMan waits for his answer (issue #176) */
static const uint8_t mark_rows[6][7] = {
	{ 0 },
	{ 0x41, 0x22, 0x14, 0x08, 0x14, 0x2A, 0x41 },
	{ 0x00, 0x1C, 0x22, 0x49, 0x22, 0x1C, 0x00 },
	{ 0x3E, 0x22, 0x2A, 0x22, 0x3E, 0x14, 0x14 },
	{ 0x08, 0x08, 0x08, 0x08, 0x00, 0x08, 0x00 },
	{ 0x2A, 0x2A, 0x2A, 0x3E, 0x3E, 0x1C, 0x1C },
};

static void mark_draw(int x, int y, uint8_t mark, uint32_t now) {
	SDL_Color colour[6] = { WHITE, rgba(255, 120, 66, 255), rgba(107, 222, 255, 255), rgba(115, 222, 99, 255), rgba(255, 214, 16, 255),
		rgba(255, 214, 16, 255) };
	SDL_Color c = colour[mark];
	/* (a bout under way pulses, the world showing it; a challenge waiting blinks) */
	if (mark == MARK_BATTLE && now / 250 % 2) c = rgba(255, 214, 16, 255);
	if ((mark == MARK_ASKS || mark == MARK_WAVED) && now / 400 % 2) return;
	fill_rect(P.core_x + x - 6, P.core_y + y, 11, 11, rgba(9, 24, 42, 210));
	for (int r = 0; r < 7; ++r)
		for (int k = 0; k < 7; ++k)
			if (mark_rows[mark][r] >> (6 - k) & 1) fill_rect(P.core_x + x - 4 + k, P.core_y + y + 2 + r, 1, 1, c);
}

void online_labels_reset(void) { count = 0; nboards = 0; drawn = NULL; }

/* the phrase player `id` said these four seconds (an emote is his pose:
 * square_emote.c) */
static const char *phrase_for(const OnlineSnapshot *snapshot, uint32_t id, uint32_t now) {
	const OnlineEvent *last = NULL;
	for (unsigned i = 0; i < ONLINE_EVENT_HISTORY; ++i) {
		const OnlineEvent *e = &snapshot->events[i];
		if (e->serial && !e->kind && e->player_id == id && now - e->ticks < 4000 && (!last || (int32_t)(e->serial - last->serial) > 0)) last = e;
	}
	return last ? online_phrases[last->value] : NULL;
}

static void label_at(int x, int y, int z, const int camera[3]) { map_label_at(x, y, z, camera, &labels[count].x, &labels[count].y); }

/* A small PET sign over the destination, held against the edge when
 * it's offscreen. Draw the signs under names. Leave room for MegaMan,
 * the HP counter, the area name and signs that share an edge. */
static bool clear_row(int i, int y) {
	int x = boards[i].x, half = boards[i].w / 2;
	if (y < 3 || y > EMU_H - 16 || (y < 19 && x - half < 49) || (y > 132 && x + half > 145)) return false;
	if (y > 30 && y < 87 && abs(x - EMU_W / 2) < half + 13) return false;
	if (folder_y && abs(x - folder_x) < half + 11 && y > folder_y - 43 && y < folder_y) return false;
	for (int k = 0; k < i; ++k)
		if (abs(y - boards[k].y) < 14 && abs(x - boards[k].x) < half + boards[k].w / 2 + 3) return false;
	for (unsigned j = 0; j < count; ++j) {
		const char *s = labels[j].phrase ? labels[j].phrase : labels[j].name;
		if (!*s || !map_label_shown(labels[j].x, labels[j].y)) continue;
		if (abs(y - labels[j].y) < 13 && abs(x - map_label_x(labels[j].x, s)) < half + pixfont_width(s, 1) / 2 + 3) return false;
	}
	return true;
}

/* A local nameplate, never an edge direction. Facing the attendant
 * from the south can leave room only just below his feet. */
static void folder_board(int i, int x, int y) {
	if (x < 0 || x >= EMU_W || y < 12 || y >= EMU_H + 15) return;
	folder_x = x;
	folder_y = y;
	for (int d = 0; d <= 28; ++d)
		if (clear_row(i, y - 45 - d)) { boards[i].y = y - 45 - d; return; }
	if (y < 50 && x > EMU_W / 2 && boards[i].x < 134 + boards[i].w / 2) boards[i].x = 134 + boards[i].w / 2;
	for (int d = 3; d <= 17; ++d)
		if (clear_row(i, y + d)) { boards[i].y = y + d; return; }
}

/* Let the clerks and the stage fill the view as you reach them.
 * The referee keeps his sign during bouts. */
static bool beside_board(const SquareGuide *g, int x, int y) {
	return (g->to == SQ_COUNTER || g->to == SQ_APRON) && !g->lit &&
		abs(x - EMU_W / 2) < 94 && abs(y - EMU_H / 2) < 56;
}

static void place_board(int i, const int camera[3]) {
	const SquareGuide *g = &guides[i];
	int fx, fy;
	map_label_floor(g->x, g->y, g->z, camera, &fx, &fy);
	boards[i].y = -20;
	if (beside_board(g, fx, fy)) return;
	int w = pixfont_width(square_route_name(g->to), 1) + 13;
	if (*g->detail) w += 5 + pixfont_width(g->detail, 1);
	boards[i].w = w;
	boards[i].x = fx < w / 2 + 2 ? w / 2 + 2 : fx > EMU_W - w / 2 - 2 ? EMU_W - w / 2 - 2 : fx;
	if (g->to == SQ_FOLDER_SIGN) { folder_board(i, fx, fy); return; }
	/* Keep the Arena direction at the top when the attendant is
	 * standing in that corner, clear of the label below his feet. */
	if (g->to == SQ_PART_ARENA && folder_y && folder_y < 46 && folder_x > EMU_W - 48 && fy < 36)
		boards[i].x = folder_x - 14 - w / 2;
	int y = fy - (g->to == SQ_DOCK || g->to == SQ_COUNTER ? 68 : g->to >= SQ_COUNTER ? 47 : 36);
	/* At the market entrance the two clerks stand right under HP.
	 * Put their sign alongside HP so both faces stay in view. */
	if (g->to == SQ_COUNTER && y < 19 && boards[i].x - w / 2 < 54) boards[i].x = 54 + w / 2;
	if (fy > EMU_H) y = EMU_H - 16;
	if (y < 3) y = 3;
	for (int d = 0; d < EMU_H; ++d) {
		if (clear_row(i, y - d)) { boards[i].y = y - d; break; }
		if (clear_row(i, y + d)) { boards[i].y = y + d; break; }
	}
}

/* The colour on the rail and in the paired lights on the gem is
 * the destination's. A live notice sends a glint across the rail. */
static void draw_board(int i) {
	const SquareGuide *g = &guides[i];
	SDL_Color c = square_route_colour(g->to);
	int w = boards[i].w, x = P.core_x + boards[i].x - w / 2, y = P.core_y + boards[i].y;
	if (boards[i].y < 0) return;
	look_box(x, y, w, 12, rgba(7, 28, 57, 238));
	fill_rect(x + 2, y + 1, 2, 10, c);
	const char *title = square_route_name(g->to);
	pixfont_draw(x + 7, y + 2, title, c, BLACK, PIXFONT_LEFT, 1);
	if (*g->detail) pixfont_draw(x + 12 + pixfont_width(title, 1), y + 2, g->detail, WHITE, BLACK, PIXFONT_LEFT, 1);
	if (g->lit) {
		int t = (int)(drawn_at % 2000) * (w - 8) / 2000;
		fill_rect(x + 4 + t, y, 4, 1, WHITE);
	}
}

void online_labels_update(const OnlineSnapshot *shown, uint32_t now) {
	count = 0;
	nboards = 0;
	drawn = shown;
	drawn_at = now;
	if (!shown->connected) return;
	int camera[3];
	if (!map_label_camera(camera)) return;
	for (size_t i = 0; i < shown->peer_count; ++i) {
		const OnlinePeer *peer = &shown->peers[i];
		label_at(peer->x, peer->y, peer->z, camera);
		memcpy(labels[count].name, peer->name, sizeof peer->name);
		unsigned flags = online_people_flags(peer->identity);
		bool hushed = (flags & (ONLINE_MUTED | ONLINE_BLOCKED)) || square_emote_quiet();
		labels[count].phrase = hushed ? NULL : phrase_for(shown, peer->id, now);
		labels[count].caption = hushed ? NULL : square_emote_caption(peer->id, now);
		labels[count].mark = peer->id == square_arena_asking() ? MARK_ASKS : peer->id == square_emote_invited(now) ? MARK_WAVED : peer->busy;
		++count;
	}
	label_at(bn6_player_x(), bn6_player_y(), bn6_player_z(), camera);
	labels[count].name[0] = '\0';
	labels[count].phrase = phrase_for(shown, shown->player_id, now);
	labels[count].caption = square_emote_caption(shown->player_id, now);
	labels[count].mark = MARK_NONE;
	++count;
	/* (a word over one of the Square's own: the greeter's, a walker's, the greeter's call) */
	const char *bark;
	int x, y, z;
	for (int k = 0; k < 2; ++k)
		if (count < sizeof labels / sizeof *labels && square_life_bark(k, &bark, &x, &y, &z)) {
			label_at(x, y, z, camera);
			labels[count].name[0] = '\0';
			labels[count].mark = MARK_NONE;
			labels[count].caption = NULL;
			labels[count++].phrase = bark;
		}
	nboards = square_life_guides(guides);
	if (!nboards) { count = 0; return; }
	square_lights_update(guides, nboards, camera, shown);
	folder_y = 0;
	for (int i = 0; i < nboards; ++i) place_board(i, camera);
}

/* an emote's caption over his name in BN6's look: its chat box, small,
 * its chat font */
static void caption_draw(int x, int y, const char *text) {
	int w = chatbox_text_width(text) + 10, h = 18;
	if (x < w / 2 + 1) x = w / 2 + 1;
	if (x > EMU_W - w / 2 - 1) x = EMU_W - w / 2 - 1;
	chatbox_bubble(P.core_x + x - w / 2, P.core_y + y - h - 2, w, h);
	chatbox_text(P.core_x + x - w / 2 + 5, P.core_y + y - h + 1, text, -1);
}

void online_labels_draw(void) {
	if (nboards) square_lights_draw();
	for (int i = 0; i < nboards; ++i) draw_board(i);
	for (unsigned i = 0; i < count; ++i) {
		int x = labels[i].x, y = labels[i].y;
		if (!map_label_shown(x, y)) continue;
		if (labels[i].caption) caption_draw(x, y, labels[i].caption);
		const char *text = labels[i].phrase ? labels[i].phrase : labels[i].name;
		if (!text[0]) continue;
		x = map_label_plate(x, y, text, WHITE);
		if (labels[i].mark && labels[i].mark <= MARK_WAVED && !labels[i].caption) mark_draw(x, y - 13, labels[i].mark, drawn_at);
	}
	if (drawn) square_ask_draw(drawn, drawn_at);
}
