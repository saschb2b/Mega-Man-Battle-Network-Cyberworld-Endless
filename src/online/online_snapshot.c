#include "online_snapshot.h"

#include <string.h>

#include "emu.h"
#include "chip_entry.h"
#include "partner.h"
#include "navicust.h"
#include "run.h"

static uint8_t main_read8(void *context, uint32_t address) {
	(void)context;
	return emu_read8(address);
}

static void read_bytes(const OnlineMemory *m, uint8_t *out, uint32_t address, unsigned count) {
	for (unsigned i = 0; i < count; ++i) out[i] = m->read8(m->context, address + i);
}

static uint16_t read16(const OnlineMemory *m, uint32_t address) {
	return (uint16_t)(m->read8(m->context, address) | m->read8(m->context, address + 1) << 8);
}

static uint32_t read32(const OnlineMemory *m, uint32_t address) {
	return read16(m, address) | (uint32_t)read16(m, address + 2) << 16;
}

static bool snapshot_flag(const OnlineMemory *m, unsigned flag) {
	return (m->read8(m->context, BN6_EVENT_FLAGS + flag / 8) & (0x80u >> (flag & 7))) != 0;
}

bool online_snapshot_read(OnlineLoadout *out, unsigned souls) {
	const OnlineMemory m = { main_read8, NULL };
	if (!online_snapshot_read_from(&m, out, souls)) return false;
	int id = partner_current();
	for (int i = 0; id && i < BN6_FOLDER_ENTRIES; ++i)
		if ((int)chip_entry_id(out->folder[i]) == id) {
			out->call_hp = (uint16_t)(partner_run()->family[partner_ai(id)].hp + 1);
			if (out->call_hp == 1) out->folder[i] = 0xFFFF;
		}
	/* (the profile's worn look: the run's own MegaMan's, not a checkpoint's another core reads) */
	out->look = looks_worn();
	Look plain = look_plain();
	out->looked = look_valid(&out->look) && memcmp(&out->look, &plain, sizeof plain) != 0;
	return true;
}

/* Square only: carry the best form this family reached, at full HP.
 * Leave the run, including its folder in the Square's PET, untouched. */
bool online_snapshot_square(OnlineLoadout *out, unsigned souls) {
	if (!online_snapshot_read(out, souls)) return false;
	out->call_hp = 0;
	for (int k = 0; k < ONLINE_FOLDERS; ++k)
		for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i) {
			uint16_t e = out->folders[k][i];
			int ai = partner_ai((int)chip_entry_id(e));
			if (!ai) continue;
			int form = partner_best(ai);
			out->folders[k][i] = chip_entry((unsigned)partner_chip(ai, form), chip_entry_code(e));
			if (out->regulars[k] == i && partner_mb(form) > out->regular_mb) out->regulars[k] = 0xFF;
		}
	memcpy(out->folder, out->folders[0], sizeof out->folder);
	out->regular = out->regulars[0];
	return true;
}

bool online_snapshot_read_from(const OnlineMemory *m, OnlineLoadout *out, unsigned souls) {
	uint32_t folder = read32(m, BN6_TOOLKIT + BN6_TOOLKIT_CHIPS);
	uint32_t pack = read32(m, BN6_TOOLKIT + BN6_TOOLKIT_PACK);
	if (!out || (folder & 1u) || folder < BN6_EWRAM || folder > BN6_EWRAM_END - 2 * ONLINE_FOLDERS * BN6_FOLDER_ENTRIES ||
		pack < BN6_EWRAM || pack > BN6_EWRAM_END - BN6_PACK_IDS * BN6_PACK_ENTRY) return false;
	memset(out, 0, sizeof *out);
	for (unsigned i = 0; i < BN6_FOLDER_ENTRIES; ++i) out->folder[i] = read16(m, folder + 2 * i);
	for (unsigned i = 0; i < ONLINE_PACK_IDS; ++i) {
		uint32_t at = bn6_pack_entry(pack, i);
		if (at) read_bytes(m, out->pack[i], at, BN6_PACK_ENTRY);
	}
	read_bytes(m, out->board, BN6_NAVICUST_PLACED, ONLINE_BOARD_BYTES);
	read_bytes(m, out->grid, BN6_NAVICUST_GRID, ONLINE_BOARD_CELLS);
	out->hp = read16(m, BN6_NAVI_HP);
	out->max_hp = read16(m, BN6_NAVI_MAX_HP);
	out->base_hp = read16(m, BN6_NAVI_BASE_MAX_HP);
	out->attack = m->read8(m->context, BN6_NAVI_ATTACK);
	out->speed = m->read8(m->context, BN6_NAVI_SPEED);
	out->charge = m->read8(m->context, BN6_NAVI_CHARGE);
	out->regular_mb = m->read8(m->context, BN6_NAVI_REG);
	out->mega_limit = m->read8(m->context, BN6_NAVI_MEGA_LEVEL);
	out->giga_limit = m->read8(m->context, BN6_NAVI_GIGA_LEVEL);
	out->regular = m->read8(m->context, BN6_NAVI_FOLDER1_REG);
	out->tag[0] = m->read8(m->context, BN6_NAVI_FOLDER1_TAG);
	out->tag[1] = m->read8(m->context, BN6_NAVI_FOLDER1_TAG2);
	for (unsigned k = 0; k < ONLINE_FOLDERS; ++k)
		for (unsigned i = 0; i < BN6_FOLDER_ENTRIES; ++i) out->folders[k][i] = read16(m, folder + 2 * (k * BN6_FOLDER_ENTRIES + i));
	memset(out->regulars, 0xFF, sizeof out->regulars);
	memset(out->tags, 0xFF, sizeof out->tags);
	out->regulars[0] = out->regular;
	out->tags[0][0] = out->tag[0]; out->tags[0][1] = out->tag[1];
	out->regulars[1] = m->read8(m->context, BN6_NAVI_FOLDER2_REG);
	out->tags[1][0] = m->read8(m->context, BN6_NAVI_FOLDER2_TAG);
	out->tags[1][1] = m->read8(m->context, BN6_NAVI_FOLDER2_TAG2);
	for (unsigned i = 0; i < 5; ++i)
		if (snapshot_flag(m, BN6_FLAG_HEAT_CROSS + i)) out->crosses |= (uint8_t)(1u << i);
	out->souls = (uint8_t)souls;
	out->beast = snapshot_flag(m, BN6_FLAG_BEAST_OUT);
	return true;
}

static uint16_t bounded_depth(int depth) { return (uint16_t)(depth < 0 ? 0 : depth > UINT16_MAX ? UINT16_MAX : depth); }

void online_snapshot_card(const OnlineLoadout *navi, int depth, bool short_net, int best_depth, unsigned marks, OnlineProfile *out) {
	memset(out, 0, sizeof *out);
	out->hp = navi->hp; out->max_hp = navi->max_hp;
	/* NaviStats stores each level less one; the public card shows 1-5. */
	out->attack = navi->attack < 5 ? (uint8_t)(navi->attack + 1u) : 5;
	out->speed = navi->speed < 5 ? (uint8_t)(navi->speed + 1u) : 5;
	out->charge = navi->charge < 5 ? (uint8_t)(navi->charge + 1u) : 5;
	out->souls = navi->souls; out->crosses = navi->crosses;
	out->depth = bounded_depth(depth);
	unsigned act = out->depth ? ((out->depth - 1u) % CYCLE_LAYERS) / 3u + 1u : 0;
	/* The short net's second Nest at threat ten remains its fourth act. */
	if (short_net && out->depth >= SHORT_LAYERS) act = (SHORT_LAYERS - 1u) / 3u + 1u;
	out->act = (uint8_t)act;
	out->best_depth = bounded_depth(best_depth);
	out->marks = marks;
	for (unsigned i = 0; i < ONLINE_BOARD_CELLS; ++i) {
		unsigned slot = navi->grid[i];
		if (!slot || slot > BN6_NAVICUST_SLOTS) continue;
		const uint8_t *record = navi->board + (slot - 1u) * 8u;
		unsigned variant = record[0] | (unsigned)record[1] << 8;
		NaviShape shape;
		if (variant && variant < 47 * 4 && navicust_shape((int)variant, &shape)) out->board[i] = shape.color;
	}
}
