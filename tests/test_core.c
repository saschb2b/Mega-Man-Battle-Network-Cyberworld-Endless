/* ROM-free checks: hashing, decompression and map generation. */
#include <ctype.h>
#include <math.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "darkchips.h"
#include "crossselect.h"
#include "forms.h"
#include "loot_souls.h"
#include "soulbn4.h"
#include "soulpower.h"
#include "turned_aim.h"
#include "soulunite.h"
#include "data.h"
#include "game.h"
#include "net.h"
#include "net_arena.h"
#include "net_crosstalk.h"
#include "net_layouts.h"
#include "net_route.h"
#include "net_shapes.h"
#include "net_signature.h"
#include "layer_make.h"
#include "layer_objs.h"
#include "layer_make_record.h"   /* LAYER_MAKE_RECORD and its hash, from the build (tests/layer_make_hash.txt) */
#include "letters.h"
#include "navicust.h"
#include "pacing.h"
#include "pad_art.h"
#include "qr.h"
#include "rom.h"
#include "run.h"
#include "bracket.h"
#include "analytics.h"
#include "audio_pace.h"
#include "frame_pace.h"
#include "analytics_online.h"
#include "online_visit.h"
#include "area_src.h"
#include "tiles.h"
#include "backup.h"
#include "battle_data.h"
#include "lab_text.h"
#include "scripts.h"
#include "shop.h"
#include "test_backup.h"
#include "test_battle_field.h"
#include "test_chip_power.h"
#include "test_chip_worth.h"
#include "test_dark_prizes.h"
#include "test_discord.h"
#include "test_frame_pace.h"
#include "test_rom_file.h"
#include "test_rom_spare.h"
#include "test_den.h"
#include "test_emblems.h"
#include "test_keynote.h"
#include "test_mom.h"
#include "test_other.h"
#include "test_dream.h"
#include "test_duty_tab.h"
#include "test_programs.h"
#include "test_cartridge.h"
#include "test_games.h"
#include "test_ds_song.h"
#include "test_transfer_code.h"
#include "test_update.h"
#include "test_paint.h"
#include "test_stereo.h"
#include "test_voxel.h"
#include "chip_pool.h"
#include "guardians.h"
#include "npc_sprite.h"
#include "xguardian_bn4.h"
#include "launcher_roms.h"
#include "launcher_text.h"
#include "pick.h"
#include "fork_words.h"
#include "fork_panel.h"
#include "fork_read.h"
#include "legend.h"
#include "legend_lines.h"
#include "glitch_words.h"
#include "super_boss.h"
#include "home_words.h"
#include "call_words.h"
#include "camp.h"
#include "camp_words.h"
#include "xpeople.h"
#include "economy.h"
#include "jobs.h"
#include "album.h"
#include "jukebox_text.h"
#include "library_pages.h"
#include "loot.h"
#include "meta.h"
#include "meta_text.h"
#include "npc_lines.h"
#include "powers.h"
#include "rivals.h"
#include "save.h"
#include "save_blob.h"
#include "settings_line.h"
#include "lcd_frame.h"
#include "liberation_board.h"
#include "liberation_plan.h"
#include "sound_filter.h"
#include "sound_heard.h"
#include "super_lines.h"
#include "flags.h"
#include "mapslot.h"
#include "text.h"
#include "story.h"
#include "town.h"
#include "town_lines.h"
#include "townmath.h"
#include "touch_layout.h"
#include "padmap.h"
#include "fast_forward.h"
#include "feel.h"
#include "buttons.h"
#include "chips.h"
#include "claims.h"
#include "free_space_watch.h"
#include "xattack_grow.h"
#include "xchips.h"
#include "chip_entry.h"
#include "xchips_bn4_art.h"
#include "xchips_bn4.h"
#include "xchips_bn5.h"
#include "xchips_code.h"
#include "xchips_moved.h"
#include "xchips_pas.h"
#include "xchips_folder.h"
#include "xchips_record.h"
#include "xchips_registry.h"
#include "xchips_text.h"
#include "xchips_cells.h"
#include "soulkinds.h"
#include "xnavi.h"
#include "xnavi_bn4.h"
#include "xnavi_bn5.h"
#include "xsong.h"
#include "debug.h"
#include "emu.h"
#include "bytes.h"
#include "thumb_reloc.h"
#include "battle_rng.h"
#include "bn5.h"
#include "lz.h"
#include "xprograms.h"
#include "bn6.h"
#include "bn6_forms.h"
#include "bn6_panels.h"
#include "bn4.h"
#include "darkinvs_room.h"
#include "xpanels.h"
#include "visitor_families.h"
#include "visitors.h"
#include "grab_search.h"
#include "moved_facing.h"
#include "chip_targets.h"
#include "group_arc.h"
#include "group_endless.h"
#include "groups.h"
#include "xpanels_look.h"
#include "xsea.h"
#include "xvirus_bn4.h"
#include "xvirus_bn5.h"
#include "xvirus_dispatch.h"
#include "xvirus_families.h"
#include "xvirus_moved.h"
#include "xvirus_shim.h"
#include "soul_room.h"
#include "looks.h"
#include "looks_routes.h"
#include "extras.h"
#include "extras_text.h"
#include "season.h"
#include "soulcode.h"
#include "xnavi_sprites.h"

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* Minimal stand-ins for the engine pieces the generator links against. */
char g_data_dir[512] = ".";
Run run;
int run_debug_form;   /* (run.c's, which these tests do not link) */
Profile profile;
/* (data.h's question, as run.c answers it) */
bool chips_all_star(void) { return run_all_star(); }
/* (no ROM, so no other game's areas: each BN6 area draws itself, and its
 * guardian is the run's pick) */
int run_dress(int biome) { return biome; }
int run_guardian(int biome) { return run.boss_order[biome]; }
/* (what Lan promised the other MegaMan, camp_story.c: home_words.c asks) */
static bool promised_him;
bool camp_story_asks(void) { return promised_him; }
static bool scenes_told;
bool camp_story_told(int scene) { return scenes_told && scene; }
bool camp_story_clean(void) { return scenes_told; }
void camp_story_asked(void) { promised_him = false; }
/* (... and whether the lab waits for who went ahead of them) */
static bool went_ahead;
bool camp_story_door(void) { return went_ahead; }
/* Two dark forks when enabled, to test that the radio roll keeps off them. */
bool run_dark_act(int act) { return run_extra(EXTRA_LIBERATION) && (act == 2 || act == 3); }
static uint32_t rng_s = 1;
/* (as the game's: the seed mixed first) */
void rng_seed(uint32_t s) {
	s += 0x9E3779B9u;
	s ^= s >> 16; s *= 0x85EBCA6Bu;
	s ^= s >> 13; s *= 0xC2B2AE35u;
	s ^= s >> 16;
	rng_s = s ? s : 0x9E3779B9u;
}
uint32_t rng_state(void) { return rng_s; }
void rng_restore(uint32_t s) { rng_s = s ? s : 0x9E3779B9u; }
uint32_t rng_next(void) { uint32_t x = rng_s; x ^= x << 13; x ^= x >> 17; x ^= x << 5; return rng_s = x; }
int rng_range(int lo, int hi) { return hi <= lo ? lo : lo + (int)(rng_next() % (uint32_t)(hi - lo + 1)); }
/* (the talk's pieces need no saves or game flags here; the flags set are
 * noted, for the powers a battle gives: test_beast) */
static int flags_set[16], nflags_set;
void flag_set(int flag) { if (nflags_set < 16) flags_set[nflags_set++] = flag; }
static bool flag_was_set(int flag) {
	for (int i = 0; i < nflags_set; ++i)
		if (flags_set[i] == flag) return true;
	return false;
}
bool flag_get(int flag) { (void)flag; return false; }
void flag_clear(int flag) { (void)flag; }
/* (no saves here but the run's battle data, kept in memory: its tally read back as a checkpoint's) */
static struct { uint8_t bytes[1024]; size_t n; uint32_t magic; } data_blob;
bool save_write_blob(const char *name, uint32_t magic, const void *data, size_t n) {
	if (strcmp(name, "run.data") || n > sizeof data_blob.bytes) return false;
	memcpy(data_blob.bytes, data, n);
	data_blob.n = n;
	data_blob.magic = magic;
	return true;
}
bool save_read_blob(const char *name, uint32_t magic, void *data, size_t n) {
	if (strcmp(name, "run.data") || !data_blob.n || data_blob.magic != magic || data_blob.n != n) return false;
	memcpy(data, data_blob.bytes, n);
	return true;
}
bool save_read_blob_upto(const char *name, uint32_t magic, void *data, size_t n) { (void)name; (void)magic; (void)data; (void)n; return false; }
uint32_t mapslot_alloc(const void *bytes, int len) { (void)bytes; (void)len; return 0; }
/* (another game's songs: no core to copy them into) */
void emu_write_audio(uint32_t addr, const void *data, const void *shared, size_t len) { (void)shared; emu_write(addr, data, len); }
void emu_write(uint32_t addr, const void *data, size_t len) { (void)addr; (void)data; (void)len; }
void emu_read_bytes(uint32_t addr, uint8_t *out, uint32_t len) { (void)addr; memset(out, 0, len); }
/* (a made-up sprite list at FAKE_SPRITES for npc_sprite.c's reader, test_npc_sprite; nothing anywhere else) */
#define FAKE_SPRITES 0x08F00000u
static uint8_t fake_sprites[0x200];
uint8_t emu_read8(uint32_t addr) { return addr - FAKE_SPRITES < sizeof fake_sprites ? fake_sprites[addr - FAKE_SPRITES] : 0; }
uint32_t emu_read32(uint32_t addr) {
	return addr - FAKE_SPRITES <= sizeof fake_sprites - 4 ? (uint32_t)emu_read8(addr) | (uint32_t)emu_read8(addr + 1) << 8 |
		(uint32_t)emu_read8(addr + 2) << 16 | (uint32_t)emu_read8(addr + 3) << 24 : 0;
}
bool emu_debug_on(void) { return false; }
/* (a request's chip: no ROM's pools here) */
int roll_chip(int depth, int bonus_tier, char *code) { (void)depth; (void)bonus_tier; *code = 'A'; return 1; }
char loot_fit_code(int id, char code, bool always) { (void)id; (void)always; return code; }
void emu_write32(uint32_t addr, uint32_t v) { (void)addr; (void)v; }
void emu_write8(uint32_t addr, uint8_t v) { (void)addr; (void)v; }   /* (scripts.c's chat marks: test_heal_again links it) */
/* (the meta layer and a run's start words: no saves, chip pools or town) */
void profile_save(void) {}
int chip_pool_class(int rom_id) { (void)rom_id; return -1; }
int chip_pool_class_count(int cls) { (void)cls; return 0; }
bool chip_pool_older(int rom_id) { (void)rom_id; return false; }
int chip_pool_tier(int rom_id) { (void)rom_id; return -1; }
bool town_after_abandon;
int town_call;
/* (a face in a mood is the player's BN5 cartridge's, xpeople.c: his plain one) */
int xpeople_face(int face, char mood) { (void)mood; return face; }
/* (the older net's chips' share, home's requests' rolls; BN6's stages by depth) */
int loot_older_share, loot_older_net;
int loot_stage_allowed(int depth) { return depth > 12 ? 2 : depth > 6 ? 1 : 0; }

/* MegaMan's looks in the profile (src/core/looks*.c, docs/game/looks.md):
 * a fresh profile's, ownership, the slots, the bytes a save keeps read back,
 * and a profile saved before looks were kept */
static void test_looks(void) {
	Profile keep = profile;
	memset(&profile, 0, sizeof profile);
	looks_profile_loaded();
	CHECK(looks_owned(LOOK_CLASSIC) && !looks_owned(LOOK_UNDERNET) && looks_slot() == 0, "a fresh profile owns Classic alone, slot 0");
	Look w = looks_worn(), plain = look_plain();
	CHECK(!memcmp(&w, &plain, sizeof w) && look_valid(&w), "a fresh profile wears BN6's own colours");
	CHECK(looks_grant(LOOK_UNDERNET) && !looks_grant(LOOK_UNDERNET) && looks_owned(LOOK_UNDERNET), "a palette granted once");
	CHECK(!looks_grant(LOOK_CLASSIC) && !looks_grant(LOOK_PALETTES) && !looks_grant(-1), "Classic and no palette are not granted");
	Look l = { { LOOK_UNDERNET, LOOK_CLASSIC, LOOK_NONE }, { 3, 15, LOOK_NONE } };
	CHECK(looks_set(1, &l), "a look set");
	looks_select(1);
	w = looks_worn();
	CHECK(looks_slot() == 1 && !memcmp(&w, &l, sizeof w), "the slot selected is worn");
	Look bad = l;
	bad.palette[0] = LOOK_PALETTES;
	CHECK(!look_valid(&bad) && !looks_set(0, &bad), "a palette past the last refused");
	bad = l;
	bad.colour[1] = LOOK_COLOURS;
	CHECK(!look_valid(&bad), "a colour past the last refused");
	bad = l;
	bad.colour[2] = 0;
	CHECK(!look_valid(&bad) && !looks_set(3, &l), "a channel half LOOK_NONE refused, and a slot past the last");
	Look parsed;
	CHECK(looks_parse("11.0,-,5.15", &parsed) && parsed.palette[0] == LOOK_GLITCH && parsed.palette[1] == LOOK_NONE &&
	      parsed.colour[1] == LOOK_NONE && parsed.colour[2] == 15, "the dev switch's look read");
	CHECK(looks_parse("3.2", &parsed) && parsed.palette[1] == LOOK_NONE, "a dev look of one channel");
	CHECK(!looks_parse("13.0", &parsed) && !looks_parse("1.16", &parsed) && !looks_parse("1.2,x", &parsed) && !looks_parse("1.2,3.4,5.6,7.8", &parsed),
	      "words that are no look refused");
	/* (the bytes a save writes, read back as profile_load reads them) */
	static uint8_t bytes[sizeof(Profile)];
	memcpy(bytes, &profile, sizeof profile);
	memset(&profile, 0, sizeof profile);
	memcpy(&profile, bytes, sizeof profile);
	looks_profile_loaded();
	w = looks_get(1);
	CHECK(looks_owned(LOOK_UNDERNET) && looks_slot() == 1 && !memcmp(&w, &l, sizeof w), "the looks read back as saved");
	/* (issue #998: a palette granted is unseen until the screen's cursor reaches it) */
	CHECK(looks_unseen(LOOK_UNDERNET) && looks_any_unseen() && !looks_unseen(LOOK_CLASSIC) && !looks_unseen(LOOK_GREGAR),
	      "a palette granted is unseen, Classic and one not owned are not");
	looks_see(LOOK_UNDERNET);
	CHECK(!looks_unseen(LOOK_UNDERNET) && !looks_any_unseen(), "a palette seen is unseen no longer");
	CHECK(looks_grant(LOOK_SKY) && looks_unseen(LOOK_SKY), "the next palette granted is unseen");
	/* (a profile saved before the unseen palettes were kept: its 1676 bytes, the rest zero) */
	memcpy(bytes, &profile, sizeof profile);
	memset(bytes + 1676, 0, sizeof bytes - 1676);
	memcpy(&profile, bytes, sizeof profile);
	looks_profile_loaded();
	CHECK(looks_owned(LOOK_SKY) && looks_owned(LOOK_UNDERNET) && !looks_any_unseen(), "an old profile reads every palette seen");
	/* (a profile saved before looks: its 1124 bytes, the rest zero, its
	 * last two bytes the struct's padding then, which may hold anything) */
	memset(bytes + 1124, 0, sizeof bytes - 1124);
	bytes[1122] = bytes[1123] = 0xFF;
	memcpy(&profile, bytes, sizeof profile);
	looks_profile_loaded();
	w = looks_worn();
	CHECK(looks_owned(LOOK_CLASSIC) && !looks_owned(LOOK_UNDERNET) && looks_slot() == 0 && !memcmp(&w, &plain, sizeof w),
	      "an old profile reads as Classic owned and BN6's own colours");
	for (int p = 0; p < LOOK_PALETTES; ++p) {
		CHECK(looks_palette_name(p)[0], "palette %d named", p);
		int distinct = 0;
		for (int i = 0; i < LOOK_COLOURS; ++i) {
			int j = 0;
			while (j < i && looks_colour(p, j) != looks_colour(p, i)) ++j;
			distinct += j == i;
		}
		CHECK(distinct == LOOK_COLOURS, "palette %d's sixteen colours differ (%d)", p, distinct);
	}
	profile = keep;
}

/* The Nebula palette (src/core/looks_routes.c): one of BN5's Darkloids
 * deleted, on his board (his version noted, no rival's record) or as a
 * guardian; any other Navi's version is noted as he is met, and is none */
static void test_nebula_earned(void) {
	Profile keep = profile;
	const unsigned nebula = 1u << LOOK_NEBULA;
	for (int how = 0; how < 2; ++how)
		for (int navi = 1; navi < RIVAL_NAVIS; ++navi) {
			memset(&profile, 0, sizeof profile);
			looks_profile_loaded();
			rivals_load();
			CHECK(!(looks_milestones() & nebula) && !looks_owned(LOOK_NEBULA), "no Darkloid deleted, no Nebula colours");
			if (how) rival_result(navi, RIVAL_MEGAMAN_WON, NULL, 1);
			else profile.lab_navi_versions[navi] = 1;
			unsigned got = looks_milestones();
			CHECK(!!(got & nebula) == guardian_darkloid(navi) && looks_owned(LOOK_NEBULA) == guardian_darkloid(navi),
			      "navi %d %s: the Nebula colours %s", navi, how ? "beaten" : "noted in the Battle Lab", got & nebula ? "given" : "not given");
			CHECK(!(looks_milestones() & nebula), "the Nebula colours given once");
		}
	rivals_load();
	profile = keep;
}

static void test_sha1(void) {
	char hex[41];
	sha1_hex((const uint8_t *)"abc", 3, hex);
	CHECK(!strcmp(hex, "a9993e364706816aba3e25717850c26c9cd0d89d"), "sha1(abc) = %s", hex);
	sha1_hex((const uint8_t *)"", 0, hex);
	CHECK(!strcmp(hex, "da39a3ee5e6b4b0d3255bfef95601890afd80709"), "sha1('') = %s", hex);
	static uint8_t block[1000];
	memset(block, 'a', sizeof block);
	sha1_hex(block, 1000, hex);
	CHECK(!strcmp(hex, "291e9a6c66994949b57ba5e650361e98fc36b1ba"), "sha1(a*1000) = %s", hex);
}

static void test_lz77(void) {
	/* "ABCABCABCABCX": 3 literals, one back-reference (len 9, dist 3), 1 literal */
	const uint8_t src[] = { 0x10, 13, 0, 0, 0x10, 'A', 'B', 'C', 0x60, 0x02, 'X' };
	size_t n;
	uint8_t *out = lz77_decompress(src, sizeof src, &n);
	CHECK(out && n == 13 && !memcmp(out, "ABCABCABCABCX", 13), "lz77 decode");
	free(out);
	uint8_t padded[sizeof src + 2] = { 0 };
	memcpy(padded, src, sizeof src);
	CHECK(lz77_span(padded, sizeof padded) == sizeof src, "lz77 span excludes padding");
	for (size_t cut = 0; cut < sizeof src; ++cut) CHECK(!lz77_span(src, cut), "lz77 rejects a cut at %zu", cut);
	const uint8_t bad[] = { 0x10, 8, 0, 0, 0x80, 0x00, 0x05 };
	CHECK(!lz77_span(bad, sizeof bad), "lz77 span rejects an impossible distance");
	CHECK(lz77_decompress(bad, sizeof bad, &n) == NULL, "lz77 rejects a reference before any output");
	/* (fuzzed, under the tests' sanitizers: 20000 blocks of random bytes
	 * behind its header, and every cut of the good one; a read or write
	 * out of bounds fails the run, issue #19) */
	static uint8_t junk[4096];
	uint32_t x = 0x2545F491u;
	for (int i = 0; i < 20000; ++i) {
		size_t len = 4 + (size_t)(i % 97) * 40;
		for (size_t k = 0; k < len; ++k) { x ^= x << 13; x ^= x >> 17; x ^= x << 5; junk[k] = (uint8_t)x; }
		junk[0] = 0x10;
		junk[3] = 0;   /* (a declared size under 64 KB) */
		free(lz77_decompress(junk, len, &n));
	}
	for (size_t cut = 0; cut < sizeof src; ++cut) free(lz77_decompress(src, cut, &n));
}

/* Whether a teleport's two pads count as joined, as its warp joins them
 * (gaps_bridge's, where the layer's far pad is an island of its own). */
static bool teleport_joined;

static int reachable_cells(int sx, int sy, uint8_t seen[MAP_H][MAP_W]) {
	static int16_t qx[MAP_W * MAP_H], qy[MAP_W * MAP_H];
	memset(seen, 0, MAP_W * MAP_H);
	int h = 0, t = 0, n = 0;
	qx[t] = (int16_t)sx; qy[t++] = (int16_t)sy;
	seen[sy][sx] = 1;
	while (h < t) {
		int x = qx[h], y = qy[h++];
		n += layer.cell[y][x] == C_PATH;
		static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
		for (int k = 0; k < 5; ++k) {
			int nx = k < 4 ? x + d[k][0] : -1, ny = k < 4 ? y + d[k][1] : -1;
			/* (and from one teleport pad to the other) */
			for (int p = 0; k == 4 && teleport_joined && p < 2; ++p)
				if (x == layer.teleport_x[p] && y == layer.teleport_y[p]) { nx = layer.teleport_x[!p]; ny = layer.teleport_y[!p]; }
			if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H || seen[ny][nx] || layer.cell[ny][nx] != C_PATH) continue;
			seen[ny][nx] = 1;
			qx[t] = (int16_t)nx; qy[t++] = (int16_t)ny;
		}
	}
	return n;
}

/* The arena's way in quiet back to its antechamber (boss.c's door_quiet
 * holds random battles off arena_approach's panels while the guardian
 * waits: a playtester met one on the bridge, session 64): every panel of
 * the bridge from the arena's door (wx, wy) back into the antechamber's
 * box is on it, and the arena's own are not. */
static void check_approach(uint32_t seed, int wx, int wy) {
	const Room *r = &layer.rooms[layer.ante], *a = &layer.rooms[layer.arena];
	int back = (layer.arena_dir + 2) % 4, x = wx, y = wy, steps = 0;
	#define ON_MAP(x, y) ((x) >= 0 && (y) >= 0 && (x) < MAP_W && (y) < MAP_H)
	while (ON_MAP(x, y) && layer.cell[y][x] == C_PATH && !(x >= r->x && x < r->x + r->w && y >= r->y && y < r->y + r->h) && steps++ < 16) {
		CHECK(arena_approach(x, y), "seed %u: the bridge's panel %d %d is off the arena's approach", seed, x, y);
		x += dir_dx[back];
		y += dir_dy[back];
	}
	CHECK(ON_MAP(x, y) && layer.cell[y][x] == C_PATH && arena_approach(x, y), "seed %u: the bridge does not lead back into the antechamber", seed);
	#undef ON_MAP
	CHECK(!arena_approach(a->ax, a->ay), "seed %u: the arena's middle is on its approach", seed);
}

/* MegaMan's place to meet the guardian (guardian_stand; docs/game/bosses/sequence.md, the
 * sequence): at his height on the screen and turned to him, on the arena's
 * floor under his feet, on the side the bridge comes in from (nearer the
 * antechamber than the place across the guardian), whichever way the
 * arena is entered. */
static void check_stand(uint32_t seed, int spread) {
	const Room *a = &layer.rooms[layer.arena], *r = &layer.rooms[layer.ante];
	int sx, sy;
	int face = guardian_stand(layer.arena_dir, 0, 0, spread, &sx, &sy);
	CHECK(sx == sy && (sx > 0 ? face == GUARDIAN_FACE_LEFT : face == GUARDIAN_FACE_RIGHT) && (sx > 0 ? sx : -sx) == spread,
		"seed %u: the place beside the guardian is off his height, or MegaMan is turned away", seed);
	/* (a panel is 32 world units, grid x world +Y and grid y world -X; the
	 * panels under his feet, a third of a panel round the point) */
	double gx = a->ax + sy / 32.0, gy = a->ay - sx / 32.0;
	for (int py = (int)floor(gy + 0.17); py <= (int)floor(gy + 0.83); ++py)
		for (int px = (int)floor(gx + 0.17); px <= (int)floor(gx + 0.83); ++px)
			CHECK(px >= a->x && px < a->x + a->w && py >= a->y && py < a->y + a->h && layer.cell[py][px] == C_PATH,
				"seed %u: the place beside the guardian is off his arena's floor at %d %d", seed, px, py);
	double nx = gx - r->ax, ny = gy - r->ay, fx = 2 * a->ax - gx - r->ax, fy = 2 * a->ay - gy - r->ay;
	CHECK(nx * nx + ny * ny < fx * fx + fy * fy, "seed %u: the place beside the guardian is across him from the bridge", seed);
}

/* The only way to the pad is through the barrier. No floor beside
 * either panel or beyond the warp, even on a super boss's smaller arena. */
static void check_passage(uint32_t seed, const Room *room, const NetBlock *gate) {
	int d = layer.arena_dir, dx = dir_dx[d], dy = dir_dy[d];
	int x = room->ax + dx * (room->w / 2 + 1), y = room->ay + dy * (room->h / 2 + 1);
	CHECK(gate && gate->dir == d && gate->x == x && gate->y == y && gate->rx == x + dx && gate->ry == y + dy,
		"seed %u: the arena's barrier and pad are off its line", seed);
	for (int k = 0; k < 2; ++k) {
		int px = x + k * dx, py = y + k * dy;
		CHECK(floor_at(px, py) && !floor_at(px + dy, py + dx) && !floor_at(px - dy, py - dx),
			"seed %u: the exit path at %d %d is missing or can be walked around", seed, px, py);
	}
	CHECK(!floor_at(x + 2 * dx, y + 2 * dy), "seed %u: floor past the arena's exit", seed);
}

/* One way in, the guardian in the middle and a guarded way out. */
static void check_arena(uint32_t seed) {
	const Room *a = &layer.rooms[layer.arena];
	const NetBlock *gate = layer_block(ARENA_SLOT);
	check_passage(seed, a, gate);
	int ways = 0, wx = -1, wy = -1;
	for (int y = a->y - 1; y <= a->y + a->h; ++y)
		for (int x = a->x - 1; x <= a->x + a->w; ++x) {
			bool inside = x >= a->x && x < a->x + a->w && y >= a->y && y < a->y + a->h;
			bool corner = (x < a->x || x >= a->x + a->w) && (y < a->y || y >= a->y + a->h);
			if (gate && x == gate->x && y == gate->y) continue;
			if (!inside && !corner && layer.cell[y][x] == C_PATH) { ++ways; wx = x; wy = y; }
		}
	CHECK(ways == 1, "seed %u: the arena has %d ways in", seed, ways);
	if (ways == 1 && layer.ante >= 0) check_approach(seed, wx, wy);
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		bool inside = (int)o->x >= a->x && (int)o->x < a->x + a->w && (int)o->y >= a->y && (int)o->y < a->y + a->h;
		if (o->type == OBJ_BOSS) CHECK((int)o->x == a->ax && (int)o->y == a->ay, "seed %u: the guardian is off the arena's middle", seed);
		else if (o->type == OBJ_EXIT || o->type == OBJ_RETURN) CHECK(gate && (int)o->x == gate->rx && (int)o->y == gate->ry, "seed %u: the pad is off its path", seed);
		else CHECK(!inside, "seed %u: object type %d in the arena", seed, o->type);
	}
	CHECK(layer.ante >= 0 && layer.ante != layer.arena, "seed %u: no antechamber", seed);
	if (layer.ante >= 0) {
		check_stand(seed, guardian_spread(layer.boss_navi));
		/* Even a fallback square has to fit a legend's widest stand. */
		check_stand(seed, guardian_spread(GUARDIAN_NEBULA_GREY));
	}
}

/* Whether (x, y) is beside a panel-wide stretch of floor: a walkway's
 * mouth, where a navi stands in the way on */
static bool beside_narrow(int x, int y) {
	static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
	for (int k = 0; k < 4; ++k) {
		int nx = x + d[k][0], ny = y + d[k][1];
		if (nx < 1 || ny < 1 || nx >= MAP_W - 1 || ny >= MAP_H - 1 || layer.cell[ny][nx] != C_PATH) continue;
		int ax = d[k][1], ay = d[k][0];   /* across the step */
		if (layer.cell[ny + ay][nx + ax] != C_PATH && layer.cell[ny - ay][nx - ax] != C_PATH) return true;
	}
	return false;
}

/* A kit as the surface areas' (stairs both ways, a two-panel counter each
 * way) with every sprite prop, and one with none of them. */
static const LayerKit kit = { 3u, 32, { 2, 2 }, 0xFFu, true, true, 0xFu };
static const LayerKit undernet_kit = { 3u, 32, { 2, 2 }, 1u << LOOK_STATUE | 1u << LOOK_BRAZIER, true, true, 0xFu };
static const LayerKit flat = { 0u, 0, { 0, 0 }, 0u, false };

/* A counter's cells: the aisle behind it (d 0), its own (1) and the floor
 * before it (2), t along its run. */
static void counter_cell(const NetProp *p, int t, int d, int *x, int *y) {
	*x = p->faces == FACES_X ? p->x - 1 + d : p->x + t;
	*y = p->faces == FACES_X ? p->y + t : p->y - 1 + d;
}

/* Whether a floor lies a panel's gap in front of (x, y), down-left or
 * down-right on the screen: the cell's own wall hides the gap, and from
 * that floor what stands here looks a step away */
static bool behind_gap(int x, int y) {
	return (x + 2 < MAP_W && layer.cell[y][x + 1] == C_VOID && layer.cell[y][x + 2] == C_PATH) ||
		(y + 2 < MAP_H && layer.cell[y + 1][x] == C_VOID && layer.cell[y + 2][x] == C_PATH);
}

/* Whether (x, y) stands in line with a walkway, straight on from it across
 * the floor between: the way across a platform MegaMan runs, and on the
 * comps' and homepages' maps their stripe of walkway floor, which runs on
 * through as much platform as lies on both its sides (a Net Dealer on one
 * stood where a playtester ran back and forth, two sidesteps round him
 * each time). */
static bool in_way_line(int x, int y) {
	static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
	for (int k = 0; k < 4; ++k) {
		int dx = d[k][0], dy = d[k][1], ax = dy, ay = dx;   /* (ax, ay) across the line */
		for (int nx = x + dx, ny = y + dy; nx >= 1 && ny >= 1 && nx < MAP_W - 1 && ny < MAP_H - 1 && layer.cell[ny][nx] == C_PATH;
		     nx += dx, ny += dy)
			if (layer.cell[ny + ay][nx + ax] != C_PATH && layer.cell[ny - ay][nx - ax] != C_PATH) return true;
	}
	return false;
}

/* The walk from room `from`'s anchor to the nearest panel beside an object
 * of `type`, -1 none. */
static int walk_to(int from, int type) {
	static int16_t dist[MAP_H][MAP_W];
	static int16_t qx[MAP_W * MAP_H], qy[MAP_W * MAP_H];
	memset(dist, -1, sizeof dist);
	int h = 0, t = 0;
	qx[t] = (int16_t)layer.rooms[from].ax; qy[t++] = (int16_t)layer.rooms[from].ay;
	dist[qy[0]][qx[0]] = 0;
	while (h < t) {
		int x = qx[h], y = qy[h++];
		for (int i = 0; i < layer.nobj; ++i)
			if (layer.obj[i].type == type && abs((int)layer.obj[i].x - x) <= 1 && abs((int)layer.obj[i].y - y) <= 1) return dist[y][x];
		static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
		for (int k = 0; k < 4; ++k) {
			int nx = x + d[k][0], ny = y + d[k][1];
			if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H || dist[ny][nx] >= 0 || layer.cell[ny][nx] != C_PATH) continue;
			dist[ny][nx] = (int16_t)(dist[y][x] + 1);
			qx[t] = (int16_t)nx; qy[t++] = (int16_t)ny;
		}
	}
	return -1;
}

/* Rush's gaps as floor (Rush lying there) or void again; and a teleport
 * island's pair joined by a line of floor, as the teleport joins them
 * (cells marked 4, back to void after). */
static void gaps_bridge(bool on) {
	for (int g = 0; g < layer.ngaps; ++g)
		for (int k = 1; k <= layer.gap[g].len; ++k)
			layer.cell[layer.gap[g].y + dir_dy[layer.gap[g].dir] * k][layer.gap[g].x + dir_dx[layer.gap[g].dir] * k] = on ? C_PATH : C_VOID;
	/* (an invisible path's panels are floor to the map, issue #46) */
	for (int g = 0; g < layer.npaths; ++g)
		for (int k = 1; k <= layer.path[g].len; ++k)
			layer.cell[layer.path[g].y + dir_dy[layer.path[g].dir] * k][layer.path[g].x + dir_dx[layer.path[g].dir] * k] = on ? C_PATH : C_VOID;
	/* (a teleport island's pad reached by the warp from the other: a way
	 * laid over the void between them, straight then across, had run
	 * through a Mr.Prog by the near pad, and the island counted as cut) */
	teleport_joined = on && layer.teleport_island;
}

/* Whether room r is a Rush gap's island, or a teleport's. */
static bool island_room(int r) {
	if (layer.teleport_island && layer.rooms[r].ax == layer.teleport_x[0] && layer.rooms[r].ay == layer.teleport_y[0]) return true;
	for (int g = 0; g < layer.ngaps + layer.npaths; ++g) {
		const NetGap *p = g < layer.ngaps ? &layer.gap[g] : &layer.path[g - layer.ngaps];
		int mx = p->x + dir_dx[p->dir] * (p->len + 2), my = p->y + dir_dy[p->dir] * (p->len + 2);
		if (layer.rooms[r].ax == mx && layer.rooms[r].ay == my) return true;
	}
	return false;
}

static int gap_layers, gap_panels, teleport_layers, teleport_islands, block_layers, block_kinds[BLOCK_NUMBER + 1], tellers;

/* A Link Navi obstacle (issue #42): in a walkway's first panel off the way;
 * closed, the exit is still reached and the pocket behind it holds its one
 * Mystery Data and nothing else. */
/* Whether a navi stands within `reach` panels of (x, y): near a set
 * piece's A (a cube's or an obstacle's mouth, a Rush stand), the engine's
 * A turned to him (it turns to a navi within 52 units first; a P-Code's
 * teller beside its cube took the cube's A). */
static bool talker_near(int x, int y, int reach) {
	for (int i = 0; i < layer.nobj; ++i) {
		int t = layer.obj[i].type;
		if (t == OBJ_WARP_IN || t == OBJ_EXIT || t == OBJ_MYSTERY || t == OBJ_RETURN || (t == OBJ_TRAIN && !layer.obj[i].solid)) continue;
		if (abs((int)layer.obj[i].x - x) <= reach && abs((int)layer.obj[i].y - y) <= reach) return true;
	}
	return false;
}

/* The walk from (sx, sy) to (tx, ty) in panels, -1 none. */
static int walk_between(int sx, int sy, int tx, int ty) {
	static int16_t qx[MAP_W * MAP_H], qy[MAP_W * MAP_H], dist[MAP_H][MAP_W];
	for (int y = 0; y < MAP_H; ++y) for (int x = 0; x < MAP_W; ++x) dist[y][x] = -1;
	int h = 0, t = 0;
	qx[t] = (int16_t)sx; qy[t++] = (int16_t)sy;
	dist[sy][sx] = 0;
	while (h < t) {
		int x = qx[h], y = qy[h++];
		if (x == tx && y == ty) return dist[y][x];
		for (int k = 0; k < 4; ++k) {
			int nx = x + dir_dx[k], ny = y + dir_dy[k];
			if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H || dist[ny][nx] >= 0 || layer.cell[ny][nx] != C_PATH) continue;
			dist[ny][nx] = (int16_t)(dist[y][x] + 1);
			qx[t] = (int16_t)nx; qy[t++] = (int16_t)ny;
		}
	}
	return -1;
}

static int pieces_crowded, teller_walk_min = 1 << 20, tellers_near, blocks_backwards;

static void blocks_check(uint32_t seed, int depth, const NetObj *start, uint8_t seen[MAP_H][MAP_W]) {
	if (!layer.nblocks) return;
	++block_layers;
	tellers += layer.teller > 0;
	for (int b = 0; b < layer.nblocks; ++b) {
		const NetBlock *k = &layer.block[b];
		block_kinds[k->kind]++;
		/* (the Undernet's doors, issue #47: a number door counts the
		 * layer's braziers; a skull door's WWW-ID is sold before it) */
		CHECK(k->kind != BLOCK_NUMBER || layer.braziers >= 2, "seed %u: a number door with %d braziers", seed, layer.braziers);
		CHECK(k->kind != BLOCK_SKULL || (layer.kind == LAYER_NORMAL && layer_in_act(depth) > 0), "seed %u: a skull door before its act's dealer", seed);
		pieces_crowded += talker_near(k->x, k->y, 3);
		CHECK(!layer_on_way(k->x, k->y), "seed %u: an obstacle on the way", seed);
		layer.cell[k->y][k->x] = C_VOID;
		reachable_cells((int)start->x, (int)start->y, seen);
		layer.cell[k->y][k->x] = C_PATH;
		if (k->kind == BLOCK_PCODE) {
			const NetObj *t = layer.teller > 0 && layer.teller <= layer.nobj ? &layer.obj[layer.teller - 1] : NULL;
			CHECK(t && t->type == OBJ_NPC && seen[(int)t->y][(int)t->x], "seed %u: no reachable Navi knows the P-Code with the cube shut", seed);
			if (t) {
				int w = walk_between(k->x, k->y, (int)t->x, (int)t->y);
				if (w < teller_walk_min) teller_walk_min = w;
				tellers_near += w < 8;
			}
		}
		/* (its pocket ahead of it, the floor before it the arrival's: the
		 * walls BN6 lays for a cube or an obstacle hold MegaMan back from
		 * the floor before them alone, and one facing out let him walk in
		 * and never out, issue #111) */
		blocks_backwards += !seen[k->y - dir_dy[k->dir]][k->x - dir_dx[k->dir]] || seen[k->y + dir_dy[k->dir]][k->x + dir_dx[k->dir]];
		int held = 0;
		for (int i = 0; i < layer.nobj; ++i) {
			const NetObj *o = &layer.obj[i];
			if (o->type == OBJ_EXIT || o->type == OBJ_RETURN || o->type == OBJ_BOSS) CHECK(seen[(int)o->y][(int)o->x], "seed %u: the way needs an obstacle cleared", seed);
			if (!seen[(int)o->y][(int)o->x] && layer.cell[(int)o->y][(int)o->x] == C_PATH && !(o->x == k->x + 0.5f && o->y == k->y + 0.5f))
				held += o->type == OBJ_MYSTERY ? 1 : 100;
		}
		/* (a teleport's island or a Rush island holds its own) */
		if (!layer.ngaps && !layer.npaths && !layer.teleport_island) CHECK(held == 1, "seed %u: an obstacle's pocket holds %d", seed, held);
	}
}

/* A teleport pair (issue #44): one panel where a long detour ends, or a pad
 * of its own past the void, and one two to six off the way, never on it;
 * floor all round each and nothing standing there (the gem's, the
 * trigger's); the island's one data on its bottom corner, two panels below
 * the gem, straight on from where MegaMan lands (anywhere round the gem,
 * the way to it crossed the gem's trigger, which beamed him back). */
static void teleports_check(uint32_t seed) {
	if (!layer.nteleports) return;
	++teleport_layers;
	teleport_islands += layer.teleport_island;
	for (int k = 0; k < 2; ++k) {
		int x = layer.teleport_x[k], y = layer.teleport_y[k], held = 0;
		for (int dy = -1; dy <= 1; ++dy)
			for (int dx = -1; dx <= 1; ++dx) {
				CHECK(layer.cell[y + dy][x + dx] == C_PATH && !layer_on_way(x + dx, y + dy), "seed %u: a teleport without floor round it, or by the way", seed);
				for (int i = 0; i < layer.nobj; ++i)
					if ((int)layer.obj[i].x == x + dx && (int)layer.obj[i].y == y + dy) ++held;
			}
		CHECK(held == 0, "seed %u: a teleport's pad holds %d", seed, held);
	}
	bool data = false;
	for (int i = 0; i < layer.nobj && layer.teleport_island; ++i)
		data |= layer.obj[i].type == OBJ_MYSTERY && (int)layer.obj[i].x == layer.teleport_x[0] + 2 && (int)layer.obj[i].y == layer.teleport_y[0] + 2;
	CHECK(data == layer.teleport_island, "seed %u: a teleport island without its data below the gem", seed);
	int da = layer_detour(layer.teleport_x[0], layer.teleport_y[0]), db = layer_detour(layer.teleport_x[1], layer.teleport_y[1]);
	CHECK((layer.teleport_island ? da < 0 : da >= 7) && db >= 2 && db <= 6, "seed %u: a teleport pair %d and %d off the way", seed, da, db);
}

/* The way never needs Rush: the exit (or the guardian) is reached with
 * every gap open; each gap's stand stands off the way, and its island,
 * reached only past it, holds its one Mystery Data. */
static void gaps_check(uint32_t seed, const NetObj *start, uint8_t seen[MAP_H][MAP_W]) {
	if (!layer.ngaps) return;
	++gap_layers;
	CHECK(!layer.boss_layer, "seed %u: a Rush gap before a guardian", seed);
	reachable_cells((int)start->x, (int)start->y, seen);
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		if (o->type == OBJ_EXIT || o->type == OBJ_RETURN) CHECK(seen[(int)o->y][(int)o->x], "seed %u: the exit needs Rush", seed);
	}
	for (int g = 0; g < layer.ngaps; ++g) {
		const NetGap *p = &layer.gap[g];
		gap_panels += p->len;
		pieces_crowded += talker_near(p->x, p->y, 3);
		CHECK(p->len >= 1 && p->len <= 3, "seed %u: a gap of %d panels", seed, p->len);
		CHECK(!layer_on_way(p->x, p->y), "seed %u: a gap's stand on the way", seed);
		int mx = p->x + dir_dx[p->dir] * (p->len + 2), my = p->y + dir_dy[p->dir] * (p->len + 2), held = 0;
		CHECK(!seen[my][mx], "seed %u: an island reached without Rush", seed);
		for (int i = 0; i < layer.nobj; ++i)
			if (abs((int)layer.obj[i].x - mx) <= 1 && abs((int)layer.obj[i].y - my) <= 1) held += layer.obj[i].type == OBJ_MYSTERY ? 1 : 100;
		CHECK(held == 1, "seed %u: an island holds %d", seed, held);
	}
}

/* An arrow lane (issue #43): from free ground floor a long detour off the
 * way, its panels floor with the void beside each, to free ground floor by
 * the way, where the ride ends; never on the way, and the way never needs
 * it; one way only (layer_step_ok). */
static int lane_layers, lane_panels, lane_saved, lane_planned;

static void lanes_check(uint32_t seed, const NetObj *start, uint8_t seen[MAP_H][MAP_W]) {
	for (int i = 0; i < layer.nlanes; ++i) {
		const NetLane *l = &layer.lane[i];
		int sx = dir_dx[(l->dir + 1) % 4], sy = dir_dy[(l->dir + 1) % 4];
		int ex = l->x + dir_dx[l->dir] * (l->len + 1), ey = l->y + dir_dy[l->dir] * (l->len + 1);
		++lane_layers;
		lane_panels += l->len;
		CHECK(l->len >= 1 && l->len <= 5, "seed %u: a lane of %d panels", seed, l->len);
		CHECK(layer.cell[l->y][l->x] == C_PATH && layer.cell[ey][ex] == C_PATH && !layer.level[l->y][l->x] && !layer.level[ey][ex],
			"seed %u: a lane's ends off the ground floor", seed);
		CHECK(layer_detour(l->x, l->y) >= 5 && layer_detour(ex, ey) <= 3, "seed %u: a lane from %d off the way to %d", seed,
			layer_detour(l->x, l->y), layer_detour(ex, ey));
		for (int o = 0; o < layer.nobj; ++o) {
			int ox = (int)layer.obj[o].x, oy = (int)layer.obj[o].y;
			CHECK(!(ox == ex && oy == ey) && !(ox == l->x && oy == l->y), "seed %u: something stands at a lane's end", seed);
		}
		for (int k = 1; k <= l->len; ++k) {
			int cx = l->x + dir_dx[l->dir] * k, cy = l->y + dir_dy[l->dir] * k;
			CHECK(layer.cell[cy][cx] == C_PATH && layer.cell[cy + sy][cx + sx] == C_VOID && layer.cell[cy - sy][cx - sx] == C_VOID,
				"seed %u: a lane's panel not one wide", seed);
			CHECK(!layer_on_way(cx, cy) && layer_lane_dir(cx, cy) == l->dir, "seed %u: a lane on the way", seed);
			CHECK(layer_step_ok(cx - dir_dx[l->dir], cy - dir_dy[l->dir], cx, cy) && !layer_step_ok(cx, cy, cx - dir_dx[l->dir], cy - dir_dy[l->dir]),
				"seed %u: a lane walked both ways", seed);
			layer.cell[cy][cx] = C_VOID;
		}
		reachable_cells((int)start->x, (int)start->y, seen);
		for (int o = 0; o < layer.nobj; ++o) {
			const NetObj *ob = &layer.obj[o];
			if (ob->type == OBJ_EXIT || ob->type == OBJ_RETURN || ob->type == OBJ_BOSS) CHECK(seen[(int)ob->y][(int)ob->x], "seed %u: the way needs a lane", seed);
		}
		lane_saved += layer_detour(l->x, l->y) - layer_detour(ex, ey);
		for (int k = 1; k <= l->len; ++k) layer.cell[l->y + dir_dy[l->dir] * k][l->x + dir_dx[l->dir] * k] = C_PATH;
	}
}

/* An invisible path (issue #46): from a walkway's tip, its panels void in
 * cell[] (drawn so), to a pad reached only across it, holding its one
 * thing; a navi near the tip hints at it; the way never needs it. */
static int path_layers;

static void paths_check(uint32_t seed, const NetObj *start, uint8_t seen[MAP_H][MAP_W]) {
	if (!layer.npaths) return;
	++path_layers;
	reachable_cells((int)start->x, (int)start->y, seen);
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		if (o->type == OBJ_EXIT || o->type == OBJ_RETURN || o->type == OBJ_BOSS) CHECK(seen[(int)o->y][(int)o->x], "seed %u: the way needs an invisible path", seed);
	}
	for (int g = 0; g < layer.npaths; ++g) {
		const NetGap *p = &layer.path[g];
		CHECK(layer.cell[p->y][p->x] == C_PATH && !layer.level[p->y][p->x], "seed %u: an invisible path from no floor", seed);
		for (int k = 1; k <= p->len; ++k)
			CHECK(layer.cell[p->y + dir_dy[p->dir] * k][p->x + dir_dx[p->dir] * k] == C_VOID, "seed %u: an invisible path drawn", seed);
		int mx = p->x + dir_dx[p->dir] * (p->len + 2), my = p->y + dir_dy[p->dir] * (p->len + 2), held = 0;
		CHECK(!seen[my][mx], "seed %u: an invisible path's pad reached without it", seed);
		for (int i = 0; i < layer.nobj; ++i)
			if (abs((int)layer.obj[i].x - mx) <= 1 && abs((int)layer.obj[i].y - my) <= 1) held += layer.obj[i].type == OBJ_MYSTERY ? 1 : 100;
		CHECK(held == 1, "seed %u: an invisible path's pad holds %d", seed, held);
		const NetObj *h = layer.hinter > 0 && layer.hinter <= layer.nobj ? &layer.obj[layer.hinter - 1] : NULL;
		CHECK(h && h->type == OBJ_NPC && abs((int)h->x - p->x) <= 8 && abs((int)h->y - p->y) <= 8, "seed %u: no navi hints at an invisible path", seed);
	}
}

/* Branches off the way five panels or more, and those that end in
 * nothing: no object, no set piece's stand (session 59: a two-wide band
 * led to an empty end); wide where two by two of its panels are floor. A
 * branch whose far end lies on the signature's open floor, a ring road's
 * far side or a plaza's corner seen from the way, has no end (issue #98). */
static void empty_ends(int *branches, int *empty, int *empty_wide) {
	static int16_t far[MAP_W * MAP_H];
	static uint8_t holds[MAP_W * MAP_H], wide[MAP_W * MAP_H], open[MAP_W * MAP_H];
	memset(far, 0, sizeof far); memset(holds, 0, sizeof holds); memset(wide, 0, sizeof wide); memset(open, 0, sizeof open);
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			int d = layer_detour(x, y), b = layer_branch(x, y);
			if (d <= 0 || b < 0) continue;
			if (d > far[b]) { far[b] = (int16_t)d; open[b] = layer_detour_open(x, y); }
			if (layer_branch(x + 1, y) == b && layer_branch(x, y + 1) == b && layer_branch(x + 1, y + 1) == b && layer_detour(x + 1, y + 1) > 0) wide[b] = 1;
		}
	#define HOLDS(x, y) do { int bb = layer_detour((x), (y)) > 0 ? layer_branch((x), (y)) : -1; if (bb >= 0) holds[bb] = 1; } while (0)
	for (int i = 0; i < layer.nobj; ++i) HOLDS((int)layer.obj[i].x, (int)layer.obj[i].y);
	for (int i = 0; i < layer.ngaps; ++i) HOLDS(layer.gap[i].x, layer.gap[i].y);
	for (int i = 0; i < layer.nblocks; ++i) HOLDS(layer.block[i].x, layer.block[i].y);
	for (int i = 0; i < layer.npaths; ++i) HOLDS(layer.path[i].x, layer.path[i].y);
	for (int i = 0; i < layer.nlanes; ++i) HOLDS(layer.lane[i].x, layer.lane[i].y);
	for (int i = 0; i < 2 * (layer.nteleports > 0); ++i) HOLDS(layer.teleport_x[i], layer.teleport_y[i]);
	#undef HOLDS
	for (int b = 0; b < MAP_W * MAP_H; ++b) {
		if (far[b] < 5 || open[b]) continue;
		++*branches;
		if (!holds[b]) { ++*empty; *empty_wide += wide[b]; }
	}
}

/* Every guardian's layer holds its arena, him in it: over 300 seeds, each
 * boss depth of the cycle (an act's last layer, layer 18, among them, and the
 * Nest), each area's biome and four kits (the stairs and rises an area's tiles
 * give differ; BN5's and BN4's areas dress a BN6 biome, so their layers come
 * out of the same generator under these kits). */
static void test_guardian_arenas(void) {
	static const LayerKit rise64 = { .stair_narrow = 3u, .rise = 64, .stair_len = { { 0, 4 }, { 0, 4 } } };
	static const LayerKit terraced = { .stair_narrow = 3u, .rise = 32, .stair_len = { { 0, 2 }, { 0, 2 } }, .terraced = true };
	const LayerKit *kits[] = { &kit, &undernet_kit, &rise64, &terraced };
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 5);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	for (uint32_t seed = 1; seed <= 300; ++seed)
		for (int depth = 1; depth <= CYCLE_LAYERS; ++depth) {
			if (!is_boss_depth(depth)) continue;
			int biome = (int)((seed + (uint32_t)depth) % BIOME_COUNT);
			layer_generate(seed * 7919u + (uint32_t)depth, depth, biome, LAYER_NORMAL, kits[seed % 4]);
			CHECK(layer.boss_layer && layer.arena >= 0, "seed %u: guardian's layer %d (biome %d) without an arena", seed, depth, biome);
			if (layer.arena < 0) continue;
			int bosses = 0;
			for (int i = 0; i < layer.nobj; ++i) bosses += layer.obj[i].type == OBJ_BOSS;
			CHECK(bosses == 1, "seed %u: layer %d has %d guardians", seed, depth, bosses);
			check_arena(seed);
		}
}

static void test_generation(void) {
	static uint8_t seen[MAP_H][MAP_W];
	int boss_layers = 0, arenas = 0, mouths = 0, standing = 0, hidden = 0, approached = 0, dealers = 0, counters = 0, sprites = 0, holes = 0,
		landmarks = 0, statues = 0, undernet_layers = 0, layers = 0, emblems = 0, corners = 0, navi_corners = 0, in_line = 0, beside_line = 0, near_pairs = 0,
		talk_pairs = 0, talk_touch = 0, duel_layers = 0, gate_by_duel = 0, heal_far = 0, blue = 0, blue_far = 0, green = 0, purples = 0,
		branches = 0, empty = 0, empty_wide = 0, navis_by_way = 0;
	long blue_walk = 0, green_walk = 0;
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 5);   /* (Cross navis: the obstacles a run's Crosses clear) */
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	for (uint32_t seed = 1; seed <= 300; ++seed) {
		int depth = 1 + (int)(seed % 25);
		int kind = seed % 7 == 0 ? LAYER_UNDERNET : seed % 11 == 0 ? LAYER_SECRET : LAYER_NORMAL;
		/* (a third of them in any area: the comps and homepages too) */
		int biome = seed % 3 == 0 ? (int)(seed / 3 % BIOME_COUNT) : biome_for_depth(depth);
		/* (the Undernet with its own looks, its statue and braziers: a
		 * number door counts them, issue #47) */
		layer_generate(seed * 7919u, depth, biome, kind, biome == BIOME_UNDERNET ? &undernet_kit : &kit);
		++layers;
		empty_ends(&branches, &empty, &empty_wide);
		/* (a heal a short walk from every guardian's arena: a playtester
		 * found one a long way back from SpoutMan's) */
		if (layer.arena >= 0) {
			int w = walk_to(layer.ante, OBJ_HEAL);
			heal_far = w > heal_far ? w : heal_far;
			CHECK(w >= 0 && w <= 12, "seed %u: the heal before the arena a walk of %d", seed, w);
		}
		CHECK(layer.nrooms >= 3, "seed %u: only %d rooms", seed, layer.nrooms);
		/* (the game runs 16 NPCs on a map and leaves the rest out: the last
		 * bystanders, and an official gate or ProtoMan, never showed) */
		CHECK(layer_npcs() <= LAYER_NPC_MAX, "seed %u: %d NPCs, the game runs %d", seed, layer_npcs(), LAYER_NPC_MAX);
		/* (the blue data where the detours end, the green ones loose: what
		 * a walk there is worth, as BN6 colours its data) */
		for (int i = 0; i < layer.nobj; ++i) {
			const NetObj *o = &layer.obj[i];
			if (o->type != OBJ_MYSTERY) continue;
			int d = layer_detour((int)o->x, (int)o->y);
			/* (an island's, past a gap or an invisible path, keeps its own rule) */
			if (o->param == MD_PURPLE || d < 0) continue;
			if (o->param >= 1) { ++blue; blue_walk += d; blue_far += d >= 3; }
			else { ++green; green_walk += d; }
		}
		/* (a purple data, none or one a layer as BN6 sets them, off the way:
		 * at the landmark's foot or where a detour ends) */
		{
			int here = 0;
			for (int i = 0; i < layer.nobj; ++i) {
				const NetObj *o = &layer.obj[i];
				if (o->type != OBJ_MYSTERY || o->param != MD_PURPLE) continue;
				++here;
				CHECK(!layer_on_way((int)o->x, (int)o->y), "seed %u: a purple data on the way", seed);
			}
			CHECK(here <= 1, "seed %u: %d purple data", seed, here);
			CHECK(!here || layer_purple(depth, biome, kind), "seed %u: a purple data where none was planned", seed);
			purples += here;
		}
		NetObj *start = &layer.obj[0];
		CHECK(start->type == OBJ_WARP_IN, "seed %u: first object is the arrival warp", seed);
		/* (Rush's gaps: the way never needs one; past one, its island and
		 * the one thing on it; bridged, as Rush lies there once called,
		 * every panel is reached) */
		gaps_check(seed, start, seen);
		teleports_check(seed);
		blocks_check(seed, depth, start, seen);
		lanes_check(seed, start, seen);
		paths_check(seed, start, seen);
		lane_planned += (layer_pieces(depth, biome, kind) & PIECE_ARROW) != 0;
		gaps_bridge(true);
		int cells = 0;
		for (int y = 0; y < MAP_H; ++y) for (int x = 0; x < MAP_W; ++x) cells += layer.cell[y][x] == C_PATH;
		int reach = reachable_cells((int)start->x, (int)start->y, seen);
		CHECK(reach == cells, "seed %u: %d of %d walkable cells reachable", seed, reach, cells);
		/* ... and with the solid objects (navis, Mystery Data, services)
		 * standing in the way, every other cell still; the guardian keeps
		 * its arena until beaten, so it does not count */
		{
			static uint8_t save[MAP_H][MAP_W];
			memcpy(save, layer.cell, sizeof save);
			int blocked = 0;
			for (int i = 1; i < layer.nobj; ++i) {
				const NetObj *o = &layer.obj[i];
				/* (a navi behind a counter stands in its walled-off aisle) */
				if (!o->solid || o->type == OBJ_BOSS || layer.cell[(int)o->y][(int)o->x] != C_PATH) continue;
				layer.cell[(int)o->y][(int)o->x] = C_VOID;
				++blocked;
			}
			int open = reachable_cells((int)start->x, (int)start->y, seen);
			CHECK(open == cells - blocked, "seed %u: objects cut the way (%d of %d cells)", seed, open, cells - blocked);
			memcpy(layer.cell, save, sizeof save);
		}
		gaps_bridge(false);
		/* every act's second layer holds the rival's duel (docs/game/rival.md) */
		if (kind == LAYER_NORMAL && layer_in_act(depth) == 1 && biome != BIOME_NEST) {
			bool duel = false;
			int official = 0, gates = 0, px = -99, py = -99, gx = 99, gy = 99;
			for (int i = 0; i < layer.nobj; ++i) {
				duel |= layer.obj[i].type == OBJ_DUEL;
				if (layer.obj[i].type == OBJ_DUEL) { px = (int)layer.obj[i].x; py = (int)layer.obj[i].y; }
				if (layer.obj[i].type == OBJ_OFFICIAL) { official = layer.obj[i].param; gx = (int)layer.obj[i].x; gy = (int)layer.obj[i].y; }
				gates += layer.obj[i].type == OBJ_NAVI_GATE || layer.obj[i].type == OBJ_VAULT;
			}
			/* (the gate by ProtoMan: within 8 panels of him) */
			++duel_layers;
			if (abs(px - gx) + abs(py - gy) <= 8) ++gate_by_duel;
			CHECK(duel, "seed %u: no duel on an act's second layer (depth %d, area %d)", seed, depth, biome);
			/* ... and beside it the official gate it opens, the act's level,
			 * the only gate there */
			CHECK(official == (pacing_act(depth) >= 2 ? 2 : 1), "seed %u: official gate %d on a duel layer (depth %d)", seed, official, depth);
			CHECK(!gates, "seed %u: another gate beside the duel (depth %d)", seed, depth);
		}
		bool has_exit = false;
		for (int i = 0; i < layer.nobj; ++i) {
			NetObj *o = &layer.obj[i];
			CHECK(layer.cell[(int)o->y][(int)o->x] == C_PATH || (o->prop >= 0 && layer.cell[(int)o->y][(int)o->x] == C_SOLID),
				"seed %u: object %d off the path", seed, i);
			for (int j = i + 1; j < layer.nobj; ++j) {
				const NetObj *q = &layer.obj[j];
				CHECK((int)o->x != (int)q->x || (int)o->y != (int)q->y, "seed %u: objects %d and %d overlap", seed, i, j);
				/* no two solid objects side by side (the guardian keeps its arena) */
				if (o->solid && q->solid && o->type != OBJ_BOSS && q->type != OBJ_BOSS)
					CHECK(abs((int)o->x - (int)q->x) > 1 || abs((int)o->y - (int)q->y) > 1, "seed %u: objects %d and %d side by side", seed, i, j);
			}
			if (o->type == OBJ_EXIT || o->type == OBJ_RETURN) has_exit = true;
		}
		CHECK(has_exit, "seed %u: no way out", seed);
		/* bystanders two panels at least from what else stands there */
		for (int i = 0; i < layer.nobj; ++i) {
			if (layer.obj[i].type != OBJ_NPC) continue;
			for (int j = 0; j < layer.nobj; ++j)
				if (j != i) CHECK(abs((int)layer.obj[i].x - (int)layer.obj[j].x) > 2 || abs((int)layer.obj[i].y - (int)layer.obj[j].y) > 2,
					"seed %u: a bystander within two panels of object %d (type %d)", seed, j, layer.obj[j].type);
		}
		/* services and navis off the walkways' mouths */
		for (int i = 1; i < layer.nobj; ++i) {
			const NetObj *o = &layer.obj[i];
			bool stands = o->type == OBJ_SHOP || o->type == OBJ_HEAL || o->type == OBJ_TRADER || o->type == OBJ_BUGTRADER ||
				o->type == OBJ_NPC || o->type == OBJ_CHALLENGE || o->type == OBJ_PROGRAMS || o->type == OBJ_GIFT;
			if (stands && o->prop < 0 && beside_narrow((int)o->x, (int)o->y)) ++mouths;
			/* (nor corner to corner with a walkway's last panel: a bystander
			 * on a platform's corner there stood in the way in) */
			if (stands && o->prop < 0) {
				bool corner = false;
				for (int dy = -1; dy <= 1; dy += 2)
					for (int dx = -1; dx <= 1; dx += 2) {
						int nx = (int)o->x + dx, ny = (int)o->y + dy;
						bool walkway = layer.cell[ny][nx] == C_PATH && ((layer.cell[ny][nx - 1] == C_VOID && layer.cell[ny][nx + 1] == C_VOID) ||
							(layer.cell[ny - 1][nx] == C_VOID && layer.cell[ny + 1][nx] == C_VOID));
						corner |= walkway;
					}
				corners += corner;
				navi_corners += corner && o->type == OBJ_NPC;
			}
			if (stands) ++standing;
			if (stands && o->prop < 0 && in_way_line((int)o->x, (int)o->y)) ++in_line;
			if (stands && o->prop < 0) {
				bool beside = layer_by_way((int)o->x, (int)o->y), near = false;
				/* (a panel's gap on the way itself, with a solid object two panels off) */
				for (int j = 1; j < layer.nobj; ++j) {
					int ox = (int)layer.obj[j].x, oy = (int)layer.obj[j].y, x = (int)o->x, y = (int)o->y;
					if (j == i || !layer.obj[j].solid || abs(ox - x) > 2 || abs(oy - y) > 2 || (abs(ox - x) < 2 && abs(oy - y) < 2)) continue;
					for (int gy = y - 1; gy <= y + 1; ++gy)
						for (int gx = x - 1; gx <= x + 1; ++gx)
							near |= abs(gx - ox) <= 1 && abs(gy - oy) <= 1 && layer_on_way(gx, gy);
				}
				beside_line += beside;
				near_pairs += near;
				navis_by_way += beside && o->type == OBJ_NPC && i != layer.teller - 1 && i != layer.hinter - 1;
			}
			/* (two to talk to within two panels: an A for the heal Prog
			 * opened the Net Dealer beside him, twice) */
			if (stands)
				for (int j = i + 1; j < layer.nobj; ++j) {
					const NetObj *q = &layer.obj[j];
					bool talks = q->type == OBJ_SHOP || q->type == OBJ_HEAL || q->type == OBJ_TRADER || q->type == OBJ_BUGTRADER ||
						q->type == OBJ_NPC || q->type == OBJ_CHALLENGE || q->type == OBJ_PROGRAMS || q->type == OBJ_GIFT;
					int d = abs((int)q->x - (int)o->x) > abs((int)q->y - (int)o->y) ? abs((int)q->x - (int)o->x) : abs((int)q->y - (int)o->y);
					/* (one behind a counter is talked to from its front) */
					int counter = o->prop >= 0 || q->prop >= 0;
					if (talks && d <= 2 + counter) ++talk_pairs;
					if (talks && d <= 1 + counter) ++talk_touch;
				}
			if (stands || o->type == OBJ_MYSTERY) {
				++approached;
				hidden += behind_gap((int)o->x, (int)o->y);
			}
		}
		/* a counter: its aisle walled off on the platform's rim, its own
		 * panels, the floor before it walkable and reached; its navi in the
		 * aisle behind it */
		for (int i = 0; i < layer.nobj; ++i) {
			const NetObj *o = &layer.obj[i];
			if (o->type == OBJ_SHOP) ++dealers;
			if (o->prop < 0) continue;
			++counters;
			CHECK(o->prop < layer.nprops && o->type == OBJ_SHOP, "seed %u: object %d behind prop %d", seed, i, o->prop);
			const NetProp *p = &layer.props[o->prop];
			for (int t = 0; t < p->len; ++t) {
				int x, y;
				counter_cell(p, t, -1, &x, &y);
				CHECK(x < 0 || y < 0 || layer.cell[y][x] == C_VOID, "seed %u: a counter's aisle not on the rim", seed);
				counter_cell(p, t, 0, &x, &y);
				CHECK(layer.cell[y][x] == C_SOLID, "seed %u: a counter's aisle not walled off", seed);
				counter_cell(p, t, 1, &x, &y);
				CHECK(layer.cell[y][x] == C_PROPPED, "seed %u: a counter's panel not propped", seed);
				counter_cell(p, t, 2, &x, &y);
				CHECK(layer.cell[y][x] == C_PATH && seen[y][x], "seed %u: no way to the front of a counter", seed);
			}
			int ax, ay;
			counter_cell(p, (p->len - 1) / 2, 0, &ax, &ay);
			CHECK((int)o->x == ax && (int)o->y == ay, "seed %u: a counter's navi not behind its middle", seed);
		}
		/* sprite props: past a rim on the void, or in a walled hole in the
		 * floor (its cells walled off, floor all round the hole), none on
		 * the way between the warps */
		for (int i = 0; i < layer.nprops; ++i) {
			const NetProp *p = &layer.props[i];
			if (p->kind != PROP_SPRITE) continue;
			++sprites;
			uint8_t c = layer.cell[p->y][p->x];
			CHECK(c == C_VOID || c == C_SOLID, "seed %u: a %d prop on open floor", seed, p->look);
			bool by_floor = false;
			for (int dy = -1; dy <= 1; ++dy)
				for (int dx = -1; dx <= 1; ++dx) {
					int nx = p->x + dx, ny = p->y + dy;
					if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H) continue;
					if (layer.cell[ny][nx] != C_VOID) by_floor = true;
					if (c == C_SOLID) CHECK(layer.cell[ny][nx] != C_VOID, "seed %u: a hole prop at the floor's edge", seed);
				}
			CHECK(by_floor, "seed %u: a %d prop far from any floor", seed, p->look);
			if (c == C_SOLID) ++holes;
			/* (the statue's pedestal covers the panels in front of its own:
			 * none of them open floor, issue #1019) */
			for (int k = 1; k < 4 && p->look == LOOK_STATUE; ++k) {
				int fx = p->x + (k & 1), fy = p->y + (k >> 1);
				CHECK(fx >= MAP_W || fy >= MAP_H || layer.cell[fy][fx] == C_VOID || layer.cell[fy][fx] == C_SOLID,
					"seed %u: open floor under the statue's pedestal at (%d, %d)", seed, fx, fy);
			}
		}
		/* emblems: in ground floor with floor all round, none under an
		 * object, none beside another */
		for (int i = 0; i < layer.nprops; ++i) {
			const NetProp *p = &layer.props[i];
			if (p->kind != PROP_EMBLEM) continue;
			++emblems;
			for (int dy = -1; dy <= 1; ++dy)
				for (int dx = -1; dx <= 1; ++dx)
					CHECK(layer.cell[p->y + dy][p->x + dx] == C_PATH && !layer.level[p->y + dy][p->x + dx],
						"seed %u: an emblem at (%d, %d) without ground floor all round", seed, p->x, p->y);
			for (int o = 0; o < layer.nobj; ++o)
				CHECK((int)layer.obj[o].x != p->x || (int)layer.obj[o].y != p->y, "seed %u: an object on an emblem", seed);
			for (int j = 0; j < i; ++j)
				if (layer.props[j].kind == PROP_EMBLEM)
					CHECK(abs(layer.props[j].x - p->x) > 1 || abs(layer.props[j].y - p->y) > 1, "seed %u: emblems side by side", seed);
		}
		/* (the Undernet's statue apart: it wants a rim five panels long,
		 * which its rooms often lack, as its own maps hold one) */
		for (int i = 0; i < layer.nprops; ++i)
			if (layer.props[i].kind == PROP_SPRITE && (layer.props[i].look == LOOK_GIANT_TREE || layer.props[i].look == LOOK_STATUE ||
			    layer.props[i].look == LOOK_MONUMENT)) { ++*(biome == BIOME_UNDERNET ? &statues : &landmarks); break; }
		undernet_layers += biome == BIOME_UNDERNET;
		int traders = 0;
		for (int i = 0; i < layer.nobj; ++i) traders += layer.obj[i].type == OBJ_TRADER || layer.obj[i].type == OBJ_BUGTRADER;
		CHECK(traders <= 1, "seed %u: %d traders (the trade screen serves one per map)", seed, traders);
		if (layer.boss_layer) {
			bool boss = false;
			for (int i = 0; i < layer.nobj; ++i) boss |= layer.obj[i].type == OBJ_BOSS;
			CHECK(boss, "seed %u: boss layer without a boss", seed);
			boss_layers++;
			if (layer.arena >= 0) { arenas++; check_arena(seed); }
		}
	}
	CHECK(arenas == boss_layers, "only %d of %d guardians have an arena", arenas, boss_layers);
	/* (a detour five panels long or more ends in something: a two-wide band
	 * that read as the way led a playtester to nothing; 106 of 1589 such
	 * bands were empty, and 321 detours in all, before fill_empty_detours) */
	CHECK(empty_wide * 30 <= branches, "%d of %d long detours run wide to nothing", empty_wide, branches);
	CHECK(empty * 6 <= branches, "%d of %d long detours end in nothing", empty, branches);
	CHECK(mouths == 0, "%d of %d services and navis stand at a walkway's mouth", mouths, standing);
	/* (a service where its room has no other place) */
	CHECK(in_line * 20 <= standing, "%d of %d services and navis stand in line with a walkway", in_line, standing);
	/* (by the way where a room on it has no other place, as the room before
	 * an arena; a gap on the way where the room is small) */
	CHECK(beside_line * 4 <= standing, "%d of %d services and navis stand by the way on", beside_line, standing);
	CHECK(near_pairs * 16 <= standing, "%d of %d services and navis leave a panel's gap on the way", near_pairs, standing);
	/* (a bystander never: one beside a neck before an arena's walkway walled
	 * it off, session 65) */
	CHECK(navis_by_way == 0, "%d bystanders stand by the way on", navis_by_way);
	CHECK(talk_touch == 0, "%d pairs of navis to talk to stand side by side, or beside a counter's front", talk_touch);
	/* (the duel's official gate by ProtoMan: a playtester found it alone,
	 * across the layer from him) */
	CHECK(gate_by_duel * 20 >= duel_layers * 19, "the official gate stands by ProtoMan on %d of %d duel layers", gate_by_duel, duel_layers);
	printf("  the official gate within 8 panels of ProtoMan: %d of %d duel layers\n", gate_by_duel, duel_layers);
	printf("  two to talk to within two panels (a counter's navi three): %d pairs, %d side by side\n", talk_pairs, talk_touch);
	printf("  in line with a walkway: %d of %d services and navis; by the way on %d; a panel's gap on the way %d\n",
		in_line, standing, beside_line, near_pairs);
	/* (a bystander never; a service where its room has no other place, as
	 * the heal on a small pad before an arena, beside the bridge) */
	CHECK(navi_corners == 0, "%d bystanders stand corner to corner with a walkway's last panel", navi_corners);
	CHECK(corners * 40 <= standing, "%d of %d services and navis stand corner to corner with a walkway's last panel", corners, standing);
	/* (the Net Dealer stands behind a counter wherever the area has one and
	 * its room a place for it) */
	CHECK(counters * 2 >= dealers, "only %d of %d Net Dealers behind a counter", counters, dealers);
	/* (a landmark on most layers where the area has one) */
	CHECK(landmarks * 2 >= layers - undernet_layers, "a landmark on only %d of %d layers", landmarks, layers - undernet_layers);
	CHECK(emblems >= layers, "only %d emblems on %d layers", emblems, layers);
	printf("  props: %d sprites (%d in holes) and %d emblems on %d layers, landmarks on %d, the Undernet's statue on %d of its %d\n", sprites, holes,
		emblems, layers, landmarks, statues, undernet_layers);
	printf("  the heal before an arena: a walk of %d at most\n", heal_far);
	printf("  Mystery Data: %d blue, %.1f panels off the way on average, %d of them 3 or more; %d green, %.1f\n", blue,
		(double)blue_walk / (blue ? blue : 1), blue_far, green, (double)green_walk / (green ? green : 1));
	CHECK(blue_far * 10 >= blue * 9, "only %d of %d blue data where a detour ends", blue_far, blue);
	printf("  purple data on %d of %d layers; Rush gaps on %d, %d panels in all; teleport pairs on %d, %d to an island\n", purples, layers, gap_layers,
		gap_panels, teleport_layers, teleport_islands);
	printf("  Link Navi obstacles and cubes on %d layers: water %d, tree %d, flames %d, cyclone %d, cloud %d; P-Code cubes %d (%d told), tolls %d\n",
		block_layers, block_kinds[0], block_kinds[1], block_kinds[2], block_kinds[3], block_kinds[4], block_kinds[BLOCK_PCODE], tellers, block_kinds[BLOCK_TOLL]);
	printf("  the Undernet's doors: %d skull doors, %d number doors\n", block_kinds[BLOCK_SKULL], block_kinds[BLOCK_NUMBER]);
	CHECK(blocks_backwards == 0, "%d obstacles and cubes face out of their pockets", blocks_backwards);
	CHECK(tellers == block_kinds[BLOCK_PCODE], "%d P-Code cubes, %d navis to tell their codes", block_kinds[BLOCK_PCODE], tellers);
	printf("  P-Code tellers a walk of %d at least from their cubes\n", teller_walk_min);
	printf("  invisible paths on %d layers\n", path_layers);
	printf("  arrow lanes on %d layers of %d planned, %d panels in all, from %.1f panels off the way on average\n", lane_layers, lane_planned,
		lane_panels, (double)lane_saved / (lane_layers ? lane_layers : 1));
	CHECK(!pieces_crowded, "%d set pieces with a navi within 3 panels of their A", pieces_crowded);
	CHECK(!tellers_near, "%d P-Code tellers under 8 panels' walk from their cubes", tellers_near);
	CHECK(purples * 10 >= layers && purples * 2 <= layers, "purple data on %d of %d layers", purples, layers);
	/* (a Mystery Data a playtester saw beside his walkway was a walk round) */
	CHECK(hidden * 100 <= approached, "%d of %d objects stand behind a hidden gap", hidden, approached);
	/* Determinism: the same seed builds the same layer. */
	layer_generate(1234, 5, BIOME_SKY, LAYER_NORMAL, &kit);
	static Layer a;
	a = layer;
	layer_generate(1234, 5, BIOME_SKY, LAYER_NORMAL, &kit);
	CHECK(!memcmp(a.cell, layer.cell, sizeof a.cell) && a.nobj == layer.nobj, "generation is deterministic");
}

/* Services and navis off the walkways' mouths where a room has no place
 * for one off them (a hub three panels a side, walkways into three of its
 * sides): test_generation's layers of these seeds, of the first 30000,
 * each had one in a mouth, the way on through him. */
static void test_mouths(void) {
	static const uint32_t seeds[] = { 352, 780, 1044, 3163, 4617, 5979, 7551, 7838, 8397, 10163, 10607, 11321, 11765, 12358, 12595, 13139,
		13265, 13554, 13658, 18346, 19886, 19996, 20805, 21521, 21573, 22755, 24313, 26788, 27660, 27883, 28572, 29346 };
	for (size_t s = 0; s < sizeof seeds / sizeof *seeds; ++s) {
		uint32_t seed = seeds[s];
		int depth = 1 + (int)(seed % 25);
		int kind = seed % 7 == 0 ? LAYER_UNDERNET : seed % 11 == 0 ? LAYER_SECRET : LAYER_NORMAL;
		int biome = seed % 3 == 0 ? (int)(seed / 3 % BIOME_COUNT) : biome_for_depth(depth);
		layer_generate(seed * 7919u, depth, biome, kind, biome == BIOME_UNDERNET ? &undernet_kit : &kit);
		for (int i = 1; i < layer.nobj; ++i) {
			const NetObj *o = &layer.obj[i];
			bool stands = o->type == OBJ_SHOP || o->type == OBJ_HEAL || o->type == OBJ_TRADER || o->type == OBJ_BUGTRADER ||
				o->type == OBJ_NPC || o->type == OBJ_CHALLENGE || o->type == OBJ_PROGRAMS || o->type == OBJ_GIFT;
			CHECK(!stands || o->prop >= 0 || !beside_narrow((int)o->x, (int)o->y), "seed %u: object type %d at a walkway's mouth", seed, o->type);
		}
	}
}

/* The golden hash (issue #19): layer_generate's output over fixed seeds,
 * in every area and kind, against the hash dev recorded with the make it
 * was taken at (tests/layer_make_hash.txt, layer_make.h). The determinism
 * check above builds a seed twice in one build; this one fails when a
 * build makes a seed's layer otherwise and no bump's file says so. */
static uint32_t fnv(uint32_t h, const void *p, size_t n) {
	const uint8_t *b = p;
	for (size_t i = 0; i < n; ++i) h = (h ^ b[i]) * 16777619u;
	return h;
}

static uint32_t mix(uint32_t h, int v) { int32_t w = v; return fnv(h, &w, sizeof w); }

/* (the set pieces, epic #49: a gap, an obstacle, a teleport or a lane the
 * sample's seeds hold) */
static uint32_t set_pieces_hash(uint32_t h) {
	h = mix(h, layer.ngaps);
	for (int i = 0; i < layer.ngaps; ++i) h = mix(mix(mix(mix(h, layer.gap[i].x), layer.gap[i].y), layer.gap[i].dir), layer.gap[i].len);
	h = mix(mix(h, layer.nblocks), layer.teller);
	for (int i = 0; i < layer.nblocks; ++i) h = mix(mix(mix(mix(h, layer.block[i].x), layer.block[i].y), layer.block[i].dir), layer.block[i].kind);
	h = mix(mix(h, layer.nteleports), layer.teleport_island);
	for (int i = 0; i < 2 && layer.nteleports; ++i) h = mix(mix(h, layer.teleport_x[i]), layer.teleport_y[i]);
	h = mix(h, layer.nlanes);
	for (int i = 0; i < layer.nlanes; ++i) h = mix(mix(mix(mix(h, layer.lane[i].x), layer.lane[i].y), layer.lane[i].dir), layer.lane[i].len);
	h = mix(mix(h, layer.game.kind), layer.game.n);
	for (int i = 0; i < layer.game.n; ++i) {
		const GameSpot *p = &layer.game.spot[i];
		h = mix(mix(mix(h, p->x), p->y), p->dir);
		for (int d = 0; d < 4; ++d) h = mix(h, p->reach[d]);
		if (p->what) h = mix(h, p->what);
	}
	return h;
}

/* The Virus Battler's layers (net_pieces.c, docs/world/level-design/): an act's
 * first layer, at most one an act, from the second act to the last before
 * the Nest, about half of those acts, at least one a run, the Battlers in
 * BN6's order by act; and each one placed stands on the layer, its
 * Battler its param */
static void test_battler(void) {
	Run before = run;
	int acts = 0, held = 0, placed = 0, made = 0;
	for (int mode = RUN_ENDLESS; mode <= RUN_SHORT; ++mode)
		for (uint32_t seed = 1; seed <= 300; ++seed) {
			memset(&run, 0, sizeof run);
			run.seed = seed * 2654435761u;
			run.mode = (uint8_t)mode;
			int last = mode == RUN_SHORT ? 2 : 5, n = 0, prev = 0;
			for (int act = 0; act < PACING_ACTS; ++act) {
				int in_act = 0;
				for (int k = 0; k < 3; ++k) {
					int depth = act * 3 + 1 + k, b = layer_battler(depth, LAYER_NORMAL);
					if (!b) continue;
					++in_act;
					CHECK(k == 0 && act >= 1 && act <= last, "a Battler on layer %d (act %d, %d in it)", depth, act + 1, k + 1);
					CHECK(b > prev && b <= 5, "Battler %d after %d at act %d", b, prev, act + 1);
					prev = b;
					CHECK(!layer_battler(depth, LAYER_UNDERNET) && !layer_battler(depth, LAYER_BACK), "a Battler on a side layer");
					if (seed % 25 == 0 && made < 24) {
						++made;
						layer_generate(run.seed ^ (uint32_t)depth, depth, biome_for_depth(depth), LAYER_NORMAL, &kit);
						for (int i = 0; i < layer.nobj; ++i) placed += layer.obj[i].type == OBJ_BATTLER && layer.obj[i].param == b;
					}
				}
				CHECK(in_act <= 1, "%d Battlers in act %d", in_act, act + 1);
				n += in_act;
			}
			CHECK(n >= 1, "no Battler in run %u (%s net)", seed, mode ? "short" : "endless");
			acts += last;
			held += n;
			if (mode == RUN_ENDLESS) CHECK(!n || prev <= 5, "past the fifth Battler");
		}
	CHECK(held * 100 >= acts * 45 && held * 100 <= acts * 65, "Battlers in %d of %d acts, not about half", held, acts);
	CHECK(placed == made, "%d of %d Battlers placed on their layers", placed, made);
	run = before;
}

/* A tournament's draw (docs/game/tournament.md, The entrants, The ranks):
 * three Navis in their rounds' bands at the tournament's rank, apart from
 * each other and from the run's guardians, this act's too, wherever another
 * fits; the Navi the last one ended on back in the second round; the
 * rounds' bands and versions as the design's table */
/* The list of opponents and their V1, SP and DS triplets part company
 * after SparkMan. Verify the source records and the run's grades. */
static void test_bn4_prize(void) {
	static const uint16_t source[][2] = {
		{ 0x80, 221 }, { 0x84, 224 }, { 0x88, 227 }, { 0x8C, 230 }, { 0x90, 233 }, { 0x94, 236 },
		{ 0xA0, 245 }, { 0xA4, 248 }, { 0xA8, 251 }, { 0xAC, 254 }, { 0xB0, 257 }, { 0xB8, 263 },
		{ 0xBC, 266 }, { 0xC0, 269 }, { 0xD0, 272 }, { 0xD4, 275 }, { 0xD8, 278 },
	};
	for (unsigned i = 0; i < sizeof source / sizeof *source; ++i) {
		int navi = GUARDIAN_BN4_FIRST + BN4_NAVI_SEAT(source[i][0]);
		for (int v = 0; v <= 3; ++v) {
			/* Roll V1 is paired by name when the player's ROMs are read. */
			if (source[i][1] != BN4_NAVI_CHIPS || v == 3) {
				const XChipReg4 *r = xreg4_of(source[i][1] + (v == 3));
				CHECK(r && xguardian_bn4_chip(navi, v, false) == r->bn6 && !xchips_kept_out(r->bn6),
					"BN4 opponent %d, version %d did not pay his own chip", navi, v);
			}
			const XChipReg4 *ds = xreg4_of(source[i][1] + 2);
			CHECK(ds && xguardian_bn4_chip(navi, v, true) == ds->bn6 && xchips_kept_out(ds->bn6) && xreg4_dark(ds->bn6),
				"BN4 opponent %d, version %d must pay DS on a dark win only", navi, v);
		}
	}
	CHECK(!xguardian_bn4_chip(GUARDIAN_BN4_DUO, 3, true) && !xguardian_bn4_chip(GUARDIAN_BN4_BASS, 0, true) &&
		!xguardian_bn4_chip(1, 0, true), "a legend or BN6 opponent gave a BN4 DS chip");
	const XChipReg4 *neo = xreg4_of(320);
	CHECK(neo && neo->how == XREG_PA && dark_ran_add(0, neo->bn6, 0xFF) == DARK_RAN_BN4 && xchips_kept_out(neo->bn6) &&
		!dark_ran_add(0, XREG_BUGCHAIN, 0xFF) && xchips_kept_out(XREG_BUGCHAIN), "DarkNeo qualifies on use, BugChain never does");
}

static void test_bracket_draw(void) {
	static const struct { int navi, hp[3]; } bn6[] = {
		{ 1, { 400, 800, 1200 } }, { 2, { 500, 1000, 1500 } }, { 3, { 600, 1100, 1600 } }, { 4, { 700, 1200, 1700 } },
		{ 5, { 700, 1200, 1700 } }, { 6, { 800, 1300, 1800 } }, { 7, { 800, 1300, 1800 } }, { 8, { 900, 1400, 1900 } },
		{ 9, { 900, 1400, 1900 } }, { 10, { 900, 1400, 1900 } }, { 12, { 800, 1300, 1800 } }, { 13, { 900, 1400, 1900 } },
		{ 14, { 800, 1300, 1800 } }, { 15, { 1000, 1500, 2000 } }, { 16, { 1000, 1500, 2000 } }, { 18, { 1200, 1700, 2200 } },
	};
	BracketPool pool = { 0 };
	for (unsigned i = 0; i < sizeof bn6 / sizeof *bn6; ++i, ++pool.n) {
		pool.navi[pool.n] = (uint8_t)bn6[i].navi;
		for (int v = 0; v < 4; ++v) pool.hp[pool.n][v] = (int16_t)(v < 3 ? bn6[i].hp[v] : -1);
	}
	/* (act 3's guardian band is 800-1000: each rank's three rounds of it) */
	static const int bands[PACING_RANKS][3][2] = {
		{ { 400, 600 }, { 560, 800 }, { 680, 1000 } }, { { 480, 700 }, { 640, 900 }, { 800, 1100 } },
		{ { 560, 800 }, { 720, 1000 }, { 800, 1250 } }, { { 640, 900 }, { 800, 1100 }, { 880, 1400 } },
	};
	int lo, hi;
	for (int rank = 0; rank < PACING_RANKS; ++rank)
		for (int r = 0; r < 3; ++r) {
			pacing_round_band(2, rank, r, &lo, &hi);
			CHECK(lo == bands[rank][r][0] && hi == bands[rank][r][1], "act 3, rank %d, round %d: band %d-%d, not %d-%d", rank, r + 1, lo, hi,
				bands[rank][r][0], bands[rank][r][1]);
		}
	const int dive[3] = { 500, 1000, 1500 }, blast[3] = { 400, 800, 1200 };
	CHECK(pacing_round_version(dive, 2, 0, 1, 0) == 0 && pacing_round_version(dive, 3, 0, 1, 0) == 1 && pacing_round_version(dive, 3, 0, 0, 0) == 0,
		"DiveMan V1 in act 3, EX in act 4's round 2 (1000 in 700-1040), V1 in its round 1");
	CHECK(pacing_round_version(blast, 1, 2, 2, 0) == 1 && pacing_round_version(blast, 1, 0, 2, 0) == 0 && pacing_round_version(blast, 1, 2, 1, 0) == 0,
		"BlastMan EX in act 2 in The Red Sun Tournament's final alone (800 in 600-875)");
	Run before = run;
	int seen[19] = { 0 };
	for (uint32_t s = 1; s <= 600; ++s) {
		memset(&run, 0, sizeof run);
		run.seed = s * 2654435761u;
		run.biome_order[0] = 0;
		run.biome_order[1] = 1;
		run.biome_order[2] = 2;
		run.boss_order[0] = 1;   /* (act 1's guardian BlastMan, act 2's HeatMan, this act's GroundMan) */
		run.boss_order[1] = 5;
		run.boss_order[2] = 8;
		RunBracket b, back;
		run_bracket_draw(7, 0, 0, &pool, &b);
		CHECK(b.rank == 0, "seed %u: the bracket's rank %d", (unsigned)s, b.rank);
		for (int r = 0; r < 3; ++r) {
			int hp = -1;
			for (int i = 0; i < pool.n; ++i)
				if (pool.navi[i] == b.navi[r]) hp = pool.hp[i][b.version[r]];
			CHECK(hp >= bands[0][r][0] && hp <= bands[0][r][1] && hp == b.hp[r] && b.version[r] == 0, "seed %u: round %d's navi %d at %d HP, version %d, outside %d-%d",
				(unsigned)s, r + 1, b.navi[r], hp, b.version[r], bands[0][r][0], bands[0][r][1]);
			CHECK(b.navi[r] != 1 && b.navi[r] != 5 && b.navi[r] != 8, "seed %u: round %d's navi %d one of the run's guardians", (unsigned)s, r + 1, b.navi[r]);
			CHECK(!b.dark[r], "seed %u: round %d drawn with a dark win", (unsigned)s, r + 1);
			if (r == 0 && b.navi[r] > 0 && b.navi[r] < 19) seen[b.navi[r]]++;
		}
		CHECK(b.navi[0] != b.navi[1] && b.navi[0] != b.navi[2] && b.navi[1] != b.navi[2], "seed %u: the rounds %d, %d and %d", (unsigned)s, b.navi[0], b.navi[1],
			b.navi[2]);
		for (int o = 0; o < BRACKET_OTHERS; ++o) {
			CHECK(b.others[o] > 0 && b.others[o] != b.navi[0] && b.others[o] != b.navi[1] && b.others[o] != b.navi[2], "seed %u: the other %d is navi %d", (unsigned)s,
				o, b.others[o]);
			for (int k = 0; k < o; ++k) CHECK(b.others[k] != b.others[o], "seed %u: navi %d twice among the others", (unsigned)s, b.others[o]);
		}
		/* (the Navi the last tournament ended on, SlashMan: back in the second round, The Eagle Tournament's) */
		run_bracket_draw(7, 1, 6, &pool, &back);
		CHECK(back.rank == 1 && back.navi[1] == 6 && back.hp[1] == 800 && back.navi[0] != 6 && back.navi[2] != 6, "seed %u: the rematch: rounds %d, %d and %d",
			(unsigned)s, back.navi[0], back.navi[1], back.navi[2]);
	}
	/* (each Navi that fits as likely as another: round 1's two, DiveMan and SpoutMan) */
	CHECK(seen[2] > 200 && seen[3] > 200, "round 1 drew DiveMan %d and SpoutMan %d times in 600, not each about half", seen[2], seen[3]);
	test_bn4_prize();
	run = before;
}

/* The run's extras switched off (docs/game/meta/extras.md): no Glitch
 * warp, no tournament, and a layer without its Virus Battler the layer
 * with him but for him; a tournament's layers where the owner's calls of
 * 30 November 2026 place them (docs/game/tournament.md) */
/* The seasons (docs/game/seasons/): December's dates, the run's season in
 * extras_off's top bits apart from the extras, December's words where a
 * December run asks for them and none in a run of no season */
static void check_talk(const char *what, const char *s);
static void test_seasons(void) {
	CHECK(season_of_date(12, 1) == SEASON_DECEMBER && season_of_date(12, 31) == SEASON_DECEMBER, "December's days are its season");
	CHECK(season_of_date(11, 30) == SEASON_NONE && season_of_date(1, 1) == SEASON_NONE, "November and January are none");
	int was_debug = run_debug_season;
	run_debug_season = SEASON_DECEMBER;
	CHECK(season_today() == SEASON_DECEMBER, "--dev season=1 is December whatever the date");
	run_debug_season = -1;
	CHECK(season_today() == SEASON_NONE, "--dev season=-1 is none");
	run_debug_season = was_debug;
	CHECK(!strcmp(season_name(SEASON_DECEMBER), "December") && !strcmp(season_name(SEASON_NONE), "none"), "the seasons' names");
	CHECK(!strcmp(extra_words(EXTRA_SEASONAL)->name, "Seasonal"), "the seventh extra is Seasonal");
	Run before = run;
	memset(&run, 0, sizeof run);
	run.extras_off = (uint16_t)(1u << EXTRA_GLITCH | (unsigned)SEASON_DECEMBER << RUN_SEASON_SHIFT);
	char off[96];
	CHECK(extras_off_names(off, sizeof off, run.extras_off, " ") == 1 && !strcmp(off, "Glitch"), "the season's bits name no extra, got %s", off);
	CHECK(run_season() == SEASON_DECEMBER && run_extra(EXTRA_SEASONAL) && !run_extra(EXTRA_GLITCH), "the season beside the extras");
	const TownLines *t = town_lines_of(0);
	CHECK(t != &town_lines[0] && strstr(t->checks[9], "scarf") && t->checks[1] == town_lines[0].checks[1], "December's Central Town checks over its own");
	CHECK(strstr(town_december_folk(5, 0x2E, "x"), "freezing") && !strcmp(town_december_folk(5, 0x36, "x"), "x"), "December's folk where they have a line");
	int december = 0;
	for (int i = 0; i < 12; ++i) december += strstr(npc_line(2, i), "Brrr") || strstr(npc_line(2, i), "winter") || strstr(npc_line(2, i), "ice") || strstr(npc_line(2, i), "scarf");
	CHECK(december >= 3, "one bystander in three speaks of December, %d of 12", december);
	/* (the morning after the base camp's opening, in December too: seven of
	 * them and Lan's own door speak of the night, docs/game/base-camp.md) */
	town_call = TOWN_CALL_MORNING;
	t = town_lines_of(0);
	CHECK(strstr(t->checks[0], "pancakes") && strstr(t->checks[9], "scarf"), "the morning after the opening: his door's words over December's");
	check_talk("his door on the morning after the opening", t->checks[0]);
	static const struct { int cat, sprite; } up[] = { { 7, 0x0F }, { 5, 0x34 }, { 5, 0x36 }, { 5, 0x2E }, { 5, 0x38 }, { 5, 0x39 }, { 5, 0x2D } };
	for (size_t k = 0; k < sizeof up / sizeof *up; ++k) {
		const char *said = town_morning_folk(up[k].cat, up[k].sprite);
		CHECK(said, "%d:%02x speaks of the night the lights went out", up[k].cat, up[k].sprite);
		check_talk("the town on the morning after the opening", said);
		/* (and the second time, for the stars, the same seven know whose doing it was) */
		town_call = TOWN_CALL_FED;
		const char *since = town_morning_folk(up[k].cat, up[k].sprite);
		CHECK(since && strcmp(since, said), "%d:%02x says of the second night what it said of the first", up[k].cat, up[k].sprite);
		check_talk("the town on the morning he made breakfast", since);
		town_call = TOWN_CALL_MORNING;
	}
	CHECK(!town_morning_folk(5, 0x2C), "whoever slept through it says what they always say");
	town_call = TOWN_CALL_FED;
	CHECK(strstr(town_lines_of(0)->checks[0], "slippers"), "his door does not know that he is home: \"%s\"", town_lines_of(0)->checks[0]);
	check_talk("his door on the morning he made breakfast", town_lines_of(0)->checks[0]);
	town_call = TOWN_CALL_MORNING;
	run.extras_off = 0;
	t = town_lines_of(0);
	CHECK(strstr(t->checks[0], "pancakes") && t->checks[9] == town_lines[0].checks[9], "... and out of the season over the town's own");
	town_call = TOWN_CALL_NONE;
	CHECK(run_season() == SEASON_NONE && town_lines_of(0) == &town_lines[0], "a run of no season keeps the town's own lines");
	for (int i = 0; i < 12; ++i) CHECK(!strstr(npc_line(2, i), "Brrr"), "no December bystander out of the season");
	CHECK(!strcmp(looks_palette_name(LOOK_HOLIDAY), "Holiday") && LOOK_HOLIDAY == LOOK_PALETTES - 1, "the Holiday colours, the thirteenth palette");
	run = before;
}

static void test_extras(void) {
	Run before = run;
	int best = profile.best_depth, glitches = 0, shorts = 0, brackets = 0, dropped = 0;
	static uint8_t fake_rom[4];
	uint8_t *was4 = XR[XROM_BN4_RED_SUN_US].data;
	XR[XROM_BN4_RED_SUN_US].data = NULL;
	for (uint32_t s = 1; s <= 600; ++s) {
		memset(&run, 0, sizeof run);
		run.seed = s * 2654435761u;
		run.mode = s % 2 ? RUN_SHORT : RUN_ENDLESS;
		int glitch = 0;
		for (int d = 1; d <= 2 * CYCLE_LAYERS; ++d) glitch = run_glitch_at(d) ? d : glitch;
		XR[XROM_BN4_RED_SUN_US].data = NULL;
		/* (without BN4's ROM none: its screen shows every bracket) */
		for (int d = 1; d <= 2 * CYCLE_LAYERS; ++d) CHECK(!run_tourney_at(d), "seed %u: a tournament on layer %d without BN4's ROM", (unsigned)s, d);
		XR[XROM_BN4_RED_SUN_US].data = fake_rom;
		for (int d = 1; d <= 2 * CYCLE_LAYERS; ++d) {
			int loop = (d - 1) / CYCLE_LAYERS, p = (d - 1) % CYCLE_LAYERS, act = p / 3;
			/* (an act's first layer from the second act, never the Nest's, nor the Glitch warp's) */
			bool can = p < 18 && p % 3 == 0 && (loop || act >= 1) && (run.mode != RUN_SHORT || (!loop && act <= 2)) && d != glitch;
			CHECK(can || !run_tourney_at(d), "seed %u: a tournament on layer %d (act %d of cycle %d)", (unsigned)s, d, act + 1, loop + 1);
			run_debug_bracket = true;
			CHECK(run_tourney_at(d) == can, "seed %u: the dev's tournament on layer %d %s", (unsigned)s, d, can ? "missing" : "where none can stand");
			run_debug_bracket = false;
			if (can) { ++shorts; brackets += run_tourney_at(d); }
		}
		run.extras_off = 1 << EXTRA_GLITCH | 1 << EXTRA_TOURNEY;
		run_debug_bracket = true;
		for (int d = 1; d <= 2 * CYCLE_LAYERS; ++d) {
			CHECK(!run_glitch_at(d), "seed %u: a Glitch warp on layer %d with the Glitch layer off", (unsigned)s, d);
			CHECK(!run_tourney_at(d), "seed %u: a tournament on layer %d with the tournament off", (unsigned)s, d);
		}
		run_debug_bracket = false;
		XR[XROM_BN4_RED_SUN_US].data = was4;
		glitches += glitch != 0;
		/* (a Battler's layer made with him and without: the same but for him) */
		run.extras_off = 0;
		for (int d = 4; d <= 13 && dropped < 12 && s % 7 == 0; d += 3) {
			if (!layer_battler(d, LAYER_NORMAL)) continue;
			static NetObj with[MAX_OBJS];
			layer_generate(run.seed ^ (uint32_t)d, d, biome_for_depth(d), LAYER_NORMAL, &kit);
			int n = 0, teller = 0, hinter = 0;
			for (int i = 0; i < layer.nobj; ++i) {
				if (layer.obj[i].type == OBJ_BATTLER) continue;
				with[n++] = layer.obj[i];
				if (layer.teller == i + 1) teller = n;
				if (layer.hinter == i + 1) hinter = n;
			}
			run.extras_off = 1 << EXTRA_BATTLER;
			layer_generate(run.seed ^ (uint32_t)d, d, biome_for_depth(d), LAYER_NORMAL, &kit);
			run.extras_off = 0;
			CHECK(layer.nobj == n && !memcmp(with, layer.obj, (size_t)n * sizeof *with), "seed %u, layer %d: more than the Battler changed without him", (unsigned)s, d);
			CHECK(layer.teller == teller && layer.hinter == hinter, "seed %u, layer %d: a different Navi gives the clue without the Battler", (unsigned)s, d);
			++dropped;
		}
	}
	CHECK(brackets * 100 >= shorts * 18 && brackets * 100 <= shorts * 32, "a tournament on %d of the %d layers that can hold one, not about one in four", brackets, shorts);
	CHECK(glitches > 0 && dropped == 12, "%d Glitch layers, %d Battlers' layers made without him", glitches, dropped);
	profile.best_depth = best;
	run = before;
}

static uint32_t layer_make_hash(void) {
	Run before = run;   /* (the tests after it see the run as it was) */
	memset(&run, 0, sizeof run);
	run.seed = 0x5EED;
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 16);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	uint32_t h = 2166136261u;
	for (uint32_t s = 1; s <= 20; ++s) {
		int depth = 1 + (int)(s * 3 % 26), kind = s % 5 == 0 ? LAYER_UNDERNET : s % 7 == 0 ? LAYER_SECRET : LAYER_NORMAL;
		layer_generate(s * 104729u, depth, s % 2 ? (int)(s % BIOME_COUNT) : biome_for_depth(depth), kind, &kit);
		h = fnv(h, layer.cell, sizeof layer.cell);
		h = fnv(h, layer.level, sizeof layer.level);
		h = mix(h, layer.nstairs);
		for (int i = 0; i < layer.nstairs; ++i) h = mix(mix(mix(mix(mix(h, layer.stair[i].x), layer.stair[i].y), layer.stair[i].dir), layer.stair[i].wide), layer.stair[i].len);
		h = mix(h, layer.rise);
		h = mix(h, layer.nrooms);
		for (int i = 0; i < layer.nrooms; ++i) {
			const Room *r = &layer.rooms[i];
			h = mix(mix(mix(mix(mix(mix(mix(h, r->x), r->y), r->w), r->h), r->ax), r->ay), r->kind);
		}
		h = mix(h, layer.nobj);
		for (int i = 0; i < layer.nobj; ++i) {
			const NetObj *o = &layer.obj[i];
			h = mix(mix(mix(mix(h, o->type), (int)lroundf(o->x * 16)), (int)lroundf(o->y * 16)), o->param);
			h = mix(mix(mix(h, o->solid), o->npc_line), o->prop);
		}
		h = mix(mix(mix(mix(mix(h, layer.biome), layer.kind), layer.boss_layer), layer.boss_navi), layer.exit_room);
		h = mix(mix(mix(mix(h, layer.arena), layer.ante), layer.arena_dir), layer.layout);
		h = mix(mix(h, layer.sig), layer.sig_room);
		h = mix(mix(h, layer.arrive_side), layer.arrive_face);
		h = mix(h, layer.nprops);
		for (int i = 0; i < layer.nprops; ++i) {
			const NetProp *p = &layer.props[i];
			h = mix(mix(mix(mix(mix(mix(h, p->kind), p->faces), p->x), p->y), p->len), p->look);
		}
		h = set_pieces_hash(h);
	}
	run = before;
	return h;
}

/* (generation as dev recorded it; or changed with a bump's file beside it, the record dev's workflow's to set after the merge) */
static void test_layer_make(void) {
	uint32_t h = layer_make_hash();
	CHECK(h == LAYER_MAKE_RECORD_HASH || LAYER_MAKE > LAYER_MAKE_RECORD,
		"layer generation changed (hash 0x%08x, recorded 0x%08x at make %d): add a bump's file to src/net/layer_make.d/, "
		"%d-WORDS.txt, saying what changed (layer_make.h)", h, LAYER_MAKE_RECORD_HASH, LAYER_MAKE_RECORD, LAYER_MAKE + 1);
	if (h != LAYER_MAKE_RECORD_HASH && LAYER_MAKE > LAYER_MAKE_RECORD)
		printf("layer generation changed with its bump (make %d, hash 0x%08x): dev's workflow records it after the merge\n", LAYER_MAKE, h);
}


static bool on_stair(int x, int y) {
	for (int i = 0; i < layer.nstairs; ++i)
		if (stair_covers(&layer.stair[i], x, y)) return true;
	return false;
}

/* Each stair climbs from a ground landing to raised floor across its whole
 * width, with nothing beside its ramp; how many of its layer's raised
 * rooms have two stairs or more (a room on the way, a terrace). */
static int check_stairs(uint32_t seed, int rise) {
	CHECK(layer.rise == rise, "seed %u: rise %d", seed, layer.rise);
	for (int i = 0; i < layer.nstairs; ++i) {
		const Stair *st = &layer.stair[i];
		bool nx = st->dir == STAIR_UP_NX;
		int w = stair_w(st), h = stair_h(st);
		for (int k = 0; k < stair_wide(st); ++k) {
			int tx = nx ? st->x - 1 : st->x + k, ty = nx ? st->y + k : st->y - 1;       /* above the top */
			int fx = nx ? st->x + w : st->x + k, fy = nx ? st->y + k : st->y + h;       /* below the foot */
			CHECK(layer.level[ty][tx] && layer.cell[ty][tx] == C_PATH, "seed %u: stair %d tops onto no raised floor", seed, i);
			CHECK(!layer.level[fy][fx] && layer.cell[fy][fx] == C_PATH, "seed %u: stair %d has no landing", seed, i);
		}
		for (int a = 0; a < stair_len(st); ++a)
			for (int s = 0; s < 2; ++s) {
				int bx = nx ? st->x + a : s ? st->x + w : st->x - 1, by = nx ? (s ? st->y + h : st->y - 1) : st->y + a;
				CHECK(layer.cell[by][bx] != C_PATH || on_stair(bx, by), "seed %u: floor beside stair %d's ramp at %d,%d", seed, i, bx, by);
			}
	}
	for (int y = 1; y < MAP_H - 1; ++y)
		for (int x = 1; x < MAP_W - 1; ++x) {
			if (!layer.level[y][x]) continue;
			static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
			for (int k = 0; k < 4; ++k) {
				int ax = x + d[k][0], ay = y + d[k][1];
				bool ok = layer.cell[ay][ax] != C_PATH || layer.level[ay][ax] || on_stair(ax, ay);
				CHECK(ok, "seed %u: raised floor at %d,%d touches the ground", seed, x, y);
			}
		}
	for (int i = 0; i < layer.nobj; ++i)
		CHECK(!on_stair((int)layer.obj[i].x, (int)layer.obj[i].y), "seed %u: object %d on a stair", seed, i);
	int two = 0;
	for (int r = 0; r < layer.nrooms; ++r) {
		const Room *m = &layer.rooms[r];
		if (!layer.level[m->ay][m->ax]) continue;
		int n = 0;
		for (int i = 0; i < layer.nstairs; ++i) {
			const Stair *st = &layer.stair[i];
			int tx = st->dir == STAIR_UP_NX ? st->x - 1 : st->x, ty = st->dir == STAIR_UP_NX ? st->y : st->y - 1;
			n += tx >= m->x && tx < m->x + m->w && ty >= m->y && ty < m->y + m->h;
		}
		two += n >= 2;
	}
	return two;
}

/* Raised rooms are reached only by their stairs, which climb from a ground
 * landing to the room's floor: two panels wide (Sky's, the Undernet's), a
 * ladder one wide (Green's, CopyBot Comp's) and one four long climbing two
 * panels' height (the Graveyard's, docs/world/level-design/heights.md). */
static void test_stairs(void) {
	static const LayerKit ladders = { .stair_narrow = 3u, .rise = 32, .stair_len = { { 0, 2 }, { 0, 2 } }, .terraced = true };
	static const LayerKit deep = { .stair_narrow = 3u, .rise = 64, .stair_len = { { 0, 4 }, { 0, 4 } } };
	const LayerKit *kits[3] = { &kit, &ladders, &deep };
	const char *names[3] = { "two wide", "ladders", "deep ladders" };
	for (int k = 0; k < 3; ++k) {
		int layers = 0, stairs = 0, two = 0;
		for (uint32_t seed = 1; seed <= 400; ++seed) {
			int depth = 1 + (int)(seed % 25);
			layer_generate(seed * 7919u, depth, biome_for_depth(depth), LAYER_NORMAL, kits[k]);
			if (!layer.nstairs) continue;
			++layers;
			stairs += layer.nstairs;
			two += check_stairs(seed, kits[k]->rise);
		}
		/* (a stair rising 64 runs four panels, and wants a corridor five long) */
		CHECK(layers > (kits[k]->rise > 32 ? 20 : 150), "%s: only %d of 400 layers have a stair", names[k], layers);
		CHECK(two >= 5, "%s: only %d raised places with two stairs", names[k], two);
		printf("  stairs (%s): %d of 400 layers, %d stairs, %d rooms with two or more\n", names[k], layers, stairs, two);
	}
	/* an area without stairs keeps its layers flat */
	layer_generate(7919u, 2, BIOME_SKY, LAYER_NORMAL, &flat);
	CHECK(!layer.nstairs && !layer.rise, "flat area got a stair");
}

/* BN5's NaviCust program SoulT+1 as BN6's program 48 (docs/rom/navicust.md,
 * Program 48; src/core/xprograms.c, src/emu/xncp.c): how BN6's tables
 * grow for it, on made-up archives, and what a made-up BN5 ROM gives; then
 * the draft, which offers it only while the run holds a Soul and leads
 * with it where the layer's guardian gives one (docs/game/navicust.md, 11). */
static void test_xprograms(void) {
	/* a shape of five by five in seven by seven: a row down, a column right */
	static const uint8_t five[XPROGRAM_SHAPE5] = { 0, 0, 0, 0, 0,  0, 0, 1, 1, 0,  0, 0, 1, 1, 0 };
	uint8_t seven[XPROGRAM_SHAPE];
	xprogram_shape7(five, seven);
	int cells = 0;
	for (int i = 0; i < XPROGRAM_SHAPE; ++i) cells += seven[i];
	CHECK(cells == 4 && seven[2 * 7 + 3] && seven[2 * 7 + 4] && seven[3 * 7 + 3] && seven[3 * 7 + 4], "program 48: a 2x2 of BN5's grid lands at rows 2-3, columns 3-4 of BN6's");
	/* the names: five entries, the third and fourth one filler with the fifth, a label; a name in the third's place */
	static const uint8_t names[] = { 10, 0, 12, 0, 14, 0, 14, 0, 14, 0,  0x0B, 0xE6,  0x0C, 0xE6,  0x12, 0x1A, 0xE6, 0, 0, 0 };
	static const uint8_t name[] = { 0x1D, 0x34, 0x3A, 0x31 };
	uint8_t out[64];
	const XArchive arc = { names, sizeof names, 5 };
	size_t n = xprogram_name_add(&arc, 2, name, sizeof name, out, sizeof out);
	CHECK(n == 22 && !memcmp(out + 17, name, 4) && out[21] == 0xE6 && out[4] == 17 && out[6] == 14 && out[8] == 14 && !memcmp(out + 10, names + 10, 7),
		"program 48: a name after the archive's last entry, its entry's offset on it, the rest as they were (%u bytes)", (unsigned)n);
	CHECK(!xprogram_name_add(&arc, 0, name, sizeof name, out, sizeof out), "program 48: an entry with a text of its own is no filler");
	CHECK(!xprogram_name_add(&arc, 2, name, sizeof name, out, 21), "program 48: an archive that does not fit is refused");
	static const uint8_t command[] = { 0x1D, 0xE9 };
	CHECK(!xprogram_name_add(&arc, 2, command, sizeof command, out, sizeof out), "program 48: a name with a command in it is refused");
	/* the descriptions: a word (the length << 8), three entries, the second framed (five bytes, its lines, five bytes) */
	static const uint8_t descs[] = { 0, 25, 0, 0,  6, 0, 7, 0, 19, 0,  0xE6,  0xE8, 2, 0xF1, 0, 0, 0x0B, 0xE9, 0x0C, 0xEE, 0xFF, 0, 0, 0xE6,  0x1C, 0xE6 };
	static const uint8_t lines[] = { 0x0E, 0xE9, 0x9E, 0x02 };
	_Static_assert(sizeof descs == 25 + 1, "the made-up descriptions' length is their word's (and a byte past it)");
	uint8_t grown[64];
	const XArchive block = { descs, 25, 3 }, cut = { descs, 24, 3 };
	size_t g = xprogram_descs_grow(&block, 1, lines, sizeof lines, grown, sizeof grown);
	static const uint8_t entry[] = { 0xE8, 2, 0xF1, 0, 0, 0x0E, 0xE9, 0x9E, 0x02, 0xEE, 0xFF, 0, 0, 0xE6 };
	CHECK(g == 25 + 2 + sizeof entry && grown[1] == g && grown[4] == 8 && grown[6] == 9 && grown[8] == 21 && grown[10] == 23 &&
		!memcmp(grown + 12, descs + 10, 15) && !memcmp(grown + 27, entry, sizeof entry),
		"program 48: the descriptions with one more entry, in the second's frame, every offset two on (%u bytes)", (unsigned)g);
	CHECK(!xprogram_descs_grow(&cut, 1, lines, sizeof lines, grown, sizeof grown), "program 48: descriptions whose length is not their word's are refused");
	CHECK(!xprogram_descs_grow(&block, 1, lines, sizeof lines, grown, 30), "program 48: descriptions that do not fit are refused");
	/* without BN5's ROM: no program 48 anywhere */
	NaviShape shape;
	CHECK(!xprogram_soult() && !navicust_in_pool(XPROGRAM_SOULT) && !navicust_shape(XPROGRAM_SOULT * 4, &shape) && !navicust_color(XPROGRAM_SOULT),
		"program 48: none without BN5's ROM");
	/* a made-up BN5 ROM: SoulT+1's four records (white, pink, yellow, none), its 2x2, its name and its description */
	uint8_t *rom5 = calloc(ROM_SIZE, 1), *rom6 = calloc(ROM_SIZE, 1);
	if (!rom5 || !rom6) { CHECK(false, "program 48: no memory for the made-up ROMs"); free(rom5); free(rom6); return; }
	const uint32_t bus = 0x08000000u, at_shape = 0x00100000u, at_rec = BN5_NCP_RECORDS - bus + 16u * 4 * BN5_NCP_SOULT;
	static const uint8_t colors[4] = { 1, 3, 2, 0 };
	for (uint32_t v = 0; v < 4; ++v) {
		const uint8_t rec[16] = { 0, 1, 1, colors[v], 2, 0xFF, 0xFF, 0xFF, (uint8_t)at_shape, (uint8_t)(at_shape >> 8), (uint8_t)(at_shape >> 16), 8,
			(uint8_t)at_shape, (uint8_t)(at_shape >> 8), (uint8_t)(at_shape >> 16), 8 };
		memcpy(rom5 + at_rec + 16 * v, rec, sizeof rec);
	}
	memcpy(rom5 + at_shape, five, sizeof five);
	/* (its name "SoulT+1" in BN5's codes, the plus 0x99, which BN6 spells 0x9E) */
	static const uint8_t name5[] = { 0x1D, 0x34, 0x3A, 0x31, 0x1E, 0x99, 0x02, 0xE6 };
	uint8_t *names5 = rom5 + (BN5_NCP_NAMES - bus);
	names5[2 * BN5_NCP_SOULT] = 200;
	memcpy(names5 + 200, name5, sizeof name5);
	/* (its description: the frame, two lines, the frame) */
	uint8_t raw5[4 + 2 * (BN5_NCP_SOULT + 1) + 16] = { 0 }, lz5[4 + 9 * ((sizeof raw5 + 7) / 8) + 3];   /* (lz_literal's room: whole blocks of eight, then its padding) */
	static const uint8_t about5[] = { 0xE8, 2, 0xF1, 0, 0, 0x0E, 0xE9, 0x99, 0x02, 0xEE, 0xFF, 0, 0, 0xE6 };
	raw5[4 + 2 * BN5_NCP_SOULT] = 2 * (BN5_NCP_SOULT + 1);
	memcpy(raw5 + 4 + 2 * (BN5_NCP_SOULT + 1), about5, sizeof about5);
	memcpy(rom5 + (BN5_NCP_DESCS - bus), lz5, lz_literal(raw5, sizeof raw5, lz5));
	XProgram x;
	static const uint8_t name6[] = { 0x1D, 0x34, 0x3A, 0x31, 0x1E, 0x9E, 0x02 }, about6[] = { 0x0E, 0xE9, 0x9E, 0x02 };
	CHECK(xprogram_read(rom5, BN5_NCP_SOULT, &x) && x.name_len == sizeof name6 && !memcmp(x.name, name6, sizeof name6) && x.about_len == sizeof about6 &&
		!memcmp(x.about, about6, sizeof about6) && x.head[1][3] == 3 && x.head[0][1] == 1 && !memcmp(x.shape, seven, sizeof seven) && !memcmp(x.small, seven, sizeof seven),
		"program 48: BN5's record read: its name and lines in BN6's codes, its colours, its shape in seven by seven");
	CHECK(!xprogram_read(rom5, BN5_NCP_SOULT + 1, &x), "program 48: a record of no colour and no shape is refused");
	/* the draft with BN5's ROM read and a made-up BN6 ROM of no records: nothing of BN6's fits, so the draft is what SoulT+1's rule adds */
	static RomLayout layout;
	layout.navicust_programs = 0x13B22C;
	uint8_t *was5 = XR[XROM_BN5_DS_US].data;
	XR[XROM_BN5_DS_US].data = rom5;
	R.data = rom6;
	R.layout = &layout;
	NaviProgram p[NAVICUST_DRAFT];
	CHECK(xprogram_soult() && navicust_in_pool(XPROGRAM_SOULT) && navicust_shape(XPROGRAM_SOULT * 4 + 1, &shape) && shape.color == 3 && shape.kind == NAVI_PLUS &&
		!navicust_shape(XPROGRAM_SOULT * 4 + 3, &shape), "program 48: its variants' shapes with BN5's ROM read, none for the colourless");
	rng_seed(7);
	CHECK(!navicust_offerable(XPROGRAM_SOULT, 18) && navicust_draft_fitting(9, p, NULL, 0, 4, 4) == 0, "program 48: not offered while the run holds no Soul");
	navicust_set_soul(true, false);
	CHECK(navicust_offerable(XPROGRAM_SOULT, 3), "program 48: offerable from the first act while the run holds a Soul");
	navicust_set_soul(true, true);
	int got = navicust_draft_fitting(3, p, NULL, 0, 4, 4);
	CHECK(got == 1 && p[0].program == XPROGRAM_SOULT && (p[0].color == 1 || p[0].color == 2 || p[0].color == 3), "program 48: a Soul's guardian's draft leads with it (%d picks)", got);
	static const uint8_t held[1] = { XPROGRAM_SOULT * 4 };
	CHECK(navicust_adds_nothing(XPROGRAM_SOULT, held, 1) && navicust_draft_fitting(3, p, held, 1, 4, 4) == 0, "program 48: not offered beside the one held");
	navicust_set_soul(false, false);
	R.data = NULL;
	R.layout = NULL;
	XR[XROM_BN5_DS_US].data = was5;
	CHECK(!xprogram_soult(), "program 48: gone with BN5's ROM");
	free(rom5);
	free(rom6);
}

static void test_depth_plan(void) {
	memset(&run, 0, sizeof run);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	CHECK(!is_boss_depth(1) && !is_boss_depth(2) && is_boss_depth(3), "every third layer has a boss");
	CHECK(biome_for_depth(19) == BIOME_NEST && is_boss_depth(19), "layer 19 is the Cybeast Nest");
	CHECK(biome_for_depth(20) == run.biome_order[0], "the cycle restarts after the Nest");
	/* the short net: three acts, then the Nest on layer 10 (docs/game/meta/) */
	run.mode = RUN_SHORT;
	CHECK(is_boss_depth(3) && is_boss_depth(6) && is_boss_depth(9) && !is_boss_depth(8), "the short net's acts end in guardians");
	CHECK(biome_for_depth(9) == run.biome_order[2], "the short net's third act is the run's third area");
	CHECK(biome_for_depth(SHORT_LAYERS) == BIOME_NEST && is_boss_depth(SHORT_LAYERS), "the short net's Nest is layer 10");
	CHECK(layer_in_act(SHORT_LAYERS) == 0, "the short net's Nest counts as a first layer");
	/* (the RegUps, issue #51: 8 MB after the first act, 20 after the
	 * third, none on a guardian's layer or a side layer, none past
	 * REG_MAX) */
	int reg = REG_START;
	for (int d = 1; d <= SHORT_LAYERS; ++d) reg += layer_regup(d, LAYER_NORMAL);
	CHECK(reg == 20, "the short net's RegUps bring 20 MB, not %d", reg);
	CHECK(!layer_regup(3, LAYER_NORMAL) && !layer_regup(SHORT_LAYERS, LAYER_NORMAL) && !layer_regup(2, LAYER_UNDERNET), "no RegUp on a guardian's or a side layer");
	run.mode = RUN_ENDLESS;
	reg = REG_START;
	int at3 = 0, at18 = 0;
	for (int d = 1; d <= 6 * CYCLE_LAYERS; ++d) {
		reg += layer_regup(d, LAYER_NORMAL);
		if (d == 3) at3 = reg;
		if (d == 18) at18 = reg;
	}
	CHECK(at3 == 8 && at18 == 38 && reg <= REG_MAX && reg > REG_MAX - 3, "RegUps: %d MB after act 1, %d after act 6, %d at most", at3, at18, reg);
}


/* HP by navi and version (V1, EX, SP) as the ROM has them, for the checks */
static int fake_navi_hp(int navi, int version) {
	static const int hp[19][3] = {
		[1] = { 700, 1500, 1900 }, [2] = { 900, 1400, 1800 }, [3] = { 800, 1200, 1500 }, [4] = { 800, 1200, 1600 },
		[5] = { 1000, 1500, 2000 }, [6] = { 600, 1300, 1700 }, [7] = { 1000, 1500, 2000 }, [8] = { 800, 1200, 1500 },
		[9] = { 1000, 1500, 2000 }, [10] = { 900, 1300, 1800 }, [11] = { 1800, 2000, 2000 }, [12] = { 400, 800, 1400 },
		[13] = { 500, 1000, 1500 }, [14] = { 700, 1200, 1600 }, [15] = { 800, 1100, 1600 }, [16] = { 900, 1300, 1700 },
		[18] = { 1200, 1600, 2000 },
	};
	return navi > 0 && navi < 19 && version >= 0 && version < 3 && hp[navi][0] ? hp[navi][version] : -1;
}

static void test_pacing(void) {
	/* acts and cycles */
	CHECK(pacing_act(1) == 0 && pacing_act(3) == 0 && pacing_act(4) == 1 && pacing_act(18) == 5 && pacing_act(19) == 6,
		"acts of three layers, then the Nest");
	CHECK(pacing_act(20) == 0 && pacing_loop(20) == 1 && pacing_loop(19) == 0, "the second cycle begins at 20");
	/* bands rise with the acts and the cycles; an easy battle stays below */
	for (int d = 1; d < 19; ++d) {
		PacingBand a = pacing_band(d, false, false), b = pacing_band(d + 1, false, false), e = pacing_band(d, false, true);
		CHECK(b.hi >= a.hi && b.cap >= a.cap, "the band never falls from depth %d to %d", d, d + 1);
		CHECK(e.hi <= a.hi && e.hi >= a.lo, "the easy band at depth %d lies in the lower half", d);
		CHECK(pacing_band(d, true, false).hi >= a.hi, "a challenge at depth %d is at least as hard", d);
		CHECK(pacing_band(d + CYCLE_LAYERS, false, false).hi > a.hi, "the next cycle is harder at depth %d", d);
	}
	CHECK(pacing_band(1, false, false).cap <= 50, "the first act keeps hits to half of 100 HP");
	/* versions: V1 through two acts, never above SP, no rares early */
	for (int i = 0; i < 200; ++i) {
		CHECK(pacing_virus_version(1 + i % 6, false) == 0, "V1 in the first two acts");
		int v = pacing_virus_version(1 + i % 60, i & 1);
		CHECK(v >= 0 && v <= 3, "a version from V1 to SP");
	}
	for (int roll = 0; roll < 100; ++roll) CHECK(!pacing_rare(1 + roll % 6, roll), "no rare virus in the first two acts");
	/* areas: easy first, late last, none twice */
	static const int opening[] = { BIOME_CENTRAL, BIOME_COMP, BIOME_SEASIDE };
	static const int late[] = { BIOME_SKY, BIOME_WEATHER_COMP, BIOME_ACDC_HP, BIOME_COPYBOT_COMP };
	for (uint32_t seed = 1; seed <= 300; ++seed) {
		rng_seed(seed);
		uint8_t o[4];
		pacing_area_order(o);
		bool first = false, last = false;
		for (int i = 0; i < 3; ++i) first |= o[0] == opening[i];
		for (int i = 0; i < 4; ++i) last |= o[3] == late[i];
		CHECK(first, "seed %u: act 1 in an opening area (%d)", seed, o[0]);
		/* (each act's area among those its way on may offer instead) */
		for (int a = 0; a < 4; ++a) {
			uint8_t pool[PACING_AREA_POOL];
			int n = pacing_area_pool(a, pool);
			bool in = false;
			for (int i = 0; i < n; ++i) in |= pool[i] == o[a];
			CHECK(in, "seed %u: act %d's area in its pool", seed, a + 1);
		}
		CHECK(last, "seed %u: act 4 in a late area (%d)", seed, o[3]);
		for (int i = 0; i < 4; ++i)
			for (int j = i + 1; j < 4; ++j) CHECK(o[i] != o[j], "seed %u: an area twice", seed);
	}
	/* guardians: the first act meets a light navi even from a heavy pool */
	static const uint8_t others[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18 };
	static const uint8_t heavy[4] = { 18, 15, 12, 18 }, sky_hp[4] = { 4, 10, 16, 4 };
	for (uint32_t seed = 1; seed <= 100; ++seed) {
		rng_seed(seed);
		int g = pacing_guardian_pick(heavy, others, (int)sizeof others, 0, 0, false, fake_navi_hp);
		CHECK(g == 12 || g == 13 || g == 6, "the lab comps' first-act guardian is BlastMan, DiveMan or SpoutMan, got %d", g);
		g = pacing_guardian_pick(sky_hp, others, (int)sizeof others, 0, 0, false, fake_navi_hp);
		CHECK(fake_navi_hp(g, 0) <= 600, "a first-act guardian of 600 HP at most, got %d", g);
	}
	/* act 2's six: three V1s of 800 held to its band's top, 700, there on
	 * the first cycle alone; EraseMan not among them */
	static const int held[] = { 3, 8, 15 };
	for (int i = 0; i < 3; ++i) {
		int n = held[i];
		CHECK(pacing_guardian_hp(n, 1, 0, 0, 800) == 700 && pacing_guardian_miss(n, 1, 0, false, fake_navi_hp) == 0, "guardian %d is fought at 700 in act 2", n);
		CHECK(pacing_guardian_hp(n, 1, 0, 1, 1200) == 1200 && pacing_guardian_hp(n, 1, 1, 2, 1500) == 1500 && pacing_guardian_hp(n, 2, 0, 0, 800) == 800 &&
			pacing_guardian_hp(n, 1, 0, 0, -1) == -1, "guardian %d at his own HP at EX, on a later cycle, in act 3 and where it is not known", n);
	}
	CHECK(pacing_guardian_hp(4, 1, 0, 0, 800) == 800 && pacing_guardian_hp(6, 1, 0, 0, 600) == 600, "EraseMan and SpoutMan at their own HP");
	unsigned second = 0;
	static const uint8_t undernet[4] = { 3, 3, 4, 13 }, sky[4] = { 8, 8, 2, 15 };
	for (uint32_t seed = 1; seed <= 200; ++seed) {
		rng_seed(seed);
		second |= 1u << pacing_guardian_pick(heavy, others, (int)sizeof others, 1, 0, false, fake_navi_hp);
		second |= 1u << pacing_guardian_pick(undernet, others, (int)sizeof others, 1, 0, false, fake_navi_hp);
		second |= 1u << pacing_guardian_pick(sky, others, (int)sizeof others, 1, 0, false, fake_navi_hp);
	}
	CHECK(second == (1u << 1 | 1u << 3 | 1u << 6 | 1u << 8 | 1u << 14 | 1u << 15), "act 2 meets HeatMan, SlashMan, SpoutMan, TenguMan, CircusMan and JudgeMan, got %x", second);
	CHECK(pacing_guardian_version(18, 3, 0, false, fake_navi_hp) == 0, "Colonel V1 in the fourth act");
	CHECK(pacing_guardian_version(3, 3, 0, false, fake_navi_hp) == 1, "SlashMan EX in the fourth act");
	CHECK(pacing_guardian_version(3, 0, 1, false, fake_navi_hp) == 2, "SP on the second cycle");
	/* BN5's guardians (docs/game/bosses/bn5-navis.md): the lowest version
	 * whose HP reaches their band, BN6's guardians' since they fight in
	 * BN6's engine (400-600 in act 1; the three-quarters discount stood for
	 * the Cross that never came into BN5's), V2 at least from act 4, and
	 * their HP capped at its top, never raised (BN5's own HP: KnightMan
	 * 600/900/1600/1800, ShadowMan 500/700/1200/1600, ToadMan 700/900/1200/
	 * 1500, TomahawkMan 700/900/1400/1800, Colonel 400/1200/1800/2000) */
	const int knight[4] = { 600, 900, 1600, 1800 }, shadow[4] = { 500, 700, 1200, 1600 }, toad[4] = { 700, 900, 1200, 1500 },
		tomahawk[4] = { 700, 900, 1400, 1800 }, colonel[4] = { 400, 1200, 1800, 2000 };
	CHECK(pacing_xguardian_version(knight, 0, 0, false) == 0 && pacing_xguardian_version(knight, 1, 0, false) == 0, "KnightMan V1 in acts 1-2");
	CHECK(pacing_xguardian_version(knight, 1, 0, true) == 1 && pacing_xguardian_hp(900, 1, 0) == 700, "threat 4's V2 from act 2, capped at 700");
	CHECK(pacing_xguardian_version(toad, 0, 0, false) == 0 && pacing_xguardian_hp(700, 0, 0) == 600, "ToadMan V1 in act 1, held to 600");
	CHECK(pacing_xguardian_hp(600, 0, 0) == 600, "KnightMan's 600 his own in act 1");
	CHECK(pacing_xguardian_version(shadow, 0, 0, false) == 0 && pacing_xguardian_version(shadow, 1, 0, false) == 1 &&
		pacing_xguardian_hp(700, 1, 0) == 700, "ShadowMan V1 in act 1, V2 at 700 in act 2");
	CHECK(pacing_xguardian_hp(500, 2, 0) == 500, "never raised to the band's floor");
	CHECK(pacing_xguardian_version(tomahawk, 2, 0, false) == 1 && pacing_xguardian_version(tomahawk, 3, 0, false) == 2 &&
		pacing_xguardian_hp(1400, 3, 0) == 1300, "TomahawkMan V2 in act 3, V3 held to 1300 in act 4");
	CHECK(pacing_xguardian_version(colonel, 4, 0, false) == 1, "Colonel V2 in the Undernet's act");
	CHECK(pacing_xguardian_version(colonel, 4, 1, false) == 3 && pacing_xguardian_hp(2000, 4, 1) == 2000, "SP, his own HP, on a later cycle");
	/* BN4's by the same rule where its areas' records set them (docs/game/bosses/bn4-navis.md; BN4's own HP: GutsMan
	 * 500/900/1300/1700, WoodMan 1000/1500/2000/2500, JunkMan 800/1100/1500/1800), each an older net's moved Navi */
	const int guts[4] = { 500, 900, 1300, 1700 }, wood[4] = { 1000, 1500, 2000, 2500 }, junk[4] = { 800, 1100, 1500, 1800 };
	CHECK(pacing_xguardian_version(guts, 0, 0, false) == 0 && pacing_xguardian_version(guts, 1, 0, false) == 1 &&
		pacing_xguardian_hp(900, 1, 0) == 700, "GutsMan V1 in act 1, V2 held to 700 in act 2");
	CHECK(pacing_xguardian_version(wood, 1, 0, false) == 0 && pacing_xguardian_hp(1000, 1, 0) == 700 && pacing_xguardian_hp(1000, 2, 0) == 1000,
		"WoodMan V1 in acts 2 and 3, held to 700 in act 2");
	CHECK(pacing_xguardian_version(junk, 4, 0, false) == 1 && pacing_xguardian_version(junk, 5, 0, false) == 2, "JunkMan V2 then V3 in the deep");
	CHECK(guardian_moved(GUARDIAN_OLDER_FIRST) && guardian_moved(GUARDIAN_BN4_FIRST + 1) && !guardian_moved(1) && !guardian_moved(GUARDIAN_DARKLOID_FIRST),
		"BN5's six and BN4's Navis the older net's moved guardians, BN6's and the Darkloids not");
	/* (Team ProtoMan's, their Team Colonel partners' second guardians: docs/game/team-protoman.md, Where they stand) */
	CHECK(guardian_moved(GUARDIAN_TEAM_FIRST + 1) && guardian_moved(GUARDIAN_TEAM_LAST) && guardian_bn5_ai(GUARDIAN_TEAM_LAST) == BN5_NAVI_MEDDY,
		"Team ProtoMan's the older net's moved guardians, Meddy BN5's AI 6");
	/* heals: the middle layer of each act on the first two cycles, and the
	 * run's first layer */
	CHECK(pacing_heal_certain(2) && pacing_heal_certain(17) && pacing_heal_certain(1) && !pacing_heal_certain(3) &&
		!pacing_heal_certain(19) && !pacing_heal_certain(1 + CYCLE_LAYERS), "a heal on each act's middle layer and the first");
	CHECK(pacing_heal_certain(2 + CYCLE_LAYERS) && !pacing_heal_certain(2 + 2 * CYCLE_LAYERS), "the third cycle drops it");
	/* the Net's clock (docs/world/home/going-back.md): a tenth more a notch on a
	 * guardian's HP, the stats rows' top kept */
	CHECK(pacing_clock_hp(400, 0) == 400 && pacing_clock_hp(400, 3) == 520 && pacing_clock_hp(4000, 2) == PACING_HP_MOST &&
		pacing_clock_hp(-1, 2) == -1, "the clock's notches on a guardian's HP");
	/* ... and the acts a trip back goes to: the last two won, newest first,
	 * as their middle layers, never the Nest's */
	int older[PACING_OLDER];
	CHECK(pacing_older_acts(1, older) == 0 && pacing_older_acts(3, older) == 0, "no trip back before an act is won");
	CHECK(pacing_older_acts(4, older) == 1 && older[0] == 2, "after act 1, its middle layer");
	CHECK(pacing_older_acts(10, older) == 2 && older[0] == 8 && older[1] == 5, "before the short net's Nest, acts 3 and 2");
	CHECK(pacing_older_acts(19, older) == 2 && older[0] == 17 && older[1] == 14, "before the endless Nest, the Graveyard and the Undernet");
	CHECK(pacing_older_acts(20, older) == 2 && older[0] == 17 && older[1] == 14, "a new cycle: the last one's acts, not its Nest");
	CHECK(pacing_older_acts(23, older) == 2 && older[0] == 21 && older[1] == 17, "and on into the cycle before");
}

/* The town's moves (src/world/townmath.h): a moved tile shows the same
 * world point the source tile showed, moved. */
static void test_town_moves(void) {
	CHECK(town_move_keeps_tiles(0, 0) && town_move_keeps_tiles(-24, 0) && town_move_keeps_tiles(1, 1) && town_move_keeps_tiles(36, 0), "even moves keep the tile grid");
	CHECK(!town_move_keeps_tiles(1, 0) && !town_move_keeps_tiles(0, -3), "odd moves do not");
	CHECK(town_move_keeps_pattern(8, 0) && town_move_keeps_pattern(4, 4) && town_move_keeps_pattern(4, -4) && town_move_keeps_pattern(-4, -12),
		"moves on the (4, 4), (4, -4) lattice keep the brick");
	CHECK(!town_move_keeps_pattern(0, 4) && !town_move_keeps_pattern(2, 2) && !town_move_keeps_pattern(36, 0), "others do not");
	/* Central Town's 132 x 72 tiles onto a 152 x 84 map, moves of every kind */
	static const int moves[][2] = { { 0, 0 }, { 8, 0 }, { 1, 1 }, { -24, 0 }, { 36, 0 }, { -4, -12 }, { 3, -5 } };
	for (int m = 0; m < (int)(sizeof moves / sizeof *moves); ++m)
		for (int wx = -200; wx <= 200; wx += 38)   /* (even: the half pixel of an odd y - x rounds either way) */
			for (int wy = -160; wy <= 320; wy += 42) {
				int dx = moves[m][0], dy = moves[m][1];
				int sx = area_px(132, wx, wy), sy = area_py(72, wx, wy);
				int tx = area_px(152, wx + 8 * dx, wy + 8 * dy), ty = area_py(84, wx + 8 * dx, wy + 8 * dy);
				int mx, my;
				town_move_tile(sx >> 3, sy >> 3, 132, 72, dx, dy, 152, 84, &mx, &my);
				CHECK(mx == tx >> 3 && my == ty >> 3 && (sx & 7) == (tx & 7) && (sy & 7) == (ty & 7),
					"move (%d, %d): world (%d, %d) in tile (%d, %d), moved to (%d, %d), drawn in (%d, %d)", dx, dy, wx, wy, sx >> 3, sy >> 3, mx, my, tx >> 3, ty >> 3);
			}
}

/* Text for the chat box (ta_talk's boxes): only characters the game's
 * charmap has, known speaker marks, boxes that fit ta_pages' buffer and
 * words that fit a line. */
static void check_pages(const char *what, const char *s);
static void check_talk(const char *what, const char *s) {
	if (!s) return;
	check_pages(what, s);
	static const char marks[] = "LMDPBCYHNERGIXAKTOJWSFZ1V";
	static const char punct[] = " *-=:%?+!&,.;'\"~/()>_\n|";
	int box = 0, word = 0;
	for (const char *p = s; *p; ++p) {
		if (*p == '@') {
			CHECK((p == s || p[-1] == '|') && p[1] && strchr(marks, p[1]), "%s: a speaker mark out of place or unknown in \"%s\"", what, s);
			if (p[1]) ++p;
			continue;
		}
		bool ok = (*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9') || strchr(punct, *p);
		CHECK(ok, "%s: '%c' is not in the charmap: \"%s\"", what, *p, s);
		if (*p == '|') { box = word = 0; continue; }
		CHECK(++box < 197, "%s: a box over ta_pages' buffer with its speaker mark: \"%s\"", what, s);
		word = *p == ' ' || *p == '\n' ? 0 : word + 1;
		CHECK(word <= 20, "%s: a word longer than a line: \"%s\"", what, s);
	}
	CHECK(s[0] && s[strlen(s) - 1] != '|', "%s: an empty box: \"%s\"", what, s);
}

/* a read says two of its calls at most, so every pair of the HOLDS_* bits
 * has every read there is: the k-th, none of them last */
enum { HOLDS_BITS = 17, HOLDS_PAIRS = HOLDS_BITS * HOLDS_BITS };
_Static_assert(HOLDS_SPIRITS == 1u << (HOLDS_BITS - 1), "HOLDS_BITS counts the HOLDS_* bits");
static unsigned holds_pair(int k) {
	return k == HOLDS_PAIRS ? 0 : 1u << k % HOLDS_BITS | 1u << k / HOLDS_BITS;
}

/* A fork's read (docs/world/level-design/fork-read.md): what layer_holds
 * says a seed puts on a layer is what layer_generate puts there, a
 * telegraph that never lies; and its words for every mix of calls. */
static void test_fork_read(void) {
	Run before = run;
	memset(&run, 0, sizeof run);
	run.seed = 0x5EED;
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 16);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	static const struct { int type; unsigned holds; } told[] = {
		{ OBJ_CHALLENGE, HOLDS_SERVER }, { OBJ_PROGRAMS, HOLDS_PROGRAMS }, { OBJ_TRADER, HOLDS_TRADER },
		{ OBJ_BUGTRADER, HOLDS_BUGTRADER }, { OBJ_SHOP, HOLDS_DEALER }, { OBJ_HEAL, HOLDS_HEAL },
	};
	int wrong = 0, read = 0;
	for (uint32_t s = 1; s <= 300; ++s) {
		int depth = 1 + (int)(s * 7 % 18), kind = s % 4 == 0 ? LAYER_UNDERNET : s % 4 == 1 ? LAYER_GLITCH : LAYER_NORMAL;
		int biome = kind == LAYER_UNDERNET ? BIOME_UNDERNET : s % 3 ? (int)(s % 6) : biome_for_depth(depth);
		uint32_t seed = s * 2654435761u ^ 0xF0F0u;
		unsigned holds = layer_holds(seed, depth, biome, kind);
		layer_generate(seed, depth, biome, kind, &kit);
		for (size_t k = 0; k < sizeof told / sizeof *told; ++k) {
			if ((holds & HOLDS_GUARDIAN) && (told[k].type == OBJ_SHOP || told[k].type == OBJ_HEAL)) continue;   /* (the last stop's, unread) */
			bool there = false;
			for (int i = 0; i < layer.nobj; ++i) there |= layer.obj[i].type == told[k].type;
			if (there != ((holds & told[k].holds) != 0)) {
				if (wrong++ < 4) printf("  fork read: seed %u depth %d biome %d kind %d, object %d %s\n", (unsigned)seed, depth, biome, kind,
					told[k].type, there ? "built, not read" : "read, not built");
			}
			read += there;
		}
	}
	CHECK(wrong == 0, "a fork's read differs from the layer built in %d of %d calls", wrong, read);
	for (int k = 0; k <= HOLDS_PAIRS; ++k) {
		unsigned h = holds_pair(k);
		check_talk("a fork's read at its pad", fork_words(h, false, FORK_PAD));
		const char *portal = fork_words(h, false, FORK_PORTAL);
		if (portal) check_talk("a fork's read at a portal", portal);
	}
	check_talk("a fork's read of a dark layer", fork_words(0, true, FORK_PAD));
	run = before;
}

/* a line's width as the game draws it: BN6's chat font's advance widths
 * (BN6_CHAT_FONT_WIDTHS, read from Gregar for the characters the reads
 * use: numbers only), 6 pixels for f, i, j, l and I, 7 for most lower
 * case letters, 8 for the rest */
static int widest_letters(const char *s) {
	int w = 0;
	for (; *s; ++s) w += strchr("fijlI", *s) ? 6 : strchr("bcdghknopqrstu", *s) ? 7 : 8;
	return w;
}

/* the next word of `s` from `*p` (a speaker's mark and the boxes' bars passed over) into `out`: false at the end */
static bool read_word(const char **p, char *out, size_t n) {
	const char *s = *p;
	for (;;) {
		while (*s == ' ' || *s == '|' || *s == '\n') ++s;
		if (s[0] == '@' && s[1] && s[2] == ' ') { s += 3; continue; }
		break;
	}
	size_t k = strcspn(s, " |\n");
	snprintf(out, n, "%.*s", (int)k, s);
	*p = s + k;
	return k > 0;
}

/* One read of the ROUTE screen's as its NAVIGATOR box shows it: every
 * page three lines or fewer, no line past the page's edge, and every word
 * of it on a page, in order (the box once cut a read at its third line) */
static int route_read_paged;
static void check_route_read(const char *what, const char *read) {
	if (!read) return;
	CHECK(strlen(read) < sizeof ((ForkWay *)0)->read, "%s: the read is longer than a way's: \"%s\"", what, read);
	ForkReadPage page;
	int pages = fork_read_page(read, 0, FORK_READ_W, widest_letters, &page);
	CHECK(pages >= 1, "%s: no page: \"%s\"", what, read);
	int boxes = 1;
	for (const char *q = read; *q; ++q) boxes += *q == '|';
	CHECK(pages == boxes, "%s: a line spills onto another page: %s", what, read);
	const char *p = read;
	char want[64], got[64];
	for (int k = 0; k < pages; ++k) {
		fork_read_page(read, k, FORK_READ_W, widest_letters, &page);
		CHECK(page.n >= 1 && page.n <= FORK_READ_LINES, "%s: page %d of %d holds %d lines: \"%s\"", what, k + 1, pages, page.n, read);
		for (int i = 0; i < page.n; ++i) {
			CHECK(widest_letters(page.line[i]) <= FORK_READ_W, "%s: \"%s\" passes the page's edge", what, page.line[i]);
			for (const char *l = page.line[i]; read_word(&l, got, sizeof got);) {
				bool more = read_word(&p, want, sizeof want);
				CHECK(more && !strcmp(want, got), "%s: page %d shows \"%s\" for \"%s\": \"%s\"", what, k + 1, got, more ? want : "(the end)", read);
			}
		}
	}
	CHECK(!read_word(&p, want, sizeof want), "%s: \"%s\" and on never shown: \"%s\"", what, want, read);
	route_read_paged += pages > 1;
}

/* Every read the ROUTE screen can show (docs/game/ways-on.md, The
 * NAVIGATOR box): an act's fork's ways (the second layer for every mix of
 * calls, a dark layer, the Glitch layer, the Undernet's), and Lan's HP's
 * (every area's way on with every guardian, met or not, dark or a
 * special route, with every portal's call; the sealed way, the route
 * missed, every way back) */
static void test_route_reads(void) {
	Run before = run;
	char what[96];
	for (int k = 0; k <= HOLDS_PAIRS; ++k) check_route_read("an act's fork, the second layer", fork_words(holds_pair(k), false, FORK_PAD));
	/* (the areas' games with the Cross for each, cross_tricks.h) */
	run.form = RUN_FORM_CROSS;
	for (int navi = 1; navi <= RUN_CROSS_NAVIS; ++navi) {
		run.cross_held = (uint16_t)(1u << (navi - 1));
		static const unsigned games[] = { HOLDS_LOOKOUTS, HOLDS_KITCHEN, HOLDS_FIRE };
		for (int g = 0; g < 3; ++g) {
			check_talk("a fork's read with a Cross for it", fork_words(games[g], false, FORK_PAD));
			check_route_read("an act's fork, a Cross for its game", fork_words(games[g], false, FORK_PAD));
			check_route_read("Lan's HP, a Cross for the way's game", fork_words(games[g], false, FORK_PORTAL));
		}
	}
	run = before;
	check_route_read("an act's fork, a dark layer", fork_words(0, true, FORK_PAD));
	check_route_read("an act's fork, the Glitch layer", glitch_way_words());
	check_route_read("an act's fork, Crosstalk", fork_radio_words());
	for (int k = 0; legend_at(k); ++k) {
		int navi = legend_at(k);
		const char *name = guardian(navi)->name;
		const char *read = legend_read(navi, false);
		CHECK(!strstr(read, name), "a legend named before its first meeting: %s", read);
		check_route_read("an unknown legend", read);
		read = legend_read(navi, true);
		CHECK(strstr(read, name), "a familiar legend unrecognized: %s", read);
		check_route_read("a known legend", read);
	}
	for (int deeper = 0; deeper <= 1; ++deeper)
		for (int server = 0; server <= 1; ++server) check_route_read("an act's fork, the Undernet", undernet_way_words(deeper, server));
	enum { CALLS = 7 };
	static const unsigned portal[CALLS] = { HOLDS_TOURNEY, HOLDS_SERVER, HOLDS_LOOKOUTS, HOLDS_KITCHEN, HOLDS_FIRE, HOLDS_PROGRAMS, HOLDS_TRADER };
	/* (a box is laid out alone, so each guardian's with no call and each
	 * mix of calls with one guardian's reach every box there is) */
	for (int met = 0; met <= 1; ++met) {
		if (met)
			for (int navi = 1; navi <= GUARDIAN_BN4_LAST; ++navi) rival_result(navi, RIVAL_MEGAMAN_WON, NULL, 1);
		for (int b = 0; b < BIOME_COUNT; ++b)
			for (int navi = 0; navi <= GUARDIAN_BN4_LAST; ++navi)
				for (unsigned m = 0; m < 1u << CALLS; ++m) {
					if (m && navi != SUPER_CYBEAST && navi != 1) continue;
					unsigned holds = 0;
					for (int i = 0; i < CALLS; ++i) holds |= m & (1u << i) ? portal[i] : 0;
					snprintf(what, sizeof what, "Lan's HP, area %d's way (guardian %d%s)", b, navi, met ? ", met" : "");
					for (int dark = 0; dark <= 1; ++dark)
						for (int route = 0; route <= 1; ++route) check_route_read(what, home_port_words(b, navi, dark, false, route, holds));
				}
	}
	rivals_load();
	check_route_read("Lan's HP, the sealed dark way", home_port_words(0, 0, true, true, false, 0));
	check_route_read("Lan's HP, the route missed", home_missed_words());
	for (int b = 0; b < BIOME_COUNT; ++b)
		for (int taught = 0; taught <= 1; ++taught)
			for (int clock = 0; clock <= 6; ++clock) {
				snprintf(what, sizeof what, "Lan's HP, the way back to area %d (clock %d)", b, clock);
				check_route_read(what, home_back_portal_words(b, taught, clock));
			}
	CHECK(route_read_paged > 0, "the ROUTE screen's reads: none turns a page, so the test reads none longer than the box");
	run = before;
}

/* The copy's arm tips have floor, the walk between them reaches it
 * directly and every other object keeps clear of the whole circuit. */
static void check_heart(uint32_t seed) {
	const NetHeart *a = &layer.heart;
	int r = a->radius, dx = dir_dx[a->dir], dy = dir_dy[a->dir];
	CHECK(r == 2 || r == 3, "seed %u: no circuit for the copy", seed);
	if (!r) return;
	CHECK(layer_detour(a->x, a->y) > 0 && walk_to(0, OBJ_COPY) >= r + 2, "seed %u: the copy needs a reachable detour", seed);
	for (int k = 0; k <= r + 3; ++k)
		CHECK(layer.cell[a->y + k * dy][a->x + k * dx] == C_PATH, "seed %u: the copy's approach broken at %d", seed, k);
	for (int i = 0; i < 2; ++i) {
		int k = r + 1 + i, s = i ? r : -r;
		int x = a->x + k * dx - s * dy, y = a->y + k * dy + s * dx;
		CHECK(layer.cell[y][x] == C_PATH && !layer.cell[y - dy][x - dx], "seed %u: arm %d missing its tip", seed, i);
	}
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		int x = (int)o->x - a->x, y = (int)o->y - a->y, k = x * dx + y * dy, s = y * dx - x * dy;
		if (o->type == OBJ_COPY) CHECK(k == r + 3 && !s, "seed %u: the copy stands off its centre", seed);
		else CHECK(k < 2 || k > 2 * r + 2 || abs(s) > r, "seed %u: object %d on the circuit", seed, o->type);
	}
}

/* The run's Glitch layer (docs/game/glitch-layer.md): one run in three
 * holds one, on an act's first layer from the second act, never two; its
 * warp stands on that layer in a dark warp's place, away from the arrival;
 * its own layer holds the copy and its exit back to the run, its data the
 * deeper the farther off the way, and the copy's forms are guardians, none
 * twice, none a super boss nor the act's guardian ahead */
static void glitch_layers(uint32_t seed, int depth) {
	int biome = biome_for_depth(depth), copies = 0, exits = 0, deep_far = 0, deep_way = 0;
	/* (its way in the exit pad's fork of that layer, the Undernet's detour never beside it: docs/game/ways-on.md) */
	CHECK(run_glitch_at(depth), "seed %u depth %d: the layer's exit pad does not lead to the run's Glitch layer", (unsigned)seed, depth);
	layer_generate(seed ^ 0x77u, depth, biome, LAYER_GLITCH, &kit);
	check_heart(seed);
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		copies += o->type == OBJ_COPY;
		exits += o->type == OBJ_RETURN;
		CHECK(o->type != OBJ_EXIT && o->type != OBJ_BOSS, "seed %u: a Glitch layer holds object %d", (unsigned)seed, o->type);
		if (o->type == OBJ_MYSTERY) { deep_far += o->deep == 6; deep_way += o->deep == 0; }
	}
	CHECK(copies == 1 && exits == 1, "seed %u: a Glitch layer with %d copies and %d exits", (unsigned)seed, copies, exits);
	CHECK(deep_far > 0, "seed %u: a Glitch layer's data none two acts deeper", (unsigned)seed);
	int forms[GLITCH_FORMS], n = run_glitch_forms(depth, forms), ahead = run.boss_order[run.biome_order[(depth - 1) / 3]];
	CHECK(n >= 1, "seed %u: the copy has no form", (unsigned)seed);
	for (int k = 0; k < n; ++k) {
		CHECK(forms[k] > 0 && forms[k] != ahead && !super_boss(forms[k]), "seed %u: the copy's form %d is %d", (unsigned)seed, k, forms[k]);
		for (int j = 0; j < k; ++j) CHECK(forms[j] != forms[k], "seed %u: the copy's form %d twice", (unsigned)seed, forms[k]);
	}
}

/* Only one fork of a cycle may have the radio variation. With the
 * dark and Glitch layers off there is always room in a chosen cycle. */
static void test_crosstalk(void) {
	Run before = run;
	run = (Run){ .mode = RUN_ENDLESS, .extras_off = (1 << EXTRA_LIBERATION) | (1 << EXTRA_GLITCH) };
	int offers = 0;
	for (uint32_t s = 1; s <= 3000; ++s) {
		run.seed = s;
		int n = 0;
		for (int d = 1; d <= CYCLE_LAYERS; ++d) {
			if (!run_crosstalk_at(d)) continue;
			CHECK(d >= 4 && d <= 16 && (d - 1) % 3 == 0, "Crosstalk at depth %d", d);
			++n;
		}
		CHECK(n <= 1, "Crosstalk offered twice in one cycle");
		offers += n;
	}
	CHECK(offers >= 520 && offers <= 680, "Crosstalk on %d of 3000 runs", offers);
	run.extras_off = 0;
	for (uint32_t s = 1; s <= 300; ++s) {
		run.seed = s;
		for (int d = 1; d <= 2 * CYCLE_LAYERS; ++d)
			if (run_crosstalk_at(d))
				CHECK(!run_glitch_at(d) && !run_dark_act(((d - 1) % CYCLE_LAYERS) / 3), "Crosstalk displaces a special fork");
		run.mode = RUN_SHORT;
		CHECK(!run_crosstalk_at(4) && !run_crosstalk_at(7), "Crosstalk on the short net");
		run.mode = RUN_ENDLESS;
		layer_generate(s * 0x9E3779B9u, 5, BIOME_SKY, LAYER_CROSSTALK, NULL);
		CHECK(layer.nrooms == CT_ROOMS && layer.nobj == 4 && layer.obj[0].type == OBJ_WARP_IN && layer.obj[1].type == OBJ_RETURN &&
			!layer.dark && !layer.boss_layer, "Crosstalk needs a circuit, two pads and two caches");
		uint8_t seen[MAP_H][MAP_W];
		reachable_cells(layer.rooms[CT_HUB].ax, layer.rooms[CT_HUB].ay, seen);
		for (int k = 0; k < CT_ROOMS; ++k)
			CHECK(seen[layer.rooms[k].ay][layer.rooms[k].ax], "Crosstalk room %d unreachable on seed %u", k, s);
		for (int k = 0; k < 2; ++k) {
			const Room *r = &layer.rooms[CT_CACHE_W + k];
			const NetObj *o = &layer.obj[2 + k];
			CHECK(o->type == OBJ_MYSTERY && !o->param && (int)o->x == r->ax && (int)o->y == r->ay, "Crosstalk cache %d on seed %u", k, s);
		}
		for (int k = 0; k < 3; ++k) CHECK(seen[34 - k][32 + k], "Crosstalk pad %d unreachable on seed %u", k, s);
		layer.cell[CT_GATE_Y][CT_GATE_X] = C_VOID;
		reachable_cells(layer.rooms[CT_HUB].ax, layer.rooms[CT_HUB].ay, seen);
		CHECK(!seen[layer.rooms[CT_BANK].ay][layer.rooms[CT_BANK].ax], "Crosstalk gate bypass on seed %u", s);
		for (int k = CT_WEST; k <= CT_EAST; ++k)
			CHECK(seen[layer.rooms[k].ay][layer.rooms[k].ax], "Crosstalk relay %d behind gate on seed %u", k, s);
		layer.cell[CT_GATE_Y][CT_GATE_X] = C_PATH;
	}
	run = before;
}

static void test_glitch(void) {
	Run before = run;
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 16);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	int runs = 0, held = 0, built = 0;
	for (uint32_t s = 1; s <= 3000; ++s) {
		run.seed = s * 2654435761u;
		run.mode = s % 2 ? RUN_SHORT : RUN_ENDLESS;
		int n = 0, at = 0;
		for (int d = 1; d <= 2 * CYCLE_LAYERS; ++d)
			if (run_glitch_at(d)) { ++n; at = d; }
		++runs;
		held += n;
		CHECK(n <= 1, "seed %u: %d Glitch layers in one run", (unsigned)run.seed, n);
		if (!n) continue;
		CHECK((at - 1) % 3 == 0 && at >= 4 && at <= (run.mode == RUN_SHORT ? 7 : 13), "seed %u: a Glitch warp on layer %d", (unsigned)run.seed, at);
		if (built++ < 24) glitch_layers(s * 40503u ^ 0x61u, at);
	}
	CHECK(held * 100 >= runs * 28 && held * 100 <= runs * 39, "%d runs of %d hold a Glitch layer, not one in three", held, runs);
	run = before;
}

/* The pages ta_talk builds from `s`: at most three lines of at most 20
 * characters, and no page with a line alone in a box of more. */
static void check_pages(const char *what, const char *s) {
	if (!s) return;
	static TextArchive t;
	ta_begin(&t);
	ta_talk(&t, s, FACE_MEGAMAN);
	CHECK(!t.full, "%s: the archive overflowed", what);
	int page_lines[16], pages = 0, lines = 0, chars = 0;
	bool in_text = false;
	for (int i = 0; i <= t.len; ++i) {
		int b = i < t.len ? t.buf[i] : 0xE6;
		if (b == 0xEA) { i += 3; continue; }  /* the other MegaMan's flag set and clear */
		bool page_end = b == 0xF2 || b == 0xF5 || b == 0xE6;
		if (b == 0xE9) { ++lines; chars = 0; continue; }
		if (page_end || b == 0xE7 || b == 0xE8) {
			if (in_text) { ++lines; in_text = false; }
			if (b == 0xE7 || b == 0xE8) { ++i; continue; }   /* (their argument) */
			if (lines && pages < 16) page_lines[pages++] = lines;
			lines = chars = 0;
			if (b == 0xF5) {
				/* a new box: its pages checked, then forgotten */
				int total = 0;
				for (int k = 0; k < pages; ++k) total += page_lines[k];
				for (int k = 0; k < pages; ++k) {
					CHECK(page_lines[k] <= 3, "%s: a page of %d lines", what, page_lines[k]);
					CHECK(page_lines[k] > 1 || total == 1, "%s: a line alone on a page", what);
				}
				pages = 0;
				i += t.buf[i + 1] == 0x01 ? 1 : 2;   /* F5 00 face, F5 01, F5 03 animation */
			}
			continue;
		}
		in_text = true;
		CHECK(++chars <= 20, "%s: a line over 20 characters", what);
	}
	int total = 0;
	for (int k = 0; k < pages; ++k) total += page_lines[k];
	for (int k = 0; k < pages; ++k) {
		CHECK(page_lines[k] <= 3, "%s: a page of %d lines", what, page_lines[k]);
		CHECK(page_lines[k] > 1 || total == 1, "%s: a line alone on a page", what);
	}
}

/* What stands on a Glitch layer has other people's words, with holes in
 * them. `s` without its pauses and its stutter: */
static void plain(char *to, size_t n, const char *s) {
	size_t k = 0;
	for (; *s && k + 1 < n; ++s) {
		bool word = k && to[k - 1] != ' ';
		if (!word && isalpha((unsigned char)*s) && s[1] == '-') { ++s; continue; }
		if (isalpha((unsigned char)*s) || *s == '\'') to[k++] = (char)tolower((unsigned char)*s);
		else if (word) to[k++] = ' ';
	}
	to[k && to[k - 1] == ' ' ? k - 1 : k] = 0;
}

static void check_breath(const char *what, const char *s);

enum { PIECES = 5 };
static void its_pieces(char piece[PIECES][48]) {
	uint32_t seed = run.seed;
	check_breath("what stands on a Glitch layer", glitch_meets_words());
	CHECK(strstr(glitch_meets_words(), "...us..."), "the first time it does not say \"us\": \"%s\"", glitch_meets_words());
	story_dev_noted = 1u << NOTE_THING;
	for (run.seed = 0; run.seed < PIECES; ++run.seed)
		CHECK(strstr(glitch_meets_words(), "of us..."), "they'll ask who \"us\" is, and it says: \"%s\"", glitch_meets_words());
	story_dev_noted |= 1u << NOTE_US;
	for (run.seed = 0; run.seed < PIECES; ++run.seed) {
		const char *its = strstr(glitch_meets_words(), "@N ");
		check_breath("what stands on a Glitch layer, met again", glitch_meets_words());
		plain(piece[run.seed], sizeof piece[0], its ? its + 3 : "nothing");
		for (uint32_t k = 0; k < run.seed; ++k) CHECK(strcmp(piece[k], piece[run.seed]), "two dives in a row it says \"%s\"", piece[k]);
	}
	story_dev_noted = 0;
	run.seed = seed;
}

static void test_talk(void) {
	char what[96];
	/* a Navi chip's version mark (byte 3, [EX]) is spelt in a chat box */
	uint8_t enc[16];
	int n = ta_encode("BlastMn\3 B", enc, (int)sizeof enc);
	CHECK(n == 11 && enc[7] == 0x0B + ('E' - 'A') && enc[8] == 0x0B + ('X' - 'A') && enc[9] == 0x00, "version mark spelt: %d bytes", n);
	for (int depth = 1; depth <= 60; ++depth)
		for (int i = 0; i < 40; ++i) {
			snprintf(what, sizeof what, "npc_line(%d, %d)", depth, i);
			check_talk(what, npc_line(depth, i));
		}
	/* no repeats among a layer's first bystanders */
	for (int depth = 1; depth <= 40; depth += 3)
		for (int a = 0; a < 4; ++a)
			for (int b = a + 1; b < 4; ++b)
				CHECK(npc_line(depth, 7 + a) != npc_line(depth, 7 + b), "npc_line repeats at depth %d", depth);
	memset(&run, 0, sizeof run);
	char piece[PIECES][48];
	bool theirs[PIECES] = { false };
	its_pieces(piece);
	for (int navi = 1; navi < 32; ++navi) {
		/* every history: a first meeting, a loss, wins up to respect */
		for (int step = 0; step < 7; ++step) {
			if (step == 1) { rival_met(navi); rival_result(navi, RIVAL_NAVI_WON, NULL, 0); }
			else if (step > 1) { rival_met(navi); rival_result(navi, RIVAL_MEGAMAN_WON, NULL, 0); }
			for (int version = 0; version < 3; ++version)
				for (int biome = 0; biome < BIOME_COUNT; ++biome) {
					snprintf(what, sizeof what, "guardian_intro(%d, %d, %d) step %d", navi, version, biome, step);
					check_talk(what, guardian_intro(navi, version, biome));
					char said[800];
					plain(said, sizeof said, guardian_intro(navi, version, biome));
					for (int k = 0; k < PIECES; ++k) theirs[k] |= strstr(said, piece[k]) != NULL;
				}
		}
		/* and what the last battle left him to say: a close call, a
		 * Cross (his own among them), a beast, a long while away */
		static const RivalEnd ends[] = { { 0, 3, 400 }, { 1, 300, 400 }, { 2, 300, 400 }, { 3, 300, 400 }, { 4, 300, 400 }, { 5, 300, 400 },
			{ 6, 300, 400 }, { 7, 300, 400 }, { RIVAL_FORM_TENGU, 300, 400 }, { 9, 300, 400 }, { 10, 300, 400 },
			{ BN6_FORM_BEAST, 300, 400 }, { BN6_FORM_CROSS_BEAST + 2, 300, 400 }, { 0, 300, 400 } };
		profile.runs = 9;
		for (unsigned e = 0; e < sizeof ends / sizeof *ends; ++e)
			for (int won = 0; won < 2; ++won) {
				rival_met(navi);
				rival_result(navi, won ? RIVAL_MEGAMAN_WON : RIVAL_NAVI_WON, &ends[e], e + 1 < sizeof ends / sizeof *ends ? 10 : 2);
				snprintf(what, sizeof what, "guardian_intro(%d) after end %u, %s", navi, e, won ? "won" : "lost");
				const char *said = guardian_intro(navi, 0, BIOME_CENTRAL);
				check_talk(what, said);
				if (!guardian_rumor(navi)) continue;   /* (his own lines: the guardians a run meets) */
				static const char *const kept[][2] = { { "Too close", "barely made it" }, { "HeatCross saved", "HeatCross won't" },
					{ "ElecCross saved", "ElecCross won't" }, { "SlashCross saved", "SlashCross won't" }, { "EraseCross saved", "EraseCross won't" },
					{ "ChargeCross saved", "ChargeCross won't" }, { "SpoutCross saved", "SpoutCross won't" }, { "TomahawkCross saved", "TomahawkCross won't" },
					{ "TenguCross saved", "TenguCross won't" }, { "GroundCross saved", "GroundCross won't" }, { "DustCross saved", "DustCross won't" },
					{ "your beast fell", "beast won't" }, { "your beast fell", "beast won't" }, { "long time", "long time" } };
				const char *want = e >= 1 && e <= 10 && (int)e == navi ? (won ? "my own power" : "wore my power") : kept[e][won];
				CHECK(strstr(said, want) != NULL, "%s: \"%s\" not said", what, want);
			}
		/* (a Soul on TenguCross's form is no Cross: he names none) */
		rival_met(navi);
		rival_result(navi, RIVAL_MEGAMAN_WON, &(RivalEnd){ BN6_FORM_PROXY, 300, 400 }, 10);
		CHECK(!strstr(guardian_intro(navi, 0, BIOME_CENTRAL), "TenguCross"), "guardian %d takes a Soul for TenguCross", navi);
		profile.runs = 0;
		snprintf(what, sizeof what, "guardian_defeat(%d)", navi);
		check_talk(what, guardian_defeat(navi));
		snprintf(what, sizeof what, "guardian_tip(%d)", navi);
		check_talk(what, guardian_tip(navi));
		/* (the net's word on him, as a bystander passes it on, in every
		 * area) */
		if (guardian_rumor(navi))
			for (int biome = 0; biome < BIOME_COUNT; ++biome) {
				char line[256];
				snprintf(line, sizeof line, "Did you hear?|A copy of %s guards the end of %s!|Word is,%s", guardian(navi)->name,
					guardian_area_in_text(biome, LAYER_NORMAL), guardian_rumor(navi));
				snprintf(what, sizeof what, "guardian_rumor(%d) in area %d", navi, biome);
				check_talk(what, line);
			}
		CHECK(guardian_rumor(navi) || navi == 17 || navi > 18, "guardian %d has no rumor", navi);
		/* (MegaMan warns of every guardian a run can meet) */
		CHECK(guardian_tip(navi) || navi == 17 || navi > 18, "guardian %d has no tip", navi);
		for (int depth = 3; depth <= 19; depth += 3) {
			snprintf(what, sizeof what, "powers_reward_text(%d, graveyard, %d)", navi, depth);
			check_talk(what, powers_reward_text(navi, BIOME_GRAVEYARD, depth));
		}
		/* (and beside every Cross a run can bring) */
		for (int brought = 1; brought <= 18; ++brought) {
			if (!powers_cross_name(brought)) continue;
			int cross = run.cross;
			run.cross = (uint8_t)brought;
			snprintf(what, sizeof what, "powers_reward_text(%d) beside %d", navi, brought);
			check_talk(what, powers_reward_text(navi, 0, 3));
			run.cross = (uint8_t)cross;
		}
	}
	for (int k = 0; k < PIECES; ++k) CHECK(theirs[k], "no guardian has ever said \"%s\"", piece[k]);
	/* (ProtoMan's terms, whole: a longer one lost its last clause to
	 * ta_pages' buffer in a capture) */
	char terms[GUARDIAN_TERMS_MAX];
	CHECK(guardian_netbattle_terms(terms, sizeof terms) < (int)sizeof terms, "the netbattle's terms are cut: \"%s\"", terms);
	check_talk("the netbattle's terms", terms);
	for (int biome = 0; biome < BIOME_COUNT; ++biome) {
		for (int side = LAYER_NORMAL; side <= LAYER_SECRET; ++side)
			CHECK(strlen(guardian_area_in_text(biome, side)) < 28, "area %d's name is long for the cards", biome);
		/* (the PET's PLACE: twelve letters with a space and two digits) */
		CHECK(strlen(guardian_area_short(biome)) <= 9, "area %d's short name is long for the PET", biome);
	}
	/* (a guardian never battled, as MegaMan speaks of him: a signal he
	 * does not know, or a name a Navi on the net gave, in every area) */
	for (int biome = 0; biome < BIOME_COUNT; ++biome) {
		const char *area = guardian_area_in_text(biome, LAYER_NORMAL);
		char line[400];
		snprintf(line, sizeof line, "@M We're through to %s,Lan!|@M A strong Navi's signal waits deeper in.|@M ...I don't recognize it.|"
			"@L Then let's go find out who!", area);
		snprintf(what, sizeof what, "the arrival's words in area %d", biome);
		check_talk(what, line);
		snprintf(what, sizeof what, "the briefing in area %d", biome);
		/* (where the nets meet, issue #82: an older net's area's own
		 * viruses, the deep's both nets', briefing_words.c) */
		snprintf(line, sizeof line, "@M Layer 19,Lan. We're in %s!|@M Its viruses come from the older Net!|@M A strong Navi's signal waits at "
			"the end...", area);
		check_talk(what, line);
		snprintf(line, sizeof line, "@M Layer 19,Lan. We're in %s!|@M Both Nets' viruses come down here!|@M A strong Navi's signal waits at "
			"the end...", area);
		check_talk(what, line);
		for (int navi = 1; navi <= 18; ++navi) {
			if (navi == 17) continue;
			snprintf(line, sizeof line, "@M Layer 19,Lan. We're in %s!|@M Word is,%s waits at the end!|@M We've got no battle data on him,"
				"Lan.|@M Watch the yellow panels! Attacks land there!", area, guardian(navi)->name);
			check_talk(what, line);
			snprintf(line, sizeof line, "@M Layer 19,Lan. We're in %s!|@M Word is,%s guards this area!", area, guardian(navi)->name);
			check_talk(what, line);
		}
		/* (MegaMan at a port at home, docs/world/home/: the way's area, its
		 * guardian battled or never, the dark way's and its seal) */
		for (int navi = 0; navi <= 18; ++navi) {
			if (navi == 17) continue;
			snprintf(what, sizeof what, "the port's words to area %d (guardian %d)", biome, navi);
			check_talk(what, home_port_words(biome, navi, false, false, false, 0));
			check_talk(what, home_port_words(biome, navi, true, false, false, 0));
		}
		check_talk("the sealed dark way's words", home_port_words(biome, 0, true, true, false, 0));
	}
}

/* Coming home (docs/world/home/): MegaMan and Lan's words in Lan's HP after
 * each act of either net, its portals named (every name, the longest ones
 * together), a dark way sealed or open; and what Lan's HP is, the run's
 * first time there. */
static void test_home_words(void) {
	/* (where the nets meet, issue #82, nets_words.c: the first arrival at
	 * an older net's area, our way, for a profile new to it and one told
	 * the old way on the guest core that has left runs; the deep's both
	 * nets; the first visitor of either net, named by the longest of their
	 * families'; a CONTINUE without BN5's ROM, its chips and Souls waiting) */
	check_talk("an older net's area, first", "@M Wait... This Net's a copy of an older one!|@L The Nest copied that too!?|"
		"@M Its viruses are the old ones,Lan.|@M But we fight them our way. Cross and all!");
	check_talk("an older net's area, told the old way", "@M Lan! Our Cross works in the older Net now!|@M Its Navis fight our way too.|"
		"@L Alright! Cross and all!");
	check_talk("the deep's both nets", "@M Lan... The two Nets run together down here.|@L The old viruses and ours? Side by side?|"
		"@M Yeah. Anything could come at us!");
	check_talk("a visitor of the older net's", "@M Lan,that Cactikil back there...|@M It came from the older Net!|@L The two Nets are mixing!?|"
		"@M Where they meet,yeah. Stay sharp!");
	check_talk("a visitor of ours", "@M Huh? That HntdCndl was one of ours,Lan!|@L In the older Net!?|@M The Nets meet here. Stay sharp!");
	check_talk("the older net's chips and Souls, its ROM gone", "@M Huh? Some of our chips came from the older Net...|@L And its cartridge isn't here!|"
		"@M Right. They'll sit out until it's back!|@M I can't feel the old Souls,Lan...|@M Not till the older Net's back.");
	/* (a Soul won, guardian_lines.c: the whole of it, with a chip of its
	 * kind or none, a Soul or a Cross; the short of it; one held) */
	for (int navi = GUARDIAN_OLDER_FIRST; navi <= GUARDIAN_OLDER_LAST; ++navi)
		for (int kind = 0; kind < 12; ++kind) {
			profile.soul_taught = 0;
			check_talk("a Soul's first words", guardian_soul_words(navi, kind, false, "WideSht1", true));
			check_talk("a Soul's first words, no chip", guardian_soul_words(navi, kind, false, "", false));
			profile.soul_taught = 1;
			check_talk("a Soul's words", guardian_soul_words(navi, kind, false, "", kind & 1));
			check_talk("a Soul held", guardian_soul_words(navi, kind, true, "", false));
		}
	profile.soul_taught = 0;
	check_talk("Lan's HP's first time", home_hp_words(false));
	check_talk("Lan's HP, a profile told", home_hp_words(true));
	check_talk("the errands at home", home_errands_words("@M Home's to the upper right,Lan!|@M The PC's up in your room!", true, true, "to the lower left"));
	check_talk("AsterLand's counter", home_aster_words("@M The way out's to the lower right,Lan!|@M Your PC's back home,remember?"));
	check_talk("the house's front door", home_door_words("@M Your room's to the upper left,Lan!|@M The PC's up there!", "to the lower left"));
	/* (going back, docs/world/home/: the older portals, the way home, L there) */
	for (int clock = 0; clock <= 6; ++clock) {
		char what[80];
		snprintf(what, sizeof what, "home again at clock %d", clock);
		check_talk(what, home_back_words(clock));
		check_talk(what, home_hp_status("to the upper right", clock));
		for (int b = 0; b < BIOME_COUNT; ++b)
			for (int taught = 0; taught <= 1; ++taught) check_talk(what, home_back_portal_words(b, taught, clock));
	}
	for (int mode = RUN_SHORT; mode <= RUN_ENDLESS; ++mode)
		for (int depth = 4; depth <= 20; depth += 3) {
			run.mode = (uint8_t)mode;
			run.depth = depth;
			for (int ways = 1; ways <= 3; ++ways) {
				char what[80];
				snprintf(what, sizeof what, "home's words at layer %d (net %d, %d ways)", depth, mode, ways);
				check_talk(what, home_words("TomahawkMan", ways, ways == 2, false));
				check_talk(what, home_words(NULL, ways, false, false));
				/* (a special route's way: the fork's third, the Nest's second) */
				if (ways >= 2) check_talk(what, home_words("TomahawkMan", ways, false, true));
			}
		}
	/* (the other MegaMan is promised a way home: asked about once, last of all that is said) */
	run.mode = RUN_ENDLESS;
	run.depth = CYCLE_LAYERS + 4;
	promised_him = true;
	const char *asks = home_words("TomahawkMan", 3, true, true);
	check_talk("home after the promise", asks);
	CHECK(strlen(asks) > 9 && !strcmp(asks + strlen(asks) - 9, "@M ...Me."), "MegaMan's question ends what is said at home: %s", asks);
	home_words_said();
	CHECK(!strstr(home_words("TomahawkMan", 3, true, true), "...Me."), "MegaMan asks once");
	went_ahead = true;
	check_talk("home after the last fight", home_words("TomahawkMan", 3, true, true));
	CHECK(!strstr(home_words("TomahawkMan", 3, true, true), "TomahawkMan"), "nobody was beaten there: \"%s\"", home_words("TomahawkMan", 3, true, true));
	went_ahead = false;
	for (int b = 0; b < BIOME_COUNT; ++b) {
		check_talk("a special route's portal", home_port_words(b, 0, b == BIOME_UNDERNET, false, true, 0));
		check_talk("a special route's portal, a guardian known", home_port_words(b, 3, false, false, true, 0));
	}
	run.depth = 1;
}


/* The base camp's story (docs/game/base-camp.md): every line there, in the
 * chat box's characters and pages, and none longer to say than BN6's own
 * longest, twelve words (docs/voice/rules.md). */
/* A box is a breath, twelve words at most (docs/voice/rules.md) */
static void check_breath(const char *what, const char *s) {
	check_talk(what, s);
	int words = 0, most = 0;
	char before = ' ';   /* (a box can begin without a mark: its first word is one) */
	for (const char *p = s; *p; before = *p++) {
		if (*p == '|' || *p == '@') words = 0;
		else if (isalnum((unsigned char)*p) && !isalnum((unsigned char)before) && before != '\'' && before != '@' && ++words > most) most = words;
		CHECK(*p != ',' || p[1] != ' ', "%s: BN6 has no space after a comma: \"%s\"", what, s);
	}
	CHECK(most <= 12, "%s: %d words in one breath: \"%s\"", what, most, s);
}

/* A flag of a layer's map is one thing there. Two branches have taken the
 * same number more than once, each of them right on its own. (What means to
 * share one is defined by the other's name.) */
static void test_layer_flags(void) {
	static const struct { int first, n; } of[] = {
		{ LAYER_FLAG_BASE, LAYER_MAX_CHOICES }, { LAYER_BOSS_GONE_FLAG, 1 }, { LAYER_BOSS_APPEAR_FLAG, 1 }, { LAYER_REWARD_FLAG, 1 },
		{ LAYER_REWARD_TAKEN_FLAG, 1 }, { LAYER_EXIT_OPEN_FLAG, 1 }, { LAYER_SUPER_SEAL_FLAG, 1 }, { LAYER_SUPER_POSE_FLAG, 1 },
		{ LAYER_GIFT_FLAG, 1 }, { LAYER_TOLD_FLAG, 1 }, { LAYER_DEALER_TOLD_FLAG, 1 }, { LAYER_VENDOR_TOLD_FLAG, 1 }, { LAYER_HEAL_TOLD_FLAG, 1 },
		{ LAYER_WORKSHOP_FLAG, 1 }, { LAYER_VAULT_FLAG, 1 }, { LAYER_OFFICIAL_FLAG, 1 }, { LAYER_CLEARED_FLAG, 1 }, { LAYER_DUEL_CALLED_FLAG, 1 },
		{ LAYER_HP_FULL_FLAG, 1 }, { LAYER_HP_CAPPED_FLAG, 1 }, { LAYER_PCODE_FLAG, 1 }, { LAYER_NUMBER_SEALED_FLAG, 1 }, { LAYER_DARK_TAKEN_FLAG, 1 },
		{ LAYER_SERVER_WON_FLAG, 1 }, { LAYER_SERVER_TAKEN_FLAG, 1 }, { LAYER_COPY_WON_FLAG, 1 }, { LAYER_COPY_TAKEN_FLAG, 1 }, { LAYER_VOICE_FACE_FLAG, 1 },
		{ LAYER_TOLD_BASE, LAYER_MAX_CHOICES + 1 }, { LAYER_TOURNEY_IN_FLAG, 1 }, { LAYER_TOURNEY_WON_FLAG, 1 }, { LAYER_TOURNEY_LOST_FLAG, 1 },
		{ LAYER_DUTY_FLAG, LAYER_DUTY_FLAGS }, { LAYER_RESCUE_WON_FLAG, 1 }, { LAYER_RESCUE_PAID_FLAG, 1 }, { LAYER_RELAY_IN_FLAG, 1 },
		{ LAYER_RELAY_WON_FLAG, 1 }, { LAYER_RELAY_LOST_FLAG, 1 }, { LAYER_RELAY_TAKEN_FLAG, 1 }, { RELAY_RANK_FLAG, 2 },
		{ TOURNEY_RANK_FLAG, 2 }, { TOURNEY_REMATCH_FLAG, 7 },
	};
	enum { FROM = 0x1400, FLAGS = 0x100 };
	bool taken[FLAGS] = { false };
	for (unsigned i = 0; i < sizeof of / sizeof *of; ++i) for (int k = 0; k < of[i].n; ++k) {
		int at = of[i].first + k - FROM;
		CHECK(at >= 0 && at < FLAGS && !taken[at], "flag 0x%X is two things on a layer", of[i].first + k);
		if (at >= 0 && at < FLAGS) taken[at] = true;
	}
}

/* The acts it has come up, a dive each: never past the first; and what
 * the Net and the town say once it has been at the lab's door. */
static void test_after_the_door(void) {
	Profile before = profile;
	profile.story_more = 0;
	for (int mode = RUN_ENDLESS; ; mode = RUN_SHORT) {
		run.mode = (uint8_t)mode;
		profile.story_more = 1u << NOTE_SCARED;
		int acts = mode == RUN_SHORT ? 2 : 3;
		for (int k = 0; k < 5; ++k, story_comes_closer()) {
			int act = acts - (k < STORY_ACTS_CLOSER ? k : STORY_ACTS_CLOSER);
			CHECK(story_stands_on() == 3 * (act < 1 ? 1 : act), "%d dives on it stands on %d", k, story_stands_on());
		}
		CHECK(story_noted(NOTE_SCARED) && !story_noted(NOTE_SITTER) && story_closer() == STORY_ACTS_CLOSER, "another note of the story is gone");
		if (mode == RUN_SHORT) break;
	}
	town_call = TOWN_CALL_CLOSER;
	check_breath("Dad's call that it has come up", town_intro(NULL));
	CHECK(strstr(town_intro(NULL), "layer 3."), "his call names another layer: \"%s\"", town_intro(NULL));
	town_call = TOWN_CALL_WAVED;
	check_breath("MegaMan on what that raised hand was", town_intro(NULL));
	CHECK(strstr(town_intro(NULL), "@M Lan... Before"), "somebody else has seen what that hand was: \"%s\"", town_intro(NULL));
	static const struct { int call; const char *first; } since[] = {
		{ TOWN_CALL_FED, "@M You had FIVE eggs" }, { TOWN_CALL_GOING, "@E Unknown's way down there" }, { TOWN_CALL_BED, "@E Lan? Unknown won't" } };
	for (size_t i = 0; i < sizeof since / sizeof *since; ++i) {
		town_call = since[i].call;
		check_breath("as a dive begins, the breakfast and after", town_intro(NULL));
		CHECK(strstr(town_intro(NULL), since[i].first), "call %d is another's: \"%s\"", since[i].call, town_intro(NULL));
	}
	town_call = TOWN_CALL_NONE;
	profile.nest_clears = 1, profile.short_wins = 1, profile.runs = 5, profile.seen_intro = true;
	for (int told = 0; told < 2; ++told) {
		story_dev_told = told << CAMP_DOOR;
		story_dev_noted = told << NOTE_NAMED;
		int up = 0;
		for (int i = 0; i < 12; ++i) {
			check_talk("a Navi on the first layers", npc_line(1, i));
			up += strstr(npc_line(1, i), "SOMEBODY") != NULL;
		}
		CHECK((up > 0) == told, "%d Navis of 12 heard that somebody came up, %s it did", up, told ? "after" : "before");
		check_breath("Dad's call after a Nest", town_intro(NULL));
		CHECK((strstr(town_intro(NULL), "still awake") == NULL) == told, "what is still awake down there, %s the door: \"%s\"", told ? "after" : "before", town_intro(NULL));
	}
	for (int met = 0; met < 2; ++met) {
		story_dev_noted = met << NOTE_THING;
		int door = 0;
		for (int i = 0; i < 12; ++i) door += strstr(npc_line(8, i), "a DOOR") != NULL;
		CHECK((door > 0) == met, "%d Navis of 12 think of a door, %s MegaMan has been through it", door, met ? "after" : "before");
	}
	story_dev_told = story_dev_noted = 0;
	profile = before;
}

static void test_camp_words(void) {
	Run was = run;
	uint8_t heard = profile.heard;
	uint32_t runs = profile.runs;
	for (int k = 0; k < 16; ++k) {
		run.mode = k & 1 ? RUN_ENDLESS : RUN_SHORT;
		profile.runs = k & 8 ? 5 : 0;   /* (the backup has been run before, or never) */
		run.extras_off = (uint16_t)((k & 1 ? (unsigned)SEASON_DECEMBER : 0u) << RUN_SEASON_SHIFT);
		profile.heard = k & 2 ? HEARD_CHAUD : 0;
		scenes_told = k & 4;
		for (int i = 0; i < CAMP_LINES; ++i) {
			char what[40];
			snprintf(what, sizeof what, "the base camp's line %d", i);
			const char *s = camp_line(i);
			CHECK(s || i == SAY_TOLD_BY || (i >= SAY_CAME_OFF && !camp_story_clean()), "%s is left out", what);
			if (!s) continue;
			CHECK(strcmp(s, "...") && s[0] == '@', "%s: no words, or nobody to say them", what);
			check_breath(what, s);
		}
	}
	for (int i = 0; i < CAMP_READS; ++i) CHECK(camp_word(i)[0], "the lab's screens: word %d is there", i);
	for (int i = 0; i < CAMP_FILES; ++i) CHECK(camp_file(i)[0], "the closed files: name %d is there", i);
	/* (a line of that page has room for 28 of the PET's letters: one ran out over its edge once) */
	for (int i = READ_WATCH; i <= READ_THIRD; ++i) CHECK(strcspn(camp_word(i), "|") <= 28, "what he tells it: \"%s\" runs over the page", camp_word(i));
	CHECK(camp_word(READ_THIRD)[strlen(camp_word(READ_THIRD)) - 1] == ',', "his last sentence has an end");
	/* (that night told again is that night's words, and so is what it says) */
	char again[160];
	snprintf(again, sizeof again, "%s|%s", camp_line(SAY_PROMISED), camp_line(SAY_FIVE_MINUTES));
	CHECK(!strcmp(again, camp_line(SAY_BREAKFAST)), "the night it began is told in other words the second time");
	CHECK(strstr(camp_line(SAY_HES_OUT), camp_line(SAY_SCARE_ME) + 3), "nobody has said what it says at the lab");
	CHECK(strstr(call_your_dad_words(false, false), camp_line(SAY_WAKE_UP) + 3), "nobody has said what it wakes Lan with");
	CHECK(!strncmp(strstr(camp_line(SAY_IS_HE_THERE), "Hi,Dad!"), call_dinner_words() + 3, 36), "nobody has said what it says of dinner");
	for (int k = 0; k < 4; ++k) check_breath("the call that is not his dad's", call_your_dad_words(k & 1, k & 2));
	check_breath("the call about dinner", call_dinner_words());
	for (int beast = 0; beast < 2; ++beast) check_breath("the page at the bottom", bottom_page_words(beast));
	/* (the last fight: it says the first two boxes of the game, and gets the answer its first evening home had) */
	CHECK(!strncmp(caller_tells_words(0, false) + 3, camp_line(SAY_PROMISED) + 3, strlen(camp_line(SAY_PROMISED)) - 3) &&
		strstr(caller_tells_words(0, false), camp_line(SAY_FIVE_MINUTES) + 3), "nobody has said what it says in the arena: \"%s\"", caller_tells_words(0, false));
	CHECK(!strcmp(strrchr(camp_line(SAY_YOUR_LAMP), '|') + 1, camp_line(SAY_LOOKED)), "nobody has said that nobody left the lamp on");
	CHECK(!strcmp(camp_line(SAY_ITS_GOOD) + 3, camp_line(SAY_GOOD) + 4), "its last word is another than his dad's: \"%s\"", camp_line(SAY_ITS_GOOD));
	for (int k = 0; k < 6; ++k) check_breath("what it says in the arena", caller_tells_words(k / 2, k & 1));
	for (int met = 0; met < 2; ++met) check_breath("as it meets them", caller_meets_words("Mr.Match", met));
	for (int depth = 3; depth <= 9; depth += 3) check_breath("the layer it stands on", caller_there_words(depth));
	check_breath("a babysitter", call_sitter_words());
	check_breath("its name", call_name_words());
	check_breath("what was after him as he fell", call_caught_words());
	check_breath("one of its words", call_us_words());
	check_breath("the pad that flickers", call_not_that_words());
	check_breath("Chaud on what is behind it", call_somewhere_words());
	/* (the first words of the game, and it is the one who tells him now; and a good-bye it has from MegaMan) */
	size_t hers = strlen(camp_line(SAY_PROMISED));
	CHECK(!strncmp(camp_line(SAY_HER_LINE) + 3, camp_line(SAY_PROMISED) + 3, hers - 3) && camp_line(SAY_HER_LINE)[hers] == '|',
		"nobody has said what it tells him at 4:12: \"%s\"", camp_line(SAY_HER_LINE));
	CHECK(!strcmp(strrchr(camp_line(SAY_HER_LINE), '@'), camp_line(SAY_FIVE_MINUTES)), "he asks for something else the second time: \"%s\"", camp_line(SAY_HER_LINE));
	for (int first = 0; first < 2; ++first) check_breath("at an act's last pad", call_tomorrow_words(first));
	CHECK(strstr(call_tomorrow_words(true), "@M See you tomorrow,Unknown!") && strstr(call_tomorrow_words(true), "@V See you tomorrow!"),
		"it says good-bye before MegaMan has: \"%s\"", call_tomorrow_words(true));
	/* (what it draws of the first night, and the answer it gave the man at the door then) */
	CHECK(!strcmp(camp_line(SAY_IT_IS_SIR) + 3, camp_line(SAY_I_AM) + 3), "nobody has said what it says to the man: \"%s\"", camp_line(SAY_IT_IS_SIR));
	test_after_the_door();
	/* (between two dives: Lan's call about the gift, and the Archiver, who sent none) */
	for (int gift = 0; gift < 2; ++gift) check_breath("the call about the gift", call_thanks_words(gift));
	check_breath("the Archiver, asked about it", home_filed_words);
	check_breath("the Archiver, somebody been there", home_fetched_words);
	run = was;
	profile.heard = heard;
	profile.runs = runs;
	scenes_told = false;
}

/* Following the arrow gets MegaMan there: from the arrival and from each
 * room, walking the way it shows at a run's pace (a look every 5 frames, a
 * new way taken when two looks agree, as the director's arrow_update),
 * sliding along the floor's edges as BN6 slides him, and stopped, turned
 * towards the floor ahead, as a player would, he reaches the guardian or
 * the exit pad. (It led past a turn, into a platform's corner, round in
 * circles.) */
static bool walk_floor(int x, int y) { return x >= 0 && y >= 0 && x < MAP_W && y < MAP_H && layer.cell[y][x] == C_PATH; }

/* whether a solid object (a Mystery Data, a navi) stands within MegaMan's
 * reach of (x, y): the game's are circles smaller than a panel, so he can
 * stand in the corner of one's panel */
static bool walk_blocked(double x, double y, int gx, int gy) {
	for (int i = 1; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		if (!o->solid || ((int)o->x == gx && (int)o->y == gy)) continue;
		if ((x - (int)o->x) * (x - (int)o->x) + (y - (int)o->y) * (y - (int)o->y) < 0.45 * 0.45) return true;
	}
	return false;
}

/* Whether MegaMan stands on the floor at (x, y) as BN6 keeps him there: a
 * panel's floor reaches 12.5 of its 32 units past its middle towards the
 * void (the walls' cells, coords.c and netmap_floor_cell: a run into a
 * corner stops him 12 past it, and a walkway takes him within 12 of its
 * line and stops him 13 off it), on into a floor panel beside it, and
 * into a corner where the three panels about it are floor. (Taken as a
 * panel's whole width, the floor never stopped him: following the arrow,
 * he never once failed to move, where three playtesters stopped about 35
 * times a session at band mouths and junctions, session 63.) */
static bool walk_on(double x, double y) {
	const double m = 12.5 / 32;
	int px = (int)lround(x), py = (int)lround(y);
	double fx = x - px, fy = y - py;
	int sx = fx > m ? 1 : fx < -m ? -1 : 0, sy = fy > m ? 1 : fy < -m ? -1 : 0;
	return walk_floor(px, py) && walk_floor(px + sx, py) && walk_floor(px, py + sy) && walk_floor(px + sx, py + sy);
}

/* one frame's step from (x, y) by (dx, dy), or along one axis of it (BN6's
 * walls push him out square: a way across the grid slides along an edge),
 * short of the objects but the goal (gx, gy) */
static bool walk_step(double *x, double *y, double dx, double dy, int gx, int gy) {
	const double tries[3][2] = { { dx, dy }, { dx, 0 }, { 0, dy } };
	for (int i = 0; i < 3; ++i) {
		if (fabs(tries[i][0]) + fabs(tries[i][1]) < 1e-9) continue;
		double nx = *x + tries[i][0], ny = *y + tries[i][1];
		if (!walk_on(nx, ny) || walk_blocked(nx, ny, gx, gy)) continue;
		*x = nx;
		*y = ny;
		return true;
	}
	return false;
}

/* The floor's width at panel (x, y) across a step (dx, dy) along one axis:
 * the panels in a row through it, crosswise. */
static int floor_across(int x, int y, int dx, int dy) {
	int sx = dy ? 1 : 0, sy = dx ? 1 : 0, w = 1;
	for (int s = -1; s <= 1; s += 2)
		for (int k = 1; walk_floor(x + s * sx * k, y + s * sy * k); ++k) ++w;
	return w;
}

/* a frame's step (*dx, *dy) on the grid holding the pad's way `way` (RIGHT
 * +x -y, DOWN +x +y) */
static void way_step(int way, double speed, double *dx, double *dy) {
	double a = way * 3.14159265358979 / 4, right = cos(a), down = sin(a);
	double x = (right + down) / 2, y = (down - right) / 2, n = sqrt(x * x + y * y);
	*dx = fabs(x) < 1e-9 ? 0 : x / n * speed;
	*dy = fabs(y) < 1e-9 ? 0 : y / n * speed;
}

/* frames to get beside (tx, ty) from (x, y) as a playtester holds the
 * arrow's way: a look where he stands (the director turns the arrow at
 * once as he stops), then that way held for a batch, `hold` frames on a
 * straight run, half as long after each look that turns it, twice as long
 * (up to `hold`) after each that keeps it; -1 never, and *stuck set where
 * a look's way did not move him at all: he would stand there for good.
 * *looks: the looks, *still: frames he held the way and did not move. */
static int hold_arrow(double x, double y, int tx, int ty, int hold, int *looks, int *still, bool *stuck) {
	int len, last = -1, h = hold;
	*stuck = false;
	if (route_way(x, y, tx, ty, &len) < 0) return -1;
	for (int f = 0, budget = 400 + 96 * len; f < budget;) {
		int w = route_way(x, y, tx, ty, &len), moved = 0;
		double dx, dy;
		h = last < 0 ? hold : w == last ? (h * 2 < hold ? h * 2 : hold) : (h / 2 > 4 ? h / 2 : 4);
		last = w;
		way_step(w, 2.0 / 32, &dx, &dy);
		++*looks;
		for (int k = 0; k < h; ++k, ++f) {
			if (abs((int)lround(x) - tx) + abs((int)lround(y) - ty) <= 1) return f;
			if (walk_step(&x, &y, dx, dy, tx, ty)) ++moved;
			else ++*still;
		}
		if (!moved) { *stuck = true; return -1; }
	}
	return -1;
}

/* Where MegaMan at (x, y) stands at the mouth of the lane the walk enters
 * from his panel or from its next one (floor two panels wide or less
 * crosswise, a walkway or band), stopped: outside its ends (12.5 units
 * past its end panels' middles) and against the edge, where the lane's
 * way does not move him (BN6 stops him there). The mouth panel (*mx, *my),
 * the lane's first (*wx, *wy), its ends crosswise from the mouth's middle
 * (*lo, *hi) and whether it runs along x. As of the last route_way; false
 * for none. */
static bool lane_off(double x, double y, int *mx, int *my, int *wx, int *wy, double *lo, double *hi, bool *along_x) {
	int n = route_walk_len, cx = (int)lround(x), cy = (int)lround(y);
	for (int k = 1; k <= 2 && k <= n; ++k) {
		int ax = k == 1 ? cx : route_walk[n - 1] % MAP_W, ay = k == 1 ? cy : route_walk[n - 1] / MAP_W;
		int bx = route_walk[n - k] % MAP_W, by = route_walk[n - k] / MAP_W, ux = by != ay, uy = bx != ax, a = 0, b = 0;
		while (walk_floor(ax - (a + 1) * ux, ay - (a + 1) * uy) && walk_floor(bx - (a + 1) * ux, by - (a + 1) * uy)) ++a;
		while (walk_floor(ax + (b + 1) * ux, ay + (b + 1) * uy) && walk_floor(bx + (b + 1) * ux, by + (b + 1) * uy)) ++b;
		double off = bx != ax ? y - ay : x - ax, l = -a - 12.5 / 32, h = b + 12.5 / 32;
		if (abs(bx - ax) + abs(by - ay) != 1 || a + b + 1 > 2 || (off > l && off < h)) continue;
		/* (and stopped there: the lane's way held moves him less than a
		 * few units) */
		double sx = x, sy = y;
		for (int f = 0; f < 8; ++f) walk_step(&sx, &sy, (bx - ax) / 32.0, (by - ay) / 32.0, -1, -1);
		if (fabs(sx - x) + fabs(sy - y) > 4.0 / 32) continue;
		*mx = ax; *my = ay; *wx = bx; *wy = by; *lo = l; *hi = h; *along_x = bx != ax;
		return true;
	}
	return false;
}

/* MegaMan standing off a lane's mouth (lane_off): whether the arrow's way
 * `way`, held, walks him into the lane, or leaves him standing on its line
 * (its way then walks him in), not past it or short of it. */
static bool held_onto_lane(double x, double y, int way, int tx, int ty) {
	int mx, my, wx, wy;
	double lo, hi, dx, dy;
	bool along_x;
	if (!lane_off(x, y, &mx, &my, &wx, &wy, &lo, &hi, &along_x)) return true;
	way_step(way, 2.0 / 32, &dx, &dy);
	/* (in: past the mouth, on either panel of a lane two wide; on its line:
	 * inside its ends, which are the floor's edge too, where he stops) */
	double off = along_x ? y - my : x - mx;
	for (int f = 0; f < 48; ++f) {
		bool on = off >= lo - 1e-9 && off <= hi + 1e-9;
		if (on && (along_x ? lround(x) == wx : lround(y) == wy)) return true;
		if (!walk_step(&x, &y, dx, dy, tx, ty)) return on;
		off = along_x ? y - my : x - mx;
	}
	return false;
}

/* frames to get beside (tx, ty) from (x, y) following the arrow, -1 never */
static int arrow_turns, arrow_frames, arrow_swings;
/* (and how it walks: frames MegaMan, holding the way it shows, does not
 * move, and the stops they make, each a new direction to find; of its
 * looks, those where he stands on a walkway or band, floor two panels wide
 * or less across the walk, and of those the ones whose way is across the
 * grid, one of the screen's straight four, against the screen's diagonals
 * the walkways run on: the way it turns to, as the slide off a lane's
 * mouth, straight, shows on a look or two into the lane) */
static int arrow_stalls, arrow_stops, arrow_band_looks, arrow_band_diagonals;
static int follow_arrow(double x, double y, int tx, int ty) {
	const double speed = 2.0 / 32;   /* panels a frame */
	int len, shown = route_way(x, y, tx, ty, &len), pending = shown, stuck = 0;
	if (shown < 0) return -1;
	int budget = 200 + 48 * len, before = -1, turned_at = -1000;
	for (int f = 1; f <= budget; ++f) {
		int cx = (int)lround(x), cy = (int)lround(y);
		if (abs(cx - tx) + abs(cy - ty) <= 1) return f;
		++arrow_frames;
		if (f % 5 == 0) {
			int w = route_way(x, y, tx, ty, &len);
			if (w >= 0 && w == pending && shown != w && !route_way_holds(shown, 0.8)) {
				++arrow_turns;
				if (w == before && f - turned_at < 60) ++arrow_swings;
				before = shown; turned_at = f; shown = w;
			}
			pending = w;
			int fx = route_walk_len ? route_walk[route_walk_len - 1] % MAP_W - cx : 0, fy = route_walk_len ? route_walk[route_walk_len - 1] / MAP_W - cy : 0;
			if (w >= 0 && abs(fx) + abs(fy) == 1 && floor_across(cx, cy, fx, fy) <= 2) {
				++arrow_band_looks;
				arrow_band_diagonals += w % 2 == 0;
			}
		}
		double dx, dy;
		way_step(shown, speed, &dx, &dy);
		if (walk_step(&x, &y, dx, dy, tx, ty)) { stuck = 0; continue; }
		++arrow_stalls;
		arrow_stops += !stuck;
		/* along one axis into an edge: off the lane of the floor ahead,
		 * towards its line; at the floor's end, towards the side it goes
		 * on */
		if (++stuck >= 3 && (!dx || !dy)) {
			int ax = dx > 0 ? 1 : dx < 0 ? -1 : 0, ay = dy > 0 ? 1 : dy < 0 ? -1 : 0;
			if (walk_floor(cx + ax, cy + ay)) {
				double s = (ax ? y - cy : x - cx) > 0 ? -speed : speed;
				walk_step(&x, &y, ay ? s : 0, ax ? s : 0, tx, ty);
				continue;
			}
			for (int s = -1; s <= 1; s += 2) {
				int bx = ay ? s : 0, by = ax ? s : 0;
				if (walk_floor(cx + bx, cy + by) && walk_floor(cx + ax + bx, cy + ay + by)) {
					walk_step(&x, &y, bx * speed, by * speed, tx, ty);
					break;
				}
			}
		}
	}
	return -1;
}

/* Where the arrow leads on the layer: the guardian on a boss layer, else
 * the exit (or the way back); false for none. */
static bool arrow_goal(int *tx, int *ty) {
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		bool goal = layer.boss_layer ? o->type == OBJ_BOSS : o->type == OBJ_EXIT || o->type == OBJ_RETURN;
		if (goal) { *tx = (int)o->x; *ty = (int)o->y; return true; }
	}
	return false;
}

/* Where MegaMan sets off for the goal (tx, ty) from room r (-1 the
 * arrival): its middle, or beside what stands there, where he would (a
 * Mystery Data on a pad's); false for a room reached only across Rush or a
 * teleport, or one beside the goal. */
static bool arrow_start(int r, int tx, int ty, int *x, int *y) {
	if (r >= 0 && island_room(r)) return false;
	int sx = r < 0 ? (int)layer.obj[0].x : layer.rooms[r].ax, sy = r < 0 ? (int)layer.obj[0].y : layer.rooms[r].ay;
	bool taken = layer.cell[sy][sx] == C_SOLID;   /* (a firestorm's cube, net_firestorm.c) */
	for (int i = 1; i < layer.nobj; ++i) taken |= layer.obj[i].solid && (int)layer.obj[i].x == sx && (int)layer.obj[i].y == sy;
	static const int d4[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
	for (int k = 0; taken && k < 4; ++k)
		if (layer.cell[sy + d4[k][1]][sx + d4[k][0]] == C_PATH) { sx += d4[k][0]; sy += d4[k][1]; break; }
	*x = sx;
	*y = sy;
	return abs(sx - tx) + abs(sy - ty) > 1;
}

static void test_arrow(void) {
	int walks = 0, lost = 0;
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = 12;
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	for (uint32_t seed = 1; seed <= 120; ++seed) {
		int depth = 1 + (int)(seed % 25);
		int kind = seed % 7 == 0 ? LAYER_UNDERNET : seed % 11 == 0 ? LAYER_SECRET : LAYER_NORMAL;
		layer_generate(seed * 7919u, depth, biome_for_depth(depth), kind, &kit);
		int tx, ty, sx, sy;
		if (!arrow_goal(&tx, &ty)) continue;
		for (int r = -1; r < layer.nrooms; ++r) {
			if (!arrow_start(r, tx, ty, &sx, &sy)) continue;
			++walks;
			if (follow_arrow(sx, sy, tx, ty) >= 0) continue;
			if (++lost <= 5) printf("  seed %u (depth %d): lost from %d,%d on the way to %d,%d\n", seed, depth, sx, sy, tx, ty);
		}
	}
	CHECK(lost == 0, "the arrow lost MegaMan on %d of %d walks", lost, walks);
	/* (how steady it is: a turn back to the way before within a second is a
	 * swing; the director holds a way a little past its edge, 0.8 eighths,
	 * which took a quarter off them) */
	printf("  arrow: %d turns over %d frames of walking, %d swung back within a second\n", arrow_turns, arrow_frames, arrow_swings);
}

/* a walk's turns as MegaMan holds its ways, from panel (sx, sy) on along
 * route_walk (its target first): each change of way after the first step */
static int walk_turns(int sx, int sy) {
	int turns = 0, last = -1, cx = sx, cy = sy;
	for (int i = route_walk_len - 1; i >= 0; --i) {
		int x = route_walk[i] % MAP_W, y = route_walk[i] / MAP_W, way = (x - cx) * 3 + (y - cy);
		turns += last >= 0 && way != last;
		last = way;
		cx = x; cy = y;
	}
	return turns;
}

/* The map's kept walk (route_walk_kept, the second screen's way on, issue
 * #81) against the arrow's own search, from the arrival and each room to
 * the exit or the guardian: as short, as few turns, each step to a panel
 * beside the last, the target at its end. */
static void test_kept_walk(void) {
	int walks = 0, off = 0;
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = 12;
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	for (uint32_t seed = 1; seed <= 120; ++seed) {
		int depth = 1 + (int)(seed % 25);
		int kind = seed % 7 == 0 ? LAYER_UNDERNET : seed % 11 == 0 ? LAYER_SECRET : LAYER_NORMAL;
		layer_generate(seed * 7919u, depth, biome_for_depth(depth), kind, &kit);
		int tx, ty, sx, sy, len;
		if (!arrow_goal(&tx, &ty)) continue;
		route_gone = 0;
		for (int r = -1; r < layer.nrooms; ++r) {
			if (!arrow_start(r, tx, ty, &sx, &sy)) continue;
			if (route_way(sx, sy, tx, ty, &len) < 0) continue;
			int n = route_walk_len, turns = walk_turns(sx, sy), from = n ? route_walk[n - 1] : -1;
			bool ok = route_walk_kept(sx, sy, tx, ty, seed, &len) == 0 && route_walk_len == n && walk_turns(sx, sy) == turns;
			for (int i = 0; ok && i + 1 < route_walk_len; ++i)
				ok = abs(route_walk[i] % MAP_W - route_walk[i + 1] % MAP_W) + abs(route_walk[i] / MAP_W - route_walk[i + 1] / MAP_W) == 1;
			ok = ok && (!n || (route_walk[0] == ty * MAP_W + tx && abs(route_walk[n - 1] % MAP_W - from % MAP_W) + abs(route_walk[n - 1] / MAP_W - from / MAP_W) <= 2));
			++walks;
			if (!ok && ++off <= 5) printf("  seed %u (depth %d): the kept walk from %d,%d to %d,%d is not the arrow's match\n", seed, depth, sx, sy, tx, ty);
		}
	}
	CHECK(off == 0, "the map's kept walk differed from the arrow's search on %d of %d walks", off, walks);
}

/* An area's share of a test, every area's at once: body(b, out) in a
 * process of its own for each area (its layers its own, as each area's
 * generation is), what it printed passed on in the areas' order, its
 * failed checks counted here and its `n` counts added into `sum`. A test
 * of every area walks MegaMan through hundreds of layers frame by frame;
 * one area after another, two of them took 26 of the suite's 36 seconds.
 * An area whose process cannot start runs here, as before. */
#define AREA_COUNTS 8
typedef struct { uint32_t magic; int failures, out[AREA_COUNTS]; } AreaResult;
#define AREA_MAGIC 0x41524541u
static void each_area(void (*body)(int b, int *out), int *sum, int n) {
	int fd[BIOME_COUNT];
	pid_t pid[BIOME_COUNT];
	fflush(stdout);
	for (int b = 0; b < BIOME_COUNT; ++b) {
		int p[2];
		pid[b] = -1;
		if (pipe(p) != 0) { fd[b] = -1; continue; }
		pid[b] = fork();
		if (pid[b] == 0) {   /* (the area's process: its lines and then its counts into the pipe) */
			close(p[0]);
			dup2(p[1], 1);
			close(p[1]);
			AreaResult r = { AREA_MAGIC, 0, { 0 } };
			failures = 0;
			body(b, r.out);
			r.failures = failures;
			fflush(stdout);
			_exit(write(1, &r, sizeof r) == (ssize_t)sizeof r ? 0 : 1);
		}
		close(p[1]);
		fd[b] = p[0];
		if (pid[b] < 0) { close(p[0]); fd[b] = -1; }
	}
	for (int b = 0; b < BIOME_COUNT; ++b) {
		AreaResult r = { AREA_MAGIC, 0, { 0 } };
		if (fd[b] < 0) {   /* (no process: the area here) */
			body(b, r.out);
		} else {
			size_t len = 0, cap = 4096;
			char *text = malloc(cap);
			ssize_t got;
			while (text && (got = read(fd[b], text + len, cap - len)) > 0)
				if ((len += (size_t)got) == cap) text = realloc(text, cap *= 2);
			close(fd[b]);
			int status = 0;
			waitpid(pid[b], &status, 0);
			if (!text || len < sizeof r || !WIFEXITED(status) || WEXITSTATUS(status) != 0 ||
				(memcpy(&r, text + len - sizeof r, sizeof r), r.magic != AREA_MAGIC)) {
				++failures;
				printf("FAIL area %d: its process ended without its counts\n", b);
				free(text);
				continue;
			}
			fwrite(text, 1, len - sizeof r, stdout);
			free(text);
			failures += r.failures;
		}
		for (int k = 0; k < n; ++k) sum[k] += r.out[k];
	}
}

/* One area's walks of test_arrow_areas: walks, lost, stops, band looks,
 * across the grid, walks held there, their looks, stuck */
static void arrow_area(int b, int *now) {
	int walks = 0, lost = 0, there = 0, looks = 0, still = 0, stuck = 0;
	int frames = arrow_frames, stalls = arrow_stalls, stops = arrow_stops, turns = arrow_turns, swings = arrow_swings;
	int band = arrow_band_looks, diagonals = arrow_band_diagonals;
	for (uint32_t seed = 1; seed <= 60; ++seed) {
		layer_generate(seed * 104729u + (uint32_t)b, seed % 2 ? 6 : 5, b, LAYER_NORMAL, &kit);
		int tx, ty, sx, sy;
		if (!arrow_goal(&tx, &ty)) continue;
		for (int r = -1; r < layer.nrooms; ++r) {
			if (!arrow_start(r, tx, ty, &sx, &sy)) continue;
			++walks;
			lost += follow_arrow(sx, sy, tx, ty) < 0;
			int n = 0, s = 0;
			bool stood;
			if (hold_arrow(sx, sy, tx, ty, 24, &n, &s, &stood) >= 0) { ++there; looks += n; still += s; }
			if (stood && ++stuck <= 3) printf("  area %d seed %u: held, the arrow's way stood MegaMan still on the way from %d,%d to %d,%d\n", b, seed, sx, sy, tx, ty);
		}
	}
	frames = arrow_frames - frames; stalls = arrow_stalls - stalls; stops = arrow_stops - stops; turns = arrow_turns - turns;
	swings = arrow_swings - swings; band = arrow_band_looks - band; diagonals = arrow_band_diagonals - diagonals;
	if (getenv("CW_WAY_STATS"))
		printf("  arrow area %2d: %3d walks of %3.0f frames, %.2f stops (%d frames still) and %.2f turns a walk (%.2f swung back), %4.1f%% of %5d"
			" looks on a band across the grid; held, %.1f looks a walk (%.1f%% of held frames still), %d stuck, %d out of time\n",
			b, walks, (double)frames / walks, (double)stops / walks, stalls, (double)turns / walks, (double)swings / walks, 100.0 * diagonals / band,
			band, (double)looks / there, 100.0 * still / (24.0 * looks), stuck, walks - there - stuck);
	int counts[AREA_COUNTS] = { walks, lost, stops, band, diagonals, there, looks, stuck };
	memcpy(now, counts, sizeof counts);
}

/* Following the arrow in every area, from the arrival and each room to the
 * exit or the guardian (sixty layers each, as test_walks'): it never loses
 * MegaMan, never shows a way across the grid on a walkway or band, and
 * held a playtester's batch at a time, its way moves him wherever he
 * stands; per area, how it walks him (CW_WAY_STATS). Three playtesters
 * lost about 35 calls to MegaMan stopping at band mouths and junctions,
 * Green HP's crossing bands and the Judge Tree's catwalks, where the arrow
 * pointed straight across the screen on two-wide bands and flipped at
 * their junctions (session 63). */
static void test_arrow_areas(void) {
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = 12;
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	int all[AREA_COUNTS] = { 0 };   /* walks, lost, stops, band looks, across the grid, walks held there, their looks, stuck */
	each_area(arrow_area, all, AREA_COUNTS);
	CHECK(all[1] == 0, "the arrow lost MegaMan on %d of %d walks in every area", all[1], all[0]);
	CHECK(all[4] == 0, "the arrow pointed across the grid on a walkway or band at %d of %d looks", all[4], all[3]);
	CHECK(all[7] == 0, "held, the arrow's way stood MegaMan still on %d of %d walks", all[7], all[0]);
	printf("  arrow in every area: %d walks, %.3f stops a walk, %d of %d looks on a band across the grid; held, %.1f looks a walk, %d of the walks"
		" not there in time\n", all[0], (double)all[2] / all[0], all[4], all[3], (double)all[6] / all[5], all[0] - all[5] - all[7]);
}

/* (not where something solid stands by the mouth or in his panel: the
 * arrow leads him out of a Mystery Data's panel first, and BN6 takes him
 * round its circle, which walk_step does not) */
static bool mouth_clear(int mx, int my, int ax, int ay, double x, double y) {
	for (int i = 1; i < layer.nobj; ++i) {
		int ox = (int)layer.obj[i].x, oy = (int)layer.obj[i].y;
		if (layer.obj[i].solid && ((abs(ox - mx) <= 1 && abs(oy - my) <= 1) || (abs(ox - mx - ax) <= 1 && abs(oy - my - ay) <= 1) ||
			(ox == (int)lround(x) && oy == (int)lround(y)))) return false;
	}
	return true;
}

/* MegaMan at offset o crosswise from the mouth (mx, my) of a lane the walk
 * enters along (ax, ay), walked along it to the edge and stopped there: 0
 * where he is not on the floor or not off the lane (lane_off), 2 where he
 * stands on a walkway or band, else 1 where the arrow's way (*way), held,
 * walks him onto the lane, -1 where not. */
static int mouth_spot(int mx, int my, int ax, int ay, double o, int tx, int ty, int *way) {
	double x = mx + (ay ? o : 0), y = my + (ax ? o : 0);
	if (!walk_on(x, y) || walk_blocked(x, y, tx, ty)) return 0;
	for (int k = 0; k < 32 && walk_on(x + ax / 32.0, y + ay / 32.0) && !walk_blocked(x + ax / 32.0, y + ay / 32.0, tx, ty); ++k) {
		x += ax / 32.0;
		y += ay / 32.0;
	}
	int len, lx, ly, wx, wy;
	double lo, hi;
	bool along_x;
	*way = route_way(x, y, tx, ty, &len);
	if (*way < 0 || !mouth_clear(mx, my, ax, ay, x, y) || !lane_off(x, y, &lx, &ly, &wx, &wy, &lo, &hi, &along_x)) return 0;
	int cx = (int)lround(x), cy = (int)lround(y), fx = route_walk[route_walk_len - 1] % MAP_W - cx, fy = route_walk[route_walk_len - 1] / MAP_W - cy;
	if (abs(fx) + abs(fy) == 1 && floor_across(cx, cy, fx, fy) <= 2) return 2;
	return held_onto_lane(x, y, *way, tx, ty) ? 1 : -1;
}

/* MegaMan stopped at the mouth of each walkway or band the walk from the
 * arrival and each room enters (two panels wide or less crosswise; sixty
 * layers of every area, as test_arrow_areas'), against the edge beside it
 * and off its lane, every two units out to a panel and a half on either
 * side: off a walkway or band himself, the arrow's way, held, walks him
 * onto the lane (held_onto_lane). Two playtesters stood still at such
 * mouths for about 35 calls (session 65): the arrow's way across, held
 * short, moved him a few units with the arrow unchanged, and held on,
 * carried him over the lane where the floor went on past it. On a walkway
 * or band the arrow shows its way (test_arrow_areas); those spots are
 * counted apart. */
/* One area's mouths of test_arrow_mouths: spots, misses, spots on a band */
static void mouth_area(int b, int *out) {
	static int16_t walk[MAP_W * MAP_H];
	static uint8_t done[MAP_H][MAP_W][4];
	int spots = 0, misses = 0, bands = 0;
	for (uint32_t seed = 1; seed <= 60; ++seed) {
		layer_generate(seed * 104729u + (uint32_t)b, seed % 2 ? 6 : 5, b, LAYER_NORMAL, &kit);
		int tx, ty, sx, sy, len;
		if (!arrow_goal(&tx, &ty)) continue;
		memset(done, 0, sizeof done);
		for (int r = -1; r < layer.nrooms; ++r) {
			if (!arrow_start(r, tx, ty, &sx, &sy) || route_way(sx, sy, tx, ty, &len) < 0) continue;
			int n = route_walk_len;
			memcpy(walk, route_walk, sizeof walk[0] * (size_t)n);
			/* (each step from walk[i], the mouth, into walk[i - 1], the lane's first panel) */
			for (int i = n - 1; i >= 1; --i) {
				int mx = walk[i] % MAP_W, my = walk[i] / MAP_W, ax = walk[i - 1] % MAP_W - mx, ay = walk[i - 1] / MAP_W - my;
				int d = ax > 0 ? 0 : ax < 0 ? 1 : ay > 0 ? 2 : 3, ux = ay != 0, uy = ax != 0, lo = 0, hi = 0;
				if (done[my][mx][d]) continue;
				done[my][mx][d] = 1;
				while (walk_floor(mx - (lo + 1) * ux, my - (lo + 1) * uy) && walk_floor(mx + ax - (lo + 1) * ux, my + ay - (lo + 1) * uy)) ++lo;
				while (walk_floor(mx + (hi + 1) * ux, my + (hi + 1) * uy) && walk_floor(mx + ax + (hi + 1) * ux, my + ay + (hi + 1) * uy)) ++hi;
				if (lo + hi + 1 > 2) continue;
				/* (whole units off the end panels' middles, as BN6 places him) */
				for (int s = -1; s <= 1; s += 2)
					for (int k = 13; k <= 60; k += 2) {
						double o = s < 0 ? -lo - k / 32.0 : hi + k / 32.0;
						int way, got = mouth_spot(mx, my, ax, ay, o, tx, ty, &way);
						spots += got == 1 || got == -1;
						bands += got == 2;
						if (got >= 0) continue;
						if (++misses <= 5)
							printf("  area %d seed %u: stopped at %.3f,%.3f off the mouth %d,%d, the arrow's way %d held did not walk MegaMan onto its lane\n", b,
								seed, mx + (ay ? o : 0), my + (ax ? o : 0), mx, my, way);
					}
			}
		}
	}
	if (getenv("CW_WAY_STATS")) printf("  mouths area %2d: %d of %d spots stopped off a lane, the arrow's way held not onto it\n", b, misses, spots);
	out[0] = spots;
	out[1] = misses;
	out[2] = bands;
}

static void test_arrow_mouths(void) {
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = 12;
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	int all[3] = { 0 };   /* spots, misses, spots on a band */
	each_area(mouth_area, all, 3);
	int spots = all[0], misses = all[1], bands = all[2];
	CHECK(misses == 0, "stopped off a lane's mouth, the arrow's way held did not walk MegaMan onto the lane at %d of %d spots", misses, spots);
	printf("  mouths: %d spots stopped off a lane's mouth (and %d on a walkway or band), %d where the arrow's way held did not walk MegaMan onto it\n",
		spots, bands, misses);
}

/* eighths apart of two of the pad's ways (0-4) */
static int ways_apart(int a, int b) {
	int d = abs(a - b) % 8;
	return d > 4 ? 8 - d : d;
}

/* The guardian's Guardian Data taken, the exit pad shows behind where he
 * stood (sixty guardian layers of every area): from beside his panel,
 * where MegaMan stands having taken it, and where a straight line over
 * the floor reaches the pad, the arrow's way keeps within an eighth of
 * the line to it, so L does not say the way winds, once the guardian is
 * gone from the floor (route_gone). The walk went round his empty panel:
 * L said "The exit lies down and to the left, but the way winds", and the
 * arrow pointed up, the pad three panels down on the arena's floor
 * (session 65). */
static void test_guardian_gone(void) {
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = 12;
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	static const int d8[8][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 }, { 1, 1 }, { 1, -1 }, { -1, 1 }, { -1, -1 } };
	int spots = 0, winds = 0, wound = 0;   /* (wound: as if he still stood there) */
	for (int b = 0; b < BIOME_COUNT; ++b)
		for (uint32_t seed = 1; seed <= 60; ++seed) {
			layer_generate(seed * 104729u + (uint32_t)b, 6, b, LAYER_NORMAL, &kit);
			int gi = -1, ex = -1, ey = -1;
			for (int i = 0; i < layer.nobj; ++i) {
				if (layer.obj[i].type == OBJ_BOSS) gi = i;
				if (layer.obj[i].type == OBJ_EXIT || layer.obj[i].type == OBJ_RETURN) { ex = (int)layer.obj[i].x; ey = (int)layer.obj[i].y; }
			}
			if (gi < 0 || ex < 0) continue;
			int gx = (int)layer.obj[gi].x, gy = (int)layer.obj[gi].y;
			for (int k = 0; k < 8; ++k) {
				double x = gx + 0.6 * d8[k][0], y = gy + 0.6 * d8[k][1];
				int len, cx = (int)lround(x), cy = (int)lround(y), lie = route_grid_way(ex - x, ey - y);
				if (!walk_on(x, y) || walk_blocked(x, y, gx, gy) || abs(cx - ex) + abs(cy - ey) <= 1) continue;
				route_gone = 0;
				int stood = route_way(x, y, ex, ey, &len);
				route_gone = 1ull << gi;
				int gone = route_way(x, y, ex, ey, &len);
				bool line = gone >= 0 && route_floor_line(cx, cy, ex, ey);
				route_gone = 0;
				if (stood < 0 || !line) continue;
				++spots;
				wound += ways_apart(stood, lie) >= 2;
				if (ways_apart(gone, lie) >= 2 && ++winds <= 5)
					printf("  area %d seed %u: at %.1f,%.1f beside the guardian's panel, the arrow's way %d against the line %d to the exit pad\n", b, seed, x, y,
						gone, lie);
			}
		}
	CHECK(winds == 0, "the guardian gone, the way to the exit pad winds from beside his panel at %d of %d spots", winds, spots);
	printf("  guardian gone: %d spots beside his panel in a straight line to the exit pad, the way winding at %d (him standing: %d)\n", spots, winds, wound);
}

/* The walk from the arrival to the exit (or the guardian) in every area:
 * its legs, the straight runs of two panels or more, fewer than eleven on
 * average. The Aquarium's and Judge Tree's catwalk mazes took 16 against
 * the rest's 8, and a playtester spent 110 of 249 moves walking and
 * reading the map there (session 29). */
static void test_walks(void) {
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = 12;
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	double most = 0;
	int most_area = -1;
	for (int b = 0; b < BIOME_COUNT; ++b) {
		double legs[2] = { 0, 0 };
		int n[2] = { 0, 0 };
		for (uint32_t seed = 1; seed <= 60; ++seed) {
			int boss = seed % 2;
			layer_generate(seed * 104729u + (uint32_t)b, boss ? 6 : 5, b, LAYER_NORMAL, &kit);
			int tx = -1, ty = -1, len = 0;
			for (int i = 0; i < layer.nobj && tx < 0; ++i) {
				const NetObj *o = &layer.obj[i];
				if (layer.boss_layer ? o->type == OBJ_BOSS : o->type == OBJ_EXIT) { tx = (int)o->x; ty = (int)o->y; }
			}
			if (tx < 0 || route_way(layer.obj[0].x, layer.obj[0].y, tx, ty, &len) < 0) continue;
			int k = layer.boss_layer, runs = 0, last = -1, run_len = 0;
			for (int i = 1; i < route_walk_len; ++i) {
				int d = route_walk[i] - route_walk[i - 1], dir = d == 1 ? 0 : d == -1 ? 1 : d > 0 ? 2 : 3;
				if (dir == last) ++run_len;
				else { runs += run_len >= 2; last = dir; run_len = 1; }
			}
			runs += run_len >= 2;
			legs[k] += runs;
			++n[k];
		}
		for (int k = 0; k < 2; ++k) {
			double avg = n[k] ? legs[k] / n[k] : 0;
			CHECK(avg < 11, "area %d: the walk to the %s takes %.1f legs", b, k ? "guardian" : "exit", avg);
			if (getenv("CW_WAY_STATS")) printf("  legs area %2d %s: %.2f\n", b, k ? "guardian" : "exit", avg);
			if (avg > most) { most = avg; most_area = b; }
		}
	}
	printf("  walks: the most winding area (%d) %.1f legs on average\n", most_area, most);
}

/* (x, y) in a 2 x 2 block of floor: wide floor, not a walkway */
static bool shape_wide(int x, int y) {
	for (int k = 0; k < 4; ++k) {
		int bx = x - (k & 1), by = y - (k >> 1);
		if (walk_floor(bx, by) && walk_floor(bx + 1, by) && walk_floor(bx, by + 1) && walk_floor(bx + 1, by + 1)) return true;
	}
	return false;
}

/* (x, y) inside room r's box */
static bool in_room(int r, int x, int y) {
	const Room *m = &layer.rooms[r];
	return r >= 0 && x >= m->x && x < m->x + m->w && y >= m->y && y < m->y + m->h;
}

/* whether the walk p steps (dx, dy) from p[i] to p[i + 1] */
static bool shape_step(const int16_t *p, int i, int dx, int dy) { return p[i + 1] % MAP_W - p[i] % MAP_W == dx && p[i + 1] / MAP_W - p[i] / MAP_W == dy; }

enum { SHAPE_TURN_WIDE, SHAPE_TURN_JUNCTION, SHAPE_JOG, SHAPE_SHORT_LEG, SHAPE_PIT, SHAPE_GATE, WAY_SHAPES };

/* (a walkway leaving wide floor at p[i] turns a corner within two panels:
 * the playtesters' road off a square's side, session 76) */
static bool short_leg(const int16_t *p, int i, int n) {
	int ex = p[i + 1] % MAP_W - p[i] % MAP_W, ey = p[i + 1] / MAP_W - p[i] / MAP_W;
	for (int k = 1; k <= 2 && i + k + 1 < n; ++k) {
		int ax = p[i + k] % MAP_W, ay = p[i + k] / MAP_W;
		if (shape_wide(ax, ay)) return false;
		if (!shape_step(p, i + k, ex, ey)) return !walk_floor(ax + ex, ay + ey);
	}
	return false;
}

/* The turns on the arrow's walk from the arrival to the goal where BN6's
 * walk stops MegaMan unless he stops on a line first, added to out: into a
 * one-wide walkway from wide floor, where no edge stops him on its line
 * (the playtester's first stop, session 76); at a walkways' junction, the
 * one he walks on going on past it; a jog, a walkway stepping one panel
 * aside between two runs of two, each corner taken only from its wall; a
 * walkway that leaves wide floor and turns within two panels, its mouth
 * and its corner one lining up (the other games' squares, session 76).
 * And the layer's pits: a void panel between walkways, floor on its four
 * sides and void on a corner (a hole in a field, floor all round, is the
 * field's own). */
static void way_shapes(int *out) {
	for (int y = 1; y + 1 < MAP_H; ++y)
		for (int x = 1; x + 1 < MAP_W; ++x)
			if (layer.cell[y][x] == C_VOID && walk_floor(x - 1, y) && walk_floor(x + 1, y) && walk_floor(x, y - 1) && walk_floor(x, y + 1) &&
				!(walk_floor(x - 1, y - 1) && walk_floor(x + 1, y - 1) && walk_floor(x - 1, y + 1) && walk_floor(x + 1, y + 1)))
				++out[SHAPE_PIT];
	int tx, ty, sx, sy, len;
	if (!arrow_goal(&tx, &ty) || !arrow_start(-1, tx, ty, &sx, &sy) || route_way(sx, sy, tx, ty, &len) < 0) return;
	static int16_t p[MAP_W * MAP_H];
	int n = route_walk_len;
	for (int i = 0; i < n; ++i) p[i] = route_walk[n - 1 - i];
	for (int i = 1; i + 1 < n; ++i) {
		int x = p[i] % MAP_W, y = p[i] / MAP_W, nx = p[i + 1] % MAP_W, ny = p[i + 1] / MAP_W;
		int dx = x - p[i - 1] % MAP_W, dy = y - p[i - 1] / MAP_W, ex = nx - x, ey = ny - y;
		if (shape_wide(x, y) && !shape_wide(nx, ny) && short_leg(p, i, n)) ++out[SHAPE_SHORT_LEG];
		if (dx * ex + dy * ey != 0) continue;   /* (a turn) */
		bool beyond = walk_floor(x + dx, y + dy);
		if (beyond && !walk_floor(nx + ey, ny + ex) && !walk_floor(nx - ey, ny - ex)) {
			++out[shape_wide(x, y) ? SHAPE_TURN_WIDE : SHAPE_TURN_JUNCTION];
			out[SHAPE_GATE] += shape_wide(x, y) && layer.arena >= 0 && arena_approach(x, y) && arena_approach(nx, ny) && !in_room(layer.ante, nx, ny);
		}
		if (!beyond && i >= 2 && i + 3 < n && !walk_floor(nx + ex, ny + ey) && !shape_wide(x, y) && !shape_wide(nx, ny) &&
			shape_step(p, i - 2, dx, dy) && shape_step(p, i + 1, dx, dy) && shape_step(p, i + 2, dx, dy))
			++out[SHAPE_JOG];
	}
}

static void shapes_line(const char *what, int layers, const int *got) {
	printf("  %s: over %d layers, %d turns into a walkway on wide floor (%d into a guardian's gate), %d at junctions, %d jogs, %d short legs; %d pits\n", what,
		layers, got[SHAPE_TURN_WIDE], got[SHAPE_GATE], got[SHAPE_TURN_JUNCTION], got[SHAPE_JOG], got[SHAPE_SHORT_LEG], got[SHAPE_PIT]);
}

/* The other games' areas (rom.c's, docs/multirom/) as the generator lays
 * them out: each as the BN6 area it is like, with the kit its own art gives
 * (netmap_kit): every room drawn as its hubs where its rooms up to 25
 * panels and more are (no signature), the way kept one wide where its art
 * draws nothing wider, held to its own maps' count of one-wide walkways
 * (NetAreaDef.narrows) where fewer than that area's. Its ways' shapes into
 * all, the layers into *layers, and the ways past that count (of the areas
 * the cap widens) into *over of *ways. */
static void xarea_shapes(int *all, int *layers, int *over, int *ways) {
	char what[64];
	for (int x = 0; xrom_layout(x); ++x) {
		const XRomLayout *xl = xrom_layout(x);
		for (int k = 0; k < xl->nareas; ++k) {
			const NetAreaDef *a = &xl->areas[k];
			if (a->held) continue;
			LayerKit xk = kit;
			xk.hub_rooms = a->pad_rooms >= 25;
			xk.one_wide = a->styles & TILES_ONE_WIDE;
			xk.narrows = a->narrows;
			int cap = layer_narrow_cap(a->like), got[WAY_SHAPES] = { 0 }, past = 0;
			if (a->narrows && (!cap || a->narrows < cap)) cap = a->narrows;
			for (uint32_t seed = 1; seed <= 60; ++seed) {
				layer_generate(seed * 7919u + (uint32_t)(100 * x + k), seed % 2 ? 6 : 5, a->like, LAYER_NORMAL, &xk);
				way_shapes(got);
				if (!cap || xk.one_wide) continue;
				const Room *g = &layer.rooms[layer.arena >= 0 ? layer.ante : layer.exit_room];
				past += layer_way_narrows(layer.rooms[0].ax, layer.rooms[0].ay, g->ax, g->ay) > cap;
				++*ways;
			}
			*over += past;
			*layers += 60;
			for (int s = 0; s < WAY_SHAPES; ++s) all[s] += got[s];
			if (getenv("CW_WAY_STATS")) {
				snprintf(what, sizeof what, "shapes %s %s (%d past %d)", xl->tag, a->short_name, past, cap);
				shapes_line(what, 60, got);
			}
		}
	}
}

/* The void panels with floor on all four sides and void on a corner, a
 * pit no original map has (fill_pits); *holes those with their corners floor
 * too, punched in a slab or a field on purpose (SHAPE_HOLED); *loose the
 * pits in no room's box, between walkways */
static int layer_pits(int *holes, int *loose) {
	int n = 0;
	*holes = *loose = 0;
	for (int y = 1; y + 1 < MAP_H; ++y)
		for (int x = 1; x + 1 < MAP_W; ++x) {
			if (layer.cell[y][x] != C_VOID || !walk_floor(x + 1, y) || !walk_floor(x - 1, y) || !walk_floor(x, y + 1) || !walk_floor(x, y - 1)) continue;
			if (walk_floor(x + 1, y + 1) && walk_floor(x - 1, y + 1) && walk_floor(x + 1, y - 1) && walk_floor(x - 1, y - 1)) { ++*holes; continue; }
			++n;
			bool in = false;
			for (int r = 0; r < layer.nrooms && !in; ++r)
				in = x >= layer.rooms[r].x && x < layer.rooms[r].x + layer.rooms[r].w && y >= layer.rooms[r].y && y < layer.rooms[r].y + layer.rooms[r].h;
			*loose += !in;
		}
	return n;
}

/* The shapes way_shapes counts, on sixty layers of every area (test_way_links'):
 * the comps' and homepages' held to one one-wide walkway on the way, as
 * their originals' single rooms (docs/world/level-design/generator.md,
 * Navigation): RoboDog's comp's ways turned into a walkway on wide floor 14
 * times in its 60 layers, 25 before, and stepped aside one panel once, 3
 * before (session 76: a playtester stopped at such mouths for 25 calls).
 * The other games' areas, held to their own maps' count where fewer than
 * the BN6 area they are laid out as (BN4's ACDC Area 2 for Central's 3, its
 * Undernet 1): their ways past that count stay as few as the BN6 areas'
 * (test_way_links). The way's walkways it enters only from their line
 * (a turn into one on wide floor, a jog, a short leg) widened first,
 * whatever the cap (net_way.c, widen_lined): counted by kind of area. */
static void test_way_shapes(void) {
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = 12;
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	int all[WAY_SHAPES] = { 0 }, lined[3] = { 0 };
	char what[32];
	for (int b = 0; b < BIOME_COUNT; ++b) {
		int got[WAY_SHAPES] = { 0 };
		for (uint32_t seed = 1; seed <= 60; ++seed) {
			layer_generate(seed * 7919u + (uint32_t)b, seed % 2 ? 6 : 5, b, LAYER_NORMAL, &kit);
			way_shapes(got);
		}
		for (int k = 0; k < WAY_SHAPES; ++k) all[k] += got[k];
		/* (the plain areas, the comps, the homepages) */
		int kind = b < BIOME_COMP ? 0 : b == BIOME_HOMEPAGE || b >= BIOME_ACDC_HP ? 2 : 1;
		lined[kind] += got[SHAPE_TURN_WIDE] + got[SHAPE_JOG] + got[SHAPE_SHORT_LEG];
		if (getenv("CW_WAY_STATS")) {
			snprintf(what, sizeof what, "shapes area %2d", b);
			shapes_line(what, 60, got);
		}
	}
	shapes_line("way shapes", 60 * BIOME_COUNT, all);
	int xall[WAY_SHAPES] = { 0 }, layers = 0, over = 0, ways = 0;
	xarea_shapes(xall, &layers, &over, &ways);
	shapes_line("the other games' areas' way shapes", layers, xall);
	/* Keep the original bounds per 660 imported layers as the area roster grows. */
	/* (the guardian's gate leaving the middle of the antechamber's side the
	 * way runs along, MegaMan walking past its mouth: session 77's
	 * playtesters at RoboDog's comp and Green's homepage; 84 of BN6's 1140
	 * layers and 35 of the other games' 660 before, 14 and 8 now, where no
	 * side the arena fits off has a gate the walk meets on its line) */
	CHECK(all[SHAPE_GATE] <= 20 && xall[SHAPE_GATE] * 660 <= 12 * layers, "%d and %d ways turn into the guardian's gate off its line", all[SHAPE_GATE], xall[SHAPE_GATE]);
	/* (the walkways the way enters only from their line, a turn on wide
	 * floor, a jog or a short leg: session 78's four playtesters stopped
	 * at such mouths in every area; over these layers 211 in the plain
	 * areas, 118 in the comps, 40 at the homepages and 277 in the other
	 * games' areas before they were widened first, 77, 58, 9 and 135 now) */
	int xlined = xall[SHAPE_TURN_WIDE] + xall[SHAPE_JOG] + xall[SHAPE_SHORT_LEG];
	printf("  lined up at a mouth: %d ways in the plain areas, %d in the comps, %d at the homepages, %d in the other games' areas\n", lined[0], lined[1], lined[2], xlined);
	CHECK(lined[0] <= 95 && lined[1] <= 70 && lined[2] <= 15 && xlined * 660 <= 160 * layers, "the ways enter %d, %d, %d and %d walkways only from their line", lined[0], lined[1], lined[2], xlined);
	CHECK(over * 5 <= ways, "the other games' areas: %d of %d ways cross more one-wide walkways than their originals' count", over, ways);
	/* (a pit between walkways, its walls keeping MegaMan off it, where the
	 * walk went round it: session 76's playtester stuck beside one, RoboDog's
	 * layer 1; 19 in 18 of these layers before, none between walkways now,
	 * 5 left in the fields of guardians' layers) */
	int pits = 0, pitted = 0, holes = 0, loose = 0;
	for (uint32_t seed = 1; seed <= 300; ++seed) {   /* (test_generation's 300) */
		int depth = 1 + (int)(seed % 25);
		int kind = seed % 7 == 0 ? LAYER_UNDERNET : seed % 11 == 0 ? LAYER_SECRET : LAYER_NORMAL;
		int biome = seed % 3 == 0 ? (int)(seed / 3 % BIOME_COUNT) : biome_for_depth(depth);
		layer_generate(seed * 7919u, depth, biome, kind, biome == BIOME_UNDERNET ? &undernet_kit : &kit);
		int h, l, n = layer_pits(&h, &l);
		holes += h;
		loose += l;
		pits += n;
		pitted += n > 0;
	}
	CHECK(loose == 0, "%d one-panel pits between walkways", loose);
	printf("  pits: %d one-panel pits in %d of 300 layers, %d between walkways (and %d holes punched in floor)\n", pits, pitted, loose, holes);
}

/* The way across (docs/world/level-design/generator.md, Navigation): from the arrival to
 * the guardian's antechamber or the exit, a layer crosses no more one-wide
 * walkways than its area's originals do, each a lining up for MegaMan. */
static void test_way_links(void) {
	memset(&run, 0, sizeof run);
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = 12;
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	int over_all = 0, all = 0, worst_area = -1;
	double worst = 0;
	for (int b = 0; b < BIOME_COUNT; ++b) {
		int over = 0, n = 0, sum = 0, narrows = 0, across = 0, across_big = 0, across_len = 0, over_narrow = 0;
		for (uint32_t seed = 1; seed <= 60; ++seed) {
			layer_generate(seed * 7919u + (uint32_t)b, seed % 2 ? 6 : 5, b, LAYER_NORMAL, &kit);
			const Room *g = &layer.rooms[layer.arena >= 0 ? layer.ante : layer.exit_room];
			int k = layer_way_runs(layer.rooms[0].ax, layer.rooms[0].ay, g->ax, g->ay);
			int nw = layer_way_narrows(layer.rooms[0].ax, layer.rooms[0].ay, g->ax, g->ay);
			narrows += nw;
			over_narrow += layer_narrow_cap(b) && nw > layer_narrow_cap(b);
			{
				static uint8_t cells[MAP_W * MAP_H];
				for (int y = 0; y < MAP_H; ++y) for (int x = 0; x < MAP_W; ++x) cells[y * MAP_W + x] = layer.cell[y][x] == C_PATH;
				int big, len;
				across += grid_way_narrows(cells, MAP_W, MAP_H, &big, &len);
				across_big += big; across_len += len;
			}
			sum += k;
			over += k > layer_way_cap(b);
			++n;
		}
		/* (where the area holds every one-wide walkway on the way to its
		 * originals' count, that count is the way's measure: a walkway it
		 * widened joins two small platforms into a big one, whose links
		 * the cap between big platforms then counts) */
		double share = (double)(layer_narrow_cap(b) ? over_narrow : over) / n;
		if (layer_narrow_cap(b))
			CHECK(share <= 0.2, "area %d: %d of %d ways cross more one-wide walkways than its originals' %d", b, over_narrow, n, layer_narrow_cap(b));
		else CHECK(share <= 0.1, "area %d: %d of %d ways cross more one-wide walkways than its cap %d", b, over, n, layer_way_cap(b));
		if (share > worst) { worst = share; worst_area = b; }
		over_all += layer_narrow_cap(b) ? over_narrow : over;
		all += n;
		if (getenv("CW_WAY_STATS"))
			printf("  area %2d: %.2f big-platform links, %.2f one-wide walkways on the way (%d past %d); across: %.2f, %.2f between big platforms, a way of %d\n", b,
				(double)sum / n, (double)narrows / n, over_narrow, layer_narrow_cap(b), (double)across / n, (double)across_big / n, across_len / n);
	}
	printf("  ways: %d of %d past their area's cap of one-wide walkways (the most in area %d, %.0f%%)\n", over_all, all, worst_area, 100 * worst);
}

/* The NaviCust's draft (docs/game/navicust.md): three programs of three builds,
 * each of a tier its act has reached, none of the left-out ones; and
 * MegaMan's words for the bugs. */
static void test_navicust(void) {
	static const int left_out[] = { 16, 32, 33, 34 };
	int offered[47] = { 0 };
	/* (NumbrOpn sets the hand to ten: Custom1 and Custom2 add nothing beside it, FldrPak1 its MegFldr1 still) */
	const uint8_t numbropn[1] = { 15 * 4 };
	CHECK(navicust_in_pool(15) && navicust_tier(15) == 4, "NumbrOpn in the pool from act 5");
	CHECK(navicust_adds_nothing(2, numbropn, 1) && navicust_adds_nothing(3, numbropn, 1) && !navicust_adds_nothing(29, numbropn, 1) &&
	      navicust_adds_nothing(15, numbropn, 1), "Custom1 and Custom2 spent beside NumbrOpn");
	for (uint32_t seed = 1; seed <= 400; ++seed) {
		rng_seed(seed * 2654435761u);
		int depth = 3 * (1 + (int)(seed % 7));   /* every guardian of a cycle, and the second cycle's first */
		if (depth > 18) depth = 22;
		NaviProgram p[NAVICUST_DRAFT];
		int n = navicust_draft(depth, p);
		CHECK(n == NAVICUST_DRAFT, "depth %d: a draft of %d", depth, n);
		for (int k = 0; k < n; ++k) {
			CHECK(navicust_in_pool(p[k].program), "depth %d: program %d offered", depth, p[k].program);
			for (unsigned j = 0; j < sizeof left_out / sizeof *left_out; ++j)
				CHECK(p[k].program != left_out[j], "depth %d: left-out program %d offered", depth, p[k].program);
			for (int j = 0; j < k; ++j)
				CHECK(navicust_build(p[j].program) != navicust_build(p[k].program), "depth %d: two of one build", depth);
			/* the first act's guardian: small programs only; HP+300 and up
			 * wait for the second cycle */
			if (depth == 3) CHECK(p[k].program <= 2 || p[k].program == 4 || p[k].program == 7 || p[k].program == 8 ||
				p[k].program == 13 || (p[k].program >= 17 && p[k].program <= 20) || (p[k].program >= 22 && p[k].program <= 25) ||
				(p[k].program >= 35 && p[k].program <= 37) ||
				p[k].program == 41 || p[k].program == 42, "act 1's guardian offered program %d", p[k].program);
			if (depth <= 18) CHECK(p[k].program < 44, "the first cycle offered HP+%d00", p[k].program - 41);
			CHECK(p[k].program <= 46, "depth %d: program %d offered with no Soul held", depth, p[k].program);
			if (p[k].program <= 46) ++offered[p[k].program];
		}
	}
	int kinds = 0;
	for (int i = 1; i <= 46; ++i) kinds += offered[i] > 0;
	CHECK(kinds >= 32, "only %d programs ever offered", kinds);
	/* a program held whose effect is set, not added to, is not offered
	 * again (a player took a second UnderSht); one that adds is, its
	 * copies counted (variants: program * 4 + v) */
	const uint8_t under[] = { 13 * 4 + 1, 2 * 4 + 1 }, body[] = { 28 * 4 + 2 }, amax[] = { 38 * 4 + 3 }, maxes[] = { 38 * 4, 39 * 4, 40 * 4 };
	CHECK(navicust_adds_nothing(13, under, 2) && !navicust_adds_nothing(2, under, 2) && !navicust_adds_nothing(1, under, 2), "UnderSht held: another adds nothing, Custom1 and SuprArmr do");
	CHECK(navicust_adds_nothing(1, body, 1) && navicust_adds_nothing(13, body, 1) && !navicust_adds_nothing(7, body, 1), "BodyPack holds SuprArmr and UnderSht, not FstBarr");
	CHECK(navicust_adds_nothing(35, amax, 1) && !navicust_adds_nothing(36, amax, 1) && !navicust_adds_nothing(27, amax, 1), "AttckMAX spends Attack+1, not Speed+1 or BustPack");
	CHECK(navicust_adds_nothing(27, maxes, 3) && !navicust_adds_nothing(41, maxes, 3), "the three MAXes spend BustPack; HP+50 always adds");
	CHECK(!navicust_adds_nothing(9, (const uint8_t[]){ 8 * 4 }, 1), "Shield held: Reflect is still offered");
	CHECK(navicust_held(2, under, 2) == 1 && navicust_held(41, under, 2) == 0, "copies held counted");
	for (uint32_t seed = 1; seed <= 200; ++seed) {
		rng_seed(seed * 2654435761u);
		NaviProgram p[NAVICUST_DRAFT];
		int n = navicust_draft_fitting(3 * (1 + (int)(seed % 6)), p, under, 2, 4, 4);
		for (int k = 0; k < n; ++k) CHECK(p[k].program != 13, "seed %u: UnderSht offered beside the one held", seed);
	}
	CHECK(navicust_expmemry(6) && navicust_expmemry(12) && !navicust_expmemry(3) && !navicust_expmemry(25), "ExpMemry milestones");
	/* the packing (made-up shapes): a bar on the command line, two squares
	 * that must share it (not of one colour), a plus part off it, too
	 * many cells, and a turn */
	NaviShape bar = { .kind = NAVI_PART, .color = 1 }, sq = { .kind = NAVI_PART, .color = 2 }, sq2 = sq, plus = { .kind = NAVI_PLUS, .color = 3 };
	for (int x = 0; x < 4; ++x) bar.cell[3][x] = 1;
	for (int y = 0; y < 2; ++y) for (int x = 0; x < 2; ++x) sq.cell[y][x] = sq2.cell[y][x] = 1;
	plus.cell[0][0] = plus.cell[1][0] = 1;
	int bw, bh;
	navicust_board(0, &bw, &bh);
	CHECK(bw == 4 && bh == 4, "the first board is 4x4");
	navicust_board(2, &bw, &bh);
	CHECK(bw == 5 && bh == 5, "two ExpMemry: 5x5");
	CHECK(navicust_pack(&bar, 1, 4, 4), "a bar of four fits the command line");
	/* (a compression code as BN6's table holds it, 0 L 2 R 4 A 6 B: Custom1's,
	 * and none, issue #50) */
	char code[12];
	static const uint8_t custom1[10] = { 0, 6, 6, 2, 6, 4, 4, 0, 2, 2 }, none[10] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
	CHECK(navicust_code_text(custom1, code) && !strcmp(code, "LBBRB AALRR"), "Custom1's code spelt five and five: %s", code);
	CHECK(!navicust_code_text(none, code), "a program with no code has none");
	CHECK(navicust_pack(&bar, 1, 3, 4) && !navicust_pack(&bar, 1, 3, 3), "a bar of four turned upright on a board three wide, not on three by three");
	NaviShape two[2] = { sq, sq2 };
	CHECK(!navicust_pack(two, 2, 4, 4), "two squares of one colour both on the command line touch");
	two[1].color = 5;
	CHECK(navicust_pack(two, 2, 4, 4), "two squares of two colours share the command line");
	NaviShape three[3] = { sq, two[1], plus };
	CHECK(navicust_pack(three, 3, 4, 4), "a plus part above them");
	/* (plus parts of one colour may not touch either, as BN6's compile
	 * counts them: a 2x2 and a T, both blue, off a 5x4 board's command
	 * line, session 64) */
	NaviShape blue_sq = { .kind = NAVI_PLUS, .color = 5 }, blue_t = { .kind = NAVI_PLUS, .color = 5 };
	for (int y = 0; y < 2; ++y) for (int x = 0; x < 2; ++x) blue_sq.cell[y][x] = 1;
	blue_t.cell[0][0] = blue_t.cell[0][1] = blue_t.cell[0][2] = blue_t.cell[1][1] = 1;
	NaviShape blues[2] = { blue_sq, blue_t };
	CHECK(!navicust_pack(blues, 2, 5, 4), "two blue plus parts, a square and a T, find no clean place off a 5x4 board's command line");
	blues[1].color = 1;
	CHECK(navicust_pack(blues, 2, 5, 4), "a blue square and a white T do");
	NaviShape tall = { .kind = NAVI_PART, .color = 4 };
	for (int y = 0; y < 5; ++y) tall.cell[y][3] = 1;
	CHECK(!navicust_pack(&tall, 1, 4, 4) && navicust_pack(&tall, 1, 5, 4), "five in a column: turned on a board five wide");
	/* (turned only with its colour's Spin: the bar is white, colour 1; the
	 * column red, colour 4) */
	navicust_set_spins(0x3F & ~1u);
	CHECK(navicust_pack(&bar, 1, 4, 4) && !navicust_pack(&bar, 1, 3, 4), "without the white Spin a white bar of four stays flat");
	navicust_set_spins(1u << 3);
	CHECK(!navicust_pack(&bar, 1, 3, 4) && navicust_pack(&tall, 1, 5, 4), "the red Spin turns the red column, not the white bar");
	navicust_set_spins(0);
	CHECK(!navicust_pack(&tall, 1, 5, 4), "without Spins the column stays upright");
	/* (a board laid out turned before its Spin was lost keeps its turn; the
	 * new program does not) */
	NaviShape old_board[2] = { tall, plus };
	CHECK(navicust_pack(old_board, 2, 5, 4), "a column the board already holds turned may stay turned");
	NaviShape new_last[2] = { plus, tall };
	CHECK(!navicust_pack(new_last, 2, 5, 4), "a new column without its Spin is not turned to fit");
	navicust_set_spins(0x3F);
	NaviShape many[5] = { bar, bar, bar, bar, bar };
	CHECK(!navicust_pack(many, 5, 4, 4), "twenty cells on sixteen");
	/* the free cells as the board stands (BN6's grid, the board from (1,
	 * 1), the command line its row 3): a pink pair in the command line's
	 * middle leaves a cell free at each end, so a white pair fits only once
	 * the pink one moves, or turned upright with the white Spin, and a
	 * second pink pair not at all (a playtester's Custom1 fitted only after
	 * he moved two programs, session 55) */
	uint8_t grid[NAVICUST_GRID * NAVICUST_GRID] = { 0 };
	grid[3 * NAVICUST_GRID + 2] = grid[3 * NAVICUST_GRID + 3] = 1;
	const NaviPart parts[1] = { { "PinkPair", NAVI_PART, 3 } };
	NaviShape pink = { .kind = NAVI_PART, .color = 3 }, white = { .kind = NAVI_PART, .color = 1 };
	pink.cell[0][0] = pink.cell[0][1] = white.cell[0][0] = white.cell[0][1] = 1;
	NaviShape stood[2] = { pink, white };
	navicust_set_spins(0);
	CHECK(!navicust_fits_free(grid, parts, 1, &white, 4, 4) && navicust_pack(stood, 2, 4, 4), "a white pair fits only once the pink one moves");
	navicust_set_spins(1);
	CHECK(navicust_fits_free(grid, parts, 1, &white, 4, 4), "with the white Spin the white pair stands upright at an end");
	navicust_set_spins(0x3F);
	CHECK(!navicust_fits_free(grid, parts, 1, &pink, 4, 4), "a second pink pair would touch the first");
	/* the bug words: none, one light, several; what each does, and why,
	 * BN6's own, unsaid (the voice sweep, docs/voice/sweep/net.md) */
	uint8_t bugs[NAVICUST_BUGS] = { 0 };
	CHECK(!*navicust_bug_words(bugs), "words for no bug");
	bugs[9] = 1;
	CHECK(strstr(navicust_bug_words(bugs), "A light HP bug") != NULL, "a light HP bug: %s", navicust_bug_words(bugs));
	bugs[9] = 2;
	CHECK(strstr(navicust_bug_words(bugs), "An HP bug") != NULL, "an HP bug: %s", navicust_bug_words(bugs));
	bugs[7] = 5;
	bugs[11] = 1;
	const char *w = navicust_bug_words(bugs);
	CHECK(strstr(w, "has bugs!") && strstr(w, "A bad Buster bug") && !strstr(w, "command line") && !strstr(w, "PET"), "several bugs: %s", w);
	check_talk("navicust_bug_words", w);
	memset(bugs, 0, sizeof bugs);
	bugs[11] = 1;
	CHECK(!strcmp(navicust_bug_words(bugs), "@M Lan,our NaviCust has a bug!"), "a colours' bug alone, said: %s", navicust_bug_words(bugs));
}

/* A different floor colour in the middle, a link east, a turn north,
 * a long street west. A path beside a corner disqualifies the plate. */
static void test_plate_measure(void) {
	uint8_t g[17][17] = { { 0 } };
	for (int y = 7; y <= 9; ++y)
		for (int x = 7; x <= 9; ++x) g[y][x] = 2;
	g[8][8] = 1;
	g[8][10] = g[6][8] = g[5][8] = g[4][8] = g[4][9] = 3;
	for (int x = 3; x <= 6; ++x) g[8][x] = 1;
	PlateProfile p;
	layer_measure_plates(&p, g[0], 17);
	CHECK(p.centres == 1 && p.plates == 1 && p.runs[0] == 1 && p.runs[1] == 1 && !p.runs[2], "plate: runs end before the turn, long street left out");
	CHECK(p.docks == 1 && p.bare == 1, "plate: only the east side ends after one panel");
	g[8][11] = g[7][11] = 1;
	layer_measure_plates(&p, g[0], 17);
	CHECK(!p.docks && p.runs[0] == 1, "plate: a one-panel approach to a bend is not a dock");
	g[7][10] = 1;
	layer_measure_plates(&p, g[0], 17);
	CHECK(p.centres == 1 && !p.plates && !p.runs[0] && !p.runs[1], "plate: a corner filled in");
}

/* A lead with a row of three, then the same lead with the last
 * link broken. Check the layouts before the way widens any links. */
static void test_robot_strings(void) {
	uint8_t g[17][17] = { { 0 } };
	for (int x = 3; x <= 13; ++x) {
		g[8][x] = 1;
		if (x != 6 && x != 10) g[7][x] = g[9][x] = 1;
	}
	PlateProfile row, pair;
	layer_measure_plates(&row, g[0], 17);
	g[8][10] = 0;
	layer_measure_plates(&pair, g[0], 17);
	CHECK(row.linked == 3 && row.straight == 1 && pair.linked == 2 && !pair.straight, "robot: broken row");
	for (int l = 0; l < LAYOUT_COUNT; ++l) {
		if (!layout_weight(BIOME_ROBOT_COMP, l)) continue;
		int lines[2] = { 0 };
		for (int k = 0; k < 2; ++k)
			for (uint32_t seed = 1; seed <= 20; ++seed) {
				memset(&layer, 0, sizeof layer);
				layer.biome = BIOME_ROBOT_COMP;
				rng_seed(seed);
				layout_build(l, BIOME_ROBOT_COMP, 0, SIG_NONE, k ? &row : &pair);
				PlateProfile p;
				layer_measure_plates(&p, layer.cell[0], MAP_W);
				lines[k] += p.straight > 0;
				uint8_t seen[MAP_H][MAP_W];
				reachable_cells(layer.rooms[0].ax, layer.rooms[0].ay, seen);
				for (int i = 0; i < layer.nrooms; ++i)
					CHECK(seen[layer.rooms[i].ay][layer.rooms[i].ax], "robot: lost room in %s", layout_names[l]);
			}
		CHECK(lines[1] > lines[0], "robot: lead lost its rows in %s", layout_names[l]);
	}
}

/* A station's only neighbours are paths from the middle of its
 * sides. Count the complete squares and walk to every one. */
static void test_toyrobo_stations(void) {
	PlateProfile toy = { .stations = true, .runs = { 2, 1, 1 } };
	for (int l = 0; l < LAYOUT_COUNT; ++l) {
		if (!layout_weight(BIOME_ROBOT_COMP, l)) continue;
		for (uint32_t seed = 1; seed <= 120; ++seed) {
			memset(&layer, 0, sizeof layer);
			layer.biome = BIOME_ROBOT_COMP;
			rng_seed(seed);
			layout_build(l, BIOME_ROBOT_COMP, (int)(seed % 3), SIG_NONE, &toy);
			PlateProfile p;
			layer_measure_plates(&p, layer.cell[0], MAP_W);
			CHECK(p.plates == layer.nrooms && p.centres == p.plates,
				"ToyRobo %s seed %u: %d clear squares, %d centres, %d rooms", layout_names[l], seed, p.plates, p.centres, layer.nrooms);
			uint8_t seen[MAP_H][MAP_W];
			reachable_cells(layer.rooms[0].ax, layer.rooms[0].ay, seen);
			for (int i = 0; i < layer.nrooms; ++i)
				CHECK(seen[layer.rooms[i].ay][layer.rooms[i].ax], "ToyRobo %s seed %u: lost station", layout_names[l], seed);
		}
	}
}

/* Original panels are stored with B running down the array. Count
 * only complete pairs, with a crossing every other panel. */
static void test_streets(void) {
	uint8_t grid[13][13] = { { 0 } };
	for (int b = 2; b < 11; ++b) {
		grid[b][3] = 1;
		grid[b][5] = 2;
		grid[b][4] = b & 1;
	}
	CHECK(layer_street_span(grid[0], 13) == 9, "streets: missed alternating links");
	grid[6][5] = 0;
	CHECK(!layer_street_span(grid[0], 13), "streets: counted across a gap");
	memset(grid, 1, sizeof grid);
	CHECK(!layer_street_span(grid[0], 13), "streets: a solid room counted");

	uint32_t saved = run.seed;
	int x = WIN_C - 5;
	for (int sig = SIG_FIELD; sig <= SIG_LAGOON; ++sig) {
		memset(&layer, 0, sizeof layer);
		CHECK(sig_streets(sig, x, x, 11, 11, 6) < 0 && !layer.nrooms, "streets: too narrow");
		CHECK(sig_streets(sig, x, x, 11, 11, 9) == 0 && layer.sig_room == 0, "streets: missing field");
		PlateProfile p;
		layer_measure_plates(&p, layer.cell[0], MAP_W);
		CHECK(p.plates == (sig == SIG_FIELD ? 2 : 4), "streets: incomplete squares");
		uint8_t seen[MAP_H][MAP_W];
		int reached = reachable_cells(layer.rooms[0].ax, layer.rooms[0].ay, seen);
		CHECK(reached == 68, "streets: %d panels reachable", reached);
	}
	run.seed = saved;
}

/* A bridge can arrive between crossings on either side, or run down a
 * whole column of holes (#1167). Both mouths must still reach the grid. */
static void test_street_entrances(void) {
	uint32_t saved = rng_state();
	for (int side = 0; side < 2; ++side) {
		memset(&layer, 0, sizeof layer);
		int lo = WIN_C - 4, dx = side ? 1 : -1;
		CHECK(sig_streets(SIG_FIELD, lo, lo, 9, 10, 9) == 0, "streets: missing grid");
		int edge = WIN_C + dx * 4, y = layer.street_y, step = layer.street_step;
		int from = edge + dx * 3, end = y + 6 * step;
		bridge_l(from, y + 3 * step, edge, y, true);
		bridge_l(WIN_C, end, WIN_C, y, false);
		street_open();
		uint8_t seen[MAP_H][MAP_W];
		reachable_cells(from, y + 3 * step, seen);
		CHECK(seen[end][WIN_C] && seen[y][WIN_C], "streets: disconnected bridge");
		for (int j = 1; j < 6; j += 2)
			for (int i = 0; i < 9; i += 2)
				CHECK(!floor_at(lo + i, y + j * step), "streets: opening filled at %d,%d", i, j);
	}
	rng_restore(saved);
}

static void test_street_layouts(void) {
	uint32_t saved = run.seed;
	LayerKit town = flat;
	town.one_wide = true;
	town.nleads = 2;
	town.plates[0] = (PlateProfile){ .centres = 2, .plates = 2, .runs = { 1, 1, 1 }, .street = 9 };
	town.plates[1] = (PlateProfile){ .centres = 2, .plates = 2, .street = 9 };
	for (int l = LAYOUT_ROUTE; l <= LAYOUT_FIELD; ++l) {
		layout_forced = l;
		int kept = 0;
		for (uint32_t s = 1; s <= 24; ++s) {
			uint32_t seed = s * 7919u;
			int depth = 2 + (int)(s % 3);
			run.seed = s;
			layer_generate(seed, depth, BIOME_SEASIDE, LAYER_NORMAL, &town);
			kept += layer.layout == l && layer.sig_room >= 0 && layer.streets;
			CHECK(!layer.waterfront, "Town %u: Seaside replaced the streets", seed);
			CHECK(!layer.boss_layer || layer.arena >= 0, "streets %d seed %u: missing arena", l, seed);
			uint8_t cells[MAP_H][MAP_W], seen[MAP_H][MAP_W];
			memcpy(cells, layer.cell, sizeof cells);
			gaps_bridge(true);
			reachable_cells((int)layer.obj[0].x, (int)layer.obj[0].y, seen);
			gaps_bridge(false);
			for (int i = 0; i < layer.nobj; ++i)
				if (layer.obj[i].type == OBJ_SHOP)
					CHECK(seen[(int)layer.obj[i].y][(int)layer.obj[i].x], "streets %d seed %u: dealer cut off", l, seed);
			CHECK(seen[layer.rooms[layer.exit_room].ay][layer.rooms[layer.exit_room].ax], "streets %d seed %u: exit cut off", l, seed);
			layer_generate(seed, depth, BIOME_SEASIDE, LAYER_NORMAL, &town);
			CHECK(!memcmp(cells, layer.cell, sizeof cells), "streets %d seed %u: different on reload", l, seed);
		}
		CHECK(kept > 12, "streets: layout %d kept on just %d seeds", l, kept);
	}
	layout_forced = -1;
	run.seed = saved;
}

/* Both Seaside layouts start with one continuous platform and two
 * small landings. Count them before the way widens and islands and
 * the guardian's arena are added (docs/world/level-design/method.md). */
static void seaside_floor(int layout, uint32_t seed) {
	memset(&layer, 0, sizeof layer);
	layer.waterfront = true;
	rng_seed(seed);
	int sig = seed & 1 ? SIG_FIELD : SIG_LAGOON;
	layout_build(layout, BIOME_SEASIDE, (int)(seed % 3), sig, NULL);
	CHECK(layer.sig_room >= 0, "Seaside %d seed %u: field missing", layout, seed);
	if (layer.sig_room < 0) return;
	const Room *field = &layer.rooms[layer.sig_room];
	uint8_t seen[MAP_H][MAP_W];
	int all = reachable_cells(field->ax, field->ay, seen), pool = 0, narrow = 0;
	for (int y = field->y; y < field->y + field->h; ++y)
		for (int x = field->x; x < field->x + field->w; ++x) {
			if (walk_floor(x, y)) continue;
			++pool;
			CHECK(x >= field->x + 3 && x < field->x + field->w - 3 && y >= field->y + 3 && y < field->y + field->h - 3,
				"Seaside %d seed %u: pool too close to shore", layout, seed);
		}
	CHECK((pool > 0) == (sig == SIG_LAGOON), "Seaside %d seed %u: wrong pool", layout, seed);
	/* Removing a cell in no 2x2 leaves every 2x2 intact. */
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			if (!walk_floor(x, y)) continue;
			CHECK(seen[y][x], "Seaside %d seed %u: broken boardwalk at %d,%d", layout, seed, x, y);
			if (shape_wide(x, y)) continue;
			layer.cell[y][x] = C_VOID;
			++narrow;
		}
	int main_floor = reachable_cells(field->ax, field->ay, seen), pads = 0;
	for (int i = 0; i < layer.nrooms; ++i) {
		const Room *r = &layer.rooms[i];
		if (r->kind != ROOM_PAD) continue;
		++pads;
		CHECK(!seen[r->ay][r->ax], "Seaside %d seed %u: landing joined to field", layout, seed);
		for (int y = r->ay - 1; y <= r->ay + 1; ++y)
			for (int x = r->ax - 1; x <= r->ax + 1; ++x)
				CHECK(walk_floor(x, y), "Seaside %d seed %u: clipped landing", layout, seed);
	}
	CHECK(pads == 2 && main_floor + narrow + 18 == all && main_floor * 3 >= all * 2 && narrow >= 18,
		"Seaside %d seed %u: %d pads, %d of %d in field, %d narrow", layout, seed, pads, main_floor, all, narrow);
}

static void test_seaside(void) {
	uint32_t saved = run.seed;
	int boards = 0;
	LayerKit sea = { .counter_len = { 2, 2 }, .looks = 1u << LOOK_BBS | 1u << LOOK_SIGN };
	for (uint32_t s = 1; s <= 48; ++s) {
		run.seed = s;
		seaside_floor(LAYOUT_ROUTE, s);
		seaside_floor(LAYOUT_FIELD, s);
		layer_generate(s * 7919u, 1 + (int)(s % 18), BIOME_SEASIDE, LAYER_NORMAL, &sea);
		CHECK(layer.waterfront && layer.sig_room >= 0, "Seaside %u: missing waterfront", s);
		int n = 0;
		for (int i = 0; i < layer.nprops; ++i) n += layer.props[i].kind == PROP_SPRITE && layer.props[i].look == LOOK_BBS;
		CHECK(n <= 1, "Seaside %u: %d boards", s, n);
		boards += n;
	}
	CHECK(boards > 24, "Seaside: a board on %d of 48 waterfronts", boards);
	layer_generate(7919u, 2, BIOME_SEASIDE, LAYER_NORMAL, &kit);
	CHECK(!layer.waterfront, "a stair kit got Seaside's flat waterfront");
	run.seed = saved;
}

/* Branches and circuit gaps can move. A small Oran ladder or
 * SciLab circuit still has a direct walk between its outer hubs. */
static bool crosses_hubs(int length) {
	for (int i = 0; i < layer.nrooms; ++i)
		for (int j = i + 1; j < layer.nrooms; ++j) {
			const Room *a = &layer.rooms[i], *b = &layer.rooms[j];
			int dx = b->ax - a->ax, dy = b->ay - a->ay;
			if ((dx && dy) || abs(dx) + abs(dy) != length) continue;
			int k = 0;
			while (k <= length && floor_at(a->ax + k * (dx / length), a->ay + k * (dy / length))) ++k;
			if (k > length) return true;
		}
	return false;
}

static void test_hub_crossings(void) {
	for (int ring = 0; ring < 2; ++ring) {
		PlateProfile p = { .centres = 1, .plates = 1, .runs = { 25, 11, 1 }, .rings = ring ? 3 : 0, .spokes = 0x7FD };
		for (uint32_t seed = 1; seed <= 48; ++seed) {
			memset(&layer, 0, sizeof layer);
			layer.arrive_side = seed % SIDE_COUNT;
			rng_seed(seed);
			layout_build(ring ? LAYOUT_HUB : LAYOUT_LADDER, ring ? BIOME_SKY : BIOME_GREEN, 0, SIG_NONE, &p);
			CHECK(crosses_hubs(ring ? 20 : 23), "hub crossing %d seed %u: through walk lost", ring, seed);
			CHECK(layer.nrooms == 6, "hub crossing %d seed %u: %d hubs", ring, seed, layer.nrooms);
		}
	}
}

/* The three nested paths can put their gaps in different places.
 * Read them back from the actual layout, then break the innermost. */
static void test_hub_rings(void) {
	PlateProfile p = { .centres = 1, .plates = 1, .rings = 3, .spokes = 0x7FD, .runs = { 1 } }, measured;
	for (uint32_t seed = 1; seed <= 12; ++seed) {
		memset(&layer, 0, sizeof layer);
		rng_seed(seed);
		layout_build(LAYOUT_HUB, BIOME_SKY, 1, SIG_NONE, &p);
		layer_measure_plates(&measured, layer.cell[0], MAP_W);
		CHECK(measured.rings == 3 && measured.plates >= 5, "hub %u: three rings and five whole platforms", seed);
		CHECK(measured.spokes == 0x7FD || measured.spokes == 0xBFE || measured.spokes == 0xDF7 ||
			measured.spokes == 0xEFB, "hub %u: spokes must turn together (%x)", seed, measured.spokes);
		layer.cell[WIN_C][WIN_C + 3] = 0;
		layer_measure_plates(&measured, layer.cell[0], MAP_W);
		CHECK(!measured.rings, "hub %u: missing crossing still counted", seed);
		memset(&layer, 0, sizeof layer);
		rng_seed(seed);
		layout_build(LAYOUT_HUB, BIOME_SKY, 0, SIG_NONE, &p);
		layer_measure_plates(&measured, layer.cell[0], MAP_W);
		CHECK(measured.rings == 2 && measured.plates >= 5, "hub %u: compact layout lost its inner paths", seed);
	}
}

/* The open group, as one room with three or four complete plates.
 * An eleven-wide group continues the row and its legs. */
static void test_plate_slab(void) {
	uint8_t seen[MAP_H][MAP_W];
	for (int side = 7; side <= 11; side += 4)
		for (int linked = 0; linked <= 1; ++linked) {
			memset(&layer, 0, sizeof layer);
			int x = WIN_C - side / 2, n = 1 + (side - 3) / 4 * (2 + linked);
			int r = sig_plate_slab(x, x, side, linked);
			CHECK(r == 0 && layer.sig_room == r && layer.nrooms == 1, "plate group: one signature room");
			PlateProfile p;
			layer_measure_plates(&p, layer.cell[0], MAP_W);
			CHECK(p.plates == n && p.runs[0] == 2 * (n - 1), "plate group: %d corners and centred links", n);
			CHECK(reachable_cells(layer.rooms[0].ax, layer.rooms[0].ay, seen) == 10 * n - 1, "plate group: unreachable corner");
		}
}

static void test_plate_ring(void) {
	uint32_t saved_seed = run.seed;
	for (int side = 7; side <= 11; side += 4) {
		memset(&layer, 0, sizeof layer);
		int x = WIN_C - side / 2;
		int r = sig_plate_ring(x, x, side);
		CHECK(r == 0 && layer.sig_room == 0 && layer.nrooms == 1 + (side == 11), "ring %d: rooms", side);
		PlateProfile p;
		layer_measure_plates(&p, layer.cell[0], MAP_W);
		CHECK(p.plates == (side == 7 ? 4 : 9) && p.runs[0] == (side == 7 ? 8 : 18), "ring %d: plates and centred links", side);
		uint8_t keep[MAP_H][MAP_W] = { { 0 } }, pads[MAP_H][MAP_W] = { { 0 } };
		int reach = reachable_cells(layer.rooms[0].ax, layer.rooms[0].ay, keep);
		CHECK(reach == (side == 7 ? 40 : 90), "ring %d: %d panels reachable from anchor", side, reach);
		memset(keep, 0, sizeof keep);
		layer_keep_plates(keep, pads);
		CHECK(keep[x][x] && keep[x + 1][x + 3] && keep[x - 1][x] && !keep[x - 1][x - 1], "ring %d: rim and links", side);
		CHECK(pads[x][x] && pads[x + 2][x + 2] && !pads[x + 1][x + 3], "ring %d: only the plate is a pad", side);
	}
	run.seed = saved_seed;
}

/* Alternate two leads, one with no plates. Each must give exactly the
 * layer it gives alone, the missing profile the old layout. */
static void test_plate_layouts(void) {
	uint32_t saved_seed = run.seed;
	LayerKit both = flat, one = flat;
	both.nleads = 2;
	both.plates[1] = (PlateProfile){ .centres = 1, .plates = 1, .runs = { 1 } };
	one.nleads = 1;
	one.plates[0] = both.plates[1];
	for (int l = LAYOUT_ROUTE; l <= LAYOUT_WEB; ++l) {
		if (l == LAYOUT_FIELD) continue;
		int biome = l == LAYOUT_HUB ? BIOME_SKY : l < LAYOUT_SLABS ? BIOME_GREEN : BIOME_GRAVEYARD;
		one.hub_rooms = both.hub_rooms = l < LAYOUT_SLABS;
		LayerKit blank = flat;
		blank.hub_rooms = one.hub_rooms;
		layout_forced = l;
		int changed = 0, old = 0, learned = 0;
		for (uint32_t s = 1; s <= 40; ++s) {
			uint32_t seed = s * 7919u;
			int depth = 2 + (int)(s % 3);
			run.seed = s;
			layer_generate(seed, depth, biome, LAYER_NORMAL, &both);
			uint8_t cells[MAP_H][MAP_W], seen[MAP_H][MAP_W];
			memcpy(cells, layer.cell, sizeof cells);
			CHECK(!layer.boss_layer || layer.arena >= 0, "plates %d seed %u: missing arena", l, seed);
			gaps_bridge(true);
			int reach = reachable_cells((int)layer.obj[0].x, (int)layer.obj[0].y, seen);
			gaps_bridge(false);
			CHECK(reach && seen[layer.rooms[layer.exit_room].ay][layer.rooms[layer.exit_room].ax], "plates %d seed %u: exit cut off", l, seed);
			layer_generate(seed, depth, biome, LAYER_NORMAL, seed % 2 ? &one : &blank);
			CHECK(!memcmp(cells, layer.cell, sizeof cells), "plates %d seed %u: wrong lead", l, seed);
			if (!(seed % 2)) continue;
			PlateProfile p;
			layer_measure_plates(&p, cells[0], MAP_W);
			learned += p.plates;
			layer_generate(seed, depth, biome, LAYER_NORMAL, &blank);
			layer_measure_plates(&p, layer.cell[0], MAP_W);
			old += p.plates;
			changed += memcmp(cells, layer.cell, sizeof cells) != 0;
		}
		CHECK(changed && learned > old, "plates: layout %d, %d whole squares against %d", l, learned, old);
	}
	layout_forced = -1;
	run.seed = saved_seed;
}

/* A link between the centre panels of two pads, with a single
 * walkable panel in the gap. A strip widened for the way doesn't count. */
static bool linked_pads(void) {
	for (int i = 0; i < layer.nrooms; ++i) {
		const Room *a = &layer.rooms[i];
		if (a->kind != ROOM_PAD) continue;
		for (int j = i + 1; j < layer.nrooms; ++j) {
			const Room *b = &layer.rooms[j];
			if (b->kind != ROOM_PAD) continue;
			int dx = b->ax - a->ax, dy = b->ay - a->ay;
			if ((dx && dy) || abs(dx + dy) != 4) continue;
			int x = a->ax + dx / 2, y = a->ay + dy / 2;
			if (walk_floor(x, y) && !walk_floor(x + dy / 4, y + dx / 4) && !walk_floor(x - dy / 4, y - dx / 4)) return true;
		}
	}
	return false;
}

/* Every layout an area draws builds as planned: one that never fits the
 * window falls back to another every time, and its share of the area is
 * silently lost. */
static void test_layouts_build(void) {
	for (int b = 0; b < BIOME_COUNT; ++b)
		for (int l = 0; l < LAYOUT_COUNT; ++l) {
			if (!layout_weight(b, l)) continue;
			int ok = 0, pairs = 0;
			for (uint32_t seed = 1; seed <= 40; ++seed) {
				layout_forced = l;
				layer_generate(seed * 7919u, 2 + (int)(seed % 7), b, LAYER_NORMAL, &kit);
				ok += layer.layout == l;
				if (b == BIOME_ROBOT_COMP && layer.layout == l && linked_pads()) ++pairs;
			}
			layout_forced = -1;
			if (b == BIOME_ROBOT_COMP) CHECK(pairs > 0, "Robot Control lost its single-panel links in %s", layout_names[l]);
			CHECK(ok >= 32, "area %d builds %s on %d of 40 seeds", b, layout_names[l], ok);
		}
}

/* An area's looks as its maps give them (src/core/rom.c): a layer's
 * landmark is the set its area's looks name. */
static LayerKit area_kit(int b) {
	LayerKit k = kit;
	static const unsigned looks[BIOME_COUNT] = {
		[BIOME_CENTRAL] = 1u << LOOK_TREE | 1u << LOOK_SIGN, [BIOME_SEASIDE] = 1u << LOOK_BBS | 1u << LOOK_SIGN,
		[BIOME_SKY] = 1u << LOOK_TREE | 1u << LOOK_SIGN, [BIOME_GREEN] = 1u << LOOK_TREE | 1u << LOOK_GIANT_TREE | 1u << LOOK_SIGN,
		[BIOME_GRAVEYARD] = 1u << LOOK_MONUMENT | 1u << LOOK_GRAVE, [BIOME_UNDERNET] = 1u << LOOK_STATUE | 1u << LOOK_BRAZIER,
		[BIOME_SECRET] = 1u << LOOK_STATUE | 1u << LOOK_BRAZIER,
	};
	k.looks = looks[b];
	/* No Seaside map supplies stairs (docs/world/level-design/heights.md). */
	if (b == BIOME_SEASIDE) { k.stair_dirs = 0; k.rise = 0; }
	return k;
}

/* Whether a sprite prop stands in room r's box or two panels round it. */
static bool room_has_prop(int r) {
	const Room *m = &layer.rooms[r];
	for (int i = 0; i < layer.nprops; ++i) {
		const NetProp *p = &layer.props[i];
		if (p->kind == PROP_SPRITE && p->x >= m->x - 2 && p->x < m->x + m->w + 2 && p->y >= m->y - 2 && p->y < m->y + m->h + 2) return true;
	}
	return false;
}

/* The floor in room r's box, and whether the way runs through it. */
static int room_floor(int r, bool *way) {
	const Room *m = &layer.rooms[r];
	int n = 0;
	*way = false;
	for (int y = m->y; y < m->y + m->h; ++y)
		for (int x = m->x; x < m->x + m->w; ++x) {
			n += layer.cell[y][x] != C_VOID;
			*way |= layer_on_way(x, y);
		}
	return n;
}

/* Identity (docs/world/level-design/identity.md, issue #98): each of a run's layers is
 * built round its signature, the room with the most floor, the way through
 * it; never two layers in a row in one layout and one signature both, where
 * the area has another of either, nor an act's first and third where it
 * has three such pairs, and an act opening in another layout than the act
 * before closed in, where its area has two; the area's
 * landmark at the signature that holds it (the giant tree at a grove, the
 * statue at a court, the monument, Central's and Sky's avenues). */
static void test_identity(void) {
	Run kept = run;
	int layers = 0, sigs = 0, through = 0, most = 0, twins = 0, bounds = 0, same_open = 0, holders = 0, held = 0, acts = 0, act_twins = 0;
	for (uint32_t r = 1; r <= 40; ++r) {
		memset(&run, 0, sizeof run);
		run.seed = r * 2654435761u + 99u;
		for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 5);
		/* (every area in turn, six to a run) */
		for (int a = 0; a < 6; ++a) run.biome_order[a] = (uint8_t)((r * 6 + (uint32_t)a) % BIOME_COUNT);
		int prev_layout = -1, prev_sig = -1, open_layout = -1, open_sig = -1;
		for (int d = 1; d <= 18; ++d) {
			int b = biome_for_depth(d);
			LayerKit k = area_kit(b);
			layer_generate(run.seed ^ (uint32_t)(d * 2654435761u), d, b, LAYER_NORMAL, &k);
			++layers;
			int layouts = 0;
			for (int l = 0; l < LAYOUT_COUNT; ++l) layouts += layout_weight(b, l) > 0;
			if (layer.sig_room >= 0) {
				++sigs;
				bool way, other_way;
				int floor = room_floor(layer.sig_room, &way), top = 0;
				for (int i = 0; i < layer.nrooms; ++i)
					if (i != layer.sig_room) { int f = room_floor(i, &other_way); top = f > top ? f : top; }
				through += way;
				most += floor >= top;
				bool takes = b == BIOME_CENTRAL || b == BIOME_SKY || b == BIOME_GRAVEYARD || (b == BIOME_GREEN && layer.sig == SIG_GROVE) ||
					((b == BIOME_UNDERNET || b == BIOME_SECRET) && layer.sig == SIG_COURT);
				holders += takes;
				held += takes && room_has_prop(layer.sig_room);
			}
			twins += layer.layout == prev_layout && layer.sig == prev_sig && (layouts > 1 || sig_pool_size(b) > 1);
			if (layer_in_act(d) == 0 && d > 1 && layouts > 1) { ++bounds; same_open += layer.layout == prev_layout; }
			if (layer_in_act(d) == 0) { open_layout = layer.layout; open_sig = layer.sig; }
			if (layer_in_act(d) == 2 && layouts * sig_pool_size(b) >= 3) { ++acts; act_twins += layer.layout == open_layout && layer.sig == open_sig; }
			prev_layout = layer.layout;
			prev_sig = layer.sig;
		}
	}
	CHECK(sigs * 100 >= layers * 97, "a signature on %d of %d layers", sigs, layers);
	CHECK(through * 100 >= sigs * 90, "the way through the signature on %d of %d layers", through, sigs);
	CHECK(most * 100 >= sigs * 95, "the signature the most floor of the layer's rooms on %d of %d", most, sigs);
	CHECK(twins * 100 <= layers, "%d of %d layers in the layout and signature of the one before", twins, layers);
	CHECK(act_twins * 20 <= acts, "%d of %d acts close in their first layer's layout and signature", act_twins, acts);
	CHECK(same_open * 20 <= bounds, "%d of %d acts open in the layout the act before closed in", same_open, bounds);
	CHECK(held * 100 >= holders * 85, "the landmark at the signature on %d of %d layers", held, holders);
	printf("  identity: a signature on %d of %d layers, the way through it on %d, the most floor on %d; %d twins in a row, %d of %d acts closing as they opened; "
		"%d of %d acts open as the last closed; the landmark at %d of %d\n", sigs, layers, through, most, twins, act_twins, acts, same_open, bounds, held, holders);
	run = kept;
}

/* Which side of the layer's floor on the screen MegaMan arrives at (SIDE_*,
 * SIDE_COUNT for the middle: none within a quarter of the box), and whether
 * the way he faces points into the layer, towards its middle (a unit of
 * x - y 16 pixels across, of x + y 8 down), as src/dev/navstudy.c classes
 * BN6's own maps' arrivals. */
static int arrival_side(bool *into) {
	static const int fu[8] = { 0, 1, 2, 1, 0, -1, -2, -1 }, fv[8] = { -2, -1, 0, 1, 2, 1, 0, -1 };
	double u0 = 1e9, u1 = -1e9, v0 = 1e9, v1 = -1e9;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			if (layer.cell[y][x] != C_VOID) {
				u0 = fmin(u0, x - y); u1 = fmax(u1, x - y);
				v0 = fmin(v0, x + y); v1 = fmax(v1, x + y);
			}
	double u = layer.obj[0].x - layer.obj[0].y, v = layer.obj[0].x + layer.obj[0].y;
	double d[4] = { (v - v0) / (v1 - v0), (v1 - v) / (v1 - v0), (u - u0) / (u1 - u0), (u1 - u) / (u1 - u0) };
	int side = 0, f = layer.arrive_face & 7;
	for (int k = 1; k < 4; ++k) if (d[k] < d[side]) side = k;
	*into = 4 * fu[f] * ((u0 + u1) / 2 - u) + fv[f] * ((v0 + v1) / 2 - v) > 0;
	return d[side] > 0.25 ? SIDE_COUNT : side;
}

/* Arrivals (docs/world/level-design/arrivals.md, issue #106): over the runs of
 * test_identity, MegaMan arrives at every side of the screen (BN6's own maps
 * at each about as often), facing along one of the world's axes into the
 * layer; an act's three layers at three sides, and the act after it not
 * opening at the side it closed at; and so no act repeats a layer, its
 * layout, signature and side, though its area has one layout and one
 * signature (the Aquarium's, Mr. Weather's). */
static void test_arrivals(void) {
	Run kept = run;
	int layers = 0, sides[SIDE_COUNT + 1] = { 0 }, axes = 0, into_n = 0, act_repeats = 0, bound_repeats = 0, acts = 0, act_twins = 0;
	for (uint32_t r = 1; r <= 40; ++r) {
		memset(&run, 0, sizeof run);
		run.seed = r * 2654435761u + 99u;
		for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 5);
		for (int a = 0; a < 6; ++a) run.biome_order[a] = (uint8_t)((r * 6 + (uint32_t)a) % BIOME_COUNT);
		int act[3][3] = { { 0 } }, prev_side = -1;
		for (int d = 1; d <= 18; ++d) {
			int b = biome_for_depth(d), k = layer_in_act(d);
			LayerKit kt = area_kit(b);
			layer_generate(run.seed ^ (uint32_t)(d * 2654435761u), d, b, LAYER_NORMAL, &kt);
			++layers;
			bool into;
			++sides[arrival_side(&into)];
			into_n += into;
			axes += layer.arrive_face % 2 == 1;
			if (k == 0 && d > 1) bound_repeats += layer.arrive_side == prev_side;
			act[k][0] = layer.layout; act[k][1] = layer.sig; act[k][2] = layer.arrive_side;
			for (int j = 0; j < k; ++j) {
				act_repeats += act[j][2] == act[k][2];
				act_twins += act[j][0] == act[k][0] && act[j][1] == act[k][1] && act[j][2] == act[k][2];
			}
			acts += k == 2;
			prev_side = layer.arrive_side;
		}
	}
	for (int s = 0; s < SIDE_COUNT; ++s) CHECK(sides[s] * 100 >= layers * 12, "arrivals at side %d on %d of %d layers", s, sides[s], layers);
	CHECK(sides[SIDE_TOP] * 100 <= layers * 45, "arrivals at the top on %d of %d layers", sides[SIDE_TOP], layers);
	CHECK(axes == layers, "MegaMan facing along a world axis on %d of %d layers", axes, layers);
	CHECK(into_n * 100 >= layers * 90, "MegaMan facing into the layer on %d of %d", into_n, layers);
	CHECK(act_repeats == 0, "%d of an act's layers arrive at a side another of its layers did", act_repeats);
	CHECK(bound_repeats == 0, "%d acts open at the side the act before closed at", bound_repeats);
	CHECK(act_twins == 0, "%d of %d acts repeat a layer: its layout, signature and side", act_twins, acts);
	printf("  arrivals: top %d, bottom %d, left %d, right %d, the middle %d of %d layers; facing into the layer on %d; %d acts repeating a layer\n",
		sides[SIDE_TOP], sides[SIDE_BOTTOM], sides[SIDE_LEFT], sides[SIDE_RIGHT], sides[SIDE_COUNT], layers, into_n, act_twins);
	run = kept;
}

/* The touch controls: on the screen, clear of the picture and of each
 * other where there is room, thumb sized, and what a finger holds. */
static bool boxes_meet(const TouchBox *a, const TouchBox *b) {
	return fabsf(a->cx - b->cx) * 2 < a->w + b->w && fabsf(a->cy - b->cy) * 2 < a->h + b->h;
}

static bool round_control(int c) { return c == TOUCH_DPAD || c == TOUCH_A || c == TOUCH_B; }

/* Laid out as platform.c does, the controls shown: sw x sh pixels at dpi. */
static void touch_screen_for(int sw, int sh, float dpi, TouchScreen *s) {
	int sx = sw / 240, sy = sh / 160, scale = sx < sy ? sx : sy;
	float dp = dpi / 160;
	scale = touch_fit_scale(sw, sh, dp, scale < 1 ? 1 : scale);
	float fill = touch_upright_fill(sw, sh, dp, scale), k = fill > 0 ? fill : (float)scale;
	int w = fill > 0 ? (int)(sw / fill) : sw / scale, h = fill > 0 ? (int)(sh / fill) : sh / scale;
	if (w < 240) w = 240;
	float ox = (sw - w * k) / 2, oy = (sh - h * k) / 2;
	int cx = (w - 240) / 2, cy = (h - 160) / 2, top = touch_picture_top(sw, sh, dp, k);
	int y = (int)((top - oy) / k + 0.999f);
	if (top >= 0 && y + 160 <= h) cy = y;
	TouchScreen t = { sw, sh, dp, (int)(ox + cx * k), (int)(oy + cy * k), (int)(240 * k), (int)(160 * k) };
	*s = t;
}

/* Upright, the picture fills a phone's width (the gap at its sides, in
 * pixels, `gap` at most), and the controls keep their size under it */
static void check_upright_fill(const char *what, int sw, int sh, float dpi, int gap) {
	TouchScreen s;
	touch_screen_for(sw, sh, dpi, &s);
	CHECK(sw - s.pw <= gap, "%s: the picture is %d wide of %d", what, s.pw, sw);
	int sx = sw / 240, sy = sh / 160, scale = touch_fit_scale(sw, sh, dpi / 160, sx < sy ? sx : sy);
	TouchScreen whole = s;
	whole.py = (int)(6.5f * 6.3f * dpi / 160);
	whole.pw = 240 * scale;
	whole.ph = 160 * scale;
	TouchPrefs p;
	touch_prefs_default(&p);
	TouchLayout a, b;
	touch_layout_for(&s, &p, &a);
	touch_layout_for(&whole, &p, &b);
	CHECK(a.box[TOUCH_DPAD].w >= b.box[TOUCH_DPAD].w - 0.5f, "%s: filling the width shrank the D-pad from %.0f to %.0f", what,
		b.box[TOUCH_DPAD].w, a.box[TOUCH_DPAD].w);
}

static void check_touch(const char *what, int sw, int sh, float dpi, int shape) {
	TouchScreen s;
	touch_screen_for(sw, sh, dpi, &s);
	TouchPrefs p;
	touch_prefs_default(&p);
	TouchLayout t;
	touch_layout_for(&s, &p, &t);
	static const char *const shapes[] = { "under", "beside", "over" };
	CHECK(t.shape == shape, "%s: the touch controls stand %s the picture, not %s (a %dx%d picture)", what, shapes[t.shape], shapes[shape], s.pw, s.ph);
	TouchBox pic = { s.px + s.pw / 2.f, s.py + s.ph / 2.f, (float)s.pw, (float)s.ph };
	float mm = s.dp * 6.3f;
	for (int c = 0; c < TOUCH_CONTROLS; ++c) {
		const TouchBox *b = &t.box[c];
		CHECK(b->cx - b->w / 2 >= -0.5f && b->cy - b->h / 2 >= -0.5f && b->cx + b->w / 2 <= sw + 0.5f && b->cy + b->h / 2 <= sh + 0.5f,
			"%s: control %d leaves the screen", what, c);
		CHECK(shape == TOUCH_OVER || !boxes_meet(b, &pic), "%s: control %d covers the picture", what, c);
		for (int d = c + 1; d < TOUCH_CONTROLS; ++d) {
			const TouchBox *e = &t.box[d];
			float dx = b->cx - e->cx, dy = b->cy - e->cy, rr = b->w / 2 + e->w / 2;
			CHECK(round_control(c) && round_control(d) ? dx * dx + dy * dy > rr * rr : !boxes_meet(b, e), "%s: controls %d and %d overlap", what, c, d);
		}
	}
	/* thumb sized, in millimetres: a D-pad of 20 at least, A and B of 9 */
	const TouchBox *dp = &t.box[TOUCH_DPAD];
	float r = dp->w / 2, cx = dp->cx, cy = dp->cy;
	CHECK(dp->w / mm >= 19.8f, "%s: a D-pad of %.1f mm is small for a thumb", what, dp->w / mm);
	CHECK(t.box[TOUCH_A].w / mm >= 9 && t.box[TOUCH_B].w / mm >= 9, "%s: A of %.1f mm is small for a thumb", what, t.box[TOUCH_A].w / mm);
	CHECK(dp->w / mm <= 30.5f && t.box[TOUCH_A].w / mm <= 14.5f, "%s: a D-pad of %.1f mm is past its size", what, dp->w / mm);
	/* each control's middle is its own */
	for (int c = 0; c < TOUCH_CONTROLS; ++c)
		CHECK(touch_control_at(&t, t.box[c].cx, t.box[c].cy, -1) == c, "%s: control %d's middle does not reach it", what, c);
	/* the D-pad: nothing in its middle, eight ways of 45 degrees (BN6's
	 * walkways run along the diagonals), four of 90 off the map */
	CHECK(touch_dpad_steer(&t, cx, cy, 0, false) == 0, "%s: the D-pad's middle holds a direction", what);
	CHECK(touch_dpad_steer(&t, cx + r * 0.75f, cy + 1, 0, false) == BTN_RIGHT, "%s: right of the middle is not RIGHT", what);
	CHECK(touch_dpad_steer(&t, cx - 2, cy - r * 0.75f, 0, false) == BTN_UP, "%s: above the middle is not UP", what);
	CHECK(touch_dpad_steer(&t, cx + r / 2, cy + r / 2, 0, false) == (BTN_RIGHT | BTN_DOWN), "%s: the diagonal is not RIGHT+DOWN", what);
	CHECK(touch_dpad_steer(&t, cx + r * 0.866f, cy - r / 2, 0, false) == (BTN_RIGHT | BTN_UP), "%s: 30 degrees up is not RIGHT+UP", what);
	CHECK(touch_dpad_steer(&t, cx + r * 0.94f, cy - r * 0.342f, 0, false) == BTN_RIGHT, "%s: 20 degrees up is not RIGHT", what);
	CHECK(touch_dpad_steer(&t, cx + r * 0.866f, cy - r / 2, 0, true) == BTN_RIGHT, "%s: four ways, 30 degrees up is not RIGHT", what);
	CHECK(touch_dpad_steer(&t, cx + r / 2, cy - r * 0.866f, 0, true) == BTN_UP, "%s: four ways, 60 degrees up is not UP", what);
	CHECK(touch_dpad_steer(&t, cx + r / 2 + 2, cy + r / 2, 0, true) != (BTN_RIGHT | BTN_DOWN), "%s: four ways gave a diagonal", what);
	/* a direction held stays 8 degrees past its edge, and a thumb rolling
	 * back toward the middle keeps it until the middle */
	CHECK(touch_dpad_steer(&t, cx + r * sinf(0.52f), cy - r * cosf(0.52f), BTN_UP, false) == BTN_UP, "%s: UP lost 30 degrees off it", what);
	CHECK(touch_dpad_steer(&t, cx + r * sinf(0.62f), cy - r * cosf(0.62f), BTN_UP, false) == (BTN_UP | BTN_RIGHT), "%s: UP kept 35 degrees off it", what);
	CHECK(touch_dpad_steer(&t, cx, cy - r * 0.16f, BTN_UP, false) == BTN_UP, "%s: UP lost a sixth out", what);
	CHECK(touch_dpad_steer(&t, cx, cy - r * 0.16f, 0, false) == 0, "%s: a sixth out from the middle steers", what);
	CHECK(touch_dpad_steer(&t, cx, cy + r * 0.1f, BTN_UP, false) == 0, "%s: the middle holds a direction", what);
	CHECK(touch_dpad_steer(&t, cx - 3 * r, cy, BTN_LEFT, false) == BTN_LEFT, "%s: a thumb slid off the D-pad lost it", what);
	/* A and B reach past their art, the one held further; between them, the nearer */
	const TouchBox *a = &t.box[TOUCH_A], *b = &t.box[TOUCH_B];
	CHECK(touch_control_at(&t, a->cx + a->w / 2 * 1.25f, a->cy, -1) == TOUCH_A, "%s: a finger just off A misses it", what);
	CHECK(touch_control_at(&t, a->cx + a->w / 2 * 1.5f, a->cy, TOUCH_A) == TOUCH_A, "%s: A held lets go of a wobbling thumb", what);
	CHECK(touch_control_at(&t, a->cx + (b->cx - a->cx) * 0.4f, a->cy + (b->cy - a->cy) * 0.4f, TOUCH_B) == TOUCH_A,
		"%s: nearer A, a thumb from B does not reach A", what);
}

/* No control on the capsule at rest (src/director/capsule.h) nor where a
 * finger lands beside it, in either hand, small touch handhelds' screens
 * too, where the controls stand over the picture */
static void check_capsule_clear(int sw, int sh, float dpi, bool left) {
	TouchScreen s;
	touch_screen_for(sw, sh, dpi, &s);
	TouchPrefs p;
	touch_prefs_default(&p);
	p.left_handed = left;
	TouchLayout t;
	touch_layout_for(&s, &p, &t);
	float px = (float)s.pw / 240;
	TouchBox capsule = { s.px + s.pw / 2.f, (float)s.py + 12 * px, 44 * px, 24 * px };
	for (int c = 0; c < TOUCH_CONTROLS; ++c) {
		CHECK(!boxes_meet(&t.box[c], &capsule), "%dx%d%s: touch control %d covers the capsule", sw, sh, left ? ", left-handed" : "", c);
		if (c != TOUCH_MENU) CHECK(!boxes_meet(&t.box[c], &t.box[TOUCH_MENU]), "%dx%d%s: MENU overlaps touch control %d", sw, sh, left ? ", left-handed" : "", c);
	}
}

static void test_touch(void) {
	static const int screens[][3] = {
		{ 640, 480, 230 }, { 720, 480, 230 }, { 960, 640, 330 }, { 720, 720, 290 }, { 960, 720, 320 }, { 1280, 960, 330 }, { 960, 540, 230 }, { 1000, 1000, 320 },
		{ 1024, 768, 160 }, { 1620, 1080, 380 }, { 1280, 720, 300 }, { 1080, 2400, 420 }, { 2400, 1080, 420 }, { 1536, 2048, 320 },
	};
	for (size_t i = 0; i < sizeof screens / sizeof *screens; ++i)
		for (int left = 0; left < 2; ++left) check_capsule_clear(screens[i][0], screens[i][1], (float)screens[i][2], left);
	check_upright_fill("a phone upright (1080x2400)", 1080, 2400, 420, 0);
	check_upright_fill("an iPhone upright (1179x2556)", 1179, 2556, 460, 0);
	check_upright_fill("a phone upright (1344x2992)", 1344, 2992, 480, 0);
	check_upright_fill("a phone upright (1440x3200, 6x)", 1440, 3200, 560, 0);
	check_upright_fill("a phone upright (1220x2712, 5x of 5.08)", 1220, 2712, 440, 20);
	check_upright_fill("a 4:3 tablet upright (1536x2048)", 1536, 2048, 320, 0);
	check_upright_fill("a foldable open (1812x2176, 7x)", 1812, 2176, 420, 132);
	check_touch("a phone upright (1080x2400)", 1080, 2400, 420, TOUCH_BELOW);
	check_touch("a phone upright (1170x2532)", 1170, 2532, 480, TOUCH_BELOW);
	check_touch("a phone upright (720x1600)", 720, 1600, 280, TOUCH_BELOW);
	check_touch("a 16:9 phone upright (1080x1920)", 1080, 1920, 420, TOUCH_BELOW);
	check_touch("a phone's page upright (390x844)", 390, 844, 160, TOUCH_BELOW);
	check_touch("a phone on its side (2400x1080)", 2400, 1080, 420, TOUCH_SIDE);
	check_touch("a phone on its side (2532x1170)", 2532, 1170, 480, TOUCH_SIDE);
	check_touch("a phone on its side (1600x720)", 1600, 720, 280, TOUCH_SIDE);
	check_touch("a 16:9 phone on its side (1920x1080)", 1920, 1080, 420, TOUCH_SIDE);
	check_touch("a phone's page on its side (844x390)", 844, 390, 160, TOUCH_SIDE);
	check_touch("a 4:3 tablet (2048x1536)", 2048, 1536, 320, TOUCH_SIDE);
	check_touch("a 4:3 tablet upright (1536x2048)", 1536, 2048, 320, TOUCH_BELOW);
	check_touch("a 16:10 tablet (2560x1600)", 2560, 1600, 320, TOUCH_SIDE);
	check_touch("a 16:10 tablet upright (1600x2560)", 1600, 2560, 320, TOUCH_BELOW);
	check_touch("a Steam Deck (1280x800)", 1280, 800, 215, TOUCH_SIDE);
	check_touch("a Retroid Pocket (1334x750)", 1334, 750, 326, TOUCH_SIDE);
	check_touch("a square window (1000x1000)", 1000, 1000, 320, TOUCH_OVER);

	/* the player's arrangement (the editor, touch.ini): a control moved
	 * and sized lands where it was put, whole on the screen, the others as
	 * laid out; the file reads back as written */
	TouchScreen s;
	touch_screen_for(1080, 2400, 420, &s);
	TouchPrefs p;
	touch_prefs_default(&p);
	TouchLayout def, t;
	touch_layout_for(&s, &p, &def);
	p.place[TOUCH_BELOW][TOUCH_A] = (TouchPlace){ 500, 900, 150, 60, true };
	p.place[TOUCH_BELOW][TOUCH_START] = (TouchPlace){ 0, 0, 120, 0, false };
	p.place[TOUCH_BELOW][TOUCH_DPAD] = (TouchPlace){ 1000, 1000, 0, 0, true };
	p.place[TOUCH_SIDE][TOUCH_B] = (TouchPlace){ 10, 20, 60, 0, true };
	touch_layout_for(&s, &p, &t);
	const TouchBox *a = &t.box[TOUCH_A];
	CHECK(fabsf(a->cx - 540) <= 1 && fabsf(a->cy - 2160) <= 1, "A moved to (540, 2160) stands at (%.0f, %.0f)", a->cx, a->cy);
	CHECK(fabsf(a->w - def.box[TOUCH_A].w * 1.5f) <= 1, "A at 150%% is %.0f across, laid out %.0f", a->w, def.box[TOUCH_A].w);
	CHECK(fabsf(t.alpha[TOUCH_A] - 0.6f) < 0.01f && t.alpha[TOUCH_B] == 1, "A at 60%% opacity is at %.2f", t.alpha[TOUCH_A]);
	CHECK(touch_control_at(&t, a->cx, a->cy, -1) == TOUCH_A, "a finger on the moved A does not reach it");
	CHECK(fabsf(t.box[TOUCH_START].w - def.box[TOUCH_START].w * 1.2f) < 0.01f && t.box[TOUCH_START].cx == def.box[TOUCH_START].cx,
		"START sized, not moved, left its place or its size");
	const TouchBox *d = &t.box[TOUCH_DPAD];
	CHECK(fabsf(d->cx + d->w / 2 - 1080) < 0.5f && fabsf(d->cy + d->h / 2 - 2400) < 0.5f, "the D-pad put at the corner leaves the screen");
	CHECK(!memcmp(&t.box[TOUCH_B], &def.box[TOUCH_B], sizeof(TouchBox)), "B moved beside the picture moved under it");
	static char text[4096];
	p.size = 80;
	p.opacity = 70;
	p.haptics = false;
	p.left_handed = true;
	touch_prefs_format(&p, text, sizeof text);
	TouchPrefs back;
	touch_prefs_parse(text, &back);
	CHECK(!memcmp(&back, &p, sizeof p), "touch.ini reads back otherwise than written:\n%s", text);
	touch_prefs_parse("size = 999\nopacity = 5\nbelow a 2000 5 100 100\nside nothing 1 2 3 4\nover l - - 999 100\n", &back);
	CHECK(back.size == 100 && back.opacity == 100 && !back.place[TOUCH_BELOW][TOUCH_A].moved && !back.place[TOUCH_OVER][TOUCH_L].size,
		"touch.ini's bad values were taken");

	/* left-handed: the D-pad under the right thumb, A and B the left, apart */
	TouchPrefs left;
	touch_prefs_default(&left);
	left.left_handed = true;
	touch_layout_for(&s, &left, &t);
	CHECK(t.box[TOUCH_DPAD].cx > 540 && t.box[TOUCH_A].cx < 540 && t.box[TOUCH_B].cx < 540, "left-handed, the D-pad is not on the right");
	for (int c = 0; c < TOUCH_CONTROLS; ++c)
		for (int e = c + 1; e < TOUCH_CONTROLS; ++e)
			CHECK(!boxes_meet(&t.box[c], &t.box[e]) || (round_control(c) && round_control(e) &&
				hypotf(t.box[c].cx - t.box[e].cx, t.box[c].cy - t.box[e].cy) > (t.box[c].w + t.box[e].w) / 2),
				"left-handed, controls %d and %d overlap", c, e);
	/* their size: smaller anywhere; larger only where it fits (a phone's
	 * are as large as fit, a tablet's grow) */
	left.left_handed = false;
	left.size = 180;
	touch_layout_for(&s, &left, &t);
	CHECK(t.box[TOUCH_DPAD].w <= def.box[TOUCH_DPAD].w * 1.05f && t.size_max <= 105, "a phone's D-pad grew past what fits (%d%%)", t.size_max);
	left.size = 60;
	touch_layout_for(&s, &left, &t);
	CHECK(fabsf(t.box[TOUCH_DPAD].w - def.box[TOUCH_DPAD].w * 0.6f) < 1, "a phone's D-pad at 60%% is %.0f, laid out %.0f", t.box[TOUCH_DPAD].w, def.box[TOUCH_DPAD].w);
	touch_screen_for(1600, 2560, 320, &s);
	touch_layout_for(&s, &p, &def);
	left.size = 130;
	touch_layout_for(&s, &left, &t);
	touch_prefs_default(&left);
	touch_layout_for(&s, &left, &def);
	CHECK(t.size_max >= 130 && fabsf(t.box[TOUCH_A].w - def.box[TOUCH_A].w * 1.3f) < 1, "a tablet's A at 130%% did not grow (%d%% fits)", t.size_max);
}

/* An SDL mapping's fields (after its GUID and name) each an SDL name with
 * a joystick input: "a:b1", "lefty:a0~", "+leftx:h0.2" */
static bool mapping_fields_ok(const char *m, char *bad, size_t n) {
	const char *f = strchr(m, ',');
	for (f = f ? f + 1 : NULL; f && *f; ) {
		const char *end = strchr(f, ','), *colon = strchr(f, ':');
		if (!end || !colon || colon > end) { snprintf(bad, n, "%s", f); return false; }
		char key[24], val[16];
		snprintf(key, sizeof key, "%.*s", (int)(colon - f), f);
		snprintf(val, sizeof val, "%.*s", (int)(end - colon - 1), colon + 1);
		static const char *const axes[] = { "leftx", "lefty", "rightx", "righty", "lefttrigger", "righttrigger" };
		bool known = padmap_input(key) != PAD_NONE;
		for (size_t i = 0; i < sizeof axes / sizeof *axes; ++i) known |= !strcmp(key, axes[i]);
		if (!known || (val[0] != 'b' && val[0] != 'a' && val[0] != 'h')) { snprintf(bad, n, "%s:%s", key, val); return false; }
		f = end + 1;
	}
	return true;
}

/* The controllers' map (issue #37): the defaults, SDL's names both ways,
 * a binding's swap, the presets, pad.ini written and read back (and its
 * mistakes said), the labels, Android's Joy-Con mappings. */
/* The controller's feel (feel.h): the beats a frame's change raises, their
 * mix by Options' strength, the words, a DualSense's trigger bytes */
static void test_feel(void) {
	FeelGame was = { .fight = true, .hp = 200, .max_hp = 200, .viruses = 3 }, now = was;
	FeelBeat b[FEEL_BEATS_MOST];
	CHECK(feel_beats(&was, &now, b) == 0, "a still frame raised a beat");
	/* a hit by its damage: a scratch soft, a quarter of his HP and more full */
	now.hp = 195;
	CHECK(feel_beats(&was, &now, b) == 1 && b[0].cue == FEEL_HIT, "a hit raised no hit");
	uint8_t scratch = b[0].amount;
	now.hp = 150;
	feel_beats(&was, &now, b);
	CHECK(b[0].amount == 255 && scratch < 128, "a hit's strength by its damage is off (%u, %u)", scratch, b[0].amount);
	now.hp = 0;
	CHECK(feel_beats(&was, &now, b) == 1 && b[0].cue == FEEL_DEFEAT, "MegaMan's deletion was not his defeat");
	/* the buster's charge full, then fired; a counter; two viruses at once; a Navi; a Cross */
	now = was;
	was.charge = 1;
	now.charge = 2;
	CHECK(feel_beats(&was, &now, b) == 1 && b[0].cue == FEEL_CHARGED, "the charge's full was not felt");
	was.charge = 2;
	now.charge = 0;
	CHECK(feel_beats(&was, &now, b) == 1 && b[0].cue == FEEL_SHOT, "the charged shot was not felt");
	was.charge = 1;
	CHECK(feel_beats(&was, &now, b) == 0, "a plain shot was felt as a charged one");
	was.charge = 0;
	now.synchro = true;
	now.viruses = 1;
	int n = feel_beats(&was, &now, b);
	CHECK(n == 2 && b[0].cue == FEEL_COUNTER && b[1].cue == FEEL_DELETE && b[1].amount == 255, "a counter and two deletions were not felt so");
	now = was;
	was.navis = 1;
	CHECK(feel_beats(&was, &now, b) == 1 && b[0].cue == FEEL_NAVI_DELETE, "a Navi's deletion was felt as a virus's");
	was.navis = 0;
	now.form = 1;
	CHECK(feel_beats(&was, &now, b) == 1 && b[0].cue == FEEL_FORM, "a Cross was not felt");
	was.form = 1;
	now.form = 0;
	CHECK(feel_beats(&was, &now, b) == 0, "a Cross's end was felt");
	/* nothing across a battle's start or end, its objects cleared; a jack-in */
	now = (FeelGame){ .real = true };
	CHECK(feel_beats(&was, &now, b) == 0, "a battle's end raised a beat");
	was = now;
	now = (FeelGame){ .net = true };
	CHECK(feel_beats(&was, &now, b) == 1 && b[0].cue == FEEL_JACK_IN, "a jack-in was not felt");
	CHECK(feel_beats(&now, &now, b) == 0, "the net felt as a jack-in again");
	/* the mix: a beat's shape played out, the strength scaling it, nothing at Off */
	FeelMix m = { 0 };
	uint16_t lo, hi, strong = 0, weak = 0;
	CHECK(!feel_mix_frame(&m, FEEL_STRONG, &lo, &hi) && !lo && !hi, "an empty mix rumbled");
	feel_mix_start(&m, FEEL_HIT, 255);
	CHECK(feel_mix_frame(&m, FEEL_STRONG, &strong, &hi) && strong == 65535, "a full hit did not rumble the heavy motor full (%u)", strong);
	FeelMix w = { 0 };
	feel_mix_start(&w, FEEL_HIT, 255);
	feel_mix_frame(&w, FEEL_WEAK, &weak, &hi);
	CHECK(weak > 0 && weak < strong / 2, "Weak is not weaker (%u against %u)", weak, strong);
	FeelMix off = { 0 };
	feel_mix_start(&off, FEEL_DEFEAT, 255);
	feel_mix_frame(&off, FEEL_OFF, &lo, &hi);
	CHECK(!lo && !hi, "Off rumbled");
	int frames = 1;
	while (feel_mix_frame(&m, FEEL_STRONG, &lo, &hi) && frames < 600) ++frames;
	CHECK(frames > 5 && frames < 30 && !lo && !hi, "a hit's shape lasted %d frames", frames);
	/* more beats than voices: the newest is felt */
	for (int i = 0; i < FEEL_VOICES + 2; ++i) feel_mix_start(&m, FEEL_DELETE, 200);
	feel_mix_start(&m, FEEL_DEFEAT, 255);
	feel_mix_frame(&m, FEEL_STRONG, &lo, &hi);
	CHECK(lo == 65535, "the newest beat went unfelt in a full mix");
	/* his sounds under the beats: three quarters of a motor at most, a full hit above, nothing at Off */
	uint16_t sl = 0, sh = 0;
	feel_mix_sound(FEEL_STRONG, 255, 40, &sl, &sh);
	CHECK(sl == feel_motor(FEEL_STRONG, FEEL_SOUND_SHARE * 255 / 256) && sl < 65535 && sh > 0 && sh < sl, "a sound's level is not under a hit (%u, %u)", sl, sh);
	uint16_t hit_low = 65535;
	feel_mix_sound(FEEL_STRONG, 255, 255, &hit_low, &sh);
	CHECK(hit_low == 65535, "a sound took a hit's motor down");
	sl = sh = 0;
	feel_mix_sound(FEEL_OFF, 255, 255, &sl, &sh);
	CHECK(!sl && !sh, "a sound rumbled at Off");
	/* the charge's hum: rising as it fills, at most a third of a motor, none before it */
	CHECK(feel_charge_hum(-1) == 0 && feel_charge_hum(0) > 0 && feel_charge_hum(45) > feel_charge_hum(0) && feel_charge_hum(90) == feel_charge_hum(600) &&
		feel_charge_hum(600) <= 255 / 3 + 1, "the charge's hum does not rise and cap (%u, %u, %u)", feel_charge_hum(0), feel_charge_hum(45), feel_charge_hum(600));
	/* held full, a throb: a beat every FEEL_THROB_FRAMES over a floor, never off */
	int floor = 255, peak = 0;
	for (int f = 0; f < FEEL_THROB_FRAMES; ++f) {
		int v = feel_charged_throb(f);
		floor = v < floor ? v : floor;
		peak = v > peak ? v : peak;
	}
	CHECK(feel_charged_throb(-1) == 0 && floor > 0 && peak > floor + 30 && peak < 128 && feel_charged_throb(3) == feel_charged_throb(3 + FEEL_THROB_FRAMES),
		"the charge's throb is off (%d to %d)", floor, peak);
	/* settings.ini's words, Options' turn round */
	for (int v = FEEL_OFF; v < FEEL_LEVELS; ++v) CHECK(feel_level_read(feel_level_word(v)) == v, "%s does not read back", feel_level_word(v));
	CHECK(feel_level_read("no") == FEEL_OFF && feel_level_read("loud") == FEEL_DEFAULT, "vibration's words read wrong");
	CHECK(feel_level_next(FEEL_STRONG, 1) == FEEL_OFF && feel_level_next(FEEL_OFF, -1) == FEEL_STRONG && feel_level_next(FEEL_WEAK, 1) == FEEL_MEDIUM,
		"Options' turn of the vibration is off");
	/* the triggers: off free, the clicks Weapon's (0x25) giving way at half the pull, the gauge's firmer */
	uint8_t t[TRIGGER_BYTES], r[TRIGGER_REPORT];
	feel_trigger_bytes(TRIGGER_OFF, t);
	CHECK(t[0] == 0x05 && !t[1] && !t[3], "a free trigger is not Off");
	feel_trigger_bytes(TRIGGER_GAUGE, t);
	CHECK(t[0] == 0x25 && (t[1] | t[2] << 8) == (1 << 2 | 1 << 5), "the gauge's click is not Weapon's from zone 2 to 5");
	uint8_t firm = t[3];
	feel_trigger_bytes(TRIGGER_FAST, t);
	CHECK(t[0] == 0x25 && t[3] < firm, "FAST's click is not lighter than the gauge's");
	feel_trigger_report(TRIGGER_GAUGE, TRIGGER_FAST, r);
	CHECK(r[0] == 0x0C && r[21] == 0x25 && r[24] == firm && r[10] == 0x25 && r[13] < firm && !r[2] && !r[3],
		"the effects' report does not set both triggers, the left at 21 and the right at 10, nor leave the rumble be");
}

/* Fast forward's rules (fast_forward.h): its button, where it runs, its speed */
static void test_fast_forward(void) {
	FastButton b = { 0 };
	/* a press turns it on, the next off */
	fast_button(&b, true);
	fast_button(&b, false);
	CHECK(b.on, "a press did not turn fast forward on");
	fast_button(&b, true);
	fast_button(&b, false);
	CHECK(!b.on, "a second press did not turn it off");
	/* held, it is on while held and off again as it is let go; from on, the other way */
	for (int i = 0; i < FAST_HOLD + 5; ++i) fast_button(&b, true);
	CHECK(b.on, "held, fast forward is not on");
	fast_button(&b, false);
	CHECK(!b.on, "let go after a hold, fast forward stayed on");
	fast_button(&b, true);
	fast_button(&b, false);
	for (int i = 0; i < FAST_HOLD + 5; ++i) fast_button(&b, true);
	CHECK(!b.on, "held while on, fast forward did not stop");
	fast_button(&b, false);
	CHECK(b.on, "let go, fast forward did not come back on");
	/* where it runs: the map, chats and fades, a battle's opening and close; not the fight, menus, online */
	FastScene s = { .run = true, .toolkit = BN6_MODE_GAME, .sub = BN6_SUB_MAP };
	CHECK(fast_scene_allows(&s), "fast forward stopped on the map");
	s.sub = BN6_SUB_ENTER;
	CHECK(fast_scene_allows(&s), "fast forward stopped in a map's fade");
	s.sub = BN6_SUB_BATTLE_INIT;
	CHECK(fast_scene_allows(&s), "fast forward stopped as a battle begins");
	s.sub = BN6_SUB_BATTLE;
	s.phase = 0x04;
	CHECK(fast_scene_allows(&s), "fast forward stopped in a battle's opening");
	s.phase = BN6_PHASE_RESULTS;
	CHECK(fast_scene_allows(&s), "fast forward stopped on a battle's results");
	s.phase = BN6_PHASE_CUSTOM;
	CHECK(!fast_scene_allows(&s), "fast forward ran on the Custom screen");
	s.phase = BN6_PHASE_FIGHT;
	CHECK(!fast_scene_allows(&s), "fast forward ran in the fight");
	/* (a Virus Battler's fight takes no input: it plays; his VIRUS LIST is a menu) */
	s.mode = BN6_MODE_VIRUS_BATTLER;
	CHECK(fast_scene_allows(&s), "fast forward stopped in a Virus Battler's fight");
	s.phase = BN6_PHASE_CUSTOM;
	CHECK(!fast_scene_allows(&s), "fast forward ran on the VIRUS LIST");
	s.mode = 0;
	s.phase = BN6_PHASE_FIGHT;
	s.sub = BN6_SUB_PET;
	CHECK(!fast_scene_allows(&s), "fast forward ran on the PET's menu");
	s.sub = BN6_SUB_MAP;
	s.toolkit = BN6_MODE_SHOP;
	CHECK(!fast_scene_allows(&s), "fast forward ran in a shop");
	s.toolkit = BN6_MODE_GAME;
	s.apart = true;
	CHECK(!fast_scene_allows(&s), "fast forward ran online");
	s.apart = false;
	s.run = false;
	CHECK(!fast_scene_allows(&s), "fast forward ran outside the run");
	/* the speed, settings.ini's words both ways, Options' turn round */
	for (int v = FAST_OFF; v <= FAST_MOST; ++v) CHECK(fast_speed_read(fast_speed_word(v)) == v, "%s does not read back", fast_speed_word(v));
	CHECK(fast_speed_read("3") == 3 && fast_speed_read("no") == FAST_OFF && fast_speed_read("9x") == FAST_DEFAULT, "fast_forward's words read wrong");
	CHECK(fast_speed_next(FAST_MOST, 1) == FAST_OFF && fast_speed_next(FAST_OFF, -1) == FAST_MOST && fast_speed_next(2, 1) == 3, "Options' turn is off");
	/* a batch: up to the speed, while the last frame's time still fits */
	CHECK(fast_batch_more(3, 1, 2, 1, 10) && fast_batch_more(3, 2, 2, 1, 10) && !fast_batch_more(3, 3, 2, 1, 10), "a batch ran past its speed");
	CHECK(!fast_batch_more(3, 1, 8, 4, 10), "a batch ran past the frame's time");
	/* the music at its own pace by default (settings.ini's fast_music) */
	CHECK(fast_music(), "fast forward's music is not at its own pace by default");
}

static void test_padmap(void) {
	PadMap m, back;
	padmap_default(&m);
	CHECK(padmap_bits(&m, PAD_FAMILY_XBOX, PAD_A) == BTN_A && padmap_bits(&m, PAD_FAMILY_NINTENDO, PAD_B) == BTN_B, "a and b are not A and B");
	CHECK(padmap_bits(&m, PAD_FAMILY_XBOX, PAD_AXIS(1, false)) == BTN_UP && padmap_bits(&m, PAD_FAMILY_XBOX, PAD_DPUP) == BTN_UP, "the stick and the D-pad do not both go up");
	CHECK(padmap_bits(&m, PAD_FAMILY_XBOX, PAD_LEFTTRIGGER) == BTN_L && padmap_bits(&m, PAD_FAMILY_XBOX, PAD_RIGHTSHOULDER) == BTN_R, "a trigger or shoulder is not L or R");
	CHECK(padmap_bits(&m, PAD_FAMILY_XBOX, PAD_BACK) == BTN_SELECT && padmap_bits(&m, PAD_FAMILY_XBOX, PAD_START) == BTN_START, "back and start are not SELECT and START");
	CHECK(!padmap_bits(&m, PAD_FAMILY_XBOX, PAD_X) && !padmap_bits(&m, PAD_FAMILY_XBOX, PAD_GUIDE), "x or guide does something by default");
	/* SDL's names, both ways, either case; a trigger has no other way */
	for (int i = 0; i < PAD_INPUTS; ++i)
		if (padmap_name(i)) CHECK(padmap_input(padmap_name(i)) == i, "%s does not name input %d", padmap_name(i), i);
	CHECK(padmap_input("LeftShoulder") == PAD_LEFTSHOULDER && padmap_input("+lefttrigger") == PAD_LEFTTRIGGER, "a name in capitals or a + on a trigger is refused");
	CHECK(padmap_input("-lefttrigger") == PAD_NONE && padmap_input("start2") == PAD_NONE && padmap_input("") == PAD_NONE, "a name SDL has not is taken");
	CHECK(padmap_gba("select") == 9 && padmap_gba("UP") == 0 && padmap_gba("Z") < 0, "the GBA's buttons are misnamed");
	/* B on x: B gives up b, nobody else changes; then A on x: they swap */
	padmap_bind(&m, PAD_FAMILY_XBOX, 5, PAD_X);
	CHECK(m.in[PAD_FAMILY_XBOX][5][0] == PAD_X && m.in[PAD_FAMILY_XBOX][5][1] == PAD_NONE && !padmap_bits(&m, PAD_FAMILY_XBOX, PAD_B), "B on x kept b");
	CHECK(padmap_bits(&m, PAD_FAMILY_XBOX, PAD_A) == BTN_A && padmap_bits(&m, PAD_FAMILY_NINTENDO, PAD_B) == BTN_B, "binding one family's B moved another's");
	padmap_bind(&m, PAD_FAMILY_XBOX, 4, PAD_X);
	CHECK(padmap_bits(&m, PAD_FAMILY_XBOX, PAD_X) == BTN_A && padmap_bits(&m, PAD_FAMILY_XBOX, PAD_A) == BTN_B, "A taking B's x left B without A's a");
	/* a raw joystick's (issue #112): its names both ways, either case; its
	 * defaults (the hat and the first axes move, 8BitDo's buttons and a
	 * pad's common ones); a direction added keeps the rest */
	PadMap r;
	padmap_default(&r);
	for (int i = 0; i < PAD_RAW_INPUTS; ++i)
		CHECK(padmap_input_of(PAD_FAMILY_RAW, padmap_name_of(PAD_FAMILY_RAW, i)) == i, "%s does not name raw input %d", padmap_name_of(PAD_FAMILY_RAW, i), i);
	CHECK(padmap_input_of(PAD_FAMILY_RAW, "H0.4") == PAD_RAW_HAT + 2 && padmap_input_of(PAD_FAMILY_RAW, "+A7") == PAD_RAW_AXIS(7, true), "a raw name in capitals refused");
	CHECK(padmap_input_of(PAD_FAMILY_RAW, "b32") == PAD_NONE && padmap_input_of(PAD_FAMILY_RAW, "h0.3") == PAD_NONE && padmap_input_of(PAD_FAMILY_RAW, "a1") == PAD_NONE &&
		padmap_input_of(PAD_FAMILY_RAW, "b1x") == PAD_NONE && padmap_input_of(PAD_FAMILY_RAW, "-a8") == PAD_NONE && padmap_input_of(PAD_FAMILY_RAW, "start") == PAD_NONE,
		"a raw name that names nothing taken");
	CHECK(padmap_bits(&r, PAD_FAMILY_RAW, PAD_RAW_HAT + 0) == BTN_UP && padmap_bits(&r, PAD_FAMILY_RAW, PAD_RAW_HAT + 3) == BTN_LEFT &&
		padmap_bits(&r, PAD_FAMILY_RAW, PAD_RAW_AXIS(1, true)) == BTN_DOWN && padmap_bits(&r, PAD_FAMILY_RAW, PAD_RAW_AXIS(0, true)) == BTN_RIGHT,
		"a raw joystick's hat or first axes do not move");
	CHECK(padmap_bits(&r, PAD_FAMILY_RAW, 0) == BTN_A && padmap_bits(&r, PAD_FAMILY_RAW, 1) == BTN_B && padmap_bits(&r, PAD_FAMILY_RAW, 6) == BTN_L &&
		padmap_bits(&r, PAD_FAMILY_RAW, 7) == BTN_R && padmap_bits(&r, PAD_FAMILY_RAW, 11) == BTN_START && padmap_bits(&r, PAD_FAMILY_RAW, 10) == BTN_SELECT,
		"8BitDo's A, B, L, R, START or SELECT is not");
	CHECK(padmap_bits(&r, PAD_FAMILY_RAW, 9) == BTN_START && padmap_bits(&r, PAD_FAMILY_RAW, 8) == BTN_SELECT && padmap_bits(&r, PAD_FAMILY_RAW, 4) == BTN_L,
		"a common pad's START, SELECT or L is not");
	/* the controls screen's slots: MAIN replaced keeps ALSO; ALSO set past
	 * the last; taken from another button, which keeps one (a swap), or
	 * refused where it was that one's only input and nothing was replaced */
	CHECK(padmap_set_slot(&r, PAD_FAMILY_RAW, 0, 0, PAD_RAW_AXIS(6, false)) == PAD_SLOT_ALONE && r.in[PAD_FAMILY_RAW][0][0] == PAD_RAW_AXIS(6, false) &&
		r.in[PAD_FAMILY_RAW][0][1] == PAD_RAW_AXIS(1, false) && !padmap_bits(&r, PAD_FAMILY_RAW, PAD_RAW_HAT + 0), "UP's MAIN set wrong");
	CHECK(padmap_set_slot(&r, PAD_FAMILY_XBOX, 4, 1, PAD_X) == PAD_SLOT_ALONE && padmap_count(&r, PAD_FAMILY_XBOX, 4) == 2 &&
		padmap_bits(&r, PAD_FAMILY_XBOX, PAD_X) == BTN_A && padmap_bits(&r, PAD_FAMILY_XBOX, PAD_A) == BTN_A, "A's ALSO set wrong");
	CHECK(padmap_set_slot(&r, PAD_FAMILY_XBOX, 5, 1, PAD_A) == 4 && padmap_bits(&r, PAD_FAMILY_XBOX, PAD_A) == BTN_B && padmap_bits(&r, PAD_FAMILY_XBOX, PAD_X) == BTN_A,
		"a taken from A, which kept x, went wrong");
	CHECK(padmap_set_slot(&r, PAD_FAMILY_XBOX, 4, 1, PAD_START) == PAD_SLOT_REFUSED && padmap_bits(&r, PAD_FAMILY_XBOX, PAD_START) == BTN_START,
		"START's only button taken for A's empty slot");
	CHECK(padmap_set_slot(&r, PAD_FAMILY_XBOX, 9, 0, PAD_START) == 8 && padmap_bits(&r, PAD_FAMILY_XBOX, PAD_BACK) == BTN_START &&
		padmap_bits(&r, PAD_FAMILY_XBOX, PAD_START) == BTN_SELECT, "START and SELECT did not swap");
	CHECK(padmap_set_slot(&r, PAD_FAMILY_XBOX, 6, 0, PAD_LEFTTRIGGER) == PAD_SLOT_ALONE && r.in[PAD_FAMILY_XBOX][6][0] == PAD_LEFTTRIGGER &&
		r.in[PAD_FAMILY_XBOX][6][1] == PAD_LEFTSHOULDER, "L's own ALSO not moved to MAIN");
	CHECK(padmap_clear_slot(&r, PAD_FAMILY_XBOX, 6, 1) && padmap_count(&r, PAD_FAMILY_XBOX, 6) == 1 && !padmap_clear_slot(&r, PAD_FAMILY_XBOX, 6, 0),
		"a slot cleared wrong, or a button's last cleared");
	CHECK(!strcmp(padmap_label_of(PAD_FAMILY_RAW, PAD_STYLE_GENERIC, 3), "Btn 4") && !strcmp(padmap_label_of(PAD_FAMILY_RAW, 0, PAD_RAW_HAT + 1), "Hat right") &&
		!strcmp(padmap_label_of(PAD_FAMILY_RAW, 0, PAD_RAW_AXIS(1, false)), "Axis 2-") && !strcmp(padmap_preset_name(PAD_FAMILY_RAW, 0, 1), "A and B swapped"),
		"a raw joystick's words are off");
	/* Chrome's hat as one axis */
	CHECK(padmap_pov_hat(-1.0) == 1 && padmap_pov_hat(-0.7143) == 3 && padmap_pov_hat(-0.4286) == 2 && padmap_pov_hat(0.1429) == 4 &&
		padmap_pov_hat(0.7143) == 8 && padmap_pov_hat(1.0) == 9 && padmap_pov_hat(1.2857) == 0, "Chrome's hat axis read wrong");
	/* every GBA button keeps one input whatever is bound */
	for (int k = 0; k < 200; ++k) padmap_bind(&m, k & 1, 4 + k % 6, (k * 7) % PAD_INPUTS == 29 ? PAD_Y : (k * 7) % PAD_INPUTS);
	for (int f = 0; f < PAD_FAMILIES; ++f)
		for (int g = 0; g < PAD_GBA; ++g) CHECK(m.in[f][g][0] != PAD_NONE, "GBA button %s lost all its inputs", padmap_gba_name(g));
	/* the presets for A and B */
	padmap_default(&m);
	CHECK(padmap_preset_of(&m, PAD_FAMILY_XBOX) == 0 && padmap_presets(PAD_FAMILY_XBOX) == 3 && padmap_presets(PAD_FAMILY_NINTENDO) == 2, "the presets are off");
	padmap_preset_apply(&m, PAD_FAMILY_XBOX, 1);
	CHECK(padmap_bits(&m, PAD_FAMILY_XBOX, PAD_X) == BTN_B && padmap_bits(&m, PAD_FAMILY_XBOX, PAD_A) == BTN_A && !padmap_bits(&m, PAD_FAMILY_XBOX, PAD_B), "B on X is not");
	CHECK(padmap_preset_of(&m, PAD_FAMILY_XBOX) == 1 && !strcmp(padmap_preset_name(PAD_FAMILY_XBOX, PAD_STYLE_PLAYSTATION, 1), "B on Square"), "B on X not told as itself");
	padmap_preset_apply(&m, PAD_FAMILY_XBOX, 2);
	CHECK(padmap_bits(&m, PAD_FAMILY_XBOX, PAD_B) == BTN_A && padmap_bits(&m, PAD_FAMILY_XBOX, PAD_A) == BTN_B && !padmap_bits(&m, PAD_FAMILY_XBOX, PAD_X), "swapped is not");
	padmap_preset_apply(&m, PAD_FAMILY_XBOX, 0);
	padmap_default(&back);
	CHECK(padmap_same(&m, &back), "the presets there and back left the map changed");
	padmap_bind(&m, PAD_FAMILY_NINTENDO, 5, PAD_Y);
	CHECK(padmap_preset_of(&m, PAD_FAMILY_NINTENDO) == -1 && !strcmp(padmap_preset_name(PAD_FAMILY_NINTENDO, PAD_STYLE_NINTENDO, -1), "Custom"), "a hand-set B told as a preset");
	/* fast forward: the right trigger and the right stick's press, R on its
	 * shoulder alone; it may have none, and never takes a GBA button's last */
	padmap_default(&back);
	CHECK(padmap_bits(&back, PAD_FAMILY_XBOX, PAD_RIGHTTRIGGER) == BTN_FAST && padmap_bits(&back, PAD_FAMILY_NINTENDO, PAD_RIGHTSTICK) == BTN_FAST &&
		padmap_bits(&back, PAD_FAMILY_XBOX, PAD_RIGHTSHOULDER) == BTN_R && padmap_count(&back, PAD_FAMILY_RAW, PAD_FAST) == 0, "fast forward's defaults are off");
	CHECK(padmap_gba("fast") == PAD_FAST && !strcmp(padmap_gba_name(PAD_FAST), "FAST"), "fast forward is misnamed");
	CHECK(padmap_clear_slot(&back, PAD_FAMILY_XBOX, PAD_FAST, 1) && padmap_clear_slot(&back, PAD_FAMILY_XBOX, PAD_FAST, 0) &&
		padmap_count(&back, PAD_FAMILY_XBOX, PAD_FAST) == 0, "fast forward's last input not cleared");
	CHECK(padmap_set_slot(&back, PAD_FAMILY_XBOX, PAD_FAST, 0, PAD_A) == PAD_SLOT_REFUSED && padmap_bits(&back, PAD_FAMILY_XBOX, PAD_A) == BTN_A,
		"fast forward took A's only button");
	padmap_bind(&back, PAD_FAMILY_XBOX, PAD_FAST, PAD_START);
	CHECK(padmap_bits(&back, PAD_FAMILY_XBOX, PAD_START) == BTN_START, "fast forward, with none to give, took START's only button");
	CHECK(padmap_set_slot(&back, PAD_FAMILY_XBOX, 7, 1, PAD_RIGHTSTICK) == PAD_SLOT_ALONE, "an input fast forward no longer has told as taken");
	/* a pad.ini from before it: R keeps the right trigger, fast forward the stick's press */
	char said[256];
	CHECK(padmap_parse("[pad]\nR = rightshoulder, righttrigger\n", &back, said, sizeof said) == 0 &&
		padmap_bits(&back, PAD_FAMILY_XBOX, PAD_RIGHTTRIGGER) == BTN_R && padmap_bits(&back, PAD_FAMILY_XBOX, PAD_RIGHTSTICK) == BTN_FAST,
		"an older pad.ini's right trigger went to fast forward");
	CHECK(padmap_parse("[pad]\nFAST =\n", &back, said, sizeof said) == 0 && padmap_count(&back, PAD_FAMILY_XBOX, PAD_FAST) == 0, "FAST = with none not read");
	/* the capsule: the top face button by its place, on every family; it may
	 * have none, and an older pad.ini's Y or X stays the GBA button's */
	padmap_default(&back);
	CHECK(padmap_bits(&back, PAD_FAMILY_XBOX, PAD_Y) == BTN_CAPSULE && padmap_bits(&back, PAD_FAMILY_NINTENDO, PAD_X) == BTN_CAPSULE &&
		padmap_bits(&back, PAD_FAMILY_RAW, 3) == BTN_CAPSULE, "the capsule's defaults are off");
	CHECK(padmap_gba("capsule") == PAD_CAPSULE && !strcmp(padmap_gba_name(PAD_CAPSULE), "CAPSULE"), "the capsule is misnamed");
	CHECK(padmap_parse("[pad]\nA = a, y\n[nintendo]\nSELECT = back, x\n", &back, said, sizeof said) == 0 &&
		padmap_bits(&back, PAD_FAMILY_XBOX, PAD_Y) == BTN_A && padmap_count(&back, PAD_FAMILY_XBOX, PAD_CAPSULE) == 0 &&
		padmap_bits(&back, PAD_FAMILY_NINTENDO, PAD_X) == BTN_SELECT && padmap_count(&back, PAD_FAMILY_NINTENDO, PAD_CAPSULE) == 0,
		"an older pad.ini's Y or X went to the capsule");
	CHECK(padmap_parse("[pad]\nCAPSULE =\n", &back, said, sizeof said) == 0 && padmap_count(&back, PAD_FAMILY_XBOX, PAD_CAPSULE) == 0 &&
		padmap_bits(&back, PAD_FAMILY_XBOX, PAD_RIGHTTRIGGER) == BTN_FAST, "CAPSULE = with none not read");
	padmap_default(&back);
	CHECK(padmap_set_slot(&back, PAD_FAMILY_XBOX, PAD_CAPSULE, 0, PAD_RIGHTTRIGGER) == PAD_FAST && padmap_bits(&back, PAD_FAMILY_XBOX, PAD_RIGHTTRIGGER) == BTN_CAPSULE,
		"the capsule did not take fast forward's trigger");
	/* pad.ini: written, read back the same, nothing said */
	static char text[8192], errors[1024];
	padmap_bind(&m, PAD_FAMILY_XBOX, 6, PAD_AXIS(3, false));
	int n = padmap_format(&m, text, sizeof text);
	CHECK(n > 0 && n < (int)sizeof text - 1 && strstr(text, "[nintendo]") && strstr(text, "L      = -righty"), "pad.ini written wrong:\n%s", text);
	CHECK(padmap_parse(text, &back, errors, sizeof errors) == 0 && padmap_same(&m, &back), "pad.ini read back differs: %s", errors);
	CHECK(strstr(text, "[joystick]") && strstr(text, "UP     = h0.1, -a1"), "pad.ini's joysticks written wrong:\n%s", text);
	CHECK(padmap_parse("[joystick]\nUP = -a6, h0.1\nA = b2\nB = start\n", &back, errors, sizeof errors) == 1 &&
		padmap_bits(&back, PAD_FAMILY_RAW, PAD_RAW_AXIS(6, false)) == BTN_UP && padmap_bits(&back, PAD_FAMILY_RAW, 2) == BTN_A, "pad.ini's [joystick] not read: %s", errors);
	/* a hand-written one: lines without a section are [pad]'s, a button left out keeps its default, mistakes are said */
	CHECK(padmap_parse("A = x, y\n[nintendo]\nb = y\nZ = a\nSTART = hat\n[snes]\nA = b\n", &back, errors, sizeof errors) == 3, "pad.ini's mistakes not counted: %s", errors);
	CHECK(padmap_bits(&back, PAD_FAMILY_XBOX, PAD_X) == BTN_A && padmap_bits(&back, PAD_FAMILY_XBOX, PAD_Y) == BTN_A && !padmap_bits(&back, PAD_FAMILY_XBOX, PAD_A), "A = x, y not read");
	CHECK(padmap_bits(&back, PAD_FAMILY_NINTENDO, PAD_Y) == BTN_B && padmap_bits(&back, PAD_FAMILY_NINTENDO, PAD_A) == BTN_A, "[nintendo]'s line went elsewhere");
	CHECK(padmap_bits(&back, PAD_FAMILY_NINTENDO, PAD_START) == 0 && padmap_bits(&back, PAD_FAMILY_XBOX, PAD_B) == BTN_B, "a bad line or an unknown section's changed the map");
	CHECK(strstr(errors, "line 4") && strstr(errors, "\"Z\"") && strstr(errors, "\"hat\"") && strstr(errors, "\"snes\""), "pad.ini's mistakes not said: %s", errors);
	/* the words on the buttons */
	CHECK(!strcmp(padmap_label(PAD_STYLE_PLAYSTATION, PAD_A), "Cross") && !strcmp(padmap_label(PAD_STYLE_NINTENDO, PAD_LEFTTRIGGER), "ZL") &&
		!strcmp(padmap_label(PAD_STYLE_XBOX, PAD_LEFTSHOULDER), "LB") && !strcmp(padmap_label(PAD_STYLE_GENERIC, PAD_BACK), "Select") &&
		!strcmp(padmap_label(PAD_STYLE_NINTENDO, PAD_AXIS(0, false)), "L stick left") && !strcmp(padmap_label(PAD_STYLE_XBOX, PAD_INPUTS), "?"), "a button's words are wrong");
	/* (a PSP has no Options, nor a PS3's pad: START's prompts said so there) */
	static const struct { int style; const char *start, *select, *left; } ages[] = {
		{ PAD_STYLE_PLAYSTATION, "Options", "Share", "L1" }, { PAD_STYLE_PS3, "Start", "Select", "L1" },
		{ PAD_STYLE_PS5, "Options", "Create", "L1" }, { PAD_STYLE_PSP, "Start", "Select", "L" },
	};
	for (size_t i = 0; i < sizeof ages / sizeof *ages; ++i)
		CHECK(!strcmp(padmap_label(ages[i].style, PAD_START), ages[i].start) && !strcmp(padmap_label(ages[i].style, PAD_BACK), ages[i].select) &&
			!strcmp(padmap_label(ages[i].style, PAD_LEFTSHOULDER), ages[i].left) && !strcmp(padmap_label(ages[i].style, PAD_A), "Cross") &&
			padmap_marks(ages[i].style) == PAD_STYLE_PLAYSTATION, "a PlayStation's buttons, style %d: %s, %s, %s", ages[i].style,
			padmap_label(ages[i].style, PAD_START), padmap_label(ages[i].style, PAD_BACK), padmap_label(ages[i].style, PAD_LEFTSHOULDER));
	CHECK(padmap_marks(PAD_STYLE_NINTENDO) == PAD_STYLE_NINTENDO && padmap_marks(-1) == -1 && !strcmp(padmap_label(PAD_STYLES, PAD_A), "?"), "another pad has a PlayStation's marks");
	/* (a style past the last name once ended the game as it opened the pad) */
	for (int style = 0; style < PAD_STYLES; ++style) {
		CHECK(padmap_style_name(style)[0] == 'a', "style %d has no name for the log", style);
		/* (a trigger goes one way: its other has no word) */
		for (int in = 0; in < PAD_INPUTS; ++in)
			CHECK(!strcmp(padmap_label(style, in), "?") == (in == PAD_AXIS(4, false) || in == PAD_AXIS(5, false)), "style %d: input %d is called %s", style, in, padmap_label(style, in));
	}
	/* Android's Joy-Cons: a mapping each, alone or as a pair, of SDL's names */
	char bad[64];
	for (int pair = 0; pair < 2; ++pair)
		for (int product = 0x2006; product <= 0x2007; ++product) {
			const char *jc = padmap_joycon(product, pair);
			CHECK(jc && mapping_fields_ok(jc, bad, sizeof bad), "Joy-Con %x (pair %d): field %s", product, pair, jc ? bad : "none");
		}
	CHECK(strstr(padmap_joycon(0x2006, true), "back:b4") && strstr(padmap_joycon(0x2006, true), "dpup:b11") && strstr(padmap_joycon(0x2006, true), "leftx:a0,lefty:a1"),
		"the left half lacks Minus, the D-pad or its stick as the left");
	CHECK(strstr(padmap_joycon(0x2007, true), "a:b1,b:b0,x:b2,y:b3") && strstr(padmap_joycon(0x2007, true), "rightx:a0"), "the right half's labels or stick are wrong");
	CHECK(strstr(padmap_joycon(0x2006, false), "leftx:a1") && strstr(padmap_joycon(0x2007, false), "lefty:a0") && !padmap_joycon(0x2009, true), "a lone Joy-Con is not held sideways");
}

/* Why BN6's board bugs (navicust_bug_cause), from its 7x7 grid: each
 * rule caught and named, and a clean board none. */
static void test_bug_cause(void) {
	uint8_t g[49];
	const char *why;
	NaviPart hp = { "HP+100", 1, 3 }, atk = { "Attack+1", 1, 3 }, cust = { "Custom1", 0, 5 }, armor = { "SuperArmor", 0, 4 };
	/* (a plus part over the command line, grid row 3) */
	memset(g, 0, sizeof g);
	g[2 * 7 + 2] = g[2 * 7 + 3] = g[3 * 7 + 2] = g[3 * 7 + 3] = 1;
	why = navicust_bug_cause(g, &hp, 1, 4, 4);
	CHECK(why && strstr(why, "HP+100 is a plus part on the command line"), "bug cause: plus part on the line (%s)", why ? why : "none");
	/* (a program part off it) */
	memset(g, 0, sizeof g);
	g[1 * 7 + 1] = g[2 * 7 + 1] = 1;
	why = navicust_bug_cause(g, &cust, 1, 4, 4);
	CHECK(why && strstr(why, "Custom1 is off the command line"), "bug cause: program part off the line (%s)", why ? why : "none");
	/* (past a 4x4 board's edge at column 5, which a 5-wide board holds) */
	memset(g, 0, sizeof g);
	g[3 * 7 + 4] = g[3 * 7 + 5] = 1;
	why = navicust_bug_cause(g, &armor, 1, 4, 4);
	CHECK(why && strstr(why, "SuperArmor goes past the board's edge"), "bug cause: past the edge (%s)", why ? why : "none");
	CHECK(!navicust_bug_cause(g, &armor, 1, 5, 4), "bug cause: none on a 5-wide board");
	/* (two pink programs side by side, off the line) */
	NaviPart two[2] = { atk, hp };
	memset(g, 0, sizeof g);
	g[1 * 7 + 1] = 1;
	g[1 * 7 + 2] = g[2 * 7 + 2] = 2;
	why = navicust_bug_cause(g, two, 2, 4, 4);
	CHECK(why && strstr(why, "Attack+1 and HP+100 are both pink,and they touch"), "bug cause: one colour side by side (%s)", why ? why : "none");
	/* (clean: the program part on the line, the plus part off it, apart) */
	NaviPart clean[2] = { cust, hp };
	memset(g, 0, sizeof g);
	g[3 * 7 + 1] = g[3 * 7 + 2] = 1;
	g[1 * 7 + 3] = g[1 * 7 + 4] = 2;
	CHECK(!navicust_bug_cause(g, clean, 2, 4, 4), "bug cause: none on a clean board");
}

/* Another game's Navi (src/layer/xnavi.c): a sprite's length, as far as
 * its frame's tiles, palette, sub-animation and object list reach; none
 * where they reach past what can be read. */
static void test_xnavi(void) {
	uint8_t spr[128] = { 0 };
	uint8_t *b = spr + 4;   /* (after the 4-byte header) */
	b[0] = 4;               /* one animation, its frames at 4 */
	b[4] = 24; b[8] = 60; b[12] = 96; b[16] = 104;   /* tiles, palette, sub-animation, object table */
	b[4 + 18] = 0x80;       /* the last frame */
	b[24] = 32;             /* 32 bytes of tiles, to 60 */
	b[60] = 32;             /* a palette, to 96 */
	b[104] = 4;             /* one object list, at 108: an object, then 0xFF 0xFF, to 115 */
	b[113] = 0xFF; b[114] = 0xFF;
	CHECK(xnavi_sprite_len(spr, sizeof spr) == 119, "xnavi: the sprite's length (%u)", xnavi_sprite_len(spr, sizeof spr));
	CHECK(!xnavi_sprite_len(spr, 100), "xnavi: a sprite reaching past the data refused");
}

/* Another game's song (src/audio/xsong.c): the pointers a walk of its
 * tracks finds to move, and the voices it selects; a pointer out of the
 * sequence, or a command whose pointers it can't move, refuses the song. */
static void test_xsong(void) {
	const uint32_t base = 0x08123400u;
	/* 0: VOICE 5, a note, PATT to 20; 10: VOICE 3 and (running status) 7,
	 * GOTO 0; 20: the pattern, a note, PEND, then FINE */
	uint8_t seq[25] = { 0xBD, 5, 0xD0, 60, 100, 0xB3, 0, 0, 0, 0, 0xBD, 3, 7, 0xB2, 0, 0, 0, 0, 0, 0, 0xD0, 64, 100, 0xB4, 0xB1 };
	seq[6] = 0x14; seq[7] = 0x34; seq[8] = 0x12; seq[9] = 0x08;      /* base + 20 */
	seq[14] = 0x00; seq[15] = 0x34; seq[16] = 0x12; seq[17] = 0x08;   /* base */
	uint32_t starts[1] = { 0 }, ptrs[8];
	uint8_t programs[16] = { 0 };
	int n = 0;
	bool ok = xsong_walk(seq, sizeof seq, base, starts, 1, ptrs, &n, 8, programs);
	CHECK(ok && n == 2 && ptrs[0] == 6 && ptrs[1] == 14, "xsong: the PATT's and GOTO's pointers (%d, n %d)", ok, n);
	CHECK(programs[0] == (1 << 3 | 1 << 5 | 1 << 7), "xsong: voices 3, 5 and 7 (%#x)", programs[0]);
	/* (a GOTO out of the sequence) */
	seq[14] = 0x80;
	n = 0;
	CHECK(!xsong_walk(seq, sizeof seq, base, starts, 1, ptrs, &n, 8, programs), "xsong: a pointer out refused");
	seq[14] = 0x00;
	/* (REPT: its count, then its pointer; MEMACC refused) */
	uint8_t rept[12] = { 0xB5, 2, 0x06, 0x34, 0x12, 0x08, 0xD0, 60, 100, 0xB1, 0, 0 };
	n = 0;
	CHECK(xsong_walk(rept, 10, base, starts, 1, ptrs, &n, 8, programs) && n == 1 && ptrs[0] == 2, "xsong: REPT's pointer after its count");
	uint8_t memacc[6] = { 0xB9, 1, 2, 3, 0xB1, 0 };
	n = 0;
	CHECK(!xsong_walk(memacc, 5, base, starts, 1, ptrs, &n, 8, programs), "xsong: MEMACC refused");
	/* (a track's voices and keys as the sequencer reads it, a drum kit's
	 * keys: a note's, its running status's, an EOT's and a pattern's; not
	 * VOL's running status, nor XCMD's four bytes of a pointer. 0: VOICE 0,
	 * VOL 80 and 64; 5: a note of key 36, a wait, key 38 by running status;
	 * 12: EOT 40; 14: XCMD 1 and a pointer; 20: a note of no key; 21: PATT to
	 * 27, FINE; 27: a note of key 42, PEND) */
	uint8_t track[30] = { 0xBD, 0, 0xBE, 80, 64, 0xD4, 36, 100, 0x81, 38, 90, 0x81, 0xCE, 40, 0xCD, 1, 0xC0, 0xD4, 0x81, 0x08, 0xD4,
		0xB3, 0x1B, 0x34, 0x12, 0x08, 0xB1, 0xD0, 42, 0xB4 };
	uint8_t selects[16] = { 0 }, keys[16] = { 0 }, want[16] = { [4] = 0x50, [5] = 0x05 };
	ok = xsong_track_keys(track, sizeof track, base, 0, selects, keys);
	CHECK(ok && selects[0] == 1 && !memcmp(keys, want, sizeof want), "xsong: a track's voice and its keys 36, 38, 40 and 42 (%d, %#x, %#x %#x)",
		ok, selects[0], keys[4], keys[5]);
	track[24] = 0x80;
	CHECK(!xsong_track_keys(track, sizeof track, base, 0, selects, keys), "xsong: a track's pointer out refused");
}

/* Both games' RNG step and a seed's word (battle_rng.c): the guest's
 * battles' words as docs/rom/ has them for seed 1 (BN5's random
 * numbers), a fixed point of the step, and one step of the differential's
 * (BN5's word on the frame its buster draws once more: tests/xdiff) */
static void test_battle_rng(void) {
	CHECK(battle_rng_word(0x85EBCA77u) == 0x9BB31115u && battle_rng_word(0x85EBCA77u ^ 0x5EC0DA27u) == 0xDCB010DDu,
		"battle_rng: seed 1's words %08x %08x", (unsigned)battle_rng_word(0x85EBCA77u), (unsigned)battle_rng_word(0x85EBCA77u ^ 0x5EC0DA27u));
	CHECK(battle_rng_step(0x7D14675Cu) == 0x7D14675Cu && battle_rng_step(0x82EB98A1u) == 0x82EB98A1u, "battle_rng: the step's two fixed points");
	CHECK(battle_rng_step(0xEC0BC510u) == 0x5F2B23C7u, "battle_rng: a step (%08x)", (unsigned)battle_rng_step(0xEC0BC510u));
	int on = 0;
	for (uint32_t s = 1; s < 200000; s += 7) {
		uint32_t w = battle_rng_word(s), x = w;
		for (int k = 0; k < 9; ++k) on += (x = battle_rng_step(x)) == w;
	}
	CHECK(!on, "battle_rng: %d seeds' words on the step's shortest cycles", on);
}

/* Thumb code moved (thumb_reloc.c, issue #82); tests/test_emu.c runs a
 * moved block in mGBA. A BL's halves both ways, to the ends of its reach
 * and refused a step past them; an odd address refused. */
static void test_thumb_bl(void) {
	uint16_t hi = 0, lo = 0;
	uint32_t t = 0;
	/* (test_emu's ROM: 0xD2 to 0xF8) */
	CHECK(thumb_bl_encode(0x080000D2, 0x080000F8, &hi, &lo) && hi == 0xF000 && lo == 0xF811, "thumb: bl 0xD2 to 0xF8 (%04x %04x)", hi, lo);
	CHECK(thumb_bl_decode(0x080000D2, 0xF000, 0xF811, &t) && t == 0x080000F8, "thumb: its target (%08x)", t);
	const uint32_t at = 0x08800000;
	CHECK(thumb_bl_encode(at, at + 4 + 0x3FFFFE, &hi, &lo) && hi == 0xF3FF && lo == 0xFFFF, "thumb: the furthest on (%04x %04x)", hi, lo);
	CHECK(thumb_bl_decode(at, hi, lo, &t) && t == at + 4 + 0x3FFFFE, "thumb: the furthest on back (%08x)", t);
	CHECK(thumb_bl_encode(at, at + 4 - 0x400000, &hi, &lo) && hi == 0xF400 && lo == 0xF800, "thumb: the furthest back (%04x %04x)", hi, lo);
	CHECK(thumb_bl_decode(at, hi, lo, &t) && t == at + 4 - 0x400000, "thumb: the furthest back, back (%08x)", t);
	hi = lo = 0x1234;
	CHECK(!thumb_bl_encode(at, at + 4 + 0x400000, &hi, &lo) && !thumb_bl_encode(at, at + 2 - 0x400000, &hi, &lo), "thumb: a step past either end refused");
	CHECK(!thumb_bl_encode(at, at + 0x101, &hi, &lo) && !thumb_bl_encode(at + 1, at + 0x100, &hi, &lo), "thumb: an odd target or address refused");
	CHECK(hi == 0x1234 && lo == 0x1234, "thumb: a refused BL wrote its halves (%04x %04x)", hi, lo);
	/* every distance, both ways, there and back */
	int bad = 0;
	for (int32_t off = -0x400000; off < 0x400000; off += 0x1F2E) {
		uint32_t to = at + 4 + (uint32_t)off;
		if (!thumb_bl_encode(at, to, &hi, &lo) || !thumb_is_bl(hi, lo) || !thumb_bl_decode(at, hi, lo, &t) || t != to) ++bad;
	}
	CHECK(!bad, "thumb: %d BLs not there and back", bad);
	CHECK(!thumb_bl_decode(at, 0xF811, 0xF000, &t) && !thumb_bl_decode(at, 0x2005, 0xF811, &t) && !thumb_bl_decode(at, 0xF000, 0x2005, &t),
		"thumb: halves out of order, or not a BL's, read as one");
}

/* The BLs of a run of code found, half a BL refused; a block's calls out
 * aimed again from where it moved, those within it left; all or nothing. */
static uint32_t thumb_resolve(uint32_t target, void *user) {
	++*(int *)user;
	return target == 0x08002000u ? 0x08A00400u : target == 0x08003000u ? 0x08A0040Cu : target == 0x08004000u ? 0x08000200u : 0;
}

static void test_thumb_block(void) {
	const uint32_t from = 0x08001000, to = 0x08A00000;
	uint8_t code[0x20], was[0x20];
	memset(code, 0, sizeof code);
	put16(code + 0x00, 0x2007);                     /* movs r0,#7 */
	thumb_bl_write(code, 0x02, from, from + 0x18);  /* within */
	thumb_bl_write(code, 0x06, from, 0x08002000);   /* out */
	put16(code + 0x0A, 0x6EB8);                     /* ldr r0,[r7,#0x68] */
	thumb_bl_write(code, 0x0C, from, 0x08003000);   /* out */
	put16(code + 0x10, 0x4770);                     /* bx lr */
	uint32_t offs[8], one[1] = { 0 }, scratch[8];
	int n = thumb_bl_scan(code, 0x12, offs, 8);
	CHECK(n == 3 && offs[0] == 0x02 && offs[1] == 0x06 && offs[2] == 0x0C, "thumb: the run's BLs (%d)", n);
	CHECK(thumb_bl_scan(code, 0x12, one, 1) == 3 && one[0] == 0x02, "thumb: BLs past max counted, not kept");
	CHECK(thumb_bl_scan(code, 0x08, scratch, 8) == -1, "thumb: a run ending in half a BL refused");
	put16(code + 0x12, 0xF800);
	CHECK(thumb_bl_scan(code, sizeof code, scratch, 8) == -1, "thumb: a lone lo half refused");
	memcpy(was, code, sizeof code);

	int asked = 0;
	ThumbBlock b = { code, sizeof code, from, to };
	uint32_t t = 0;
	CHECK(thumb_block_rebase(&b, offs, 3, thumb_resolve, &asked) && asked == 2, "thumb: the block moved (asked %d)", asked);
	CHECK(!memcmp(code + 0x02, was + 0x02, 4) && thumb_bl_read(code, 0x02, to, &t) && t == to + 0x18, "thumb: the call within, as it was (%08x)", t);
	CHECK(thumb_bl_read(code, 0x06, to, &t) && t == 0x08A00400, "thumb: the first call out (%08x)", t);
	CHECK(thumb_bl_read(code, 0x0C, to, &t) && t == 0x08A0040C, "thumb: the second call out (%08x)", t);
	CHECK(!memcmp(code, was, 2) && !memcmp(code + 0x0A, was + 0x0A, 2), "thumb: the rest of the block untouched");

	/* refused, the block as it was: a call out with no answer; one out of
	 * reach from its new address; a move off the alignment; an offset
	 * that holds no BL, an odd one, one past the end */
	memcpy(code, was, sizeof code);
	thumb_bl_write(code, 0x0C, from, 0x08005000);
	memcpy(was, code, sizeof code);
	CHECK(!thumb_block_rebase(&b, offs, 3, thumb_resolve, &asked) && !memcmp(code, was, sizeof code), "thumb: a call with nowhere to go moved");
	thumb_bl_write(code, 0x0C, from, 0x08004000);
	memcpy(was, code, sizeof code);
	CHECK(!thumb_block_rebase(&b, offs, 3, thumb_resolve, &asked) && !memcmp(code, was, sizeof code), "thumb: a call out of reach moved");
	ThumbBlock off4 = { code, sizeof code, from, to + 2 };
	CHECK(!thumb_block_rebase(&off4, offs, 2, thumb_resolve, &asked), "thumb: a block moved off its alignment");
	static const uint32_t no_bl[] = { 0x00 }, odd[] = { 0x03 }, past[] = { 0x1E };
	CHECK(!thumb_block_rebase(&b, no_bl, 1, thumb_resolve, &asked) && !thumb_block_rebase(&b, odd, 1, thumb_resolve, &asked) &&
		!thumb_block_rebase(&b, past, 1, thumb_resolve, &asked) && !memcmp(code, was, sizeof code), "thumb: an offset with no BL moved");
	CHECK(thumb_block_rebase(&b, offs, 0, thumb_resolve, &asked), "thumb: a block without calls refused");
}

/* Immediates in their instruction: the recipe's four (issue #82's
 * CanGard: movs r0, adds r4, movs r2, ldr r0,[r7]) patched, every
 * mismatch refused and the instruction kept; every form there and back. */
static void test_thumb_imm(void) {
	static const struct { uint16_t insn; ThumbImm was; uint16_t imm, now; } ok[] = {
		{ 0x2007, { THUMB_MOVS, 0, 0, 7 }, 9, 0x2009 },
		{ 0x3457, { THUMB_ADDS, 4, 0, 0x57 }, 0x6C, 0x346C },
		{ 0x2224, { THUMB_MOVS, 2, 0, 0x24 }, 0x5C, 0x225C },
		{ 0x6EB8, { THUMB_LDR, 0, 7, 0x68 }, 0x70, 0x6F38 },
		{ 0x2804, { THUMB_CMP, 0, 0, 4 }, 5, 0x2805 },
		{ 0x3901, { THUMB_SUBS, 1, 0, 1 }, 2, 0x3902 },
		{ 0x6048, { THUMB_STR, 0, 1, 4 }, 0x7C, 0x67C8 },
		{ 0x7030, { THUMB_STRB, 0, 6, 0 }, 31, 0x77F0 },
		{ 0x7868, { THUMB_LDRB, 0, 5, 1 }, 2, 0x78A8 },
		{ 0x8CA8, { THUMB_LDRH, 0, 5, 0x24 }, 0x3E, 0x8FE8 },
		{ 0x8008, { THUMB_STRH, 0, 1, 0 }, 2, 0x8048 },
		{ 0x4907, { THUMB_LDR_PC, 1, 0, 28 }, 1020, 0x49FF },
		/* (the sprite preload's id mask, 9 bits to 12: xvirus_grow.c) */
		{ 0x07D2, { THUMB_LSLS, 2, 2, 0x1F }, 0x1C, 0x0712 },
		{ 0x0DD2, { THUMB_LSRS, 2, 2, 0x17 }, 0x14, 0x0D12 },
		{ 0x1109, { THUMB_ASRS, 1, 1, 4 }, 8, 0x1209 },
	};
	for (size_t i = 0; i < sizeof ok / sizeof *ok; ++i) {
		uint16_t insn = ok[i].insn;
		ThumbImm got;
		CHECK(thumb_imm_decode(insn, ok[i].was.form, &got) && got.rd == ok[i].was.rd && got.rn == ok[i].was.rn && got.imm == ok[i].was.imm,
			"thumb: %04x read as its form", insn);
		CHECK(thumb_imm_patch(&insn, &ok[i].was, ok[i].imm) && insn == ok[i].now, "thumb: %04x patched to %04x, not %04x", ok[i].insn, insn, ok[i].now);
	}
	static const struct { uint16_t insn; ThumbImm was; uint16_t imm; } no[] = {
		{ 0x2007, { THUMB_ADDS, 0, 0, 7 }, 9 },      /* another form */
		{ 0x2007, { THUMB_MOVS, 1, 0, 7 }, 9 },      /* another register */
		{ 0x2007, { THUMB_MOVS, 0, 0, 8 }, 9 },      /* another immediate */
		{ 0x2007, { THUMB_MOVS, 0, 0, 7 }, 256 },    /* too big */
		{ 0x6EB8, { THUMB_LDR, 0, 6, 0x68 }, 0x70 }, /* another base */
		{ 0x6EB8, { THUMB_LDR, 0, 7, 0x68 }, 0x72 }, /* not a word's */
		{ 0x6EB8, { THUMB_LDR, 0, 7, 0x68 }, 0x80 }, /* too far */
		{ 0x6EB8, { THUMB_STR, 0, 7, 0x68 }, 0x70 }, /* a store */
		{ 0x6EB8, { THUMB_LDRB, 0, 7, 0x68 }, 0x70 },
		{ 0x7868, { THUMB_LDRB, 0, 5, 1 }, 32 },
		{ 0x8CA8, { THUMB_LDRH, 0, 5, 0x24 }, 0x25 },
		{ 0x4907, { THUMB_LDR_PC, 1, 0, 28 }, 1024 },
		{ 0x07D2, { THUMB_LSLS, 2, 2, 0x1F }, 32 },  /* a shift past 31 */
		{ 0x07D2, { THUMB_LSRS, 2, 2, 0x1F }, 0x1C }, /* lsls read as lsrs */
		{ 0x0DD2, { THUMB_LSRS, 2, 3, 0x17 }, 0x14 }, /* another register shifted */
		{ 0x2007, { THUMB_FORMS, 0, 0, 7 }, 9 },
	};
	for (size_t i = 0; i < sizeof no / sizeof *no; ++i) {
		uint16_t insn = no[i].insn;
		CHECK(!thumb_imm_patch(&insn, &no[i].was, no[i].imm) && insn == no[i].insn, "thumb: patch %zu of %04x taken (%04x)", i, no[i].insn, insn);
	}
	uint16_t insn = 0;
	static const ThumbImm misfit[] = { { THUMB_MOVS, 8, 0, 1 }, { THUMB_MOVS, 0, 1, 1 }, { THUMB_LDR, 0, 8, 4 } };
	for (size_t i = 0; i < sizeof misfit / sizeof *misfit; ++i)
		CHECK(!thumb_imm_encode(&misfit[i], &insn) && insn == 0, "thumb: register %zu that does not fit taken (%04x)", i, insn);
	int bad = 0;
	for (int f = 0; f < THUMB_FORMS; ++f)
		for (unsigned imm = 0; imm < 1024; ++imm)
			for (uint8_t rd = 0; rd < 8; ++rd)
				for (uint8_t rn = 0; rn < 8; ++rn) {
					ThumbImm in = { (ThumbForm)f, rd, rn, (uint16_t)imm }, back;
					if (!thumb_imm_encode(&in, &insn)) continue;
					if (!thumb_imm_decode(insn, in.form, &back) || back.rd != rd || back.rn != rn || back.imm != imm) ++bad;
					for (int g = 0; g < THUMB_FORMS; ++g)
						if (g != f && thumb_imm_decode(insn, (ThumbForm)g, &back)) ++bad;
				}
	CHECK(!bad, "thumb: %d immediates not there and back, or read as another form", bad);
}

/* Veneers: their bytes, a misaligned one refused, read back; a pool of
 * them, one per target, full at its room. */
static void test_thumb_veneers(void) {
	static const uint8_t want[THUMB_VENEER_SIZE] = { 0x03, 0xB4, 0x01, 0x48, 0x01, 0x90, 0x01, 0xBD, 0x81, 0x63, 0x01, 0x08 };
	uint8_t v[THUMB_VENEER_SIZE];
	uint32_t t = 0;
	CHECK(thumb_veneer(v, 0x08B31000, 0x08016381) && !memcmp(v, want, sizeof v), "thumb: a veneer's bytes");
	CHECK(thumb_veneer(v, 0x08B31000, 0x08016380) && !memcmp(v, want, sizeof v), "thumb: a veneer's target given without its Thumb bit");
	CHECK(thumb_veneer_target(v, &t) && t == 0x08016380, "thumb: a veneer's target read back (%08x)", t);
	CHECK(!thumb_veneer(v, 0x08B31002, 0x08016381), "thumb: a veneer off a word boundary");
	v[5] = 0x91;
	CHECK(!thumb_veneer_target(v, &t), "thumb: other bytes read as a veneer");

	uint8_t room[3 * THUMB_VENEER_SIZE];
	ThumbVeneers pool = { room, 0x08B31000, 3, 0 };
	uint32_t a = thumb_veneer_get(&pool, 0x08016381), b = thumb_veneer_get(&pool, 0x0801A152), a2 = thumb_veneer_get(&pool, 0x08016380);
	uint32_t c = thumb_veneer_get(&pool, 0x0801A15C), d = thumb_veneer_get(&pool, 0x0801A166);
	CHECK(a == 0x08B31000 && b == 0x08B3100C && a2 == a && c == 0x08B31018 && !d && pool.n == 3, "thumb: the pool (%08x %08x %08x %08x %08x, %d made)", a, b, a2,
		c, d, pool.n);
	CHECK(thumb_veneer_target(room + THUMB_VENEER_SIZE, &t) && t == 0x0801A152, "thumb: the pool's second veneer (%08x)", t);
	ThumbVeneers off = { room, 0x08B31002, 3, 0 };
	CHECK(!thumb_veneer_get(&off, 0x08016381) && off.n == 0, "thumb: a pool off a word boundary");
}

/* A virus family's recipe (issue #82, xvirus_recipe.h) holds together
 * before any ROM is read: the control's does, and each way of breaking a
 * copy of it is caught with its reason; the CRC32 the blocks are checked
 * by is zlib's. */
static bool recipe_refused(const XVirusFamily *f, const char *what) {
	char why[160] = "";
	bool ok = xvirus_recipe_ok(f, why, sizeof why);
	CHECK(!ok && why[0], "xvirus: a recipe with %s taken", what);
	return !ok;
}

static void test_xvirus_recipe(void) {
	const uint8_t digits[] = "123456789";
	CHECK(xvirus_crc32(digits, 9) == 0xCBF43926u && xvirus_crc32(digits, 0) == 0, "xvirus: CRC32 %08x", xvirus_crc32(digits, 9));
	char why[160] = "";
	const XVirusFamily *c = &xvirus_control;
	CHECK(xvirus_recipe_ok(c, why, sizeof why), "xvirus: the control's recipe refused: %s", why);
	CHECK(c->ai == 32 && c->first_id == XV_FIRST_ID && c->nstates == 13 && c->ncalls == 32 && c->ice == XV_ICE_OWN,
		"xvirus: the control is AI %d from id %#x", c->ai, c->first_id);
	/* (its code and data: every halfword of its block code or one range of data) */
	const XvBlock *b = &c->blocks[0];
	int code = 0, data = 0;
	for (uint32_t a = b->start; a < b->end; a += 2) xvirus_is_code(c, a) ? ++code : ++data;
	CHECK(code * 2 == 1276 && xvirus_block_of(c, b->end) == NULL && xvirus_data_at(c, 0x0810B024) && !xvirus_is_code(c, 0x0810B026),
		"xvirus: the control's block holds %d bytes of code, %d of data", code * 2, data * 2);

	XVirusFamily f = *c;
	f.ai = 31;
	recipe_refused(&f, "one of BN6's own AI indexes");
	f = *c;
	f.ai = XV_AIS;
	recipe_refused(&f, "an AI index past the grown tables");
	f = *c;
	f.first_id = 0xBB;
	recipe_refused(&f, "enemy ids among BN6's own");
	f.first_id = XV_IDS - XV_VERSIONS + 1;
	recipe_refused(&f, "enemy ids past the grown ones");
	f.first_id = XV_IDS - XV_VERSIONS;
	f.ai = XV_AIS - 1;
	CHECK(xvirus_recipe_ok(&f, why, sizeof why), "xvirus: the last AI index and ids refused: %s", why);
	f = *c;
	f.home = XV_HOMES + 4;
	recipe_refused(&f, "a home off its slot");
	f = *c;
	f.ice = XV_ICE_MAX + 1;
	recipe_refused(&f, "an ice block past BN6's sizes");
	f.ice = -2;
	recipe_refused(&f, "an ice block of no size");
	XvBlock blocks[2] = { c->blocks[0], c->blocks[0] };
	f = *c;
	blocks[0].at = XV_CODE + 2;
	f.blocks = blocks;
	recipe_refused(&f, "a block moved off its word alignment");
	blocks[0] = c->blocks[0];
	blocks[1].start = b->end - 0x10;
	blocks[1].end = b->end + 0x10;
	blocks[1].at = XV_CODE + 0x1000;
	f.nblocks = 2;
	recipe_refused(&f, "two blocks over the same code");
	XvData data_bad[64];
	memcpy(data_bad, c->data, (size_t)c->ndata * sizeof *data_bad);
	f = *c;
	f.data = data_bad;
	data_bad[0].start = 0x0810B022;
	recipe_refused(&f, "a literal pool off a word boundary");
	data_bad[0] = c->data[0];
	data_bad[c->ndata] = (XvData){ 0x0810B5F0, 0x0810B5F4, XV_RAW };
	f.ndata = c->ndata + 1;
	recipe_refused(&f, "data past its block");
	data_bad[c->ndata] = (XvData){ 0x0810B020, 0x0810B02C, XV_RAW };
	recipe_refused(&f, "two ranges of data over one another");
	XvRef states[16];
	memcpy(states, c->states, (size_t)c->nstates * sizeof *states);
	f = *c;
	f.states = states;
	states[9] = (XvRef){ 0x0810B029, true };
	recipe_refused(&f, "a state of its own in its data");
	states[9] = (XvRef){ 0x0810AFEC, true };
	recipe_refused(&f, "a state of its own without the Thumb bit");
	states[9] = (XvRef){ 0x09000001, false };
	recipe_refused(&f, "a state past BN6's ROM");
	f = *c;
	f.nstates = 7;
	recipe_refused(&f, "fewer states than BN6's generic eight");
	XvPair calls[40];
	memcpy(calls, c->calls, (size_t)c->ncalls * sizeof *calls);
	f = *c;
	f.calls = calls;
	calls[3].to |= 1;
	recipe_refused(&f, "a call aimed at a Thumb bit");
	calls[3] = c->calls[3];
	calls[4].from = 0x0810B040;
	recipe_refused(&f, "a call into its own code");
	calls[4] = calls[5];
	recipe_refused(&f, "a call named twice");
	XvImm imm = { 0x0810B026, THUMB_MOVS, 0, 0, 1, 2 };
	f = *c;
	f.imms = &imm;
	f.nimms = 1;
	recipe_refused(&f, "an immediate in a literal pool");
}

/* BN5's CanGard's recipe (issue #82): whole before any ROM is read, its
 * two blocks' code and data as its research found them, its state table
 * BN6's twelve, its 39 calls; and each way of breaking what it draws
 * caught: a sprite out of the art's room or over another, an effect among
 * BN6's own, an attack's type twice, its struct1 laid out with a mode
 * past BN6's table */
static void test_xvirus_cangard(void) {
	char why[160] = "";
	const XVirusFamily *c = &xvirus_cangard;
	CHECK(xvirus_recipe_ok(c, why, sizeof why), "xvirus: CanGard's recipe refused: %s", why);
	CHECK(c->game == XROM_BN5_DS_US && c->src_ai == 14 && c->ai == 32 && c->first_id == XV_FIRST_ID && c->nstates == 12 &&
		c->ncalls == 39 && c->nimms == 5 && c->nsprites == 3 && c->traits.laid && c->traits.shadow && !c->traits.element,
		"xvirus: CanGard is AI %d from id %#x, %d states, %d calls", c->ai, c->first_id, c->nstates, c->ncalls);
	int code[2] = { 0, 0 };
	for (int i = 0; i < c->nblocks; ++i)
		for (uint32_t a = c->blocks[i].start; a < c->blocks[i].end; a += 2) code[i] += xvirus_is_code(c, a);
	/* (CanGard's 812 bytes less 142 of data: its state table's 40, 48 of jump tables, 28 of pools, 26 of numbers and
	 * padding; the reticle's 620 less 72: 24 of jump tables, 16 of pools, 32 of numbers and padding) */
	CHECK(code[0] * 2 == 670 && code[1] * 2 == 548, "xvirus: CanGard's blocks hold %d and %d bytes of code",
		code[0] * 2, code[1] * 2);
	CHECK(c->states[8].own && c->states[8].addr == 0x08109087 && !c->states[6].own && c->states[6].addr == 0x08016B37,
		"xvirus: CanGard's decide at 8, BN6's freeze at 6");
	/* (its BN5 state table is dead in the copy: one range, zeroed) */
	const XvData *st = xvirus_data_at(c, 0x08109000);
	CHECK(st && st->kind == XV_ZERO && st->start == 0x08109000 && st->end == 0x08109028, "xvirus: CanGard's BN5 state table zeroed");

	XVirusFamily f = *c;
	XvSprite sprites[3];
	memcpy(sprites, c->sprites, sizeof sprites);
	f.sprites = sprites;
	sprites[1].at = XV_CODE;
	recipe_refused(&f, "a sprite among the code");
	sprites[1] = c->sprites[1];
	sprites[2].at = sprites[1].at + 0x10;
	recipe_refused(&f, "two sprites in one room");
	sprites[2] = c->sprites[2];
	sprites[2].to_index = sprites[1].to_index;
	recipe_refused(&f, "two sprites at one number");
	sprites[2] = c->sprites[2];
	sprites[0].to_list = 4;
	recipe_refused(&f, "its battle sprite out of the viruses' list");
	sprites[0] = c->sprites[0];
	sprites[2].to_list = 6;
	recipe_refused(&f, "a sprite in a list not grown");
	sprites[2] = c->sprites[2];
	sprites[2].to_index = 0xFF;
	CHECK(xvirus_recipe_ok(&f, why, sizeof why), "xvirus: a sprite at the grown list's last number refused: %s", why);
	XvId fx = { 0x57, 0x61 };
	f = *c;
	f.effects = &fx;
	recipe_refused(&f, "an effect among BN6's own");
	XvType types[2] = { { 3, 0x25, XV_TYPE_MOVED }, { 3, 0x25, 0x4B } };
	f = *c;
	f.types = types;
	f.ntypes = 2;
	recipe_refused(&f, "one type named twice");
	types[1] = (XvType){ 3, 0x26, XV_T3_DISPATCH };
	recipe_refused(&f, "a type made the dispatch's own");
	types[1] = (XvType){ 2, 0x26, XV_TYPE_MOVED };
	recipe_refused(&f, "a type of a kind the dispatch has none of");
	types[1] = (XvType){ 1, 0x25, XV_TYPE_MOVED };
	CHECK(xvirus_recipe_ok(&f, why, sizeof why), "xvirus: one number of two kinds refused: %s", why);
	types[1] = (XvType){ 3, 0x26, 0x4B };
	CHECK(xvirus_recipe_ok(&f, why, sizeof why), "xvirus: a twin of BN6's refused: %s", why);
	/* (its reticle's spawn: the dispatch's spawner, never BN6's own nor another of the dispatch's) */
	XvPair calls[39];
	memcpy(calls, c->calls, sizeof calls);
	f = *c;
	f.calls = calls;
	for (int i = 0; i < c->ncalls; ++i)
		if (calls[i].from == BN5_SPAWN_3) calls[i].to = BN6_SPAWN_3;
	recipe_refused(&f, "its game's spawner aimed at BN6's");
	for (int i = 0; i < c->ncalls; ++i)
		if (calls[i].from == BN5_SPAWN_3) calls[i].to = XV_SPAWN_3_LAST;
	recipe_refused(&f, "its game's spawner aimed at another of the dispatch's");
	calls[0].to = XV_SPAWN_3;
	recipe_refused(&f, "a call of no spawner aimed at the dispatch's");
	/* (a mode past BN6's table is taken, BN6's record given XV_MODE_PAST: BN5's TestVirs and Tuby) */
	f = *c;
	f.traits.mode = 0x22;
	CHECK(xvirus_recipe_ok(&f, why, sizeof why), "xvirus: a mode past BN6's table refused: %s", why);
	CHECK(xvirus_list_slot(BN6_SPRITES_VIRUSES) == 0 && xvirus_list_slot(BN6_SPRITES_LIST5) == 3 && xvirus_list_slot(BN6_SPRITES_LIST3) == XV_LISTS_GROWN - 1 &&
		xvirus_list_slot(6) < 0,
		"xvirus: the grown lists' places");
}

/* BN5's families at fixed numbers, all at once (issue #82, the static
 * model): each recipe whole, and no two sharing an AI index, an enemy id,
 * a home, a byte of code or art past EMU_FREE, a sprite number, an effect
 * or an attack's type */
static bool spans_meet(uint32_t a, uint32_t alen, uint32_t b, uint32_t blen) { return a < b + blen && b < a + alen; }

static int static_clashes(const XVirusFamily *f, const XVirusFamily *g) {
	int bad = f->ai == g->ai || spans_meet((uint32_t)f->first_id, XV_VERSIONS, (uint32_t)g->first_id, XV_VERSIONS) ||
		spans_meet(f->home, XV_HOME_SIZE, g->home, XV_HOME_SIZE);
	for (int i = 0; i < f->nblocks; ++i)
		for (int k = 0; k < g->nblocks; ++k)
			bad += spans_meet(f->blocks[i].at, f->blocks[i].end - f->blocks[i].start, g->blocks[k].at, g->blocks[k].end - g->blocks[k].start);
	for (int i = 0; i < f->nsprites; ++i)
		for (int k = 0; k < g->nsprites; ++k)
			bad += spans_meet(f->sprites[i].at, f->sprites[i].room, g->sprites[k].at, g->sprites[k].room) ||
				(f->sprites[i].to_list == g->sprites[k].to_list && f->sprites[i].to_index == g->sprites[k].to_index);
	/* (an effect two families spawn, one number for one effect of their game's: Mettaur's 0x15, Billy's) */
	for (int i = 0; i < f->neffects; ++i)
		for (int k = 0; k < g->neffects; ++k) bad += f->effects[i].to == g->effects[k].to && f->effects[i].from != g->effects[k].from;
	/* (a type both move: two routines for one entry; or both name, with another twin; one moved by a family before the
	 * other, g, and shared by f, is one routine) */
	for (int i = 0; i < f->ntypes; ++i)
		for (int k = 0; k < g->ntypes; ++k) {
			const XvType *a = &f->types[i], *b = &g->types[k];
			if (a->kind != b->kind || a->from != b->from) continue;
			bool shared = (a->to == XV_TYPE_SHARED && b->to == XV_TYPE_MOVED) || (a->to == XV_TYPE_SHARED && b->to == XV_TYPE_SHARED);
			bad += !shared && (a->to == XV_TYPE_MOVED || a->to != b->to);
		}
	/* (a song slot, or a song's bytes over the other's art) */
	for (int i = 0; i < f->nsongs; ++i) {
		for (int k = 0; k < g->nsongs; ++k)
			bad += f->songs[i].slot == g->songs[k].slot ||
				spans_meet(f->songs[i].at, f->songs[i].room, g->songs[k].at, g->songs[k].room);
		for (int k = 0; k < g->nsprites; ++k) bad += spans_meet(f->songs[i].at, f->songs[i].room, g->sprites[k].at, g->sprites[k].room);
	}
	for (int i = 0; i < g->nsongs; ++i)
		for (int k = 0; k < f->nsprites; ++k) bad += spans_meet(g->songs[i].at, g->songs[i].room, f->sprites[k].at, f->sprites[k].room);
	return bad;
}

/* The tracks' recipes in their install order (xinstall.h): BN5's moved engine objects, the Navis, BN5's chips' code, the
 * families, the Souls' code. Whether a recipe of a track before track `track`'s recipe `at` (or one of that track's own before it) moves
 * the type kind:from (XV_TYPE_MOVED): the copy a recipe that shares it (XV_TYPE_SHARED) spawns */
enum { TRACK_OBJECTS, TRACK_NAVIS, TRACK_CHIPS, TRACK_FAMILIES, TRACK_SOULS };

static bool moves(const XVirusFamily *f, int kind, int from) {
	for (int u = 0; u < f->ntypes; ++u)
		if (f->types[u].kind == kind && f->types[u].from == from && f->types[u].to == XV_TYPE_MOVED) return true;
	return false;
}

static bool moved_before(int track, int at, int kind, int from) {
	bool found = track > TRACK_OBJECTS && moves(&xnavi_objects_bn5, kind, from);
	for (int k = 0; track >= TRACK_NAVIS && k < (track == TRACK_NAVIS ? at : xnavi_bn5_count) && !found; ++k) found = moves(&xnavi_bn5[k]->code, kind, from);
	for (int k = 0; track >= TRACK_CHIPS && k < (track == TRACK_CHIPS ? at : xchips_bn5_count) && !found; ++k) found = moves(&xchips_bn5[k].code, kind, from);
	for (int k = 0; track >= TRACK_FAMILIES && k < (track == TRACK_FAMILIES ? at : xvirus_bn5_count) && !found; ++k) found = moves(xvirus_bn5[k], kind, from);
	return found;
}

/* each type a recipe shares one a recipe before it in the install order moved */
static bool shared_moved_before(const XVirusFamily *f, int track, int at) {
	for (int t = 0; t < f->ntypes; ++t)
		if (f->types[t].to == XV_TYPE_SHARED && !moved_before(track, at, f->types[t].kind, f->types[t].from)) return false;
	return true;
}

/* each type a recipe moves one no recipe of an earlier track moved (one copy a type, issue #82's plan for its tracks: the
 * dispatch's MOVED entry the first install's; a later track shares it); the chips' units, one step, may each move one */
static bool moved_once(const XVirusFamily *f, int track) {
	for (int t = 0; t < f->ntypes; ++t)
		if (f->types[t].to == XV_TYPE_MOVED && track > TRACK_OBJECTS && moved_before(track, 0, f->types[t].kind, f->types[t].from)) return false;
	return true;
}

/* whether the Souls' code moves the type kind:from */
/* whether a recipe names its game's type `from` of `kind` (moved, or BN6's twin): the dispatch's number of it taken */
static bool names_type(const XVirusFamily *f, int kind, int from) {
	for (int i = 0; i < f->ntypes; ++i)
		if (f->types[i].kind == kind && f->types[i].from == from) return true;
	return false;
}

static bool soul_moves(int kind, int from) {
	for (int i = 0; i < soulcode_bn5.ntypes; ++i)
		if (soulcode_bn5.types[i].kind == kind && soulcode_bn5.types[i].type == from && soulcode_bn5.types[i].to == XV_TYPE_MOVED) return true;
	return false;
}

/* BN5's address bn5 at bn6 in a block of a track installed before the Souls' code: the moved objects', a Navi's, a
 * chips' unit's */
enum { NAVIS_SEEN = 64 };   /* (BN5's moved Navis looked through: every one, past XN_HOMES_MAX's room since MagnetMan) */

static bool copied_before(uint32_t bn5, uint32_t bn6) {
	const XVirusFamily *fs[1 + NAVIS_SEEN + XC_UNITS];
	int n = 0;
	fs[n++] = &xnavi_objects_bn5;
	for (int k = 0; k < xnavi_bn5_count && k < NAVIS_SEEN; ++k) fs[n++] = &xnavi_bn5[k]->code;
	for (int k = 0; k < xchips_bn5_count && k < XC_UNITS; ++k) fs[n++] = &xchips_bn5[k].code;
	for (int i = 0; i < n; ++i)
		for (int b = 0; b < fs[i]->nblocks; ++b)
			if (bn5 >= fs[i]->blocks[b].start && bn5 < fs[i]->blocks[b].end && bn6 == fs[i]->blocks[b].at + (bn5 - fs[i]->blocks[b].start))
				return true;
	return false;
}

/* the Souls' code, installed after every other track (xinstall.h): each type it moves one no track before it moved, each it
 * shares one moved before it, each of its routes another track's copy of the same BN5 address, each effect it shares
 * none of its own */
static void test_soulcode_shared(void) {
	const SoulCode *c = &soulcode_bn5;
	for (int i = 0; i < c->ntypes; ++i) {
		const SoulType *t = &c->types[i];
		bool before = moved_before(TRACK_SOULS, 0, t->kind, t->type);
		CHECK(t->to == XV_TYPE_SHARED ? before : (t->to != XV_TYPE_MOVED || !before), "souls' code: its type %d:%#x %s", t->kind, t->type,
			t->to == XV_TYPE_SHARED ? "shared, moved by no track before it" : "moved, where a track before it moved it");
	}
	for (int i = 0; i < c->nroutes; ++i)
		CHECK(copied_before(c->routes[i].bn5, c->routes[i].bn6), "souls' code: its route of BN5's %08x to %08x, no earlier track's copy",
			(unsigned)c->routes[i].bn5, (unsigned)c->routes[i].bn6);
	for (int i = 0; i < c->nshared_effects; ++i)
		for (int k = 0; k < c->neffects; ++k)
			CHECK(c->effects[k].to != c->shared_effects[i], "souls' code: effect %#x both shared and its own", c->shared_effects[i]);
}

static void test_xvirus_static(void) {
	char why[160] = "";
	/* (BN5's 25 families not BN6's by name, CanGard and Handi first: the static model's slots, issue #82's A2b) */
	CHECK(xvirus_bn5_count == 25 && xvirus_bn5[0]->src_ai == 14 && xvirus_bn5[1]->src_ai == 4, "xvirus: BN5's families listed (%d)", xvirus_bn5_count);
	for (int i = 0; i < xvirus_bn5_count; ++i) {
		const XVirusFamily *f = xvirus_bn5[i];
		CHECK(xvirus_recipe_ok(f, why, sizeof why) && f->game == XROM_BN5_DS_US, "xvirus: %s refused: %s", f->name, why);
		CHECK(f->ai == BN6_FAMILIES + i && f->first_id == XV_FIRST_ID + XV_VERSIONS * i && f->home == XV_HOMES + XV_HOME_SIZE * (uint32_t)i,
			"xvirus: %s off its slot %d", f->name, i);
		CHECK(shared_moved_before(f, TRACK_FAMILIES, i), "xvirus: %s shares a type no recipe before it moved", f->name);
		CHECK(moved_once(f, TRACK_FAMILIES), "xvirus: %s moves a type a track before it moved", f->name);
		for (int k = 0; k < i; ++k)
			CHECK(!static_clashes(f, xvirus_bn5[k]), "xvirus: %s and %s share numbers or room", xvirus_bn5[k]->name, f->name);
	}
	/* (BN4 Red Sun's whole families, tools/xrecipe_bn4.py's: each whole, past BN5's slots, sharing no number or room with
	 * BN5's or one another) */
	CHECK(xvirus_bn4_count >= 1 && !strcmp(xvirus_bn4[0]->name, "Billy (BN4's)"), "xvirus: BN4's families listed (%d)", xvirus_bn4_count);
	for (int i = 0; i < xvirus_bn4_count; ++i) {
		const XVirusFamily *f = xvirus_bn4[i];
		CHECK(xvirus_recipe_ok(f, why, sizeof why) && f->game == XROM_BN4_RED_SUN_US, "xvirus: %s refused: %s", f->name, why);
		CHECK(f->ai >= BN6_FAMILIES + xvirus_bn5_count, "xvirus: %s in BN5's slots", f->name);
		for (int k = 0; k < xvirus_bn5_count; ++k)
			CHECK(!static_clashes(f, xvirus_bn5[k]), "xvirus: %s and %s share numbers or room", xvirus_bn5[k]->name, f->name);
		for (int k = 0; k < i; ++k)
			CHECK(!static_clashes(f, xvirus_bn4[k]), "xvirus: %s and %s share numbers or room", xvirus_bn4[k]->name, f->name);
		/* (the types it moves at the dispatch's numbers BN4's take, apart from every BN5 track's) */
		for (int t = 0; t < f->ntypes; ++t)
			CHECK(f->types[t].of && !moved_before(TRACK_SOULS, 0, f->types[t].kind, f->types[t].from) && !soul_moves(f->types[t].kind, f->types[t].from),
				"xvirus: %s moves its type %d:%#x at a number a BN5 track moves", f->name, f->types[t].kind, f->types[t].from);
	}
	/* (BN6's thunder copied for BN4's families, xvirus_bn4_copy.h: code alone in the families' room, its init's r3 1 made 0,
	 * its block and its dispatch number apart from every BN4 family's) */
	{
		const XVirusFamily *c = &xvirus_bn4_bn6copy;
		static const XvRegion copy_room = XV_BN4_COPY_REGION;
		CHECK(xvirus_code_ok(c, &copy_room, why, sizeof why) && c->game == XV_GAME_BN6 && c->ntypes == 1, "xvirus: the thunder's copy refused: %s", why);
		bool r3 = false;
		for (int i = 0; i < c->nimms; ++i) r3 |= c->imms[i].at == 0x080CACD6u && c->imms[i].was == 1 && c->imms[i].now == 0;
		CHECK(r3, "xvirus: the thunder's copy passes BN6's r3");
		uint32_t lo = c->blocks[0].at, hi = (uint32_t)xvirus_bn4_bn6copy_veneers + 12u * (uint32_t)xvirus_bn4_bn6copy_nveneers;
		for (int i = 0; i < xvirus_bn4_count; ++i) {
			const XVirusFamily *f = xvirus_bn4[i];
			for (int b = 0; b < f->nblocks; ++b)
				CHECK(f->blocks[b].at >= hi || f->blocks[b].at + (f->blocks[b].end - f->blocks[b].start) <= lo, "xvirus: %s's code in the thunder's copy", f->name);
			for (int t = 0; t < f->ntypes; ++t)
				CHECK(f->types[t].kind != 3 || f->types[t].from != c->types[0].from, "xvirus: %s moves a type at the thunder copy's number", f->name);
		}
		/* (its number its own type's, 0x2A, which no BN5 track names in the dispatch's tables) */
		int k3 = c->types[0].kind, n3 = c->types[0].from;
		bool named = names_type(&xnavi_objects_bn5, k3, n3);
		for (int k = 0; k < xnavi_bn5_count; ++k) named |= names_type(&xnavi_bn5[k]->code, k3, n3);
		for (int k = 0; k < xchips_bn5_count; ++k) named |= names_type(&xchips_bn5[k].code, k3, n3);
		for (int k = 0; k < xvirus_bn5_count; ++k) named |= names_type(xvirus_bn5[k], k3, n3);
		for (int i = 0; i < soulcode_bn5.ntypes; ++i) named |= soulcode_bn5.types[i].kind == k3 && soulcode_bn5.types[i].type == n3;
		CHECK(!named, "xvirus: a BN5 track names %d:%#x, the thunder copy's number in the dispatch", k3, n3);
	}
	/* (the check sees a clash: CanGard against itself moved by a home and its ids) */
	XVirusFamily twin = xvirus_cangard;
	twin.ai = 33;
	twin.first_id = XV_FIRST_ID + XV_VERSIONS;
	twin.home = XV_HOMES + XV_HOME_SIZE;
	CHECK(static_clashes(&twin, &xvirus_cangard) > 0, "xvirus: two families' code and art in one place not seen");
	twin.nblocks = twin.nsprites = twin.neffects = twin.ntypes = 0;
	CHECK(!static_clashes(&twin, &xvirus_cangard), "xvirus: a family of other numbers and nothing to place taken for a clash");
	twin.first_id = XV_FIRST_ID + 5;
	CHECK(static_clashes(&twin, &xvirus_cangard) == 1, "xvirus: two families' ids over one another not seen");
}

/* BN5's Navis' recipes as installed (xnavi_bn5.c; docs/multirom/navis.md,
 * Transplanted Navis), each whole and apart from the others and from the
 * families: its AI index, ids, home and code its own; a sprite two Navis
 * draw at one place and number in both (the shared art), no other sprite's
 * place or number another's; an effect two Navis spawn one number, in the
 * Navis' range, and no number two effects' (a family's copy of the same
 * BN5 effect is the families' own number, issue #82's ranges a track each);
 * no type two recipes move, but one a family runs as the moved objects'
 * (XV_TYPE_SHARED); the moved objects' recipe whole, its type moved by it
 * alone, each type a Navi needs one it moves; the Navis' room laid out in
 * order */
static int navi_clashes(const XVirusFamily *f, const XVirusFamily *g, bool navis) {
	int bad = navis && (f->ai == g->ai || spans_meet(f->home, XV_HOME_SIZE, g->home, XV_HOME_SIZE));
	for (int i = 0; i < f->nblocks; ++i)
		for (int k = 0; k < g->nblocks; ++k)
			bad += spans_meet(f->blocks[i].at, f->blocks[i].end - f->blocks[i].start, g->blocks[k].at, g->blocks[k].end - g->blocks[k].start);
	for (int i = 0; i < f->nsprites; ++i)
		for (int k = 0; k < g->nsprites; ++k) {
			const XvSprite *a = &f->sprites[i], *b = &g->sprites[k];
			bool same = a->list == b->list && a->index == b->index && a->to_list == b->to_list && a->to_index == b->to_index && a->at == b->at &&
				a->room == b->room;
			bad += !same && (spans_meet(a->at, a->room, b->at, b->room) || (a->to_list == b->to_list && a->to_index == b->to_index));
		}
	/* (an effect two Navis spawn: one number for one BN5 effect; any two recipes: no number for two) */
	for (int i = 0; i < f->neffects; ++i)
		for (int k = 0; k < g->neffects; ++k) {
			bool to = f->effects[i].to == g->effects[k].to, from = f->effects[i].from == g->effects[k].from;
			bad += navis ? to != from : to && !from;
		}
	for (int i = 0; i < f->ntypes; ++i)
		for (int k = 0; k < g->ntypes; ++k) {
			const XvType *a = &f->types[i], *b = &g->types[k];
			bool shares = (a->to == XV_TYPE_MOVED && b->to == XV_TYPE_SHARED) || (a->to == XV_TYPE_SHARED && b->to == XV_TYPE_MOVED);
			bad += a->kind == b->kind && a->from == b->from && !shares && (a->to == XV_TYPE_MOVED || a->to != b->to);
		}
	return bad;
}

static void test_xnavi_static(void) {
	char why[160] = "";
	const XVirusFamily *o = &xnavi_objects_bn5;
	CHECK(XN_STUB_DS < XN_STUB_BUSTER && XN_STUB_BUSTER < XN_STUB_SIDES && XN_STUB_SIDES < XN_STUB_CHIPDATA && XN_STUB_CHIPDATA < XN_STUB_CLOUDS && XN_STUB_CLOUDS < XN_STUBS_END && XN_STUBS_END == XN_SEA && XN_SEA < XN_SEA_END && XN_SEA_END == XN_OBJECTS && XN_OBJECTS < XN_OBJECTS_END && XN_OBJECTS_END <= XN_CODE && XN_CODE < XN_ART &&
		XN_ART < XN_SHARED_ART && XN_SHARED_ART < XN_END && XN_END == XN_MORE && XN_MORE + 4 * XN_SLOT_CODE <= XN_MORE_ART &&
		XN_MORE_ART + 4 * XN_SLOT_ART <= XN_MORE_END && XN_MORE_END <= XN_DARK_RECORDS && XN_DARK_RECORDS + XN_DARK_IDS * 0x2Cu <= FREE_CHIP_CODE && XN_OBJECTS_HOME + XV_HOME_SIZE <= FREE_NAVI_CODE,
		"xnavi: the Navis' room out of order (the stubs, the sea's code, the moved objects, ..., the Darkloids' code, the Dark Soul's records)");
	CHECK(XN_TEAM_HOMES + XN_TEAM_SEATS * XV_HOME_SIZE <= XN_TEAM_CODE && XN_TEAM_CODE + XN_TEAM_SEATS * XN_TEAM_SLOT_CODE <= XN_TEAM_ART &&
		XN_TEAM_ART + XN_TEAM_SEATS * XN_SLOT_ART <= XN_TEAM_SHARED && XN_TEAM_SHARED < XN_TEAM_END && XN_TEAM_END <= FREE_TEAM_SPRITES &&
		XN_TEAM_MORE < XN_TEAM_MORE_END && (XN_TEAM_MORE >= FREE_TEAM_SPRITES_END || XN_TEAM_MORE_END <= XN_TEAM_HOMES) &&
		XN_SHARED_FOUR < XN_SHARED_FOUR_END,
		"xnavi: Team ProtoMan's room out of order (homes, code, art, the shared art's second room, then their sprites; the third and fourth rooms apart)");
	/* (Team ProtoMan's seats, BN5's AI 1-6: AI 26-31, apart from the control's 25 and every other's; ids apart from BN6's,
	 * which end at 0x1C3, the families' and BN4's Navis', and from every other seat's) */
	for (int n = 1; n <= 6; ++n) {
		int id = XN_ID_OF(n), seat = XN_SEAT(n);
		CHECK(seat == 10 + n && XN_AI_OF(n) == XN_FIRST_AI + n && XN_AI_OF(n) < XN_AI_OF(BN5_NAVI_COLONEL) && XN_KIND_OF(n) < 64,
			"xnavi: Team ProtoMan's AI %d off its seat", n);
		CHECK(id >= BN6_ENEMY_IDS_COUNT && ((id >= XN_FIRST_ID && id + 4 <= XN_IDS_END) ||
			(id >= XN_BN4_FIRST_ID + 4 * XN_BN4_SEATS && id + 4 <= XN_MORE_IDS_END)), "xnavi: Team ProtoMan's AI %d's ids from %#x", n, id);
		for (int m = 1; m <= 18; ++m)
			CHECK(m == n || (XN_ID_OF(m) + 4 <= id || id + 4 <= XN_ID_OF(m)), "xnavi: AI %d's ids meet AI %d's", n, m);
	}
	/* (LarkMan's, GridMan's and Bass's seats, BN5's AI 17-19: seats 17-19, AI 43-45 between the Darkloids' and BN4's, ids past
	 * Team ProtoMan's last two, apart from every other seat's) */
	for (int n = 17; n <= 19; ++n) {
		int id = XN_ID_OF(n);
		CHECK(XN_SEAT(n) == n && XN_AI_OF(n) == XN_NEBULA_FIRST_AI + n - 17 && XN_AI_OF(n) > XN_AI_OF(BN5_NAVI_COSMOMAN) &&
			XN_AI_OF(n) < XN_BN4_FIRST_AI && XN_KIND_OF(n) < 64, "xnavi: AI %d off its seat", n);
		CHECK(id >= XN_BN4_FIRST_ID + 4 * XN_BN4_SEATS && id + 4 <= XN_MORE_IDS_END, "xnavi: AI %d's ids from %#x", n, id);
		for (int m = 1; m <= 16; ++m)
			CHECK(XN_ID_OF(m) + 4 <= id || id + 4 <= XN_ID_OF(m), "xnavi: AI %d's ids meet AI %d's", n, m);
	}
	CHECK(XN_NEBULA_HOMES + XN_NEBULA_SEATS * XV_HOME_SIZE <= XN_NEBULA_CODE && XN_NEBULA_CODE + XN_NEBULA_SEATS * XN_NEBULA_SLOT_CODE <= XN_NEBULA_ART &&
		XN_NEBULA_ART + XN_NEBULA_SEATS * XN_SLOT_ART <= FREE_NEBULA_SPRITES, "xnavi: LarkMan's and GridMan's room out of order (homes, code, art, the sprite)");
	CHECK(XN_BASS_HOME + XV_HOME_SIZE <= XN_BASS_CODE && XN_BASS_CODE < XN_BASS_ART && XN_BASS_ART + XN_SLOT_ART <= FREE_BASS_NAVI_ART_END &&
		XN_ID_OF(BN5_NAVI_BASS) == 0x3F4 && XN_AI_OF(BN5_NAVI_BASS) == 45, "xnavi: Bass's room or numbers out of order (home, code, art; ids 0x3F4, AI 45)");
	CHECK(xnavi_objects_ok(o, why, sizeof why), "xnavi: the moved objects' recipe refused: %s", why);
	CHECK(xnavi_recipe_ok(&xnavi_control, why, sizeof why), "xnavi: the control's recipe refused: %s", why);
	/* (a floor, as the registry's chips that play below: a Navi moved adds a row to the table and changes no line
	 * here, which every branch that moved one rewrote, 11 times in a month; the rows are held one by one) */
	CHECK(xnavi_bn5_count >= 17, "xnavi: BN5's Navis listed (%d, no fewer than 17)", xnavi_bn5_count);
	CHECK(xnavi_bn5_count <= NAVIS_SEEN, "xnavi: BN5's Navis listed (%d) within the tests' NAVIS_SEEN", xnavi_bn5_count);
	for (int i = 0; i < xnavi_bn5_count; ++i) {
		const XNavi *n = xnavi_bn5[i];
		const XVirusFamily *f = &n->code;
		CHECK(xnavi_recipe_ok(n, why, sizeof why) && f->game == XROM_BN5_DS_US, "xnavi: %s refused: %s", f->name, why);
		CHECK(f->ai == XN_AI_OF(f->src_ai) && f->first_id == XN_ID_OF(f->src_ai), "xnavi: %s off its fixed numbers", f->name);
		for (int e = 0; e < f->neffects; ++e)
			CHECK(f->effects[e].to >= 0xA0 && f->effects[e].to <= 0xBF, "xnavi: %s's effect %#x past the Navis' 0xA0-0xBF", f->name, f->effects[e].to);
		for (int k = 0; k < i; ++k) {
			const XNavi *m = xnavi_bn5[k];
			CHECK(!navi_clashes(f, &m->code, true) && !spans_meet((uint32_t)f->first_id, (uint32_t)n->versions, (uint32_t)m->code.first_id, (uint32_t)m->versions),
				"xnavi: %s and %s share numbers or room", m->code.name, f->name);
		}
		for (int k = 0; k < xvirus_bn5_count; ++k) CHECK(!navi_clashes(f, xvirus_bn5[k], false), "xnavi: %s and %s share numbers or room", f->name, xvirus_bn5[k]->name);
		CHECK(!navi_clashes(f, o, false), "xnavi: %s and the moved objects share numbers or room", f->name);
		for (int k = 0; k < n->nneeds; ++k) {
			bool moved = false;
			for (int t = 0; t < o->ntypes; ++t) moved = moved || (o->types[t].kind == n->needs[k].kind && o->types[t].from == n->needs[k].from);
			CHECK(moved, "xnavi: %s needs the type %d:%#x, which the moved objects do not move", f->name, n->needs[k].kind, n->needs[k].from);
		}
	}
	for (int k = 0; k < xvirus_bn5_count; ++k) CHECK(!navi_clashes(o, xvirus_bn5[k], false), "xnavi: the moved objects and %s share numbers or room", xvirus_bn5[k]->name);
	/* (the check sees a clash: a Navi against itself, its code, effects and types in one place twice) */
	CHECK(xnavi_bn5_count < 1 || navi_clashes(&xnavi_bn5[0]->code, &xnavi_bn5[0]->code, true) > 0, "xnavi: one Navi's room twice not seen");
}

/* The free space's plan (free_space.h; docs/engine/emulation/memory.md, Memory the
 * engine writes and BN6's RAM): every writer's region in order and apart,
 * inside the ROM copy past the game's 8 MB; each of issue #82's installers'
 * own layout inside its region (the families' room and the families, the
 * chip registry, the lava and sea); BN6's RAM the plan gives them, its parts
 * in order and apart, the pack's extension and the dispatch's side tables
 * where the plan puts them */
typedef struct { const char *what; uint32_t at, end; } Region;

/* each region not empty, inside [lo, hi), and past the one before it */
static void regions_apart(const char *plan, const Region *r, int n, uint32_t lo, uint32_t hi) {
	for (int i = 0; i < n; ++i)
		CHECK(r[i].at < r[i].end && r[i].at >= lo && r[i].end <= hi && (!i || r[i].at >= r[i - 1].end),
			"%s: %s %08x-%08x is empty, outside %08x-%08x or over %s", plan, r[i].what, (unsigned)r[i].at, (unsigned)r[i].end, (unsigned)lo,
			(unsigned)hi, i ? r[i - 1].what : "nothing");
}

/* The plan's tables (free_space.h, written from free_space.plan by
 * tools/free_space.py): its zones in order and apart inside [lo, hi), each
 * region inside its zone (a part inside its parent) and past the one before
 * it there; the problems found, told unless `quiet` */
typedef struct { const char *what; uint32_t at, end; const char *parent, *zone; } PlanRegion;
typedef struct { const char *key; uint32_t at, end; } PlanZone;
#define PLAN_REGION(name, at, end, parent, zone) { name, at, end, parent, zone },
#define PLAN_ZONE(key, at, end) { key, at, end },

/* the zone or parent a region lies in, and the region before it there */
static bool plan_within(const PlanRegion *r, int i, const PlanZone *z, int nz, uint32_t *at, uint32_t *end, int *before) {
	const char *in = NULL;
	for (int k = 0; k < nz; ++k)
		if (!strcmp(z[k].key, r[i].zone)) *at = z[k].at, *end = z[k].end, in = z[k].key;
	for (int j = 0; *r[i].parent && j < i; ++j)
		if (!strcmp(r[j].what, r[i].parent)) *at = r[j].at, *end = r[j].end, in = r[j].what;
	*before = -1;
	for (int j = 0; j < i; ++j)
		if (!strcmp(r[j].zone, r[i].zone) && !strcmp(r[j].parent, r[i].parent)) *before = j;
	return in != NULL;
}

static int plan_problems(const char *plan, const PlanRegion *r, int n, const PlanZone *z, int nz, uint32_t lo, uint32_t hi, bool quiet) {
	int bad = 0;
	for (int k = 0; k < nz; ++k)
		if (!(z[k].at < z[k].end && z[k].at >= lo && z[k].end <= hi && (!k || z[k].at >= z[k - 1].end))) {
			if (!quiet) printf("  %s: zone %s %08x-%08x is empty, outside %08x-%08x or over the one before\n", plan, z[k].key, (unsigned)z[k].at, (unsigned)z[k].end, (unsigned)lo, (unsigned)hi);
			++bad;
		}
	for (int i = 0; i < n; ++i) {
		uint32_t at = 0, end = 0;
		int before;
		bool in = plan_within(r, i, z, nz, &at, &end, &before);
		if (!in || !(r[i].at < r[i].end && r[i].at >= at && r[i].end <= end && (before < 0 || r[i].at >= r[before].end))) {
			if (!quiet) printf("  %s: %s %08x-%08x is empty, outside its zone or parent %08x-%08x, or over %s\n", plan, r[i].what, (unsigned)r[i].at, (unsigned)r[i].end, (unsigned)at, (unsigned)end, before < 0 ? "nothing" : r[before].what);
			++bad;
		}
	}
	return bad;
}

static void test_free_space(void) {
	static const PlanRegion rom[] = { FREE_SPACE_ROM(PLAN_REGION) }, ram[] = { FREE_SPACE_RAM(PLAN_REGION) };
	static const PlanZone romz[] = { FREE_SPACE_ROM_ZONES(PLAN_ZONE) }, ramz[] = { FREE_SPACE_RAM_ZONES(PLAN_ZONE) };
	CHECK(!plan_problems("the free space", rom, (int)(sizeof rom / sizeof *rom), romz, (int)(sizeof romz / sizeof *romz), EMU_FREE, FREE_END, false),
		"free space: the plan's regions in the ROM copy not whole");
	CHECK(!plan_problems("BN6's RAM", ram, (int)(sizeof ram / sizeof *ram), ramz, (int)(sizeof ramz / sizeof *ramz), 0x02010CDCu, 0x02040000u, false),
		"free space: the plan's regions in BN6's RAM not whole");
	/* (the cart's save RAM: between BN6's save and its three small blocks, bn6_chips.h's BN6_SAVE_*) */
	static const PlanRegion save[] = { FREE_SPACE_SAVE(PLAN_REGION) };
	static const PlanZone savez[] = { FREE_SPACE_SAVE_ZONES(PLAN_ZONE) };
	CHECK(!plan_problems("the save RAM", save, (int)(sizeof save / sizeof *save), savez, (int)(sizeof savez / sizeof *savez),
		BN6_SAVE_MAIN + BN6_SAVE_MAIN_SIZE, BN6_SAVE_BLOCK_1, false), "free space: the plan's regions in the cart's save RAM not whole");
	/* (the check sees a region over the one before it, one outside its zone and a part outside its parent) */
	const PlanRegion wrong[] = { { "a", 0x100, 0x200, "", "z" }, { "b", 0x1F0, 0x300, "", "z" }, { "c", 0x300, 0x500, "", "z" },
		{ "d", 0x380, 0x480, "c", "z" }, { "e", 0x480, 0x600, "c", "z" } };
	const PlanZone zone[] = { { "z", 0x100, 0x400 } };
	CHECK(plan_problems("a plan made wrong", wrong, 5, zone, 1, 0, 0x1000, true) == 3, "free space: a plan's three faults not all seen");
	/* (and at run time, free_space_watch.c: a write inside a region passes, one past its end is told) */
	free_space_quiet(true);
	int strays = free_space_strays();
	CHECK(free_space_write(FREE_TALK, 0x2000u) && free_space_write(0x02000000u, 0x100u) && free_space_write(FREE_NAVI_ROOM + 0x10u, 0x100u) &&
		!free_space_write(FREE_TALK, 0x2001u) && !free_space_write(FREE_RECORDS_END, 1) && free_space_strays() == strays + 2,
		"free space: a write past its region's end not told");
	CHECK(free_space_region(FREE_NAVI_ROOM + 4u) && !strcmp(free_space_region(FREE_NAVI_ROOM + 4u), "FREE_NAVI_ROOM") &&
		!free_space_region(FREE_RECORDS_END) && !free_space_region(EMU_FREE - 1u), "free space: a place's region not the innermost");
	free_space_quiet(false);
	CHECK(FREE_SOULS_ART_END <= FREE_TAIL, "free space: the Souls' art past %08x, the free tail's start", (unsigned)FREE_TAIL);
	CHECK(FREE_TAIL <= FREE_BN4_NAVIS, "free space: BN4's Navis' room before the free tail");
	CHECK(FREE_BRACKET_FACES - FREE_BN4_NAVI_SPRITE >= 61040u, "free space: BN4's Navis' sprite room holds Duo's, the largest");
	/* (the world's regions sized by what they hold, 13 November 2026: docs/engine/emulation/free-space.md, The measured pass) */
	CHECK(FREE_SONGS_END - FREE_SONGS >= 472944u + 472944u / 4, "free space: the songs' room holds every theme and listed sound, a quarter to spare");
	CHECK(FREE_XNAVIS_END - FREE_XNAVIS >= 85472u + 85472u / 4 + 0x12000u, "free space: the Navis' room holds the areas' and the objects', a quarter to spare, and a guardian");
	CHECK(FREE_BACKDROPS_END - FREE_BACKDROPS >= 2 * 44240u && FREE_MAP_BACKDROPS_END - FREE_MAP_BACKDROPS >= 88976u + 88976u / 4,
		"free space: the backgrounds' rooms hold every area's");
	CHECK(FREE_XAREA_END - FREE_XAREA >= 59876u + 59876u / 4, "free space: an area's room holds the largest tile set and colours, BN4's Undernet's");
	/* (a BN4 Navi chip's Navi's own rooms, xnavi_bn4_chip.h: the sprite's holds the largest of the moved Navis', GutsMan's
	 * 60,988 bytes; the art's holds every installed Navi's layout of the battle's room, at the same offsets) */
	uint32_t art4 = 0;
	for (int i = 0; i < xnavi_bn4_count; ++i) {
		const XVirusFamily *f = &xnavi_bn4[i]->code;
		for (int k = 0; k < f->nsprites; ++k)
			if (f->sprites[k].at >= XN_BN4_ART && f->sprites[k].at < XN_BN4_END && f->sprites[k].at + f->sprites[k].room - XN_BN4_ART > art4)
				art4 = f->sprites[k].at + f->sprites[k].room - XN_BN4_ART;
		for (int k = 0; k < f->nsongs; ++k)
			if (f->songs[k].at >= XN_BN4_ART && f->songs[k].at < XN_BN4_END && f->songs[k].at + f->songs[k].room - XN_BN4_ART > art4)
				art4 = f->songs[k].at + f->songs[k].room - XN_BN4_ART;
	}
	CHECK(XN_BN4_CHIP_SPRITE_SIZE >= 65464u && art4 && art4 <= XN_BN4_CHIP_ART_END - XN_BN4_CHIP_ART && art4 <= XN_BN4_END - XN_BN4_ART &&
		XN_BN4_HELD + XN_BN4_HELD_WITH < XN_BN4_CODE && XN_BN4_HELD >= XN_BN4_ARTS + XN_BN4_SEATS,
		"free space: a BN4 Navi chip's Navi's rooms hold Bass's sprite and the largest Navi's art (%#x of %#x)", (unsigned)art4,
		(unsigned)(XN_BN4_CHIP_ART_END - XN_BN4_CHIP_ART));
	int navi4 = 0;
	for (int i = 0; i < xchips_bn4_count; ++i) {
		const XChipUnit *u = &xchips_bn4[i];
		if (u->kind != XCHIP_NAVI) continue;
		const XChipReg4 *row = NULL;
		for (int k = 0; k < xreg4_count && !row; ++k)
			if ((xreg4_rows[k].how == XREG_MOVED || xreg4_rows[k].how == XREG_PA) &&
				xreg4_rows[k].twin && xreg4_rows[k].sub == u->number) row = &xreg4_rows[k];
		bool seat = false;
		for (int k = 0; k < xnavi_bn4_count; ++k) seat = seat || xnavi_bn4[k]->code.first_id == (int)(XN_BN4_FIRST_ID + 4u * (unsigned)(u->navis - 1));
		/* (or a sprite alone, a Navi no battle moved: the seat no moved Navi's, its number BN4's list 2's of the sprite) */
		bool lone = u->sprite && !seat && u->sprite == u->navis;
		navi4 += row && (seat || lone) && u->navis && u->number == XC4_FIRST_SUPPORT + u->bn5 && !u->share;
		CHECK(row && (seat || lone) && (!u->sprite || lone), "chips: BN4's Navi chip unit %s has a row that takes its number and an installed Navi at its seat, or a sprite alone at a seat no moved Navi has", u->code.name);
	}
	CHECK(navi4 >= 1, "chips: BN4's Navi chips' units, each with its row and its Navi (%d)", navi4);
	/* (a unit whose object sounds as it steps MegaMan in, XChipUnit.step_in: a Navi chip's alone, no wrapper's place taken
	 * twice, the slot one of the songs it copies) */
	int step_ins = 0;
	for (int i = 0; i < xchips_bn4_count; ++i) {
		const XChipUnit *u = &xchips_bn4[i];
		if (!u->step_in) continue;
		bool copied = false;
		for (int k = 0; k < u->nsongs; ++k) copied = copied || u->songs[k].slot == u->step_in;
		step_ins += u->kind == XCHIP_NAVI && !u->wait && copied;
		CHECK(u->kind == XCHIP_NAVI && !u->wait && copied, "chips: %s's step-in sound is a Navi chip's unit's, a song it copies", u->code.name);
	}
	CHECK(step_ins >= 1, "chips: a BN4 Navi chip's unit carries its object's step-in sound (GutPnch's, %d)", step_ins);
	/* (a unit whose object waits BN4's frames, XChipUnit.waits: a Navi chip's alone, its stubs in its home's states' place, so
	 * no misc wrapper, sound or actor's table of its own, and its waits past what BN6's counts take off them) */
	int waits = 0;
	for (int i = 0; i < xchips_bn4_count; ++i) {
		const XChipUnit *u = &xchips_bn4[i];
		if (!u->waits[0] && !u->waits[1] && !u->waits[2]) continue;
		CHECK(!u->waits[2] || (u->waits[0] == 0x1E && u->waits[2] == 0x1E), "chips: a third wait keeps BN6's outer counts");
		bool ok = u->kind == XCHIP_NAVI && !u->wait && !u->step_in && !u->code.nstates && u->waits[0] >= 2 && u->waits[1] >= 3;
		waits += ok;
		CHECK(ok, "chips: %s's waits are a Navi chip's unit's, its home's states' place its own", u->code.name);
	}
	CHECK(waits >= 1, "chips: a BN4 Navi chip's unit carries its object's waits (ColdMan's, %d)", waits);
	/* (a unit whose spawner is handed r3, XChipUnit.r3: a Navi chip's alone, its home's wrapper's place its own, his side
	 * RollAro's and 0 ColdMan's, his height) */
	int r3s[4] = { 0 };
	for (int i = 0; i < xchips_bn4_count; ++i) {
		const XChipUnit *u = &xchips_bn4[i];
		if (!u->r3) continue;
		bool ok = u->kind == XCHIP_NAVI && !u->wait && !u->step_in &&
			(u->r3 == XC4_R3_SIDE || u->r3 == XC4_R3_ZERO || u->r3 == XC4_R3_SIDE_XY);
		r3s[ok ? u->r3 : 0]++;
		CHECK(ok, "chips: %s's r3 wrapper (%d) is a Navi chip's unit's, its place no other wrapper's", u->code.name, u->r3);
	}
	CHECK(r3s[XC4_R3_SIDE] >= 1, "chips: a BN4 Navi chip's unit's spawner is handed its side (RollAro's, %d)", r3s[XC4_R3_SIDE]);
	CHECK(r3s[XC4_R3_ZERO] >= 1, "chips: a BN4 Navi chip's unit's spawner is handed r3 0, his height (ColdMan's, %d)", r3s[XC4_R3_ZERO]);
	CHECK(r3s[XC4_R3_SIDE_XY] >= 1, "chips: a BN4 Navi chip's unit's spawner is handed his panel joined and his side (MetalMan's, %d)",
		r3s[XC4_R3_SIDE_XY]);
	/* (a unit whose object steps MegaMan in at once, XChipUnit.in_now: a Navi chip's alone, no waits' stubs in its home's place) */
	int in_now = 0;
	for (int i = 0; i < xchips_bn4_count; ++i) {
		const XChipUnit *u = &xchips_bn4[i];
		if (!u->in_now) continue;
		bool ok = u->kind == XCHIP_NAVI && !u->wait && !u->step_in && !u->waits[0] && !u->code.nstates;
		in_now += ok;
		CHECK(ok, "chips: %s steps MegaMan in at once as a Navi chip's unit, its home's place its own", u->code.name);
	}
	CHECK(in_now >= 1, "chips: a BN4 Navi chip's unit steps MegaMan in at once (MetalMan's, %d)", in_now);
	CHECK(FREE_BN4_NAVI_ART < FREE_BRACKET_FACES && FREE_BRACKET_FACES < FREE_BRACKET && FREE_BRACKET_END <= FREE_LIB_TEAM,
	      "free space: the bracket's faces and room after BN4's Navis' art, before the teammates'");
	CHECK(FREE_END == 0x08000000u + EMU_ROM_SIZE, "free space: its end %08x, not the copy's", (unsigned)FREE_END);
	/* (the families' room, xvirus_grow.c: BN6's tables grown and the second-level dispatch) */
	const Region room[] = {
		{ "the per-family tables", XV_GROWN, XV_GROWN + XV_TABLES * XV_STEP }, { "the ice sizes", XV_ICE, XV_ICE + XV_AIS },
		{ "the tables by AI index", XV_PER_AI, XV_PER_AI + 3 * XV_STEP }, { "sprite list 3", XV_LIST3, XV_LIST3 + XV_STEP },
		{ "sprite lists 1, 2, 4 and 5", XV_LISTS, XV_LISTS + (XV_LISTS_GROWN - 1) * XV_STEP },
		{ "the effects", XV_EFFECTS, XV_EFFECTS + 4u * XV_EFFECTS_MAX }, { "the kinds' types", XV_TYPES, XV_TYPES + 3 * XV_STEP },
		{ "the enemy ids", XV_IDS_AT, XV_IDS_AT + 3u * XV_IDS }, { "the reward rows", XV_ROWS, XV_ROWS + 2u * ENEMY_DROPS * XV_IDS },
		{ "the ids' names", XV_NAMES, XV_NAMES + XV_NAMES_ROOM },
		{ "MOVED", XV_MOVED_TABLES, XV_MOVED_TABLES + XV_DISPATCH_KINDS * XV_STEP },
		{ "TWIN", XV_TWIN_TABLES, XV_TWIN_TABLES + XV_DISPATCH_KINDS * 0x100u }, { "the dispatch's code", XV_STUBS, XV_STUBS_END },
		{ "the families' pre-steps", XV_PRESTEP, XV_PRESTEP + 4u * XV_AIS },
	};
	CHECK(XV_AT == FREE_VIRUS_ROOM, "free space: the families' room at %08x", (unsigned)XV_AT);
	regions_apart("the families' room", room, (int)(sizeof room / sizeof *room), FREE_VIRUS_ROOM, FREE_FAMILIES);
	const Region fam[] = {
		{ "the homes", XV_HOMES, XV_HOMES + XV_FAMILIES * XV_HOME_SIZE }, { "the code", XV_CODE, XV_ART }, { "the art", XV_ART, XV_ART_END },
		{ "the arm points", XV_ARMS, XV_ARMS + XV_LIST_MAX * BN6_ARM_VIRUS_SIZE },
	};
	regions_apart("the families", fam, (int)(sizeof fam / sizeof *fam), FREE_FAMILIES, FREE_CHIPS);
	const Region chips[] = {
		{ "the records", CHIPS_RECORDS, CHIPS_RECORDS + CHIPS_IDS * BN6_CHIP_RECORD_SIZE },
		{ "the names, 0-255", CHIPS_NAMES0, CHIPS_NAMES0 + CHIPS_NAMES_ROOM }, { "the names, 256-511", CHIPS_NAMES1, CHIPS_NAMES1 + CHIPS_NAMES_ROOM },
		{ "the names, 512-767", CHIPS_NAMES2, CHIPS_NAMES2 + CHIPS_NAMES_ROOM }, { "the names, 768-1023", CHIPS_NAMES3, CHIPS_NAMES3 + CHIPS_NAMES_ROOM },
		{ "the archives' words", CHIPS_TABLES, CHIPS_TABLES + 0x20u },
		{ "the descriptions, 0-255", CHIPS_DESCS0, CHIPS_DESCS0 + CHIPS_DESCS_ROOM },
		{ "the descriptions, 256-511", CHIPS_DESCS1, CHIPS_DESCS1 + CHIPS_DESCS_ROOM },
		{ "the descriptions, 512-767", CHIPS_DESCS2, CHIPS_DESCS2 + CHIPS_DESCS_ROOM },
		{ "the descriptions, 768-1023", CHIPS_DESCS3, CHIPS_DESCS3 + CHIPS_DESCS_ROOM },
		{ "the routines", CHIPS_CODE, CHIPS_CODE + 0x400u }, { "the art", CHIPS_ART, CHIPS_FREE_END },
	};
	CHECK(CHIPS_FREE == FREE_CHIPS, "free space: the chip registry at %08x", (unsigned)CHIPS_FREE);
	regions_apart("the chip registry", chips, (int)(sizeof chips / sizeof *chips), FREE_CHIPS, FREE_SOULS);
	const Region panels[] = {
		{ "the panels' flags", XP_FLAGS, XP_FLAGS + XPANEL_TYPES * 4 }, { "the lava's cooling", XP_STUB, XP_TILES },
		{ "the tile table", XP_TILES, XP_TILES + XP_TILES_SIZE }, { "the magnet's pull", XP_PULL, XP_PULL + 0x100 },
	};
	/* (BN6's 13 types, lava 13, sea 14, the magnet panel 15, BN4's Hole 16 and holding panel 17; a type past 31 would reach the flags' side bits,
	 * docs/rom/battle.md, BN6's panel types and who holds each) */
	CHECK(XP_AT == FREE_PANELS && XPANEL_LAVA == 13 && XPANEL_SEA == 14 && XPANEL_MAGNET == 15 && XPANEL_HOLE == 16 &&
		XPANEL_HOLDING == 17 && XPANEL_TYPES == XPANEL_HOLDING + 1 && XPANEL_TYPES <= 32 && XP_TILES_SIZE == XPANEL_TYPES * 6 * 32,
		"free space: the panels at %08x, %d types", (unsigned)XP_AT, XPANEL_TYPES);
	regions_apart("the lava and sea", panels, (int)(sizeof panels / sizeof *panels), FREE_PANELS, FREE_PANELS_END);
	/* (the Navis' room's battle sprites first, one copy for every track: the Navis' track's xnavi_sprites.c) */
	const Region navis[] = { { "the Navis' battle sprites", FREE_NAVI_SPRITES, FREE_NAVI_SPRITES_END } };
	regions_apart("the Navis' room", navis, 1, FREE_NAVIS, FREE_CHIP_CODE);
	CHECK(FREE_NAVI_SPRITES == FREE_NAVIS && FREE_NAVI_SPRITES_END - FREE_NAVI_SPRITES == 0x80000u, "free space: the Navis' sprites the room's first 0x80000");
	/* (the chips' code: BN6's attack families grown, its support and Navi routines grown, the units: xattack_grow.c, xchips_code.c) */
	const Region code[] = {
		{ "the attack families", FREE_ATTACK_FAMILIES, FREE_ATTACK_FAMILIES_END }, { "the support routines", XC_SUPPORT, XC_SUPPORT + 4u * XC_ROUTINES },
		{ "the Navi routines", XC_NAVI, XC_NAVI + 4u * XC_ROUTINES }, { "their stubs", XC_STUBS, XC_STUBS_END },
		{ "the helpers' code", XC_HELPERS, XC_POWERS }, { "the computed powers", XC_POWERS, XC_POWERS + 4u * 256u },
		{ "the units' homes", XC_HOMES, XC_HOMES + XC_HOME_SIZE * XC_UNITS }, { "the units' code", XC_CODE, XC_CODE_END }, { "what they draw", XC_ART, XC_END },
	};
	regions_apart("the chips' code", code, (int)(sizeof code / sizeof *code), FREE_CHIP_CODE, FREE_SOULS_ART);
	CHECK(XC_CODE_END == FREE_CHIP_CODE + 0x40000u && XC_ART == FREE_CHIP_CODE + 0xA0000u && XC_END == FREE_SOULS_ART,
		"free space: the chips' code to %08x, what they draw at %08x (the recipes' places, xchips_bn5.c)", (unsigned)XC_CODE_END, (unsigned)XC_ART);
	const Region attacks[] = { { "the table", XATTACK_TABLE, XATTACK_TABLE + 4u * XATTACK_COUNT }, { "its stub", XATTACK_STUB, XATTACK_STUB + 8u } };
	regions_apart("the attack families", attacks, 2, FREE_ATTACK_FAMILIES, FREE_ATTACK_FAMILIES_END);
	CHECK(XATTACK_FIRST + XATTACK_COUNT == 0x100 && XATTACK_BN6_END == BN6_ATTACK_FAMILY_FIRST + BN6_ATTACK_FAMILY_COUNT &&
		XATTACK_BN6_END <= XATTACK_CHIPS && XATTACK_CHIPS_END == XATTACK_SOULS && XATTACK_SOULS_END <= XATTACK_BN4 && XATTACK_BN4_END == 0x100,
		"free space: the attack families to CurAction 0xFF, BN6's, the chips', the Souls', BN4's chips' apart");
	/* (BN4's chips' units, xchips_bn4.h: an attack family's number one of BN4's own, each once; a registry row's `sub` from
	 * XREG4_FIRST_ATTACK names one, past every support and misc routine's number) */
	CHECK(XREG4_FIRST_ATTACK == XATTACK_BN4 && XC4_FIRST_ATTACK == XATTACK_BN4 && XC4_FIRST_SUPPORT + BN4_CHIP_ROUTINE_COUNT <= XREG4_FIRST_ATTACK &&
		XC4_FIRST_SUPPORT + BN4_MISC_ROUTINE_COUNT <= XREG4_FIRST_ATTACK, "chips' code: BN4's attack families' numbers past its support and misc routines'");
	for (int i = 0; i < xchips_bn4_count; ++i) {
		const XChipUnit *u = &xchips_bn4[i];
		if (u->kind != XCHIP_ATTACK) continue;
		/* (a BN4 family split by its subfamilies, tools/xchiprecipe_bn4.py ATTACK_SUBS: SeekBom's and DarkBomb's of the bombs'
		 * 0x09, each its state's copy in a home of its own at a number of its own) */
		int twice = 0;
		for (int k = 0; k < xchips_bn4_count; ++k)
			twice += xchips_bn4[k].kind == XCHIP_ATTACK && (xchips_bn4[k].number == u->number || (xchips_bn4[k].bn5 == u->bn5 && xchips_bn4[k].home == u->home));
		CHECK(u->number >= XATTACK_BN4 && twice == 1 && !u->share && u->bn5 >= 6, "chips' code: %s a family of BN4's chips' own numbers, once (%#x)",
			u->code.name, u->number);
	}
	for (int i = 0; i < xreg4_count; ++i) {
		const XChipReg4 *r = &xreg4_rows[i];
		if (r->how != XREG_MOVED || r->sub < XREG4_FIRST_ATTACK) continue;
		int units = 0;
		for (int k = 0; k < xchips_bn4_count; ++k) units += xchips_bn4[k].kind == XCHIP_ATTACK && xchips_bn4[k].number == r->sub;
		CHECK(units == 1, "registry: BN4's chip %d's family %#x a unit's", r->bn4, r->sub);
	}
	CHECK(XC_POWER_FIRST >= BN6_CHIP_POWERS_COUNT && XC_POWER_FIRST + BN5_CHIP_POWERS_COUNT <= 256 && XC_POWERS + 4u * 256u <= XC_HOMES,
		"free space: BN6's computed powers grown to 256, BN5's past BN6's own");
	CHECK(XREG4_POWER_FIRST == XC_POWER_FIRST + BN5_CHIP_POWERS_COUNT && XREG4_POWERS == BN4_CHIP_POWERS_COUNT && XREG4_POWER_FIRST + XREG4_POWERS <= 256,
		"free space: BN4's computed powers past BN5's in BN6's grown table, all of them within it");
	CHECK(xchips_bn4_powers_count == XREG4_POWERS, "BN4's computed powers: the units' table has an entry for each of BN4's (%d)", xchips_bn4_powers_count);
	CHECK(XC_FIRST_SUPPORT == BN6_CHIP_ROUTINE_COUNT && XC_FIRST_NAVI == BN6_NAVI_ROUTINE_COUNT && BN6_NAVI_ROUTINES == BN6_CHIP_ROUTINES + 4u * BN6_CHIP_ROUTINE_COUNT,
		"free space: the units' routines past BN6's own, its Navi chips' right after its support chips'");
	/* (the Souls' room, soul_room.h: each part of the Souls' install, the tracks' S2-S5) */
	const Region souls[] = {
		{ "UNITE's", SOULS_UNITE, SOULS_UNITE_END }, { "the stubs", SOULS_STUBS, SOUL_STUB_STRIKE_CHECK + 4 },
		{ "the unison's phases", SOULS_PHASES, SOULS_PHASES + 16 }, { "the veneers", SOULS_VENEERS, SOULS_VENEERS_END },
		{ "the hooks' Thumb", SOULS_THUMB, SOULS_THUMB_END },
		{ "the arm's rows by number", SOULS_ARM_OF, SOULS_ARM_OF_END },
		{ "the power attacks", SOULS_POWERS, SOULS_POWERS_END },
		{ "the faces", SOULS_FACES, SOULS_FACES_END }, { "the faces' palettes", SOULS_FACE_PALS, SOULS_FACE_PALS_END },
		{ "the loadouts", SOULS_LOADOUTS, SOULS_LOADOUTS_END }, { "Chaos Unison's Thumb", SOULS_CHAOS, SOULS_CHAOS_END },
		{ "the songs", SOULS_SONGS, SOULS_SONGS_END },
		{ "the code", SOULS_CODE, SOULS_CODE_END }, { "the attacks' sprites", SOULS_ART, SOULS_FACE_TILES },
		{ "the faces' tiles and digits", SOULS_FACE_TILES, SOULS_DIGITS_END }, { "list 0", SOULS_LIST0, SOULS_LIST0_END },
		{ "MegaMan in each Soul", SOULS_SPRITES, SOULS_SPRITES_END },
	};
	regions_apart("the Souls' room", souls, (int)(sizeof souls / sizeof *souls), FREE_SOULS, FREE_PANELS);
	/* (Team ProtoMan's Souls' room, soul_room.h: their code, art, sprites and loadouts, and the Souls' grown table Team
	 * Colonel's room had no space to grow: the arm's rows) */
	const Region team_souls[] = {
		{ "their code", SOULS_TEAM_CODE, SOULS_TEAM_CODE_END }, { "their attacks' sprites", SOULS_TEAM_ART, SOULS_TEAM_ART_END },
		{ "DS Cross sprites", SOULS_DS_BODY, SOULS_TEAM_SPRITES },
		{ "MegaMan in each of their Souls", SOULS_TEAM_SPRITES, SOULS_TEAM_SPRITES_END },
		{ "their six faces", SOULS_TEAM_FACES, SOULS_TEAM_FACES_END },
		{ "the arm's rows", SOULS_ARM_ROWS, SOULS_ARM_ROWS_END },
		{ "their loadouts", SOULS_TEAM_LOADOUTS, SOULS_TEAM_LOADOUTS_END },
		{ "the charge times", SOULS_CHARGES, SOULS_CHARGES_END }, { "their chaos power attacks", SOULS_TEAM_CHAOS, SOULS_TEAM_CHAOS_END },
		{ "their overlays' masks", SOULS_TEAM_OVERLAYS, SOULS_TEAM_OVERLAYS_END }, { "their hooks' Thumb", SOULS_TEAM_THUMB, SOULS_TEAM_THUMB_END },
		{ "MeddySoul's capsules", SOULS_CAPSULES, SOULS_CAPSULES_END },
		{ "UNITE pictures", SOULS_PICTURES, SOULS_TEAM_END },
	};
	regions_apart("Team ProtoMan's Souls' room", team_souls, (int)(sizeof team_souls / sizeof *team_souls), FREE_TEAM_SOULS, FREE_TEAM_SOULS_END);
	CHECK(SOULS_ARM_ROWS_END - SOULS_ARM_ROWS >= 0x44u * (3 + 6 + 6), "the Souls' grown arm rows: room for BN6's, Team Colonel's and Team ProtoMan's");
	CHECK(SOUL_POWER_TEAM == SOUL_POWER_FIRST + 8 + 3 + 6 + 12 && SOULS_CHARGES_END - SOULS_CHARGES == 10u * 0x100 &&
		SOULS_POWERS_END - SOULS_POWERS == 4u * 0x100, "the Souls' power attacks: Team ProtoMan's past Team Colonel's and BN4's twelve, both tables 256");
	/* (the hooks' Thumb: soulchips.c's, the counter's, ColonelSoul's, each apart) */
	const Region thumb[] = {
		{ "the chips' Thumb", SOULS_THUMB, SOULS_THUMB + 0x24 }, { "the counter's", SOUL_STUB_COUNTER, SOUL_STUB_COUNTER + 0x24 },
		{ "ColonelSoul's phases", SOULS_COLONEL, SOUL_COLONEL_DRAW }, { "his draw", SOUL_COLONEL_DRAW, SOUL_COLONEL_DRAW2 },
		{ "his draw on UNITE's", SOUL_COLONEL_DRAW2, SOUL_COLONEL_STRIKE }, { "his strike's block", SOUL_COLONEL_STRIKE, SOUL_COLONEL_UNDO },
		{ "his button's chip given back", SOUL_COLONEL_UNDO, SOULS_COLONEL_END },
	};
	regions_apart("the hooks' Thumb", thumb, (int)(sizeof thumb / sizeof *thumb), SOULS_THUMB, SOULS_THUMB_END);
	/* (FREE_SOULS_ART: tools/xsoul.py's sprites, then ColonelSoul's button's art, BN5's: its tiles by state, picture, palettes) */
	const Region art[] = {
		{ "the sprites", FREE_SOULS_ART, SOULS_COLONEL_ART }, { "the button's tiles", SOULS_COLONEL_ART, SOULS_COLONEL_INFO },
		{ "its picture", SOULS_COLONEL_INFO, SOULS_COLONEL_INFO_PAL }, { "its palettes", SOULS_COLONEL_INFO_PAL, SOULS_COLONEL_ART_END },
	};
	regions_apart("the Souls' art past their room", art, (int)(sizeof art / sizeof *art), FREE_SOULS_ART, FREE_SOULS_ART_END);
	CHECK(SOULS_COLONEL_INFO - SOULS_COLONEL_ART == 3 * 0x180 && SOULS_COLONEL_INFO_PAL - SOULS_COLONEL_INFO == 0x540 &&
		SOULS_COLONEL_NAME_PAL - SOULS_COLONEL_INFO_PAL == 0x20 && SOULS_COLONEL_ART_END - SOULS_COLONEL_NAME_PAL == 0x20 &&
		(SOULS_COLONEL_ART & 0x1F) == 0, "the Souls' art: ColonelSoul's button's parts as BN5's sizes, word-aligned");
	/* (each grown table's room for BN6's entries and the Souls': 14 sprites, 148 power attacks, 23 faces; six Souls, eleven
	 * power attacks, BN5's eleven digits; the effects the tracks' allocations give the Souls) */
	CHECK(SOULS_LIST0 + 4u * SOULS_LIST0_ENTRIES <= SOULS_LIST0_END && SOUL_LIST0_FIRST + 6 <= SOUL_LIST0_ART_FIRST &&
		SOULS_ARM_ROWS + 0x44u * (3 + 6) <= SOULS_ARM_ROWS_END && SOULS_POWERS + 4u * (SOUL_POWER_FIRST + 11) <= SOULS_POWERS_END &&
		SOULS_CHARGES + 10u * (SOUL_POWER_FIRST + 11) <= SOULS_CHARGES_END && SOULS_LOADOUTS + 6u * 6 <= SOULS_LOADOUTS_END &&
		SOULS_FACES + 4u * (SOUL_FACE_FIRST + 13) <= SOULS_FACES_END && SOULS_FACE_PALS + 0x20u * (SOUL_FACE_FIRST + 13) <= SOULS_FACE_PALS_END &&
		SOULS_FACE_TILES + 6u * 0x100 <= SOULS_DIGITS && SOULS_DIGITS + 11u * 0x80 <= SOULS_DIGITS_END && SOULS_DIGITS_END <= SOULS_ART_END &&
		SOUL_EFFECT_FIRST == 0xC0 && SOUL_EFFECT_LAST == 0xCF,
		"the Souls' room: a grown table's entries past its room");
	/* (BN6's RAM: its regions checked above, FREE_SPACE_RAM) */
	CHECK(BN6_PACK_EXT == RAM_PACK_EXT && BN6_PACK_EXT + 12u * (BN6_PACK_EXT_IDS - BN6_PACK_IDS) == RAM_PACK_EXT_END,
		"BN6's RAM: the pack's extension %08x-%08x", (unsigned)BN6_PACK_EXT, (unsigned)(BN6_PACK_EXT + 12u * (BN6_PACK_EXT_IDS - BN6_PACK_IDS)));
	CHECK(BN6_DISPATCH_SIDE == RAM_DISPATCH_SIDE && BN6_DISPATCH_SIDE + XV_DISPATCH_KINDS * BN6_DISPATCH_SIDE_STEP == RAM_COLONEL,
		"BN6's RAM: the dispatch's side tables at %08x", (unsigned)BN6_DISPATCH_SIDE);
	CHECK(BN6_DARK_LISTS == RAM_DARK_LISTS && RAM_DARK_LISTS + 2u * BN5_DARK_LIST_SIZE == RAM_NAVIS && BN6_COLONEL_SIDES == RAM_NAVIS &&
		BN6_DARK_AI_OWNER > BN6_COLONEL_SIDES && BN6_DARK_AI_POOL + 4u <= RAM_DARK_AI && BN6_DARK_AI == RAM_DARK_AI &&
		RAM_DARK_AI + BN5_AI_DATA_SIZE <= RAM_BATTLE,
		"BN6's RAM: the chip AI's lists at %08x, two sides, then Colonel's sides' bits, the Dark Soul's AI data", (unsigned)RAM_DARK_LISTS);
	CHECK(XSEA_MASK == RAM_SEA && XSEA_MARKERS + 32u * 4u <= XSEA_RAM_END && XSEA_RAM_END <= RAM_DARK_LISTS,
		"BN6's RAM: the sea's submerge at %08x-%08x", (unsigned)RAM_SEA, (unsigned)XSEA_RAM_END);
	CHECK(BN6_SOULS == RAM_SOULS && BN6_SOULS + BN6_SOULS_SIZE <= RAM_TEAM_TICK && 2 * BN6_SOULS_SIDE <= BN6_SOULS_SIZE,
		"BN6's RAM: the Souls' state at %08x, %#x bytes", (unsigned)BN6_SOULS, (unsigned)BN6_SOULS_SIZE);
}

/* BN5's chip AI's rooms in a NetBattle (darkinvs_room.h, issue #182): side
 * 1's player, side 0's partner and side 1's partner each a room of BN5's
 * size of his own, apart from each other and from side 0's player's block,
 * in BN6's AI data pool's last entries; taken only where no actor holds an
 * entry of it, a room's entries shared with an earlier room its own */
static void test_chip_ai_rooms(void) {
	const uint32_t pool_end = BN6_AI_POOL + BN6_AI_POOL_ENTRIES * BN6_AI_DATA_SIZE;
	CHECK(!darkinvs_room(0) && !darkinvs_room_entries(0), "chip AI rooms: side 0's player has a room (his block is RAM_PLAYER_AI)");
	for (unsigned a = 1; a < DARKINVS_SEATS; ++a) {
		uint32_t at = darkinvs_room(a);
		CHECK(at >= BN6_AI_POOL + 4 * BN6_AI_DATA_SIZE && at + BN5_AI_DATA_SIZE <= pool_end && !(at & 3),
			"chip AI rooms: seat %u's room %08x outside the pool's last four entries", a, (unsigned)at);
		CHECK(at + BN5_AI_DATA_SIZE <= RAM_PLAYER_AI || at >= RAM_PLAYER_AI_END, "chip AI rooms: seat %u's room over side 0's block", a);
		for (unsigned b = a + 1; b < DARKINVS_SEATS; ++b)
			CHECK(at + BN5_AI_DATA_SIZE <= darkinvs_room(b) || darkinvs_room(b) + BN5_AI_DATA_SIZE <= at, "chip AI rooms: seats %u and %u share bytes", a, b);
	}
	/* (a 1v1 NetBattle: its two MegaMen in entries 0 and 1) */
	uint32_t used = 0xC0000000u, rooms = 0, u, r;
	CHECK(darkinvs_room(2) == pool_end - BN5_AI_DATA_SIZE && darkinvs_room_entries(2) == 0x03000000u,
		"chip AI rooms: side 1's player's room not the pool's last two entries");
	CHECK(darkinvs_room_take(2, used, rooms, &u, &r) && u == 0xC3000000u && r == 0x03000000u, "chip AI rooms: side 1's player's room not taken");
	CHECK(!darkinvs_room_take(2, used | 0x01000000u, rooms, &u, &r), "chip AI rooms: a room taken over an actor's entry");
	/* (two a side: side 0's partner's room after side 1's player's, their shared entry the rooms' own) */
	used = 0xF3000000u;
	rooms = 0x03000000u;
	CHECK(darkinvs_room_take(1, used, rooms, &u, &r) && u == 0xF7000000u && r == 0x07000000u,
		"chip AI rooms: side 0's partner's room not taken beside side 1's player's");
	CHECK(darkinvs_room_take(3, u, r, &u, &r) && u == 0xFF000000u && r == 0x0F000000u, "chip AI rooms: side 1's partner's room not taken last");
	CHECK(!darkinvs_room_take(3, 0xF8000000u, 0, &u, &r), "chip AI rooms: side 1's partner's room over an actor's fifth entry");
}

/* The installers' claims (claims.h): an installer's own bytes again, its
 * neighbour's and a gap between pass; another's over them, nested or after,
 * and a hook outside any installer on an installer's bytes are told */
static void test_claims(void) {
	claims_reset();
	claims_quiet(true);
	claims_begin("a");
	CHECK(claims_note(0x08900000u, 0x10) && claims_note(0x08900010u, 4) && claims_note(0x08900004u, 2), "claims: an installer's own bytes refused");
	claims_begin("b");
	CHECK(claims_note(0x08900020u, 8), "claims: a neighbour's bytes past the first's refused");
	CHECK(!claims_note(0x08900012u, 4), "claims: a nested installer over the first's bytes not told");
	claims_end();
	CHECK(claims_note(0x08900040u, 4) && claims_who(0x08900040u) && !strcmp(claims_who(0x08900040u), "a"),
		"claims: the first installer's writes after the nested one's not its own");
	claims_end();
	CHECK(claims_note(0x08900000u, 0x100), "claims: a write outside any installer claimed");
	CHECK(!claims_hook(0x08900003u) && claims_hook(0x08900030u), "claims: a hook on an installer's bytes not told, or one beside them refused");
	CHECK(claims_who(0x08900030u) && !strcmp(claims_who(0x08900030u), CLAIMS_HOOKS) && !claims_who(0x08900038u),
		"claims: whose a byte is (%s)", claims_who(0x08900030u) ? claims_who(0x08900030u) : "no one's");
	CHECK(claims_overlaps() == 2, "claims: %d overlaps told, not 2", claims_overlaps());
	claims_reset();
	/* (past the 2048 ranges a list of that size kept, as a start with BN6, BN5 and BN4 makes 2585: each still kept and
	 * looked at, a write over the last told) */
	enum { MANY = 3000 };
	claims_begin("a");
	bool kept = true;
	for (uint32_t i = 0; i < MANY; ++i) kept = claims_note(0x08900000u + 4 * i, 2) && kept;
	claims_end();
	claims_begin("b");
	CHECK(kept && !claims_note(0x08900000u + 4 * (MANY - 1), 2) && claims_overlaps() == 1,
		"claims: a write over the %dth range not told (%d overlaps)", MANY, claims_overlaps());
	claims_end();
	CHECK(claims_who(0x08900000u + 4 * (MANY - 1)) && !strcmp(claims_who(0x08900000u + 4 * (MANY - 1)), "a"), "claims: the %dth range not kept", MANY);
	claims_reset();
	claims_quiet(false);
	CHECK(!claims_overlaps() && !claims_who(0x08900000u), "claims: not forgotten");
}

/* The second-level dispatch's numbers and code (issue #82,
 * xvirus_dispatch.h): BN5's seven spawners each to the dispatch's of its
 * kind and place, BN6's own and any other routine to none; its tables and
 * side tables by kind; and its code as the project encodes it, each
 * literal load reaching the word it names (run on the CPU in
 * tests/test_emu.c) */
static uint32_t stub_literal(const uint8_t *code, uint32_t at) {
	uint16_t op = get16(code + (at - XV_STUBS));
	uint32_t lit = ((at + 4) & ~3u) + 4u * (op & 0xFFu);
	return (op & 0xF800) == 0x4800 && lit + 4 <= XV_STUBS_END ? get32(code + (lit - XV_STUBS)) : 0;
}

/* The moved ranges a trace reads (xvirus_moved.h): all of them however many the installs move (the old list's 1024 overflowed
 * with BN4's Navis, dropping their last ranges from the traces), or none, said, where they were never kept: a player's run keeps
 * none, a reader never gets a part */
static void test_xvirus_moved(void) {
	enum { MANY = 3000 };   /* (past the old cap, and past the list's first room doubled twice) */
	unsetenv("CYBERWORLD_BTRACE");
	unsetenv("CYBERWORLD_XDRAWS");
	xvirus_moved_reset();
	int n = -1;
	xv_moved_add(0x08000000, 0x09000000, 4);
	CHECK(!xvirus_moved(&n) && n == 0, "the moved ranges never kept refuse a reader: n %d", n);
	xvirus_moved_reset();
	xvirus_moved_keep();
	const XvMoved *m = xvirus_moved(&n);
	CHECK(m && n == 0, "kept, none moved yet: an empty list, %d", n);
	for (uint32_t i = 0; i < MANY; ++i) xv_moved_add(0x08000000 + 8 * i, 0x09000000 + 4 * i, 2 + i);
	xv_moved_add(0x08000000 + 8, 0x09000000 + 4, 99);   /* (one held again: ignored) */
	m = xvirus_moved(&n);
	int wrong = 0;
	for (int i = 0; m && i < n; ++i)
		wrong += m[i].from != 0x08000000 + 8u * (uint32_t)i || m[i].to != 0x09000000 + 4u * (uint32_t)i || m[i].len != 2u + (uint32_t)i;
	CHECK(m && n == MANY && !wrong, "every range moved kept in order: %d of %d, %d wrong", n, MANY, wrong);
	xvirus_moved_reset();
}

static void test_xvirus_dispatch(void) {
	static const struct { uint32_t bn5, to; int kind; uint32_t bn6; } spawners[7] = {
		{ BN5_SPAWN_1, XV_SPAWN_1, 1, BN6_SPAWN_1 }, { BN5_SPAWN_1_LAST, XV_SPAWN_1_LAST, 1, BN6_SPAWN_1_LAST },
		{ BN5_SPAWN_1_LAST2, XV_SPAWN_1_LAST, 1, BN6_SPAWN_1_LAST }, { BN5_SPAWN_3, XV_SPAWN_3, 3, BN6_SPAWN_3 },
		{ BN5_SPAWN_3_LAST, XV_SPAWN_3_LAST, 3, BN6_SPAWN_3_LAST }, { BN5_SPAWN_3_FIRST, XV_SPAWN_3_FIRST, 3, BN6_SPAWN_3_FIRST },
		{ BN5_SPAWN_4, XV_SPAWN_4, 4, BN6_SPAWN_4 },
	};
	for (int i = 0; i < 7; ++i) {
		int kind = 0;
		uint32_t bn6 = 0, to = xvirus_dispatch_spawner(XROM_BN5_DS_US, spawners[i].bn5);
		CHECK(to == spawners[i].to && xvirus_dispatch_is_spawner(to, &kind, &bn6) && kind == spawners[i].kind && bn6 == spawners[i].bn6,
			"dispatch: BN5's spawner %08x to %08x (kind %d, BN6's %08x)", (unsigned)spawners[i].bn5, (unsigned)to, kind, (unsigned)bn6);
	}
	CHECK(!xvirus_dispatch_spawner(XV_GAME_BN6, BN6_SPAWN_3) && !xvirus_dispatch_spawner(XROM_BN5_DS_US, BN6_SPAWN_3) &&
		!xvirus_dispatch_spawner(XROM_BN5_DS_US, 0x08016C42), "dispatch: a spawner for BN6's own, or a routine of no spawn");
	CHECK(!xvirus_dispatch_is_spawner(XV_SPAWN_1 + 2, NULL, NULL) && !xvirus_dispatch_is_spawner(XV_STUB_NONE, NULL, NULL) &&
		!xvirus_dispatch_is_spawner(XV_SPAWN_1 + XV_SPAWNERS * XV_SPAWN_STEP, NULL, NULL), "dispatch: an address of no spawner taken for one");
	CHECK(xvirus_dispatch_type(1) == XV_T1_DISPATCH && xvirus_dispatch_type(3) == XV_T3_DISPATCH && xvirus_dispatch_type(4) == XV_T4_DISPATCH &&
		xvirus_dispatch_type(2) < 0, "dispatch: its types");
	CHECK(xvirus_dispatch_side(3) == BN6_DISPATCH_SIDE + BN6_DISPATCH_SIDE_STEP && xvirus_dispatch_moved_at(4, 0x10) ==
		XV_MOVED_TABLES + 2 * XV_STEP + 0x40 && xvirus_dispatch_twin_at(1, 0xFF) == XV_TWIN_TABLES + 0xFF && !xvirus_dispatch_twin_at(3, 0x100),
		"dispatch: its tables' places");
	/* (its places: the tables, then the code, short of the families' homes) */
	CHECK(XV_TWIN_TABLES >= XV_MOVED_TABLES + 3 * XV_STEP && XV_STUBS >= XV_TWIN_TABLES + 0x300 && XV_STUBS_END <= XV_HOMES &&
		XV_DISPATCH >= XV_NAMES + XV_NAMES_ROOM, "dispatch: its room");
	static uint8_t code[XV_STUBS_SIZE];
	xvirus_dispatch_code(code);
	CHECK(stub_literal(code, XV_STUB_NONE) == (BN6_OBJECT_FREE | 1) && get16(code + 2) == 0x4700, "dispatch: the stray's routine");
	for (int kind = 1; kind <= 4; ++kind) {
		uint32_t r = xvirus_dispatch_routine(kind);
		if (!r) continue;
		CHECK(get16(code + (r - XV_STUBS)) == 0x78E8 && stub_literal(code, r + 2) == xvirus_dispatch_side(kind) &&
			stub_literal(code, r + 8) == xvirus_dispatch_moved_at(kind, 0) && get16(code + (r + 0xC - XV_STUBS)) == 0x4700,
			"dispatch: kind %d's routine", kind);
	}
	for (int i = 0; i < 7; ++i) {
		uint32_t s = spawners[i].to;
		CHECK(get16(code + (s - XV_STUBS)) == 0xB501 && stub_literal(code, s + 2) == xvirus_dispatch_twin_at(spawners[i].kind, 0) &&
			get16(code + (s + 0xE - XV_STUBS)) == (0x2000 | (uint32_t)xvirus_dispatch_type(spawners[i].kind)) &&
			stub_literal(code, s + 0x10) == (spawners[i].bn6 | 1) && get16(code + (s + 0x12 - XV_STUBS)) == 0x46FE &&
			stub_literal(code, s + 0x1E) == xvirus_dispatch_side(spawners[i].kind) && get16(code + (s + 0x2A - XV_STUBS)) == 0xBD00,
			"dispatch: the spawner at %08x", (unsigned)s);
	}
	/* BN4's chips' page (xvirus_dispatch.h): the third kind's other dead type, a MOVED table and spawners of its own in the
	 * chips' region, clear of the art's room and of the misc routines' table */
	static uint8_t page[XC4_PAGE_CODE_SIZE];
	uint32_t psize = 0, pat = xvirus_dispatch4_code_at(&psize);
	xvirus_dispatch4_code(page);
	CHECK(pat == XC4_PAGE_CODE && psize == sizeof page && XC4_ROOM_SLOT(XC4_SLOTS) <= XC4_PAGE && XC4_PAGE_CODE + psize <= XC4_MISC &&
		xvirus_dispatch4_moved_at(0) == XC4_PAGE_MOVED && xvirus_dispatch4_moved_at(0xFF) + 4 == XC4_PAGE_CODE && !xvirus_dispatch4_moved_at(0x100),
		"dispatch: the page's room");
	CHECK(xvirus_dispatch_runs(3, XV_T3_DISPATCH) && xvirus_dispatch_runs(3, XV_T3_DISPATCH4) && !xvirus_dispatch_runs(1, XV_T3_DISPATCH4) &&
		!xvirus_dispatch_runs(4, XV_T3_DISPATCH4) && xvirus_dispatch_runs(4, XV_T4_DISPATCH) && !xvirus_dispatch_runs(3, 0x25) &&
		xvirus_dispatch_code_at(XV_STUBS) && xvirus_dispatch_code_at(XV_SPAWN4_3_FIRST + 2) && !xvirus_dispatch_code_at(XC4_PAGE_MOVED),
		"dispatch: the types that run by the side table, and its code's places");
	CHECK(get16(page) == 0x78E8 && get32(page + 0x10) == xvirus_dispatch_side(3) && get32(page + 0x14) == XC4_PAGE_MOVED &&
		get16(page + 0xC) == 0x4700, "dispatch: the page's routine");
	const struct { uint32_t at, bn4, bn6; } page_spawners[3] = {
		{ XV_SPAWN4_3, BN4_SPAWN_3, BN6_SPAWN_3 }, { XV_SPAWN4_3_LAST, BN4_SPAWN_3_LAST, BN6_SPAWN_3_LAST },
		{ XV_SPAWN4_3_FIRST, BN4_SPAWN_3_FIRST, BN6_SPAWN_3_FIRST },
	};
	for (int i = 0; i < 3; ++i) {
		const uint8_t *c = page + (page_spawners[i].at - XC4_PAGE_CODE);
		int kind = 0;
		uint32_t bn6 = 0;
		CHECK(xvirus_dispatch4_spawner(page_spawners[i].bn4) == page_spawners[i].at && xvirus_dispatch_is_spawner(page_spawners[i].at | 1, &kind, &bn6) &&
			kind == 3 && bn6 == page_spawners[i].bn6, "dispatch: the page's spawner for BN4's %08x", (unsigned)page_spawners[i].bn4);
		CHECK(get16(c) == 0xB501 && get16(c + 2) == (0x2000 | XV_T3_DISPATCH4) && get16(c + 6) == 0x46FE && get32(c + 0x20) == (page_spawners[i].bn6 | 1) &&
			get32(c + 0x24) == xvirus_dispatch_side(3) && get16(c + 0x1E) == 0xBD00, "dispatch: the page's spawner at %08x", (unsigned)page_spawners[i].at);
	}
	CHECK(!xvirus_dispatch4_spawner(BN4_SPAWN_4) && !xvirus_dispatch4_spawner(BN4_SPAWN_1) && !xvirus_dispatch4_spawner(BN6_SPAWN_3),
		"dispatch: the page's spawner for a routine of no third-kind spawn of BN4's");
}

/* The recipes tools/xrecipe.py writes (src/emu/xvirus_bn5.c, from the two
 * ROMs) against the ones the build installs (xvirus_families.c's xvirus_bn5,
 * made by hand and each compared frame by frame with BN5's own battle):
 * every field the same, the arrays whose order the install does not depend on
 * (data, calls, words, immediates, numbers, bytes, effects, types) as sets,
 * the rest (blocks, states, hooks, sprites, clones) in their order */
#define SAME_SET(A, NA, B, NB, EQ) same_set((A), (NA), (B), (NB), sizeof *(A), (EQ))
static bool same_set(const void *a, int na, const void *b, int nb, size_t size, bool (*eq)(const void *, const void *)) {
	if (na != nb) return false;
	for (int i = 0; i < na; ++i) {
		int in_a = 0, in_b = 0;
		for (int k = 0; k < na; ++k) in_a += eq((const char *)a + (size_t)i * size, (const char *)a + (size_t)k * size);
		for (int k = 0; k < nb; ++k) in_b += eq((const char *)a + (size_t)i * size, (const char *)b + (size_t)k * size);
		if (in_a != in_b) return false;
	}
	return true;
}
static bool data_eq(const void *x, const void *y) {
	const XvData *a = x, *b = y;
	return a->start == b->start && a->end == b->end && a->kind == b->kind;
}
static bool pair_eq(const void *x, const void *y) {
	const XvPair *a = x, *b = y;
	return a->from == b->from && a->to == b->to;
}
static bool imm_eq(const void *x, const void *y) {
	const XvImm *a = x, *b = y;
	return a->at == b->at && a->form == b->form && a->rd == b->rd && a->rn == b->rn && a->was == b->was && a->now == b->now;
}
static bool number_eq(const void *x, const void *y) {
	const XvNumber *a = x, *b = y;
	return a->at == b->at && a->was == b->was && a->now == b->now;
}
static bool byte_eq(const void *x, const void *y) {
	const XvByte *a = x, *b = y;
	return a->at == b->at && a->was == b->was && a->now == b->now;
}
static bool id_eq(const void *x, const void *y) {
	const XvId *a = x, *b = y;
	return a->from == b->from && a->to == b->to;
}
static bool type_eq(const void *x, const void *y) {
	const XvType *a = x, *b = y;
	return a->kind == b->kind && a->from == b->from && a->to == b->to;
}
static bool ref_eq(XvRef a, XvRef b) { return a.addr == b.addr && a.own == b.own && a.clone == b.clone; }

/* which field differs (NULL: none) */
static const char *recipe_differs(const XVirusFamily *g, const XVirusFamily *h) {
	if (strcmp(g->name, h->name) || g->game != h->game || g->src_ai != h->src_ai || g->ai != h->ai || g->first_id != h->first_id ||
		g->home != h->home)
		return "its numbers (name, game, AI indexes, ids, home)";
	if (g->nblocks != h->nblocks) return "its blocks";
	for (int i = 0; i < g->nblocks; ++i)
		if (memcmp(&g->blocks[i], &h->blocks[i], sizeof *g->blocks)) return "its blocks";
	if (!SAME_SET(g->data, g->ndata, h->data, h->ndata, data_eq)) return "its data";
	if (!SAME_SET(g->calls, g->ncalls, h->calls, h->ncalls, pair_eq)) return "its calls";
	if (!SAME_SET(g->words, g->nwords, h->words, h->nwords, pair_eq)) return "its words";
	if (!SAME_SET(g->imms, g->nimms, h->imms, h->nimms, imm_eq)) return "its immediates";
	if (!SAME_SET(g->numbers, g->nnumbers, h->numbers, h->nnumbers, number_eq)) return "its numbers";
	if (!SAME_SET(g->bytes, g->nbytes, h->bytes, h->nbytes, byte_eq)) return "its bytes";
	if (g->nstates != h->nstates) return "its states";
	for (int i = 0; i < g->nstates; ++i)
		if (!ref_eq(g->states[i], h->states[i])) return "its states";
	for (int i = 0; i < XV_HOOKS; ++i)
		if (!ref_eq(g->hooks[i], h->hooks[i])) return "its hooks";
	if (g->struct1 != h->struct1 || g->struct2 != h->struct2 || memcmp(g->names, h->names, sizeof g->names) || g->held != h->held ||
		g->ice != h->ice || g->traits.laid != h->traits.laid || g->traits.mode != h->traits.mode || g->traits.element != h->traits.element ||
		g->traits.weakness != h->traits.weakness || g->traits.shadow != h->traits.shadow)
		return "its records";
	if (!g->held_chips != !h->held_chips || (g->held_chips && memcmp(g->held_chips, h->held_chips, XV_VERSIONS * 16 * sizeof *g->held_chips)))
		return "its held chips";
	if (g->nsprites != h->nsprites) return "its sprites";
	for (int i = 0; i < g->nsprites; ++i)
		if (memcmp(&g->sprites[i], &h->sprites[i], sizeof *g->sprites)) return "its sprites";
	if (!SAME_SET(g->effects, g->neffects, h->effects, h->neffects, id_eq)) return "its effects";
	if (!SAME_SET(g->types, g->ntypes, h->types, h->ntypes, type_eq)) return "its types";
	if (g->nclones != h->nclones) return "its clones";
	for (int i = 0; i < g->nclones; ++i)
		if (memcmp(&g->clones[i], &h->clones[i], sizeof *g->clones)) return "its clones";
	if (g->nranges != h->nranges || g->ncmps != h->ncmps || g->nsongs != h->nsongs || g->prestep != h->prestep ||
		g->present != h->present) return "its shims or songs";
	for (int i = 0; i < g->nranges; ++i)
		if (memcmp(&g->ranges[i], &h->ranges[i], sizeof *g->ranges)) return "its NameID ranges";
	for (int i = 0; i < g->ncmps; ++i)
		if (memcmp(&g->cmps[i], &h->cmps[i], sizeof *g->cmps)) return "its chip compares";
	for (int i = 0; i < g->nsongs; ++i)
		if (memcmp(&g->songs[i], &h->songs[i], sizeof *g->songs)) return "its songs";
	return NULL;
}

static void test_xvirus_generated(void) {
	static const XVirusFamily *const by_hand[] = { &xvirus_cangard, &xvirus_handi };
	int compared = 0;
	for (int i = 0; i < xvirus_bn5_count; ++i) {
		const XVirusFamily *g = xvirus_bn5[i];
		for (int k = 0; k < (int)(sizeof by_hand / sizeof *by_hand); ++k) {
			const XVirusFamily *h = by_hand[k];
			if (h->src_ai != g->src_ai) continue;
			const char *d = recipe_differs(g, h);
			CHECK(!d, "xrecipe: the generated %s is not the one made by hand: %s", g->name, d ? d : "");
			++compared;
		}
	}
	CHECK(compared == 2, "xrecipe: %d of the 2 families made by hand generated", compared);
	/* (the comparison sees a difference: CanGard's recipe with one call's twin otherwise) */
	XVirusFamily other = xvirus_cangard;
	XvPair calls[64];
	memcpy(calls, other.calls, (size_t)other.ncalls * sizeof *calls);
	calls[3].to += 2;
	other.calls = calls;
	CHECK(recipe_differs(&other, &xvirus_cangard) != NULL, "xrecipe: a call aimed otherwise not seen");
	other = xvirus_cangard;
	other.nimms -= 1;
	CHECK(recipe_differs(&other, &xvirus_cangard) != NULL, "xrecipe: an immediate missing not seen");
}

/* The families' shims (issue #82's A2b, xvirus_shim.h): a NameID range's
 * loads of BN6's bounds and its branch on to the routine's veneer; a chip
 * compare's stacked scratch register, its compare and the way on where the
 * branch is taken; the two pre-steps ported from BN5's dispatcher, each
 * ending on to BN6's state step; and each refused where it cannot be */
static uint32_t shim_lit(const uint8_t *code, uint32_t off) {
	uint16_t op = get16(code + off);
	return (op & 0xF800) == 0x4800 ? get32(code + ((off + 4) & ~3u) + 4u * (op & 0xFFu)) : 0xFFFFFFFFu;
}

static void test_xvirus_shims(void) {
	uint8_t r[XV_SHIM_RANGE_SIZE];
	const uint32_t home = XV_HOMES + XV_HOME_SHIMS, veneer = XV_HOMES + XV_HOME_VENEERS + 3 * THUMB_VENEER_SIZE;
	CHECK(xvirus_shim_range(r, home, 0x23C, 0x241, veneer, -1), "shims: a NameID range refused");
	CHECK((get16(r) & 0xFF00) == 0x4900 && shim_lit(r, 0) == 0x23C && (get16(r + 2) & 0xFF00) == 0x4A00 && shim_lit(r, 2) == 0x241,
		"shims: a NameID range's bounds %#x %#x", shim_lit(r, 0), shim_lit(r, 2));
	CHECK((get16(r + 4) & 0xF800) == 0xE000 && home + 8 + 2 * ((get16(r + 4) & 0x7FFu)) == veneer, "shims: a NameID range's branch %04x",
		get16(r + 4));
	CHECK(!xvirus_shim_range(r, home + 2, 0, 1, veneer, -1) && !xvirus_shim_range(r, home, 0, 1, home + 0x1000, -1),
		"shims: a NameID range off its word, or its veneer out of a branch's reach, taken");
	/* (a sound past a byte: movs r0,#1; lsls r0,r0,#8; adds r0,#4; b the veneer, r0 0x104) */
	uint8_t s[XV_SHIM_SOUND_SIZE];
	CHECK(xvirus_shim_sound(s, home, 0x104, veneer) && get16(s) == 0x2001 && get16(s + 2) == 0x0200 && get16(s + 4) == 0x3004 &&
		(get16(s + 6) & 0xF800) == 0xE000 && home + 10 + 2 * (get16(s + 6) & 0x7FFu) == veneer,
		"shims: a sound past a byte %04x %04x %04x %04x", get16(s), get16(s + 2), get16(s + 4), get16(s + 6));
	CHECK(!xvirus_shim_sound(s, home + 1, 0x104, veneer) && !xvirus_shim_sound(s, home, 0x104, home + 0x1000),
		"shims: a sound past a byte off its halfword, or its veneer out of a branch's reach, taken");
	/* (a call several sounds reach: adds r0,#0xff; adds r0,#0x7c; nop; b the veneer, r0 BN4's number plus 0x17B) */
	CHECK(xvirus_shim_sound_add(s, home, 0x17B, veneer) && get16(s) == 0x30FF && get16(s + 2) == 0x307C && get16(s + 4) == 0x46C0 &&
		(get16(s + 6) & 0xF800) == 0xE000 && home + 10 + 2 * (get16(s + 6) & 0x7FFu) == veneer,
		"shims: a sound added to %04x %04x %04x %04x", get16(s), get16(s + 2), get16(s + 4), get16(s + 6));
	CHECK(!xvirus_shim_sound_add(s, home, 0x1FF, veneer) && !xvirus_shim_sound_add(s, home + 1, 0x10, veneer),
		"shims: a sound added past two adds, or off its halfword, taken");
	/* (one of a table's sounds past a byte: cmp r0,#0x8d; bne past three; movs r0,#2; lsls r0,r0,#8; adds r0,#0; b the
	 * veneer, r0 0x200 where it held 0x8D and as it was else; DrkSpred's burst, XvSoundCall.when) */
	uint8_t sw[XV_SHIM_SOUND_WHEN_SIZE];
	CHECK(xvirus_shim_sound_when(sw, home, 0x8D, 0x200, veneer) && get16(sw) == 0x288D && get16(sw + 2) == 0xD102 &&
		get16(sw + 4) == 0x2002 && get16(sw + 6) == 0x0200 && get16(sw + 8) == 0x3000 && (get16(sw + 10) & 0xF800) == 0xE000 &&
		home + 14 + 2 * (get16(sw + 10) & 0x7FFu) == veneer && xvirus_shim_sound_size(0x8D) == 12 && xvirus_shim_sound_size(0) == 8,
		"shims: one of a table's sounds %04x %04x %04x %04x %04x %04x", get16(sw), get16(sw + 2), get16(sw + 4), get16(sw + 6),
		get16(sw + 8), get16(sw + 10));
	CHECK(!xvirus_shim_sound_when(sw, home, 0, 0x200, veneer) && !xvirus_shim_sound_when(sw, home + 1, 0x8D, 0x200, veneer) &&
		!xvirus_shim_sound_when(sw, home, 0x8D, 0x200, home + 0x1000), "shims: one of a table's sounds with no byte, off its halfword, or out of reach, taken");
	/* (an effect's id no immediate names: cmp r4,#0; bne; movs r4,#0xC8; b the veneer, for one pair; two pairs pad to 16
	 * bytes with a nop after the branch) */
	uint8_t fx[XV_SHIM_EFFECT_MAX];
	const uint8_t one[][2] = { { 0x00, 0xC8 } }, two[][2] = { { 0x00, 0xC8 }, { 0x15, 0xCB } }, loop[][2] = { { 0x00, 0xC8 }, { 0xC8, 0xC9 } };
	CHECK(xvirus_shim_effect_size(1) == 8 && xvirus_shim_effect_size(2) == 16 && xvirus_shim_effect_size(3) == 20 && xvirus_shim_effect_size(4) == 28 &&
		!xvirus_shim_effect_size(0) && !xvirus_shim_effect_size(5), "shims: an effect call's sizes");
	CHECK(xvirus_shim_effect(fx, home, one, 1, veneer) == 8 && get16(fx) == 0x2C00 && get16(fx + 2) == 0xD100 && get16(fx + 4) == 0x24C8 &&
		(get16(fx + 6) & 0xF800) == 0xE000 && home + 10 + 2 * (get16(fx + 6) & 0x7FFu) == veneer,
		"shims: an effect call %04x %04x %04x %04x", get16(fx), get16(fx + 2), get16(fx + 4), get16(fx + 6));
	CHECK(xvirus_shim_effect(fx, home, two, 2, veneer) == 16 && get16(fx + 6) == 0x2C15 && get16(fx + 8) == 0xD100 && get16(fx + 10) == 0x24CB &&
		(get16(fx + 12) & 0xF800) == 0xE000 && home + 16 + 2 * (get16(fx + 12) & 0x7FFu) == veneer && get16(fx + 14) == 0x46C0,
		"shims: an effect call of two pairs %04x %04x %04x", get16(fx + 6), get16(fx + 12), get16(fx + 14));
	CHECK(!xvirus_shim_effect(fx, home + 1, one, 1, veneer) && !xvirus_shim_effect(fx, home, one, 1, home + 0x1000) && !xvirus_shim_effect(fx, home, one, 0, veneer) &&
		!xvirus_shim_effect(fx, home, loop, 2, veneer),
		"shims: an effect call off its halfword, its veneer out of reach, with no pair, or making an id it looks for, taken");
	CHECK(xvirus_shim_r4_to(BN4_SPAWN_EFFECT) == BN6_SPAWN_EFFECT && !xvirus_shim_r4_to(BN4_PLAY_SOUND), "shims: an effect call's twin");
	uint8_t k[XV_SHIM_CMP_SIZE];
	const uint32_t to = XV_CODE + 0x1234;
	CHECK(xvirus_shim_cmp(k, home, 4, 0x1C8, true, to), "shims: a chip compare refused");
	CHECK(get16(k) == 0xB401 && shim_lit(k, 2) == 0x1C8 && get16(k + 4) == 0x4284 && get16(k + 6) == 0xBC01 && get16(k + 8) == 0xD103,
		"shims: a chip compare's compare (%04x %04x %04x %04x)", get16(k), get16(k + 4), get16(k + 6), get16(k + 8));
	CHECK(get16(k + 10) == 0xB401 && shim_lit(k, 12) == (to | 1) && get16(k + 14) == 0x4686 && get16(k + 16) == 0xBC01 &&
		get16(k + 18) == 0x4770, "shims: a chip compare's way on to %08x", shim_lit(k, 12));
	/* (a compare of r0 keeps r1 aside; bne's taken where the compare is not equal) */
	CHECK(xvirus_shim_cmp(k, home, 0, 0x100, false, to) && get16(k) == 0xB402 && get16(k + 4) == 0x4288 && get16(k + 8) == 0xD003,
		"shims: a compare of r0, or a bne's, made otherwise");
	CHECK(!xvirus_shim_cmp(k, home, 8, 0x100, true, to) && !xvirus_shim_cmp(k, home, 1, 0x100, true, to | 1),
		"shims: a high register, or a way on with its Thumb bit, taken");
	uint8_t p[XV_SHIM_PRESTEP_MAX];
	const uint32_t whiches[2] = { BN5_PRESTEP_APPLEY, BN5_PRESTEP_DOMINERD };
	for (int i = 0; i < 2; ++i) {
		int n = xvirus_shim_prestep(p, sizeof p, home, whiches[i], veneer, veneer + THUMB_VENEER_SIZE);
		CHECK(n > 8 && get32(p + n - 8) == (BN6_VIRUS_STATE_STEP | 1) && get32(p + n - 4) == 0x1FE, "shims: pre-step %08x (%d bytes)",
			(unsigned)whiches[i], n);
		int bx = n - 10;
		while (bx > 0 && get16(p + bx) != 0x4700) bx -= 2;
		CHECK(bx > 0 && shim_lit(p, (uint32_t)bx - 2) == (BN6_VIRUS_STATE_STEP | 1), "shims: pre-step %08x not on to BN6's state step",
			(unsigned)whiches[i]);
	}
	CHECK(!xvirus_shim_prestep(p, sizeof p, home, 0x08104550u, veneer, veneer) && !xvirus_shim_prestep(p, 16, home, BN5_PRESTEP_DOMINERD, veneer, veneer),
		"shims: a pre-step no port makes, or too little room, taken");
	/* (an entry: push {lr}, a call of the tail, pop {pc}) */
	uint8_t e[XV_SHIM_ENTRY_SIZE];
	uint32_t called = 0;
	CHECK(xvirus_shim_entry(e, home, to | 1) && get16(e) == 0xB500 && thumb_bl_decode(home + 2, get16(e + 2), get16(e + 4), &called) &&
		called == to && get16(e + 6) == 0xBD00, "shims: an entry (%04x, a call to %08x, %04x)", get16(e), (unsigned)called, get16(e + 6));
	CHECK(!xvirus_shim_entry(e, home + 2, to | 1) && !xvirus_shim_entry(e, home, to), "shims: an entry off its word, or to no Thumb, taken");
	CHECK(xvirus_shim_collision(e, home, to | 1) && get16(e) == 0xB500 && get16(e + 2) == 0x6D68 &&
		thumb_bl_decode(home + 4, get16(e + 4), get16(e + 6), &called) && called == to, "shims: load collision before the init tail");
	CHECK(!xvirus_shim_collision(e, home + 2, to | 1) && !xvirus_shim_collision(e, home, to), "shims: reject an invalid collision entry");
	/* (a direction: push {lr}, a call of the rule, 0-2 back as they are, 3 and 4 swapped where r5's +0x16 is not 0) */
	uint8_t d[XV_SHIM_SIDE_SIZE];
	static const uint16_t side_ops[] = { 0x2803, 0xDB04, 0x7DA9, 0x2900, 0xD001, 0x2107, 0x4048, 0xBD00 };
	bool side_ok = xvirus_shim_side(d, home, to | 1) && get16(d) == 0xB500 && thumb_bl_decode(home + 2, get16(d + 2), get16(d + 4), &called) &&
		called == to;
	for (int i = 0; i < (int)(sizeof side_ops / sizeof *side_ops); ++i) side_ok = side_ok && get16(d + 6 + 2 * i) == side_ops[i];
	CHECK(side_ok, "shims: a direction (%04x, a call to %08x, %04x %04x %04x)", get16(d), (unsigned)called, get16(d + 6), get16(d + 8), get16(d + 10));
	CHECK(!xvirus_shim_side(d, home + 2, to | 1) && !xvirus_shim_side(d, home, to), "shims: a direction off its word, or to no Thumb, taken");
	/* (a paused present: push {lr}, its hook, the mode read and its 1 back, the pause test and not paused back, the after-state,
	 * pop {pc}; no hook two nops) */
	uint8_t q[XV_SHIM_PAUSED_SIZE];
	const uint32_t own = XV_CODE + 0x2001, present = XV_CODE + 0x3001;
	uint32_t c1 = 0, c2 = 0, c3 = 0, c4 = 0;
	CHECK(xvirus_shim_paused(q, home, own, veneer, veneer + THUMB_VENEER_SIZE, present) && get16(q) == 0xB500 &&
		thumb_bl_decode(home + 2, get16(q + 2), get16(q + 4), &c1) && c1 == (own & ~1u) &&
		thumb_bl_decode(home + 6, get16(q + 6), get16(q + 8), &c2) && c2 == veneer && get16(q + 10) == 0x2801 && get16(q + 12) == 0xD004 &&
		thumb_bl_decode(home + 14, get16(q + 14), get16(q + 16), &c3) && c3 == veneer + THUMB_VENEER_SIZE && get16(q + 18) == 0xD001 &&
		thumb_bl_decode(home + 20, get16(q + 20), get16(q + 22), &c4) && c4 == (present & ~1u) && get16(q + 24) == 0xBD00,
		"shims: a paused present (%04x %04x %04x)", get16(q + 10), get16(q + 12), get16(q + 18));
	CHECK(xvirus_shim_paused(q, home, 0, veneer, veneer, present) && get16(q + 2) == 0x46C0 && get16(q + 4) == 0x46C0,
		"shims: a paused present with no hook of its own calls one");
	CHECK(!xvirus_shim_paused(q, home + 2, own, veneer, veneer, present) && !xvirus_shim_paused(q, home, own & ~1u, veneer, veneer, present) &&
		!xvirus_shim_paused(q, home, own, veneer, veneer, present & ~1u), "shims: a paused present off its word, or to no Thumb, taken");
}

/* data.c's readers answer for an enemy id a family took (EnemyMoved), not
 * from the ROM, and from it again once let go */
static void test_enemy_moved(void) {
	EnemyMoved e = { { 2, 0, 32 }, { 0x96, 0x10, 2, 8, 0x3C, 0x00 }, { 4, 0x1E, 1, 0, 0x0E, 0, 0x80, 1 }, "CanRaid" };
	CHECK(enemy_moved_set(0x202, &e), "data: an enemy id moved");
	char name[20];
	enemy_name(0x202, name, sizeof name);
	int hp = 0, dmg = 0;
	CHECK(!strcmp(name, "CanRaid") && enemy_stats(0x202, &hp, &dmg) && hp == 150 && dmg == 60, "data: the moved id reads %s, %d HP, %d damage",
		name, hp, dmg);
	/* (its first wheel's element in the HP word's top: 1 Fire, beaten by Aqua; its second-wheel weakness bit 0x80 Sword unread then) */
	CHECK(enemy_element(0x202) == ELEM_FIRE && enemy_weakness(0x202) == ELEM_AQUA, "data: the moved id's element %d, weakness %d",
		enemy_element(0x202), enemy_weakness(0x202));
	const uint8_t *t = enemy_triple(0x202);
	CHECK(t && t[0] == 2 && t[2] == 32 && enemy_id(0, 32, 2) == 0x202, "data: the moved id's triple and its id");
	e.stats[1] = 0;   /* (no first-wheel element: the second wheel's) */
	enemy_moved_set(0x202, &e);
	CHECK(enemy_element(0x202) == ELEM_NULL && enemy_weakness(0x202) == ELEM_SWORD, "data: the moved id's second wheel");
	/* (with no ROM read, nothing then) */
	CHECK(enemy_moved_set(0x202, NULL) && (R.data || (!enemy_stats(0x202, &hp, &dmg) && enemy_triple(0x202) == NULL)), "data: the moved id let go");
	/* (a moved id's own reward row, as its install wrote it: lean_row reads
	 * it, not the player's ROM's, which gives the id another's; issue #82) */
	EnemyMoved a = e, b = e;
	a.drops_own = true;
	for (int k = 0; k < ENEMY_DROPS; ++k) a.drops[k] = (uint16_t)(0x4000 | (100 + k));
	b.triple[0] = 3;
	CHECK(enemy_moved_set(0x200, &a) && enemy_moved_set(0x203, &b), "data: two ids moved");
	CHECK(enemy_drop(0x200, 0) == 0x4064 && enemy_drop(0x200, 19) == 0x4077 && enemy_drop(0x200, 20) == 0xFFFF, "data: a moved id's own reward row (%04X)",
		enemy_drop(0x200, 0));
	CHECK(R.data || enemy_drop(0x203, 0) == 0xFFFF, "data: a moved id without its own row reads the ROM's (none here)");
	/* (the first let go: the last moved into its place, still found by its id) */
	CHECK(enemy_moved_set(0x200, NULL) && enemy_triple(0x203) && enemy_triple(0x203)[0] == 3 && enemy_drop(0x200, 0) != 0x4064,
		"data: an id let go, the other still read as moved");
	enemy_moved_set(0x203, NULL);
	/* (the ids a family may take: to 0x400; one from 0x200 no family took has no name) */
	CHECK(!enemy_moved_set(ENEMY_IDS_MAX, &a) && enemy_moved_set(ENEMY_IDS_MAX - 1, &a) && enemy_triple(ENEMY_IDS_MAX - 1), "data: the last id a family may take");
	enemy_moved_set(ENEMY_IDS_MAX - 1, NULL);
	name[0] = 'x';
	enemy_name(0x201, name, sizeof name);
	CHECK(!name[0] && !enemy_triple(0x201), "data: an id from 0x200 no family took (%s)", name);
}

/* The All * helper (docs/game/meta/all-star-helper.md, issue #18): every chip in *. The engine's
 * view of a record (chip_info, which every reward, stock and prize takes
 * its code from) holds * alone while the helper is on, and the record's own
 * codes otherwise; a folder entry goes to *; a pack entry's four counts go
 * to the first code's (the record's one, *), 99 at most, with an order stamp
 * where the first had none. Records in a made-up ROM. */
static void test_all_star(void) {
	static RomLayout layout;
	layout.chip_data = 0x1000;
	layout.chip_names[0] = layout.chip_names[1] = 0x2000;
	R.data = calloc(ROM_SIZE, 1);
	R.layout = &layout;
	chips_forget();   /* (the chips' image of another made-up ROM, maybe at the same address) */
	if (!R.data) { CHECK(false, "all star: no memory for a made-up ROM"); return; }
	static const uint8_t codes[3][4] = { { 0, 1, 2, 26 }, { 1, 3, 5, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF } };   /* Cannon's A B C *, B D F, none */
	for (int i = 0; i < 3; ++i) memcpy(R.data + 0x1000 + 0x2C * (i + 1), codes[i], 4);
	static const char *const own[3] = { "ABC*", "BDF", "" }, *const star[3] = { "*", "*", "" };
	uint8_t was = run.helpers;
	for (int on = 0; on < 2; ++on) {
		run.helpers = (uint8_t)(on ? HELP_ALL_STAR | HELP_GENTLE : HELP_GENTLE);
		for (int i = 0; i < 3; ++i) {
			ChipInfo ci;
			chip_info(i + 1, &ci);
			const char *want = on ? star[i] : own[i];
			CHECK(!strcmp(ci.codes, want) && ci.ncodes == (int)strlen(want), "all star %s: chip %d in \"%s\", not \"%s\"", on ? "on" : "off", i + 1,
				ci.codes, want);
		}
	}
	run.helpers = was;
	free(R.data);
	R.data = NULL;
	R.layout = NULL;
	CHECK(chip_entry_star(1 | 0 << CHIP_ID_BITS) == (1 | 26 << CHIP_ID_BITS) && chip_entry_star(72 | 18 << CHIP_ID_BITS) == (72 | 26 << CHIP_ID_BITS), "all star: a folder entry in *");
	CHECK(chip_entry_star(0xFFFF) == 0xFFFF && chip_entry_star(0) == 0 && chip_entry_star(1 | 26 << CHIP_ID_BITS) == (1 | 26 << CHIP_ID_BITS), "all star: an empty entry, or one in *, kept");
	uint8_t a[CHIP_PACK_ENTRY] = { 2, 1, 0, 3, 0x10, 0x7F, 0x20, 0x7F, 0, 0, 0x30, 0x7F };
	chip_pack_star(a);
	static const uint8_t a_want[CHIP_PACK_ENTRY] = { 6, 0, 0, 0, 0x10, 0x7F, 0, 0, 0, 0, 0, 0 };
	CHECK(!memcmp(a, a_want, sizeof a), "all star: a pack entry's counts in its first code's, its stamp kept (%d %d %d %d)", a[0], a[1], a[2], a[3]);
	uint8_t b[CHIP_PACK_ENTRY] = { 0, 0, 4, 0, 0, 0, 0, 0, 0x34, 0x12, 0, 0 };
	chip_pack_star(b);
	CHECK(b[0] == 4 && b[2] == 0 && b[4] == 0x34 && b[5] == 0x12 && !b[8] && !b[9], "all star: an empty first code takes the stamp of the code it takes");
	uint8_t c[CHIP_PACK_ENTRY] = { 60, 50, 0, 0 };
	chip_pack_star(c);
	CHECK(c[0] == 99 && !c[1], "all star: 99 at most (%d)", c[0]);
}

/* A boot state of a nine-bit build (src/emu/boot.c, boot-3.state): its
 * Standard folder nine-bit as BN6's ROM holds it, which ten bits read as
 * other chips (Cannon B as BN4's CloudMn in A, dealt blank on a New 3DS).
 * chips_preset_nine names such an entry: one of the preset's that widening
 * changes; not one in A, which both read alike, nor the same chip written
 * in ten bits, nor an empty entry. A made-up ROM's preset. */
static void test_preset_nine(void) {
	static RomLayout layout;
	layout.chip_data = 0x1000;
	layout.chip_names[0] = layout.chip_names[1] = 0x2000;
	R.data = calloc(ROM_SIZE, 1);
	R.layout = &layout;
	chips_forget();
	if (!R.data) { CHECK(false, "preset nine: no memory for a made-up ROM"); return; }
	static const uint16_t preset[3] = { 0x0001, 0x0201, 0x3404 };   /* Cannon A, Cannon B, AirShot * (nine-bit) */
	for (int i = 0; i < 3; ++i) put16(R.data + (BN6_PRESET_FOLDERS - 0x08000000u) + 2 * i, preset[i]);
	CHECK(chips_preset_nine(0x0201) && chips_preset_nine(0x3404), "preset nine: the Standard folder's Cannon B and AirShot * as BN6's ROM holds them");
	CHECK(chip_entry_from9(0x0201) == CHIP_ENTRY(1, 1) && chip_entry_from9(0x3404) == CHIP_ENTRY(4, 26), "preset nine: widened, Cannon B and AirShot *");
	CHECK(!chips_preset_nine(0x0001) && !chips_preset_nine(CHIP_ENTRY(1, 1)) && !chips_preset_nine(0xFFFF) && !chips_preset_nine(0x0202),
		"preset nine: Cannon A, Cannon B in ten bits, an empty entry, a chip no preset holds");
	free(R.data);
	R.data = NULL;
	R.layout = NULL;
	chips_forget();
}

/* The starting folders (docs/game/meta/design.md, Starting folders): each
 * a legal folder of 30 chips in codes BN6 gives them, five of a chip at
 * most, its identity kept (Z-Canon's Cannons A, B and C, Busting with no
 * Recovery chip, Lean's seven kinds in B or *); and the designed three's
 * milestones: a Program Advance used, an act cleared without a Recovery
 * chip, layer 10, each in any run. */
typedef struct { int id; const char *codes; } FolderCodes;
static const FolderCodes *soul_codes;
static size_t soul_ncodes;
static int soul_run_of(int id) { return id; }
static void soul_codes_of(int id, uint8_t out[4]) {
	memset(out, 0xFF, 4);
	for (size_t q = 0; q < soul_ncodes; ++q)
		if (soul_codes[q].id == id)
			for (int k = 0; k < 4 && soul_codes[q].codes[k]; ++k) out[k] = (uint8_t)(soul_codes[q].codes[k] == '*' ? 26 : soul_codes[q].codes[k] - 'A');
}

/* The Soul forms' starts (docs/game/meta/forms.md, Each game's start):
 * BN5's and BN4's NEW GAME folders, as numbers (the run's chip ids, each
 * game's own codes; docs/game/meta/folders-measured.md, 3), as
 * xfolder_as_run takes them: each a legal BN6 folder after it, 30 chips,
 * five of a chip at most, every code one BN6's record gives, and only
 * BN4's AirShot A and Vulcan1 V moved, to * and S (the line names them) */
static void test_soul_starts(const FolderCodes *codes, size_t ncodes) {
#define E(id, c, n) { id, c, n }
	static const struct { int id; char code; int n; } bn5[] = {
		E(1, 'A', 2), E(1, 'B', 2), E(4, '*', 3), E(5, 'D', 3), E(54, 'B', 2), E(54, 'L', 2), E(71, 'S', 4), E(72, 'S', 2),
		E(298, '*', 2), E(154, 'A', 2), E(154, 'L', 2), E(163, 'S', 1), E(175, '*', 1), E(192, '*', 2),
	}, bn4[] = {
		E(1, 'A', 2), E(1, 'B', 2), E(4, 'A', 3), E(5, 'V', 3), E(54, 'B', 2), E(54, 'L', 2), E(71, 'S', 4), E(72, 'S', 2),
		E(298, '*', 3), E(154, 'A', 2), E(154, 'L', 2), E(163, 'S', 1), E(192, '*', 2),
	};
#undef E
	soul_codes = codes;
	soul_ncodes = ncodes;
	static const uint8_t airshot[4] = { 26, 0xFF, 0xFF, 0xFF }, vulcan[4] = { 1, 3, 18, 26 }, cannon[4] = { 0, 1, 2, 26 }, two[4] = { 1, 3, 0xFF, 0xFF };
	CHECK(xfolder_code(airshot, 0) == 26 && xfolder_code(vulcan, 21) == 18 && xfolder_code(vulcan, 3) == 3 && xfolder_code(cannon, 26) == 26,
		"soul starts: AirShot A as *, Vulcan1 V as S, Vulcan1 D and Cannon * kept");
	CHECK(xfolder_code(two, 2) == 1 && xfolder_code(two, 26) == 3, "soul starts: a tie to the earlier letter, a * the record lacks to its nearest");
	for (int g = 0; g < 2; ++g) {
		const char *game = g ? "BN4" : "BN5";
		uint16_t in[XFOLDER_ENTRIES], out[XFOLDER_ENTRIES];
		int k = 0, rows = g ? (int)(sizeof bn4 / sizeof *bn4) : (int)(sizeof bn5 / sizeof *bn5);
		for (int r = 0; r < rows; ++r) {
			int id = g ? bn4[r].id : bn5[r].id, n = g ? bn4[r].n : bn5[r].n;
			char c = g ? bn4[r].code : bn5[r].code;
			for (int i = 0; i < n && k < XFOLDER_ENTRIES; ++i) in[k++] = chip9_entry((unsigned)id, c == '*' ? 26u : (unsigned)(c - 'A'));
		}
		CHECK(k == XFOLDER_ENTRIES, "soul starts: %s's has %d chips", game, k);
		int swapped = -1, count[1024] = { 0 };
		CHECK(xfolder_as_run(in, soul_run_of, soul_codes_of, out, &swapped), "soul starts: %s's has a chip the run lacks", game);
		CHECK(swapped == (g ? 6 : 0), "soul starts: %s's moved %d codes", game, swapped);
		for (int i = 0; i < XFOLDER_ENTRIES; ++i) {
			int id = (int)chip_entry_id(out[i]), code = (int)chip_entry_code(out[i]);
			uint8_t rec[4];
			soul_codes_of(id, rec);
			CHECK(rec[0] != 0xFF && memchr(rec, code, 4), "soul starts: %s's chip %d in a code BN6 does not give it (%d)", game, id, code);
			CHECK(++count[id] <= 5, "soul starts: %s's holds more than five of chip %d", game, id);
		}
	}
	CHECK(meta_start_chips(FOLDER_STANDARD, RUN_FORM_CROSS) == NULL && meta_start_chips(FOLDER_BLADE, RUN_FORM_SOUL_BN5) == meta_folder_chips(FOLDER_BLADE),
		"soul starts: CROSS keeps BN6's Standard, another folder its own in a Soul form");
	CHECK(strstr(meta_standard_about(RUN_FORM_SOUL_BN4), "AirShot in *") && strstr(meta_standard_about(RUN_FORM_SOUL_BN4), "Vulcan1 in S")
		&& strstr(meta_standard_about(RUN_FORM_SOUL_BN5), "BN5") && !strcmp(meta_standard_about(RUN_FORM_CROSS), meta_folder(FOLDER_STANDARD)->about),
		"soul starts: the Standard line names its game and BN4's swaps");
}

static void test_folders(void) {
	/* (the folders' chips' codes as BN6's records hold them, at 0x021DA8 + id x
	 * 0x2C, read from the ROM: docs/rom/chips.md) */
	static const FolderCodes bn6_codes[] = {
		{ 1, "ABC*" }, { 2, "LMN*" }, { 4, "*" }, { 5, "BDS*" }, { 6, "DFL" }, { 12, "AGR" }, { 20, "FGH*" }, { 27, "BET" }, { 30, "BRS*" }, { 31, "AEQ" },
		{ 34, "JLS" }, { 54, "BLR*" }, { 55, "CKV*" }, { 71, "HLS*" }, { 72, "HLS*" }, { 73, "HLS*" }, { 89, "AGT*" }, { 90, "CRU*" }, { 107, "DEF" },
		{ 131, "ACP*" }, { 154, "ADL*" }, { 155, "ELQ*" }, { 162, "*" }, { 163, "BFS*" }, { 168, "ABS*" }, { 170, "*" }, { 175, "*" }, { 178, "AFR*" },
		{ 184, "*" }, { 192, "*" }, { 193, "*" }, { 257, "B*" }, { 260, "D*" }, { 263, "C*" },
		/* (issue #865's archetypes: Ember's and Tide's) */
		{ 24, "AFK" }, { 68, "AFS*" }, { 69, "ALR*" }, { 76, "FOZ" }, { 110, "HPV" },
		/* (and Breaker's: SandWrm1, Geddon, HolyPanl) */
		{ 101, "AGL" }, { 167, "ALR*" }, { 168, "ABS*" },
		{ 298, "*" },   /* (CrakOut, moved: the registry's row's codes, BN5's record's) */
	};
	test_soul_starts(bn6_codes, sizeof bn6_codes / sizeof *bn6_codes);
	Profile profile_was = profile;
	Run run_was = run;
	for (int f = FOLDER_STANDARD + 1; f < FOLDER_COUNT; ++f) {
		if (!meta_folder_exists(f)) {
			CHECK(!meta_folder_chips(f) && !meta_folder_open(f), "folders: id %d holds no folder but opens or holds chips", f);
			continue;
		}
		const uint16_t *c = meta_folder_chips(f);
		const char *name = meta_folder(f)->name;
		CHECK(c && meta_folder(f)->opens, "folders: %s has no chips or no milestone", name);
		if (!c) continue;
		/* (Z-Canon's three recipes of codes in a row, BN6's table at 0x02BA60: GigaCan1 from Cannon A B C, WideBrn1
		 * from FireBrn1 F G H, FlmHook1 from FireHit1 D E F; a bit per code each) */
		int count[512] = { 0 }, kinds = 0, recov = 0, cannons = 0, burners = 0, hits = 0, off_lean = 0;
		for (int k = 0; k < 30; ++k) {
			int id = (int)chip_entry_id(c[k]), code = (int)chip_entry_code(c[k]);
			const char *given = NULL;
			for (unsigned q = 0; q < sizeof bn6_codes / sizeof *bn6_codes; ++q)
				if (bn6_codes[q].id == id) given = bn6_codes[q].codes;
			CHECK(given && strchr(given, code == 26 ? '*' : 'A' + code), "folders: %s's chip %d in a code BN6 does not give it (%d)", name, id, code);
			kinds += !count[id]++;
			recov += id >= 154 && id <= 161;
			cannons |= id == 1 && code <= 2 ? 1 << code : 0;
			burners |= id == 20 && code >= 5 && code <= 7 ? 1 << (code - 5) : 0;
			hits |= id == 107 && code >= 3 && code <= 5 ? 1 << (code - 3) : 0;
			off_lean += code != 1 && code != 26;
		}
		/* (BN6's rules: five of a chip at most, a Mega (the Navi chips 221-280) once, five Megas at most) */
		int megas = 0;
		for (int id = 0; id < 512; ++id) {
			CHECK(count[id] <= (id >= 221 && id <= 280 ? 1 : 5), "folders: %s holds %d of chip %d", name, count[id], id);
			megas += id >= 221 && id <= 280 ? count[id] : 0;
		}
		CHECK(megas <= 5, "folders: %s holds %d Megas", name, megas);
		if (f == FOLDER_NAVI) CHECK(megas == 3, "folders: Navi holds %d Navi chips", megas);
		if (f == FOLDER_ZCANON)
			CHECK(cannons == 7 && burners == 7 && hits == 7, "folders: Z-Canon lacks a recipe's code (Cannon %#x, FireBrn1 %#x, FireHit1 %#x)",
				cannons, burners, hits);
		if (f == FOLDER_BUSTING) CHECK(recov == 0, "folders: Busting holds %d Recovery chips", recov);
		if (f == FOLDER_LEAN) CHECK(kinds <= 7 && !off_lean, "folders: Lean has %d kinds, %d chips outside B and *", kinds, off_lean);
	}
	/* the milestones, from a new profile */
	memset(&profile, 0, sizeof profile);
	memset(&run, 0, sizeof run);
	run.seed = 7;
	run.depth = 2;
	CHECK(!meta_folder_open(FOLDER_ZCANON) && !meta_folder_open(FOLDER_BUSTING) && !meta_folder_open(FOLDER_LEAN), "folders: open on a new profile");
	CHECK(meta_chip_watched(320) && meta_chip_watched(154) && meta_chip_watched(161) && !meta_chip_watched(1) && !meta_chip_watched(71),
		"folders: the chips watched");
	meta_chip_used(1, true);
	CHECK(!meta_folder_open(FOLDER_ZCANON), "folders: Z-Canon open after a Cannon");
	meta_chip_used(320, true);
	CHECK(meta_folder_open(FOLDER_ZCANON), "folders: Z-Canon shut after GigaCan1");
	/* a Recovery chip in act 1 keeps act 1 from counting; act 2 clean opens it */
	meta_chip_used(154, true);
	run.depth = 3;
	meta_guardian_deleted();
	CHECK(!meta_folder_open(FOLDER_BUSTING), "folders: Busting open after an act with a Recov10");
	run.depth = 6;
	run.side_kind = LAYER_SECRET;
	meta_guardian_deleted();
	CHECK(!meta_folder_open(FOLDER_BUSTING), "folders: Busting open after the Secret Area's master");
	run.side_kind = LAYER_NORMAL;
	meta_guardian_deleted();
	CHECK(meta_folder_open(FOLDER_BUSTING), "folders: Busting shut after act 2 without a Recovery chip");
	/* (a Recovery chip in act 1 of another run is that run's) */
	memset(&profile, 0, sizeof profile);
	meta_chip_used(154, true);
	run.seed = 8;
	run.depth = 3;
	meta_guardian_deleted();
	CHECK(meta_folder_open(FOLDER_BUSTING), "folders: another run's Recovery chip kept this act from counting");
	profile.best_depth = 9;
	CHECK(!meta_folder_open(FOLDER_LEAN), "folders: Lean open at layer 9");
	profile.best_depth = 10;
	CHECK(meta_folder_open(FOLDER_LEAN), "folders: Lean shut at layer 10");
	/* Steady at act 3's first layer; Navi once a Navi chip is used (BlastMan; a Cannon is none) */
	memset(&profile, 0, sizeof profile);
	profile.best_depth = 6;
	CHECK(!meta_folder_open(FOLDER_STEADY), "folders: Steady open at layer 6");
	profile.best_depth = 7;
	CHECK(meta_folder_open(FOLDER_STEADY), "folders: Steady shut at layer 7");
	CHECK(meta_chip_watched(257) && meta_chip_watched(221) && meta_chip_watched(280), "folders: the Navi chips watched");
	meta_chip_used(1, true);
	CHECK(!meta_folder_open(FOLDER_NAVI), "folders: Navi open after a Cannon");
	meta_chip_used(257, true);
	CHECK(meta_folder_open(FOLDER_NAVI) && !meta_folder_open(FOLDER_ZCANON), "folders: Navi shut after BlastMan, or Z-Canon opened with it");
	/* (said on the summary as they open, the closest one named before) */
	memset(&profile, 0, sizeof profile);
	profile.short_wins = 1;
	for (int f = FOLDER_BLADE; f <= FOLDER_STORM; ++f) profile.folders_open |= (uint16_t)(1u << f);
	/* (the shelf's rule, issue #864: the hint while unheard, the milestone once heard) */
	const char *goal = meta_next_goal();
	CHECK(goal && !strcmp(goal, "The Z-Canon folder opens when chips work as one, in order."), "folders: the closest goal \"%s\"", goal ? goal : "(none)");
	meta_folder_hear(FOLDER_ZCANON);
	goal = meta_next_goal();
	CHECK(goal && !strcmp(goal, "Use a Program Advance to open the Z-Canon folder."), "folders: the closest goal heard \"%s\"", goal ? goal : "(none)");
	/* (each a sentence the information box holds in two of its three
	 * lines) */
	for (int f = FOLDER_BLADE; f < FOLDER_COUNT; ++f) {
		char g[96];
		if (!meta_folder_exists(f)) continue;
		meta_goal_words(g, sizeof g, GOAL_FOLDER, f);
		CHECK(strlen(g) <= 56, "folders: the goal line \"%s\" past 56 letters", g);
		meta_goal_words(g, sizeof g, GOAL_FOLDER_HINT, f);
		CHECK(strlen(g) <= 64, "folders: the hint line \"%s\" past 64 letters", g);
	}
	profile.folder_feats = FEAT_PA;
	meta_run_over(false);
	const char *said[6];
	int n = meta_unlocked(said, 6);
	bool told = false;
	for (int i = 0; i < n; ++i) told |= !strcmp(said[i], "the Z-Canon folder");
	CHECK(told && (profile.setup_new & SETUP_NEW_FOLDER), "folders: the summary did not say Z-Canon");
	/* issue #865's archetypes, from blank guardians' records (no saves
	 * here): Tide opens with a Fire guardian deleted (HeatMan, BlastMan),
	 * Ember with any guardian deleted in HeatCross, or Beast Out in it; a
	 * record of before opens it while that battle is the guardian's last,
	 * and the profile keeps it once a guardian falls */
	rivals_load();
	memset(&profile, 0, sizeof profile);
	CHECK(!meta_folder_open(FOLDER_EMBER) && !meta_folder_open(FOLDER_TIDE), "folders: Ember or Tide open on a new profile");
	rival_result(6, RIVAL_MEGAMAN_WON, &(RivalEnd){ 0, 100, 400 }, 1);
	CHECK(!meta_folder_open(FOLDER_TIDE) && meta_folder_open(FOLDER_STORM), "folders: an Aqua guardian opened Tide, or not Storm");
	rival_result(12, RIVAL_MEGAMAN_WON, &(RivalEnd){ BN6_FORM_CROSS_BEAST + 3, 100, 400 }, 1);
	CHECK(meta_folder_open(FOLDER_TIDE) && !meta_folder_open(FOLDER_EMBER), "folders: BlastMan deleted, Tide shut or Ember open (SlashCross)");
	rival_result(13, RIVAL_MEGAMAN_WON, &(RivalEnd){ BN6_FORM_CROSS_BEAST + BN6_FORM_HEAT_CROSS, 100, 400 }, 2);
	CHECK(meta_folder_open(FOLDER_EMBER), "folders: a guardian deleted in HeatCross's Beast Out left Ember shut");
	meta_guardian_deleted();
	rival_result(13, RIVAL_NAVI_WON, NULL, 3);
	CHECK((profile.folder_feats & FEAT_HEAT_GUARDIAN) && meta_folder_open(FOLDER_EMBER), "folders: Ember not kept past the guardian's next battle");
	memset(&profile, 0, sizeof profile);
	CHECK(!meta_folder_open(FOLDER_EMBER), "folders: Ember open with no guardian's last battle won in HeatCross");
	/* Breaker: a battle won with three of the enemies' panels standing or
	 * fewer (-1, a battle with no frame read, opens nothing) */
	meta_battle_won(-1);
	meta_battle_won(4);
	CHECK(!meta_folder_open(FOLDER_BREAKER), "folders: Breaker open with four enemy panels standing");
	meta_battle_won(3);
	CHECK(meta_folder_open(FOLDER_BREAKER) && (profile.folder_feats & FEAT_THIN_GROUND), "folders: Breaker shut after a win on three enemy panels");
	rivals_load();
	profile = profile_was;
	run = run_was;
}

/* The BeastOut helper (issue #99, docs/game/meta/): shut until the endless
 * net's own Nest has fallen, a short net's Nest opening none; announced
 * once, on the summary of the run that opened it and NEW on the setup's
 * Help row, NEW too where a run given up for a NEW GAME opened it; in a
 * run, BeastOut from the Cybeast's fall, Dad's CybeastButton after it,
 * and the Graveyard's call unlocking nothing (issue #109); and the words
 * of a run that brought it: Dad's at its start, all of it until the
 * profile has heard them. */
static void test_beast(void) {
	Profile profile_was = profile;
	Run run_was = run;
	memset(&profile, 0, sizeof profile);
	memset(&run, 0, sizeof run);
	CHECK(!meta_beast_open() && meta_helpers_shown() == HELPER_BEAST, "beast: open on a new profile");
	profile.nest_clears = profile.short_wins = 1;
	CHECK(!meta_beast_open(), "beast: open after a short net's win alone");
	profile.nest_clears = 2;
	CHECK(meta_beast_open() && meta_helpers_shown() == HELPERS, "beast: shut after the endless Nest's fall");
	meta_unlocks_unsaid();
	CHECK((profile.beast & BEAST_OPEN) && (profile.setup_new & SETUP_NEW_HELP), "beast: a run given up opened it, not NEW");
	memset(&profile, 0, sizeof profile);
	profile.marks = MARK_NEST;
	CHECK(meta_beast_open(), "beast: shut with Bass's mark");
	/* (the run that opened it: the endless Nest cleared, then deleted
	 * deeper) */
	memset(&profile, 0, sizeof profile);
	profile.nest_clears = 1;
	run.mode = RUN_ENDLESS;
	run.depth = CYCLE_LAYERS + 4;
	for (int pass = 0; pass < 2; ++pass) {
		profile.setup_new = 0;
		meta_run_over(false);
		const char *said[6];
		int n = meta_unlocked(said, 6);
		bool beast = false;
		for (int i = 0; i < n; ++i) beast |= !strcmp(said[i], "the BeastOut start");
		bool fresh = (profile.setup_new & SETUP_NEW_HELP) != 0;
		CHECK(beast == !pass && fresh == !pass, "beast: summary %d says it %s, NEW %s", pass, beast ? "yes" : "no",
			profile.setup_new & SETUP_NEW_HELP ? "yes" : "no");
	}
	CHECK(profile.marks & MARK_NEST, "beast: no Bass's mark with it");
	/* the Graveyard's call stirs the beast and unlocks nothing, in a run
	 * with the helper or without (issue #109) */
	for (int helped = 0; helped < 2; ++helped) {
		run.helpers = helped ? HELP_BEAST : 0;
		for (int navi = 1; navi < 19; ++navi) {
			const char *words = powers_reward_text(navi, BIOME_GRAVEYARD, 15);
			char what[80];
			snprintf(what, sizeof what, "the Graveyard's call to a run %s BeastOut, navi %d", helped ? "with" : "without", navi);
			check_talk(what, words);
			CHECK(words && strstr(words, "calling to the Cybeast") && !strstr(words, "CybeastButton") && !strstr(words, "can now BeastOut"),
				"%s: \"%s\"", what, words ? words : "(none)");
		}
	}
	/* BeastOut from the Cybeast's fall, not the Graveyard's guardian's;
	 * Dad's word on it after the first Net's, unless the run brought it;
	 * and a headless start past the first Nest holding it */
	run.helpers = 0;
	nflags_set = 0;
	for (int navi = 1; navi < 19; ++navi) powers_after_boss(navi);
	CHECK(!flag_was_set(BN6_FLAG_BEAST_OUT), "beast: a guardian gave BeastOut");
	powers_after_boss(SUPER_CYBEAST);
	CHECK(flag_was_set(BN6_FLAG_BEAST_OUT), "beast: the Cybeast's fall gave no BeastOut");
	const char *den = powers_den_text(CYCLE_LAYERS);
	check_talk("Dad's CybeastButton after the Cybeast", den);
	CHECK(den && strstr(den, "CybeastButton") && strstr(den, "can now BeastOut"), "beast: no CybeastButton after the first Net's Cybeast");
	CHECK(!powers_den_text(2 * CYCLE_LAYERS), "beast: the CybeastButton unlocked again on the second Net");
	run.helpers = HELP_BEAST;
	CHECK(!powers_den_text(CYCLE_LAYERS), "beast: the CybeastButton unlocked in a run that brought it");
	run.helpers = 0;
	for (int depth = 1; depth <= CYCLE_LAYERS + 1; depth += CYCLE_LAYERS) {
		run.depth = depth;
		nflags_set = 0;
		powers_bring();
		CHECK(flag_was_set(BN6_FLAG_BEAST_OUT) == (depth > CYCLE_LAYERS), "beast: a start on layer %d %s it", depth, depth > CYCLE_LAYERS ? "without" : "with");
	}
	/* the words of a run that brought it */
	run.helpers = HELP_BEAST;
	profile.seen_intro = true;
	profile.runs = 5;
	for (int k = 0; k < 4; ++k) {
		profile.beast = k & 1 ? BEAST_TAUGHT : 0;
		profile.nest_clears = k & 2 ? 1 : 0;   /* (Dad's call about the Nest first, on an odd run) */
		const char *words = town_intro(NULL);
		char what[64];
		snprintf(what, sizeof what, "a run's start with BeastOut, %s, %s", k & 1 ? "taught" : "first", k & 2 ? "Dad's call before" : "alone");
		check_talk(what, words);
		/* (told once, by Dad who unlocked it: docs/voice/rules.md, What nobody says) */
		CHECK(!strstr(words, "CybeastButton") == !!(k & 1), "%s: %s word of it: \"%s\"", what, k & 1 ? "a" : "no", words);
		CHECK(!!strstr(words, "@D Lan,it's Dad. I've unlocked") == (k == 0), "%s: Dad's call: \"%s\"", what, words);
	}
	run.helpers = 0;
	CHECK(!strstr(town_intro(NULL), "CybeastButton"), "beast: a run's start without it names the CybeastButton");
	profile = profile_was;
	run = run_was;
}

/* Another game's chips as BN6's (src/core/xchips.c; docs/multirom/guest-battles.md,
 * Guest battles), on made-up tables: paired by name each way (a name the
 * other game gives two chips comes back from either; a chip it lacks, or
 * a nameless one, pairs none); a code re-read as the other game's chip of
 * that name has it, the same letter, else its *, else its first (a
 * playtester's Thunder S went in as BN5's Thunder *, which has B, L, P
 * and *); the folder's chips that sit out, each once, in its order. */
static void test_xchips(void) {
	/* (their names' numbers: Cannon 1, WhiCapsl 2, Sword 3, none, HiCannon 5; the other game's Sword, Cannon, DarkSwrd, Cannon) */
	static const uint16_t names6[6] = { 0, 1, 2, 3, 0, 5 }, namesx[6] = { 0, 3, 1, 1003, 1, 0 };
	uint16_t to_x[6], from_x[6];
	int paired = xchips_pair(names6, 6, namesx, 6, to_x, from_x);
	CHECK(paired == 2, "xchips: two of BN6's chips pair by name (%d)", paired);
	CHECK(to_x[1] == 2 && to_x[3] == 1 && !to_x[0] && !to_x[2] && !to_x[4] && !to_x[5], "xchips: Cannon as the other's 2 (its first), Sword as its 1, "
		"WhiCapsl, HiCannon and a nameless chip as none (%d %d %d %d %d)", to_x[1], to_x[3], to_x[2], to_x[4], to_x[5]);
	CHECK(from_x[1] == 3 && from_x[2] == 1 && from_x[4] == 1 && !from_x[0] && !from_x[3] && !from_x[5], "xchips: back, both Cannons as BN6's Cannon, "
		"DarkSwrd and a nameless chip as none (%d %d %d %d %d)", from_x[1], from_x[2], from_x[4], from_x[3], from_x[5]);
	static const uint8_t cannon[4] = { 0, 1, 2, 26 }, thunder[4] = { 1, 11, 15, 26 }, two[4] = { 3, 5, 0xFF, 0xFF },
		star[4] = { 26, 0xFF, 0xFF, 0xFF }, none[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
	CHECK(xchips_code(cannon, 1) == 1 && xchips_code(cannon, 26) == 26 && xchips_code(two, 5) == 5, "xchips: a code the record has kept");
	CHECK(xchips_code(cannon, 18) == 26 && xchips_code(thunder, 18) == 26, "xchips: a code it lacks as its * (Cannon S, Thunder S: %d %d)",
		xchips_code(cannon, 18), xchips_code(thunder, 18));
	CHECK(xchips_code(two, 18) == 3, "xchips: without a *, as its first code (%d)", xchips_code(two, 18));
	CHECK(xchips_code(star, 0) == 26, "xchips: the All * helper's record, every code in * (%d)", xchips_code(star, 0));
	CHECK(xchips_code(none, 7) == 7, "xchips: a record of no codes leaves the code (%d)", xchips_code(none, 7));
	/* (WhiCapsl twice, HiCannon, an empty slot both ways, and an id past
	 * the table: three sit out, the first two named) */
	const uint16_t folder[8] = { 1 | 0 << CHIP_ID_BITS, 2 | 26 << CHIP_ID_BITS, 2 | 26 << CHIP_ID_BITS, 5 | 7 << CHIP_ID_BITS, 0xFFFF, 0, 400 | 1 << CHIP_ID_BITS, 3 | 4 << CHIP_ID_BITS };
	uint16_t out[2] = { 0, 0 };
	int n = xchips_out(folder, 8, to_x, 6, out, 2);
	CHECK(n == 3 && out[0] == 2 && out[1] == 5, "xchips: three of the folder's chips sit out, WhiCapsl and HiCannon first (%d: %d %d)", n, out[0], out[1]);
	CHECK(!xchips_out(folder, 1, to_x, 6, out, 2), "xchips: a folder of paired chips has none out");
	/* (a reward in the first of the folder's S, A and B both records
	 * have, on odd rows only: Cannon in A, Thunder in B, a chip with none
	 * of them as it was) */
	const uint8_t sab[3] = { 19, 1, 2 }, cannon6[4] = { 0, 1, 2, 26 };
	CHECK(xchips_fit(cannon, cannon6, sab, 2, 1) == 0, "xchips: an odd row's Cannon in the folder's A (%d)", xchips_fit(cannon, cannon6, sab, 2, 1));
	CHECK(xchips_fit(cannon, cannon6, sab, 2, 2) == 2, "xchips: an even row's Cannon as it was (%d)", xchips_fit(cannon, cannon6, sab, 2, 2));
	CHECK(xchips_fit(thunder, cannon6, sab, 11, 3) == 1, "xchips: Thunder in B, which both have (%d)", xchips_fit(thunder, cannon6, sab, 11, 3));
	CHECK(xchips_fit(two, cannon6, sab, 3, 5) == 3, "xchips: no code of the folder in both: as it was (%d)", xchips_fit(two, cannon6, sab, 3, 5));
	const uint8_t nofolder[3] = { 0, 0, 0 };
	CHECK(xchips_fit(cannon, cannon6, nofolder, 2, 1) == 2, "xchips: a folder of no codes leaves it (%d)", xchips_fit(cannon, cannon6, nofolder, 2, 1));
	/* (BN5's names in BN6's text codes first, rom.h's xrom_text_bn6: its
	 * M-Cannon's dash is 0x93, which BN6's table reads as nothing, and its
	 * Roll DS's mark 0x9F, which BN6 has no glyph for; issue #82) */
	static const uint8_t mcannon5[] = { 0x17, 0x93, 0x0D, 0x26, 0x33, 0x33, 0x34, 0x33, 0xE6 }, rollds5[] = { 0x1C, 0x34, 0x31, 0x31, 0x9F, 0xE6 };
	static char names5[3][XCHIP_NAME];
	uint8_t bn6[32];
	rom_text_bytes(bn6, xrom_text_bn6(XROM_BN5_DS_US, mcannon5, sizeof mcannon5, bn6, sizeof bn6), names5[1], XCHIP_NAME);
	rom_text_bytes(bn6, xrom_text_bn6(XROM_BN5_DS_US, rollds5, sizeof rollds5, bn6, sizeof bn6), names5[2], XCHIP_NAME);
	CHECK(!strcmp(names5[1], "M-Cannon") && !strcmp(names5[2], "RollDS"), "xchips: BN5's M-Cannon and its Roll DS spelt as BN6's (%s %s)", names5[1], names5[2]);
	/* (the names' numbers: one where the USA cartridges spell two alike, whichever cartridges are read) */
	CHECK(xchips_name_no(6, 1) == 1 && xchips_name_no(5, 1) == 1 && xchips_name_no(4, 1) == 1 && !xchips_name_no(6, 0) && !xchips_name_no(5, 424) &&
		!xchips_name_no(4, 389) && !xchips_name_no(6, 1024), "xchips: Cannon one name in the three games, none out of their ids");
	CHECK(xchips_name_no(6, xreg_rows[5].bn6) == xchips_name_no(5, xreg_rows[5].bn5), "xchips: a registry row's name its own game's");
	/* (BN4's names in BN6's codes: its dash 0x40, plus 0x46 and dot 0x4E,
	 * each its own code, BN6's 0x98, 0x9E and 0xA6; docs/multirom/bn4-chips.md,
	 * The census) */
	static const uint8_t atk4[] = { 0x0B, 0x39, 0x30, 0x46, 0x02, 0x01, 0xE6 }, mcannon4[] = { 0x17, 0x40, 0x0D, 0x26, 0x33, 0x33, 0x34, 0x33, 0xE6 },
		driver4[] = { 0x1A, 0x4E, 0x0E, 0x37, 0x2E, 0x3B, 0x2A, 0x37 };
	char bn4name[3][XCHIP_NAME];
	rom_text_bytes(bn6, xrom_text_bn6(XROM_BN4_RED_SUN_US, atk4, sizeof atk4, bn6, sizeof bn6), bn4name[0], XCHIP_NAME);
	rom_text_bytes(bn6, xrom_text_bn6(XROM_BN4_RED_SUN_US, mcannon4, sizeof mcannon4, bn6, sizeof bn6), bn4name[1], XCHIP_NAME);
	rom_text_bytes(bn6, xrom_text_bn6(XROM_BN4_RED_SUN_US, driver4, sizeof driver4, bn6, sizeof bn6), bn4name[2], XCHIP_NAME);
	CHECK(!strcmp(bn4name[0], "Atk+10") && !strcmp(bn4name[1], "M-Cannon") && !strcmp(bn4name[2], "P.Driver"), "xchips: BN4's Atk+10, M-Cannon and "
		"P.Driver spelt as BN6's (%s %s %s)", bn4name[0], bn4name[1], bn4name[2]);
	/* (BN4's Navi chips by Navi and version, made-up records: ids 1-3 a
	 * Navi's V1, SP and DS, 4 another's V1, 5 an SP of another family, 6 a
	 * standard chip whose first parameter is 3, 7 a DS whose V1 is an SP) */
	static const uint8_t ver[8] = { 0, 0, 3, 4, 0, 3, 3, 4 }, cls4[8] = { 0, 1, 1, 1, 1, 1, 0, 1 };
	static const uint16_t navi[8] = { 0, 0x0C2F, 0x0C2F, 0x0C2F, 0x0C02, 0x0C06, 0x0C02, 0x0C06 };
	CHECK(xchips_v1_of(ver, navi, cls4, 8, 2) == 1 && xchips_v1_of(ver, navi, cls4, 8, 3) == 1, "xchips: BN4's SP and DS by their V1 (%d %d)",
		xchips_v1_of(ver, navi, cls4, 8, 2), xchips_v1_of(ver, navi, cls4, 8, 3));
	CHECK(!xchips_v1_of(ver, navi, cls4, 8, 1) && !xchips_v1_of(ver, navi, cls4, 8, 5) && !xchips_v1_of(ver, navi, cls4, 8, 6) &&
		!xchips_v1_of(ver, navi, cls4, 8, 7) && !xchips_v1_of(ver, navi, cls4, 8, 0), "xchips: a V1, another Navi's, a standard chip, a DS after an SP: none");
	CHECK(xchips_sp(226) && !xchips_sp(224) && !xchips_sp(225) && !xchips_sp(223) && xchips_sp(277) && !xchips_sp(280), "xchips: BN6's SP every third from HeatMan's");
	CHECK(!xchips_bn4_paid(205) && xchips_reward_bn4(205 | 18 << 9) == (0x4000 | XCHIPS_STAND_IN), "xchips: no BN4 chip paired without the ROMs, the stand-in");
	/* (a dark chip of BN4's never a reward, though it plays: BN4's row 114 names ElemDark; FlmLine1, GutsMan and Cannon not kept out) */
	const XChipReg4 *chain = xreg4_of(211);
	CHECK(chain && chain->bn6 == XREG_BUGCHAIN && chain->codes[1] == CHIP_CODE_STAR && chain->how == XREG_MOVED,
		"xchips: the Square lends BugChain *");
	const int excluded[] = { 281, 286, 287, 288 };
	for (unsigned i = 0; i < sizeof excluded / sizeof excluded[0]; ++i) {
		const XChipReg4 *row = xreg4_of(excluded[i]);
		CHECK(row && row->how == XREG_EXCLUDED && !library_plays(row->bn6), "xchips: source-only BN4 chips stay out");
	}
	CHECK(xchips_kept_out(0) && xchips_kept_out(697) && xchips_kept_out(601) && xchips_kept_out(527) && xchips_kept_out(730) && xchips_kept_out(XREG_BUGCHAIN) &&
		!xchips_kept_out(595) && !xchips_kept_out(535) && !xchips_kept_out(1), "xchips: BN4's dark chips and BugChain kept out of solo rewards");
	/* (a reward entry of BN5's as BN6's: no chip paired without the ROMs,
	 * the stand-in's zenny; zenny, BugFrags and none as they are) */
	CHECK(xchips_reward_bn6(0x0001) == (0x4000 | XCHIPS_STAND_IN) && xchips_reward_bn6(0x43E8) == 0x43E8 && xchips_reward_bn6(0xC003) == 0xC003 &&
		xchips_reward_bn6(0xFFFF) == 0xFFFF, "xchips: BN5's rewards as BN6's without a pairing");
}

/* BN5's text in BN6's codes (rom.h, xrom_text_bn6; docs/rom/bn5-world.md,
 * BN5's text): BN6 put its five version marks at 0x40-0x44, so BN5's codes
 * from 0x40 are five on, its marks and punctuation where BN6 has their
 * glyphs, its DS mark as the letters D and S, a glyph BN6 lacks left out;
 * letters and digits the same. Both fonts compared glyph for glyph. */
static void test_xtext(void) {
	static const struct { uint8_t in[8]; int n; const char *ascii; } cases[] = {
		{ { 0x17, 0x93, 0x0D, 0x26, 0x33, 0x33, 0x34, 0x33 }, 8, "M-Cannon" },   /* (its dash) */
		{ { 0x18, 0x26, 0x3B, 0x2E, 0x99, 0x03, 0x01 }, 7, "Navi+20" },          /* (its +, BN6's 0x9E; read as BN6's 0x99 it was an x) */
		{ { 0x1C, 0x34, 0x31, 0x31, 0x9E }, 5, "Roll\x04" },                     /* (its SP mark, BN6's 0x43) */
		{ { 0x1C, 0x34, 0x31, 0x31, 0x9F }, 5, "RollDS" },                        /* (its DS mark, which BN6 lacks) */
		{ { 0x0B, 0xB0, 0x0C }, 3, "AB" },                                        /* (its omega, which BN6 lacks) */
		{ { 0x0B, 0x98, 0x0C, 0xE6, 0x0D }, 5, "A?B" },                           /* (its ?, and the end at a command) */
	};
	for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
		uint8_t bn6[16];
		char ascii[24];
		size_t n = xrom_text_bn6(XROM_BN5_DS_US, cases[i].in, (size_t)cases[i].n, bn6, sizeof bn6);
		rom_text_bytes(bn6, n, ascii, sizeof ascii);
		CHECK(!strcmp(ascii, cases[i].ascii), "xtext: BN5's case %d reads %s, not %s", (int)i, ascii, cases[i].ascii);
	}
	const uint8_t kana[] = { 0x40, 0x92, 0x94, 0xA0, 0xAD };
	uint8_t out[8];
	CHECK(xrom_text_bn6(XROM_BN5_DS_US, kana, sizeof kana, out, sizeof out) == 5 && out[0] == 0x45 && out[1] == 0x97 && out[2] == 0x99 &&
		out[3] == 0xA3 && out[4] == 0xB0, "xtext: BN5's codes past BN6's marks, five and three on (%02X %02X %02X %02X %02X)", out[0], out[1],
		out[2], out[3], out[4]);
	/* (its room kept: the DS mark's two letters at its end, one of them) */
	const uint8_t ds[] = { 0x0B, 0x9F };
	CHECK(xrom_text_bn6(XROM_BN5_DS_US, ds, sizeof ds, out, 2) == 2 && out[1] == 0x0E, "xtext: the room for its text kept");
	/* (Lan's name in kanji, 0x37 and 0x38 in the Japanese build, the only two among its kana: 0x3A on in the USA one) */
	CHECK(rom_codes("\u71B1\u6597", out, sizeof out) == 2 && out[0] == 0x71 && out[1] == 0x72, "xtext: Lan's name in kanji (%02X %02X)", out[0], out[1]);
	/* (BN6's own text, and another game's that spells as BN6's: as it is) */
	CHECK(xrom_text_bn6(XROM_COUNT, kana, sizeof kana, out, sizeof out) == 5 && out[0] == 0x40, "xtext: text of no game BN6's numbers differ from");
}

/* A name of a registry's row as the install reads it (BN5's DS mark the letters D and S): the row's comment, the name
 * generated there from the ROMs; a version mark ([SP]) its byte */
static void cells_name(const char *name, char out[ROM_NAME]) {
	static const char *const marks[5] = { "[RV]", "[BX]", "[EX]", "[SP]", "[FZ]" };
	size_t n = 0;
	for (const char *p = name; *p && n + 1 < ROM_NAME;) {
		int mark = -1;
		for (int k = 0; k < 5; ++k)
			if (!strncmp(p, marks[k], 4)) mark = k;
		out[n++] = mark >= 0 ? (char)(1 + mark) : *p;
		p += mark >= 0 ? 4 : 1;
	}
	out[n] = 0;
}

/* every row of a registry's file (game 5 or 4): its name past eight cells has its listed cut, and fitted it keeps to
 * BN6's eight; how many rows, how many past eight in `*past` */
static int cells_rows(const char *path, int game, int *past) {
	FILE *f = fopen(path, "r");
	CHECK(f != NULL, "names' cells: %s not read (run from the tree's root)", path);
	if (!f) return 0;
	char line[512];
	int rows = 0;
	while (fgets(line, sizeof line, f)) {
		int index, id;
		char *open = strstr(line, "/* "), *close = open ? strstr(open, " */") : NULL;
		if (sscanf(line, " { %d, %d, XREG_", &index, &id) != 2 || !close) continue;
		*close = 0;
		char name[ROM_NAME];
		cells_name(open + 3, name);
		++rows;
		if (text_count(name) <= BN6_CHIP_NAME_CELLS) continue;
		++*past;
		int cut = xchips_cells_cut(game, index);
		/* (a cut the series' own or the smallest, looked up and listed: no name past eight left to the fallback) */
		CHECK(cut > 0 && cut < (int)strlen(name) && name[cut] >= 'a' && name[cut] <= 'z' && text_count(name) == BN6_CHIP_NAME_CELLS + 1,
			"names' cells: BN%d's %d (%s) is %d cells and has no listed cut of one small letter (xchips_cells.c)", game, index, open + 3,
			text_count(name));
		xchips_cells_fit(game, index, name);
		CHECK(text_count(name) == BN6_CHIP_NAME_CELLS, "names' cells: BN%d's %d (%s) fitted to %d cells", game, index, open + 3, text_count(name));
	}
	fclose(f);
	return rows;
}

/* A moved chip's name in BN6's eight cells (issue #732; xchips_cells.h): BN6's lists draw every glyph of a name and
 * pad to eight, so a ninth puts every row under it a cell late. Every registry row's name read, and the fit itself */
static void test_name_cells(void) {
	int past5 = 0, past4 = 0;
	int rows5 = cells_rows("src/core/xchips_registry.c", 5, &past5), rows4 = cells_rows("src/core/xchips_registry_bn4.c", 4, &past4);
	CHECK(rows5 == xreg_count && rows4 == xreg4_count, "names' cells: %d and %d rows read, the registries hold %d and %d", rows5, rows4,
		xreg_count, xreg4_count);
	/* (BN5's longer DS Navi chip names, DjangoDS eight as it is; none of BN4's) */
	CHECK(past5 == 17 && past4 == 0, "names' cells: %d of BN5's names and %d of BN4's past eight cells, 17 and 0 known", past5, past4);
	/* (the fallback: the last small vowel past the first letter, then the last small letter, then the end; a Japanese
	 * name's last long bar or small tsu, then its last kana. A listed cut: ColonelDS as ColonlDS. A name of eight as it
	 * is, the VP mark one cell) */
	static const struct { int game, index; const char *name, *fitted; } fits[] = {
		{ 5, 1, "AbcdefghiXY", "AbcdfgXY" }, { 5, 247, "ColonelDS", "ColonlDS" }, { 5, 280, "DjangoDS", "DjangoDS" },
		{ 6, 1, "Mettaur\6", "Mettaur\6" }, { 6, 16, "StarFish\6", "StarFsh\6" },
		{ 5, 235, "マグネットマンDS", "マグネトマンDS" }, { 5, 253, "トマホークマンDS", "トマホクマンDS" }, { 5, 265, "ブリザードマンDS", "ブリザドマンDS" },
		{ 5, 1, "アクアカガミンDS", "アクアカガミDS" }, { 5, 226, "ジャイロマンDS", "ジャイロマンDS" },
	};
	for (size_t i = 0; i < sizeof fits / sizeof *fits; ++i) {
		char name[ROM_NAME];
		snprintf(name, sizeof name, "%s", fits[i].name);
		xchips_cells_fit(fits[i].game, fits[i].index, name);
		CHECK(!strcmp(name, fits[i].fitted), "names' cells: %s fitted to %s, not %s", fits[i].name, name, fits[i].fitted);
	}
}

/* BN5's chips' code (issue #82's C3; docs/multirom/chips-code.md):
 * the generated units (src/emu/xchips_bn5.c) each a recipe the installer
 * takes in the chips' region, numbered by BN5's own number and homed in
 * order; the moved chips (src/core/xchips_moved.c) each a registry row of
 * XREG_MOVED playing a unit's number, and every such row one of them. */
static void test_chip_code(void) {
	static const XvRegion region = { XC_CODE, XC_CODE_END, XC_ART, XC_END, XC_STUBS, XC_POWERS }, helpers = { XC_HELPERS, XC_POWERS, XC_ART, XC_END, XC_STUBS, XC_POWERS };
	char why[160] = "";
	CHECK(xchips_bn5_count >= 4 && xchips_bn5_count <= XC_UNITS, "chips' code: %d units", xchips_bn5_count);
	bool units = false;
	for (int i = 0; i < xchips_bn5_count; ++i) {
		const XChipUnit *u = &xchips_bn5[i];
		/* (the helpers first, their code before the homes, no table's entry) */
		bool helper = u->kind == XCHIP_HELPER;
		CHECK(!helper || !units, "chips' code: the helper %s before the units", u->code.name);
		units |= !helper;
		CHECK(xvirus_code_ok(&u->code, helper ? &helpers : &region, why, sizeof why), "chips' code: %s refused: %s", u->code.name, why);
		int number = helper ? 0 : u->kind == XCHIP_ATTACK ? 0x50 + u->bn5 : (u->kind == XCHIP_SUPPORT ? XC_FIRST_SUPPORT : XC_FIRST_NAVI) + u->bn5;
		CHECK(u->number == number && u->home == XC_HOMES + XC_HOME_SIZE * (uint32_t)i && u->code.nblocks > 0 &&
			(u->entry & 1) && xvirus_block_of(&u->code, u->entry & ~1u), "chips' code: %s's number %#x by BN5's, its home and entry", u->code.name, u->number);
		CHECK(u->kind != XCHIP_ATTACK || (u->number >= XATTACK_CHIPS && u->number < XATTACK_CHIPS_END), "chips' code: %s among the chips' families",
			u->code.name);
		CHECK(u->kind == XCHIP_ATTACK || u->number < XC_ROUTINES, "chips' code: %s within its routines' table", u->code.name);
		/* (its types shared with the tracks installed before it, the moved objects' and the Navis', one copy a type) */
		CHECK(shared_moved_before(&u->code, TRACK_CHIPS, i) && moved_once(&u->code, TRACK_CHIPS), "chips' code: %s shares a type no track before "
			"it moved, or moves one another did", u->code.name);
		for (int k = 0; k < i && !helper; ++k)
			CHECK(xchips_bn5[k].kind != u->kind || xchips_bn5[k].number != u->number, "chips' code: %s's number twice", u->code.name);
	}
	int moved = 0;
	for (int i = 0; i < xchips_moved_count; ++i) {
		const XChipMoved *m = &xchips_moved[i];
		/* (an own row's, or BN6's own chip of a name whose code is BN5's: tools/xchiprecipe.py's SAME_MOVED, DarkPlus) */
		const XChipReg *r = xreg_at(m->bn6), *named = r ? NULL : xreg_named(m->bn6);
		bool unit = false;
		for (int k = 0; k < xchips_bn5_count && !unit; ++k) {
			const XChipUnit *u = &xchips_bn5[k];
			unit = u->kind == XCHIP_ATTACK ? m->family == u->number
			                               : m->family == (u->kind == XCHIP_SUPPORT ? BN6_CHIP_SUPPORT_FAMILY : BN6_CHIP_NAVI_FAMILY) && m->sub == u->number;
		}
		CHECK(((r && (r->how == XREG_MOVED || r->how == XREG_PA || r->how == XREG_DARK)) || (named && named->how == XREG_SAME)) && unit &&
			xchips_moved_of(m->bn6) == m, "chips' code: moved chip %d a moved row, a Program Advance's, a DarkChip's or one of BN6's own "
			"by name, playing a unit", m->bn6);
		moved += !r || r->how != XREG_MOVED;
	}
	for (int i = 0; i < xreg_count; ++i)
		if (xreg_rows[i].how == XREG_MOVED) {
			++moved;
			CHECK(xchips_moved_of(xreg_rows[i].bn6) != NULL, "chips' code: the registry's moved chip %d plays a unit", xreg_rows[i].bn6);
		}
	CHECK(moved == xchips_moved_count && moved >= 10, "chips' code: as many chips moved as rows (CrakOut, DublCrak, TripCrak, HotBody1-3, Jealousy, "
		"NrthWind, MetaGel, Blinder and on: %d, %d)", moved, xchips_moved_count);
	/* (their songs: each in one of BN6's empty slots, one BN5 sound one slot, no slot two sounds') */
	int songs = 0;
	for (int i = 0; i < xchips_bn5_count; ++i)
		for (int k = 0; k < xchips_bn5[i].nsongs; ++k) {
			const XcSong *x = &xchips_bn5[i].songs[k];
			++songs;
			CHECK(x->slot >= 0x40 && x->slot <= 0x62, "chips' code: %s's sound %#x at slot %#x, one of BN6's empty ones the sounds take", xchips_bn5[i].code.name,
				x->song, x->slot);
			for (int j = 0; j <= i; ++j)
				for (int q = 0; q < xchips_bn5[j].nsongs && (j < i || q < k); ++q) {
					const XcSong *y = &xchips_bn5[j].songs[q];
					CHECK((y->song == x->song) == (y->slot == x->slot), "chips' code: sounds %#x and %#x, slots %#x and %#x: one sound one slot", y->song, x->song,
						y->slot, x->slot);
				}
		}
	CHECK(songs >= 2, "chips' code: MetaGel's and Blinder's sounds copied in (%d)", songs);
	const XChipMoved *crak = xchips_moved_of(298), *wind = xchips_moved_of(457);
	CHECK(crak && crak->family == 0x6B && wind && wind->family == BN6_CHIP_SUPPORT_FAMILY && wind->sub == 0x3F && !xchips_moved_of(1),
		"chips' code: CrakOut BN5's family 0x1B as 0x6B, NrthWind its support routine 0x15 as 0x3F, Cannon none");
}

/* The chip registry (src/core/xchips_registry.c; docs/multirom/chip-registry.md, The
 * chip registry, issue #82): the table as decided (Team Colonel's chips a
 * run can meet, one chip per name, the rest in BN6's free ids), its checks
 * failing on made-up rows that break each rule, and its lookups both ways. */
/* A folder entry's form (src/core/chip_entry.h): nine bits as BN6 has
 * them, ten for ten-bit chip ids, and the converter a run saved with
 * nine-bit folders goes through once (docs/engine/saves.md) */
/* BN4's chip units' art's room (xchips_bn4_art.h): a sprite's place names its row, so the placing is a function of the
 * slots in play alone; and every unit's sprite is a row of it, each its own, none installed */
static void test_chip_art_room(void) {
	CHECK(XC4_SLOTS >= 32 && XC4_SLOTS <= 63 && XC4_ROOM_SLOT(XC4_SLOTS) <= XC4_END && 2u * XC4_SLOTS <= XC4_ROOM_TAGS,
		"art's room: %u slots, their tags and the room's end", (unsigned)XC4_SLOTS);
	CHECK(xchips_bn4_art_slots(0, XC4_SLOT) == 1 && xchips_bn4_art_slots(1, XC4_SLOT) == 2 && xchips_bn4_art_slots(511, 4) == 1 &&
		xchips_bn4_art_slots(8, 0x3900) == 8, "art's room: the slots a row's sprite takes");
	int slots = (int)XC4_SLOTS;
	CHECK(xchips_bn4_art_place(0, 3, slots) == 0 && xchips_bn4_art_place(0x7, 2, slots) == 3 && xchips_bn4_art_place(0x65, 2, slots) == 3 &&
		xchips_bn4_art_place(0x65, 3, slots) == 7, "art's room: the lowest run of slots free");
	CHECK(xchips_bn4_art_place(~(uint64_t)0, 1, slots) == -1 && xchips_bn4_art_place(0, slots + 1, slots) == -1 &&
		xchips_bn4_art_place(((uint64_t)1 << (slots - 1)) - 1, 1, slots) == slots - 1 && xchips_bn4_art_place(((uint64_t)1 << (slots - 1)) - 1, 2, slots) == -1,
		"art's room: no run past its end");
	static const XvRegion region = XC4_REGION;
	/* (XC4_FIRST_ACTOR's numbers, xchips_code.c first_actor_stage: a side's four words from the battle state's +0xD0, 0x10 a side) */
	CHECK(BN6_BATTLE_PLAYERS - BN6_BATTLE_STATE == 0xD0 && BN6_BATTLE_PLAYER_STEP == 0x10 && BN6_BATTLE_PLAYER_SLOTS == 4 &&
		XC4_FIRST_ACTOR == FREE_BN4_CHIP_STUBS, "chips' code: the first actor's routine reads BN6's battle state's actors as laid out");
	/* (XC4_COLL_PANEL_WORD's: BN4's collision data's +8 to +0xB, BN6's +0xA to +0xD, field for field) */
	CHECK(BN4_COLL_PANEL_X == 8 && BN6_COLL_PANEL_X == 0xA && BN6_COLL_PANEL_Y == 0xB && BN4_COLL_PANEL_BYTE == 0xA && BN6_COLL_PANEL_BYTE == 0xC &&
		BN4_COLL_COUNTER == 0xB && BN6_COLL_COUNTER == 0xD && XC4_COLL_PANEL_WORD >= XC4_FIRST_ACTOR + 0x1C,
		"chips' code: the panel word's routine reads BN6's collision data's fields as BN4's word lays them out");
	/* (XC4_SOULS_SIDE's: a side's block 0x20 bytes, by the object's +0x16, after the panel word's routine) */
	CHECK(BN6_SOULS_SIDE == 1 << 5 && BN6_T1_ALLIANCE == 0x16 && XC4_SOULS_SIDE >= XC4_COLL_PANEL_WORD + 0x10 && XC4_SOULS_BASE == BN6_SOULS &&
		BN6_SOUL_PRESSES + 1 < BN6_SOULS_SIDE && BN6_SOUL_WINDOW < 32 && BN6_SOUL_PRESSES < 32,
		"chips' code: the Souls block's routine finds a side's block as BN6_SOULS lays them out, its fields within a strb's reach");
	char why[160] = "";
	int rows = 0;
	for (int u = 0; u < xchips_bn4_count; ++u) {
		const XVirusFamily *f = &xchips_bn4[u].code;
		CHECK(!f->nblocks || xvirus_code_ok(f, &region, why, sizeof why), "art's room: %s refused: %s", f->name, why);
		for (int i = 0; i < f->nsprites; ++i, ++rows)
			CHECK(f->sprites[i].at == XC4_ROOM_ROW(rows) && xchips_bn4_art_slots(rows, f->sprites[i].room) <= slots,
				"art's room: %s's sprite %d is row %d of the room and fits it", f->name, i, rows);
	}
	CHECK(rows > 0 && rows <= (int)XC4_ROWS, "art's room: %d rows", rows);
}

/* A BN4 chip unit whose moved object is an actor (its code's `states`, the object the actors' runner runs: TimeBomb's
 * bomb): its table in BN6's layout, the engine's eight then its own, at its home's XC4_HOME_STATES clear of its shims and
 * of a wait's wrapper, and named by a number row of its code; a table with none of its own past the engine's is refused */
static void test_chip_actor_states(void) {
	static const XvRegion region = XC4_REGION;
	char why[160] = "";
	int actors = 0;
	CHECK(XC4_HOME_VENEERS <= XC4_HOME_STATES && XC4_HOME_STATES + 4u * XV_STATES_MAX <= XC4_HOME_WAIT, "chips' actors: the table's place in a unit's home");
	for (int u = 0; u < xchips_bn4_count; ++u) {
		const XChipUnit *c = &xchips_bn4[u];
		const XVirusFamily *f = &c->code;
		if (!f->nstates) continue;
		++actors;
		bool own = f->nstates > 8 && f->nstates <= XV_STATES_MAX, named = false;
		for (int i = 8; i < f->nstates; ++i) own = own && f->states[i].own;
		for (int i = 0; i < f->nnumbers; ++i) named = named || f->numbers[i].now == c->home + XC4_HOME_STATES;
		CHECK(own && named, "chips' actors: %s's %d states, its own from 8, its table named by a number row", f->name, f->nstates);
		CHECK(XC4_HOME_VENEERS + xvirus_shims_room(f) <= XC4_HOME_STATES, "chips' actors: %s's shims end before its table", f->name);
		XVirusFamily bad = *f;
		bad.nstates = 8;
		CHECK(xvirus_code_ok(f, &region, why, sizeof why) && !xvirus_code_ok(&bad, &region, why, sizeof why),
			"chips' actors: %s's table taken, and refused with the engine's eight alone", f->name);
	}
	CHECK(actors >= 1, "chips' actors: %d units", actors);
}

static void test_chip_entry(void) {
	/* (Cannon A, Cannon B, BN6's junk chip 389 in code 27 as its cheat test
	 * gives it, id 511 *, none, empty) */
	const uint16_t nine[6] = { 0x0001, 0x0201, 0x3785, 0x35FF, 0xFFFF, 0x0000 };
	const uint16_t ten[6] = { 0x0001, 0x0401, 0x6D85, 0x69FF, 0xFFFF, 0x0000 };
	bool same = true;
	for (int i = 0; i < 6; ++i) {
		same = same && chip_entry_widen(nine[i], 10) == ten[i] && chip_entry_widen(nine[i], 9) == nine[i];
		uint16_t e = chip_entry_from9(nine[i]);
		if (nine[i] != CHIP_ENTRY_NONE) same = same && chip_entry_id(e) == chip9_id(nine[i]) && chip_entry_code(e) == chip9_code(nine[i]);
	}
	CHECK(same, "chip entry: nine-bit entries widened to ten bits, and read alike in this build's form");
	uint16_t folder[30];
	for (int i = 0; i < 30; ++i) folder[i] = nine[i % 6];
	chip_entries_from9(folder, 30);
	bool all = true;
	for (int i = 0; i < 30; ++i) all = all && folder[i] == chip_entry_widen(nine[i % 6], CHIP_ID_BITS);
	CHECK(all, "chip entry: a folder converted in place");
	/* (an id past 511 in ten bits: 600 in code C, and in *) */
	uint16_t c600 = (uint16_t)(600u | 2u << 10), s600 = (uint16_t)(600u | 26u << 10);
	CHECK(c600 == 0x0A58 && (c600 & 0x3FFu) == 600 && c600 >> 10 == 2 && (s600 & 0x3FFu) == 600 && s600 >> 10 == 26,
		"chip entry: id 600 holds in ten bits beside its code");
	CHECK(CHIP_ENTRY(1, 1) == chip_entry(1, 1) && chip_entry_id(chip_entry(CHIP_ID_MASK, 26)) == CHIP_ID_MASK,
		"chip entry: the constant form and the function agree");
	/* (the profile's Library to 1023: 600 in its own bytes, past BN6's flags) */
	Profile keep = profile;
	memset(&profile, 0, sizeof profile);
	bool lib = meta_library_add(600) && meta_library_has(600) && !meta_library_has(601) && !meta_library_add(600) &&
		profile.library_w[(600 - 512) / 8] && meta_library_add(1023) && meta_library_add(511) && profile.library_x[(511 - 320) / 8] &&
		!meta_library_add(1024) && !meta_library_has(1024);
	profile = keep;
	CHECK(lib, "chip entry: the profile's Library holds ids to 1023");
	/* (a reward's forms: a chip to 511 in nine bits beside zenny, HP and BugFrags; a chip past 511 its wide form, kind
	 * 2 or 3 with bit 13, which no row's HP reaches: 800 at most) */
	bool nine9 = reward_chip(1, 0) == 0x0001 && reward_chip(511, 26) == 0x35FF && reward_is_chip(0x35FF) && reward_chip_id(0x35FF) == 511 &&
		reward_chip_code(0x35FF) == 26 && reward_kind(0x4064) == REWARD_ZENNY && reward_amount(0x4064) == 100 && reward_kind(0x8320) == REWARD_HP &&
		reward_amount(0x8320) == 800 && !reward_is_chip(0x8320) && reward_kind(0xC005) == REWARD_BUGFRAGS && !reward_is_chip(REWARD_NONE);
	CHECK(nine9, "reward: a chip to 511, zenny, HP and BugFrags read as BN6 splits them");
	bool wide = true;
	for (unsigned id = 512; id < 1024; id += 7)
		for (unsigned code = 0; code <= 26; code += 13) {
			uint16_t r = reward_chip(id, code);
			wide = wide && r != REWARD_NONE && r >> 14 >= 2 && (r & REWARD_WIDE) && reward_is_chip(r) && reward_kind(r) == REWARD_CHIP &&
				reward_chip_id(r) == id && reward_chip_code(r) == code;
		}
	CHECK(wide && reward_chip(600, 0) == 0xA058, "reward: a chip past 511 in the wide form and back, 600 A as 0xA058");
	/* (the pack's entries: BN6's own to 319, none for 320-410, the extension's in place from 411, the ids from 512 in
	 * the entries of 320 on, none for the 32 Program Advances' ids past them, the cart's save RAM's from 635 to the ids'
	 * end, between BN6's own save and its small blocks; no two ids one entry) */
	const uint32_t pack = 0x02002230u;
	bool entries = bn6_pack_entry(pack, 1) == pack + 12 && bn6_pack_entry(pack, 319) == pack + 12 * 319 && !bn6_pack_entry(pack, 320) &&
		!bn6_pack_entry(pack, 410) && bn6_pack_entry(pack, 411) == BN6_PACK_EXT + 12 * 91 && bn6_pack_entry(pack, 511) == BN6_PACK_EXT + 12 * 191 &&
		bn6_pack_entry(pack, 512) == BN6_PACK_EXT && bn6_pack_entry(pack, 602) == BN6_PACK_EXT + 12 * 90 && !bn6_pack_entry(pack, 603) &&
		!bn6_pack_entry(pack, 634) && bn6_pack_entry(pack, 635) == BN6_PACK_SAVE && bn6_pack_entry(pack, 700) == 0x0E006D1Cu &&
		bn6_pack_entry(pack, 733) == BN6_PACK_SAVE + 12 * 98 && bn6_pack_entry(pack, 1023) == BN6_PACK_SAVE + 12 * 388 && !bn6_pack_entry(pack, 1024);
	for (unsigned a = 0; a < 1024 && entries; ++a)
		for (unsigned b = a + 1; b < 1024; ++b)
			if (bn6_pack_entry(pack, a) && bn6_pack_entry(pack, a) == bn6_pack_entry(pack, b)) entries = false;
	CHECK(BN6_PACK_SAVE_FIRST == 635 && BN6_PACK_SAVE_FIRST == XREG4_REST_FIRST && BN6_PACK_SAVE_END == CHIPS_IDS && BN6_PACK_SAVE_BYTES == 4668 &&
		BN6_SAVE_MAIN + BN6_SAVE_MAIN_SIZE <= SRAM_PACK && BN6_PACK_SAVE_MARK == SRAM_PACK && BN6_PACK_SAVE + BN6_PACK_SAVE_BYTES <= SRAM_PACK_END &&
		SRAM_PACK_END <= BN6_SAVE_BLOCK_1 && BN6_SAVE_BLOCK_1 + 0x28 <= BN6_SAVE_BLOCK_2 && BN6_SAVE_BLOCK_2 + 0x78 <= BN6_SAVE_BLOCK_3 &&
		BN6_SAVE_BLOCK_3 + 0x80 == BN6_SAVE_RAM + BN6_SAVE_RAM_SIZE,
		"pack: the save RAM's entries, ids 635-1023, between BN6's save (to %08x) and its small blocks (from %08x)",
		(unsigned)(BN6_SAVE_MAIN + BN6_SAVE_MAIN_SIZE), (unsigned)BN6_SAVE_BLOCK_1);
	CHECK(entries && BN6_PACK_EXT + 12 * 192 == RAM_PACK_EXT_END, "pack: every id's entry its own, the ids from 512 in the entries no pack counted");
	/* (a chip of the save RAM's entries whole, id 700: a folder's entry of it and back, a reward of it, its place in the profile's
	 * Library, its pack entry; the game's side of it, given, counted, saved in a state and loaded, runs on mGBA in
	 * tests/test_emu_pack.c) */
	uint16_t e700 = chip_entry(700, 3), r700 = reward_chip(700, 3);
	Profile keep700 = profile;
	memset(&profile, 0, sizeof profile);
	bool held700 = chip_entry_id(e700) == 700 && chip_entry_code(e700) == 3 && reward_is_chip(r700) && reward_chip_id(r700) == 700 &&
		reward_chip_code(r700) == 3 && meta_library_add(700) && meta_library_has(700) && !meta_library_has(699) && !meta_library_has(701) &&
		profile.library_w[(700 - 512) / 8] == 1u << (700 % 8) && bn6_pack_entry(pack, 700) == BN6_PACK_SAVE + 12 * (700 - BN6_PACK_SAVE_FIRST);
	profile = keep700;
	CHECK(held700, "chip 700: a folder's entry %04x, a reward %04x, the Library's bit and the pack's entry %08x", e700, r700,
		(unsigned)bn6_pack_entry(pack, 700));
}

static void test_chip_registry(void) {
	char why[96] = "";
	int bad = xreg_check(xreg_rows, xreg_count, why, sizeof why);
	CHECK(!bad, "registry: the table holds its rules (%s)", why);
	int own = 0, plays = 0, dark = 0, pas = 0, high = 0;
	for (int i = 0; i < xreg_count; ++i) {
		own += xreg_own(&xreg_rows[i]);
		plays += xreg_rows[i].how == XREG_RECORD;
		dark += xreg_rows[i].how == XREG_DARK;
		pas += xreg_rows[i].how == XREG_PA;
		high += xreg_own(&xreg_rows[i]) && xreg_rows[i].bn6 >= 320 && xreg_rows[i].how != XREG_CAPSULE;
	}
	CHECK(xreg_count == 315 && own == 187 && plays == 9 && dark == 7 && pas == 20, "registry: 315 chips, 187 of ids of their own, "
		"9 native attacks, 7 DarkChips, 20 Program Advances (%d %d %d %d %d)", xreg_count, own, plays, dark, pas);
	CHECK(xreg_named(533) == xreg_of_bn5(222) && xreg_named(534) == xreg_of_bn5(223) && xreg_named(730) == xreg_of_bn5(303) &&
		!xchips_kept_out(533) && xchips_kept_out(534) && xchips_kept_out(730), "registry: DS aliases respect dark victory and flame rules");
	CHECK(xreg_at(764) && xreg_at(764)->type == XCHIPS_GIGA && xreg_at(765) && xreg_at(765)->type == 1 &&
		xreg_at(766) && xreg_at(766)->type == XCHIPS_GIGA, "registry: OmegaRkt and ChaosL are Gigas, LeaderR a Mega");
	/* (MeddySoul's two capsules BN6 has no chip of the name of, past BN4's last id: never a run's find; BN6's
	 * own three keep their ids, docs/multirom/souls.md, MeddySoul's capsules) */
	const XChipReg *yel = xreg_of_bn5(380), *blk = xreg_of_bn5(381);
	CHECK(yel && yel->bn6 == XREG_CAPSULE_FIRST && yel->how == XREG_CAPSULE && blk && blk->bn6 == XREG_CAPSULE_FIRST + 1 &&
		blk->how == XREG_CAPSULE && xreg_at(734) == yel && !xreg4_at(734) && !xreg4_at(735) && !xreg_of_bn5(382) &&
		xreg_at(735) == blk && yel->type > XCHIPS_GIGA && blk->type > XCHIPS_GIGA,
		"registry: YelCapsl at 734, BlkCapsl at 735, never a find (their pack entries, the cart's save RAM's, never given); WhiCapsl BN6's own");
	static const XChipReg stray[] = { { 380, 600, XREG_CAPSULE, 0, 0xFF, { 0x00, 0x01, 0x02, 0x1A }, 3, 5 } };
	CHECK(xreg_check(stray, 1, why, sizeof why) == 1, "registry: a capsule outside the capsules' ids refused");
	CHECK(high == 20 + 100 + 15 + 16 + 5, "registry: the Program Advances and 136 chips past 319, in the pack's extension (%d)", high);
	/* (BN5's last Program Advances: three in the spare ids below BN6's per-battle bits' end, two past nine bits, whose bit
	 * is the engine's, xchips_wide.c) */
	const XChipReg *noise = xreg_of_bn5(346), *pile = xreg_of_bn5(349);
	CHECK(noise && noise->bn6 == 365 && noise->how == XREG_PA && pile && pile->bn6 == 604 && pile->how == XREG_PA &&
		pile->bn6 - BN6_PA_WIDE_FIRST < BN6_PA_WIDE_COUNT && !bn6_pack_entry(0x02002230u, 603) && !bn6_pack_entry(0x02002230u, 604),
		"registry: BigNoise at 365, PileDrvr at 604, a wide Program Advance's bit in the engine's word and no pack entry");
	/* (the Navi chips past nine bits: CloudMan's to Django's at 512-526, each with a pack entry, docs/rom/chips-code.md, The
	 * pack past 511) */
	const XChipReg *cloud = xreg_of_bn5(266), *django_ds = xreg_of_bn5(280);
	bool wide_rows = cloud && cloud->bn6 == 512 && cloud->how == XREG_MOVED && django_ds && django_ds->bn6 == 526 && xreg_at(526) == django_ds;
	for (int i = 0; i < xreg_count; ++i)
		if (xreg_own(&xreg_rows[i]) && xreg_rows[i].bn6 >= 512 && xreg_rows[i].how != XREG_PA && xreg_rows[i].how != XREG_CAPSULE) wide_rows = wide_rows && bn6_pack_entry(0x02002230u, xreg_rows[i].bn6) != 0;
	CHECK(wide_rows, "registry: CloudMan's V1 at 512, DjangoDS at 526, every chip past 511 a folder can hold with a pack entry");
	/* (the Darkloids' first batch in the free ids, 511 held for the wide
	 * rewards: docs/multirom/bn4-chips.md, Past 511) */
	const XChipReg *shade = xreg_of_bn5(260), *bliz_ds = xreg_of_bn5(265);
	CHECK(shade && shade->bn6 == 505 && shade->how == XREG_MOVED && bliz_ds && bliz_ds->bn6 == 510 && xreg_at(510) == bliz_ds && !xreg_at(XREG_HELD),
		"registry: ShadeMan's V1 at 505, BlizManDS at 510, nothing at 511");
	static const XChipReg moved_row[] = { { 91, 298, XREG_MOVED, 0, 0xFF, { 0x1A, 0xFF, 0xFF, 0xFF }, 0, 4 } };
	static const XChipReg no_way[] = { { 91, 298, XREG_CAPSULE + 1, 0, 0xFF, { 0x1A, 0xFF, 0xFF, 0xFF }, 0, 4 } };
	CHECK(!xreg_check(moved_row, 1, why, sizeof why) && xreg_check(no_way, 1, why, sizeof why) == 1, "registry: a moved chip's row taken, a way past it refused");
	const XChipReg *ws = xreg_of_bn5(9), *cannon = xreg_of_bn5(1), *atk = xreg_of_bn5(149), *z = xreg_of_bn5(218);
	CHECK(ws && ws->bn6 == 204 && ws->how == XREG_RECORD && ws->twin == 23 && xreg_at(204) == ws, "registry: BN5's WideSht1 is 204, over BN6's WideSht");
	CHECK(cannon && cannon->bn6 == 1 && cannon->how == XREG_SAME && !xreg_at(1), "registry: BN5's Cannon is BN6's own");
	CHECK(atk && atk->bn6 == 192 && atk->how == XREG_ALIAS, "registry: Attck+10 is BN6's Atk+10, which BN6's hand merges by its id");
	const XChipReg *drill = xreg_of_bn5(72);
	CHECK(z && xreg_own(z) && z->how == XREG_MOVED && drill && drill->bn6 == 208 && drill->how == XREG_MOVED,
		"registry: Z Saver an id of its own (BN6's of its name a pseudo-chip no folder holds), it and DrilArm1 BN5's own code moved");
	CHECK(xreg_at(767) && xreg_at(767) == xreg_of_bn5(215) && xreg_at(767)->type == 1 &&
		xreg_at(942) && xreg_at(942) == xreg_of_bn5(219) && xreg_at(942)->type == 1 &&
		xreg_at(767)->how == XREG_RECORD && xreg_at(942)->how == XREG_MOVED &&
		bn6_pack_entry(BN6_PACK_EXT, 767) && bn6_pack_entry(BN6_PACK_EXT, 942), "registry: Otenko and GunDelEX are BN5 Mega rewards");
	CHECK(!xreg_of_bn5(310) && !xreg_of_bn5(313), "registry: BugCharg and Phoenix out");
	CHECK(xreg_free_id(203) && xreg_free_id(510) && xreg_free_id(512) && xreg_free_id(1023) && !xreg_free_id(XREG_HELD) &&
		!xreg_free_id(221) && !xreg_free_id(368) && !xreg_free_id(410) && !xreg_free_id(1024),
		"registry: the free ids, to 1023 (ten bits), BN6's own, its pseudo-chips' and the wide rewards' 511 not");
	/* (made-up rows, each breaking one rule) */
	static const XChipReg twice[] = { { 9, 204, XREG_RECORD, 23, 0xFF, { 0 }, 0, 0 }, { 9, 205, XREG_PENDING, 0, 0xFF, { 0 }, 0, 0 } };
	static const XChipReg taken[] = { { 12, 221, XREG_PENDING, 0, 0xFF, { 0 }, 0, 0 } };
	static const XChipReg two_at[] = { { 12, 411, XREG_PENDING, 0, 0xFF, { 0 }, 0, 0 }, { 13, 411, XREG_PENDING, 0, 0xFF, { 0 }, 0, 0 } };
	static const XChipReg no_twin[] = { { 9, 204, XREG_RECORD, 0, 0xFF, { 0 }, 0, 0 } };
	static const XChipReg pseudo[] = { { 218, 381, XREG_SAME, 0, 0xFF, { 0 }, 0, 0 } };
	static const XChipReg pa[] = { { 323, 350, XREG_PA, 0, 0xFF, { 0 }, 0, 5 } };
	CHECK(xreg_check(twice, 2, why, sizeof why) == 2 && xreg_check(taken, 1, why, sizeof why) == 1 && xreg_check(two_at, 2, why, sizeof why) == 2 &&
		xreg_check(no_twin, 1, why, sizeof why) == 1 && xreg_check(pseudo, 1, why, sizeof why) == 1 && xreg_check(pa, 1, why, sizeof why) == 1,
		"registry: a BN5 id twice, an id BN6 uses, an id twice, a playing record without its twin, a pseudo-chip's pair, a PA of no PA type: refused");
}

/* A registered chip's record (src/core/xchips_record.c): BN5's numbers,
 * BN6's icon element, its twin's behaviour, out of BN6's Library; a
 * placeholder's; the folder editor's ABC place; BN5's icons' colours; the
 * battle deck without the chips that sit out. Made-up records. */
static void test_chip_records(void) {
	static const int icon[][2] = { { 0, 0 }, { 3, 3 }, { 4, 10 }, { 5, 4 }, { 6, 5 }, { 7, 10 }, { 8, 6 }, { 9, 7 }, { 10, 8 }, { 11, 9 }, { 12, 10 }, { 13, 11 }, { 40, 10 } };
	for (size_t i = 0; i < sizeof icon / sizeof *icon; ++i)
		CHECK(xrec_icon_element(icon[i][0]) == icon[i][1], "records: BN5's icon element %d as BN6's %d (%d)", icon[i][0], icon[i][1], xrec_icon_element(icon[i][0]));
	uint8_t bn5[XREC_SIZE] = { 0x0B, 0x0C, 0x0D, 0xFF, 2, 0, 1, 0, 10, 0x4A, 0x14, 0x25, 0, 0, 4, 0, 3, 0, 0, 0, 0, 0, 0, 22 }, twin[XREC_SIZE] = { 0 }, out[XREC_SIZE];
	bn5[BN6_CHIP_ATTACK_POWER] = 70;
	twin[BN6_CHIP_FAMILY] = 0x30;
	twin[BN6_CHIP_LOCK_ON] = 1;
	twin[BN6_CHIP_LOCK_ON_TYPE] = 3;
	XChipReg reg = { 9, 204, XREG_RECORD, 23, 0xFF, { 0x0B, 0x0C, 0x0D, 0xFF }, 0, 10 };
	XRecordFrom in = { bn5, twin, &reg, 509, { 0x08C11000u, 0x08C20000u, 0x08C30000u } };
	xrec_from_bn5(&in, out);
	CHECK(!memcmp(out, bn5, 4) && out[BN6_CHIP_FAMILY] == 0x30 && out[BN6_CHIP_SUBFAMILY] == 0 && out[BN6_CHIP_LOCK_ON] == 1 && out[BN6_CHIP_LOCK_ON_TYPE] == 3 &&
		out[BN6_CHIP_EFFECT_FLAGS] == 0x0A && out[BN6_CHIP_PARAMS] == 3 && get16(out + BN6_CHIP_ATTACK_POWER) == 70 && out[BN6_CHIP_LIBRARY_NUMBER] == 0 &&
		get16(out + BN6_CHIP_ALPHA_SORT) == 509 && get16(out + BN6_CHIP_ID_SORT) == 204 && out[BN6_CHIP_DARK_ID] == 0xFF && get32(out + BN6_CHIP_ICON_PTR) == 0x08C11000u &&
		get32(out + BN6_CHIP_PALETTE_PTR) == 0x08C30000u && out[BN6_CHIP_ELEMENT] == 1, "records: WideSht1 over WideSht's family with BN5's numbers, out of the Library");
	reg.sub = 2;
	xrec_from_bn5(&in, out);
	CHECK(out[BN6_CHIP_SUBFAMILY] == 2, "records: a subfamily of the row's own (DarkWide's)");
	in.twin = NULL;
	put16(bn5 + BN6_CHIP_ATTACK_POWER, 1045);
	bn5[BN6_CHIP_EFFECT_FLAGS] = 0xDA;
	xrec_from_bn5(&in, out);
	CHECK(out[BN6_CHIP_FAMILY] == XREC_INERT_FAMILY && out[BN6_CHIP_SUBFAMILY] == XREC_INERT_SUB && !out[BN6_CHIP_LOCK_ON] && !out[BN6_CHIP_PARAMS] &&
		!get16(out + BN6_CHIP_ATTACK_POWER) && out[BN6_CHIP_EFFECT_FLAGS] == 0x18, "records: one whose code BN6 lacks inert, its computed power (BN5's) none");
	in.twin = twin;
	xrec_from_bn5(&in, out);
	CHECK(get16(out + BN6_CHIP_ATTACK_POWER) == 1000 + 0xAD && out[BN6_CHIP_EFFECT_FLAGS] == 0x9A && out[BN6_CHIP_FAMILY] == 0x30,
		"records: a twin's computed power (CustSwrd's 1045) at BN6's grown entry, still computed and shown (%d, %02x)", get16(out + BN6_CHIP_ATTACK_POWER), out[BN6_CHIP_EFFECT_FLAGS]);
	in.twin = NULL;
	const XChipMoved moved = { 474, 0x77, 0 };
	in.moved = &moved;
	put16(bn5 + BN6_CHIP_ATTACK_POWER, 1073);
	xrec_from_bn5(&in, out);
	CHECK(get16(out + BN6_CHIP_ATTACK_POWER) == 1000 + 0xC9 && out[BN6_CHIP_EFFECT_FLAGS] == 0x9A && out[BN6_CHIP_FAMILY] == 0x77,
		"records: a moved chip's computed power (CusVolt1's 1073) at BN6's grown entry (%d, %02x)", get16(out + BN6_CHIP_ATTACK_POWER), out[BN6_CHIP_EFFECT_FLAGS]);
	put16(bn5 + BN6_CHIP_ATTACK_POWER, 1048);
	xrec_from_bn5(&in, out);
	CHECK(!get16(out + BN6_CHIP_ATTACK_POWER) && out[BN6_CHIP_EFFECT_FLAGS] == 0x18, "records: a computed power no helper moved: none");
	for (int i = 0; i < xchips_powers_count; ++i)
		CHECK(xchips_powers[i].bn6 >= 0x80 && xchips_powers[i].bn6 == 0x80 + xchips_powers[i].bn5, "records: BN5's computed power %d at BN6's entry 0x80 + its own", 1000 + xchips_powers[i].bn5);
	const uint32_t blank[3] = { 0x087237D0u, 0x086F3AF0u, 0x086F3AF0u };
	XChipReg dark = { 187, 214, XREG_DARK, 142, 0xFF, { 0x11, 0xFF, 0xFF, 0xFF }, 0, 99 };
	xrec_placeholder(&dark, 33, blank, out);
	CHECK(out[0] == 0x11 && out[1] == 0xFF && out[BN6_CHIP_MB] == 99 && out[BN6_CHIP_EFFECT_FLAGS] == BN6_CHIP_DARK_CLASS && !get16(out + BN6_CHIP_ATTACK_POWER) &&
		out[BN6_CHIP_FAMILY] == XREC_INERT_FAMILY && get32(out + BN6_CHIP_ICON_PTR) == 0x087237D0u && get16(out + BN6_CHIP_ID_SORT) == 214 &&
		out[BN6_CHIP_ELEMENT] == 10, "records: a DarkChip's placeholder keeps its codes, MB and class, BN6's blank art");
	/* (BN4's rows, docs/multirom/bn4-chips.md's unit 2: 194 of them, the chips that play first where the pack has an entry,
	 * its Program Advances where the engine keeps their bits, none of BN5's ids) */
	char why[96] = "";
	int bad4 = xreg4_check(xreg4_rows, xreg4_count, xreg_rows, xreg_count, why, sizeof why);
	CHECK(!bad4, "registry: BN4's rows hold their rules (%s)", why);
	int folder4 = 0, pas4 = 0, packed4 = 0;
	for (int i = 0; i < xreg4_count; ++i) {
		folder4 += xreg4_rows[i].how != XREG_PA;
		pas4 += xreg4_rows[i].how == XREG_PA;
		packed4 += xreg4_rows[i].how != XREG_PA && bn6_pack_entry(0x02002230u, xreg4_rows[i].bn6) != 0;
	}
	const XChipReg4 *hole = xreg4_of(82), *driver = xreg4_of(345);
	/* (id 530 retired: BN4's LifeAura is BN6's LifeAur, the owner's call, xreg4_alias) */
	CHECK(xreg4_count == 193 && folder4 == 174 && pas4 == 19 && packed4 == folder4, "registry: BN4's 193 rows, 174 folder chips "
		"(each with a pack entry, 99 of them in the save RAM) and 19 Program Advances (%d %d %d %d)", xreg4_count, folder4, pas4, packed4);
	int saved4 = 0;
	for (int i = 0; i < xreg4_count; ++i) saved4 += xreg4_rows[i].how != XREG_PA && bn6_pack_entry(0x02002230u, xreg4_rows[i].bn6) >= BN6_PACK_SAVE;
	CHECK(saved4 == 99, "registry: BN4's folder chips from 635, 99, in the save RAM's entries (%d)", saved4);
	/* (what a reward may name: an id with a pack entry, never 603-634, the Program Advances' and the gap's, which
	 * xchips.c's reward_as pays as the stand-in's zenny; every BN4 row there a Program Advance, which no reward names) */
	bool holds = !bn6_pack_holds(0) && bn6_pack_holds(1) && bn6_pack_holds(602) && bn6_pack_holds(635) && bn6_pack_holds(733) &&
		bn6_pack_holds(1023) && !bn6_pack_holds(1024) && !bn6_pack_holds(320) && !bn6_pack_holds(410);
	for (unsigned id = BN6_PACK_WIDE_END; id < BN6_PACK_SAVE_FIRST; ++id) holds = holds && !bn6_pack_holds(id);
	for (int i = 0; i < xreg4_count; ++i)
		if (xreg4_rows[i].bn6 >= BN6_PACK_WIDE_END && xreg4_rows[i].bn6 < BN6_PACK_SAVE_FIRST) holds = holds && xreg4_rows[i].how == XREG_PA;
		else if (xreg4_rows[i].how != XREG_PA) holds = holds && bn6_pack_holds(xreg4_rows[i].bn6);
	CHECK(holds, "pack: an entry for 1-319, 411-602 and 635-1023 alone; BN4's rows at 603-634 Program Advances, every folder row held");
	/* (its DarkChips by their MB, docs/multirom/bn4-chips.md's unit 7: the five a run's finds never hold, a flame's) */
	int dark4 = 0;
	static const uint16_t darks4[] = { 187, 189, 190, 192, 193 };   /* DrkCanon, DarkBomb, DrkVulcn, DrkSpred, DrkStage */
	for (int i = 0; i < xreg4_count; ++i) dark4 += xreg4_rows[i].mb == XREG4_DARKCHIP_MB;
	for (unsigned i = 0; i < sizeof darks4 / sizeof *darks4; ++i) dark4 -= xreg4_of(darks4[i]) && xreg4_of(darks4[i])->mb == XREG4_DARKCHIP_MB;
	CHECK(!dark4, "registry: BN4's five DarkChips, and no other row, hold the DarkChips' MB (%d off)", dark4);
	CHECK(xreg4_alias_count == 1 && xreg4_alias[0][0] == 201 && xreg4_alias[0][1] == 182 && !xreg4_of(201) && !xreg4_at(530),
		"registry: BN4's LifeAura is BN6's LifeAur, no row and id 530 no chip's");
	CHECK(hole && hole->bn6 == 527 && xreg4_at(527) == hole && !xreg_at(527) && !xreg4_at(526) && !xreg4_of(310) && driver && driver->how == XREG_PA &&
		driver->bn6 - BN6_PA_WIDE_FIRST < BN6_PA_WIDE_COUNT && !bn6_pack_entry(0x02002230u, driver->bn6),
		"registry: BN4's Hole at 527, BugCharg no row, P.Driver a Program Advance whose bit is the engine's");
	const XChipReg4 twice4[] = { { 82, 527, XREG_PENDING, 0, 0xFF, { 26, 0xFF, 0xFF, 0xFF }, 0, 23 }, { 82, 528, XREG_PENDING, 0, 0xFF, { 26, 0xFF, 0xFF, 0xFF }, 0, 23 } };
	const XChipReg4 bn5s[] = { { 82, 512, XREG_PENDING, 0, 0xFF, { 26, 0xFF, 0xFF, 0xFF }, 0, 23 } }, as_pa[] = { { 82, 605, XREG_PENDING, 0, 0xFF, { 26, 0xFF, 0xFF, 0xFF }, 0, 23 } };
	const XChipReg4 no_entry[] = { { 82, 603, XREG_PENDING, 0, 0xFF, { 26, 0xFF, 0xFF, 0xFF }, 0, 23 } }, pa_low[] = { { 345, 527, XREG_PA, 0, 0xFF, { 0, 1, 2, 26 }, 4, 5 } };
	CHECK(xreg4_check(twice4, 2, xreg_rows, xreg_count, why, sizeof why) == 2 && xreg4_check(bn5s, 1, xreg_rows, xreg_count, why, sizeof why) == 1 &&
		xreg4_check(as_pa, 1, xreg_rows, xreg_count, why, sizeof why) == 1 && xreg4_check(no_entry, 1, xreg_rows, xreg_count, why, sizeof why) == 1 &&
		xreg4_check(pa_low, 1, xreg_rows, xreg_count, why, sizeof why) == 1, "registry: a BN4 id twice, an id of BN5's rows, a folder chip among the "
		"Program Advances' ids or past the pack's without being the rest's, a Program Advance among the folder chips' refused");
	/* (BN4's record as BN6's: its MB, kind and class from +6, +7 and +8; a computed power unshown; inert until its code plays) */
	uint8_t rec4[XREC_SIZE] = { 0x11, 0xFF, 0xFF, 0xFF, 1, 4, 90, 6, 2, BN6_CHIP_COMPUTED_POWER | BN6_CHIP_SHOWS_POWER | BN6_CHIP_IN_LIBRARY | 1, 0, 0x0C, 0x2D };
	rec4[BN6_CHIP_PARAMS] = 7;
	put16(rec4 + BN6_CHIP_ATTACK_POWER, 1047);
	const XChipReg4 sun = { 304, 731, XREG_PENDING, 0, 0xFF, { 0x11, 0xFF, 0xFF, 0xFF }, 2, 90 };
	XRecordFrom4 in4 = { rec4, NULL, &sun, 77, { 0x08C21000u, 0x08C21080u, 0x08C215C0u } };
	xrec_from_bn4(&in4, out);
	CHECK(out[0] == 0x11 && out[BN6_CHIP_ATTACK_ELEMENT] == 1 && out[BN6_CHIP_RARITY] == 4 && out[BN6_CHIP_MB] == 90 && out[BN6_CHIP_LIBRARY_TYPE] == 2 &&
		out[BN6_CHIP_ELEMENT] == 5 && out[BN6_CHIP_EFFECT_FLAGS] == 1 && !get16(out + BN6_CHIP_ATTACK_POWER) && out[BN6_CHIP_FAMILY] == XREC_INERT_FAMILY &&
		out[BN6_CHIP_SUBFAMILY] == XREC_INERT_SUB && !out[BN6_CHIP_PARAMS] && get16(out + BN6_CHIP_ID_SORT) == 731 && get16(out + BN6_CHIP_ALPHA_SORT) == 77 &&
		get32(out + BN6_CHIP_IMAGE_PTR) == 0x08C21080u && out[BN6_CHIP_DARK_ID] == 0xFF,
		"records: a BN4 record as BN6's: its MB, class and kind in BN6's places, a computed power unshown, inert (%d %d %d %02X)",
		out[BN6_CHIP_MB], out[BN6_CHIP_LIBRARY_TYPE], out[BN6_CHIP_ELEMENT], out[BN6_CHIP_EFFECT_FLAGS]);
	/* (... a moved row's computed power BN6's grown entry of BN4's, still computed and shown) */
	const XChipReg4 sp4 = { 225, 536, XREG_MOVED, 221, 0x85, { 0x06, 0xFF, 0xFF, 0xFF }, 1, 68 };
	XRecordFrom4 in_sp = { rec4, rec4, &sp4, 77, { 0x08C21000u, 0x08C21080u, 0x08C215C0u } };
	put16(rec4 + BN6_CHIP_ATTACK_POWER, 1002);
	xrec_from_bn4(&in_sp, out);
	CHECK(get16(out + BN6_CHIP_ATTACK_POWER) == 1000 + XREG4_POWER_FIRST + 2 && (out[BN6_CHIP_EFFECT_FLAGS] & (BN6_CHIP_COMPUTED_POWER | BN6_CHIP_SHOWS_POWER)) ==
		(BN6_CHIP_COMPUTED_POWER | BN6_CHIP_SHOWS_POWER), "records: a moved BN4 chip's computed power (GutsMnSP's 1002) at BN6's grown entry of BN4's (%d, %02x)",
		get16(out + BN6_CHIP_ATTACK_POWER), out[BN6_CHIP_EFFECT_FLAGS]);
	bool number4 = !(out[BN6_CHIP_EFFECT_FLAGS] & BN6_SORT_ODD_FLAG), odd4 = true;
	for (int k = 0; k < 2; ++k) {
		put16(rec4 + BN6_CHIP_ATTACK_POWER, k ? BN4_NUMBRBL_POWER_NO : BN4_DRKCANON_POWER_NO);
		xrec_from_bn4(&in_sp, out);
		odd4 = odd4 && (out[BN6_CHIP_EFFECT_FLAGS] & BN6_SORT_ODD_FLAG) && (out[BN6_CHIP_EFFECT_FLAGS] & BN6_CHIP_SHOWS_POWER);
	}
	CHECK(number4 && odd4, "records: BN4's powers by MegaMan's HP, NumbrBl's and DrkCanon's, show as BN6's own do, ???");
	rec4[BN4_CHIP_KIND] = 14;
	put16(rec4 + BN6_CHIP_ATTACK_POWER, 300);
	xrec_from_bn4(&in4, out);
	CHECK(out[BN6_CHIP_ELEMENT] == 11 && get16(out + BN6_CHIP_ATTACK_POWER) == 300 && (out[BN6_CHIP_EFFECT_FLAGS] & BN6_CHIP_SHOWS_POWER),
		"records: BN4's kind of a Program Advance BN6's icon element of one, a plain power kept");
	/* (one that runs on BN6's own code, XREG_RECORD: its twin's family, lock-on and lock-on type, BN4's parameters kept) */
	const XChipReg4 invis4 = { 133, 558, XREG_RECORD, 177, 0xFF, { 26, 0xFF, 0xFF, 0xFF }, 0, 23 };
	uint8_t twin6[XREC_SIZE] = { 0 };
	twin6[BN6_CHIP_FAMILY] = 0x15; twin6[BN6_CHIP_SUBFAMILY] = 5; twin6[BN6_CHIP_LOCK_ON] = 1; twin6[BN6_CHIP_LOCK_ON_TYPE] = 2;
	XRecordFrom4 on6 = { rec4, twin6, &invis4, 0, { 0 } };
	xrec_from_bn4(&on6, out);
	CHECK(out[BN6_CHIP_FAMILY] == 0x15 && out[BN6_CHIP_SUBFAMILY] == 5 && out[BN6_CHIP_LOCK_ON] == 1 && out[BN6_CHIP_LOCK_ON_TYPE] == 2 && out[BN6_CHIP_PARAMS] == 7,
		"records: a BN4 chip on BN6's code takes its twin's family, subfamily and lock-on, its own parameters");
	/* (one whose code is moved, XREG_MOVED: a support routine's number its subfamily under BN6's support family; an attack
	 * family's, from XREG4_FIRST_ATTACK, its family, BN4's own subfamily kept; BN4's parameters either way, no lock-on) */
	const XChipReg4 shot4 = { 178, 559, XREG_MOVED, 0, 0xA6, { 26, 0xFF, 0xFF, 0xFF }, 0, 23 }, heat4 = { 19, 588, XREG_MOVED, 0, 0xD0, { 1, 2, 3, 26 }, 0, 8 };
	XRecordFrom4 moved4 = { rec4, NULL, &shot4, 0, { 0 } };
	xrec_from_bn4(&moved4, out);
	bool support4 = out[BN6_CHIP_FAMILY] == BN6_CHIP_SUPPORT_FAMILY && out[BN6_CHIP_SUBFAMILY] == 0xA6 && out[BN6_CHIP_PARAMS] == 7 && !out[BN6_CHIP_LOCK_ON];
	rec4[BN6_CHIP_FAMILY] = 0x1E; rec4[BN6_CHIP_SUBFAMILY] = 1;
	moved4.reg = &heat4;
	xrec_from_bn4(&moved4, out);
	CHECK(support4 && out[BN6_CHIP_FAMILY] == 0xD0 && out[BN6_CHIP_SUBFAMILY] == 1 && out[BN6_CHIP_PARAMS] == 7 && !out[BN6_CHIP_LOCK_ON] && !out[BN6_CHIP_LOCK_ON_TYPE],
		"records: a BN4 chip whose code is moved takes its unit's routine under BN6's support family, or its unit's attack family with its own subfamily");
	rec4[BN6_CHIP_FAMILY] = 0x0C; rec4[BN6_CHIP_SUBFAMILY] = 0x2D;
	const XChipReg4 no_twin4[] = { { 82, 527, XREG_RECORD, 0, 0xFF, { 26, 0xFF, 0xFF, 0xFF }, 0, 23 } }, twin_pending[] = { { 82, 527, XREG_PENDING, 168, 0xFF, { 26, 0xFF, 0xFF, 0xFF }, 0, 23 } };
	CHECK(xreg4_check(no_twin4, 1, xreg_rows, xreg_count, why, sizeof why) == 1 && xreg4_check(twin_pending, 1, xreg_rows, xreg_count, why, sizeof why) == 1 &&
		!xreg4_check(&invis4, 1, xreg_rows, xreg_count, why, sizeof why), "registry: a BN4 row on BN6's code names its twin, a pending one none");
	/* (a Program Advance of BN4's whose code is moved names its unit as a moved chip does, its row XREG_PA still; one that names
	 * none is inert) */
	const XChipReg4 sprd4 = { 321, 606, XREG_PA, 0, 0xD0, { 0, 1, 2, 26 }, 4, 5 }, ring4 = { 332, 611, XREG_PA, 0, 0x8D, { 0, 1, 2, 26 }, 4, 5 },
		hoky4 = { 338, 617, XREG_PA, 0, 0xFF, { 0, 1, 2, 26 }, 4, 5 };
	rec4[BN6_CHIP_FAMILY] = 0x1E; rec4[BN6_CHIP_SUBFAMILY] = 1;
	moved4.reg = &sprd4;
	xrec_from_bn4(&moved4, out);
	bool pa_attack = out[BN6_CHIP_FAMILY] == 0xD0 && out[BN6_CHIP_SUBFAMILY] == 1 && out[BN6_CHIP_PARAMS] == 7;
	rec4[BN6_CHIP_FAMILY] = BN4_CHIP_MISC_FAMILY; rec4[BN6_CHIP_SUBFAMILY] = 0x0D;
	moved4.reg = &ring4;
	xrec_from_bn4(&moved4, out);
	bool pa_misc = out[BN6_CHIP_FAMILY] == BN6_CHIP_MISC_FAMILY && out[BN6_CHIP_SUBFAMILY] == 0x8D;
	moved4.reg = &hoky4;
	xrec_from_bn4(&moved4, out);
	CHECK(pa_attack && pa_misc && out[BN6_CHIP_FAMILY] == XREC_INERT_FAMILY && !xreg4_check(&sprd4, 1, xreg_rows, xreg_count, why, sizeof why) &&
		!xreg4_check(&hoky4, 1, xreg_rows, xreg_count, why, sizeof why), "records: a BN4 Program Advance whose row names its unit takes the "
		"unit's family or routine, one that names none is inert");
	rec4[BN6_CHIP_FAMILY] = 0x0C; rec4[BN6_CHIP_SUBFAMILY] = 0x2D;
	/* (BN4's recipes in BN6's grown list, xchips_pas_bn4.c: each a Program Advance of the rows that names its unit, every part
	 * a row that plays, BN6's kinds; with BN5's they fit the list's room, a word each for BN6's 43, theirs and the 0) */
	uint32_t pa_bytes = 0;
	bool pas4_ok = true;
	unsigned darkneo = 0;
	for (int i = 0; i < xchips_pas_count; ++i) pa_bytes += 4u + 2u * (xchips_pas[i].kind == 4 ? xchips_pas[i].n : 1u);
	for (int i = 0; i < xchips_pas4_count; ++i) {
		const XChipPa *q = &xchips_pas4[i];
		const XChipReg4 *pa = xreg4_at(q->pa);
		pa_bytes += 4u + 2u * (q->kind == 4 ? q->n : 1u);
		pas4_ok = pas4_ok && pa && pa->how == XREG_PA && pa->sub != 0xFF && (q->kind == 0 || q->kind == 4) && q->n <= XCHIP_PA_PARTS;
		for (int j = 0; pas4_ok && j < (q->kind == 4 ? q->n : 1); ++j) {
			const XChipReg4 *part = xreg4_at(q->parts[j]);
			if (q->pa == 605 && j == 2) {
				pas4_ok = q->kind == 4 && q->n == 3 && q->parts[0] == 528 && q->parts[1] == 587 &&
					(q->parts[2] == 301 || q->parts[2] == 306) && pa->twin && pa->sub == 0xC6;
				darkneo |= q->parts[2] == 301 ? 1u : 2u;
			} else pas4_ok = part && (part->how == XREG_MOVED || part->how == XREG_RECORD);
		}
	}
	CHECK(darkneo == 3u && xchips_kept_out(XREG_BUGCHAIN), "DarkNeo requires DrkLine, NetBattle-only BugChain and native Bass or BassAnly");
	CHECK(pas4_ok && xchips_pas4_count > 0 && pa_bytes + 4u * (BN6_PA_COUNT + (uint32_t)(xchips_pas_count + xchips_pas4_count) + 1u) <= FREE_CHIP_PAS_END - FREE_CHIP_PAS,
		"Program Advances: BN4's recipes are of rows that name their unit, their parts rows that play, and fit the list's room with BN5's (%u bytes)", (unsigned)pa_bytes);
	/* (one whose code is moved, XREG_MOVED: BN6's support family and the row's subfamily; a Navi chip's, the family its row's
	 * twin gives it; BN4's ground kind, 8, which BN5's icons number the Cursor's: Null) */
	const XChipReg4 guts4 = { 224, 535, XREG_MOVED, 221, 0x85, { 6, 0xFF, 0xFF, 0xFF }, 1, 32 };
	XRecordFrom4 navi4 = { rec4, NULL, &guts4, 0, { 0 }, 0 };
	rec4[BN4_CHIP_KIND] = 8;
	xrec_from_bn4(&navi4, out);
	bool guts_support4 = out[BN6_CHIP_FAMILY] == BN6_CHIP_SUPPORT_FAMILY && out[BN6_CHIP_SUBFAMILY] == 0x85 && out[BN6_CHIP_ELEMENT] == 10;
	navi4.family = BN6_CHIP_NAVI_FAMILY;
	xrec_from_bn4(&navi4, out);
	CHECK(guts_support4 && out[BN6_CHIP_FAMILY] == BN6_CHIP_NAVI_FAMILY && out[BN6_CHIP_SUBFAMILY] == 0x85 && out[BN6_CHIP_PARAMS] == 7 &&
		!xreg4_check(&guts4, 1, xreg_rows, xreg_count, why, sizeof why),
		"records: a moved BN4 chip's record takes BN6's support family, a Navi chip's its twin's, its unit's number; BN4's ground kind Null");
	xrec_placeholder4(&sun, 9, blank, out);
	CHECK(out[0] == 0x11 && out[BN6_CHIP_MB] == 90 && out[BN6_CHIP_LIBRARY_TYPE] == 2 && out[BN6_CHIP_FAMILY] == XREC_INERT_FAMILY &&
		get32(out + BN6_CHIP_ICON_PTR) == 0x087237D0u && get16(out + BN6_CHIP_ID_SORT) == 731, "records: a BN4 chip's placeholder keeps its codes, class and MB");
	const char *names[] = { "Cannon", "AirShot", "WideSwrd", "", "Zeta" };
	const uint16_t places[] = { 52, 5, 509, 7, 0 };
	CHECK(xrec_abc_place("WideSht1", names, places, 5) == 52 && xrec_abc_place("WideSwrd2", names, places, 5) == 509 &&
		xrec_abc_place("Aaa", names, places, 5) == 1 && xrec_abc_place("Zz", names, places, 5) == 509, "records: the ABC place after the name before");
	uint8_t pal5[32] = { 0 }, pal6[32] = { 0 }, map[16];
	put16(pal6 + 2 * 3, 0x001F);   /* (BN6's 3 red, its others black) */
	put16(pal5 + 2 * 12, 0x001E);  /* (BN5's 12 near red) */
	xrec_icon_colours(pal5, pal6, map);
	CHECK(map[0] == 0 && map[9] == 9 && map[12] == 3, "records: BN5's icon colours 0-9 as they are, 12 as BN6's nearest (%d %d)", map[9], map[12]);
	uint8_t ic[0x80];
	memset(ic, 0xC9, sizeof ic);
	xrec_icon_recolour(ic, map);
	CHECK(ic[0] == 0x39 && ic[0x7F] == 0x39, "records: an icon's two pixels a byte recoloured (%02X)", ic[0]);
	uint8_t sits[XREG_IDS / 8] = { 0 };
	sits[204 >> 3] |= 1u << (204 & 7);
	uint16_t deck[8] = { 1, CHIP_ENTRY(204, 11), 5, CHIP_ENTRY(204, 11), 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF };
	unsigned first;
	int taken = xrec_deck_sit_out(deck, 8, sits, 3, &first);
	CHECK(taken == 2 && deck[0] == 1 && deck[1] == 5 && deck[2] == 0xFFFF && first == 2u, "records: two chips sit out of the deck, the second of its first "
		"three among them, the rest in order (%d %04X %04X %u)", taken, deck[1], deck[2], first);
}

/* The shared heart lives in the extra art. Its name stays put while the
 * form, letter and health in the native card follow the active partner. */
static void test_pet_card(void) {
	int id = partner_chip(1, PET_RARE2);
	uint8_t mark[BN6_CHIP_GLYPH];
	uint8_t *font = R.data + rom_off(BN6_CHIP_FONT);
	memset(font + BN6_MARK_RV * BN6_CHIP_GLYPH + 36, 1, 24);
	memset(font + BN6_MARK_SP * BN6_CHIP_GLYPH + 36, 2, 24);
	chips_vp_mark(mark, false);
	CHECK(mark[11] == 0 && mark[12] == 1 && mark[35] == 1 && mark[36] == 2 && mark[59] == 2 && mark[60] == 0,
		"chips: VP stacks the lower halves of RV and SP in one version cell");
	uint32_t icon = get32(chips_record(id) + BN6_CHIP_ICON_PTR);
	CHECK(icon >= CHIPS_ART && chips_bytes(icon, 128) && icon == get32(chips_record(partner_chip(23, PET_V1)) + BN6_CHIP_ICON_PTR),
		"chips: Mettaur and Gunner share a heart icon");
	CHECK(get32(chips_record(id) + BN6_CHIP_IMAGE_PTR) == get32(chips_record(1) + BN6_CHIP_IMAGE_PTR),
		"chips: a call on an empty test drop table keeps the source picture");
	const uint8_t *wind = chips_record(partner_chip(PET_WINDBOX, PET_V1));
	CHECK(get16(chips_record(id) + BN6_CHIP_ATTACK_POWER) == partner_blow(1, PET_RARE2).power && (chips_record(id)[BN6_CHIP_EFFECT_FLAGS] & BN6_CHIP_SHOWS_POWER),
		"chips: a call shows what it deals");
	CHECK(!get16(wind + BN6_CHIP_ATTACK_POWER) && !(wind[BN6_CHIP_EFFECT_FLAGS] & BN6_CHIP_SHOWS_POWER), "chips: a WindBox's call shows no power");
	CHECK(chips_call(id, 1, 150, 150) && chips_record(id)[BN6_CHIP_CODES] == 1, "chips: live call uses B");
	char desc[64];
	chips_desc_lines(id, desc, sizeof desc);
	CHECK(!strcmp(desc, "Rare2 Pet\nHits row\nHP150/150"), "chips: VP info fits three nine-cell rows (%s)", desc);
	chips_call(id, 1, 0, 150);
	chips_desc_lines(id, desc, sizeof desc);
	CHECK(!strcmp(desc, "Rare2 Pet\nResting\nHP0/150"), "chips: a deleted partner needs to rest (%s)", desc);
	id = partner_chip(PET_WINDBOX, PET_SP);
	chips_call(id, 1, 90, 190);
	chips_desc_lines(id, desc, sizeof desc);
	CHECK(!strcmp(desc, "SP Pet\nPulls 12s\nHP90/190"), "chips: a WindBox says how long and which way (%s)", desc);
}

/* The chips' image (src/core/chips.c) over a made-up BN6 ROM without BN5's:
 * BN6's records and names as they are, the registry's ids as placeholders
 * (their codes, "BN5-9", sitting out), 512 records, names of ids past
 * BN6's archives; and a BN5 description's script in BN6's codes, its
 * commands kept (rom.c, xrom_script_bn6). */
static void test_chips_image(void) {
	static RomLayout layout;
	layout.chip_data = 0x1000;
	layout.chip_names[0] = 0x8000;
	layout.chip_names[1] = 0x9000;
	layout.chip_descs[0] = 0xA000;
	layout.chip_descs[1] = 0xB000;
	R.data = calloc(ROM_SIZE, 1);
	R.layout = &layout;
	chips_forget();
	if (!R.data) { CHECK(false, "chips: no memory for a made-up ROM"); return; }
	uint8_t *cannon = R.data + 0x1000 + XREC_SIZE;
	cannon[0] = 0; cannon[1] = 1; cannon[2] = 2; cannon[3] = 26;
	put16(cannon + BN6_CHIP_ATTACK_POWER, 40);
	/* (names: two entries, "Cannon" for 1) */
	static const uint8_t names0[] = { 4, 0, 5, 0, 0xE6, 0x0D, 0x26, 0x33, 0x33, 0x34, 0x33, 0xE6 };
	memcpy(R.data + 0x8000, names0, sizeof names0);
	ChipInfo ci;
	chip_info(1, &ci);
	CHECK(!strcmp(ci.name, "Cannon") && !strcmp(ci.codes, "ABC*") && ci.power == 40, "chips: BN6's Cannon as its ROM has it (%s %s %d)", ci.name, ci.codes, ci.power);
	chip_info(204, &ci);
	char desc[64];
	chip_desc(204, desc, sizeof desc);
	CHECK(!strcmp(ci.name, "BN5-9") && !strcmp(ci.codes, "LMN") && ci.mb == 10 && chips_sits_out(204) && !chips_sits_out(1) && chips_bn5(204) && !chips_from_bn5(),
		"chips: BN5's WideSht1 without its ROM a placeholder of its codes, sitting out (%s %s %d)", ci.name, ci.codes, ci.mb);
	CHECK(!strcmp(desc, "Unusable on this system"), "chips: the placeholder's description (%s)", desc);
	test_pet_card();
	CHECK(chips_record(511) && chips_record(1023) && !chips_record(1024) && get16(chips_record(204) + BN6_CHIP_ID_SORT) == 204,
		"chips: 1024 records, the registry's its id's sort place");
	/* (BN4's Hole without its ROM: the placeholder of its row) */
	chip_info(527, &ci);
	chip_desc(527, desc, sizeof desc);
	CHECK(!strcmp(ci.name, "BN4-82") && !strcmp(ci.codes, "*") && ci.mb == 23 && chips_sits_out(527) && chips_bn4(527) && !chips_bn5(527) && !chips_bn4(204) &&
		!strcmp(desc, "Unusable on this system") && get16(chips_record(527) + BN6_CHIP_ID_SORT) == 527,
		"chips: BN4's Hole without its ROM a placeholder of its code and MB, sitting out (%s %s %d: %s)", ci.name, ci.codes, ci.mb, desc);
	/* (BN6's own DarkChips, which BN6 keeps no description for: ours without BN5's ROM; every DarkChip a run can hand out, the twelve
	 * kinds' chips and BN4's dark ones, has a description) */
	chip_desc(286, desc, sizeof desc);
	CHECK(!strcmp(desc, "Sword 400 with a BugFrag"), "chips: DrkSword's description without BN5's ROM is ours (%s)", desc);
	for (int k = 0; k < DARK_KINDS; ++k) {
		int id = dark_chip_id(k);
		chip_desc(id, desc, sizeof desc);
		CHECK(id && desc[0], "chips: dark kind %d (chip %d) has a description (%s)", k, id, desc);
	}
	for (int i = 0; i < xreg4_dark_count; ++i) {
		chip_desc(xreg4_dark_ids[i], desc, sizeof desc);
		CHECK(desc[0], "chips: BN4's dark chip %d has a description (%s)", xreg4_dark_ids[i], desc);
	}
	/* (--dev alias=600: chip 600 a copy of Cannon, its record, name and description: ten-bit ids' proof) */
	chips_alias(600, 1);
	ChipInfo al;
	chip_info(600, &al);
	CHECK(!strcmp(al.name, "Cannon") && !strcmp(al.codes, "ABC*") && al.power == 40 && !memcmp(chips_record(600), chips_record(1), 0x2C),
		"chips: an alias at 600 is Cannon, record and name (%s %s %d)", al.name, al.codes, al.power);
	chip_info(601, &al);
	CHECK(!al.name[0] || strcmp(al.name, "Cannon"), "chips: 601 none of its own");
	chips_alias(0, 0);
	chip_info(XREG_HELD, &ci);
	CHECK(!ci.name[0], "chips: an id past BN6's archives and the registry's (511, the wide rewards') has no name (%s)", ci.name);
	CHECK(chips_bytes(0x08001000u + XREC_SIZE, 4) == cannon && !chips_bytes(0x0BFFFFFFu, 4) && chips_bytes(CHIPS_RECORDS, XREC_SIZE) == chips_record(0),
		"chips: bytes by bus address, the player's ROM below 8 MB, the chips' place past EMU_FREE");
	free(R.data);
	R.data = NULL;
	R.layout = NULL;
	chips_forget();
	CHECK(!chips_record(1), "chips: none without a ROM");
	static const uint8_t script[] = { 0xE8, 0x06, 0x01, 0x01, 0xF1, 0x00, 0x00, 0x17, 0x93, 0x0D, 0xE9, 0x0B, 0x9E, 0xE7, 0x01, 0xE6, 0xE8, 0x07 };
	uint8_t out[32];
	size_t n = xrom_script_bn6(XROM_BN5_DS_US, script, sizeof script, out, sizeof out);
	static const uint8_t want[] = { 0xE8, 0x06, 0x01, 0x01, 0xF1, 0x00, 0x00, 0x17, 0x98, 0x0D, 0xE9, 0x0B, 0x43, 0xE7, 0x01, 0xE6 };
	CHECK(n == sizeof want && !memcmp(out, want, sizeof want), "chips: a BN5 description's script in BN6's codes, its commands kept, to its end (%d)", (int)n);
	/* (BN4's text in BN6's codes: its punctuation, 0x40 to 0x57, BN6's 0x58 on) */
	static const uint8_t bn4s[] = { 0x1A, 0x4E, 0x0E, 0x40, 0x46, 0x4A, 0x57, 0x58, 0x3F };
	static const uint8_t bn4w[] = { 0x1A, 0xA6, 0x0E, 0x98, 0x9E, 0xA2, 0xAF, 0x58, 0x3F };
	n = xrom_text_bn6(XROM_BN4_RED_SUN_US, bn4s, sizeof bn4s, out, sizeof out);
	CHECK(n == sizeof bn4w && !memcmp(out, bn4w, sizeof bn4w), "chips: BN4's punctuation in BN6's codes (%d)", (int)n);
	char text[32];
	rom_desc_bytes(want, sizeof want, text, sizeof text);
	CHECK(!strcmp(text, "M-C A\x04"), "chips: the description read past its box's commands (%s)", text);
}

/* BN6's chips as BN5's UNITE reads them (src/emu/soulkinds.c; the Souls
 * track's S2): BN6's eleven kinds as BN5 numbers the kind of their name
 * (BN6 has neither Recovery nor Invisible; none is BN5's 12), and nothing
 * before both ROMs are read. */
static void test_soulkinds(void) {
	static const int as5[11] = { 0, 1, 2, 3, 5, 6, 8, 9, 10, 11, SOULKIND_NONE };   /* (Fire .. Break, none) */
	for (int k = 0; k < 11; ++k)
		CHECK(soulkinds_bn5(k) == as5[k], "soulkinds: BN6's kind %d as BN5's %d (%d)", k, as5[k], soulkinds_bn5(k));
	CHECK(soulkinds_bn5(11) == SOULKIND_NONE && soulkinds_bn5(12) == SOULKIND_NONE && soulkinds_bn5(-1) == SOULKIND_NONE,
		"soulkinds: BN6's Program Advances and others (11, 12) as none");
	CHECK(!soulkinds_make() && soulkinds_of(140) == SOULKIND_NONE && !soulkinds_dark(290), "soulkinds: nothing made without both ROMs");
}

/* Which Soul a chip's kind lights among both games' (soulkinds_lights;
 * docs/multirom/bn4-souls.md, Two Souls of one kind): BN5's kinds as its
 * ROM has them, Team Colonel's six the held bits 0-5 (Souls 7-12), and two
 * of BN4's as BN6's 13 and 14: one of Elec, whose BN5 Soul is the other
 * version's (ThunSoul's case), one of Aqua, ToadSoul's kind (AquaSoul's,
 * the first that meets a held Soul's). */
static void test_soul_lights(void) {
	static const uint8_t kinds5[SOULKINDS_BN5] = { 6, 10, 8, 0, 2, 4, 9, 7, 5, 3, 11, 1 };   /* (BN5_SOUL_KINDS) */
	static const int8_t bits5[SOULKINDS_BN5] = { -1, -1, -1, -1, -1, -1, 0, 1, 2, 3, 4, 5 };
	static const uint8_t kinds4[2] = { 2, 1 };
	SoulTables t = { kinds5, bits5, kinds4, 2, 13, 6, 3 };
	enum { TOAD = 1u << 5, THUN = 1u << 6, AQUA = 1u << 7 };
	int chaos = 9;
	CHECK(soulkinds_lights(&t, 1, false, TOAD, 0, &chaos) == 12 && !chaos, "a Soul lit: ToadSoul by an Aqua chip");
	CHECK(soulkinds_lights(&t, 1, true, TOAD, 0, &chaos) == 12 && chaos == 1, "a Soul lit: ToadSoul's Chaos Unison by a DarkChip of Aqua");
	CHECK(!soulkinds_lights(&t, 1, false, TOAD, 1u << 12, &chaos) && soulkinds_lights(&t, 1, true, TOAD, 1u << 12, &chaos) == 12 &&
		!soulkinds_lights(&t, 1, true, TOAD, 1u << 28, &chaos), "a Soul lit: once a battle, its Chaos Unison once besides");
	CHECK(!soulkinds_lights(&t, 1, false, 0, 0, &chaos) && !soulkinds_lights(&t, SOULKIND_NONE, false, TOAD | AQUA, 0, &chaos),
		"a Soul lit: none where none of the kind is held, none by a chip of no kind");
	CHECK(soulkinds_lights(&t, 2, false, THUN, 0, &chaos) == 13 && !chaos, "a Soul lit: BN4's where the kind's BN5 Soul is the other version's");
	CHECK(soulkinds_lights(&t, 1, false, AQUA, 0, &chaos) == 14 && !chaos, "a Soul lit: BN4's where the kind's BN5 Soul is not held");
	CHECK(!soulkinds_lights(&t, 1, false, AQUA, 1u << 14, &chaos) && !soulkinds_lights(&t, 1, true, AQUA, 0, &chaos),
		"a Soul lit: BN4's once a battle, and none by a DarkChip");
	CHECK(soulkinds_lights(&t, 1, false, TOAD | AQUA, 0, &chaos) == 12 && !soulkinds_lights(&t, 1, false, TOAD | AQUA, 1u << 12, &chaos),
		"a Soul lit: both of a kind held, BN5's alone (issue #499's call)");
	t.moved4 = 1;
	CHECK(!soulkinds_lights(&t, 1, false, AQUA, 0, &chaos) && soulkinds_lights(&t, 2, false, THUN, 0, &chaos) == 13,
		"a Soul lit: none of BN4's whose charged shot is not moved");
	CHECK(!soulkinds_lights(&t, 2, false, THUN, 1u << 13, &chaos) && !chaos, "a Soul lit: its chaos 0 where none is lit");
	/* (BN4's Souls by the chip's BN4 kind where it is given: GutsSoul's panel-cracking, BN4's 8, where BN5's 8 is Cursor) */
	static const uint8_t kinds4g[2] = { 2, 8 };
	SoulTables g = { kinds5, bits5, kinds4g, 2, 13, 6, 3, true, 8 };
	enum { GUTS = 1u << 7 };
	CHECK(soulkinds_lights(&g, 12, false, GUTS, 0, &chaos) == 14, "a Soul lit: GutsSoul by a panel-cracking chip, BN4's kind given");
	g.kind4 = SOULKIND_NONE;
	CHECK(!soulkinds_lights(&g, 8, false, GUTS, 0, &chaos), "a Soul lit: GutsSoul by none of BN5's Cursor, its 8 BN4's another kind");
}

/* MegaMan's forms (src/director/forms.c; docs/game/meta/forms.md, issue
 * #774): a guardian's own power where his game's form is the run's, his
 * kind's first not held, else one the run lacks by the seed, the same each
 * time; only what stands in BN6's engine (Falzar's Crosses where listed,
 * Team Colonel's Souls, BN4's moved ones); none once all are held; and the
 * week's form never the mix, each form in turn. */
static bool forms_falzar = true;
bool crossselect_falzar(void) { return forms_falzar; }
bool soulunite_ready(void) { return true; }
/* (Team Colonel's six stand; of Team ProtoMan's, whose code these tests do not move, NapalmSoul where a check says) */
static bool forms_napalm;
bool soulunite_has_bn5(int soul) { return (soul >= 7 && soul <= 12) || (forms_napalm && soul == 4); }
bool soulpower_bn4(int k) { return k == 0; }   /* (ThunSoul's power attack placed) */
static bool test_weekly;
bool save_slot_weekly(void) { return test_weekly; }
/* (loot_souls.c's lean, which these tests do not link: souls_lean's) */
void loot_soul_souls(unsigned souls) { (void)souls; }
void loot_soul_kinds(unsigned more) { (void)more; }
void loot_soul_cross(bool sol) { (void)sol; }
bool soulbn4_read(int k, SoulBn4 *out) {
	if (k != 0) return false;
	memset(out, 0, sizeof *out);
	out->form = 6;   /* (ThunSoul, the first moved) */
	return true;
}

/* Each Cross has two uses. A layer remembers the ones held on arrival,
 * including the spares, even when rebuilt after a guardian's reward. */
static void test_obstacle_crosses(void) {
	static const int kinds[RUN_CROSS_NAVIS][2] = {
		{ BLOCK_TREE, BLOCK_FLAMES }, { BLOCK_WATER, BLOCK_CLOUD }, { BLOCK_TREE, BLOCK_CYCLONE },
		{ BLOCK_WATER, BLOCK_CLOUD }, { BLOCK_FLAMES, BLOCK_CYCLONE }, { BLOCK_WATER, BLOCK_FLAMES },
		{ BLOCK_TREE, BLOCK_CLOUD }, { BLOCK_FLAMES, BLOCK_CYCLONE }, { BLOCK_TREE, BLOCK_WATER }, { BLOCK_CYCLONE, BLOCK_CLOUD },
	};
	for (int n = 0; n < RUN_CROSS_NAVIS; ++n)
		for (int k = 0; k < BLOCK_KINDS; ++k)
			CHECK(!!(block_openers(k) & (1u << (n + 1))) == (k == kinds[n][0] || k == kinds[n][1]), "Cross %d at obstacle %d", n + 1, k);

	memset(&run, 0, sizeof run);
	run.form = RUN_FORM_CROSS;
	run.seed = 15;
	run.cross = 1;
	run.cross_layer = run.cross_held = run.cross_active = 1;
	CHECK(layer_block_kind(2, BIOME_NEST) == BLOCK_FLAMES, "HeatCross draws flames in the Nest");
	run.cross_held |= 1u << 9;
	CHECK(layer_block_kind(2, BIOME_NEST) == BLOCK_FLAMES, "DustCross won here leaves the flames in place");
	run.cross_layer = run.cross_held;
	CHECK(layer_block_kind(2, BIOME_NEST) == BLOCK_CLOUD, "DustCross in reserve opens the Nest's cloud");
	run.cross = 0;
	test_weekly = true;
	CHECK(!layer_crosses(2), "the week's layer is independent of one diver's Crosses");
	test_weekly = false;
	run.form = RUN_FORM_SOUL_BN5;
	CHECK(!layer_crosses(2), "a Soul run plans no Crosses");
	run.form = RUN_FORM_MIX;
	run.cross = 3;
	CHECK(layer_crosses(2) == 1u << 3, "a pre-Forms run keeps its starting Cross alone");
}

static void test_forms_pay(void) {
	CHECK(forms_pay(RUN_FORM_CROSS, 5, 0, 1) == 5, "forms: ChargeMan's own ChargeCross in CROSS");
	CHECK(forms_pay(RUN_FORM_CROSS, 5, 1u << 4, 1) == 1, "forms: ChargeCross held, his kind's HeatCross");
	CHECK(forms_pay(RUN_FORM_CROSS, 29, 0, 1) == 6, "forms: BN5's ToadMan in CROSS, SpoutCross by Aqua");
	CHECK(forms_pay(RUN_FORM_CROSS, 11, 0, 1) == 3, "forms: ProtoMan, Sword, SlashCross");
	forms_falzar = false;
	int p = forms_pay(RUN_FORM_CROSS, 29, 0, 1);
	CHECK(p >= 1 && p <= 5, "forms: Falzar's Crosses not listed, one of Gregar's five the run lacks (%d)", p);
	forms_falzar = true;
	CHECK(forms_pay(RUN_FORM_SOUL_BN5, 24, 0, 1) == 7, "forms: BN5's Colonel his ColonelSoul in SOUL BN5");
	p = forms_pay(RUN_FORM_SOUL_BN5, 1, 0, 77);
	CHECK(p >= 7 && p <= 12 && p == forms_pay(RUN_FORM_SOUL_BN5, 1, 0, 77), "forms: HeatMan's NapalmSoul not moved, Team Colonel's by the seed (%d)", p);
	forms_napalm = true;   /* (NapalmSoul moved: Team ProtoMan's join the list as each lands) */
	CHECK(forms_pay(RUN_FORM_SOUL_BN5, 1, 0, 77) == 4 && forms_pay(RUN_FORM_SOUL_BN5, 5, 0, 77) == 4 &&
		forms_pay(RUN_FORM_SOUL_BN5, GUARDIAN_BN4_FIRST + 4, 0, 77) == 4, "forms: HeatMan, ChargeMan and BN4's FireMan pay NapalmSoul by Fire");
	CHECK(forms_pay(RUN_FORM_SOUL_BN5, GUARDIAN_TEAM_FIRST + 3, 0, 77) == 4, "forms: NapalmMan his own NapalmSoul");
	p = forms_pay(RUN_FORM_SOUL_BN5, 5, 1u << 3, 77);
	CHECK(p >= 7 && p <= 12, "forms: NapalmSoul held, ChargeMan one the run lacks of those standing (%d)", p);
	forms_napalm = false;
	int other = 0;
	for (uint32_t seed = 0; seed < 40; ++seed) other += forms_pay(RUN_FORM_SOUL_BN5, 1, 0, seed) != p;
	CHECK(other > 0, "forms: the lacked pick never moves with the seed");
	CHECK(!forms_pay(RUN_FORM_SOUL_BN5, 1, 0xFC0, 77), "forms: every Soul standing held, nothing");
	CHECK(forms_pay(RUN_FORM_SOUL_BN4, GUARDIAN_BN4_FIRST + 5, 0, 1) == 6, "forms: ThunderMan his ThunSoul in SOUL BN4");
	CHECK(forms_pay(RUN_FORM_SOUL_BN4, 2, 0, 1) == 6, "forms: ElecMan, Elec, ThunSoul");
	CHECK(!forms_pay(RUN_FORM_SOUL_BN4, 2, 1u << 5, 1), "forms: BN4's one moved Soul held, nothing");
	CHECK(forms_kind(GUARDIAN_BN4_FIRST + 1) == KIND_CRACK && forms_kind(16) == KIND_NONE, "forms: GutsMan panel-cracking, ElementMan none");
	CHECK(forms_soul_felt(RUN_FORM_CROSS, 29) && !forms_soul_felt(RUN_FORM_SOUL_BN5, 29) && forms_soul_felt(RUN_FORM_SOUL_BN4, 24) &&
		forms_soul_felt(RUN_FORM_SOUL_BN5, GUARDIAN_BN4_FIRST + 5) && !forms_soul_felt(RUN_FORM_CROSS, 1) && !forms_soul_felt(RUN_FORM_SOUL_BN5, 11),
		"forms: a Soul felt where the run's form cannot take it, and only there");
	int seen = 0;
	for (uint32_t seed = 1; seed < 60; ++seed) {
		int f = run_week_form(seed);
		CHECK(f >= RUN_FORM_CROSS && f < RUN_FORMS, "forms: the week's form the mix or past the forms (%d)", f);
		if (f >= RUN_FORM_CROSS && f < RUN_FORMS) seen |= 1 << f;
	}
	CHECK(seen == (1 << RUN_FORM_CROSS | 1 << RUN_FORM_SOUL_BN5 | 1 << RUN_FORM_SOUL_BN4), "forms: a week's form never comes");
}

/* The run's DarkChips (src/director/darkchips.c; docs/game/meta/bn6-darkchips.md, BN6's own
 * DarkChips, issue #70): BN6's five as BN5's kinds of their names and back
 * (DarkPlus out of BN6's battles); a flame's pick, BN5's as it was, BN6's
 * among the four its battles play and never one held; the flame a layer
 * was made with kept for a CONTINUE on it, its kind taken by then; the
 * price on max HP, its floor and the HP held to the new max. */
static void test_darkchips(void) {
	static const int kinds[DARK_BN6_COUNT] = { 1, 6, 7, 2, 3 };   /* (BN5's DrkSword 188, DarkThnd 193, DrkRecov 194, DarkInvs 189, DarkPlus 190) */
	for (int i = 0; i < DARK_BN6_COUNT; ++i)
		CHECK(dark_bn6_kind(DARK_BN6_FIRST + i) == kinds[i], "dark: BN6's chip %d as BN5's kind %d (%d)", DARK_BN6_FIRST + i, kinds[i],
			dark_bn6_kind(DARK_BN6_FIRST + i));
	CHECK(dark_bn6_kind(DARK_BN6_FIRST - 1) < 0 && dark_bn6_kind(DARK_BN6_FIRST + DARK_BN6_COUNT) < 0 && dark_bn6_kind(0x47) < 0,
		"dark: other chips are no DarkChip of BN6's");
	CHECK(dark_bn6_id(1) == 286 && dark_bn6_id(6) == 287 && dark_bn6_id(7) == 288 && dark_bn6_id(2) == 289, "dark: the four kinds as BN6's chips");
	CHECK(!dark_bn6_id(3) && !dark_bn6_id(0) && !dark_bn6_id(11), "dark: DarkPlus and BN5's own seven are none BN6's rule plays (%d %d %d)",
		dark_bn6_id(3), dark_bn6_id(0), dark_bn6_id(11));
	/* (every kind one chip of BN6's tables, issue #82: BN6's five where it
	 * keeps them, the registry's 214-220 for BN5's own seven, by BN5's ids
	 * 187-198; each its kind back) */
	static const int ids[DARK_KINDS] = { 214, 286, 289, 290, 215, 216, 287, 288, 217, 218, 219, 220 };
	int bad = 0;
	for (int k = 0; k < DARK_KINDS; ++k) {
		bad += dark_chip_id(k) != ids[k] || dark_chip_kind(ids[k]) != k;
		if (dark_bn6_id(k)) bad += dark_bn6_id(k) != dark_chip_id(k);
	}
	CHECK(!bad, "dark: %d of the twelve kinds off their chips (BN5's 187-198 by the registry)", bad);
	CHECK(dark_chip_kind(0x47) < 0 && dark_chip_kind(0) < 0 && dark_chip_kind(213) < 0 && dark_chip_kind(221) < 0 && !dark_chip_id(DARK_TOTAL) && !dark_chip_id(-1),
		"dark: other chips and kinds are none");
	unsigned six = dark_kinds_offered(false, false, false), five = dark_kinds_offered(true, false, false);
	CHECK(six == (1u << 1 | 1u << 6 | 1u << 7 | 1u << 2), "dark: BN6's flame offers its four (%#x)", six);
	CHECK(dark_kinds_offered(false, true, true) == six, "dark: BN6's flame never offers DarkPlus, BN5's code or not (the owner's call of 13 October 2026), nor BN5's late two");
	CHECK(five == (0xFFFu & ~(1u << DARK_PLUS_KIND)), "dark: BN5's flame offers every kind but DarkPlus where BN5's code plays none (%#x)", five);
	unsigned twelve = dark_kinds_offered(true, true, false);
	CHECK(twelve == 0xFFFu, "dark: BN5's flame offers all twelve where BN5's code plays DarkPlus (%#x)", twelve);
	unsigned held = 0;
	int bn6_seen = 0, bn5_seen = 0;
	bad = 0;
	for (uint32_t seed = 1; seed < 400; ++seed)
		for (int depth = 2; depth < 30; depth += 3) {
			uint32_t h = seed ^ (uint32_t)depth * 2654435761u;
			int k5 = dark_flame_pick(seed, depth, false, held, five), was = (int)((h >> 8) % DARK_KINDS);
			int k6 = dark_flame_pick(seed, depth, true, held, six);
			/* (BN5's as it was, DarkPlus passed over to the kind after it) */
			bad += k5 != (was == DARK_PLUS_KIND ? DARK_PLUS_KIND + 1 : was) || dark_bn6_id(k6) == 0;
			if (k6 >= 0) bn6_seen |= 1 << k6;
			if (k5 >= 0) bn5_seen |= 1 << k5;
		}
	CHECK(!bad, "dark: %d picks off BN5's rule as it was, or off the four BN6's battles play", bad);
	CHECK(bn6_seen == (int)six, "dark: a BN6 flame offers each of the four over the seeds (%#x)", bn6_seen);
	CHECK(bn5_seen == (int)five, "dark: a BN5 flame offers each of its eleven over the seeds (%#x)", bn5_seen);
	/* (seeds apart in their low bits alone, a test's, start apart too) */
	int small = 0, kinds_small = 0;
	for (uint32_t seed = 1; seed <= 12; ++seed) small |= 1 << dark_flame_pick(seed, 2, true, held, six);
	for (int k = 0; k < DARK_KINDS; ++k) kinds_small += small >> k & 1;
	CHECK(kinds_small >= 3, "dark: seeds 1 to 12 on layer 2 offer %d of BN6's four kinds, three at least", kinds_small);
	held = 1u << 1 | 1u << 6 | 1u << 7;
	bad = 0;
	for (uint32_t seed = 1; seed < 200; ++seed) bad += dark_flame_pick(seed, 5, true, held, six) != 2;
	CHECK(!bad, "dark: with three held, a BN6 flame offers the fourth, DarkInvs (%d seeds off)", bad);
	held |= 1u << 2;
	CHECK(dark_flame_pick(7, 5, true, held, six) < 0, "dark: with the four held, no BN6 flame, BN5's kinds lacked or not");
	CHECK(dark_flame_pick(7, 5, false, held, five) >= 0 && !(held >> dark_flame_pick(7, 5, false, held, five) & 1), "dark: ... while BN5's offers a kind the run lacks");
	/* (all eleven held: BN5's flame none where DarkPlus is not offered,
	 * DarkPlus where it is; BN5's pick as it was, DarkPlus in its place) */
	held = 0xFFFu & ~(1u << DARK_PLUS_KIND);
	CHECK(dark_flame_pick(7, 5, false, held, five) < 0, "dark: every kind but DarkPlus held, no BN5 flame (%d)", dark_flame_pick(7, 5, false, held, five));
	CHECK(dark_flame_pick(7, 5, false, held, twelve) == DARK_PLUS_KIND, "dark: ... and DarkPlus where BN5's code plays it (%d)", dark_flame_pick(7, 5, false, held, twelve));
	bad = 0;
	for (uint32_t seed = 1; seed < 400; ++seed) {
		uint32_t h = seed ^ 5u * 2654435761u;
		bad += dark_flame_pick(seed, 5, false, 0, twelve) != (int)((h >> 8) % DARK_KINDS);
	}
	CHECK(!bad, "dark: BN5's flame with DarkPlus offered picks as it was, DarkPlus where it fell (%d seeds off)", bad);
	/* (BlakWing and DjangoDS, which do nothing before a dark power and no Navi leaves: BN5's flame's too once the run
	 * holds a DarkChip or a dark chip of BN4's, each about as often as any other, in its own code) */
	unsigned all = dark_kinds_offered(true, true, true);
	CHECK(all == (0xFFFu | 1u << DARK_LATE_FIRST | 1u << (DARK_LATE_FIRST + 1)), "dark: BN5's flame offers the late two beside its twelve (%#x)", all);
	CHECK(dark_chip_id(DARK_LATE_FIRST) == 293 && dark_chip_id(DARK_LATE_FIRST + 1) == 526, "dark: BlakWing and DjangoDS the late two (%d %d)",
		dark_chip_id(DARK_LATE_FIRST), dark_chip_id(DARK_LATE_FIRST + 1));
	CHECK(dark_flame_code(DARK_LATE_FIRST) == 'W' - 'A' && dark_flame_code(DARK_LATE_FIRST + 1) == 'D' - 'A' && dark_flame_code(0) == CHIP_CODE_STAR,
		"dark: BlakWing in W, DjangoDS in D, a DarkChip in * (%d %d %d)", dark_flame_code(DARK_LATE_FIRST), dark_flame_code(DARK_LATE_FIRST + 1), dark_flame_code(0));
	CHECK(dark_chip_kind(293) < 0 && !dark_chip_is(293) && !dark_chip_is(526) && !dark_ran_add(0, 293, 0xFF) && !dark_ran_add(0, 526, 0xFF),
		"dark: neither a DarkChip nor a dark power's use, no price");
	int seen[DARK_TOTAL] = { 0 };
	for (uint32_t seed = 1; seed <= 7000; ++seed) ++seen[dark_flame_pick(seed * 7919u, 5, false, 0, all)];
	CHECK(seen[DARK_LATE_FIRST] > 350 && seen[DARK_LATE_FIRST + 1] > 350 && seen[DARK_LATE_FIRST] + seen[DARK_LATE_FIRST + 1] < 1400,
		"dark: the late two each about one flame in fourteen (%d %d of 7000)", seen[DARK_LATE_FIRST], seen[DARK_LATE_FIRST + 1]);
	CHECK(dark_flame_pick(7, 5, false, 0xFFFu, all) >= DARK_LATE_FIRST && dark_flame_pick(7, 5, false, all, all) < 0, "dark: the late two last, then no flame");
	dark_new_run(99);
	CHECK(!dark_any(), "dark: a new run holds no dark power");
	dark_give(DARK_LATE_FIRST);
	CHECK(dark_count(DARK_LATE_FIRST) == 1 && !dark_any(), "dark: BlakWing alone is none");
	dark_give(DARK_KINDS + 5);
	CHECK(dark_any(), "dark: a dark chip of BN4's is one");
	/* (the layer's flame kept: a CONTINUE on it after it was taken finds the
	 * same, not the next kind lacked) */
	dark_new_run(99);
	int k = dark_flame_of(99, 5, 0, true, six);
	CHECK(k >= 0 && dark_bn6_id(k), "dark: a new run's BN6 flame holds one of the four (%d)", k);
	dark_give(k);
	CHECK(dark_flame_of(99, 5, 0, true, six) == k, "dark: the layer's flame the same after its chip was taken (%d)", dark_flame_of(99, 5, 0, true, six));
	int k8 = dark_flame_of(99, 8, 0, true, six);
	CHECK(k8 >= 0 && k8 != k, "dark: the next act's flame another kind (%d, %d)", k8, k);
	CHECK(dark_flame_of(99, 8, 0, false, five) >= 0, "dark: BN5's flame on that layer picked anew, not BN6's kept");
	for (int j = 0; j < DARK_FOUR; ++j) {
		int depth = 11 + 3 * j;
		int offer = dark_flame_four(99, depth, 0);
		CHECK(offer >= DARK_KINDS && offer < DARK_TOTAL && !dark_count(offer), "dark: BN4 offers a fresh kind");
		const XChipReg4 *row = xreg4_at(dark_chip_id(offer));
		CHECK(row && xreg4_dark(row->bn6) && memchr(row->codes, dark_flame_code(offer), sizeof row->codes),
			"dark: a BN4 offer has its own dark row and valid code");
		dark_give(offer);
		CHECK(dark_count(offer) && dark_flame_four(99, depth, 0) == offer, "dark: kept on its layer");
	}
	CHECK(dark_flame_four(99, 50, 0) < 0, "dark: all BN4 flame chips taken");
	dark_new_run(99);
	int v[3];
	dark_price_hp(100, 120, 50, v);
	CHECK(v[0] == 80 && v[1] == 100 && v[2] == 50, "dark: 20 max HP off the base and the max (%d %d %d)", v[0], v[1], v[2]);
	dark_price_hp(100, 120, 115, v);
	CHECK(v[2] == 100, "dark: HP held to the new max (%d)", v[2]);
	dark_price_hp(25, 45, 45, v);
	CHECK(v[0] == 10 && v[1] == 30 && v[2] == 30, "dark: the base never under 10 (%d %d %d)", v[0], v[1], v[2]);
	/* (the price's hook on every chip MegaMan runs, darkbn6.c: the registry's
	 * twelve dark rows, either net's, and no other id; each by the rule its
	 * record's DarkChipID names, two in a battle one price) */
	int darks = 0;
	for (int id = 0; id < XREG_IDS; ++id) darks += dark_chip_is(id);
	CHECK(darks == DARK_KINDS && dark_chip_is(220) && dark_chip_is(214) && dark_chip_is(286) && dark_chip_is(290),
		"dark: the hook's DarkChips the twelve of either net (%d), DrkSonic's 220 among them", darks);
	CHECK(!dark_chip_is(0x47) && !dark_chip_is(213) && !dark_chip_is(221) && !dark_chip_is(291) && !dark_chip_is(0),
		"dark: Sword (a DrkSword fallen back), the registry's neighbours and none no DarkChip");
	CHECK(dark_ran_add(0, 220, 0xFF) == DARK_RAN_BN5, "dark: DrkSonic run, BN5's rule (%#x)", dark_ran_add(0, 220, 0xFF));
	CHECK(dark_ran_add(0, 286, 0) == 1u && dark_ran_add(0, 289, 3) == 8u, "dark: DrkSword and DarkInvs with a BugFrag, BN6's by DarkChipID");
	CHECK(dark_ran_add(0, 290, 0xFF) == DARK_RAN_BN5 && dark_ran_add(0, 290, 4) == 0x10u,
		"dark: DarkPlus BN5's where its code plays in BN6's record (no DarkChipID), BN6's by its own");
	CHECK(dark_ran_add(0, 0x47, 0xFF) == 0 && dark_ran_add(DARK_RAN_BN5, 0x47, 0xFF) == DARK_RAN_BN5, "dark: any other chip leaves it");
	CHECK(dark_ran_add(dark_ran_add(0, 220, 0xFF), 214, 0xFF) == DARK_RAN_BN5 && (dark_ran_add(DARK_RAN_BN5, 286, 0) & DARK_RAN_BN6) == 1u,
		"dark: two of BN5's in a battle one bit (one price), BN6's beside them its own");
	/* (BN4's dark chips, the owner's call of 10 November 2026: the rows BN4's records mark dark, by alignment or as a DarkChip,
	 * 28 of the 193; one used is a dark power run, whatever its DarkChipID, two in a battle one price; no kind of the twelve,
	 * so no flame's and no mood's; a light chip of BN4's and its neighbours none) */
	int darks4 = 0, rows4 = 0;
	for (int id = 0; id < XREG_IDS; ++id) {
		darks4 += dark_bn4_is(id);
		rows4 += dark_bn4_is(id) && xreg4_at(id) != NULL;
	}
	CHECK(darks4 == xreg4_dark_count && rows4 == darks4 && darks4 == 28, "dark: BN4's dark chips 28, each a row of BN4's (%d %d %d)", darks4, rows4, xreg4_dark_count);
	CHECK(dark_bn4_is(527) && dark_bn4_is(528) && dark_bn4_is(697) && dark_bn4_is(534) && dark_bn4_is(562) && dark_bn4_is(601) && dark_bn4_is(605),
		"dark: Hole, DrkLine, ElemDark, RollDS, DrkStage, DrkVulcn and DarkNeo dark chips of BN4's");
	CHECK(!dark_bn4_is(558) && !dark_bn4_is(559) && !dark_bn4_is(533) && !dark_bn4_is(637) && !dark_bn4_is(602) && !dark_bn4_is(530) && !dark_bn4_is(220) &&
		!dark_bn4_is(286) && !dark_bn4_is(0) && !dark_bn4_is(1023), "dark: Invis, PanlSht1, RollSP, ElemFlar, BlakWeap, the retired id and the other nets' DarkChips none of BN4's");
	CHECK(!dark_chip_is(527) && dark_chip_kind(562) < 0 && dark_bn6_kind(601) < 0, "dark: a dark chip of BN4's no kind of the twelve");
	/* (what opens BN5's dark gate, soulmood.c, is what the price counts) */
	bad = 0;
	for (int id = -1; id <= XREG_IDS; ++id) bad += xreg_dark_power(id) != (dark_chip_is(id) || dark_bn4_is(id));
	CHECK(!bad, "dark: %d chips whose use the gate and the price see otherwise", bad);
	CHECK(dark_ran_add(0, 527, 0xFF) == DARK_RAN_BN4 && dark_ran_add(0, 562, 0xFF) == DARK_RAN_BN4 && dark_ran_add(0, 562, 2) == DARK_RAN_BN4,
		"dark: Hole and DrkStage run, a dark chip of BN4's whatever its DarkChipID (%#x)", dark_ran_add(0, 527, 0xFF));
	CHECK(dark_ran_add(dark_ran_add(0, 527, 0xFF), 697, 0xFF) == DARK_RAN_BN4 && dark_ran_add(DARK_RAN_BN4, 0x47, 0xFF) == DARK_RAN_BN4 &&
		dark_ran_add(0, 559, 0xFF) == 0 && dark_ran_add(0, 558, 0xFF) == 0, "dark: two of BN4's in a battle one bit (one price), a light chip of BN4's none");
	CHECK(!(DARK_RAN_BN4 & DARK_RAN_BN6) && !(DARK_RAN_BN4 & DARK_RAN_BN5) && dark_ran_add(DARK_RAN_BN4, 220, 0xFF) == (DARK_RAN_BN4 | DARK_RAN_BN5),
		"dark: BN4's bit none of BN6's by DarkChipID nor BN5's");
}

/* A script of the game's own text run as a chat says it (src/layer/text.c,
 * ta_rom_pages; a BBS post of BN6's said by a bystander, docs/game/meta/): its
 * BBS positioning left out, its characters, breaks, waits and clears kept to
 * its hold; anything else, or no hold, refused. A made-up archive. */
/* The intro's QR code (scene_intro.c): the project's address in version 4,
 * its finders and timing where the standard puts them, and module for
 * module the code the site's qr.js makes (the hashes are of qr.js's
 * modules: a 3DS release link takes version 6, two blocks); a text too
 * long for version 10 makes none. */
static uint32_t qr_hash(const uint8_t *m, int n) {
	uint32_t h = 2166136261u;
	for (int i = 0; i < n * n; ++i) { h ^= m[i]; h *= 16777619u; }
	return h;
}

/* emu.c's ring kept in step with a device that reads in blocks: a frame
 * every 1/60 s makes 48000 * adj / 59.7275 samples. The pitch moves less
 * than a cent from frame to frame (the fill itself took it 10 to 18 cents
 * a frame, a warble), runs 0.45% high on average as the game does at 60
 * frames a second, and the ring never runs dry. On a display a little off
 * 60 Hz a frame lasts as long as its refresh (frame_pace.h) and makes as
 * much more sound, or less, from the first frames on: after ten seconds by
 * the clock too, as an online visit ends (a stretch two seconds in the
 * making ran the ring dry at 59.1 Hz). */
static void test_audio_pace(void) {
	static const struct { int block, target, delay; double hz; } dev[] = {
		{ 512, 1024, 0, 60.0 }, { 1024, 1536, 0, 60.0 }, { 1024, AUDIO_TARGET_3DS, 1, 60.0 },
		{ 1024, 1536, 0, 59.94 }, { 512, 1024, 0, 59.1 }, { 512, 1024, 0, 60.9 }
	};
	for (size_t d = 0; d < sizeof dev / sizeof *dev; ++d) {
		AudioPace pace = { 0 };
		FramePace frame = { 0 };
		double adj = 1.0, made = 0.0, now = 0.0, next_read = 0.0, last = 0.0, step = 0.0, sum = 0.0;
		int fill = dev[d].target, dry = 0, frames = 0;
		for (int f = 0; f < 60 * 70; ++f) {
			PaceHow how = { .stands = 1, .clock = f < 60 * 10 };
			double len = 1.0 / (how.clock ? 60.0 : dev[d].hz);
			/* The 3DS occasionally misses a refresh and catches up on the next.
			 * An odd interval exercises different parts of the device block. */
			int late = f % 121 == 60 ? dev[d].delay : 0;
			for (; next_read <= now + late * len; next_read += dev[d].block / 48000.0) {
				dry += fill < dev[d].block;
				fill = fill < dev[d].block ? 0 : fill - dev[d].block;
			}
			frame_pace(&frame, len, how);
			double rate = adj * (1.0 + frame_pace_slow(&frame));
			made += 48000.0 * rate / 59.7275;
			fill += (int)made;
			made -= (int)made;
			if (f >= 60 * 30) {
				if (fabs(rate - last) > step) step = fabs(rate - last);
				sum += adj;
				++frames;
			}
			last = rate;
			adj = audio_pace(&pace, fill, dev[d].target);
			now += len;
		}
		double cents = 1200.0 * log2(step + 1.0), mean = sum / frames;
		CHECK(cents < 1.0, "the pitch moved %.2f cents in a frame (%d-sample reads, %.2f Hz)", cents, dev[d].block, dev[d].hz);
		CHECK(fabs(mean - 59.7275 / 60.0) < 0.0005, "the rate averaged %.5f, not the GBA's 59.7275 to 60 (%d-sample reads, %.2f Hz)", mean, dev[d].block, dev[d].hz);
		CHECK(dry == 0, "the ring ran dry %d times (%d-sample reads, %.2f Hz)", dry, dev[d].block, dev[d].hz);
	}
}

/* settings.ini's sound: gba leaves the sound as it is; soft keeps 1 kHz
 * and takes 12 kHz (the GBA mix's images) and 50 Hz down as the Legacy
 * Collection's balance does (sound_filter.c: -12.5 and -9 dB). A tone of
 * `hz` on the sides `sides` says (bit 0 left, bit 1 right) through the
 * chain at `level`: what is left of it on side `ch` (0 left, 1 right) */
static double side_rms(SoundFilter mode, SoundOutput out, int level, double hz, int sides, int ch) {
	static int16_t buf[24000 * 2];
	sound_filter_set(mode);
	sound_output_set(out);
	for (int i = 0; i < 24000; ++i) {
		int16_t x = (int16_t)lrint(10000.0 * sin(2.0 * M_PI * hz * i / 48000.0));
		buf[i * 2] = sides & 1 ? x : 0;
		buf[i * 2 + 1] = sides & 2 ? x : 0;
	}
	sound_filter_run(buf, 24000, level);
	double in = 0.0, sum = 0.0;
	for (int i = 12000; i < 24000; ++i) {
		double x = 10000.0 * sin(2.0 * M_PI * hz * i / 48000.0);
		in += x * x;
		sum += (double)buf[i * 2 + ch] * buf[i * 2 + ch];
	}
	sound_output_set(OUTPUT_SPEAKERS);
	return sqrt(sum / in);
}

static double filtered_rms(SoundFilter mode, double hz) { return side_rms(mode, OUTPUT_SPEAKERS, SOUND_LEVELS, hz, 3, 1); }
static double db(double r) { return 20.0 * log10(r); }

/* The Jukebox's songs (docs/game/pet.md, The Jukebox): every song of each
 * game's music player once (BN6's 0x01-0x25; BN5's 0x01-0x29 but its
 * duplicate title 0x0A, docs/rom/bn5-ds.md), each in a section, each name a row's */
/* The chip archive (archive.h, docs/game/meta/archive.md): the gift's pack
 * by the kinds archived, its steps rising and capped; a chip's codes whole
 * as a mask; and with no ROM no chip is a kind it takes, so nothing is sent
 * and the profile's archive stays as it was */
static void test_archive(void) {
	CHECK(archive_pack_of(0) == 0 && archive_pack_of(ARCHIVE_STEP_1 - 1) == 0 && archive_pack_of(ARCHIVE_STEP_1) == 1,
		"archive: the first step at %d kinds", ARCHIVE_STEP_1);
	CHECK(archive_pack_of(ARCHIVE_STEP_2) == 2 && archive_pack_of(ARCHIVE_STEP_3) == ARCHIVE_PACK_MOST && archive_pack_of(1000) == ARCHIVE_PACK_MOST,
		"archive: two chips at %d, three from %d and never more", ARCHIVE_STEP_2, ARCHIVE_STEP_3);
	CHECK(ARCHIVE_STEP_1 < ARCHIVE_STEP_2 && ARCHIVE_STEP_2 < ARCHIVE_STEP_3, "archive: the steps rise");
	CHECK(archive_next_step(0) == ARCHIVE_STEP_1 && archive_next_step(ARCHIVE_STEP_1) == ARCHIVE_STEP_2 &&
		archive_next_step(ARCHIVE_STEP_3 - 1) == ARCHIVE_STEP_3 && archive_next_step(ARCHIVE_STEP_3) == 0, "archive: the next step, none past the last");
	CHECK(archive_whole_of(0) == 0 && archive_whole_of(1) == 1 && archive_whole_of(4) == 0xF && archive_whole_of(5) == 0xF, "archive: a chip's codes whole");
	CHECK((int)sizeof profile.archive * 2 >= META_LIBRARY_IDS, "archive: a nibble for each of the Library's ids");
	uint8_t before[sizeof profile.archive];
	memcpy(before, profile.archive, sizeof before);
	CHECK(archive_send(1, 0) == ARCHIVE_NONE && !archive_takes(1) && !archive_lacks(1, 0), "archive: no ROM, no kind taken");
	CHECK(!memcmp(before, profile.archive, sizeof before) && archive_kinds() == 0, "archive: nothing sent, nothing kept");
	int ids[ARCHIVE_PACK_MOST];
	CHECK(archive_pack_pick(7, ids, ARCHIVE_PACK_MOST) == 0, "archive: an empty archive, an empty pack");
}

/* The Library's pages (library_pages.h, docs/game/meta/library.md): the
 * other entries' tables hold their rules and the registry's chips, a page
 * lists and counts only what plays, a number kept where a slot is not
 * listed */
static bool lib_plays_even(int chip) { return chip % 2 == 0; }
static bool lib_has_low(int chip) { return chip < 10; }

static void test_library_pages(void) {
	int bad5 = library_rows_check(library_bn5_rows, library_bn5_count), bad4 = library_rows_check(library_bn4_rows, library_bn4_count);
	CHECK(!bad5 && !bad4, "library: the tables' rules (BN5's row %d, BN4's row %d)", bad5, bad4);
	int per[LIB_CLASSES] = { 0 }, shared = 0, hidden4 = 0;
	for (int i = 0; i < library_bn5_count; ++i) {
		const LibSlot *s = &library_bn5_rows[i];
		const XChipReg *r = xreg_of_bn5(s->own);
		CHECK(r && r->bn6 == s->chip && r->how != XREG_DARK && r->how != XREG_PA, "library: BN5's chip %d fills its slot with the registry's chip", s->own);
		++per[s->cls < LIB_CLASSES ? s->cls : 0];
		shared += r && !xreg_own(r);
	}
	CHECK(per[LIB_STD] == 180 && per[LIB_MEGA] == 81 && per[LIB_GIGA] == 10 && shared == 113, "library: BN5's page holds %d, %d and %d slots, %d of them shared by name",
		per[LIB_STD], per[LIB_MEGA], per[LIB_GIGA], shared);
	/* (every folder chip of the registry's own has its slot: none of BN5's that plays is left off its page) */
	for (int i = 0; i < xreg_count; ++i) {
		const XChipReg *r = &xreg_rows[i];
		if (!xreg_own(r) || r->type > XCHIPS_GIGA || (r->how != XREG_RECORD && r->how != XREG_MOVED)) continue;
		bool found = false;
		for (int k = 0; k < library_bn5_count && !found; ++k) found = library_bn5_rows[k].own == r->bn5;
		CHECK(found, "library: the registry's chip %d (BN5's %d) has no slot on BN5's page", r->bn6, r->bn5);
	}
	for (int i = 0; i < library_bn4_count; ++i) {
		const LibSlot *s = &library_bn4_rows[i];
		const XChipReg *r = xreg_at(s->chip);
		const XChipReg4 *own = xreg4_of(s->own);
		/* (its own row's id where it has one, sitting out until its code plays, on BN6's or moved; else the run's chip of its name: BN6's or BN5's) */
		if (own) CHECK(own->bn6 == s->chip && own->how != XREG_PA &&
			library_plays(s->chip) == ((own->how == XREG_RECORD || own->how == XREG_MOVED) && own->bn4 != 211),
			"library: BN4's chip %d fills its slot with its own row's id, hidden until it plays and while it is dark", s->own);
		else CHECK(r ? r->how != XREG_PA : s->chip < XCHIPS_BN6, "library: BN4's chip %d fills its slot with chip %d, none of BN6's folder chips nor the registry's", s->own, s->chip);
		hidden4 += own != NULL;
	}
	CHECK(library_bn4_count == 275 && hidden4 == 160, "library: BN4's page holds %d slots, %d of them its own chips'", library_bn4_count, hidden4);
	/* (made-up rows: the odd chips sit out) */
	static const LibSlot rows[] = { { 1, 2, 1, 0 }, { 2, 3, 2, 0 }, { 5, 4, 4, 0 }, { 9, 12, 1, 1 }, { 7, 8, 2, 2 } };
	LibSlot out[8];
	int held, of;
	CHECK(library_page_of(rows, 5, LIB_STD, lib_plays_even, out, 8) == 2 && out[0].number == 1 && out[1].number == 4 && out[1].chip == 4,
		"library: a page lists what plays, each with its own number");
	CHECK(library_page_of(rows, 5, -1, lib_plays_even, NULL, 0) == 4 && library_page_of(rows, 5, -1, lib_plays_even, out, 3) == 3, "library: counted without room, cut at its room");
	library_tally(rows, 5, -1, lib_plays_even, lib_has_low, &held, &of);
	CHECK(held == 3 && of == 4, "library: %d of %d held over the classes", held, of);
	library_tally(rows, 5, LIB_MEGA, lib_plays_even, lib_has_low, &held, &of);
	CHECK(held == 0 && of == 1, "library: %d of %d held of the Megas", held, of);
	static const LibSlot back[] = { { 1, 2, 2, 0 }, { 2, 3, 1, 0 } }, twice[] = { { 1, 2, 1, 0 }, { 1, 3, 2, 0 } }, cls[] = { { 1, 2, 1, 3 } }, none[] = { { 1, 0, 1, 0 } };
	CHECK(library_rows_check(back, 2) == 2 && library_rows_check(twice, 2) == 2 && library_rows_check(cls, 1) == 1 && library_rows_check(none, 1) == 1 && !library_rows_check(rows, 5),
		"library: a number out of order, a chip twice, a fourth class and no chip refused");
	/* (what plays: the registry's own over BN6's code or moved, no DarkChip, no Program Advance; BN6's by its pool, none without its ROM) */
	CHECK(library_plays(534) && library_plays(726) && !library_plays(XREG_BUGCHAIN) && !library_plays(XREG4_FINAL_GUN),
		"library: DS chips can be earned. A loan or command is not a permanent acquisition");
	CHECK(library_plays(527) && library_plays(528) && library_plays(697) && library_plays(730) && library_plays(595),
		"library: the flame makes BN4's numbered dark chips collectible");
	CHECK(library_plays(411) && !library_plays(214) && !library_plays(350) && !library_plays(1) && !library_plays(603), "library: MrkCan1 plays, a DarkChip, a Program Advance and an id of no chip do not");   /* (603: between BN4's pack ids and its Program Advances, XREG4_PACK_FIRST on) */
	/* (BN5's page without BN6's ROM: its own chips' slots, filled from the profile's Library) */
	Profile kept = profile;
	library_count(LIB_BN5, LIB_STD, meta_library_has, &held, &of);
	CHECK(of == 95 && !library_whole(LIB_BN5, LIB_STD, meta_library_has), "library: BN5's own standard chips, %d slots", of);
	meta_library_add(411);
	library_count(LIB_BN5, -1, meta_library_has, &held, &of);
	CHECK(held == 1 && of == 95 + 60 + 3 + 3, "library: %d of %d of BN5's own held", held, of);
	for (int i = 0; i < library_bn5_count; ++i) meta_library_add(library_bn5_rows[i].chip);
	CHECK(library_whole(LIB_BN5, LIB_STD, meta_library_has) && library_whole(LIB_BN5, LIB_GIGA, meta_library_has) && !library_whole(LIB_BN6, LIB_STD, meta_library_has) && !library_entry_read(LIB_BN4), "library: a class whole once each slot is filled, none without slots");
	profile = kept;
}

/* Every song of every game's music player is in the Jukebox, once
 * (docs/game/pet.md, The Jukebox): each game's songs on its music player
 * (player 31), read from its song table (docs/research/sources.md, The
 * Jukebox's songs), and the ones left out on purpose, each with why. A
 * game the engine reads (1 + XRomId) without its range here fails, so the
 * next ROM's songs cannot be forgotten. */
static const struct { const char *name; int first, last; } juke_music[] = {
	{ "BN6", 0x01, 0x25 },   /* (its 0x00 no song) */
	{ "BN5", 0x01, 0x29 },   /* (its 0x00 no song) */
	{ "BN4", 0x00, 0x21 },   /* its title is 0x00 */
};
static const struct { int game, song; const char *why; } juke_left_out[] = {
	{ 1, 0x0A, "Double Team DS shares the title cue at 0x01" },
};

static void test_recordings(void) {
	uint32_t songs[ALBUM_SLOTS] = { 0 };
	CHECK(!album_count(songs, 7) && album_count(NULL, 7) == 111, "a blank Jukebox, three cartridges");
	for (int ai = 0; ai <= PARTNER_FAMILIES; ++ai) {
		const JukeSong *s = album_favourite(ai);
		CHECK((s != NULL) == partner_family(ai) && (!s || (!s->game && album_fan(s) == ai)), "a signature song for family %d", ai);
	}
	for (int k = 0; k < jukebox_song_count; ++k) {
		const JukeSong *s = &jukebox_songs[k];
		CHECK(partner_family(album_fan(s)) && album_saved((unsigned)album_slot(s) + 1) == s,
			"song %d belongs to a resident, including its cartridge", k);
	}
	CHECK(album_find(songs, 1, 23, 1) == album_favourite(1), "Mettaur's song comes first");
	CHECK(!album_find(songs, 7, 23, 23), "a new ROM cannot reward the same layer twice");
	for (uint32_t key = 100; key < 136; ++key)
		CHECK(album_find(songs, 1, key, 1), "a new BN6 recording");
	CHECK(!album_find(songs, 1, 144, 0) && album_count(songs, 1) == 37, "every BN6 recording once");
	for (uint32_t key = 200; key < 274; ++key)
		CHECK(album_find(songs, 7, key, 0), "the guest cartridges expand the collection");
	CHECK(!album_find(songs, 7, 275, 0) && album_count(songs, 7) == 111, "a full album");
	CHECK(album_count(songs, 1) == 37 && album_count(songs, 5) == 71 && album_count(songs, 3) == 77,
		"putting a cartridge away hides only its recordings");
}

static void test_jukebox_songs(void) {
	enum { SONGS = 0x40 };
	_Static_assert(sizeof juke_music / sizeof *juke_music == JUKE_GAMES, "a music range for each of the Jukebox's games");
	_Static_assert(JUKE_GAMES == 1 + XROM_COUNT, "the Jukebox takes BN6's songs and every other ROM's: a new ROM's songs go in jukebox_songs[]");
	int seen[JUKE_GAMES][SONGS] = { { 0 } }, per[JUKE_GAMES][JUKE_KINDS] = { { 0 } }, want = 0;
	for (int i = 0; i < jukebox_song_count; ++i) {
		const JukeSong *s = &jukebox_songs[i];
		bool ok = s->game < JUKE_GAMES && s->song < SONGS && s->kind < JUKE_KINDS;
		CHECK(ok, "jukebox: song %d is game %d, song %#x, kind %d", i, s->game, s->song, s->kind);
		if (!ok) continue;
		CHECK(s->song >= juke_music[s->game].first && s->song <= juke_music[s->game].last, "jukebox: %s's song %#x is past its music player's %#x-%#x",
			juke_music[s->game].name, s->song, juke_music[s->game].first, juke_music[s->game].last);
		++seen[s->game][s->song];
		++per[s->game][s->kind];
		CHECK(s->title && strlen(s->title) > 0 && strlen(s->title) <= JUKE_TITLE_MOST, "jukebox: song %d's name \"%s\" past a row", i, s->title ? s->title : "");
		CHECK(s->title && strncmp(s->title, "Song ", 5) != 0, "jukebox: %s song %#x needs a name", juke_music[s->game].name, s->song);
	}
	for (int g = 0; g < JUKE_GAMES; ++g) {
		CHECK(jukebox_game_tags[g] && strlen(jukebox_game_tags[g]) > 0, "jukebox: game %d has no tag", g);
		for (int song = juke_music[g].first; song <= juke_music[g].last && song < SONGS; ++song) {
			const char *why = NULL;
			for (size_t k = 0; k < sizeof juke_left_out / sizeof *juke_left_out; ++k)
				if (juke_left_out[k].game == g && juke_left_out[k].song == song) why = juke_left_out[k].why;
			want += why ? 0 : 1;
			CHECK(seen[g][song] == (why ? 0 : 1), "jukebox: %s's song %#x listed %d times%s%s", juke_music[g].name, song, seen[g][song],
				why ? ", left out: " : "", why ? why : "");
		}
		for (int k = 0; k < JUKE_KINDS; ++k) CHECK(per[g][k] <= JUKE_SECTION_MOST, "jukebox: section %d of %s holds %d", k, juke_music[g].name, per[g][k]);
	}
	CHECK(jukebox_song_count == want && want == 37 + 40 + 34, "jukebox: %d songs, %d wanted", jukebox_song_count, want);
}

static void test_sound_filter(void) {
	double r = filtered_rms(SOUND_GBA, 12000.0);
	CHECK(fabs(r - 1.0) < 0.001, "gba changed a 12 kHz tone by %.4f", r);
	r = filtered_rms(SOUND_SOFT, 1000.0);
	CHECK(fabs(r - 1.0) < 0.02, "soft changed a 1 kHz tone by %.4f", r);
	r = filtered_rms(SOUND_SOFT, 12000.0);
	CHECK(fabs(20.0 * log10(r) + 12.5) < 1.0, "soft left a 12 kHz tone at %.1f dB, not -12.5", 20.0 * log10(r));
	r = filtered_rms(SOUND_SOFT, 50.0);
	CHECK(fabs(20.0 * log10(r) + 9.0) < 1.0, "soft left a 50 Hz tone at %.1f dB, not -9", 20.0 * log10(r));
	r = filtered_rms(SOUND_GBA, 12000.0);
	CHECK(fabs(r - 1.0) < 0.001, "gba again changed a 12 kHz tone by %.4f", r);
	/* the defaults leave every sample as it came: noise, both sides apart */
	static int16_t noise[4800 * 2], kept[4800 * 2];
	uint32_t seed = 12345;
	for (int i = 0; i < 4800 * 2; ++i) {
		seed = seed * 1103515245u + 12345u;
		noise[i] = kept[i] = (int16_t)(seed >> 16);
	}
	sound_filter_run(noise, 4800, SOUND_LEVELS);
	CHECK(!memcmp(noise, kept, sizeof noise), "gba, speakers and the game's own level changed a sample");
}

/* mGBA's Audio Filter, its libretro core's _audioLowPassFilter step for
 * step (sound_filter.c): at 60 % (0x10000 x 60 / 100 = 39321) an impulse
 * falls as its 16.16 arithmetic has it, a fall from below settles at -2
 * (its shift rounds down), and at 48 kHz the level's one pole is where
 * its formula puts it: -3 dB at 3990 Hz for 60 %, 392 Hz for 95 %, and
 * 5 % barely there */
static void test_sound_mgba(void) {
	static int16_t buf[48 * 2];
	sound_low_pass_set(SOUND_LOW_PASS_DEFAULT);
	sound_filter_set(SOUND_MGBA);
	memset(buf, 0, sizeof buf);
	buf[0] = buf[1] = 32767;
	sound_filter_run(buf, 6, SOUND_LEVELS);
	static const int16_t fall[6] = { 13107, 7864, 4718, 2830, 1697, 1018 };
	for (int i = 0; i < 6; ++i) CHECK(buf[i * 2] == fall[i] && buf[i * 2 + 1] == fall[i], "mgba: the impulse's %d: %d %d, not %d", i, buf[i * 2], buf[i * 2 + 1], fall[i]);
	/* (a fall from above settles at 0) */
	memset(buf, 0, sizeof buf);
	sound_filter_run(buf, 48, SOUND_LEVELS);
	memset(buf, 0, sizeof buf);
	buf[0] = buf[1] = -32768;
	sound_filter_run(buf, 48, SOUND_LEVELS);
	CHECK(buf[0] == -13108 && buf[94] == -2 && buf[95] == -2, "mgba: from below %d ... %d %d, not -13108 ... -2 -2", buf[0], buf[94], buf[95]);
	memset(buf, 0, sizeof buf);
	sound_filter_run(buf, 48, SOUND_LEVELS);
	double r = filtered_rms(SOUND_MGBA, 3990.0);
	CHECK(fabs(db(r) + 3.01) < 0.15, "mgba 60%%: 3990 Hz at %.2f dB, not -3", db(r));
	sound_low_pass_set(95);
	r = filtered_rms(SOUND_MGBA, 392.0);
	CHECK(fabs(db(r) + 3.01) < 0.15, "mgba 95%%: 392 Hz at %.2f dB, not -3", db(r));
	sound_low_pass_set(5);
	r = filtered_rms(SOUND_MGBA, 12000.0);
	CHECK(db(r) > -0.6, "mgba 5%%: 12 kHz at %.2f dB", db(r));
	sound_low_pass_set(200);
	CHECK(sound_low_pass() == SOUND_LOW_PASS_MAX, "mgba's level past 95 kept as %d", sound_low_pass());
	sound_low_pass_set(SOUND_LOW_PASS_DEFAULT);
	sound_filter_set(SOUND_GBA);
}

/* Output: headphones' crossfeed is bs2b's default (700 Hz, 4.5 dB):
 * a low tone on one side reaches the other 4.5 dB down, a high one far
 * less, a tone on both comes out as loud as it went in at the lowest
 * and 1.8 dB under it at the highest (bs2b's gain); mono puts each side
 * on both, halved */
static void test_sound_output(void) {
	double near = side_rms(SOUND_GBA, OUTPUT_HEADPHONES, SOUND_LEVELS, 60.0, 1, 0);
	double far = side_rms(SOUND_GBA, OUTPUT_HEADPHONES, SOUND_LEVELS, 60.0, 1, 1);
	CHECK(fabs(db(far / near) + 4.5) < 0.3, "headphones: 60 Hz on the left reaches the right %.2f dB down, not 4.5", -db(far / near));
	near = side_rms(SOUND_GBA, OUTPUT_HEADPHONES, SOUND_LEVELS, 10000.0, 1, 0);
	far = side_rms(SOUND_GBA, OUTPUT_HEADPHONES, SOUND_LEVELS, 10000.0, 1, 1);
	CHECK(db(far / near) < -20.0, "headphones: 10 kHz on the left reaches the right only %.1f dB down", -db(far / near));
	double both = side_rms(SOUND_GBA, OUTPUT_HEADPHONES, SOUND_LEVELS, 60.0, 3, 0);
	CHECK(fabs(db(both)) < 0.25, "headphones: 60 Hz on both sides at %.2f dB", db(both));
	both = side_rms(SOUND_GBA, OUTPUT_HEADPHONES, SOUND_LEVELS, 15000.0, 3, 1);
	CHECK(fabs(db(both) + 1.8) < 0.3, "headphones: 15 kHz on both sides at %.2f dB, not -1.8", db(both));
	double l = side_rms(SOUND_GBA, OUTPUT_MONO, SOUND_LEVELS, 1000.0, 1, 0), rr = side_rms(SOUND_GBA, OUTPUT_MONO, SOUND_LEVELS, 1000.0, 1, 1);
	CHECK(fabs(l - 0.5) < 0.001 && fabs(rr - 0.5) < 0.001, "mono: the left alone came out %.3f left and %.3f right, not half on each", l, rr);
	CHECK(sound_output_read("headphones") == OUTPUT_HEADPHONES && sound_output_read("mono") == OUTPUT_MONO && sound_output_read("?") == OUTPUT_SPEAKERS &&
		!strcmp(sound_output_word(OUTPUT_MONO), "mono") && sound_filter_read("mgba") == SOUND_MGBA && sound_filter_read("soft") == SOUND_SOFT &&
		sound_filter_read("loud") == SOUND_GBA && !strcmp(sound_filter_word(SOUND_MGBA), "mgba"), "settings.ini's sound and output words");
}

/* Music's and Effects' levels (sound_heard.h): 3 dB a step, 0 none;
 * settings.ini's words before the levels read as the game's own and none;
 * the quieter one's share of the louder's in BN6's 256ths, and the gain
 * on the device */
static void test_sound_levels(void) {
	CHECK(sound_heard_read("on") == 10 && sound_heard_read("yes") == 10 && sound_heard_read("off") == 0 && sound_heard_read("no") == 0 &&
		sound_heard_read("7") == 7 && sound_heard_read("0") == 0 && sound_heard_read("12") == 10 && sound_heard_read("-3") == 0 &&
		sound_heard_read("loud") == 10, "settings.ini's music and effects read");
	CHECK(sound_heard_share(10, 10) == 256 && sound_heard_share(9, 10) == 181 && sound_heard_share(8, 10) == 128 && sound_heard_share(4, 10) == 32 &&
		sound_heard_share(1, 10) == 11 && sound_heard_share(0, 10) == 0 && sound_heard_share(5, 5) == 256 && sound_heard_share(3, 5) == 128,
		"the shares: %d %d %d %d %d", sound_heard_share(9, 10), sound_heard_share(8, 10), sound_heard_share(4, 10), sound_heard_share(1, 10), sound_heard_share(3, 5));
	CHECK(sound_heard_gain(10) == 1.0 && sound_heard_gain(0) == 0.0 && fabs(db(sound_heard_gain(7)) + 9.0) < 1e-9 && fabs(db(sound_heard_gain(1)) + 27.0) < 1e-9,
		"the gains: %f %f", sound_heard_gain(7), sound_heard_gain(1));
	double r = side_rms(SOUND_GBA, OUTPUT_SPEAKERS, 7, 1000.0, 3, 0);
	CHECK(fabs(db(r) + 9.0) < 0.05, "level 7: a tone at %.2f dB, not -9", db(r));
	r = side_rms(SOUND_SOFT, OUTPUT_SPEAKERS, 0, 1000.0, 3, 0);
	CHECK(r == 0.0, "level 0: a tone left at %f", r);
	sound_filter_set(SOUND_GBA);
}

/* settings.ini's lines one at a time (Options' sound and display): its
 * line replaced where it was, every other line kept; added at the end
 * with what it is where it was not; a file made with it alone; a line
 * read back, none where there is no line or no file */
/* mGBA's 565 colour as our picture holds it (its 32-bit picture's 8 bits),
 * and as a GPU shows its 565 frame */
static uint32_t lcd_in(uint16_t c) {
	unsigned r = c >> 11, g = c >> 6 & 0x1F, b = c & 0x1F;
	return (b << 3 | b >> 2) << 16 | (g << 3 | g >> 2) << 8 | (r << 3 | r >> 2);
}

static uint32_t lcd_out(uint16_t c) {
	unsigned r = c >> 11, g = c >> 5 & 0x3F, b = c & 0x1F;
	return 0xFF000000u | ((b * 510 + 31) / 62) << 16 | ((g * 510 + 63) / 126) << 8 | (r * 510 + 31) / 62;
}

/* The GBA's screen (lcd_frame.c) against mGBA's libretro core's own
 * results: its Color Correction table (ccLUT) for a few colours, and its
 * four blendings of a pixel turning white from black and one flickering
 * blue and red from red (docs/engine/lcd.md, Checked against mGBA); and
 * the handheld shaders' colours as their math, run apart from the game,
 * gives them (white, red and green; blue, whose red goes below 0; yellow
 * at green's top, whose red passes 1: docs/engine/lcd.md, The handheld
 * colour shaders) */
static void test_lcd_frame(void) {
	static const uint16_t cc[][2] = { { 0xFFDF, 0xF79E }, { 0x0000, 0x0000 }, { 0xF800, 0xE30E }, { 0x07C0, 0x8649 }, { 0x001F, 0x03DA },
		{ 0x8410, 0x630C }, { 0x4208, 0x2104 }, { 0xFFC0, 0xFED1 }, { 0x0C2C, 0x3287 }, { 0x5B4F, 0x3A4A } };
	for (size_t i = 0; i < sizeof cc / sizeof *cc; ++i)
		CHECK(lcd_correct565(cc[i][0]) == cc[i][1], "lcd: %04X corrected as mGBA's %04X (got %04X)", cc[i][0], cc[i][1], lcd_correct565(cc[i][0]));
	static const uint16_t want[4][6][2] = {
		{ { 0x83F0, 0x8010 }, { 0xFFDF, 0x8010 }, { 0xFFDF, 0x8010 }, { 0xFFDF, 0x8010 }, { 0xFFDF, 0x8010 }, { 0xFFDF, 0x8010 } },
		{ { 0xFFDF, 0x001F }, { 0xFFDF, 0xF800 }, { 0xFFDF, 0x8010 }, { 0xFFDF, 0x8010 }, { 0xFFDF, 0x8010 }, { 0xFFDF, 0x8010 } },
		{ { 0x8C51, 0x7011 }, { 0xD69A, 0xB009 }, { 0xEF5D, 0x5015 }, { 0xFFDF, 0xA80A }, { 0xFFDF, 0x5015 }, { 0xFFDF, 0xA80A } },
		{ { 0x8410, 0x8010 }, { 0xBDD7, 0xB808 }, { 0xDEDB, 0x6013 }, { 0xEF5D, 0xA80A }, { 0xF79E, 0x5814 }, { 0xFFDF, 0xA80A } },
	};
	for (int m = 0; m < 4; ++m) {
		lcd_set_blend((LcdBlend)(LCD_BLEND_SIMPLE + m));
		uint32_t px[2] = { lcd_in(0x0000), lcd_in(0xF800) };
		lcd_frame(px, 2, true);   /* (the frames before) */
		for (int t = 0; t < 6; ++t) {
			px[0] = lcd_in(0xFFDF);
			px[1] = lcd_in((t & 1) ? 0xF800 : 0x001F);
			lcd_frame(px, 2, true);
			CHECK(px[0] == lcd_out(want[m][t][0]) && px[1] == lcd_out(want[m][t][1]), "lcd: blending %d, frame %d as mGBA's (%08X %08X)", m + 1, t, px[0], px[1]);
		}
		/* (no new picture: the last frame again, the blending not stepped) */
		px[0] = px[1] = 0;
		lcd_frame(px, 2, false);
		CHECK(px[0] == lcd_out(want[m][5][0]) && px[1] == lcd_out(want[m][5][1]), "lcd: blending %d kept while no picture comes", m + 1);
	}
	static const struct { LcdColour c; uint16_t in; uint32_t out; } shaded[] = {
		{ LCD_COLOUR_VBA, 0xFFDF, 0xFFFDF9FD }, { LCD_COLOUR_VBA, 0xF800, 0xFF2F2FCD }, { LCD_COLOUR_VBA, 0x07C0, 0xFF5CBC64 },
		{ LCD_COLOUR_VBA, 0x8410, 0xFF3C3B3C }, { LCD_COLOUR_NDS, 0xF800, 0xFF4848DF }, { LCD_COLOUR_NDS, 0xFFE0, 0xFF79CEFF },
		{ LCD_COLOUR_NDS, 0x001F, 0xFFCB7500 }, { LCD_COLOUR_PSP, 0xFFDF, 0xFFFFFCFE }, { LCD_COLOUR_PSP, 0x001F, 0xFFFD7000 },
		{ LCD_COLOUR_PSP, 0xFFE0, 0xFF2BEBFF }, { LCD_COLOUR_PSP, 0x07C0, 0xFF1FE279 },
	};
	for (size_t i = 0; i < sizeof shaded / sizeof *shaded; ++i)
		CHECK(lcd_shown565(shaded[i].c, shaded[i].in) == shaded[i].out, "lcd: %04X through shader %d as its math's %08X (got %08X)", shaded[i].in,
			shaded[i].c, shaded[i].out, lcd_shown565(shaded[i].c, shaded[i].in));
	lcd_set_blend(LCD_BLEND_OFF);
	lcd_set_colour(LCD_COLOUR_PSP);
	uint32_t px[1] = { lcd_in(0x07C0) };
	lcd_frame(px, 1, true);
	CHECK(lcd_colour() == LCD_COLOUR_PSP && px[0] == 0xFF1FE279, "lcd: the picture through psp-color's table (%08X)", px[0]);
	lcd_set_colour(LCD_COLOUR_GBA);
	px[0] = lcd_in(0x5B4F);
	lcd_frame(px, 1, true);
	CHECK(px[0] == lcd_out(0x3A4A), "lcd: the picture corrected alone (%08X)", px[0]);
	lcd_set_colour(LCD_COLOUR_OFF);
	px[0] = 0x00123456;
	lcd_frame(px, 1, true);
	CHECK(px[0] == 0x00123456, "lcd: both off, the picture untouched");
}

static void test_settings_line(void) {
	char path[96], all[512];
	snprintf(path, sizeof path, "build/host/test-settings-%d.ini", (int)getpid());
	FILE *f = fopen(path, "w");
	if (f) { fputs("# settings\nsound = gba\nstatistics = on\n", f); fclose(f); }
	CHECK(settings_line_write(path, "sound", "soft", "\n# sound: what it is\n"), "settings: the sound's line written");
	f = fopen(path, "r");
	size_t got = f ? fread(all, 1, sizeof all - 1, f) : 0;
	if (f) fclose(f);
	all[got] = 0;
	CHECK(!strcmp(all, "# settings\nsound = soft\nstatistics = on\n"), "settings: the line replaced in its place (%s)", all);
	f = fopen(path, "w");
	if (f) { fputs("screen = auto\n", f); fclose(f); }
	settings_line_write(path, "sound", "gba", "\n# sound: what it is\n");
	f = fopen(path, "r");
	got = f ? fread(all, 1, sizeof all - 1, f) : 0;
	if (f) fclose(f);
	all[got] = 0;
	CHECK(!strcmp(all, "screen = auto\n\n# sound: what it is\nsound = gba\n"), "settings: the line added after what it is (%s)", all);
	remove(path);
	settings_line_write(path, "sound", "soft", "\n# sound: what it is\n");
	f = fopen(path, "r");
	got = f ? fread(all, 1, sizeof all - 1, f) : 0;
	if (f) fclose(f);
	all[got] = 0;
	CHECK(!strcmp(all, "# sound: what it is\nsound = soft\n"), "settings: a new file with the line alone (%s)", all);
	/* (one line read before the rest: the window the start opens) */
	char v[16] = "";
	settings_line_write(path, "fullscreen", "on", "\n# fullscreen: what it is\n");
	CHECK(settings_line_read(path, "fullscreen", v, sizeof v) && !strcmp(v, "on"), "settings: fullscreen read back (%s)", v);
	CHECK(settings_line_read(path, "sound", v, sizeof v) && !strcmp(v, "soft"), "settings: the sound read back (%s)", v);
	CHECK(!settings_line_read(path, "screen", v, sizeof v), "settings: a line it has not read as none");
	/* (a key with a digit, lcd3x: found again, so written once and read back) */
	settings_line_write(path, "lcd3x", "off", "\n# lcd3x: what it is\n");
	settings_line_write(path, "lcd3x", "on", "\n# lcd3x: what it is\n");
	CHECK(settings_line_read(path, "lcd3x", v, sizeof v) && !strcmp(v, "on"), "settings: lcd3x, a key with a digit, replaced and read back (%s)", v);
	remove(path);
	CHECK(!settings_line_read(path, "fullscreen", v, sizeof v), "settings: no file read as none");
}

/* A word set from a strip's letters (letters.h): the strip cut at the
 * columns without its fill, a letter set with its shade's column and its
 * colours mapped, one that does not fit refused, and a C closed into an
 * O a column wider, its hole and its right side shaded (made-up strips,
 * fill 5, shade 3, background 2) */
static void test_letters(void) {
	enum { W = 12, H = 6 };
	uint8_t px[H][W];
	memset(px, 2, sizeof px);
	for (int y = 0; y < 3; ++y) px[y][1] = px[y][2] = 5, px[y][3] = 3;
	for (int y = 1; y < 5; ++y) px[y][6] = 5, px[y][7] = 3;
	LetterStrip s = { &px[0][0], W, H, 5 };
	int at[4][2];
	CHECK(letters_cut(&s, at, 4) == 2 && at[0][0] == 1 && at[0][1] == 2 && at[1][0] == 6 && at[1][1] == 6,
		"letters: the strip cut into its two letters");
	CHECK(letters_top(&s) == 0, "letters: the fill's first row");
	uint8_t out[H][8];
	memset(out, 0, sizeof out);
	LetterWord w = { &out[0][0], 8, H };
	uint8_t map[16] = { 0 };
	map[5] = 9;
	map[3] = 3;
	CHECK(letters_put(&s, 1, &w, 0, 1, map) == 2, "letters: the next letter after the first's shade");
	CHECK(out[2][0] == 9 && out[2][1] == 3 && out[0][0] == 0 && out[2][2] == 0, "letters: a letter set a row lower, its shade with it, the background not");
	CHECK(letters_put(&s, 2, &w, 0, 0, map) == -1 && letters_put(&s, 0, &w, 6, 0, map) == -1, "letters: no third letter, and none past the word's end");
	/* a C: its bars on columns 1-3 of rows 0 and 4, its side on 0-1 */
	memset(px, 2, sizeof px);
	for (int x = 1; x < 4; ++x) px[0][x] = px[4][x] = 5;
	for (int y = 1; y < 4; ++y) px[y][0] = px[y][1] = 5;
	memset(out, 0, sizeof out);
	CHECK(letters_put_closed(&s, 0, &w, 1, 7, 3) == 7, "letters: the O a column wider than the C, then its shade");
	CHECK(out[2][1] == 7 && out[2][2] == 7 && out[2][4] == 7 && out[2][5] == 7 && out[0][4] == 7 && out[0][5] == 3,
		"letters: the O's sides and bars, its top bar shaded at its end");
	CHECK(out[2][3] == 3 && out[2][6] == 3 && out[5][2] == 3 && out[0][1] == 0, "letters: the O's hole, right and foot shaded, nothing above-left");
}

static void test_qr(void) {
	static uint8_t m[QR_MAX * QR_MAX];
	int n = qr_make("https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless", m);
	CHECK(n == 33, "the repository's address in %d modules a side, not version 4's 33", n);
	for (int i = 0; i < 7 && n == 33; ++i) {
		bool ring = i == 0 || i == 6;
		CHECK(m[i] == 1 && m[i * n] == 1 && m[i * n + n - 1] == 1, "a finder's outer ring broken at %d", i);
		CHECK(m[n + i] == ring, "the top-left finder's second row wrong at %d", i);
	}
	for (int i = 8; i < n - 8 && n == 33; ++i) CHECK(m[6 * n + i] == (i % 2 == 0), "the timing row wrong at %d", i);
	CHECK(qr_hash(m, n) == 0x14B2F150u, "the repository's code differs from qr.js's: %08X", qr_hash(m, n));
	n = qr_make("https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest/download/cyberworld-endless.cia", m);
	CHECK(n == 41 && qr_hash(m, n) == 0xEEADAA46u, "a release link's code differs from qr.js's: %d, %08X", n, qr_hash(m, n));
	char longer[300];
	memset(longer, 'x', sizeof longer - 1);
	longer[sizeof longer - 1] = 0;
	CHECK(qr_make(longer, m) == 0, "299 bytes fit no version up to 10");
}

/* The launcher (src/launcher/, issue #97): when it shows at a start, and
 * what it says of the saves */
static void test_launcher(void) {
	char said[400];
	unsigned two = 1u << SLOT_BN6 | 1u << SLOT_BN5, three = two | 1u << SLOT_BN4;
	uint8_t byte, *six = R.data, *five = XR[XROM_BN5_DS_US].data, *four = XR[XROM_BN4_RED_SUN_US].data;
	for (unsigned in = 0; in <= three; ++in) {
		R.data = in & (1u << SLOT_BN6) ? &byte : NULL;
		XR[XROM_BN5_DS_US].data = in & (1u << SLOT_BN5) ? &byte : NULL;
		XR[XROM_BN4_RED_SUN_US].data = in & (1u << SLOT_BN4) ? &byte : NULL;
		CHECK(roms_loaded() == in && roms_missing() == (three & ~in), "launcher: exactly the empty slots still needed for %u", in);
	}
	R.data = six;
	XR[XROM_BN5_DS_US].data = five;
	XR[XROM_BN4_RED_SUN_US].data = four;
	note_play(false, said, sizeof said);
	CHECK(strstr(said, "BN6, BN5 and BN4"), "launcher: all ready (%s)", said);
	note_slot_ready(SLOT_BN6, said, sizeof said);
	CHECK(!strstr(said, "Ready to play"), "launcher: Gregar alone never promises play (%s)", said);
	note_added(1u << SLOT_BN6, 0, 1u << SLOT_BN6, said, sizeof said);
	CHECK(strstr(said, "Double Team DS (USA)") && strstr(said, "Twin Leaders DS (Japan)"), "launcher: BN5 must be a DS edition (%s)", said);
	note_added(1u << SLOT_BN5, 0, two, said, sizeof said);
	CHECK(strstr(said, "Red Sun or Blue Moon"), "launcher: both choices for the last slot (%s)", said);
	note_slot_ready(SLOT_BN4, said, sizeof said);
	CHECK(strstr(said, "BN4 Red Sun") && strstr(said, "chips"), "launcher: what BN4 lends (%s)", said);
	note_added(1u << SLOT_BN4, 0, 1u << SLOT_BN4, said, sizeof said);
	CHECK(strstr(said, "BN4 ready") && strstr(said, "Gregar (USA or Japan)"), "launcher: bring BN4 first (%s)", said);
	note_added(three, 0, three, said, sizeof said);
	CHECK(strstr(said, "BN6, BN5 and BN4") && strstr(said, "play"), "launcher: one folder (%s)", said);
	note_refused("A long file name that would have pushed the correction out of sight.gba",
		refuse_why("BR6E", -1), said, sizeof said);
	CHECK(strstr(said, "Falzar") && strstr(said, "Gregar") && strstr(said, "Gregar") < strstr(said, "long"), "launcher: reason first (%s)", said);
	CHECK(refuse_slot("BR6J") == SLOT_BN6 && strstr(refuse_why("BR6J", -1), "Falzar"), "launcher: identify Japanese Falzar");
	CHECK(!xrom_edition("BRKE") && !xrom_edition("BRBE") && !xrom_edition("BRKJ"), "only a DS cartridge fills BN5");
	CHECK(refuse_slot("BRKE") == SLOT_BN5 && strstr(refuse_why("BRKE", -1), "Double Team DS") &&
		strstr(refuse_why("BRKJ", -1), "Twin Leaders DS"), "guide GBA players to their region's DS cartridge");
	uint8_t head[0xB0] = { 0 };
	for (int i = 0; i < 6; ++i) {
		memcpy(head + 0xAC, i & 1 ? "BRK" : "BRB", 3);
		head[0xAF] = (uint8_t)"EEJJPP"[i];
		CHECK(rom_bn5_gba(head, ROM_SIZE) && !rom_bn5_gba(head, 2 * ROM_SIZE), "BN5's GBA versions told by their code and size (%d)", i);
	}
	memcpy(head + 0xAC, "BR6E", 4);
	CHECK(!rom_bn5_gba(head, ROM_SIZE), "... and Falzar is none of them");
	CHECK(!strcmp(refuse_why("XXXX", -1), "not BN6 Gregar, BN5 Double Team DS or BN4 Red Sun or Blue Moon"), "launcher: another game refused, BN4 shown");
	CHECK(refuse_slot("B4BE") < 0 && strstr(refuse_why("B4BE", SLOT_BN4), "Blue Moon (USA)"), "launcher: damaged Blue Moon named");
	CHECK(rom_edition("BR5E") && rom_edition("BR5J") && !rom_edition("BR5P"), "Gregar's two regions, not Europe's");
	static const struct { char code[5]; int slot; const char *tag; } taken[] = {
		{ "BR5E", SLOT_BN6, "BN6 Cybeast Gregar (USA)" }, { "BR5J", SLOT_BN6, "BN6 Gregar (Japan)" },
		{ "A5TE", SLOT_BN5, "BN5 Double Team DS (USA)" }, { "A5TJ", SLOT_BN5, "BN5 Twin Leaders DS (Japan)" },
		{ "B4WE", SLOT_BN4, "BN4 Red Sun (USA)" }, { "B4BE", SLOT_BN4, "BN4 Blue Moon (USA)" },
		{ "B4WJ", SLOT_BN4, "BN4 Red Sun (Japan)" }, { "B4BJ", SLOT_BN4, "BN4 Blue Moon (Japan)" },
	};
	for (size_t i = 0; i < sizeof taken / sizeof *taken; ++i) {
		CHECK(taken[i].slot == SLOT_BN6 ? xrom_of_code(taken[i].code) < 0 : xrom_of_code(taken[i].code) == taken[i].slot - 1,
			"launcher: %s fills its own slot", taken[i].code);
		CHECK(refuse_slot(taken[i].code) < 0 && strstr(refuse_why(taken[i].code, taken[i].slot), taken[i].tag),
			"launcher: a damaged %s is named as itself (%s)", taken[i].code, refuse_why(taken[i].code, taken[i].slot));
	}
	const XRomLayout *blue = xrom_edition("B4BE"), *red = xrom_edition("B4WE");
	CHECK(blue && red && blue->areas == red->areas && blue->nareas == red->nareas && blue->sprite_lists != red->sprite_lists &&
		!strcmp(blue->sha1, "5e017c803ddc768efb8010314b46bc17e9757f71") && strcmp(red->sha1, blue->sha1), "BN4: two layouts and identities");
	CHECK(strstr(launcher_word(W_TITLE), "USA/JPN") && strstr(launcher_word(W_CHECK), "USA/JPN"),
		"ROM selection and the read-only check keep the regions they take visible above all three slots");
	CHECK(!strcmp(slot_check_line(SLOT_BN5, 2), ".nds") && !strcmp(slot_check_line(SLOT_BN6, 2), ".gba") &&
		!strcmp(slot_check_line(SLOT_BN4, 2), ".gba"), "ROM check: DS file for BN5 and GBA files for BN6 and BN4");
	XRom saved = XR[XROM_BN4_RED_SUN_US];
	XR[XROM_BN4_RED_SUN_US] = (XRom){ 0 };
	CHECK(!strcmp(slot_check_line(SLOT_BN4, 0), "RED SUN OR") && !strcmp(slot_check_line(SLOT_BN4, 1), "BLUE MOON"), "ROM check: either BN4 fills the slot");
	XR[XROM_BN4_RED_SUN_US] = (XRom){ &byte, blue, "" };
	CHECK(!strcmp(slot_check_line(SLOT_BN4, 0), "BLUE") && !strcmp(slot_check_line(SLOT_BN4, 1), "MOON"), "ROM check: show the supplied BN4 edition");
	XR[XROM_BN4_RED_SUN_US] = saved;
	note_slot_empty(SLOT_BN4, 0, false, said, sizeof said);
	CHECK(strstr(said, "Red Sun or Blue Moon (USA or Japan)"), "launcher: either BN4 (%s)", said);
	/* BN5's GBA version found and Double Team DS missing: what is needed first, then what that one is for */
	for (int k = 0; k < 2; ++k) {
		note_slot_empty(SLOT_BN5, k ? PICK_FILE | PICK_FOLDER : 0, true, said, sizeof said);
		const char *ds = strstr(said, "Double Team DS (USA)"), *gba = strstr(said, "Your GBA version only adds music.");
		CHECK(ds && gba && ds < gba, "launcher: BN5's GBA version a hint on its open spot (%s)", said);
	}
	/* a phone's saves' line: two lines, a long folder's name cut */
	saves_line_phone("Mega Man Battle Network ROMs", true, false, said, sizeof said);
	CHECK(!strcmp(said, "Saves: on this device\nA copy in Mega Man Bat..., for a reinstall"), "launcher: a long folder cut in the saves' line (%s)", said);
	saves_line_phone("ROMs", true, true, said, sizeof said);
	CHECK(!strcmp(said, "Saves: on this device only\nNo copy in ROMs: choose it again"), "launcher: a copy refused said (%s)", said);
	saves_line_phone("Saves", false, false, said, sizeof said);
	CHECK(!strcmp(said, "Saves: on this device\nNo copy: turned off in SAVES"), "launcher: no automatic copy promised when disabled (%s)", said);
}

static void test_rom_pages(void) {
	const uint8_t arch[] = {
		4, 0, 6, 0,                                      /* two scripts, at 4 and 6 */
		0xE6, 0xE6,                                      /* 0: an end */
		0xF7, 0x02, 0x18, 0x44, 0x03, 0xF7, 0x04, 0xD2, 0x6C,   /* 1: the BBS's positioning */
		0x0B, 0x00, 0x26, 0xE9, 0x26, 0xE7, 0x00, 0xF2, 0x2A, 0xA2, 0xE7, 0x00, 0xEE, 0xFF, 0x00, 0x00,
	};
	const uint8_t want[] = { 0x0B, 0x00, 0x26, 0xE9, 0x26, 0xE7, 0x00, 0xF2, 0x2A, 0xA2, 0xE7, 0x00 };
	uint8_t out[64];
	int n = ta_rom_pages(arch, (int)sizeof arch, 1, out, (int)sizeof out);
	CHECK(n == (int)sizeof want && !memcmp(out, want, sizeof want), "rom pages: the post's text and pages, its positioning left out (%d bytes)", n);
	CHECK(!ta_rom_pages(arch, (int)sizeof arch, 0, out, (int)sizeof out), "rom pages: a script with no hold refused");
	CHECK(!ta_rom_pages(arch, (int)sizeof arch, 1, out, 8), "rom pages: one that overruns refused");
	CHECK(!ta_rom_pages(arch, (int)sizeof arch, 2, out, (int)sizeof out), "rom pages: a script past the archive refused");
	uint8_t face[sizeof arch];
	memcpy(face, arch, sizeof arch);
	face[15] = 0xF5;   /* (a mugshot command in the text) */
	CHECK(!ta_rom_pages(face, (int)sizeof face, 1, out, (int)sizeof out), "rom pages: a command it does not know refused");
}

/* The super bosses (docs/game/bosses/super-bosses.md): their forms by record
 * and by Net; BN6's records' themes, names and Gigas; never at random,
 * the Servers' SP Navis without them */
static void super_records(void) {
	CHECK(super_bass_form(0, false) == SUPER_BASS_V1 && super_bass_form(0, true) == SUPER_BASS_V1, "super: Bass's first form");
	CHECK(super_bass_form(1, true) == SUPER_BASS_SP && super_bass_form(2, false) == SUPER_BASS_SP && super_bass_form(6, false) == SUPER_BASS_SP,
		"super: Bass SP once beaten");
	CHECK(super_bass_form(2, true) == SUPER_BASS_BX && super_bass_form(7, true) == SUPER_BASS_BX, "super: Bass BX with the beast's data");
	/* (turned across the screen to MegaMan beside them, the nearest way
	 * each sprite shows: Bass's, BlastMan's and ElementMan's only towards
	 * the camera. The unmirrored beast, Falzar's Navis and Bass after
	 * his cloak opens all look right on the map.) */
	CHECK(super_body(SUPER_BASS, GUARDIAN_FACE_LEFT).body.anim == 5 && super_body(SUPER_BASS, GUARDIAN_FACE_RIGHT).body.anim == 2 &&
		super_body(SUPER_BASS, GUARDIAN_FACE_LEFT).body.turn_pose && !super_body(SUPER_BASS, GUARDIAN_FACE_RIGHT).body.turn_pose &&
		!super_body(SUPER_CYBEAST, GUARDIAN_FACE_RIGHT).body.mirror && super_body(SUPER_CYBEAST, GUARDIAN_FACE_LEFT).body.mirror &&
		guardian_body(12, GUARDIAN_FACE_LEFT).anim == 5 && guardian_body(16, GUARDIAN_FACE_RIGHT).anim == 2 &&
		guardian_body(GUARDIAN_BN5_BASS, GUARDIAN_FACE_LEFT).anim == 5 && guardian_body(1, GUARDIAN_FACE_LEFT).anim == GUARDIAN_FACE_LEFT,
		"super: facing across the screen");
	for (int navi = 6; navi <= 10; ++navi)
		CHECK(guardian_body(navi, GUARDIAN_FACE_LEFT).mirror && !guardian_body(navi, GUARDIAN_FACE_RIGHT).mirror,
			"guardian: Falzar's Navi faces MegaMan on both approaches");
	/* (BN4's in the diagonal their sprites draw towards the camera, never
	 * mirrored: the front views' 3 and 5, WindMan's and Duo's four 1 and 2;
	 * GutsMan's left stood in his back, WindMan's past his four; up-left
	 * their backs, TopMan's and SparkMan's empty and turned to the camera (KendoMan's so too):
	 * docs/rom/bn4.md, Sprite lists) */
	bool bn4 = xguardian_bn4_count() >= 13;
	for (int k = 0; k < xguardian_bn4_count(); ++k) {
		int navi = xguardian_bn4_navi(k), four = xguardian_bn4_ow(navi) == BN4_OW_WINDMAN || xguardian_bn4_ow(navi) == BN4_OW_DUO;
		if (!xguardian_bn4_ow(navi)) continue;   /* (one with no sprite of BN4's stands in a HeelNavi's body: below) */
		NpcBody r = guardian_body(navi, GUARDIAN_FACE_RIGHT), l = guardian_body(navi, GUARDIAN_FACE_LEFT);
		bn4 = bn4 && r.anim == (four ? 1 : 3) && l.anim == (four ? 2 : 5) && !r.mirror && !l.mirror &&
			guardian_body(navi, 5).anim == l.anim && guardian_body(navi, 7).anim == (four ? 3 : xguardian_bn4_ow(navi) == BN4_OW_TOPMAN || xguardian_bn4_ow(navi) == BN4_OW_SPARKMAN ||
			xguardian_bn4_ow(navi) == BN4_OW_KENDOMAN ? 5 : 7);
	}
	CHECK(bn4, "super: BN4's guardians face across the screen in their sprites' own views");
	/* (LaserMan, whom Red Sun draws on no map and no bracket: a HeelNavi's body, the deep alone where BN4's deep group's area
	 * dresses it, in no tournament; docs/game/bosses/bn4-navis.md) */
	CHECK(guardian_body(GUARDIAN_BN4_LASERMAN, GUARDIAN_FACE_LEFT).index == GUARDIAN_HEEL_SPRITE && xguardian_bn4_plate(GUARDIAN_BN4_LASERMAN) < 0 &&
		xguardian_bn4_deep(GUARDIAN_BN4_LASERMAN, BN4_GROUP_DEEP) && !xguardian_bn4_deep(GUARDIAN_BN4_LASERMAN, BN4_GROUP_PARK) &&
		!xguardian_bn4_deep(GUARDIAN_BN4_COLDMAN, BN4_GROUP_DEEP), "super: LaserMan in a HeelNavi's body, the deep's alone");
	CHECK(super_cybeast_form(0) == SUPER_CYBEAST_V1 && super_cybeast_form(1) == SUPER_CYBEAST_SP && super_cybeast_form(4) == SUPER_CYBEAST_SP,
		"super: Gregar SP after the first Net");
	CHECK(super_song(SUPER_BASS) == 0x16 && super_song(SUPER_CYBEAST) == 0x17, "super: their records' themes");
	CHECK(!*super_suffix(SUPER_BASS, SUPER_BASS_V1) && !strcmp(super_suffix(SUPER_BASS, SUPER_BASS_SP), " SP") &&
		!strcmp(super_suffix(SUPER_BASS, SUPER_BASS_BX), " BX") && !*super_suffix(SUPER_CYBEAST, SUPER_CYBEAST_V1) &&
		!strcmp(super_suffix(SUPER_CYBEAST, SUPER_CYBEAST_SP), " SP"), "super: their forms' names");
	CHECK(super_chip(SUPER_BASS, SUPER_BASS_V1) == 306 && super_chip(SUPER_BASS, SUPER_BASS_SP) == 301 && super_chip(SUPER_BASS, SUPER_BASS_BX) == 304 &&
		super_chip(SUPER_CYBEAST, SUPER_CYBEAST_SP) == 305 && super_chip(3, 0) == 0, "super: their Gigas");
	for (int ai = 0; ai < 32; ++ai)
		CHECK(super_reserved_ai(ai) == (ai == 17 || (ai >= 19 && ai <= 24)), "super: AI %d %s", ai, super_reserved_ai(ai) ? "held back" : "rolled");
}

/* ... their places in a run (run_new's picks): the endless Nest's master,
 * the Secret Area's Bass once its S is held; their bigger arenas, a
 * guardian's otherwise, reached from the start */
static void super_places(void) {
	CHECK(super_nest_master() == SUPER_CYBEAST, "super: the endless Nest's master is %d", super_nest_master());
	CHECK(super_secret_master(0, 11) == 11 && super_secret_master(MARK_NEST | MARK_WIN, 11) == 11, "super: Bass in the Secret Area before its S");
	CHECK(super_secret_master(MARK_SECRET, 11) == SUPER_BASS, "super: no Bass in the Secret Area after its S");
	memset(&run, 0, sizeof run);
	run.boss_order[BIOME_NEST] = SUPER_CYBEAST;
	run.boss_order[BIOME_SECRET] = SUPER_BASS;
	static uint8_t seen[MAP_H][MAP_W];
	int big = 0, n = 0;
	for (uint32_t s = 1; s <= 60; ++s) {
		bool bass = s % 2;
		int depth = bass ? 2 + (int)(s % 17) : CYCLE_LAYERS * (1 + (int)(s % 3)), want = bass ? SUPER_BASS : SUPER_CYBEAST;
		layer_generate(s * 7919u, depth, bass ? BIOME_SECRET : BIOME_NEST, bass ? LAYER_SECRET : LAYER_NORMAL, &kit);
		CHECK(layer.boss_layer && layer.boss_navi == want && layer.arena >= 0, "super: layer %u holds %d, no arena for %d", s, layer.boss_navi, want);
		if (layer.arena < 0) continue;
		check_arena(s);
		const Room *a = &layer.rooms[layer.arena];
		big += a->w == SUPER_ARENA_SIZE && a->h == SUPER_ARENA_SIZE;
		++n;
		for (int i = 0; i < layer.nobj; ++i)
			if (layer.obj[i].type == OBJ_WARP_IN) {
				reachable_cells((int)layer.obj[i].x, (int)layer.obj[i].y, seen);
				CHECK(seen[a->ay][a->ax], "super: layer %u's arena out of reach", s);
			}
	}
	CHECK(big * 4 >= n * 3, "super: %d of %d arenas at their size", big, n);
	printf("  super bosses' arenas: %d of %d layers at %d panels a side, the rest a guardian's\n", big, n, SUPER_ARENA_SIZE);
}

/* ... and every line of theirs and of the run's foreshadowing within BN6's
 * box, none naming them before they have met */
static void super_words(void) {
	char what[96];
	static const Rival records[] = {
		{ 0, 0, 0, RIVAL_NONE }, { 1, 0, 0, RIVAL_NONE }, { 1, 0, 1, RIVAL_NAVI_WON }, { 2, 1, 0, RIVAL_MEGAMAN_WON },
		{ 3, 2, 0, RIVAL_MEGAMAN_WON }, { 4, 3, 0, RIVAL_MEGAMAN_WON }, { 5, 3, 1, RIVAL_NAVI_WON },
	};
	static const int forms[2][3] = { { SUPER_BASS_V1, SUPER_BASS_SP, SUPER_BASS_BX }, { SUPER_CYBEAST_V1, SUPER_CYBEAST_SP, SUPER_CYBEAST_SP } };
	memset(&profile, 0, sizeof profile);
	rivals_load();   /* (no saves here: every record blank, the talk's test's gone) */
	for (int k = 0; k < 2; ++k) {
		int navi = k ? SUPER_CYBEAST : SUPER_BASS;
		for (unsigned r = 0; r < sizeof records / sizeof *records; ++r)
			for (int f = 0; f < 3; ++f) {
				snprintf(what, sizeof what, "super_intro(%d, %d) record %u", navi, forms[k][f], r);
				check_talk(what, super_intro(navi, forms[k][f], &records[r]));
			}
		for (int f = 0; f < 3; ++f) {
			snprintf(what, sizeof what, "super_defeat(%d, %d)", navi, forms[k][f]);
			check_talk(what, super_defeat(navi, forms[k][f]));
			snprintf(what, sizeof what, "super_reward_words(%d, %d)", navi, forms[k][f]);
			check_talk(what, super_reward_words(navi, forms[k][f]));
			/* (the card's lines, as long as a guardian's at most) */
			const char *top, *sub;
			super_card(navi, forms[k][f], k ? 3 * CYCLE_LAYERS : 8, &top, &sub);
			CHECK(strlen(top) < 28 && strlen(sub) < 28, "super: the card's lines \"%s\" \"%s\" are long", top, sub);
		}
		snprintf(what, sizeof what, "super_tip(%d)", navi);
		check_talk(what, super_tip(navi));
		CHECK(super_tip(navi) && guardian_tip(navi) == super_tip(navi), "super: %d's tip", navi);
		CHECK(strlen(super_reward_head(navi)) < 48, "super: %d's data's head is long", navi);
		/* (the net's word on him, and the Nest's port at home, before they
		 * have met: never his name) */
		const char *rumor = super_rumor(navi), *port = home_port_words(BIOME_NEST, navi, false, false, false, 0);
		snprintf(what, sizeof what, "super_rumor(%d)", navi);
		check_talk(what, rumor);
		snprintf(what, sizeof what, "the Nest's port with %d unmet", navi);
		check_talk(what, port);
		static const char *const names[] = { "Bass", "Gregar" };
		for (int i = 0; i < 2; ++i)
			CHECK((!rumor || !strstr(rumor, names[i])) && !strstr(port, names[i]), "super: %s named before they met: \"%s\" \"%s\"", names[i],
				rumor ? rumor : "", port);
	}
	rival_met(SUPER_CYBEAST);
	rival_result(SUPER_CYBEAST, RIVAL_MEGAMAN_WON, NULL, 0);
	check_talk("the Nest's port with the Cybeast met", home_port_words(BIOME_NEST, SUPER_CYBEAST, false, false, false, 0));
}

/* npc_sprite.c's reader over a made-up sprite in BN's layout (numbers only): its animations' count, which
 * draw (a tile not all colour 0), what a Navi stands in where his facing is blank (BN4's TopMan facing up, BN5's
 * CosmoMan), whether a talker turns, and a sprite it cannot read (a compressed one) left as told */
static void put32_at(uint32_t at, uint32_t v) { for (int i = 0; i < 4; ++i) fake_sprites[at + (uint32_t)i] = (uint8_t)(v >> 8 * i); }
static void test_npc_sprite(void) {
	static RomLayout layout;
	layout.sprite_lists = FAKE_SPRITES - 0x08000000u;
	const RomLayout *was = R.layout;
	R.layout = &layout;
	memset(fake_sprites, 0, sizeof fake_sprites);
	for (uint32_t k = 0; k < 10; ++k) put32_at(4 * k, FAKE_SPRITES + 0x40);   /* (every list the same: sprite 0, then 1 compressed) */
	put32_at(0x40, FAKE_SPRITES + 0x100);
	put32_at(0x44, 0x80000000u | (FAKE_SPRITES + 0x100));
	const uint32_t b = 0x104, frames = 24, drawn = 144, blank = 180, sub = 216, objs = 224;   /* (after its 4-byte header) */
	for (uint32_t a = 0; a < 6; ++a) {
		uint32_t f = frames + 20 * a;
		put32_at(b + 4 * a, f);
		put32_at(b + f, a == 3 || a == 5 ? drawn : blank);
		put32_at(b + f + 4, drawn);
		put32_at(b + f + 8, sub);
		put32_at(b + f + 12, objs);
		fake_sprites[b + f + 18] = 0x80;
	}
	put32_at(b + drawn, 32);
	memset(fake_sprites + b + drawn + 4, 0x11, 32);
	put32_at(b + blank, 32);
	put32_at(b + sub, 4);          /* (its entry: object list 0) */
	put32_at(b + objs, 4);         /* (list 0: one object, then its end) */
	fake_sprites[b + objs + 9] = 0xFF;
	fake_sprites[b + objs + 10] = 0xFF;
	CHECK(npc_sprite_anims(6, 0) == 6 && npc_sprite_has(6, 0, 5) && !npc_sprite_has(6, 0, 6) && !npc_sprite_has(6, 0, 0x19),
		"npc sprite: six animations, none past them");
	CHECK(npc_sprite_shows(6, 0, 3) && npc_sprite_shows(6, 0, 5) && !npc_sprite_shows(6, 0, 1) && !npc_sprite_shows(6, 0, 4) &&
		!npc_sprite_shows(6, 0, 7), "npc sprite: 3 and 5 drawn, a blank tile's facings and one past them not");
	CHECK(npc_sprite_stand(6, 0, 1) == 3 && npc_sprite_stand(6, 0, 5) == 5 && npc_sprite_stand(7, 0, 1) == 1,
		"npc sprite: a Navi stands towards the camera where his facing is blank, an object as told");
	CHECK(!npc_sprite_turns(6, 0) && !npc_sprite_turns(7, 0) && !npc_sprite_turns(0, 0), "npc sprite: no turn to a blank facing, nor an object's");
	CHECK(npc_sprite_anims(6, 1) == -1 && npc_sprite_has(6, 1, 0x28) && npc_sprite_shows(6, 1, 7) && npc_sprite_stand(6, 1, 4) == 4 &&
		npc_sprite_turns(6, 1), "npc sprite: a compressed one left as told");
	R.layout = was;
	memset(fake_sprites, 0, sizeof fake_sprites);
}

static void test_super_bosses(void) {
	Profile profile_was = profile;
	Run run_was = run;
	super_records();
	super_places();
	super_words();
	profile = profile_was;
	run = run_was;
}

/* The economy's plans (economy.c, docs/game/economy/, issue #154): a curve
 * starts at its floor, ends at 1 and rises ever more slowly between (a
 * logarithm's: the run opens fastest early); no plan hands out more than
 * today's anywhere (no power creep); today's leaves every roll as it was
 * and draws nothing more; the way through a net by act, on the endless
 * net and the short one; and each band holds its plan's own numbers. */
static void test_economy(void) {
	const EconPlan *was = econ_plan;
	Run run_was = run;
	CHECK(econ_plan == &econ_opening, "the opening plan is the game's (the owner's yes, issue #154)");
	for (int l = 0; l < ECON_LEVERS; ++l) {
		EconCurve c = econ_opening.lever[l];
		CHECK(c.floor >= 0 && c.floor < 1, "the proposal's lever %d starts under today's (%.2f)", l, c.floor);
		CHECK(econ_curve(c, 0) == c.floor && econ_curve(c, 1) == 1, "lever %d: its floor at the first act, today's at the last", l);
		double last = econ_curve(c, 0), step = 1;
		for (int k = 1; k <= 20; ++k) {
			double v = econ_curve(c, k / 20.0);
			CHECK(v > last && v <= 1, "lever %d rises to today's and never past it (x %.2f: %.3f)", l, k / 20.0, v);
			CHECK(v - last <= step + 1e-9, "lever %d opens fastest early (x %.2f)", l, k / 20.0);
			step = v - last;
			last = v;
		}
		CHECK(econ_curve(c, -1) == c.floor && econ_curve(c, 2) == 1, "lever %d: held to its floor and to today's outside the net", l);
		CHECK(econ_curve(econ_flat.lever[l], 0) == 1, "today's lever %d is flat at 1", l);
	}
	EconCurve line = { 0.5, 0 };
	CHECK(econ_curve(line, 0.5) > 0.749 && econ_curve(line, 0.5) < 0.751, "a bend of 0 is a straight line");
	CHECK(econ_opening.lever[ECON_LEVER_LEAN].floor == 0, "the proposal's first act leans no find to the folder's codes");
	/* the way through a net: the endless net's acts over its sixth, the
	 * short net's over its third; a Nest and later cycles all the way */
	run.mode = RUN_ENDLESS;
	CHECK(econ_x(1) == 0 && econ_x(3) == 0 && econ_x(4) > 0.19 && econ_x(4) < 0.21, "the endless net: act 1 at 0, act 2 a fifth");
	CHECK(econ_x(16) == 1 && econ_x(19) == 1 && econ_x(20) == 1, "the endless net: its sixth act, Nest and next cycle at 1");
	run.mode = RUN_SHORT;
	CHECK(econ_x(4) == 0.5 && econ_x(7) == 1 && econ_x(SHORT_LAYERS) == 1, "the short net: act 2 halfway, act 3 and its Nest at 1");
	/* today's: every lever 1, every number as it was, no draw */
	econ_plan = &econ_flat;
	for (int depth = 1; depth <= 40; ++depth)
		for (int l = 0; l < ECON_LEVERS; ++l) {
			rng_seed(7);
			uint32_t before = rng_state();
			CHECK(econ_factor(l, depth) == 1 && econ_scale(37, l, depth) == 37 && econ_keep(l, depth), "today's plan keeps lever %d", l);
			CHECK(rng_state() == before, "today's plan draws nothing (lever %d, layer %d)", l, depth);
		}
	/* the proposal's: scaled and kept by its share */
	econ_plan = &econ_opening;
	run.mode = RUN_ENDLESS;
	CHECK(econ_scale(4, ECON_LEVER_MD, 1) == 2 && econ_scale(4, ECON_LEVER_MD, 16) == 4, "the proposal: half the green data on act 1, all on act 6");
	int kept = 0;
	rng_seed(11);
	for (int i = 0; i < 4000; ++i) kept += econ_keep(ECON_LEVER_CHIPS, 1);
	double share = econ_factor(ECON_LEVER_CHIPS, 1);
	CHECK(kept > 4000 * (share - 0.04) && kept < 4000 * (share + 0.04), "the proposal keeps act 1's chips by its share (%d of 4000)", kept);
	rng_seed(11);
	for (int i = 0; i < 100; ++i) CHECK(!econ_keep(ECON_LEVER_LEAN, 2), "the proposal leans nothing on act 1");
	/* (a hook's share by a hash: the same for the same battle, none on act
	 * 1, about its share on act 3, all of it on the flat plan; no draw) */
	int leaned = 0;
	bool none1 = true, same = true;
	uint32_t before_hash = rng_state();
	for (uint32_t h = 0; h < 4000; ++h) {
		none1 &= !econ_keep_by(ECON_LEVER_LEAN, 2, h * 2654435761u);
		bool a = econ_keep_by(ECON_LEVER_LEAN, 8, h * 2654435761u);
		same &= a == econ_keep_by(ECON_LEVER_LEAN, 8, h * 2654435761u);
		leaned += a;
	}
	double lean3 = econ_factor(ECON_LEVER_LEAN, 8);
	CHECK(none1 && same && leaned > 4000 * (lean3 - 0.05) && leaned < 4000 * (lean3 + 0.05) && rng_state() == before_hash,
		"the hook's lean by a hash: none on act 1, its share on act 3 (%d of 4000), the same each time, no draw", leaned);
	econ_plan = &econ_flat;
	CHECK(econ_keep_by(ECON_LEVER_LEAN, 2, 12345), "the flat plan leans every hook's entry");
	econ_plan = &econ_opening;
	/* the bands hold their plans' own numbers: a fifth either side, on
	 * either net (the short net's three acts and its Nest) */
	for (int p = 0; p < 2; ++p)
		for (int m = 0; m < ECON_METRICS; ++m)
			for (int a = 0; a < ECON_ACTS; ++a)
				for (int brief = 0; brief < 2; ++brief) {
					EconBand b = econ_band(p ? &econ_opening : &econ_flat, brief, m, a);
					bool none = brief && a > 2 && a < ECON_ACTS - 1;
					CHECK(none ? b.hi == 0 : b.lo > 0 && b.lo < b.hi && b.hi < b.lo * 1.6, "plan %d net %d metric %d act %d: a band around its number",
						p, brief, m, a);
				}
	EconBand today1 = econ_band(&econ_flat, false, ECON_CHIPS, 0), after1 = econ_band(&econ_opening, false, ECON_CHIPS, 0);
	EconBand today6 = econ_band(&econ_flat, false, ECON_CHIPS, 5), after6 = econ_band(&econ_opening, false, ECON_CHIPS, 5);
	/* (measured numbers: the same within a few in a hundred) */
	CHECK(after1.hi < today1.hi * 0.9 && after6.lo > today6.lo * 0.97 && after6.lo < today6.lo * 1.03,
		"the proposal's first act hands out fewer chips, its sixth as many");
	EconBand short3 = econ_band(&econ_opening, true, ECON_CHIPS, 2), today3 = econ_band(&econ_flat, true, ECON_CHIPS, 2);
	CHECK(short3.lo > today3.lo * 0.97 && short3.lo < today3.lo * 1.03, "the proposal opens the short net by its third act");
	CHECK(econ_bust_weight(ECON_BUST_S) > 0 && econ_bust_weight(0) == 0 && econ_bust_weight(ECON_BUST_S + 1) == 0, "the busting mix: 1-10 and S");
	CHECK(!econ_chip_good(ECON_GOOD_TIER - 1) && econ_chip_good(ECON_GOOD_TIER), "a good chip: tier %d up", ECON_GOOD_TIER);
	econ_plan = was;
	run = run_was;
}

/* Buying power, independent of the report's measured centres. In
 * particular the second act after the first rebuild ends on layer 25. */
static void test_zenny(void) {
	Run saved = run;
	run.mode = RUN_ENDLESS;
	uint32_t before = rng_state();
	CHECK(econ_payout(ECON_GREEN, 1, 0) == 50 && econ_payout(ECON_GREEN, 3, 8) == 250 &&
		econ_payout(ECON_BLUE, 2, 0) == 460 && econ_payout(ECON_GUARDIAN, 3, 0) == 300, "opening receipts");
	CHECK(econ_payout(ECON_GEM, 8, 0) == 2560, "a field gem at full value");
	CHECK(econ_payout(ECON_BLUE, 19, 0) == 1300 && econ_payout(ECON_BLUE, 20, 0) == 1300 &&
		econ_payout(ECON_BLUE, 58, 0) == 1625, "a rebuild keeps a find's value before growth resumes");
	CHECK(econ_tier_price(2, 19) == 2000 && econ_tier_price(2, 20) == 3000, "the first rebuild");
	CHECK(econ_retail(5, 2) == 5 && econ_retail(5, 3) == 7, "the shop rounds down in hundreds");
	CHECK(econ_price_act(456) == econ_price_act(457) && econ_tier_price(2, UINT16_MAX) == 25000,
		"keep the last complete price step when a gem would overflow");
	for (int depth = 1; depth <= UINT16_MAX; ++depth) {
		int price = econ_tier_price(ECON_GOOD_TIER, depth);
		int cash = econ_payout(ECON_REQUEST, depth, 0);
		int blue = econ_payout(ECON_BLUE, depth, 0);
		int gem = econ_payout(ECON_GEM, depth, 0);
		int guardian = econ_payout(ECON_GUARDIAN, depth, 0);
		CHECK(cash > 0 && cash <= price / 2 && cash <= UINT16_MAX, "cash request on layer %d", depth);
		CHECK(blue > 0 && blue <= UINT16_MAX && blue * 10 <= 7 * price, "blue on layer %d", depth);
		CHECK(gem > 0 && gem <= 0x3FFF && guardian > 0 && guardian <= 0x3FFF, "battle word on layer %d", depth);
		if (depth > CYCLE_LAYERS)
			CHECK(cash * 2 == price && blue * 2 == gem && guardian * 5 == price * 3, "stable ratios on layer %d", depth);
		CHECK(econ_payout(ECON_GREEN, depth, 8) <= price / 4, "green on layer %d", depth);
	}
	CHECK(before == rng_state(), "quoting cash never draws from the run");
	Job dare, search;
	jobs_dev(&dare, 7, 23, false, JOB_VOW, JOB_DONE);
	jobs_dev(&search, 7, 23, false, JOB_EXPLORE, JOB_DONE);
	CHECK(dare.pay_kind == PAY_HPMEMORY && dare.pay == 2, "below the cap, two HPMemory");
	run.depth = 26;
	run.threat = 3;
	jobs_at_hp_cap(&dare);
	CHECK(dare.pay_kind == PAY_ZENNY && dare.pay == 1500 && dare.pay == search.pay, "the cap pays the act's rate, even at threat 3");
	dare.pay = 8000;
	jobs_at_hp_cap(&dare);
	CHECK(dare.pay == 8000, "honour a saved cash promise");
	run = saved;
}

/* Requests at home (jobs.c, docs/world/home/jobs.md): the visit's three, a
 * kind each asker posts and none twice, the same at a CONTINUE; pay by
 * the act; each kind's course, and when one is due. */
static void test_jobs(void) {
	for (uint32_t seed = 1; seed <= 300; ++seed)
		for (int depth = 1; depth <= 19; depth += 3) {
			Job a[JOB_ASKERS], b[JOB_ASKERS];
			uint32_t before = rng_state();
			jobs_offers(seed, depth, a);
			CHECK(rng_state() == before, "jobs_offers keeps the game's random numbers as they were");
			jobs_offers(seed, depth, b);
			CHECK(!memcmp(a, b, sizeof a), "seed %u depth %d: the same offers twice", seed, depth);
			for (int k = 0; k < JOB_ASKERS; ++k) {
				CHECK(a[k].asker == k && jobs_asker(a[k].kind) == k, "seed %u: asker %d posts kind %d", seed, k, a[k].kind);
				for (int i = 0; i < k; ++i) CHECK(a[i].kind != a[k].kind, "seed %u depth %d: kind %d twice", seed, depth, a[k].kind);
				CHECK(a[k].state == 0 && a[k].act == jobs_act(depth), "an offer, for its act");
			}
			/* (no vow at a run's first visit: the act's ways unseen yet) */
			CHECK(depth > 1 || a[JOB_BOARD].kind == JOB_BRING, "seed %u: the run's first visit posts no vow", seed);
		}
	/* pay and terms by the act */
	Job j;
	memset(&j, 0, sizeof j);
	jobs_dev(&j, 7, 1, false, JOB_CLEAN, 0);
	CHECK(j.state == JOB_TAKEN && j.need == 2 && j.pay_kind == PAY_ZENNY && j.pay == 500, "act 1's clean wins: 2 for 500 Zenny (%d, %u)", j.need, j.pay);
	jobs_dev(&j, 7, 7, false, JOB_CLEAN, 0);
	CHECK(j.need == 3 && j.pay == 1000, "act 3's: 3 for 1000 Zenny (%d, %u)", j.need, j.pay);
	jobs_dev(&j, 7, 1, false, JOB_QUICK, 0);
	CHECK(j.pay_kind == PAY_BUGFRAGS && j.pay == 5 && j.need == 3, "act 1's quick wins: 3 for 5 BugFrags");
	jobs_dev(&j, 7, 1, false, JOB_VOW, 0);
	CHECK(j.pay_kind == PAY_HPMEMORY && j.pay == 2, "a vow: two HPMemory");
	CHECK(jobs_vow_holds(&j, 1) && jobs_vow_holds(&j, 3) && !jobs_vow_holds(&j, 4), "a vow holds through its act, not past it");
	/* their course */
	jobs_dev(&j, 7, 1, false, JOB_CLEAN, 0);
	CHECK(!jobs_battle(&j, true, 10, 100, 0, -1) && j.got == 0, "a win that cost HP is no clean win");
	CHECK(!jobs_battle(&j, false, 0, 100, 0, -1) && j.got == 0, "a battle left is none");
	CHECK(!jobs_battle(&j, true, 0, 900, 0, -1) && j.got == 1, "a clean win counts, however long");
	CHECK(jobs_battle(&j, true, 0, 900, 0, -1) && j.state == JOB_DONE, "the second: done");
	CHECK(!jobs_battle(&j, true, 0, 900, 0, -1) && j.got == 2, "done, it counts no more");
	jobs_dev(&j, 7, 1, false, JOB_QUICK, 0);
	CHECK(!jobs_battle(&j, true, 50, JOB_QUICK_FRAMES + 1, 0, -1) && j.got == 0, "a win past ten seconds is no quick win");
	jobs_battle(&j, true, 50, JOB_QUICK_FRAMES, 0, -1);
	CHECK(j.got == 1, "ten seconds to the frame counts");
	jobs_dev(&j, 7, 1, false, JOB_EXPLORE, 0);
	CHECK(!jobs_layer_left(&j, 2, 2) && j.state == JOB_TAKEN, "a layer of two Mystery Data is too few");
	CHECK(!jobs_layer_left(&j, 4, 3) && j.state == JOB_TAKEN, "one left unopened");
	CHECK(jobs_layer_left(&j, 4, 4) && j.state == JOB_DONE, "every one of four opened: done");
	jobs_dev(&j, 7, 1, false, JOB_VOW, 0);
	CHECK(jobs_heal(&j) && j.state == JOB_FAILED && !jobs_guardian(&j, 90, 100, 600), "a patch breaks the vow, and the guardian's fall then pays nothing");
	CHECK(!jobs_vow_holds(&j, 1), "a broken vow holds no more");
	jobs_dev(&j, 7, 1, false, JOB_VOW, 0);
	CHECK(jobs_guardian(&j, 90, 100, 600) && j.state == JOB_DONE && !jobs_heal(&j), "the guardian fallen first: done, and a patch after costs nothing");
	/* due at the visit after its act, not before */
	jobs_dev(&j, 7, 1, false, JOB_EXPLORE, 0);
	CHECK(!jobs_due(&j, 1) && !jobs_due(&j, 3) && jobs_due(&j, 4), "taken before layer 1: due before layer 4");
	jobs_dev(&j, 7, 4, true, JOB_EXPLORE, JOB_DONE);
	CHECK(j.act == jobs_act(1) && jobs_due(&j, 4) && j.state == JOB_DONE, "--dev at home: one from the act just played, done");
}

static void test_new_jobs(void) {
	for (unsigned seed = 1; seed <= 300; ++seed) {
		for (int cycle = 0; cycle < 3; ++cycle) {
			unsigned offered = 0;
			int chips = 0;
			for (int position = 1; position <= CYCLE_LAYERS; position += 3) {
				Job hand[JOB_ASKERS];
				jobs_offers(seed, position + cycle * CYCLE_LAYERS, hand);
				for (int i = 0; i < JOB_ASKERS; ++i) {
					const Job *j = &hand[i];
					CHECK(!(offered & (1u << j->kind)), "seed %u repeats a post", seed);
					offered |= 1u << j->kind;
					if (j->pay_kind == PAY_CHIP) {
						++chips;
						CHECK(j->pay && j->code <= 26, "chip and code on post %d", j->kind);
					}
				}
				CHECK(hand[JOB_BOARD].pay_kind == PAY_HPMEMORY || hand[JOB_BOARD].pay_kind == PAY_CHIP, "a special prize every visit");
				if (position != CYCLE_LAYERS) continue;
				int club = hand[JOB_CLUB].kind, lab = hand[JOB_LAB].kind;
				CHECK(club == JOB_FLASH || club == JOB_LOCK || club == JOB_RALLY, "a single victory can settle the Nest club challenge");
				CHECK(lab == JOB_FIELD || lab == JOB_QUIET, "the Nest lab post takes one layer");
			}
			CHECK(chips == 11 && offered == (1u << JOB_KINDS) - 2, "seed %u cycle %d offers all jobs", seed, cycle);
		}
	}
	Job j;
	jobs_dev(&j, 1, 4, false, JOB_RANK, 0);
	CHECK(!jobs_battle(&j, true, 0, 100, 8, -1) && !j.got, "a rank 8 falls short");
	CHECK(!jobs_battle(&j, true, 10, 100, 9, -1) && jobs_battle(&j, true, 0, 100, 11, -1), "rank 9 then S");
	jobs_dev(&j, 1, 4, false, JOB_STREAK, 0);
	jobs_battle(&j, true, 0, 500, 7, -1);
	CHECK(!jobs_battle(&j, true, 1, 500, 7, -1) && !j.got, "taking damage interrupts the streak");
	CHECK(!jobs_battle(&j, true, 0, 500, 7, -1) && jobs_battle(&j, true, 0, 500, 7, -1), "two clean wins together");
	jobs_dev(&j, 1, 4, false, JOB_FLASH, 0);
	CHECK(!jobs_battle(&j, true, 1, 300, 11, -1) && !jobs_battle(&j, true, 0, 301, 11, -1), "speed and HP both matter");
	CHECK(jobs_battle(&j, true, 0, 300, 9, -1), "five seconds exactly");
	jobs_dev(&j, 1, 4, false, JOB_DRY, 0);
	jobs_recovery(&j);
	CHECK(j.state == JOB_FAILED && !jobs_guardian(&j, 100, 100, 900), "a Recovery chip ends the job");
	jobs_dev(&j, 1, 4, false, JOB_DRY, 0);
	CHECK(jobs_guardian(&j, 10, 100, 900) && j.state == JOB_DONE, "no Recovery used");
	for (int t = 0; t <= 1801; t += t ? 1 : 1800) {
		jobs_dev(&j, 1, 4, false, JOB_RACE, 0);
		CHECK(jobs_guardian(&j, 10, 100, t) && (j.state == JOB_DONE) == (t == 1800), "guardian timer %d", t);
	}
	for (int hp = 50; hp <= 51; ++hp) {
		jobs_dev(&j, 1, 4, false, JOB_RESERVE, 0);
		CHECK(jobs_guardian(&j, hp, 100, 90) && (j.state == JOB_DONE) == (hp > 50), "strictly over half HP");
	}
	jobs_dev(&j, 1, 4, false, JOB_FIELD, 0);
	jobs_battle(&j, true, 0, 900, 0, -1);
	CHECK(!jobs_layer_left(&j, 3, 1) && !jobs_layer_left(&j, 3, 2), "clean win and two finds must share a layer");
	jobs_battle(&j, true, 0, 900, 0, -1);
	CHECK(jobs_layer_left(&j, 3, 2), "both conditions together");
	jobs_dev(&j, 1, 4, false, JOB_PICK, 0);
	CHECK(!jobs_layer_left(&j, 3, 2) && !j.got && !jobs_layer_left(&j, 3, 1) && jobs_layer_left(&j, 3, 1), "one apiece");
	jobs_dev(&j, 1, 4, false, JOB_PAIR, 0);
	CHECK(!jobs_layer_left(&j, 3, 1) && !j.got && !jobs_layer_left(&j, 3, 3) && jobs_layer_left(&j, 3, 2), "two or more apiece");
	jobs_dev(&j, 1, 7, false, JOB_SURVEY, 0);
	CHECK(!jobs_layer_left(&j, 4, 4) && jobs_layer_left(&j, 4, 3) && j.got == 5, "survey adds finds up to its target");
	jobs_dev(&j, 1, 4, false, JOB_LOCK, 0);
	CHECK(!jobs_battle(&j, true, 0, 0, 0, -1) && !jobs_battle(&j, true, 0, 0, 0, 4), "unknown or too many panels");
	CHECK(!jobs_battle(&j, false, 0, 0, 0, 2) && jobs_battle(&j, true, 0, 0, 0, 3) && j.pay == 163, "box them in for AreaGrab");
	jobs_dev(&j, 1, 4, false, JOB_RALLY, 0);
	CHECK(!jobs_battle(&j, true, 0, 0, 0, 9) && jobs_battle(&j, true, -1, 0, 0, 9) && j.pay == 161, "finish ahead for Recov300");
	jobs_dev(&j, 1, 4, false, JOB_QUIET, 0);
	for (int i = 0; i < 2; ++i) {
		jobs_battle(&j, true, 5, 0, 0, 9);
		CHECK(!jobs_layer_left(&j, i, i) && !jobs_layer_left(&j, 1, 0), "need sealed data and a win on the same layer");
	}
	jobs_battle(&j, true, 5, 0, 0, 9);
	CHECK(jobs_layer_left(&j, 3, 0), "all left sealed");
	jobs_dev(&j, 1, 4, false, JOB_SOLO, 0);
	jobs_combo(&j, false, true);
	CHECK(j.state == JOB_FAILED && !jobs_guardian(&j, 80, 100, 0), "a Navi chip breaks the bet");
	jobs_dev(&j, 1, 4, false, JOB_SOLO, 0);
	jobs_combo(&j, true, false);
	CHECK(jobs_guardian(&j, 80, 100, 0) && j.state == JOB_DONE && j.pay == 8, "solo allows an Advance");
	for (int hp = 0; hp <= 26; hp += hp ? 1 : 25) {
		jobs_dev(&j, 1, 4, false, JOB_EDGE, 0);
		CHECK(jobs_guardian(&j, hp, 100, 0) && (j.state == JOB_DONE) == (hp == 25), "one quarter and alive");
	}
	jobs_dev(&j, 1, 4, false, JOB_LINK, 0);
	jobs_combo(&j, false, true);
	CHECK(j.got == 1 && j.state == JOB_TAKEN, "one Navi left");
	jobs_combo(&j, false, true);
	CHECK(j.state == JOB_DONE, "two Navi chips");
	jobs_dev(&j, 1, 4, false, JOB_LINK, 0);
	jobs_combo(&j, true, false);
	CHECK(j.state == JOB_DONE, "one Program Advance instead");
}

/* ---- the anonymous statistics (issue #104): the answer, the events'
 * payloads, the queue's cap and the tries, none of it sent ---- */

static char stats_sent[16][ANALYTICS_PAYLOAD];
static int stats_posts, stats_drops;
static bool stats_system = true;

static bool stats_post(const char *json) {
	if (stats_posts < 16) snprintf(stats_sent[stats_posts], sizeof stats_sent[0], "%s", json);
	++stats_posts;
	return true;
}
static void stats_drop(void) { ++stats_drops; }
static bool stats_ready(void) { return stats_system; }

/* The settings file's statistics line, "" for none */
static void stats_line(const char *path, char *out, size_t n) {
	char line[256];
	out[0] = 0;
	FILE *f = fopen(path, "r");
	if (!f) return;
	while (fgets(line, sizeof line, f))
		if (!strncmp(line, "statistics", 10)) { snprintf(out, n, "%s", line); break; }
	fclose(f);
}

static void stats_begin(const char *settings, bool plain, const char *version) {
	AnalyticsStart s = { "linux", version, 1280, 960, settings, plain, stats_ready, stats_post, stats_drop, NULL };
	stats_posts = stats_drops = 0;
	analytics_begin(&s);
}

static void test_analytics(void) {
	/* the queue: eight wait at most, the ninth is dropped, first in first out */
	static AnalyticsQueue q;
	char body[ANALYTICS_PAYLOAD], name[16];
	for (int i = 0; i < ANALYTICS_QUEUE; ++i) {
		snprintf(name, sizeof name, "e%d", i);
		CHECK(analytics_queue_put(&q, name), "statistics: payload %d queued", i);
	}
	CHECK(!analytics_queue_put(&q, "e8"), "statistics: a ninth payload is dropped, not queued");
	CHECK(analytics_queue_take(&q, body, sizeof body) && !strcmp(body, "e0"), "statistics: the first queued goes first (%s)", body);
	CHECK(analytics_queue_put(&q, "e8"), "statistics: room again once one is taken");
	analytics_queue_clear(&q);
	CHECK(!analytics_queue_take(&q, body, sizeof body), "statistics: a cleared queue holds nothing");
	char big[ANALYTICS_PAYLOAD + 8];
	memset(big, 'x', sizeof big - 1);
	big[sizeof big - 1] = 0;
	CHECK(!analytics_queue_put(&q, big), "statistics: a payload past its size is never queued");
	/* each tried once; three failures in a row and nothing more */
	AnalyticsTries t = { 0, false };
	CHECK(analytics_tried(&t, false) && analytics_tried(&t, true) && analytics_tried(&t, false) && analytics_tried(&t, false),
		"statistics: a success between failures starts their count again");
	CHECK(!analytics_tried(&t, false) && t.gave_up, "statistics: the third failure in a row gives up");
	CHECK(!analytics_tried(&t, true), "statistics: given up, even a success sends nothing more");
	/* the User-Agent: with the version in it, as up to 0.29.2, Umami counted
	 * a player again after each update; without the parentheses it drops
	 * the request as a tool's */
	char agent[160];
	analytics_agent(agent, sizeof agent, "X11; Linux x86_64");
	CHECK(!strcmp(agent, "Mozilla/5.0 (X11; Linux x86_64) CyberworldEndless"), "statistics: the User-Agent is the system's, no version in it (%s)", agent);

	char base[64], settings[128], line[128];
	snprintf(base, sizeof base, "build/host/test-stats-%d", (int)getpid());
	mkdir(base, 0755);
	snprintf(settings, sizeof settings, "%s/settings.ini", base);
	FILE *f = fopen(settings, "w");
	if (f) { fputs("# settings\nsmooth_motion = off\n", f); fclose(f); }
	/* a player's first start: asked, nothing sent before the answer */
	memset(&run, 0, sizeof run);
	run.seed = 77;
	run.depth = 7;
	run.biome = BIOME_SKY;
	run.mode = RUN_SHORT;
	run.threat = 2;
	run.folder = FOLDER_BLADE;
	run.cross = 1;
	run.helpers = HELP_HEALS | HELP_GENTLE;
	profile.runs = 4;
	profile.played_run = 77;
	profile.played_frames = 3600 * 42 + 100;
	stats_begin(settings, true, "0.10.0");
	CHECK(analytics_here() && analytics_unasked(), "statistics: a player's first start asks");
	analytics_run_start();
	analytics_guardian(1, ANALYTICS_WON, 50, 200, 3000);
	analytics_run_end(false, "HeatMan", NULL);
	CHECK(stats_posts == 0, "statistics: nothing is sent before the answer (%d sent)", stats_posts);
	/* yes: kept in settings.ini beside what was there, the start's view sent */
	analytics_answer(true);
	stats_line(settings, line, sizeof line);
	CHECK(!strcmp(line, "statistics = on\n"), "statistics: a yes is settings.ini's \"statistics = on\" (%s)", line);
	f = fopen(settings, "r");
	char all[2048] = "";
	size_t got = f ? fread(all, 1, sizeof all - 1, f) : 0;
	if (f) fclose(f);
	all[got] = 0;
	CHECK(strstr(all, "smooth_motion = off") && strstr(all, "# statistics:"), "statistics: settings.ini keeps its lines, and says what the new one is");
	CHECK(stats_posts == 1 && !strstr(stats_sent[0], "\"name\"") && strstr(stats_sent[0], "\"url\":\"/linux\"") &&
		strstr(stats_sent[0], "\"title\":\"Cyberworld Endless 0.10.0\"") && strstr(stats_sent[0], "\"screen\":\"1280x960\"") &&
		strstr(stats_sent[0], "\"website\":\"" GAME_UMAMI_WEBSITE "\"") && strstr(stats_sent[0], "\"hostname\":\"" GAME_UMAMI_HOSTNAME "\"") &&
		!strncmp(stats_sent[0], "{\"type\":\"event\",\"payload\":{", 27),
		"statistics: a yes sends the start's view, Umami's tracker's own payload (%s)", stats_sent[0]);
	analytics_answer(true);
	CHECK(stats_posts == 1, "statistics: the start's view once a session");
	/* the events, as the run tells them */
	analytics_run_start();
	CHECK(stats_posts == 2 && strstr(stats_sent[1], "\"name\":\"run-start\",\"data\":{\"net\":\"short\",\"folder\":\"Blade\"") &&
		strstr(stats_sent[1], "\"threat\":2") && strstr(stats_sent[1], "\"helpers\":\"Heals, Gentle\"") && strstr(stats_sent[1], "\"bn5\":false") &&
		strstr(stats_sent[1], "\"runs\":4") && strstr(stats_sent[1], "\"cross\":\"") && !strstr(stats_sent[1], "\"cross\":\"none\""),
		"statistics: run-start names the setup (%s)", stats_sent[1]);
	analytics_guardian(1, ANALYTICS_WON, 50, 200, 3000);
	/* (the meetings the rivals' record holds, this one counted as he stepped up) */
	char attempt[32];
	snprintf(attempt, sizeof attempt, "\"attempt\":%d}", rival(1)->met > 0 ? rival(1)->met : 1);
	CHECK(stats_posts == 3 && strstr(stats_sent[2], "\"name\":\"guardian\",\"data\":{\"guardian\":\"HeatMan\",\"result\":\"won\",\"layer\":7") &&
		strstr(stats_sent[2], "\"hp\":25") && strstr(stats_sent[2], "\"seconds\":50") && strstr(stats_sent[2], attempt),
		"statistics: guardian names the battle's end (%s)", stats_sent[2]);
	analytics_guardian(1, ANALYTICS_LOST, 0, 200, 0);
	CHECK(stats_posts == 4 && strstr(stats_sent[3], "\"result\":\"lost\"") && !strstr(stats_sent[3], "\"hp\"") && !strstr(stats_sent[3], "\"seconds\""),
		"statistics: a guardian's win over MegaMan, no HP or time (%s)", stats_sent[3]);
	/* (the economy's counts, the run's and its first act's) */
	AnalyticsEconomy econ = { .seed = run.seed };
	analytics_count_chip(&econ, true, true);
	analytics_count_chip(&econ, false, false);
	analytics_count_md(&econ, true);
	analytics_count_zenny(&econ, 500, true);
	analytics_count_zenny(&econ, 1200, false);
	analytics_count_zenny(&econ, -5, false);
	analytics_run_end(false, "HeatMan", &econ);
	CHECK(strstr(stats_sent[4], "\"chips\":2,\"good\":1,\"md\":1,\"zenny\":1700,\"chips1\":1,\"good1\":1,\"md1\":1,\"zenny1\":500,\"data\":"),
		"statistics: run-end counts the run's economy, its first act's beside it (%s)", stats_sent[4]);
	CHECK(stats_posts == 5 && strstr(stats_sent[4], "\"name\":\"run-end\",\"data\":{\"won\":false,\"layer\":7,\"area\":\"") &&
		strstr(stats_sent[4], "\"by\":\"HeatMan\"") && strstr(stats_sent[4], "\"minutes\":42") && strstr(stats_sent[4], "\"net\":\"short\""),
		"statistics: run-end names how far, by whom and how long (%s)", stats_sent[4]);
	analytics_run_end(true, NULL, NULL);
	CHECK(stats_posts == 6 && strstr(stats_sent[5], "\"won\":true") && !strstr(stats_sent[5], "\"by\""), "statistics: a won run names no one (%s)", stats_sent[5]);
	/* (what the run chose, an event of its own beside run-end) */
	for (int c = 0; c < CHOICES; ++c) analytics_count_choice(&econ, c);
	analytics_count_choice(&econ, CHOICE_JOB);
	analytics_count_choice(&econ, CHOICES);   /* (none such: nothing counted) */
	econ.map_frames = 60 * 754;
	econ.battle_frames = 60 * 321 + 59;
	analytics_run_choices(false, 3, &econ);
	CHECK(stats_posts == 7 && strstr(stats_sent[6], "\"name\":\"run-choices\",\"data\":{\"won\":false,\"layer\":7,\"net\":\"short\",\"threat\":2,\"trips\":3,"
		"\"jobs\":2,\"kept\":1,\"vows\":1,\"orders\":1,\"skips\":1,\"undernet\":1,\"dark\":1,\"duels\":1,\"duelswon\":1,\"netbattles\":1,"
		"\"netbattleswon\":1,\"edits\":1,\"battlers\":1,\"fighton\":1,\"cashed\":1,\"labs\":1,\"tourneysasked\":1,\"tourneys\":1,"
		"\"forks\":1,\"glitch\":1,\"tourneyswon\":1,\"mapseconds\":754,\"battleseconds\":321}"),
		"statistics: run-choices counts what the run chose, the seconds on the map and in battle (%s)", stats_sent[6]);
	analytics_run_choices(true, 0, NULL);
	CHECK(stats_posts == 7, "statistics: no counts, no run-choices");
	/* (an act's random battles: the area's own and a group's apart; none fought, none sent) */
	AnalyticsAct fought = { .act = 8, .whole = 1, .beats = 3, .templates = 1 << 3 | 1 << 11, .signature = 43, .home = 0,
		.own = { 4, 3, 1, 21, 90 }, .group = { 2, 1, 0, 6, 110 } };
	analytics_act(&fought, true);
	CHECK(stats_posts == 8 && strstr(stats_sent[7], "\"name\":\"act-battles\",\"data\":{\"act\":2,\"cycle\":2,\"cleared\":true,\"whole\":true,\"net\":\"short\","
		"\"threat\":2,\"own\":4,\"ownwon\":3,\"ownleft\":1,\"ownhp\":22,\"ownbust\":70,\"groups\":2,\"groupswon\":1,\"groupsleft\":0,\"groupshp\":55,"
		"\"groupsbust\":60,\"signature\":43,\"home\":false,\"beats\":3,\"templates\":2056}"),
		"statistics: act-battles counts an act's own battles and its groups' apart (%s)", stats_sent[7]);
	AnalyticsAct plain = { .act = 0, .own = { 2, 2, 0, 0, 30 } };
	analytics_act(&plain, false);
	CHECK(stats_posts == 9 && strstr(stats_sent[8], "\"act\":1,\"cycle\":1,\"cleared\":false,\"whole\":false,") &&
		strstr(stats_sent[8], "\"own\":2,\"ownwon\":2,\"ownleft\":0,\"ownhp\":15,\"ownbust\":0,\"groups\":0}"),
		"statistics: ... with no group fought, no arc's fields (%s)", stats_sent[8]);
	AnalyticsAct none = { .act = 3 }, unset = { .act = -1, .own = { 1, 1, 0, 0, 0 } };
	analytics_act(&none, true);
	analytics_act(&unset, true);
	CHECK(stats_posts == 9, "statistics: an act with no battle fought, or none begun, sends nothing");
	for (int i = 0; i < 9; ++i) CHECK(strlen(stats_sent[i]) < ANALYTICS_PAYLOAD - 200, "statistics: payload %d well within its size", i);
	/* no: kept, what waits dropped, nothing more sent */
	analytics_answer(false);
	stats_line(settings, line, sizeof line);
	CHECK(!strcmp(line, "statistics = off\n") && stats_drops == 1, "statistics: a no is kept (%s) and drops what waits", line);
	analytics_run_start();
	CHECK(stats_posts == 9, "statistics: after a no, nothing is sent");
	/* the next start reads the answer: off asks nothing; on sends its view */
	stats_begin(settings, true, "0.10.0");
	CHECK(analytics_here() && !analytics_unasked() && analytics_consent() == ANALYTICS_OFF && stats_posts == 0, "statistics: a no is remembered");
	analytics_answer(true);
	stats_begin(settings, true, "1.0\"x\\");
	CHECK(analytics_consent() == ANALYTICS_ON && stats_posts == 1 && strstr(stats_sent[0], "\"title\":\"Cyberworld Endless 1.0\\\"x\\\\\""),
		"statistics: a yes is remembered, its start's view sent, its strings escaped (%s)", stats_sent[0]);
	/* where the system cannot send, or no player started it, nothing asks */
	stats_system = false;
	stats_begin(settings, true, "0.10.0");
	CHECK(!analytics_here() && !analytics_unasked() && stats_posts == 0, "statistics: a system that cannot send never asks");
	stats_system = true;
	stats_begin(settings, false, "0.10.0");
	analytics_run_start();
	CHECK(!analytics_here() && stats_posts == 0, "statistics: a test's or a developer's start neither asks nor sends");
	/* a test's switches: asked as a player is, nothing sent but to its own address */
	CHECK(analytics_dev("statistics=ask") && !analytics_dev("speed=2"), "statistics: --dev statistics= is the statistics'");
	stats_begin(settings, false, "0.10.0");
	CHECK(analytics_unasked(), "statistics: --dev statistics=ask asks");
	analytics_answer(true);
	analytics_run_start();
	CHECK(stats_posts == 0 && !strcmp(analytics_url(), GAME_UMAMI_SEND), "statistics: a test's yes sends nothing to Umami");
	CHECK(analytics_dev("statsurl=http://127.0.0.1:9/api/send") && analytics_dev("statistics=on"), "statistics: --dev statsurl=");
	stats_begin(settings, false, "0.10.0");
	analytics_run_start();
	CHECK(stats_posts == 2 && strstr(stats_sent[1], "\"run-start\"") && !strcmp(analytics_url(), "http://127.0.0.1:9/api/send"),
		"statistics: statsurl's address takes a test's payloads (%d)", stats_posts);
	/* the developer's check: one event of its own, whatever the answer */
	CHECK(analytics_dev("statscheck") && analytics_dev("statistics=off") && analytics_checking(), "statistics: --dev statscheck");
	stats_begin(settings, false, "0.10.0");
	analytics_run_start();
	CHECK(stats_posts == 1 && strstr(stats_sent[0], "\"url\":\"/dev-check\"") && strstr(stats_sent[0], "\"name\":\"game-dev-check\"") &&
		strstr(stats_sent[0], "\"platform\":\"linux\""), "statistics: statscheck sends its one event, and no other (%s)", stats_sent[0]);
	remove(settings);
	rmdir(base);
}

/* Online play's statistics (issue #156, analytics_online.h): each event's
 * shape, each visit's end its own word, nothing sent without the yes, and
 * nothing in any of them but the keys named here: no name, identity,
 * address or anything typed can go, as none is taken */
static bool stats_keys_only(const char *json, const char *const *keys, int n) {
	const char *d = strstr(json, "\"data\":{");
	if (!d) return false;
	for (const char *k = strchr(d + 7, '"'); k; ) {
		const char *end = strchr(k + 1, '"');
		if (!end || end[1] != ':') return false;
		bool known = false;
		for (int i = 0; i < n; ++i)
			if ((size_t)(end - k - 1) == strlen(keys[i]) && !strncmp(k + 1, keys[i], (size_t)(end - k - 1))) known = true;
		if (!known) return false;
		/* (the next key: past this member's value, a string's quotes skipped) */
		const char *v = end + 2;
		if (*v == '"') v = strchr(v + 1, '"') + 1;
		v += strcspn(v, ",}");
		if (*v == '}') break;
		k = strchr(v, '"');
	}
	return true;
}

static void test_analytics_online(void) {
	static const char *const allowed[] = { "system", "pass", "ended", "minutes", "official", "result", "side", "delay", "window",
		"rollbacks", "deepest", "stalls", "worst_tick_ms", "lent", "udp", "seconds", "board", "layer", "act", "won",
		"layers", "shared", "most", "crew", "parties", "party" };
	const int nallowed = (int)(sizeof allowed / sizeof *allowed);
	char base[64], settings[128];
	snprintf(base, sizeof base, "build/host/test-online-stats-%d", (int)getpid());
	mkdir(base, 0755);
	snprintf(settings, sizeof settings, "%s/settings.ini", base);
	/* a test's yes, sending to its own address (statsurl from test_analytics) */
	CHECK(analytics_dev("statistics=on") && analytics_dev("statsurl=http://127.0.0.1:9/api/send"), "online statistics: a test's yes");
	stats_begin(settings, false, "0.11.0");
	stats_posts = 0;
	analytics_visit(VISIT_END_LEFT, 754, true);
	CHECK(stats_posts == 1 && strstr(stats_sent[0], "\"url\":\"/linux\"") &&
		strstr(stats_sent[0], "\"name\":\"online-visit\",\"data\":{\"system\":\"linux\",\"ended\":\"left\",\"minutes\":13,\"official\":true}"),
		"online statistics: online-visit names the system, the end, the minutes and the official server (%s)", stats_sent[0]);
	analytics_visit(VISIT_END_UNREACHABLE, -1, false);
	CHECK(stats_posts == 2 && strstr(stats_sent[1], "\"ended\":\"no answer\",\"official\":false}") &&
		!strstr(stats_sent[1], "\"minutes\""), "online statistics: a visit that never got to the Square, no minutes (%s)", stats_sent[1]);
	/* every end its own word; a game closed in the Square "closed" */
	char ends[VISIT_END_MOVED + 1][48];
	for (int e = 0; e <= VISIT_END_MOVED; ++e) {
		stats_posts = 0;
		analytics_visit(e, 60, false);
		const char *w = strstr(stats_sent[0], "\"ended\":\"");
		snprintf(ends[e], sizeof ends[e], "%.*s", w ? (int)strcspn(w + 9, "\"") : 0, w ? w + 9 : "");
		CHECK(stats_posts == 1 && ends[e][0], "online statistics: the visit's end %d has a word", e);
		for (int o = 0; o < e; ++o) CHECK(strcmp(ends[e], ends[o]), "online statistics: ends %d and %d both say \"%s\"", e, o, ends[e]);
	}
	CHECK(!strcmp(ends[VISIT_END_NONE], "closed") && !strcmp(ends[VISIT_END_VERSION], "another version") &&
		!strcmp(ends[VISIT_END_ROM], "another ROM") && !strcmp(ends[VISIT_END_FULL], "full") && !strcmp(ends[VISIT_END_BARRED], "barred") &&
		!strcmp(ends[VISIT_END_REMOVED], "removed") && !strcmp(ends[VISIT_END_LOST], "lost"), "online statistics: the ends' words");
	/* a NetBattle's end and its network's numbers */
	stats_posts = 0;
	AnalyticsBattle b = { ANALYTICS_BATTLE_WON, 1, 4, 3, 39, 2, 5, 7.6, 1731, 2, 97 };
	analytics_netbattle(&b);
	CHECK(stats_posts == 1 && strstr(stats_sent[0], "\"name\":\"netbattle\",\"data\":{\"system\":\"linux\",\"result\":\"won\",\"side\":1,"
		"\"delay\":4,\"window\":3,\"rollbacks\":39,\"deepest\":2,\"stalls\":5,\"worst_tick_ms\":8,\"lent\":2,\"udp\":97,\"seconds\":29}"),
		"online statistics: netbattle names the end, the delay, the window, the rollbacks, the worst tick, the stalls, the delay lent and the datagrams' share (%s)", stats_sent[0]);
	static const char *const results[] = { "won", "lost", "over", "disconnected", "apart", "stopped", "left" };
	for (int h = ANALYTICS_BATTLE_WON; h <= ANALYTICS_BATTLE_LEFT; ++h) {
		char want[32];
		b = (AnalyticsBattle){ h, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0 };
		analytics_netbattle(&b);
		snprintf(want, sizeof want, "\"result\":\"%s\"", results[h]);
		CHECK(strstr(stats_sent[stats_posts - 1], want) && !strstr(stats_sent[stats_posts - 1], "\"seconds\""),
			"online statistics: a NetBattle %s (%s)", results[h], stats_sent[stats_posts - 1]);
	}
	/* a trade, a battle watched, a dive posted */
	stats_posts = 0;
	analytics_trade(true);
	analytics_watch(ANALYTICS_WATCH_LEFT, 42);
	analytics_watch(ANALYTICS_WATCH_SLOW, 3);
	analytics_dive_post(17, 3, false);
	analytics_dive_together(9, 4, 3, 2, 1, 3);
	CHECK(stats_posts == 5 && strstr(stats_sent[4], "\"name\":\"deepnet-together\",\"data\":{\"layers\":9,\"shared\":4,\"most\":3,\"crew\":2,\"parties\":1,\"party\":3}"),
		"online statistics: deepnet-together (%s)", stats_sent[4]);
	CHECK(stats_posts == 5 && strstr(stats_sent[0], "\"name\":\"online-trade\",\"data\":{\"board\":true}") &&
		strstr(stats_sent[1], "\"name\":\"online-watch\",\"data\":{\"ended\":\"left\",\"seconds\":42}") &&
		strstr(stats_sent[2], "\"ended\":\"too slow\"") &&
		strstr(stats_sent[3], "\"name\":\"deepnet-post\",\"data\":{\"layer\":17,\"act\":3,\"won\":false}"),
		"online statistics: online-trade, online-watch and deepnet-post (%s %s %s)", stats_sent[0], stats_sent[1], stats_sent[3]);
	/* nothing but the keys named, every payload within its size */
	analytics_visit(VISIT_END_LEFT, 60, true);
	b = (AnalyticsBattle){ ANALYTICS_BATTLE_APART, 0, 30, 16, 1 << 30, 1 << 30, 1 << 30, 1e9, 1 << 30, 5, 100 };
	analytics_netbattle(&b);
	for (int i = 0; i < stats_posts; ++i) {
		CHECK(stats_keys_only(stats_sent[i], allowed, nallowed), "online statistics: payload %d holds only the keys named (%s)", i, stats_sent[i]);
		CHECK(!strstr(stats_sent[i], "wss://") && !strstr(stats_sent[i], "identity") && strlen(stats_sent[i]) < ANALYTICS_PAYLOAD - 200,
			"online statistics: payload %d names no address or identity, well within its size", i);
	}
	/* a no: nothing sent */
	CHECK(analytics_dev("statistics=off"), "online statistics: a test's no");
	stats_begin(settings, false, "0.11.0");
	stats_posts = 0;
	analytics_visit(VISIT_END_LEFT, 60, true);
	analytics_netbattle(&b);
	analytics_trade(false);
	analytics_watch(ANALYTICS_WATCH_END, 60);
	analytics_dive_post(1, 1, false);
	CHECK(stats_posts == 0, "online statistics: after a no, nothing is sent (%d)", stats_posts);
	remove(settings);
	rmdir(base);
}

static void test_visitors(void) {
	CHECK(visitor_role(0, 0, 4) == VISITOR_BACK && visitor_role(0, 1, 3) == VISITOR_BACK && visitor_role(1, 1, 2) == VISITOR_FREE &&
		visitor_role(3, 0, 1) == VISITOR_FRONT && visitor_role(2, 1, 1) == VISITOR_FREE && visitor_role(0, 0, 0) == VISITOR_FREE,
		"visitors: a family's role by its placements");
	/* (the telegraph, the owner's call 5: BN4's families the older Net's as
	 * BN5's, so either in a battle of BN6's has the same words and the
	 * same once; BN6's in BN5's are ours; BN4's in BN5's of no other net) */
	CHECK(visitor_telegraph(VISIT_BN6, VISIT_BN5) == VISITOR_OLDER_NETS && visitor_telegraph(VISIT_BN6, VISIT_BN4) == VISITOR_OLDER_NETS,
		"visitors: BN5's and BN4's in a battle of BN6's both the older Net's");
	CHECK(visitor_telegraph(VISIT_BN5, VISIT_BN6) == VISITOR_OURS, "visitors: BN6's in a battle of BN5's ours");
	CHECK(visitor_telegraph(VISIT_BN5, VISIT_BN4) == VISITOR_UNSAID && visitor_telegraph(VISIT_BN6, VISIT_BN6) == VISITOR_UNSAID &&
		visitor_telegraph(VISIT_BN5, VISIT_BN5) == VISITOR_UNSAID, "visitors: none said of the older Net's in its own battle, nor a net's in its own");
}

static void test_pad_art(void) {
	/* where a playtester stood on a pad as drawn and nothing warped
	 * (session 75): the pink pad's left rim, 28 units short of its ring's
	 * middle in x and 12 past it in y; a layer's exit pad's, 34 and 11 */
	PadArt pink = { 0, 0, 31, 21 }, ring = { 0, 0, PAD_RING_ACROSS, PAD_RING_DOWN };
	CHECK(pad_art_on(&pink, -28, 12, 0), "the pink pad's left rim is on it");
	CHECK(pad_art_on(&ring, -34, 11, 0), "an exit pad's left rim is on it");
	CHECK(pad_art_on(&ring, 0, 0, 0) && pad_art_on(&ring, -14, -14, 0) && pad_art_on(&ring, 10, -10, 0), "an exit pad's middle and edges are on it");
	/* off it: a panel past its sides (on the screen), behind it, far in front */
	CHECK(!pad_art_on(&ring, -24, -24, 0) && !pad_art_on(&ring, 24, 24, 0), "a panel past its sides is off it");
	CHECK(!pad_art_on(&ring, 22, -22, 0), "behind it is off it");
	CHECK(!pad_art_on(&ring, -36, 36, 0), "far in front of it is off it");
	CHECK(!pad_art_on(&ring, -18, -18, 0) && pad_art_on(&ring, -18, -18, 4), "a reach takes in more");
}

/* A dark layer's board (docs/game/liberation/building/stage-1.md and The quality bar):
 * the same from its seed, its kinds where BN5's rules put them (the
 * Darkloid's 3x3 whole, a ring of dark round each DarkHole with its
 * guardian, the start clean, no guardian within three of it nor reaching
 * it), the act's rules of the staircase, the sealed region never needed
 * and its route behind its barrier alone; and the planner's measures over
 * the acts, which the board keeps or is rejected for. */
static bool lib_reaches(const LibBoard *b, int x, int y) {
	static int16_t seen[MAP_H][MAP_W];
	static uint16_t q[MAP_W * MAP_H];
	memset(seen, 0, sizeof seen);
	int head = 0, tail = 0;
	seen[b->start_y][b->start_x] = 1;
	q[tail++] = (uint16_t)(b->start_y * MAP_W + b->start_x);
	while (head < tail) {
		int c = q[head++], cx = c % MAP_W, cy = c / MAP_W;
		if (cx == x && cy == y) return true;
		static const int d4[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
		for (int d = 0; d < 4; ++d) {
			int nx = cx + d4[d][0], ny = cy + d4[d][1];
			if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H || seen[ny][nx] || b->kind[ny][nx] == LIB_VOID || b->kind[ny][nx] == LIB_BAR) continue;
			seen[ny][nx] = 1;
			q[tail++] = (uint16_t)(ny * MAP_W + nx);
		}
	}
	return false;
}

/* No item panel the only way on (docs/game/liberation/generator.md,
 * Guarantees): none on a cut panel of the floor, the sealed region's
 * route behind its own barrier apart */
static void lib_check_items(const LibBoard *a, uint32_t s, int act) {
	static uint8_t cut[MAP_H][MAP_W];
	lib_cut_panels(a, cut);
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			CHECK(a->kind[y][x] != LIB_ITEM || (a->item[y][x] & 15) == LIB_GOT_ROUTE || !cut[y][x], "board %u act %d: item panel %d,%d the only way on", s, act, x, y);
}

static void lib_check_routes(const LibBoard *a, uint32_t s) {
	static LibBoard o;
	o = *a;
	for (int k = 1; k <= o.nbars; ++k) if (k != o.sealed) lib_open_barrier(&o, k);
	for (int h = 0; h < o.nholes; ++h) CHECK(lib_reaches(&o, o.hole_x[h], o.hole_y[h]), "board %u: hole %d behind the sealed barrier", s, h);
	CHECK(lib_reaches(&o, o.boss_x, o.boss_y), "board %u: the Darkloid behind the sealed barrier", s);
	if (!o.sealed) return;
	CHECK(o.route_x >= 0 && !lib_reaches(&o, o.route_x, o.route_y), "board %u: the route not sealed", s);
	lib_open_barrier(&o, o.sealed);
	CHECK(lib_reaches(&o, o.route_x, o.route_y), "board %u: the route not behind its barrier", s);
}

static void test_liberation_board(void) {
	Run before = run;
	memset(&run, 0, sizeof run);
	run.seed = 0x11BE;
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 16);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	static LibBoard a, b;
	/* (LIB_LAX=1: every board played kept, each one's measures printed: the
	 * quality bar's numbers tuned on them) */
	lib_plan_lax = getenv("LIB_LAX") != NULL;
	static const int stair[6] = { 0, 0, LIB_RULE_BARRIERS, LIB_RULE_BARRIERS | LIB_RULE_REACH, LIB_RULE_BARRIERS | LIB_RULE_REACH | LIB_RULE_TOLLS,
		LIB_RULE_BARRIERS | LIB_RULE_REACH | LIB_RULE_TOLLS | LIB_RULE_MAZE };
	int made = 0, tried = 0, late_made = 0, late_tried = 0;
	printf("liberation: act, boards, panels, dark, par (range), quartiles, dead phases, moves a phase, LongSwrd a play, best Lib/Long/Pass/Fight, hole orders, the route's phases over par, bare dead, barriers, traps, rejected for\n");
	for (int act = 1; act <= 5; ++act) {
		int panels = 0, dark = 0, par = 0, lo = 99, hi = 0, n = 0, routes = 0, q1 = 0, q3 = 0, bars = 0, traps = 0, orders = 0, why[LIB_WHYS] = { 0 };
		LibMeasure sum = { 0 };
		for (uint32_t s = 1; s <= 40; ++s) {
			int depth = act * 3 + 2;
			layer_make_dark = true;
			layer_generate(s * 7919u + (uint32_t)act, depth, biome_for_depth(depth), LAYER_NORMAL, &kit);
			layer_make_dark = false;
			CHECK(layer.dark && layer.nstairs == 0 && layer.nobj == 2, "dark layer %u act %d: dark %d stairs %d objects %d", s, act, layer.dark, layer.nstairs, layer.nobj);
			/* (a run meets dark layers in acts 2 to 4, run_dark_area; acts 5
			 * and 6 with --dev dark and the separate mode to come) */
			++*(act <= 3 ? &tried : &late_tried);
			bool ok = lib_board_make(&a, s, act, NULL, NULL);
			for (int w = 0; w < LIB_WHYS; ++w) why[w] += a.rejected[w];
			if (!ok) continue;
			++*(act <= 3 ? &made : &late_made);
			CHECK(lib_board_make(&b, s, act, NULL, NULL) && !memcmp(&a, &b, sizeof a), "board %u act %d: not the same twice", s, act);
			CHECK(a.kind[a.boss_y][a.boss_x] == LIB_BOSS && a.unit[0].kind == UNIT_DARKLOID, "board %u: no Darkloid", s);
			for (int d = 0; d < 9; ++d)
				CHECK(d == 4 || a.kind[a.boss_y - 1 + d / 3][a.boss_x - 1 + d % 3] == LIB_RING, "board %u: the Darkloid's ring broken", s);
			CHECK(a.kind[a.start_y][a.start_x] == LIB_CLEAN, "board %u: the start not clean", s);
			for (int h = 0; h < a.nholes; ++h) CHECK(lib_dark_around(&a, a.hole_x[h], a.hole_y[h]) == 8, "board %u: hole %d's ring not dark", s, h);
			for (int u = 1; u < a.nunits; ++u)
				CHECK(abs(a.unit[u].x - a.start_x) + abs(a.unit[u].y - a.start_y) > 3, "board %u: a guardian by the start", s);
			CHECK(!lib_threat(&a, a.start_x, a.start_y), "board %u: the start in a unit's reach", s);
			/* (an earlier mission's staircase only once its own had all its tries,
			 * MegaMan alone: lib_board_make's fallback) */
			CHECK(a.rules == stair[act] || (!(a.rules & ~stair[act]) && a.tries > 32), "board %u act %d: rules %x, not the staircase's", s, act, a.rules);
			CHECK(!(a.rules & LIB_RULE_BARRIERS) || (a.sealed && a.nbars >= 1 + !!(a.rules & LIB_RULE_REACH) + !!(a.rules & LIB_RULE_MAZE)), "board %u act %d: %d barriers", s, act, a.nbars);
			CHECK(!(a.rules & LIB_RULE_TOLLS) || a.traps > 0, "board %u act %d: no trap", s, act);
			lib_check_routes(&a, s);
			lib_check_items(&a, s, act);
			CHECK(a.par == a.m.median && a.m.wins * 10 >= a.m.plays * 6, "board %u: par %d, %d plays of %d won", s, a.par, a.m.wins, a.m.plays);
			if (lib_plan_lax)
				printf("lax act %d seed %u: par %d won %d/%d dead %d%% moves %d.%d bare %d%% long %d.%d best-long %d%% pass %d%% fight %d%% orders %d route +%d bars %d traps %d\n", act + 1, s, a.par, a.m.wins, a.m.plays,
					a.m.dead * 100 / (a.m.phases - a.m.strikes ? a.m.phases - a.m.strikes : 1), a.m.moves / (a.m.phases ? a.m.phases : 1), a.m.moves * 10 / (a.m.phases ? a.m.phases : 1) % 10,
					a.m.bare_dead * 100 / (a.m.bare_phases ? a.m.bare_phases : 1), a.m.longswrd / a.m.plays, a.m.longswrd * 10 / a.m.plays % 10,
					a.m.best[1] * 100 / (a.m.phases ? a.m.phases : 1), a.m.best[2] * 100 / (a.m.phases ? a.m.phases : 1), a.m.best[3] * 100 / (a.m.phases ? a.m.phases : 1), a.m.orders, a.m.route ? a.m.route - a.m.median : 0, a.nbars, a.traps);
			panels += a.panels; dark += a.dark; par += a.par; ++n; q1 += a.m.p25; q3 += a.m.p75; bars += a.nbars; traps += a.traps; orders += a.m.orders;
			sum.plays += a.m.plays; sum.phases += a.m.phases; sum.dead += a.m.dead; sum.strikes += a.m.strikes; sum.moves += a.m.moves; sum.longswrd += a.m.longswrd;
			sum.sealed += a.m.route ? a.m.route - a.m.median : 0; routes += a.m.route > 0; sum.bare_phases += a.m.bare_phases; sum.bare_dead += a.m.bare_dead;
			for (int c = 0; c < 4; ++c) sum.best[c] += a.m.best[c];
			if (a.par < lo) lo = a.par;
			if (a.par > hi) hi = a.par;
		}
		if (!n) continue;
		int ph = sum.phases ? sum.phases : 1, way = sum.phases - sum.strikes ? sum.phases - sum.strikes : 1;
		printf("liberation act %d: %d boards, %d panels, %d%% dark, par %d (%d-%d), %d-%d, dead %d%%, %d.%d moves, LongSwrd %d.%d, best %d/%d/%d/%d%%, orders %d.%d, route +%d, bare dead %d%%, barriers %d.%d, traps %d.%d;",
			act + 1, n, panels / n, dark * 100 / (panels ? panels : 1), par / n, lo, hi, q1 / n, q3 / n, sum.dead * 100 / way, sum.moves / ph, sum.moves * 10 / ph % 10,
			sum.longswrd / sum.plays, sum.longswrd * 10 / sum.plays % 10, sum.best[0] * 100 / ph, sum.best[1] * 100 / ph, sum.best[2] * 100 / ph, sum.best[3] * 100 / ph,
			orders / n, orders * 10 / n % 10, routes ? sum.sealed / routes : 0, sum.bare_dead * 100 / (sum.bare_phases ? sum.bare_phases : 1), bars / n, bars * 10 / n % 10, traps / n, traps * 10 / n % 10);
		static const char *const whys[LIB_WHYS] = { "-", "floor", "darkloid", "holes", "barrier", "traps", "fair", "unwon", "dead", "bare", "route", "longswrd" };
		for (int w = 1; w < LIB_WHYS; ++w) if (why[w]) printf(" %s %d", whys[w], why[w]);
		printf("\n");
	}
	/* (MegaMan alone, the last a layer tries: always a board in the acts
	 * a run meets, lib_check_always's over more; act 6's floors leave the
	 * Darkloid no place on a few; docs/game/liberation/generator.md, Guarantees) */
	CHECK(made == tried, "liberation: %d boards of %d layers in acts 2 to 4", made, tried);
	CHECK(late_made * 20 >= late_tried * 19, "liberation: %d boards of %d layers in acts 5 and 6", late_made, late_tried);
	run = before;
}

/* A board cleared over par pays zenny (docs/game/liberation/building/par-prize.md, The par's prize,
 * as built): BN5's first mission's 1000 at act 2, 250 more an act, dearer on
 * later cycles, by the zenny curve */
static void test_liberation_prize(void) {
	const EconPlan *was = econ_plan;
	Run before = run;
	run.mode = RUN_ENDLESS;
	econ_plan = &econ_flat;
	static const int bn5[6] = { 1000, 1000, 1250, 1500, 1750, 2000 };
	for (int act = 1; act < 6; ++act)
		for (int d = 3 * act + 1; d <= 3 * act + 3; ++d)
			CHECK(lib_par_zenny(d) == bn5[act], "over par in act %d (layer %d): %d (got %d)", act + 1, d, bn5[act], lib_par_zenny(d));
	CHECK(lib_par_zenny(CYCLE_LAYERS + 5) == 1500, "over par on the second cycle: half as much again, as a chip's price");
	econ_plan = &econ_opening;
	int last = 0;
	for (int d = 4; d <= 18; ++d) {
		int z = lib_par_zenny(d);
		CHECK(z > 0 && z <= bn5[(d - 1) / 3] && z >= last, "over par under the opening plan: the curve's share, never less deeper (layer %d: %d)", d, z);
		last = z;
	}
	CHECK(lib_par_zenny(16) == 2000, "over par in act 6: the curve all the way");
	econ_plan = was;
	run = before;
}

/* The panel lib_stand gives, as a number of its x and y, -1 none */
static int stand_xy(const LibBoard *b, int x, int y, int ox, int oy, bool flier) {
	return lib_stand(b, &x, &y, ox, oy, flier) ? x * 10 + y : -1;
}

/* The panel a Navi stands on (lib_stand): never a unit's nor a BonusPanel,
 * lit or dark, however far their fence lets him in; BombLiberation none
 * under a unit */
static void lib_check_stand(void) {
	static LibBoard b;
	int xs[6], ys[6];
	memset(&b, 0, sizeof b);
	for (int gy = 4; gy <= 7; ++gy)
		for (int gx = 4; gx <= 7; ++gx) b.kind[gy][gx] = gx < 6 ? LIB_DARK : LIB_CLEAN;
	b.nunits = 1;
	b.unit[0].x = b.unit[0].y = 5;
	/* (the guardian at 5,5 on the dark, the clean column 6 to its right) */
	CHECK(stand_xy(&b, 5, 5, 12, 0, false) == 65, "stand: 4 into a guardian's panel, his own still");
	CHECK(stand_xy(&b, 5, 6, 12, 0, false) == 66, "stand: slid along the dark, the panel he came beside");
	CHECK(stand_xy(&b, 5, 5, 0, -12, true) == 54, "stand: the flier over the dark above the guardian");
	CHECK(stand_xy(&b, 5, 5, 0, 0, true) < 0 && stand_xy(&b, 5, 5, 0, -12, false) < 0, "stand: nowhere in a guardian's panel's middle, nor over the dark on foot");
	CHECK(stand_xy(&b, 5, 6, 0, 0, true) == 56 && stand_xy(&b, 5, 6, 0, 0, false) < 0, "stand: the dark the flier's alone");
	CHECK(!lib_command_panels(&b, LIB_DO_BOMB, 5, 5, 0, xs, ys) && lib_command_panels(&b, LIB_DO_BOMB, 5, 6, 0, xs, ys) == 1, "BombLiberation: none under a guardian");
	b.kind[5][5] = LIB_CLEAN;
	CHECK(!lib_stood(&b, 5, 5, false) && stand_xy(&b, 5, 5, 12, 0, false) == 65, "stand: a guardian on a lit panel is stood before");
	b.unit[0].gone = true;
	CHECK(stand_xy(&b, 5, 5, 12, 0, false) == 55, "stand: the lit panel, once it is gone");
	b.kind[6][6] = LIB_BONUS;
	CHECK(!lib_stood(&b, 6, 6, true) && stand_xy(&b, 6, 6, 0, 12, true) == 67, "stand: before a BonusPanel, not on it");
	b.kind[5][6] = b.kind[6][7] = LIB_DARK;
	CHECK(stand_xy(&b, 6, 6, -12, 12, false) == 67, "stand: at a corner the nearer side");
	CHECK(stand_xy(&b, 0, 0, 12, 12, true) < 0, "stand: none off the board");
}

/* Boards made for a team of BN5's (docs/game/liberation/decision.md, The team): BN5's
 * own teams by act, their HP its table's (BN5_LIB_NAVI_HP: missions 1, 3,
 * 5, 7 and 9), every Navi on a clean panel by the start and none in a
 * unit's reach, each command taken, the measures printed beside the lone
 * MegaMan's */
static void test_liberation_team(void) {
	Run before = run;
	memset(&run, 0, sizeof run);
	run.seed = 0x11BE;
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 16);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	static const LibTeam teams[6] = {
		{ 2, { MATE_MEGAMAN, MATE_COLONEL }, { 0, 200 } },
		{ 2, { MATE_MEGAMAN, MATE_COLONEL }, { 0, 200 } },
		{ 3, { MATE_MEGAMAN, MATE_COLONEL, MATE_KNIGHTMAN }, { 0, 350, 500 } },
		{ 4, { MATE_MEGAMAN, MATE_COLONEL, MATE_SHADOWMAN, MATE_TOMAHAWKMAN }, { 0, 450, 350, 350 } },
		{ 5, { MATE_MEGAMAN, MATE_TOMAHAWKMAN, MATE_NUMBERMAN, MATE_TOADMAN, MATE_SHADOWMAN }, { 0, 500, 450, 400, 500 } },
		{ 5, { MATE_MEGAMAN, MATE_COLONEL, MATE_KNIGHTMAN, MATE_SHADOWMAN, MATE_TOADMAN }, { 0, 800, 900, 700, 600 } },
	};
	static LibBoard a, b;
	int made = 0, tried = 0;
	for (int act = 1; act <= 5; ++act) {
		int n = 0, par = 0, dark = 0, dead = 0, way = 0, cmds = 0, plays = 0, out = 0, why[LIB_WHYS] = { 0 };
		/* (a run meets dark layers in acts 2 to 4: those held to the bar) */
		if (act == 4) made = tried = 0;
		for (uint32_t s = 1; s <= 16; ++s) {
			int depth = act * 3 + 2;
			layer_make_dark = true;
			layer_generate(s * 7919u + (uint32_t)act, depth, biome_for_depth(depth), LAYER_NORMAL, &kit);
			layer_make_dark = false;
			++tried;
			bool lone = getenv("LIB_TEAM_DEBUG") && lib_board_make(&a, s, act, NULL, NULL);
			bool ok = lib_board_make(&a, s, act, &teams[act], NULL);
			if (getenv("LIB_TEAM_DEBUG")) printf("team act %d seed %u: lone %d team %d (why %d, holes %d)\n", act + 1, s, lone, ok, a.why, a.nholes);
			for (int w = 0; w < LIB_WHYS; ++w) why[w] += a.rejected[w];
			if (!ok) continue;
			++made;
			CHECK(lib_board_make(&b, s, act, &teams[act], NULL) && !memcmp(&a, &b, sizeof a), "team board %u act %d: not the same twice", s, act);
			lib_check_items(&a, s, act);
			CHECK(a.team.n == teams[act].n, "team board %u act %d: %d Navis of %d", s, act, a.team.n, teams[act].n);
			for (int k = 0; k < a.team.n; ++k) {
				CHECK(a.kind[a.mate[k].y][a.mate[k].x] == LIB_CLEAN && !lib_threat(&a, a.mate[k].x, a.mate[k].y), "team board %u act %d: Navi %d not on a clean, safe panel", s, act, k);
				CHECK(lib_mate_at(&a, a.mate[k].x, a.mate[k].y) == k, "team board %u act %d: two Navis on one panel", s, act);
			}
			CHECK(a.mate[0].x == a.start_x && a.mate[0].y == a.start_y, "team board %u act %d: MegaMan not on the start", s, act);
			++n; par += a.par; dark += a.dark * 100 / a.panels; dead += a.m.dead; way += a.m.phases - a.m.strikes; cmds += a.m.longswrd; plays += a.m.plays; out += a.m.out;
		}
		if (act == 3) CHECK(made * 10 >= tried * 9, "liberation: %d team boards of %d layers in acts 2 to 4", made, tried);
		printf("liberation team act %d (%d Navis): %d boards, %d%% dark, par %d, dead %d%%, commands %d.%d a play, teammates out %d.%d a play;", act + 1, teams[act].n, n, n ? dark / n : 0,
			n ? par / n : 0, dead * 100 / (way ? way : 1), cmds / (plays ? plays : 1), cmds * 10 / (plays ? plays : 1) % 10, out / (plays ? plays : 1), out * 10 / (plays ? plays : 1) % 10);
		for (int w = 1; w < LIB_WHYS; ++w) if (why[w]) printf(" %d:%d", w, why[w]);
		printf("\n");
	}
	/* (acts 5 and 6, --dev dark's alone, a smaller team where the whole one
	 * finds no board: liberation.c's lib_layer_made) */
	printf("liberation: %d team boards of %d layers in acts 5 and 6\n", made, tried);
	/* (the commands' shapes, BN5's guides': facing +x from (5, 5)) */
	memset(&a, 0, sizeof a);
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) a.kind[y][x] = LIB_DARK;
	int xs[6], ys[6];
	CHECK(lib_command_panels(&a, LIB_DO_LONGSWRD, 5, 5, 0, xs, ys) == 2 && xs[1] == 6 && ys[1] == 5, "LongSwrd: two in a line");
	CHECK(lib_command_panels(&a, LIB_DO_SCRENDIV, 5, 5, 0, xs, ys) == 3 && xs[0] == 5 && xs[2] == 5 && ys[0] + ys[2] == 10, "ScrenDiv: three across");
	CHECK(lib_command_panels(&a, LIB_DO_TOMAHAWK, 5, 5, 0, xs, ys) == 6, "TomahawkSwing: two deep and three wide");
	CHECK(lib_command_panels(&a, LIB_DO_MELODY, 5, 5, 0, xs, ys) == 5 && xs[4] == 9, "LifeMelody: five ahead");
	/* (the Cross Navis', Team ProtoMan's) */
	CHECK(lib_command_panels(&a, LIB_DO_NAPALM, 5, 5, 0, xs, ys) == 6 && xs[3] == 8 && xs[4] == 7 && xs[5] == 7 && ys[4] + ys[5] == 10, "Napalm: four ahead, the third's sides");
	CHECK(lib_command_panels(&a, LIB_DO_WIDESWRD, 5, 5, 0, xs, ys) == 3 && xs[0] == 5 && ys[0] + ys[2] == 10, "WideSwrd: three across");
	CHECK(lib_command_panels(&a, LIB_DO_MAGNET, 5, 5, 0, xs, ys) == 0, "MagnetBarrier: no panel");
	CHECK(lib_command_panels(&a, LIB_DO_BOMB, 5, 5, 0, xs, ys) == 1 && xs[0] == 5 && ys[0] == 5, "BombLiberation: the panel under him");
	a.kind[5][6] = LIB_ITEM; a.kind[5][7] = LIB_TRAP; a.kind[5][8] = LIB_CLEAN; a.kind[5][9] = LIB_ITEM;
	CHECK(lib_command_panels(&a, LIB_DO_SEARCH, 5, 5, 0, xs, ys) == 2 && xs[0] == 6 && xs[1] == 7, "PanelSearch: the dark line's items and traps, to a clean panel");
	CHECK(lib_command_panels(&a, LIB_DO_BOMB, 6, 5, 0, xs, ys) == 0, "BombLiberation: no item panel");
	lib_check_stand();
	CHECK(!lib_command_battles(LIB_DO_MAGNET) && !lib_command_battles(LIB_DO_BOMB) && lib_command_battles(LIB_DO_NAPALM) && lib_command_battles(LIB_DO_SEARCH),
		"the Cross Navis' commands: battles or none");
	/* (the Cross Navis on the board: a team of them, every held Navi's
	 * command its spot; the par a pick's, the same twice) */
	static const LibTeam crosses[3] = {
		{ 2, { MATE_MEGAMAN, MATE_HEATMAN }, { 0, 300 }, 3, { MATE_HEATMAN, MATE_COLONEL, MATE_ERASEMAN } },
		{ 3, { MATE_MEGAMAN, MATE_ELECMAN, MATE_CHARGEMAN }, { 0, 300, 300 }, 4, { MATE_ELECMAN, MATE_CHARGEMAN, MATE_SLASHMAN, MATE_NUMBERMAN } },
		{ 4, { MATE_MEGAMAN, MATE_SLASHMAN, MATE_ERASEMAN, MATE_HEATMAN }, { 0, 350, 350, 350 }, 5, { MATE_SLASHMAN, MATE_ERASEMAN, MATE_HEATMAN, MATE_ELECMAN, MATE_CHARGEMAN } },
	};
	for (int act = 1; act <= 3; ++act) {
		int n = 0, layers = 0, cmds = 0, plays = 0, par = 0, repar = 0;
		for (uint32_t s = 1; s <= 12; ++s) {
			int depth = act * 3 + 2;
			layer_make_dark = true;
			layer_generate(s * 7919u + (uint32_t)act, depth, biome_for_depth(depth), LAYER_NORMAL, &kit);
			layer_make_dark = false;
			++layers;
			if (!lib_board_make(&a, s, act, &crosses[act - 1], NULL)) continue;
			++n; par += a.par; cmds += a.m.longswrd; plays += a.m.plays;
			/* (another pick of the held: the par again, the same twice) */
			memcpy(&b, &a, sizeof a);
			b.team.navi[1] = crosses[act - 1].held[crosses[act - 1].nheld - 1];
			lib_plan_par(&b);
			int p1 = b.par;
			b.par = 0;
			lib_plan_par(&b);
			CHECK(b.par == p1 && b.par > 0, "cross board %u act %d: a pick's par %d then %d", s, act + 1, p1, b.par);
			repar += b.par;
		}
		CHECK(n * 2 >= layers, "liberation: %d Cross team boards of %d at act %d", n, layers, act + 1);
		printf("liberation crosses act %d (%d Navis): %d boards of %d, par %d (another pick's %d), commands %d.%d a play\n", act + 1, crosses[act - 1].n, n, layers,
			n ? par / n : 0, n ? repar / n : 0, cmds / (plays ? plays : 1), cmds * 10 / (plays ? plays : 1) % 10);
	}
	run = before;
}

/* A dark layer the fork promised is always a board: MegaMan alone, the
 * last a layer tries (lib_layer_made), over SEEDS layers an act (2 to 5;
 * act 6's floors leave the Darkloid no place on a few, --dev dark's
 * alone). On the layer's floor: lib_test_floor's holes, a panel in 29,
 * break more Darkloids' and DarkHoles' rings than a map's as built (the
 * game's own, measured: docs/game/liberation/generator.md, Guarantees) */
static void lib_check_always(int seeds, LibFloor floor) {
	static LibBoard a;
	uint8_t areas[sizeof run.biome_order];
	memcpy(areas, run.biome_order, sizeof areas);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;   /* (an area an act, as a run's) */
	for (int act = 1; act <= 4; ++act) {
		int none = 0, why[LIB_WHYS] = { 0 };
		uint32_t first = 0;
		for (uint32_t s = 1; s <= (uint32_t)seeds; ++s) {
			int depth = act * 3 + 2;
			layer_make_dark = true;
			layer_generate(s * 7919u + (uint32_t)act, depth, biome_for_depth(depth), LAYER_NORMAL, &kit);
			layer_make_dark = false;
			if (lib_board_make(&a, s, act, NULL, floor)) continue;
			if (!none++) first = s;
			for (int w = 1; w < LIB_WHYS; ++w) why[w] += a.rejected[w];
		}
		if (none) {
			printf("liberation act %d%s, no board, rejected for", act + 1, floor ? " on a map's floor" : "");
			for (int w = 1; w < LIB_WHYS; ++w) if (why[w]) printf(" %d:%d", w, why[w]);
			printf("\n");
		}
		CHECK(!none, "liberation act %d%s: %d dark layers of %d with no board, MegaMan alone (seed %u the first)", act + 1, floor ? " on a map's floor" : "", none, seeds, first);
	}
	memcpy(run.biome_order, areas, sizeof areas);
}

/* A map's floor as its build leaves it, made up: the layer's flat floor
 * with a panel in 29 gone, as legal.c drops a few to draw the rest */
static bool lib_test_floor(int x, int y) {
	return layer.cell[y][x] == C_PATH && !layer.level[y][x] && (x * 7 + y * 13) % 29;
}

/* The board on the floor it is given (the director's: the map's as built),
 * never a panel off it */
static void test_liberation_floor(void) {
	Run before = run;
	memset(&run, 0, sizeof run);
	run.seed = 0x11BE;
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 16);
	static LibBoard a, b;
	/* (LIB_ALWAYS=SEEDS: as many layers an act; CI's 100, six minutes
	 * fewer than 300 under the sanitizers, which --liberation-always 300
	 * holds by hand) */
	int always = getenv("LIB_ALWAYS") ? atoi(getenv("LIB_ALWAYS")) : 100;
	lib_check_always(always, NULL);
	int made = 0, tried = 0;
	for (int act = 1; act <= 3; ++act)
		for (uint32_t s = 1; s <= 8; ++s, ++tried) {
			int depth = act * 3 + 2;
			layer_make_dark = true;
			layer_generate(s * 7919u + (uint32_t)act, depth, biome_for_depth(depth), LAYER_NORMAL, &kit);
			layer_make_dark = false;
			if (!lib_board_make(&a, s, act, NULL, lib_test_floor)) continue;
			++made;
			CHECK(lib_board_make(&b, s, act, NULL, lib_test_floor) && !memcmp(&a, &b, sizeof a), "board %u act %d on a map's floor: not the same twice", s, act);
			for (int y = 0; y < MAP_H; ++y)
				for (int x = 0; x < MAP_W; ++x)
					CHECK(a.kind[y][x] == LIB_VOID || lib_test_floor(x, y), "board %u act %d: panel %d,%d off the map's floor", s, act, x, y);
		}
	CHECK(made * 2 >= tried, "liberation: %d boards of %d layers on a map's floor", made, tried);
	run = before;
}

/* Item panels' access (docs/game/liberation/prototype.md, Item panels'
 * access; tools/liberation.py's item_access, the same measure): each item
 * panel's sides (the floor beside it a Navi may come to stand on: all but
 * the Darkloid's panel), those clean at the start, whether it is the only
 * way on (the floor without it parts the start from a DarkHole, the
 * Darkloid, a key, another item or a BonusPanel; what it walls off), and
 * the dark panels liberated to take it, it among them, every barrier open */
typedef struct { int boards, items, sides[5], clean, only, to_target, boards_only, walls, cost, costed; } LibItemTally;

static int lib_floor_from_start(const LibBoard *b, int skip_x, int skip_y, uint8_t seen[MAP_H][MAP_W]) {
	static uint16_t q[MAP_W * MAP_H];
	static const int d4[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
	memset(seen, 0, MAP_W * MAP_H);
	int head = 0, tail = 0;
	seen[b->start_y][b->start_x] = 1;
	q[tail++] = (uint16_t)(b->start_y * MAP_W + b->start_x);
	while (head < tail) {
		int c = q[head++], cx = c % MAP_W, cy = c / MAP_W;
		for (int d = 0; d < 4; ++d) {
			int nx = cx + d4[d][0], ny = cy + d4[d][1];
			if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H || seen[ny][nx] || (nx == skip_x && ny == skip_y)) continue;
			if (b->kind[ny][nx] == LIB_VOID || b->kind[ny][nx] == LIB_BOSS) continue;
			seen[ny][nx] = 1;
			q[tail++] = (uint16_t)(ny * MAP_W + nx);
		}
	}
	return tail;
}

static void lib_open_cost(const LibBoard *b, int16_t cost[MAP_H][MAP_W]) {
	static uint16_t dq[MAP_W * MAP_H * 2];
	static const int d4[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
	memset(cost, 0x7F, sizeof(int16_t) * MAP_W * MAP_H);
	int head = MAP_W * MAP_H, tail = head;
	cost[b->start_y][b->start_x] = 0;
	dq[tail++] = (uint16_t)(b->start_y * MAP_W + b->start_x);
	while (head < tail) {
		int c = dq[head++], x = c % MAP_W, y = c / MAP_W;
		for (int d = 0; d < 4; ++d) {
			int nx = x + d4[d][0], ny = y + d4[d][1];
			if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H || b->kind[ny][nx] == LIB_VOID || b->kind[ny][nx] == LIB_BOSS) continue;
			int w = lib_dark_kind(b->kind[ny][nx]) ? 1 : 0, nc = cost[y][x] + w;
			if (nc >= cost[ny][nx]) continue;
			cost[ny][nx] = (int16_t)nc;
			if (w) dq[tail++] = (uint16_t)(ny * MAP_W + nx);
			else dq[--head] = (uint16_t)(ny * MAP_W + nx);
		}
	}
}

static bool lib_is_target(const LibBoard *b, int x, int y) {
	for (int h = 0; h < b->nholes; ++h) if (b->hole_x[h] == x && b->hole_y[h] == y) return true;
	return b->kind[y][x] == LIB_RING;   /* (the Darkloid's ring: his panel is never walked) */
}

static void lib_item_tally(const LibBoard *b, LibItemTally *t) {
	static uint8_t full[MAP_H][MAP_W], cut[MAP_H][MAP_W];
	static int16_t cost[MAP_H][MAP_W];
	static const int d4[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
	lib_floor_from_start(b, -1, -1, full);
	lib_open_cost(b, cost);
	bool only_here = false;
	++t->boards;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) {
			if (b->kind[y][x] != LIB_ITEM) continue;
			int sides = 0, clean = 0, lost = 0;
			bool needed = false, target = false;
			for (int d = 0; d < 4; ++d) {
				int nx = x + d4[d][0], ny = y + d4[d][1];
				if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H || b->kind[ny][nx] == LIB_VOID || b->kind[ny][nx] == LIB_BOSS) continue;
				++sides;
				clean += b->kind[ny][nx] == LIB_CLEAN;
			}
			lib_floor_from_start(b, x, y, cut);
			for (int yy = 0; yy < MAP_H; ++yy)
				for (int xx = 0; xx < MAP_W; ++xx) {
					if (!full[yy][xx] || cut[yy][xx] || (xx == x && yy == y)) continue;
					++lost;
					bool aim = lib_is_target(b, xx, yy);
					target |= aim;
					needed |= aim || b->kind[yy][xx] == LIB_ITEM || b->kind[yy][xx] == LIB_BONUS;
				}
			++t->items;
			++t->sides[sides];
			t->clean += clean;
			if (cost[y][x] < 0x7F00) { t->cost += cost[y][x]; ++t->costed; }
			if (!needed) continue;
			++t->only; t->to_target += target; t->walls += lost;
			only_here = true;
		}
	t->boards_only += only_here;
}

/* build/host/test_core --liberation-items [SEEDS]: lib_item_tally over the
 * dark layers of SEEDS seeds an act, MegaMan alone (the table in
 * docs/game/liberation/prototype.md, Item panels' access) */
static int liberation_items(int seeds) {
	memset(&run, 0, sizeof run);
	run.seed = 0x11BE;
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 16);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	static LibBoard a;
	printf("act boards items/board sides1 sides2 sides3 sides4 clean-at-start only-way to-hole-or-darkloid boards-with-one walls-off liberations-to-take\n");
	for (int act = 1; act <= 5; ++act) {
		LibItemTally t = { 0 };
		for (uint32_t s = 1; s <= (uint32_t)seeds; ++s) {
			int depth = act * 3 + 2;
			layer_make_dark = true;
			layer_generate(s * 7919u + (uint32_t)act, depth, biome_for_depth(depth), LAYER_NORMAL, &kit);
			layer_make_dark = false;
			if (lib_board_make(&a, s, act, NULL, NULL)) lib_item_tally(&a, &t);
		}
		int n = t.items ? t.items : 1;
		printf("%d %d %.1f %.0f%% %.0f%% %.0f%% %.0f%% %.2f %.1f%% %.1f%% %.1f%% %.1f %.1f\n", act + 1, t.boards, (double)t.items / (t.boards ? t.boards : 1),
			100.0 * t.sides[1] / n, 100.0 * t.sides[2] / n, 100.0 * t.sides[3] / n, 100.0 * t.sides[4] / n, (double)t.clean / n, 100.0 * t.only / n,
			100.0 * t.to_target / n, 100.0 * t.boards_only / (t.boards ? t.boards : 1), t.only ? (double)t.walls / t.only : 0.0,
			t.costed ? (double)t.cost / t.costed : 0.0);
	}
	return 0;
}

/* build/host/test_core --liberation-made SEEDS: of SEEDS dark layers an
 * act, those with no board, MegaMan alone and with a team of one to four
 * of the run's Cross Navis (the director's lib_layer_made shrinks a team
 * that finds none, MegaMan alone the last), and what their tries were
 * rejected for (LIB_WHY_*'s numbers); `map` after SEEDS, on a map's floor
 * as built (lib_test_floor) */
static int liberation_made(int seeds, bool map) {
	memset(&run, 0, sizeof run);
	run.seed = 0x11BE;
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 16);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	static LibBoard a;
	static const uint8_t crosses[4] = { MATE_HEATMAN, MATE_ELECMAN, MATE_SLASHMAN, MATE_ERASEMAN };
	printf("act navis layers none (rejected for, of their tries)\n");
	for (int act = 1; act <= 5; ++act)
		for (int n = 1; n <= LIB_TEAM; ++n) {
			LibTeam t = { n, { MATE_MEGAMAN }, { 0 }, 0, { 0 } };
			for (int k = 1; k < n; ++k) { t.navi[k] = crosses[k - 1]; t.hp[k] = (int16_t)(200 + 100 * act); t.held[t.nheld++] = crosses[k - 1]; }
			int none = 0, why[LIB_WHYS] = { 0 };
			for (uint32_t s = 1; s <= (uint32_t)seeds; ++s) {
				int depth = act * 3 + 2;
				layer_make_dark = true;
				layer_generate(s * 7919u + (uint32_t)act, depth, biome_for_depth(depth), LAYER_NORMAL, &kit);
				layer_make_dark = false;
				if (lib_board_make(&a, s, act, &t, map ? lib_test_floor : NULL)) continue;
				++none;
				for (int w = 1; w < LIB_WHYS; ++w) why[w] += a.rejected[w];
			}
			printf("%d %d %d %d", act + 1, n, seeds, none);
			for (int w = 1; w < LIB_WHYS; ++w) if (why[w]) printf(" %d:%d", w, why[w]);
			printf("\n");
			fflush(stdout);
		}
	return 0;
}

/* build/host/test_core --liberation-board SEED ACT: the board of
 * --liberation-items' layer SEED at act ACT (2-6) as text, its item panels
 * on the only way on marked '!' (tools/liberation.py's letters: '.' clean,
 * 'o' dark, 'i' an item, '?' a BonusPanel, 'H' a DarkHole, 'B' the
 * Darkloid's ring, 'X' the Darkloid, '1'-'3' barriers, 't' a trap, 's'
 * the start, 'g' a guardian) */
static int liberation_board_text(uint32_t s, int act) {
	memset(&run, 0, sizeof run);
	run.seed = 0x11BE;
	for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 16);
	for (int i = 0; i < 6; ++i) run.biome_order[i] = (uint8_t)i;
	static LibBoard a;
	static uint8_t cut[MAP_H][MAP_W];
	--act;
	int depth = act * 3 + 2;
	layer_make_dark = true;
	layer_generate(s * 7919u + (uint32_t)act, depth, biome_for_depth(depth), LAYER_NORMAL, &kit);
	layer_make_dark = false;
	if (!lib_board_make(&a, s, act, NULL, NULL)) { printf("no board\n"); return 1; }
	lib_cut_panels(&a, cut);
	int x0 = MAP_W, x1 = 0, y0 = MAP_H, y1 = 0, only = 0;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			if (a.kind[y][x] != LIB_VOID) { x0 = x < x0 ? x : x0; x1 = x > x1 ? x : x1; y0 = y < y0 ? y : y0; y1 = y > y1 ? y : y1; }
	for (int y = y0; y <= y1; ++y) {
		for (int x = x0; x <= x1; ++x) {
			static const char kinds[LIB_KINDS] = { ' ', '.', 'o', 'i', '?', 'H', 'B', 'X', '1', 't' };
			char c = kinds[a.kind[y][x]];
			if (a.kind[y][x] == LIB_BAR) c = (char)('0' + a.item[y][x]);
			if (a.kind[y][x] == LIB_ITEM && cut[y][x] && (a.item[y][x] & 15) != LIB_GOT_ROUTE) { c = '!'; ++only; }
			for (int u = 1; u < a.nunits; ++u) if (a.unit[u].x == x && a.unit[u].y == y) c = 'g';
			if (x == a.start_x && y == a.start_y) c = 's';
			putchar(c);
		}
		putchar('\n');
	}
	printf("act %d seed %u: par %d, %d item panels the only way on\n", act + 1, s, a.par, only);
	return 0;
}

/* The Darkloid's heal in his phase, BN5's (BN5_LIB_HEAL): a tenth of his
 * max for each dark panel round him (dark, an item's, a DarkHole, his
 * ring), his max at most, none at full HP or with none dark round him */
static void test_liberation_heal(void) {
	static LibBoard b;
	memset(&b, 0, sizeof b);
	b.boss_x = b.boss_y = 10;
	for (int y = 9; y <= 11; ++y)
		for (int x = 9; x <= 11; ++x) b.kind[y][x] = LIB_CLEAN;
	b.kind[10][10] = LIB_BOSS;
	CHECK(lib_darkloid_heal(&b, 100, 700) == 100, "heal with none dark round him: %d", lib_darkloid_heal(&b, 100, 700));
	b.kind[9][9] = LIB_RING; b.kind[9][10] = LIB_DARK; b.kind[11][11] = LIB_ITEM; b.kind[10][9] = LIB_BONUS; b.kind[10][11] = LIB_BAR;
	CHECK(lib_darkloid_heal(&b, 100, 700) == 310, "heal with three dark round him: %d, not 310", lib_darkloid_heal(&b, 100, 700));
	b.kind[11][9] = LIB_HOLE;
	CHECK(lib_darkloid_heal(&b, 400, 700) == 680, "heal with four dark round him: %d, not 680", lib_darkloid_heal(&b, 400, 700));
	CHECK(lib_darkloid_heal(&b, 650, 700) == 700, "heal past his max: %d", lib_darkloid_heal(&b, 650, 700));
	CHECK(lib_darkloid_heal(&b, 700, 700) == 700, "heal at full HP: %d", lib_darkloid_heal(&b, 700, 700));
}

/* A map's mirror image and raised views made in place (area_src_mirror_in,
 * area_src_raise_in: docs/engine/emulation/3ds-memory.md) hold what the
 * copies hold, a raised view's mirror too, and the map is as it was, byte
 * for byte, once each view is ended */
static void view_map(AreaSrc *a, int tw, int th, int layers, unsigned seed) {
	memset(a, 0, sizeof *a);
	a->tw = tw; a->th = th; a->layers = layers; a->ex = 12; a->ey = 20; a->group = 0x90;
	size_t cells = (size_t)tw * th, n = cells * 64;
	for (int l = 0; l < layers; ++l) a->tile[l] = malloc(cells * 2);
	a->idx = malloc(n); a->idx0 = malloc(n); a->front = malloc(n);
	for (int i = 0; i < 256; ++i) a->colors[i] = 0xFF000000u | (uint32_t)i * 0x010203u;
	a->hw = 3; a->hh = 5; a->hx0 = -2; a->hy0 = 1; a->hz = malloc(15);
	a->rw = 4; a->rh = 2; a->rx0 = 3; a->ry0 = -1; a->rings = malloc(8);
	a->sec[0] = calloc(2, sizeof(CoordCell)); a->nsec[0] = 1;
	CHECK(a->idx && a->idx0 && a->front && a->hz && a->rings && a->sec[0] && a->tile[layers - 1], "views: a map's memory");
	for (int l = 0; l < layers; ++l)
		for (size_t i = 0; i < cells; ++i) a->tile[l][i] = (uint16_t)((seed = seed * 1103515245u + 12345u) >> 8);
	for (size_t i = 0; i < n; ++i) {
		seed = seed * 1103515245u + 12345u;
		a->idx[i] = (uint8_t)(seed >> 16); a->idx0[i] = (uint8_t)(seed >> 8); a->front[i] = (uint8_t)(seed >> 24);
	}
	for (int i = 0; i < 15; ++i) a->hz[i] = (uint8_t)(i * 8);
	for (int i = 0; i < 8; ++i) a->rings[i] = (uint8_t)(i + 1);
}

static bool same_bytes(const void *x, const void *y, size_t n) { return (!x && !y) || (x && y && !memcmp(x, y, n)); }

/* Whether views x and y hold the same: their fields, tiles and pixels */
static bool same_view(const AreaSrc *x, const AreaSrc *y) {
	size_t cells = (size_t)x->tw * x->th, n = cells * 64;
	bool ok = x->tw == y->tw && x->th == y->th && x->ex == y->ex && x->ey == y->ey && x->level == y->level && x->hw == y->hw && x->hh == y->hh
		&& x->hx0 == y->hx0 && x->hy0 == y->hy0 && x->rw == y->rw && x->rh == y->rh && x->rx0 == y->rx0 && x->ry0 == y->ry0
		&& same_bytes(x->hz, y->hz, (size_t)x->hw * x->hh) && same_bytes(x->rings, y->rings, (size_t)x->rw * x->rh);
	for (int l = 0; l < 2; ++l) ok = ok && same_bytes(x->tile[l], y->tile[l], cells * 2);
	for (int k = 0; k < 4; ++k) ok = ok && x->nsec[k] == y->nsec[k];
	return ok && same_bytes(x->idx, y->idx, n) && same_bytes(x->idx0, y->idx0, n) && same_bytes(x->front, y->front, n) &&
		!memcmp(x->colors, y->colors, sizeof x->colors);
}

static void test_area_views(void) {
	static const int z[] = { 8, 16, 48, 56, 64 };
	for (int layers = 1; layers <= 2; ++layers) {
		AreaSrc a, was, c, v, cm, vm;
		view_map(&a, 5, 7, layers, 7u + (unsigned)layers);
		view_map(&was, 5, 7, layers, 7u + (unsigned)layers);
		CHECK(area_src_mirror(&a, &c) && area_src_mirror_in(&a, &v), "views: a mirror image made (%d layers)", layers);
		CHECK(same_view(&c, &v), "views: the mirror made in place is the copy's (%d layers)", layers);
		area_src_mirror_end(&a, &v);
		area_src_free(&c);
		CHECK(same_view(&a, &was), "views: the map as it was after its mirror (%d layers)", layers);
		for (size_t k = 0; k < sizeof z / sizeof *z; ++k) {
			CHECK(area_src_raise(&a, z[k], &c) && area_src_raise_in(&a, z[k], &v), "views: raised %d made (%d layers)", z[k], layers);
			CHECK(same_view(&c, &v), "views: raised %d in place is the copy's (%d layers)", z[k], layers);
			CHECK(area_src_mirror(&c, &cm) && area_src_mirror_in(&v, &vm), "views: raised %d's mirror made", z[k]);
			CHECK(same_view(&cm, &vm), "views: raised %d's mirror in place is the copy's (%d layers)", z[k], layers);
			area_src_mirror_end(&v, &vm);
			area_src_free(&cm);
			area_src_raise_end(&a, &v);
			area_src_free(&c);
			CHECK(same_view(&a, &was), "views: the map as it was after raised %d (%d layers)", z[k], layers);
		}
		area_src_free(&a);
		area_src_free(&was);
	}
}

/* What each family's call deals: a step up a form, its hits even shares of
 * what the chip shows, a V1's about a Navi chip's V1, an SP's its SP. */
static void test_partner_blows(void) {
	for (int ai = 0; ai <= PARTNER_FAMILIES + 1; ++ai) {
		int power[PARTNER_FORMS];
		for (int f = 0; f < PARTNER_FORMS; ++f) {
			PartnerBlow b = partner_blow(ai, f);
			power[f] = b.power;
			if (partner_family(ai) && ai != PET_WINDBOX) CHECK(b.hits && !(b.power % b.hits), "family %d form %d: %d hits share %d", ai, f, b.hits, b.power);
			else CHECK(!b.power && !b.hits, "family %d form %d deals %d", ai, f, b.power);
		}
		if (!partner_family(ai) || ai == PET_WINDBOX) continue;
		CHECK(power[PET_V1] < power[PET_V2] && power[PET_V2] < power[PET_V3] && power[PET_V3] < power[PET_SP] && power[PET_RARE] < power[PET_RARE2],
			"family %d: a later form deals no more", ai);
		CHECK(power[PET_V1] >= 60 && power[PET_SP] <= 220 && power[PET_RARE2] <= 220, "family %d: %d to %d, past a Navi chip's", ai, power[PET_V1], power[PET_SP]);
	}
	CHECK(partner_wind(PET_V1) < partner_wind(PET_V2) && partner_wind(PET_V2) < partner_wind(PET_V3) && partner_wind(PET_V3) < partner_wind(PET_SP) &&
	      partner_wind(PET_RARE) < partner_wind(PET_RARE2), "a later WindBox blows no longer");
}

/* The battle data on virus families (docs/game/battle-lab.md, The gauge):
 * a run's deletions wait in its tally and join the profile at its end, a
 * family complete at DATA_COMPLETE of any version, its versions those
 * deleted; a checkpoint's tally read back counts no battle twice, and a
 * run left without its end is counted as the next begins. */
static void test_partner_fork(void) {
	PartnerGrowth *g = &profile.growth[1];
	PartnerTrip *t = &partner_run()->family[1];
	partner_care(1, CARE_POND);
	partner_care(1, CARE_FETCH);
	g->food = 6;
	partner_battle(partner_current(), 59, 1, 2, FEAT_WIN | FEAT_BOSS);
	CHECK(!partner_ready(1, PET_V3) && !partner_ready(1, PET_RARE), "a wounded call and just two KOs");
	PartnerRecovery healed = partner_rest();
	CHECK(healed.ai == 1 && healed.before == 59 && healed.full == 60, "even a one HP recovery shows the right form");
	partner_battle(partner_current(), 60, 1, 0, FEAT_WIN | FEAT_BOSS);
	CHECK(partner_ready(1, PET_V3) && !partner_target(1, PET_SP), "full HP on the Guardian, SP still locked");
	partner_battle(partner_current(), 60, 1, 1, FEAT_WIN);
	CHECK(partner_ready(1, PET_RARE) && partner_change(1, PET_V3), "both earned feats, the player picks V3");
	CHECK(!partner_change(1, PET_RARE) && partner_target(1, PET_SP), "care and food spent once");
	g->food = 8;
	partner_care(1, CARE_PET);
	partner_care(1, CARE_FETCH);
	partner_battle(partner_current(), 70, 1, 1, FEAT_WIN | FEAT_BOSS);
	CHECK(!partner_change(1, PET_SP), "a Guardian win without the finishing blow");
	partner_battle(partner_current(), 70, 1, 1, FEAT_WIN | FEAT_BOSS | FEAT_LAST);
	CHECK(partner_change(1, PET_SP) && t->form == PET_SP && t->guardians == 1, "the V3 partner scored the finish");
	partner_care(1, CARE_FETCH);
	partner_care(1, CARE_SONG);
	g->food = 6;
	CHECK(partner_change(1, PET_RARE) && t->form == PET_RARE, "the other branch stays open");
	g->food = 8;
	partner_care(1, CARE_PET);
	partner_care(1, CARE_SONG);
	partner_battle(partner_current(), 42, 1, 1, FEAT_WIN);
	partner_battle(partner_current(), 42, 1, 1, FEAT_WIN);
	CHECK(!partner_change(1, PET_RARE2), "separate finishes are not a double");
	partner_run()->notice = 0;
	partner_battle(partner_current(), 0, 1, 2, FEAT_WIN);
	CHECK(partner_run()->notice == (PET_HURT | PET_PROUD), "deleted in the battle of its double finish: the map hears both");
	partner_rest();
	CHECK(partner_run()->notice == PET_PROUD, "home takes the worry alone back");
	CHECK(partner_change(1, PET_RARE2) && partner_current() == 773 && partner_best(1) == PET_RARE2, "a Rare double finish");
	CHECK(partner_change(1, PET_V2) && partner_best(1) == PET_RARE2, "the Square keeps the highest form");
	CHECK(partner_change(1, PET_SP) && partner_home_form(1) == PET_SP, "choosing a learned form persists");
}

static void test_virus_partner(void) {
	Profile keep = profile;
	Run run_keep = run;
	profile = (Profile){ 0 };
	memset(&data_blob, 0, sizeof data_blob);
	run.seed = 71;
	battle_data_begin(run.seed);
	partner_choose(1, 0);
	CHECK(!partner_current(), "the BtlrCard opens the den");
	profile.btlr_card = BTLR_CARD_HELD;
	profile.btlr_data = 1u << 1 | 1u << 23;
	for (int k = 0; k < PARTNER_FORMS; ++k) {
		EnemyMoved e = { .stats = { (uint8_t)(40 + 20 * k) } };
		CHECK(enemy_moved_set(partner_id(1, k), &e), "a known max HP for form %d", k);
	}
	partner_choose(1, 1);
	int chip = partner_current();
	CHECK(chip == 768 && partner_next(1, 1, false) == 23 && partner_next(23, 1, true) == 0,
	      "only recorded families and none");
	profile.btlr_card |= BTLR_CARD_LENT;
	CHECK(!partner_card() && !partner_current() && !partner_open(23) && !partner_next(0, 1, false), "a card lent for a dive opens no partner");
	profile.btlr_card = BTLR_CARD_HELD;
	CHECK(partner_card() && partner_current() == chip, "the player's own card opens them");
	partner_battle(chip, 40, 0, 0, FEAT_WIN);
	partner_battle(chip, 40, 2, 0, FEAT_WIN);
	PartnerTrip *t = &partner_run()->family[1];
	CHECK(t->battles == 1 && t->calls == 2 && !t->form, "a call counts once per battle");
	PartnerGrowth *g = &profile.growth[1];
	partner_battle(chip, 0, 1, 1, 0);
	CHECK(!g->feats && !t->hp && !t->form, "a loss gives no feat, two battles give no form");
	PartnerRecovery healed = partner_rest();
	CHECK(healed.ai == 1 && !healed.before && healed.full == 40 && t->hp == 40 && !partner_run()->notice,
	      "returning home brings a resting partner back without a late warning");
	CHECK(!partner_rest().ai, "no recovery cue when already well");
	partner_battle(chip, 27, 1, 1, FEAT_WIN);
	CHECK(partner_run()->notice == PET_PROUD, "its first KO in a win is told");
	partner_care(1, CARE_PET);
	partner_care(1, CARE_PET);
	g->food = 4;
	CHECK(partner_care_count(1) == 1 && !partner_change(1, PET_V2), "the same pat counts once");
	partner_choose(23, 25);
	CHECK(partner_current() == 900 && partner_run()->family[23].code == 25 && !partner_ready(23, PET_V2), "change at home");
	partner_choose(1, 1);
	battle_data_save();
	battle_data_load(72);
	CHECK(!partner_current(), "the same profile's other seed does not carry the call");
	battle_data_load(71);
	partner_care(1, CARE_SONG);
	CHECK(t->hp == 27 && partner_ready(1, PET_V2) && !partner_change(1, PET_RARE), "a song counts and cannot skip a form");
	CHECK(partner_change(1, PET_V2) && t->hp == 60 && !g->food && !g->care && !partner_change(1, PET_V2), "one reveal");
	partner_battle(769, 19, 1, 0, FEAT_WIN);
	partner_record(partner_run(), PET_WON);
	battle_data_run_end();
	profile.last_partner = 1;
	run.seed = 72;
	battle_data_begin(run.seed);
	CHECK(partner_current() == 769 && t->hp == 60 && !t->calls && profile.den[1].runs == 1 &&
	      profile.den[1].calls == 5 && profile.den[1].finishes == 2, "full strength in a new run, fresh tally");
	test_partner_fork();
	test_partner_blows();
	profile.den[23].high = PET_RARE;
	profile.den[23].forms = 19;
	partner_choose(23, 2);
	CHECK(partner_current() == 904, "a pre-growth diary starts at its best form");
	for (int k = 0; k < PARTNER_FORMS; ++k) enemy_moved_set(partner_id(1, k), NULL);
	data_blob.n = offsetof(DataTally, partner);
	battle_data_load(72);
	CHECK(!partner_current(), "a pre-den checkpoint has no partner");
	memset(&data_blob, 0, sizeof data_blob);
	profile = keep;
	run = run_keep;
}

/* The setup's Partner row (docs/game/virus-partner.md, Kept across runs):
 * the first run that ends with the BtlrCard says so, NEW on the row, once;
 * one given up for a NEW GAME marks the row alone; a card whose viruses
 * have been brought twice already is no news. */
static void test_partner_news(void) {
	static const struct { bool card, over; uint32_t brought; bool said, fresh; } cases[] = {
		{ false, true, 0, false, false }, { true, true, 0, true, true }, { true, false, 0, false, true }, { true, true, 2, false, false },
	};
	Profile keep = profile;
	Run run_keep = run;
	for (unsigned i = 0; i < sizeof cases / sizeof *cases; ++i) {
		memset(&profile, 0, sizeof profile);
		memset(&data_blob, 0, sizeof data_blob);
		run.seed = 81 + i;
		battle_data_begin(run.seed);
		if (cases[i].card) profile.btlr_card = BTLR_CARD_HELD;
		profile.btlr_data = 1u << 1 | 1u << 23;
		profile.den[1].runs = cases[i].brought;
		for (int pass = 0; pass < 2; ++pass) {
			profile.setup_new = 0;
			meta_run_quiet();
			if (cases[i].over) meta_run_over(false);
			else meta_unlocks_unsaid();
			const char *what[6];
			int n = meta_unlocked(what, 6);
			bool said = false, fresh = (profile.setup_new & SETUP_NEW_PARTNER) != 0;
			for (int k = 0; k < n; ++k) said |= !strcmp(what[k], "a virus partner");
			CHECK(said == (!pass && cases[i].said) && fresh == (!pass && cases[i].fresh), "partner news: case %u, end %d: said %d, NEW %d", i, pass, said, fresh);
		}
		CHECK(!cases[i].card || (profile.btlr_card & BTLR_CARD_HELD), "partner news: the card gone with the run");
	}
	memset(&data_blob, 0, sizeof data_blob);
	profile = keep;
	run = run_keep;
}

static void test_battle_data(void) {
	Profile keep = profile;
	Run run_keep = run;
	memset(&profile, 0, sizeof profile);
	run.seed = 11;
	battle_data_begin(11);
	for (int i = 0; i < DATA_COMPLETE - 1; ++i) battle_data_deleted(1, 0);
	battle_data_deleted(40, 4);
	CHECK(battle_data_count(1) == DATA_COMPLETE - 1 && !battle_data_complete(1) && battle_data_versions(1) == 1 && battle_data_versions(40) == 0x10 &&
		!battle_data_families_complete() && !profile.data_count[1], "battle data: a run's deletions wait in its tally, %d of family 1", battle_data_count(1));
	battle_data_deleted(1, 2);
	CHECK(battle_data_complete(1) && battle_data_versions(1) == 5 && battle_data_families_complete() == 1, "battle data: complete at %d of any version, its versions those deleted (%02x)",
		DATA_COMPLETE, battle_data_versions(1));
	battle_data_deleted(0, 0);
	battle_data_deleted(DATA_FAMILIES, 0);
	battle_data_deleted(2, DATA_VERSIONS);
	CHECK(!battle_data_count(0) && !battle_data_count(DATA_FAMILIES) && !battle_data_count(2), "battle data: no family 0, none past the last, no version past the Rares");
	/* (a checkpoint, two battles more, then the checkpoint again: the two are gone) */
	battle_data_save();
	battle_data_deleted(1, 1);
	battle_data_deleted(1, 1);
	run.seed = 11;
	battle_data_load(11);
	CHECK(battle_data_count(1) == DATA_COMPLETE && battle_data_versions(1) == 5, "battle data: a CONTINUE counts from its checkpoint (%d)", battle_data_count(1));
	int completed = battle_data_run_end();
	CHECK(completed == 1 && profile.data_count[1] == DATA_COMPLETE && profile.data_versions[1] == 5 && profile.data_count[40] == 1 && profile.data_versions[40] == 0x10,
		"battle data: the run's end puts its tally in the profile, %d families completed", completed);
	CHECK(battle_data_count(1) == DATA_COMPLETE && !battle_data_run_end() && profile.data_count[1] == DATA_COMPLETE, "battle data: counted once, the tally gone with the run");
	/* (a run left without its end: its checkpoint's tally joins the profile as the next run begins, once) */
	run.seed = 12;
	battle_data_begin(12);
	for (int i = 0; i < 3; ++i) battle_data_deleted(40, 0);
	battle_data_save();
	battle_data_deleted(40, 0);
	run.seed = 13;
	battle_data_begin(13);
	CHECK(profile.data_count[40] == 4 && profile.data_versions[40] == 0x11 && battle_data_count(40) == 4, "battle data: a run left without its end, counted to its checkpoint (%d)", profile.data_count[40]);
	run.seed = 14;
	battle_data_begin(14);
	CHECK(profile.data_count[40] == 4, "battle data: and once (%d)", profile.data_count[40]);
	/* (a tally of another run is no CONTINUE's) */
	battle_data_deleted(40, 0);
	battle_data_save();
	run.seed = 15;
	battle_data_load(15);
	CHECK(battle_data_count(40) == 4, "battle data: another run's tally is not this one's (%d)", battle_data_count(40));
	profile.data_count[7] = 250;
	run.seed = 16;
	battle_data_begin(16);
	for (int i = 0; i < 10; ++i) battle_data_deleted(7, 3);
	CHECK(battle_data_count(7) == 255 && !battle_data_run_end() && profile.data_count[7] == 255, "battle data: a count stops at 255");
	/* (the Battle Lab: sent as a run ends with the data on DATA_LAB_OPENS families complete, said once; a later run's
	 * families said by their count) */
	memset(&profile, 0, sizeof profile);
	memset(&data_blob, 0, sizeof data_blob);
	run.seed = 21;
	battle_data_begin(21);
	for (int f = 1; f < DATA_LAB_OPENS; ++f)
		for (int i = 0; i < DATA_COMPLETE; ++i) battle_data_deleted(f, 0);
	meta_run_over(false);
	const char *said_now[6];
	int nsaid_now = meta_unlocked(said_now, 6);
	bool lab_said = false;
	for (int i = 0; i < nsaid_now; ++i) lab_said |= !strcmp(said_now[i], "the Battle Lab");
	CHECK(!profile.lab_sent && !lab_said, "battle lab: not sent with %d families' data complete", DATA_LAB_OPENS - 1);
	run.seed = 22;
	battle_data_begin(22);
	for (int i = 0; i < DATA_COMPLETE; ++i) battle_data_deleted(DATA_LAB_OPENS, 0);
	meta_run_over(false);
	nsaid_now = meta_unlocked(said_now, 6);
	for (int i = 0; i < nsaid_now; ++i) lab_said |= !strcmp(said_now[i], "the Battle Lab");
	CHECK(profile.lab_sent == 1 && lab_said, "battle lab: sent and said as a run ends with %d families' data complete", DATA_LAB_OPENS);
	run.seed = 23;
	battle_data_begin(23);
	for (int i = 0; i < DATA_COMPLETE; ++i) battle_data_deleted(40, 1);
	meta_run_over(false);
	nsaid_now = meta_unlocked(said_now, 6);
	bool again = false, counted = false;
	for (int i = 0; i < nsaid_now; ++i) { again |= !strcmp(said_now[i], "the Battle Lab"); counted |= !strcmp(said_now[i], "battle data on 1 family"); }
	CHECK(!again && counted, "battle lab: said once; a later run's complete family by its count");
	run = run_keep;
	memset(&data_blob, 0, sizeof data_blob);
	profile = keep;
}

/* The Battle Lab's builder's words (docs/game/battle-lab.md): how a test
 * battle ended, its time as BN6's RESULT sets one, in the information
 * box's three lines. */
static void test_lab_text(void) {
	char s[96];
	LabResult won = { .end = LAB_WON, .frames = 760, .bust = 9, .hp_lost = 20 }, best = { .end = LAB_WON, .frames = 3600 + 30, .bust = 11 };
	LabResult fell = { .end = LAB_DELETED, .frames = 1966 }, left = { .end = LAB_LEFT, .frames = 59, .hp_lost = 5 };
	lab_info_result(s, sizeof s, &won);
	CHECK(!strcmp(s, "0:12:66 Lv 9|HP -20."), "lab: a win's time and level, then the HP lost, a line each (%s)", s);
	lab_info_result(s, sizeof s, &best);
	CHECK(!strcmp(s, "1:00:50 Lv S|No HP lost."), "lab: level 11 is S, and no HP lost is said so (%s)", s);
	lab_info_result(s, sizeof s, &fell);
	CHECK(!strcmp(s, "Deleted at|0:32:76."), "lab: a deletion names its time (%s)", s);
	lab_info_result(s, sizeof s, &left);
	CHECK(!strcmp(s, "Left at|0:00:98."), "lab: a battle left (%s)", s);
	lab_info_set(s, sizeof s, 2, 11, 760, 0);
	CHECK(!strcmp(s, "0:12:66 Lv S|No HP lost."), "lab: a kept set's best, as a win reads (%s)", s);
	/* (the information box holds 13 letters a line: the longest win's lines are within it) */
	lab_info_set(s, sizeof s, 2, 10, 9 * 3600 + 59 * 60 + 59, 1200);
	CHECK(strchr(s, '|') && strchr(s, '|') - s <= 13 && strlen(strchr(s, '|') + 1) <= 13, "lab: a win's lines fit the information box (%s)", s);
	lab_info_set(s, sizeof s, 2, 0, 0, 0);
	CHECK(!strcmp(s, "No win yet."), "lab: a kept set without a win (%s)", s);
	lab_set_value(s, sizeof s, 1);
	CHECK(!strcmp(s, "1 foe"), "lab: a set's foes (%s)", s);
	lab_preset_words(s, sizeof s, 12);
	CHECK(!strcmp(s, "No.12"), "lab: a field preset (%s)", s);
	lab_set_words(s, sizeof s, 0);
	CHECK(!strcmp(s, "Set 1"), "lab: the first set (%s)", s);
	CHECK(!strcmp(lab_navi_word(0, 1), "EX") && !strcmp(lab_navi_word(1, 2), "V3") && !lab_navi_word(0, 3)[0],
		"lab: a Navi's versions");
	CHECK(!strcmp(lab_panel_name(9), "Conveyor up") && !strcmp(lab_panel_name(12), "Conveyor right") && !strcmp(lab_panel_name(13), "BN5 Lava") &&
		!strcmp(lab_panel_name(16), "BN4 Hole") && !lab_panel_name(17)[0] && !strcmp(lab_version_word(3), "SP"),
		"lab: the panels' and versions' names");
	/* (Navis: Team ProtoMan's are BN5's AI 1-6 and the Darkloids its 13-16, as a guardian's battle and HP are read) */
	CHECK(guardian_bn5_ai(GUARDIAN_TEAM_FIRST + 3) == BN5_NAVI_NAPALMMAN && guardian_bn5_ai(GUARDIAN_DARKLOID_FIRST) == BN5_NAVI_SHADEMAN &&
		guardian_bn5_ai(GUARDIAN_OLDER_FIRST) == BN5_NAVI_COLONEL && guardian_bn5_ai(1) == -1, "lab: BN5's AI index of its Navis here");
	/* (STAGE: another game's background or song after its game's tag, an area's second background numbered; a song kept
	 * as its game over its number, BN6's its number alone, as sets kept before the other games' songs hold them) */
	char a[32], b[32];
	lab_info_folder(a, sizeof a, true);
	lab_info_folder(b, sizeof b, false);
	CHECK(!strcmp(a, "The Lab's.|A edits it.") && !strcmp(b, "MegaMan's own."), "lab: whose folder a test battle is fought with (%s, %s)", a, b);
	lab_stage_words(s, sizeof s, "BN5", "Oran Area", false);
	lab_stage_words(a, sizeof a, "", "Central", true);
	lab_stage_words(b, sizeof b, "", "Central", false);
	CHECK(!strcmp(s, "BN5 Oran Area") && !strcmp(a, "Central 2") && !strcmp(b, "Central"), "lab: the stage's names (%s, %s, %s)", s, a, b);
	CHECK(LAB_SONG(0, 0x15) == 0x15 && LAB_SONG_GAME(LAB_SONG(2, 0x12)) == 2 && LAB_SONG_NUMBER(LAB_SONG(2, 0x12)) == 0x12 && LAB_SONG(2, LAB_SONG_MOST) <= 255 &&
		!((NET_AREAS + XAREAS_MAX - 1) & LAB_AREA_SECOND), "lab: a set's song and area bytes hold every game's");
}

/* The Recovery Mr.Prog's half patch, its amount set again in place (a
 * CONTINUE builds the layer before its state holds MegaMan's max HP, and
 * the patch gave 1 HP, session 77): the bytes ta_heal_bytes writes at the
 * HealSpot are those a build with that amount writes, every byte after them
 * where it was; a heal to full (the guardian's layer, the Heals helper's)
 * has no amount to set. */
static void test_heal_again(void) {
	static TextArchive a, b;
	for (int vow = 0; vow < 2; ++vow)
		for (int amount = 1; amount <= 9999; amount = amount * 10 + 7) {
			HealSpot sa, sb;
			ta_begin(&a);
			ta_say(&a, FACE_PROG, "BEFORE");
			ta_heal(&a, 2, 0x1451, 0x1464, 1, vow, &sa);
			ta_say(&a, FACE_PROG, "AFTER");
			ta_begin(&b);
			ta_say(&b, FACE_PROG, "BEFORE");
			ta_heal(&b, 2, 0x1451, 0x1464, amount, vow, &sb);
			ta_say(&b, FACE_PROG, "AFTER");
			CHECK(sa.amount_at > 0 && sa.got_at > sa.amount_at && sa.amount_at == sb.amount_at && sa.got_at == sb.got_at,
				"heal: %d HP's amount at %d and %d, 1 HP's at %d and %d", amount, sb.amount_at, sb.got_at, sa.amount_at, sa.got_at);
			CHECK(a.len == b.len && a.n == b.n && !memcmp(a.off, b.off, sizeof a.off), "heal: %d HP's script is not 1 HP's length", amount);
			if (sa.amount_at < 0 || a.len != b.len) continue;
			uint8_t amt[2], got[HEAL_GOT_LEN];
			ta_heal_bytes(amount, amt, got);
			memcpy(a.buf + sa.amount_at, amt, sizeof amt);
			memcpy(a.buf + sa.got_at, got, sizeof got);
			CHECK(!memcmp(a.buf, b.buf, (size_t)a.len), "heal: 1 HP set again to %d is not the patch built with %d%s", amount, amount, vow ? " (a vow)" : "");
			CHECK(b.buf[sb.amount_at - 2] == 0xFB && b.buf[sb.amount_at - 1] == 0x08 && (b.buf[sb.amount_at] | b.buf[sb.amount_at + 1] << 8) == amount,
				"heal: the amount's place is not ts_start_heal's");
		}
	for (int amount = -1; amount <= 0; ++amount) {
		HealSpot s = { 5, 5 };
		ta_begin(&a);
		ta_heal(&a, 0, 0x1451, 0x1464, amount, false, &s);
		CHECK(s.amount_at < 0 && s.got_at < 0, "heal: a heal to full (%d) has an amount to set", amount);
	}
}

/* Whether script `k` of `t` asks whether shop `shop` has stock left
 * (ts_check_shop_stock) before it opens its screen, by itself or by a
 * script it goes on to (ts_check_flag's) */
static bool shop_checked_first(const TextArchive *t, int k, int shop, int depth) {
	int end = k + 1 < t->n ? t->off[k + 1] : t->len;
	for (int i = t->off[k]; i < end; ++i) {
		const uint8_t *b = t->buf + i;
		if (i + 4 < end && b[0] == 0xEF && b[1] == 0x22 && b[2] == shop) return true;
		/* (the Order Service's: the engine's flag of what its list can order) */
		if (shop == SHOP_ORDER && i + 5 < end && b[0] == 0xEF && b[1] == 0x00 && (b[2] | b[3] << 8) == ORDER_NONE_FLAG) return true;
		if (i + 2 < end && b[0] == 0xFB && b[1] == 0x05 && b[2] == shop) return false;
		/* (a flag's jump to a script that opens it: the "again" greeting's) */
		if (i + 5 < end && b[0] == 0xEF && b[1] == 0x00 && b[4] < t->n && b[4] != k && depth < 4) {
			int to = b[4], to_end = to + 1 < t->n ? t->off[to + 1] : t->len;
			for (int j = t->off[to]; j + 2 < to_end; ++j)
				if (t->buf[j] == 0xFB && t->buf[j + 1] == 0x05 && t->buf[j + 2] == shop) return false;
		}
	}
	return true;
}

/* Issue #929: no shop's screen opens on an empty list. A dealer's, a
 * vendor's and a counter's script ask BN6 whether the shop has stock left
 * before its screen, and say their sold-out line where it has none. */
static void test_shops_checked(void) {
	static TextArchive t;
	for (int told = -1; told <= 0; ++told) {
		ta_begin(&t);
		int i = ta_shop(&t, 0, FACE_NAVI, "Need chips?", told < 0 ? NULL : "Back again?", "Sold out!", told < 0 ? -1 : 0x1460);
		CHECK(!t.full && shop_checked_first(&t, i, 0, 0), "shops: a dealer's list opened without its stock asked first%s", told < 0 ? "" : " (again)");
	}
	for (int closed = -1; closed <= 0; ++closed) {
		ta_begin(&t);
		int i = ta_counter(&t, 0x12, FACE_PROG, "Welcome!", closed < 0 ? -1 : 0x146B, "Closed!", "Sold out!");
		CHECK(!t.full && shop_checked_first(&t, i, 0x12, 0), "shops: a counter's list opened without its stock asked first");
	}
}

/* The encounter groups' templates and their filling (groups.h;
 * docs/game/progression/encounter-groups.md): a pool of five families
 * made up here, no ROM */
typedef struct { int n; GroupFill g[8]; } Fills;
static void fills_keep(const GroupFill *g, void *ctx) {
	Fills *f = ctx;
	if (f->n < 8) f->g[f->n] = *g;
	++f->n;
}

static void test_carriers(void) {
	GroupFam pool[3] = { 0 };
	for (int i = 0; i < 3; ++i) {
		pool[i].family = (int16_t)(i + 1);
		pool[i].pressure = 20;
		pool[i].ver[0] = (GroupVer){ (int16_t)(1 + i), (int16_t)(40 + i * 10), 10, 0 };
	}
	GroupLimits l = { { 90, 110, 30 }, { 0, 0, 0 }, 0, 1, 2000, GROUP_NO_COST };
	GroupFill g;
	CHECK(group_carriers(pool, 3, &l, 7, &g) && g.n == 3 && g.fam[0] != g.fam[1] && g.fam[0] != g.fam[2] &&
		g.fam[1] != g.fam[2], "Crosstalk needs three distinct signals");
	l.band.hi = 109;
	CHECK(!group_carriers(pool, 3, &l, 7, &g), "Crosstalk offered a pair over the HP cap");
	l.band.hi = 110;
	l.pressure = 39;
	CHECK(!group_carriers(pool, 3, &l, 7, &g), "Crosstalk offered a pair over the pressure cap");
}

static void test_groups(void) {
	CHECK(group_lean(0, 0, 0) == GROUP_FREE && group_lean(1, 0, 4) == GROUP_BACK && group_lean(3, 1, 1) == GROUP_FRONT &&
		group_lean(1, 3, 1) == GROUP_FREE && group_lean(2, 0, 2) == GROUP_BACK && group_lean(2, 2, 1) == GROUP_FRONT,
		"groups: a family's lean from its placements");
	FamilyMask m = FAMILY_MASK_NONE, o = FAMILY_MASK_NONE;
	family_mask_add(&m, 0);
	family_mask_add(&m, 128);
	CHECK(!family_mask_any(m), "groups: no family 0 nor one past the mask");
	family_mask_add(&m, 5);
	family_mask_add(&m, 64);
	family_mask_add(&o, 127);
	CHECK(family_mask_has(m, 5) && family_mask_has(m, 64) && !family_mask_has(m, 63) && !family_mask_meet(m, o), "groups: a family's bit past the 64th");
	family_mask_add(&o, 64);
	family_mask_join(&m, o);
	CHECK(family_mask_meet(m, o) && family_mask_has(m, 127), "groups: masks that meet, and joined");

	/* (a front-row fire one, a back-row aqua one, a roamer of BN5's that breaks panels, one of BN4's never measured, a late one) */
	const GroupVer none = { -1, 0, 0, 0 };
	GroupFam pool[5] = {
		{ 1, 0, GROUP_FRONT, 0, 0, 60, { { 10, 40, 10, ELEM_FIRE }, { 11, 80, 20, ELEM_FIRE }, none, none, none, none } },
		{ 2, 0, GROUP_BACK, 0, 0, 40, { { 20, 50, 10, ELEM_AQUA }, { 21, 90, 30, ELEM_AQUA }, none, none, none, none } },
		{ 33, 1, GROUP_FREE, 0, GROUP_BREAKS, 100, { { 0x230, 60, 30, 0 }, { 0x231, 70, 40, 0 }, none, none, none, none } },
		{ 64, 2, GROUP_FREE, 0, 0, -1, { { 0x310, 50, 10, 0 }, none, none, none, none, none } },
		{ 3, 0, GROUP_FREE, 2, 0, 10, { { 30, 50, 10, 0 }, none, none, none, none, none } },
	};
	GroupLimits l = { { 90, 160, 30 }, { 0, 1, 1 }, 0, GROUP_NETS_ALL, 220, GROUP_NO_COST };
	CHECK(group_in_pool(&pool[0], &l) && group_in_pool(&pool[2], &l) && group_in_pool(&pool[3], &l) && !group_in_pool(&pool[4], &l),
		"groups: the pool keeps to the stage reached");
	l.nets = 1;
	CHECK(group_in_pool(&pool[0], &l) && !group_in_pool(&pool[2], &l) && !group_in_pool(&pool[3], &l), "groups: ... and to the nets present");
	l.nets = GROUP_NETS_ALL;

	Fills f = { 0, { { 0 } } };
	CHECK(group_fillings(pool, 5, &l, GROUP_WALL, fills_keep, &f) == 1 && f.n == 1 && f.g[0].n == 2 && f.g[0].fam[0] == 0 && f.g[0].fam[1] == 1 &&
		f.g[0].ver[0] == 0 && f.g[0].ver[1] == 0 && f.g[0].hp == 90 && f.g[0].pressure == 100,
		"groups: the wall and its artillery at the act's version (HP %d, pressure %d)", f.g[0].hp, f.g[0].pressure);
	/* (a version higher: the most HP inside the band, 130 two ways, the first kept; its pressure by its hit) */
	l.top[0] = 1;
	f.n = 0;
	CHECK(group_fillings(pool, 5, &l, GROUP_WALL, fills_keep, &f) == 1 && f.g[0].ver[0] == 0 && f.g[0].ver[1] == 1 && f.g[0].hp == 130 && f.g[0].pressure == 180,
		"groups: the versions that fill the band (versions %d %d, HP %d, pressure %d)", f.g[0].ver[0], f.g[0].ver[1], f.g[0].hp, f.g[0].pressure);
	/* (the third limit: under a cap of 150 both ways to 130 press too hard, the group falls back to 90) */
	l.pressure = 150;
	f.n = 0;
	CHECK(group_fillings(pool, 5, &l, GROUP_WALL, fills_keep, &f) == 1 && f.g[0].hp == 90 && f.g[0].pressure == 100,
		"groups: the pressure cap holds a group under the band's top (HP %d, pressure %d)", f.g[0].hp, f.g[0].pressure);
	l.pressure = 90;
	CHECK(group_fillings(pool, 5, &l, GROUP_WALL, NULL, NULL) == 0, "groups: ... and leaves none where every version presses past it");
	l.pressure = 220;
	l.top[0] = 0;

	f.n = 0;
	CHECK(group_fillings(pool, 5, &l, GROUP_CLASH, fills_keep, &f) == 1 && f.g[0].fam[0] == 0 && f.g[0].fam[1] == 1,
		"groups: fire beside aqua clash, the pair once");
	CHECK(group_fillings(pool, 5, &l, GROUP_ONE_ELEMENT, NULL, NULL) == 0 && group_fillings(pool, 5, &l, GROUP_SUMMONER, NULL, NULL) == 0,
		"groups: no two of one element here, and no summoner");
	/* (three of one: 120 and 150 in the band, the roamer's 180 past it) */
	f.n = 0;
	CHECK(group_fillings(pool, 5, &l, GROUP_SWARM, fills_keep, &f) == 2 && f.g[0].n == 3 && f.g[0].fam[2] == 0 && f.g[0].hp == 120 && f.g[0].pressure == 180 &&
		f.g[1].fam[0] == 1 && f.g[1].hp == 150, "groups: a swarm is three of one family");
	/* (a family never measured stands in no group: the nets meet once it is) */
	CHECK(group_fillings(pool, 5, &l, GROUP_NETS_MEET, NULL, NULL) == 0, "groups: an unmeasured family fills nothing");
	pool[3].pressure = 20;
	f.n = 0;
	CHECK(group_fillings(pool, 5, &l, GROUP_NETS_MEET, fills_keep, &f) == 1 && f.g[0].hp == 110 && f.g[0].pressure == 120 &&
		pool[f.g[0].fam[0]].net != pool[f.g[0].fam[1]].net, "groups: a roamer of each of two nets");
	CHECK(group_fillings(pool, 5, &l, GROUP_PANEL_WAR, NULL, NULL) == 1, "groups: the panel breaker and a roamer");
	/* (the front, the back and a roamer: 40 + 50 + 50 with BN4's roamer, 150 with BN5's) */
	f.n = 0;
	CHECK(group_fillings(pool, 5, &l, GROUP_PINCER, fills_keep, &f) == 2 && f.g[0].n == 3 && f.g[0].hp == 150 && f.g[1].hp == 140, "groups: a pincer's three roles");

	GroupFill a, b;
	CHECK(group_pick(pool, 5, &l, GROUP_SWARM, 7, &a) && group_pick(pool, 5, &l, GROUP_SWARM, 7, &b) && a.fam[0] == b.fam[0] && a.hp == b.hp &&
		!group_pick(pool, 5, &l, GROUP_SUMMONER, 7, &a), "groups: one roll, one group; none of a template nothing fills");
	int seen = 0;
	for (uint32_t roll = 0; roll < 64; ++roll) {
		CHECK(group_pick(pool, 5, &l, GROUP_SWARM, roll, &a), "groups: a swarm picked on roll %u", (unsigned)roll);
		seen |= 1 << a.fam[0];
	}
	CHECK(seen == (1 | 2 | 8), "groups: every filling is picked by some roll (%d)", seen);   /* (BN4's roamer too, since measured) */
	seen = 0;
	for (uint32_t roll = 0; roll < 256; ++roll)
		if (group_pick_any(pool, 5, &l, roll, &a)) seen |= 1 << a.template;
	CHECK(seen == (1 << GROUP_WALL | 1 << GROUP_PANEL_WAR | 1 << GROUP_CLASH | 1 << GROUP_PINCER | 1 << GROUP_SWARM | 1 << GROUP_NETS_MEET),
		"groups: any template the pool fills, and no other (%#x)", (unsigned)seen);

	Encounter e = { 0 };
	CHECK(group_fillings(pool, 5, &l, GROUP_WALL, fills_keep, &(Fills){ 0, { { 0 } } }) == 1 && group_pick(pool, 5, &l, GROUP_WALL, 1, &a), "groups: the wall again");
	group_place(pool, &a, &e);
	CHECK(e.nfoes == 2 && e.foes[0].col == 3 && e.foes[0].row == 1 && e.foes[0].id == 10 && e.foes[1].col == 5 && e.foes[1].row == 0 && e.foes[1].id == 20 &&
		family_mask_has(e.from_families, 1) && family_mask_has(e.from_families, 2), "groups: the front in the first column, the back in the last");
	CHECK(group_pick(pool, 5, &l, GROUP_SWARM, 0, &a), "groups: a swarm to place");
	group_place(pool, &a, &e);
	CHECK(e.nfoes == 3 && e.foes[0].col == 3 && e.foes[1].col == 4 && e.foes[2].col == 5 && e.foes[0].row != e.foes[1].row && e.foes[1].row != e.foes[2].row,
		"groups: a swarm one a column");

	/* (the limits of an act: its band, the older nets a tier up, the pressure cap; a later cycle's by the band's growth) */
	GroupLimits first = group_limits(2, 0, GROUP_NETS_ALL), later = group_limits(CYCLE_LAYERS + 2, 0, GROUP_NETS_ALL);
	PacingBand band = pacing_band(2, false, false);
	CHECK(first.band.lo == band.lo && first.band.hi == band.hi && first.band.cap == band.cap && first.pressure == group_pressure_cap(0) &&
		first.top[1] == 2 * first.top[0] + 1 && first.top[2] == first.top[1], "groups: an act's limits");
	CHECK(later.pressure == first.pressure * later.band.cap / first.band.cap && later.pressure >= first.pressure, "groups: a later cycle's pressure cap by its band's");
	for (int act = 1; act < 6; ++act) CHECK(group_pressure_cap(act) > group_pressure_cap(act - 1), "groups: the pressure cap rises by act (%d)", act);
	CHECK(group_tags_count > 0 && group_tag(group_tags[0].net, group_tags[0].family) == &group_tags[0] && !group_tag(2, 1), "groups: the measured tags by net and family");
	for (int t = 0; t < GROUP_TEMPLATES; ++t) CHECK(group_template_name(t)[0] != '?', "groups: template %d has a name", t);
	CHECK(group_field_fair(0) && !group_field_fair(-1) && !group_field_fair(256), "groups: the plain field is fair to a group, no field past the table");

	/* (the cap on cost: what the fight costs, as its families' own costs add up by their hits; a family never fought
	 * stands in no group under it) */
	GroupFam dear[2] = {
		{ 1, 0, GROUP_FRONT, 0, 0, 10, { { 10, 50, 10, 0 }, { 11, 60, 20, 0 }, none, none, none, none }, 30 },
		{ 2, 0, GROUP_BACK, 0, 0, 10, { { 20, 50, 10, 0 }, none, none, none, none, none }, 20 },
	};
	GroupLimits capped = { { 90, 160, 30 }, { 1, 1, 1 }, 0, GROUP_NETS_ALL, 100000, 80 };
	f.n = 0;
	CHECK(group_fillings(dear, 2, &capped, GROUP_WALL, fills_keep, &f) == 1 && f.g[0].hp == 110 && f.g[0].cost == 30 * 2 + 20,
		"groups: a group's cost by its families' own and their hits (HP %d, cost %d)", f.g[0].hp, f.g[0].cost);
	capped.cost = 79;
	f.n = 0;
	CHECK(group_fillings(dear, 2, &capped, GROUP_WALL, fills_keep, &f) == 1 && f.g[0].hp == 100 && f.g[0].cost == 50,
		"groups: the cap on cost holds a version down (HP %d, cost %d)", f.g[0].hp, f.g[0].cost);
	capped.cost = 49;
	CHECK(group_fillings(dear, 2, &capped, GROUP_WALL, NULL, NULL) == 0, "groups: ... and leaves none that costs past it");
	dear[1].cost = -1;
	capped.cost = 1000;
	CHECK(group_fillings(dear, 2, &capped, GROUP_WALL, NULL, NULL) == 0, "groups: a family never fought fills nothing under a cap on cost");
	/* (several of one family: what they were measured to press and cost together, not one's numbers times theirs; three
	 * never fought, the one's times three) */
	GroupFam twin[1] = { { 1, 0, GROUP_FRONT, 0, 0, 10, { { 10, 40, 10, 0 }, none, none, none, none, none }, 0, { { 201, 91 }, { 0, 0 } } } };
	GroupLimits open_ = { { 0, 1000, 30 }, { 1, 1, 1 }, 0, GROUP_NETS_ALL, 100000, 1000 };
	GroupFill duo, trio;
	CHECK(group_same(twin, 0, 2, false, &open_, &duo) && duo.pressure == 200 && duo.cost == 90, "groups: two of a kind by their own measure (pressure %d, cost %d)",
		duo.pressure, duo.cost);
	CHECK(group_same(twin, 0, 3, false, &open_, &trio) && trio.pressure == 30 && trio.cost == 0, "groups: three never fought, one's times three");
	open_.cost = 80;
	CHECK(!group_same(twin, 0, 2, false, &open_, &duo) && group_same(twin, 0, 1, false, &open_, &duo), "groups: the cap on cost keeps two of them out, one in");
	GroupLimits act1 = group_limits_kind(2, 0, GROUP_NETS_ALL, GROUP_PLAIN), act3 = group_limits_kind(8, 0, GROUP_NETS_ALL, GROUP_EASED);
	CHECK(act1.cost == group_cost_cap(0) && act3.cost == group_cost_cap(2) * 2 / 3 && group_cost_cap(1) > group_cost_cap(0),
		"groups: an act's cap on cost, an eased battle's two thirds of it");
}

static void test_group_pairs(void) {
	const GroupVer none = { -1, 0, 0, 0 };
	Fills f = { 0, { { 0 } } };
	CHECK(group_pairs_count > 0, "groups: the pairs' pass has its pairs");
	for (int i = 0; i < group_pairs_count; ++i) {
		const GroupPair *p = &group_pairs[i];
		CHECK(p->family_a < p->family_b && (p->extra || p->cost) &&
			group_pair_extra(p->net_a, p->family_a, p->net_b, p->family_b) == p->extra &&
			group_pair_extra(p->net_b, p->family_b, p->net_a, p->family_a) == p->extra &&
			group_pair_cost(p->net_a, p->family_a, p->net_b, p->family_b) == p->cost &&
			group_pair_cost(p->net_b, p->family_b, p->net_a, p->family_a) == p->cost,
			"groups: measured pair %d and %d found in both orders", p->family_a, p->family_b);
		CHECK(!group_pair_extra(-1, p->family_a, p->net_b, p->family_b) &&
			!group_pair_cost(p->net_b, p->family_b, -1, p->family_a), "groups: a pair needs both matching nets");
	}
	/* (the first pair that presses harder, and the first that costs more: the table holds both kinds) */
	const GroupPair *gp = &group_pairs[0], *gc = &group_pairs[0];
	for (int i = 0; i < group_pairs_count && !gp->extra; ++i) gp = &group_pairs[i];
	for (int i = 0; i < group_pairs_count && !gc->cost; ++i) gc = &group_pairs[i];
	int extra = gp->extra;
	CHECK(extra > 0 && gc->cost > 0 && !group_pair_extra(gp->net_a, gp->family_a, gp->net_a, gp->family_a),
		"groups: both excesses measured, none with itself");
	/* (... which a group's predicted cost adds, by the larger of its two families' hits over their V1's) */
	GroupFam costly[2] = {
		{ gc->family_a, gc->net_a, GROUP_FRONT, 0, 0, 5, { { 10, 50, 10, 0 }, { 11, 60, 20, 0 }, none, none, none, none }, 10 },
		{ gc->family_b, gc->net_b, GROUP_BACK, 0, 0, 5, { { 20, 50, 10, 0 }, none, none, none, none, none }, 10 },
	};
	GroupLimits any = { { 90, 160, 30 }, { 1, 1, 1 }, 0, GROUP_NETS_ALL, 100000, 100000 };
	f.n = 0;
	CHECK(group_fillings(costly, 2, &any, GROUP_WALL, fills_keep, &f) == 1 && f.g[0].hp == 110 && f.g[0].cost == 10 * 2 + 10 + gc->cost * 2,
		"groups: a tagged pair's cost with its excess (%d, the excess %d)", f.g[0].cost, gc->cost);
	GroupFam two[2] = {
		{ gp->family_a, gp->net_a, GROUP_FRONT, 0, 0, 20, { { 10, 50, 10, 0 }, { 11, 60, 20, 0 }, none, none, none, none } },
		{ gp->family_b, gp->net_b, GROUP_BACK, 0, 0, 30, { { 20, 50, 10, 0 }, none, none, none, none, none } },
	};
	GroupLimits wide = { { 90, 160, 30 }, { 1, 1, 1 }, 0, GROUP_NETS_ALL, 100000, GROUP_NO_COST };
	f.n = 0;
	CHECK(group_fillings(two, 2, &wide, GROUP_WALL, fills_keep, &f) == 1 && f.g[0].hp == 110 && f.g[0].pressure == 20 * 2 + 30 + extra * 2,
		"groups: a tagged pair's pressure with its excess (%d, the excess %d)", f.g[0].pressure, extra);
	wide.pressure = 20 * 2 + 30 + extra * 2 - 1;
	f.n = 0;
	CHECK(group_fillings(two, 2, &wide, GROUP_WALL, fills_keep, &f) == 1 && f.g[0].hp == 100 && f.g[0].pressure == 50 + extra,
		"groups: ... which the cap holds a version down for (%d)", f.g[0].pressure);
}

/* The rebuilt Net needs both escorts with the same rear enemy, and
 * the opening version must fit the easy layer by itself. */
static void test_group_rebuild(void) {
	const GroupVer none = { -1, 0, 0, 0 };
	GroupFam pool[] = {
		{ 101, 0, GROUP_FRONT, 0, 0, 10, { { 1, 190, 20, 0 }, none, none, none, none, none } },
		{ 102, 0, GROUP_FREE, 0, GROUP_SHAPES, 15, { { 2, 205, 30, 0 }, none, none, none, none, none } },
		{ 103, 0, GROUP_BACK, 0, 0, 10, { { 3, 60, 10, 0 }, { 4, 220, 40, 0 }, none, none, none, none } },
		{ 104, 0, GROUP_BACK, 0, 0, 10, { { 5, 65, 10, 0 }, { 6, 215, 50, 0 }, none, none, none, none } },
	};
	Rebuild a = { 0 }, b = { 0 };
	FamilyMask met = FAMILY_MASK_NONE;
	family_mask_add(&met, 104);
	CHECK(!group_rebuild(pool, 4, 1, 1, 3, met, &a) && !group_rebuild(pool, 4, 23, 1, 3, met, &a), "rebuild: only the act after a Nest");
	CHECK(group_rebuild(pool, 4, 20, 1, 3, met, &a) && a.alone.fam[0] == 3 && a.alone.hp == 65, "rebuild: the family actually met, eased");
	CHECK(a.pair[0].fam[0] == 0 && a.pair[1].fam[0] == 1 && a.pair[0].fam[1] == 3 && a.pair[1].fam[1] == 3 &&
		a.pair[0].ver[1] == 1 && a.pair[1].ver[1] == 1, "rebuild: only the escort changes");
	CHECK(group_rebuild(pool, 4, 21, 1, 3, met, &b) && !memcmp(&a, &b, sizeof a), "rebuild: same fork after continuing");
	CHECK(group_rebuild(pool, 4, 40, 1, 3, met, &b) && b.pair[0].hp >= 400, "rebuild: deeper pair");
	pool[1].net = 1;
	CHECK(!group_rebuild(pool, 4, 20, 1, 3, met, &b), "rebuild: no fork with a missing escort");
	pool[0].tricks = GROUP_SHAPES;
	CHECK(!group_rebuild(pool, 4, 20, 1, 3, met, &b), "rebuild: a wall cannot be both choices");
}

/* This pool has one tactical choice, a wall and its artillery, with
 * two different fronts. The fifth family was never measured. */
static void test_group_endless(void) {
	const GroupVer none = { -1, 0, 0, 0 };
	GroupFam pool[] = {
		{ 101, 0, GROUP_FRONT, 0, 0, 10, { { 1, 100, 20, 0 }, none, none, none, none, none } },
		{ 102, 0, GROUP_FRONT, 0, 0, 10, { { 2, 120, 25, 0 }, none, none, none, none, none } },
		{ 103, 0, GROUP_BACK, 0, 0, 10, { { 3, 125, 30, 0 }, none, none, none, none, none } },
		{ 104, 0, GROUP_FREE, 0, 0, 10, { { 4, 105, 30, 0 }, none, none, none, { 5, 95, 10, 0 }, none } },
		{ 105, 0, GROUP_FREE, 0, 0, -1, { { 6, 200, 30, 0 }, none, none, none, none, none } },
	};
	EndlessFight f = { .seed = 3, .depth = 17, .nets = 1, .signature = -1 };
	GroupFill g = { 0 }, again = { 0 };
	CHECK(!group_endless_pick(pool, 5, &f, &g), "Endless: leave the first Net alone");
	f.depth = 20;
	CHECK(!group_endless_pick(pool, 5, &f, &g), "Endless: the first fight of a rebuild stays easy");
	f.index = 1;
	CHECK(group_endless_pick(pool, 5, &f, &g) && g.n == 3, "Endless: the second fight on the same layer has partners");
	f.index = 0;
	f.depth = 24;
	family_mask_add(&f.last, 102);
	CHECK(group_endless_pick(pool, 5, &f, &g) && g.n == 2 && g.fam[0] == 0 && g.fam[1] == 2, "Endless: a fresh front");
	f.promised = &g;
	f.depth = 40;
	CHECK(group_endless_pick(pool, 5, &f, &again) && again.n == 3 && again.fam[0] == 0 && again.fam[1] == 2 && again.fam[2] == 3,
		"Endless: the pair on the signal survives a reinforcement");
	f.promised = NULL;
	uint32_t state = rng_state();
	const int depths[] = { 200, 390, 941 };
	for (int k = 0; k < 3; ++k) {
		f.depth = depths[k];
		CHECK(group_endless_pick(pool, 5, &f, &g) && g.n == 3 && g.hp == 330 && g.ver[2] == 0,
			"Endless: native versions even past the last reachable HP target at %d", f.depth);
		CHECK(group_endless_pick(pool, 5, &f, &again) && !memcmp(g.fam, again.fam, sizeof g.fam) && !memcmp(g.ver, again.ver, sizeof g.ver),
			"Endless: the same fight on a reroll");
	}
	CHECK(state == rng_state(), "Endless: leave reward rolls alone");
	Foe rare = { .family = 104, .version = 4, .id = 5 };
	f.rare = &rare;
	CHECK(group_endless_pick(pool, 5, &f, &g) && g.n == 3 && g.ver[2] == 4 && g.hp == 320, "Endless: keep a rolled rare");
	pool[3].ver[4].hit = 30000;
	CHECK(!group_endless_pick(pool, 5, &f, &g), "Endless: never raise the hit cap to add a partner");
	f.rare = NULL;
	f.signature = 3;
	CHECK(group_endless_pick(pool, 5, &f, &g) && g.fam[2] == 3 && g.n == 3, "Endless: a signature with no pair still has its place");
	pool[0].tricks = pool[1].tricks = pool[2].tricks = GROUP_TOUGH;
	CHECK(!group_endless_pick(pool, 5, &f, &g), "Endless: no stacked walls even where strength would favour them");
}

/* An act's arc (group_arc.h): the signature by the share of the area's
 * own, its three beats and the Server's challenge, on the made-up pool */
static void test_group_arc(void) {
	const GroupVer none = { -1, 0, 0, 0 };
	GroupFam pool[5] = {
		{ 1, 0, GROUP_FRONT, 0, 0, 60, { { 10, 40, 10, ELEM_FIRE }, { 11, 80, 20, ELEM_FIRE }, none, none, none, none } },
		{ 2, 0, GROUP_BACK, 0, 0, 40, { { 20, 50, 10, ELEM_AQUA }, { 21, 90, 30, ELEM_AQUA }, none, none, none, none } },
		{ 33, 1, GROUP_FREE, 0, GROUP_BREAKS, 100, { { 0x230, 60, 30, 0 }, { 0x231, 70, 40, 0 }, none, none, none, none } },
		{ 64, 2, GROUP_FREE, 0, 0, 20, { { 0x310, 50, 10, 0 }, none, none, none, none, none } },
		{ 3, 0, GROUP_FREE, 2, 0, 10, { { 30, 50, 10, 0 }, none, none, none, none, none } },
	};
	ArcRules r = {
		{ { 90, 125, 30 }, { 0, 1, 1 }, 0, GROUP_NETS_ALL, 146, GROUP_NO_COST }, { { 90, 160, 30 }, { 0, 1, 1 }, 0, GROUP_NETS_ALL, 220, GROUP_NO_COST },
		{ { 130, 220, 40 }, { 1, 2, 2 }, 0, GROUP_NETS_ALL, 330, GROUP_NO_COST }, FAMILY_MASK_NONE, ARC_SHARE_OF, true,
	};
	family_mask_add(&r.home, 1);
	GroupArc a, b;
	CHECK(arc_home_share(0) == 9 && arc_home_share(1) == 6 && arc_home_share(2) == 4 && arc_home_share(3) == 3 && arc_home_share(4) < 0 && arc_home_share(6) < 0,
		"arc: the share of the area's own by act");
	/* (every run of the area's own: the one family of it; alone, one of it; its pair the back-row one;
	 * its constellation the pincer with both) */
	CHECK(group_arc_make(pool, 5, &r, 1, &a) && a.signature == 0 && a.home && a.beat[ARC_ALONE].template == GROUP_ALONE && a.beat[ARC_ALONE].n == 1 &&
		a.beat[ARC_ALONE].fam[0] == 0 && a.beat[ARC_ALONE].hp == 40 && a.beat[ARC_ALONE].pressure == 60, "arc: the signature alone, one of it (HP %d, pressure %d)",
		a.beat[ARC_ALONE].hp, a.beat[ARC_ALONE].pressure);
	CHECK(a.partner == 1 && a.beat[ARC_PAIR].n == 2 && a.beat[ARC_PAIR].hp == 90, "arc: its pair, and the partner (%d)", a.partner);
	CHECK(a.beat[ARC_CONSTELLATION].n == 3 && a.beat[ARC_CONSTELLATION].template == GROUP_PINCER && a.beat[ARC_CONSTELLATION].fam[0] == 0 &&
		a.beat[ARC_CONSTELLATION].fam[1] == 1, "arc: its constellation holds the partner too");
	CHECK(a.has_challenge && a.challenge.pressure >= a.beat[ARC_PAIR].pressure && a.challenge.pressure <= 330 && a.challenge.hp >= 130,
		"arc: the Server's is the hardest it stands in (HP %d, pressure %d)", a.challenge.hp, a.challenge.pressure);
	CHECK(group_arc_make(pool, 5, &r, 1, &b) && !memcmp(&a, &b, sizeof a), "arc: one roll, one arc");
	/* (no run of the area's own: another family; and where the area has none of the pool's, another all the same) */
	r.home_share = 0;
	CHECK(group_arc_make(pool, 5, &r, 1, &a) && a.signature != 0 && !a.home && a.beat[ARC_ALONE].fam[0] == a.signature, "arc: a signature from outside the area");
	r.home_share = ARC_SHARE_OF;
	r.home = FAMILY_MASK_NONE;
	CHECK(group_arc_make(pool, 5, &r, 1, &a) && !a.home, "arc: an area with none of the pool's takes another");
	/* (the deep: any family that can carry the act, each by some roll; the late one and none else left out) */
	r.home_share = -1;
	int seen = 0;
	for (uint32_t roll = 0; roll < 200; ++roll)
		if (group_arc_make(pool, 5, &r, roll, &a)) seen |= 1 << a.signature;
	CHECK(seen == 15, "arc: every family that can carry the act is a signature by some roll (%d)", seen);
	/* (a family with no pair carries no act) */
	CHECK(!group_arc_make(pool, 1, &r, 1, &a), "arc: no signature where nothing pairs");
	/* an act's arc is made at its first layer, whichever of its layers asks (a CONTINUE on its third): the same layer for
	 * all three, in the same act and cycle, and the Nest's its own */
	for (int d = 1; d <= 3 * CYCLE_LAYERS; ++d) {
		int at = group_arc_depth(d), in = (d - 1) % CYCLE_LAYERS;
		CHECK(at == d - (in < 18 ? in % 3 : 0) && pacing_act(at) == pacing_act(d) && pacing_loop(at) == pacing_loop(d),
			"arc: the layer the act's arc is made at, from layer %d (%d)", d, at);
	}
	/* ... so rules that change inside an act, as an older net's area's own families do by the layer, cannot move the
	 * signature: read at each layer they give other arcs (the fault of 0.21.0's first builds), read at group_arc_depth one */
	int moved = 0, held = 0;
	for (uint32_t seed = 1; seed <= 200; ++seed) {
		GroupArc by_layer[3], by_act[3];
		bool made = true;
		for (int d = 0; d < 3; ++d) {
			ArcRules at = r, first = r;
			/* (the area's own families by the layer: family 1 on its first, 2 on its second, 33 on its third) */
			static const int own[3] = { 1, 2, 33 };
			at.home = first.home = FAMILY_MASK_NONE;
			family_mask_add(&at.home, own[d]);
			family_mask_add(&first.home, own[group_arc_depth(4 + d) - 4]);
			at.home_share = first.home_share = 9;
			made &= group_arc_make(pool, 5, &at, seed * 2654435761u, &by_layer[d]) && group_arc_make(pool, 5, &first, seed * 2654435761u, &by_act[d]);
		}
		if (!made) continue;
		moved += by_layer[1].signature != by_layer[0].signature || by_layer[2].signature != by_layer[0].signature;
		held += by_act[1].signature == by_act[0].signature && by_act[2].signature == by_act[0].signature;
	}
	CHECK(moved > 0 && held == 200, "arc: the signature the act's alone, whichever layer asks (%d of 200 moved by the layer's rules, %d held by the act's)",
		moved, held);
}

static void test_relay(void) {
	Run before = run;
	int eligible = 0, relays = 0, guaranteed_ok = 0, cycles_free = 0, shared = 0;
	for (uint32_t s = 1; s <= 300; ++s) {
		memset(&run, 0, sizeof run);
		run.seed = s * 2654435761u;
		run.mode = s % 2 ? RUN_SHORT : RUN_ENDLESS;
		int in_cycle = 0, free_acts = 0;
		for (int d = 1; d <= CYCLE_LAYERS; ++d) {
			int p = (d - 1) % CYCLE_LAYERS, act = p / 3;
			/* (nor a Virus Battler's layer: his blue Mr.Prog and the Relay's
			 * stood a few panels apart, one read as the other doubled) */
			bool can = p < 18 && p % 3 == 0 && act >= 1 && (run.mode != RUN_SHORT || act <= 2) &&
				!run_glitch_at(d) && !run_tourney_at(d) && !layer_battler(d, LAYER_NORMAL);
			bool has = run_relay_at(d);
			CHECK(can || !has, "seed %u: relay on ineligible layer %d", (unsigned)s, d);
			if (has) { ++relays; ++in_cycle; }
			if (can) { ++eligible; ++free_acts; }
		}
		/* (nor with the Battler left out of the run: his layer stands the same without him) */
		run.extras_off = 1 << EXTRA_BATTLER;
		for (int d = 1; d <= CYCLE_LAYERS; ++d) shared += layer_battler(d, LAYER_NORMAL) && run_relay_at(d);
		run.extras_off = 0;
		if (run.mode == RUN_ENDLESS && free_acts) { ++cycles_free; guaranteed_ok += in_cycle >= 1; }
	}
	CHECK(relays > eligible / 5 && relays < (eligible * 2) / 3, "relay rate out of range (%d of %d)", relays, eligible);
	CHECK(cycles_free >= 140 && guaranteed_ok == cycles_free, "relay not guaranteed in every Endless cycle with a free act (%d/%d)", guaranteed_ok, cycles_free);
	CHECK(shared == 0, "the Relay on %d Battlers' layers with the Battler left out", shared);
	run = before;
}

int main(int argc, char **argv) {
	if (argc == 2 && !strcmp(argv[1], "--route-reads")) {
		test_home_words();
		test_fork_read();
		test_route_reads();
		printf("%d failed\n", failures);
		return failures != 0;
	}
	if (argc == 2 && !strcmp(argv[1], "--economy")) {
		test_economy();
		test_zenny();
		test_jobs();
		test_new_jobs();
		test_liberation_prize();
		printf("%d failed\n", failures);
		return failures != 0;
	}
	if (argc == 2 && !strcmp(argv[1], "--requests")) {
		test_jobs();
		test_new_jobs();
		failures += test_emblems(&test_weekly);
		printf("%d failed\n", failures);
		return failures != 0;
	}
	if (argc == 2 && !strcmp(argv[1], "--input")) {
		test_touch();
		test_padmap();
		printf("%d failed\n", failures);
		return failures != 0;
	}
	if (argc == 2 && !strcmp(argv[1], "--layer-make-hash")) {   /* (tools/layer_make.py: the record dev's workflow writes) */
		printf("%d 0x%08x\n", LAYER_MAKE, layer_make_hash());
		return 0;
	}
	if (argc >= 2 && !strcmp(argv[1], "--liberation-items")) return liberation_items(argc > 2 ? atoi(argv[2]) : 200);
	if (argc >= 2 && !strcmp(argv[1], "--liberation-made")) return liberation_made(argc > 2 ? atoi(argv[2]) : 100, argc > 3 && !strcmp(argv[3], "map"));
	if (argc >= 2 && !strcmp(argv[1], "--liberation-always")) {
		memset(&run, 0, sizeof run);
		run.seed = 0x11BE;
		for (int b = 0; b < BIOME_COUNT; ++b) run.boss_order[b] = (uint8_t)(1 + b % 16);
		int n = argc > 2 ? atoi(argv[2]) : 300;
		lib_check_always(n, argc > 3 ? lib_test_floor : NULL);
		printf("%d failed\n", failures);
		return failures != 0;
	}
	if (argc == 4 && !strcmp(argv[1], "--liberation-board")) return liberation_board_text((uint32_t)atoi(argv[2]), atoi(argv[3]));
	test_sha1();
	test_looks();
	test_nebula_earned();
	test_battle_data();
	test_virus_partner();
	test_partner_news();
	test_lab_text();
	test_heal_again();
	test_shops_checked();
	test_area_views();
	test_liberation_board();
	test_liberation_prize();
	test_liberation_team();
	test_liberation_floor();
	test_liberation_heal();
	test_jobs();
	test_new_jobs();
	failures += test_emblems(&test_weekly);
	test_economy();
	test_zenny();
	test_home_words();
	test_layer_flags();
	test_camp_words();
	test_lz77();
	test_pad_art();
	test_obstacle_crosses();
	test_generation();
	test_guardian_arenas();
	test_mouths();
	test_battler();
	test_layer_make();
	test_fork_read();
	test_route_reads();
	test_glitch();
	test_crosstalk();
	test_extras();
	test_seasons();
	test_bracket_draw();
	test_layouts_build();
	test_plate_measure();
	test_robot_strings();
	test_toyrobo_stations();
	test_streets();
	test_street_entrances();
	test_street_layouts();
	test_seaside();
	test_plate_ring();
	test_plate_slab();
	test_hub_rings();
	test_hub_crossings();
	test_plate_layouts();
	test_identity();
	test_arrivals();
	test_stairs();
	test_arrow();
	test_kept_walk();
	test_arrow_areas();
	test_arrow_mouths();
	test_guardian_gone();
	test_walks();
	test_way_links();
	test_way_shapes();
	test_navicust();
	test_xprograms();
	test_depth_plan();
	test_pacing();
	test_town_moves();
	test_talk();
	test_touch();
	test_padmap();
	test_fast_forward();
	test_feel();
	test_xsong();
	test_audio_pace();
	test_sound_filter();
	test_sound_mgba();
	test_sound_output();
	test_sound_levels();
	test_recordings();
	test_jukebox_songs();
	test_library_pages();
	test_archive();
	test_settings_line();
	test_lcd_frame();
	test_letters();
	test_thumb_bl();
	test_thumb_block();
	test_battle_rng();
	test_thumb_imm();
	test_thumb_veneers();
	test_xvirus_recipe();
	test_xvirus_cangard();
	test_xvirus_static();
	test_soulcode_shared();
	test_xnavi_static();
	test_free_space();
	test_chip_ai_rooms();
	test_claims();
	test_xvirus_dispatch();
	test_xvirus_moved();
	test_xvirus_generated();
	test_xvirus_shims();
	test_enemy_moved();
	test_qr();
	failures += test_backup();
	failures += test_paint();
	failures += test_voxel();
	failures += test_stereo();
	failures += test_update();
	failures += test_den();
	failures += test_duty_tab();
	failures += test_programs();
	failures += test_chip_power();
	failures += test_chip_worth();
	failures += test_cartridge();
	failures += test_games(&kit, &test_weekly);
	failures += test_train(&kit);
	failures += test_ds_song();
	failures += test_discord();
	failures += test_keynote(check_talk);
	failures += test_mom(check_talk);
	failures += test_other(check_breath);
	failures += test_dream(check_breath);
	failures += test_transfer_code();
	failures += test_rom_file();
	failures += test_rom_spare();
	failures += test_frame_pace();
	test_launcher();
	test_bug_cause();
	test_xnavi();
	test_all_star();
	test_preset_nine();
	test_beast();
	test_folders();
	test_xchips();
	test_xtext();
	test_name_cells();
	test_chip_code();
	test_chip_art_room();
	test_chip_actor_states();
	test_chip_entry();
	test_chip_registry();
	test_chip_records();
	test_chips_image();
	test_soulkinds();
	test_soul_lights();
	test_darkchips();
	test_forms_pay();
	test_rom_pages();
	test_super_bosses();
	test_npc_sprite();
	test_analytics();
	test_analytics_online();
	test_visitors();
	test_groups();
	test_group_pairs();
	test_carriers();
	test_group_arc();
	test_group_rebuild();
	test_group_endless();
	test_relay();
	/* AreaGrab's search (grab_search.h): BN6 walks against the grabber's facing first, then with it; lost where it leaves
	 * the field walking with it, whichever side grabs and whichever way it is turned (a Surrounded field's L and R) */
	CHECK(!grab_search_lost(-1, 0, 0) && grab_search_lost(1, 0, 0), "grab: MegaMan's search, lost once it has walked forward off the field");
	CHECK(!grab_search_lost(1, 1, 0) && grab_search_lost(-1, 1, 0), "grab: an enemy's search, lost once it has walked its own way off the field");
	CHECK(!grab_search_lost(1, 0, 1) && grab_search_lost(-1, 0, 1) && !grab_search_lost(-1, 1, 1) && grab_search_lost(1, 1, 1),
		"grab: a search by one turned round (Surrounded's L or R)");
	/* A foe's facing after a move (moved_facing.h, issue #987): on a Surrounded field, as BN5's 0x08104B96, the left pair
	 * faces right and the right pair left, whichever side it came from; BN6's own fields left as BN6 leaves them */
	CHECK(moved_facing_flip(BN6_SIDES_SURROUNDED, 1, 1) == 1 && moved_facing_flip(BN6_SIDES_SURROUNDED, 1, 2) == 1,
		"moved facing: a foe on the left pair faces right, toward MegaMan");
	CHECK(moved_facing_flip(BN6_SIDES_SURROUNDED, 1, 5) == 0 && moved_facing_flip(BN6_SIDES_SURROUNDED, 1, 6) == 0,
		"moved facing: a foe on the right pair faces left, as BN6's own");
	CHECK(moved_facing_flip(0x31, 1, 1) == 1, "moved facing: BN5's other Surrounded patterns the same");
	CHECK(moved_facing_flip(BN6_SIDES_PLAIN, 1, 1) < 0 && moved_facing_flip(BN6_SIDES_WIDE, 1, 5) < 0 && moved_facing_flip(BN6_SIDES_NARROW, 1, 3) < 0,
		"moved facing: BN6's own fields, as BN6 leaves them");
	/* MegaMan's side's aim turned round (turned_aim.h, issue #838): a row's search from its own column and the way toward
	 * the enemy as it faces, where the field is none of BN6's three plain ones; a plain field's, and every foe's, as BN6's */
	CHECK(turned_aim_mends(BN6_SIDES_SURROUNDED, 0) && turned_aim_mends(0x31, 0), "turned aim: MegaMan's between two enemy sides, from his column");
	CHECK(!turned_aim_mends(BN6_SIDES_SURROUNDED, 1), "turned aim: a foe's on a Surrounded field, from the edge behind it as BN6's");
	CHECK(!turned_aim_mends(BN6_SIDES_PLAIN, 0) && !turned_aim_mends(BN6_SIDES_WIDE, 0) && !turned_aim_mends(BN6_SIDES_NARROW, 0),
		"turned aim: BN6's own fields, as BN6's");
	/* The player's chips' look-ups (chip_targets.h, issue #523): a moved family read as BN6's first virus, inside every
	 * viruses' range BN6's chips ask for and no Navis'; a moved Navi, BN5's or BN4's, as its first Navi; BN6's own as they are */
	CHECK(chip_targets_name(XV_FIRST_ID) == CHIP_TARGETS_VIRUS && chip_targets_name(XV_FIRST_ID + XV_FAMILIES * XV_VERSIONS - 1) == CHIP_TARGETS_VIRUS &&
		chip_targets_name(0x212) == CHIP_TARGETS_VIRUS, "chip_targets: the moved families' ids, viruses (Bugtank's 0x212 among them)");
	CHECK(chip_targets_name(XN_FIRST_ID) == CHIP_TARGETS_NAVI && chip_targets_name(XN_IDS_END - 1) == CHIP_TARGETS_NAVI &&
		chip_targets_name(XN_BN4_FIRST_ID) == CHIP_TARGETS_NAVI && chip_targets_name(XN_MORE_IDS_END - 1) == CHIP_TARGETS_NAVI &&
		chip_targets_name(0x1D8) == CHIP_TARGETS_NAVI && chip_targets_name(0x384) == CHIP_TARGETS_NAVI,
		"chip_targets: the moved Navis' ids, Navis (ToadMan's 0x1D8, BN4's GutsMan's 0x384)");
	CHECK(chip_targets_name(0x01) == 0x01 && chip_targets_name(0xAE) == 0xAE && chip_targets_name(0x100) == 0x100 &&
		chip_targets_name(0x1C3) == 0x1C3 && chip_targets_name(XV_IDS) == XV_IDS, "chip_targets: BN6's own ids, and one past the moved, as they are");
	CHECK(CHIP_TARGETS_VIRUS <= 0xAE && CHIP_TARGETS_NAVI > 0xBA && CHIP_TARGETS_NAVI >= 0x100 && CHIP_TARGETS_NAVI <= 0x1C3,
		"chip_targets: the stand-ins inside AquaNdl's and YoYo's ranges of their kind, outside the other's");
	/* (last: it pairs BN5's chips with BN6's for the rest of the process, and test_xchips reads them unpaired) */
	failures += test_dark_prizes();
	failures += test_battle_field();
	if (failures) { printf("%d check(s) failed\n", failures); return 1; }
	printf("all core checks passed\n");
	return 0;
}
