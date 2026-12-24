#include "rom.h"

#include "net.h"   /* LOOK_* */
#include "bn4.h"   /* BN4_GROUP_* */
#include "bn5.h"   /* BN5_NAVI_* */
#include "rom_file.h"
#include "rom_blue.h"
#include "bn5_ds.h"

#include <dirent.h>
#include <sys/stat.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

Rom R;

/* (an area's looks, bit per LOOK_*) */
#define L(look) (1u << LOOK_##look)
static const NetAreaDef gregar_areas[NET_AREAS] = {
	{ 0x90, 0, 0x100018, 0x0040, false, 0x13, 0x90, 0, 3, { { 0x90, 1 } }, .counter = { 0x94, 2, -300, -144 }, .looks = L(TREE) | L(SIGN), .pad_hues = 0x0040 },     /* Central Area 1 (its framed pads, their blue recess, cut whole); battles of Central 1-3; the Net Dealer's capsule is Sky Area 3's, in the same tiles as Central Area 2's (bank 3), in Central's colours */
	{ 0x91, 0, 0x2040, 0x0006, false, 0x11, 0x91, 0, 3, { { 0x91, 1 }, { 0x91, 2 } }, .counter = { 0x94, 2, -300, -144 }, .looks = L(BBS) | L(SIGN), .pad_hues = 0x0006, .host = 2, .skip_styles = 0x8C00, .leads = 3, .split_floors = true },     /* Seaside Area 1 (its framed pads, their yellow recess, cut whole); Seaside 1-3 (and their colours: TILES_MORE_COLOURS, Seaside 2 and 3's yellow panels are its second floor's only fields); its layers in Seaside Area 2's slot (Area 1 draws sprites behind its second layer) */
	{ 0x94, 1, 0x505000, 0x0040, false, 0x0A, 0x94, 0, 3, { { 0x94, 0 } }, .counter = { 0x94, 2, -300, -144 }, .looks = L(TREE) | L(SIGN), .pad_hues = 0x0F00, .arrow_maps = { { 0x94, 2 } }, .leads = 1, .lay = 16, .glass_edges = true, .alt_bg = { 0x94, 2 } },     /* Sky Area 2 (its framed pads, their lavender recess, cut whole; its walkways the cyan glass catwalks alone: the lavender ones' walls and pieces turned up at every bend of the cyan ones; its fields the panels of their hue in blocks, the catwalks those a panel wide, TILES_WALK_NARROW; its arena a field, TILES_ARENA_FLOOR); Sky 1-3 (not the look of its pads, round pods: TILES_NO_PAD_LOOK); the Net Dealer's capsule of Sky Area 3 */
	{ 0x92, 0, 0x100010, 0x0001, false, 0x12, 0x92, 0, 2, { { 0 } }, 0, NET_APART_PLATFORMS, .counter = { 0x92, 1, -28, -468 }, .looks = L(TREE) | L(GIANT_TREE) | L(SIGN), .arrow_maps = { { 0x92, 1 } }, .lay = 31 | 128 },     /* Green Area 1; Green 1-2 (its planks reach the raised grass by stairs, never flush); the Net Dealer's NetCafe desk of Green Area 2 */
	{ 0x96, 1, 0x11000, 0x0100, false, 0x09, 0x96, 0, 3, .looks = L(MONUMENT) | L(GRAVE), .emblem = 0x56C0, .rebank = { 2, 1 } },     /* Graveyard; Graveyard 1-3 (its cyan crosses; its pale platforms' tiles drawn in its dark slabs' colours); its slabs' edges are rims with clips at the panels' joins (TILES_RIMMED) */
	{ 0x95, 0, 0x811000, 0x0C01, true, 0x14, 0x95, 0, 3, { { 0x95, 2 } }, .looks = L(STATUE) | L(BRAZIER), .emblem = 0x7D3F, .skip_styles = 0x8038, .joint_hues = 0x0006, .sides = 1 | SIDES_BEHIND_FRONT, .side_maps = { { 0x95, 1 } } },      /* Undernet 1; Undernet 1-3 (mauve stone plateaus in a red lip with spikes, TILES_RIMMED; its magenta crosses; its red striped bridges turn and end in joints with a yellow gem, redder: walkway floor too) */
	{ 0x95, 1, 0x811000, 0x0C01, true, 0x20, 0x95, 2, 2, .looks = L(STATUE) | L(BRAZIER), .emblem = 0x7D3F, .joint_hues = 0x0006, .sides = 1 | SIDES_BEHIND_FRONT, .side_maps = { { 0x95, 0 }, { 0x95, 2 } } },      /* Undernet Zero; Undernet 3-4 (the same plateaus, crosses and bridges) */
	{ 0x93, 1, 0x211000, 0x0004, true, 0x21, 0x93, 0, 2, { { 0x93, 0 } }, .leads = 1, .emblem = 0x5340, .sides = 1 | 8 },     /* Underground 2; Underground 1-2 (grey stone platforms in a magenta lip with spikes, TILES_RIMMED; its walkways the magenta links with a yellow gem; no scenery: its one piece, a grey cube, is debris under the altar, TILES_NO_SCENERY) */
	{ 0x8C, 0, 0x80002, 0x0008, false, 0x13, 0x8C, 0, 16, .alt_bg = { 0x8D, 2 } },    /* a comp (orange, green; its green crosses its orange fields in stripes, TILES_CROSSING); the comps of group 0x8C */
	{ 0x88, 3, 0x80800, 0x0020, false, 0x13, 0x88, 1, 6 },     /* a homepage (pink, teal); the homepages */
	{ 0x8C, 1, 0x800C0, 0x0400, false, 0x13, 0x8D, 0, 16, .alt_bg = { 0x8D, 0 } },    /* a comp (blue, pink); the comps of group 0x8D */
	{ 0x80, 1, 0x171000, 0x0200, false, 0x10, 0x80, 0, 2, { { 0x80, 0 }, { 0x85, 3 } }, 9, .pad_hues = 0x0040, .scenery_reach = 20, .robot_scenery = true, .pad_arcs = true, .shape_leads = 3, .alt_bg = { 0x85, 3 } },     /* Robot Control Comp 2 (white, violet walkways; its teal pads are flat inside and would fill the platforms). Its white platforms are framed by two bands half a panel deep (TILES_RIMMED); the walls inside them ring the grey cubes that stand on them, no holes (TILES_INNER_WALLS); its one small platform is the striped conveyor before the robot's door, so its pads take the look of Comp 1's and the Pavilion's raised white platforms (TILES_MORE_PADS); its guardian's arena in its platforms' floor, its circuits a panel wide (TILES_ARENA_FLOOR) */
	{ 0x81, 2, 0x00C0, 0x0000, false, 0x11, 0x81, 0, 3, { { 0x81, 0 }, { 0x81, 1 }, { 0x85, 0 } }, 16, NET_APART_PADS, .leads = 6, .sides = 2 | 32, .alt_bg = { 0x85, 0 } },     /* Aquarium Comp 3 (water; its mazes are water too, its yellow fish two panels long; its platforms are glass pads, raised on legs and reached by stairs) */
	{ 0x82, 2, 0x4003, 0x0000, false, 0x12, 0x82, 0, 3, { { 0x82, 0 }, { 0x82, 1 }, { 0x85, 1 } }, 0, NET_APART_NONE, 0x0001, .pad_hues = 0x0003, .leads = 7, .sides = 64, .alt_bg = { 0x85, 1 } },     /* Judge Tree Comp 3 (brick; the tiles of its flat red courts are left out, and its pads' look, round stumps: TILES_NO_PAD_LOOK; pad_hues cuts the stump's lit centre from its own map, stamped inside the ring alone: netmap_paste.c, inside_centre) */
	{ 0x83, 2, 0x4110180, 0x1000, true, 0x0A, 0x83, 0, 3, { { 0x83, 0 }, { 0x83, 1 }, { 0x85, 2 } }, .host = 1, .skip_styles = 0x4000, .leads = 3, .alt_bg = { 0x85, 2 } },     /* Mr. Weather Comp 3 (lavender; its pale conveyor belts the walkways; snow and clouds on the back layer, their drifts too ragged to learn; its guardian's arena in its platforms' floor, its lamps a panel wide, TILES_ARENA_FLOOR; its fields' edges are rims, TILES_RIMMED; its fan belts and the clouds on its fields lend no tiles, SKIP_PALE; its walled slots, sunken floor, are no floor to lay in a gap between two of a layer's floors, TILES_GAPS_APART, issue 836); its layers in Comp 1's slot (mapslot.c clears its original bridge priority) */
	{ 0x85, 4, 0x8000, 0x8000, false, 0x20, 0x85, 0, 5, { { 0 } }, 0, NET_APART_PLATFORMS, .lay = 31 | 32, .sides = 1 | 4 | SIDES_STANDS },     /* CopyBot Comp, its floors told by shape (TILES_BY_SHAPE): hue cannot part its purple plateaus in stone rims from its pink and white walkways with teal discs; its plateaus stand on pods, reached by ladders; the Pavilion comps' battles */
	{ 0x88, 1, 0x80003, 0x1000, false, 0x13, 0x88, 1, 1, .alt_bg = { 0x88, 0 } },     /* ACDC HP (yellow, grey) */
	{ 0x88, 5, 0x80002, 0x0008, false, 0x13, 0x88, 5, 1 },     /* Green HP (brown, green) */
	{ 0x88, 6, 0x80100, 0x00C0, false, 0x13, 0x88, 6, 1 },     /* Sky HP (purple, cyan) */
};
#undef L

static const RomLayout layouts[] = {
	[ROM_BN6_GREGAR_US] = {
		.name = "Mega Man Battle Network 6: Cybeast Gregar (USA)",
		.sha1 = "89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6",
		.code = "BR5E",
		.sprite_lists = 0x031CC4,
		.chip_data = 0x021DA8,
		.chip_names = { 0x6E88D0, 0x6E92D8 },
		.chip_descs = { 0x6E983C, 0x6EC050 },
		.enemy_ids = 0x0182C4,
		.enemy_stats = 0x00F260,
		.enemy_traits = 0x00F230,
		.encounters = 0x020170,
		.navicust_programs = 0x13B22C,
		.navicust_codes = 0x13D302,
		.program_advances = 0x02BA60,
		.battle_gem_rewards = 0x0211A0,
		.chip_icon_pal = 0x72AED0,
		.element_icons = 0x6E1B20,
		.element_icon_pal = 0x6E2360,
		.enemy_names = { 0x6EE400, 0x6EED00 },
		.navicust_names = 0x73C98C,
		.item_names = 0x73B938,
		.title = { 0x7F3040, 0x7F7CFC, 0x7F2E40, 0x7F1EBC, 0x7F216C, 0x7F218C, 0x7F21EC, 0x7F2C20, 0x6A280C, 0x6A344C },
		.net_area = gregar_areas,
		.song_table = 0x159F48,
		.battle_bgs = 0x082058,
		.battle_bg_anims = 0x0822E0,
		.battle_bg_scroll = 0x081EF4,
		.battle_bg_refs = { 0x082054, 0x081EEC, 0x081EF0 },
		.map_enters = 0x03093C,
		.map_anims = 0x030998,
	},
	[ROM_BN6_GREGAR_J] = {
		.name = "Rockman EXE 6: Dennoujuu Gregar (Japan)",
		.sha1 = "48472efa4657db47cd3b6d146d9fe9fe730c4439",
		.code = "BR5J",
		.sprite_lists = 0x031CC4,
		.chip_data = 0x021DA8,
		.chip_names = { 0x6E88D0, 0x6E9228 },
		.chip_descs = { 0x6E9740, 0x6EC1CC },
		.enemy_ids = 0x0182C4,
		.enemy_stats = 0x00F260,
		.enemy_traits = 0x00F230,
		.encounters = 0x020170,
		.navicust_programs = 0x13B22C,
		.navicust_codes = 0x13D302,
		.program_advances = 0x02BA60,
		.battle_gem_rewards = 0x0211A0,
		.chip_icon_pal = 0x72AED0,
		.element_icons = 0x6E1B20,
		.element_icon_pal = 0x6E2360,
		.enemy_names = { 0x6ED784, 0x79AD20 },
		.navicust_names = 0x73C8AC,
		.item_names = 0x73B938,
		.title = { 0x7F2D0C, 0x7F7A38, 0x7F2B0C, 0x7F1A9C, 0x7F1E38, 0x7F1E58, 0x7F1EB8, 0x7F28EC, 0x6A280C, 0x6A344C },
		.net_area = gregar_areas,
		.song_table = 0x159F48,
		.battle_bgs = 0x082058,
		.battle_bg_anims = 0x0822E0,
		.battle_bg_scroll = 0x081EF4,
		.battle_bg_refs = { 0x082054, 0x081EEC, 0x081EF0 },
		.map_enters = 0x03093C,
		.map_anims = 0x030998,
		.jp = &rom_jp_bn6,
	},
};

/* ---- SHA-1 (FIPS 180-1) ---- */
typedef struct { uint32_t h[5]; uint64_t len; uint8_t buf[64]; size_t fill; } Sha1;

static uint32_t rol(uint32_t v, int n) { return (v << n) | (v >> (32 - n)); }

/* (the schedule kept 16 words round, and the five words' roles turned by
 * name, five rounds at a time, rather than moved along every round: a
 * ROM's 8 MB hashed in a quarter fewer instructions, every start;
 * callgrind, 14 November 2026, docs/devtools/profiling.md) */
#define SHA1_W(i) (w[(i) & 15] = rol(w[((i) + 13) & 15] ^ w[((i) + 8) & 15] ^ w[((i) + 2) & 15] ^ w[(i) & 15], 1))
#define SHA1_R0(v, x, y, z, u, i) (u += (z ^ (x & (y ^ z))) + w[i] + 0x5A827999u + rol(v, 5), x = rol(x, 30))
#define SHA1_R1(v, x, y, z, u, i) (u += (z ^ (x & (y ^ z))) + SHA1_W(i) + 0x5A827999u + rol(v, 5), x = rol(x, 30))
#define SHA1_R2(v, x, y, z, u, i) (u += (x ^ y ^ z) + SHA1_W(i) + 0x6ED9EBA1u + rol(v, 5), x = rol(x, 30))
#define SHA1_R3(v, x, y, z, u, i) (u += (((x | y) & z) | (x & y)) + SHA1_W(i) + 0x8F1BBCDCu + rol(v, 5), x = rol(x, 30))
#define SHA1_R4(v, x, y, z, u, i) (u += (x ^ y ^ z) + SHA1_W(i) + 0xCA62C1D6u + rol(v, 5), x = rol(x, 30))
#define SHA1_5(R, i) (R(a, b, c, d, e, i), R(e, a, b, c, d, (i) + 1), R(d, e, a, b, c, (i) + 2), R(c, d, e, a, b, (i) + 3), R(b, c, d, e, a, (i) + 4))

/* (written out, not looped: the schedule's places are then known as it is
 * compiled, a third of a PSP's instructions) */
#define SHA1_20(R, i) (SHA1_5(R, i), SHA1_5(R, (i) + 5), SHA1_5(R, (i) + 10), SHA1_5(R, (i) + 15))

static void sha1_block(Sha1 *s, const uint8_t *p) {
	uint32_t w[16];
	for (int i = 0; i < 16; ++i) w[i] = (uint32_t)p[i * 4] << 24 | (uint32_t)p[i * 4 + 1] << 16 | (uint32_t)p[i * 4 + 2] << 8 | p[i * 4 + 3];
	uint32_t a = s->h[0], b = s->h[1], c = s->h[2], d = s->h[3], e = s->h[4];
	SHA1_5(SHA1_R0, 0), SHA1_5(SHA1_R0, 5), SHA1_5(SHA1_R0, 10);
	SHA1_R0(a, b, c, d, e, 15), SHA1_R1(e, a, b, c, d, 16), SHA1_R1(d, e, a, b, c, 17), SHA1_R1(c, d, e, a, b, 18), SHA1_R1(b, c, d, e, a, 19);
	SHA1_20(SHA1_R2, 20), SHA1_20(SHA1_R3, 40), SHA1_20(SHA1_R4, 60);
	s->h[0] += a; s->h[1] += b; s->h[2] += c; s->h[3] += d; s->h[4] += e;
}

#undef SHA1_20
#undef SHA1_5
#undef SHA1_R4
#undef SHA1_R3
#undef SHA1_R2
#undef SHA1_R1
#undef SHA1_R0
#undef SHA1_W

static const Sha1 sha1_initial = { { 0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0 }, 0, { 0 }, 0 };

static void sha1_end(Sha1 s, const uint8_t *data, size_t len, size_t rem, char out[41]) {
	uint8_t tail[128] = { 0 };
	if (rem) memcpy(tail, data, rem);
	tail[rem] = 0x80;
	size_t tl = rem + 1 + 8 <= 64 ? 64 : 128;
	uint64_t bits = (uint64_t)len * 8;
	for (int k = 0; k < 8; ++k) tail[tl - 1 - k] = (uint8_t)(bits >> (8 * k));
	sha1_block(&s, tail);
	if (tl == 128) sha1_block(&s, tail + 64);
	for (int k = 0; k < 5; ++k) snprintf(out + k * 8, 9, "%08x", s.h[k]);
}

void sha1_hex(const uint8_t *data, size_t len, char out[41]) {
	Sha1 s = sha1_initial;
	size_t i = 0;
	for (; i + 64 <= len; i += 64) sha1_block(&s, data + i);
	sha1_end(s, data + i, len, len - i, out);
}

/* ---- LZ77 ---- */
/* Walk the same stream to measure or decode. A back-reference may
 * overlap the bytes it writes, so copy it in order. */
static size_t lz77_walk(const uint8_t *src, size_t avail, size_t n, uint8_t *out) {
	size_t p = 4, o = 0;
	while (o < n) {
		if (p >= avail) return 0;
		uint8_t flags = src[p++];
		for (int i = 0; i < 8 && o < n; ++i, flags <<= 1) {
			if (flags & 0x80) {
				if (p + 1 >= avail) return 0;
				unsigned v = src[p] << 8 | src[p + 1];
				p += 2;
				size_t len = (v >> 12) + 3, dist = (v & 0xFFF) + 1;
				if (dist > o) return 0;
				if (len > n - o) len = n - o;
				if (out) for (size_t k = 0; k < len; ++k) out[o + k] = out[o + k - dist];
				o += len;
			} else {
				if (p >= avail) return 0;
				if (out) out[o] = src[p];
				++o;
				++p;
			}
		}
	}
	return p;
}

size_t lz77_span(const uint8_t *src, size_t avail) {
	return avail < 4 || src[0] != 0x10 ? 0 : lz77_walk(src, avail, src[1] | src[2] << 8 | src[3] << 16, NULL);
}

uint8_t *lz77_decompress(const uint8_t *src, size_t avail, size_t *out_len) {
	if (avail < 4 || src[0] != 0x10) return NULL;
	size_t n = src[1] | src[2] << 8 | src[3] << 16;
	uint8_t *out = malloc(n ? n : 1);
	if (!out) return NULL;   /* (the 3DS runs short: the analyzer found it written unchecked, issue #19) */
	if (!lz77_walk(src, avail, n, out)) {
		free(out);
		return NULL;
	}
	if (out_len) *out_len = n;
	return out;
}

/* ---- ROM SHA-1 cache ----
 * Hashing an 8 MB ROM takes ~240M instructions per file (~3-5 s for all three
 * on a New 3DS). Caching verified hashes by (path, size, mtime, 4 KB spot
 * hash) skips full SHA-1 on unchanged ROMs after the first launch. The DS
 * cartridge's spot is the sums of what is read of it and made of that
 * (ds_view). */
#define ROM_CACHE_MAX 8
typedef struct {
	char hex[41];
	long long mtime;
	unsigned long long spot;
	char path[512];
} RomHashEntry;
static char rom_cache_file[600];
static RomHashEntry rom_cache[ROM_CACHE_MAX];
static int rom_cache_n;
static bool rom_cache_loaded;

void rom_set_cache_dir(const char *dir) {
	if (!dir || !dir[0]) { rom_cache_file[0] = 0; return; }
	snprintf(rom_cache_file, sizeof rom_cache_file, "%s/rom_hashes.txt", dir);
	rom_cache_loaded = false;
	rom_cache_n = 0;
}

static unsigned long long rom_spot_hash(const uint8_t *data, size_t len) {
	unsigned long long h = 14695981039346656037ull;
	size_t step = len / 16;
	for (size_t c = 0; c < 16; ++c) {
		size_t base = c * step;
		for (size_t i = 0; i < 256 && base + i < len; ++i) h = (h ^ data[base + i]) * 1099511628211ull;
	}
	return h;
}

static void rom_cache_load(void) {
	rom_cache_loaded = true;
	rom_cache_n = 0;
	if (!rom_cache_file[0]) return;
	FILE *f = fopen(rom_cache_file, "r");
	if (!f) return;
	char line[640];
	while (rom_cache_n < ROM_CACHE_MAX && fgets(line, sizeof line, f)) {
		RomHashEntry e;
		int off = 0;
		if (sscanf(line, "%40s %lld %llx %n", e.hex, &e.mtime, &e.spot, &off) != 3 || !off) continue;
		char *p = line + off;
		size_t n = strlen(p);
		while (n > 0 && (p[n - 1] == '\n' || p[n - 1] == '\r')) p[--n] = 0;
		if (!n || n >= sizeof e.path) continue;
		memcpy(e.path, p, n + 1);
		rom_cache[rom_cache_n++] = e;
	}
	fclose(f);
}

/* What is kept of the file as it was written at `mtime`: its SHA-1 and the
 * spot it was kept with. False where nothing is. */
static bool rom_cache_get(const char *path, long long mtime, unsigned long long *spot, char hex[41]) {
	if (!rom_cache_file[0]) return false;
	if (!rom_cache_loaded) rom_cache_load();
	for (int i = 0; i < rom_cache_n; ++i)
		if (rom_cache[i].mtime == mtime && !strcmp(rom_cache[i].path, path)) {
			*spot = rom_cache[i].spot;
			memcpy(hex, rom_cache[i].hex, 41);
			return true;
		}
	return false;
}

static void rom_cache_put(const char *path, long long mtime, unsigned long long spot, const char hex[41]) {
	if (!rom_cache_file[0] || strlen(path) >= sizeof rom_cache[0].path) return;
	if (!rom_cache_loaded) rom_cache_load();
	int slot = -1;
	for (int i = 0; i < rom_cache_n; ++i)
		if (!strcmp(rom_cache[i].path, path)) { slot = i; break; }
	if (slot < 0) slot = rom_cache_n < ROM_CACHE_MAX ? rom_cache_n++ : 0;
	memcpy(rom_cache[slot].hex, hex, 41);
	rom_cache[slot].mtime = mtime;
	rom_cache[slot].spot = spot;
	snprintf(rom_cache[slot].path, sizeof rom_cache[slot].path, "%s", path);
	FILE *f = fopen(rom_cache_file, "w");
	if (!f) return;
	for (int i = 0; i < rom_cache_n; ++i)
		fprintf(f, "%s %lld %llx %s\n", rom_cache[i].hex, rom_cache[i].mtime, rom_cache[i].spot, rom_cache[i].path);
	fclose(f);
}

/* When the file was written, false where nothing is kept of it: no place to
 * keep it, or a loose file that is not `len` bytes long (a zip's is known
 * once unpacked). */
static bool rom_time(const char *path, size_t len, long long *mtime) {
	struct stat st;
	*mtime = 0;
	if (!rom_cache_file[0] || stat(path, &st) != 0 || (!rom_file_zipped(path) && (size_t)st.st_size != len)) return false;
	*mtime = (long long)st.st_mtime;
	return true;
}

static bool rom_hash_get(const char *path, const uint8_t *data, size_t len, char hex[41], bool *from_cache, long long *mtime, unsigned long long *spot) {
	bool has_st = rom_time(path, len, mtime);
	*spot = has_st ? rom_spot_hash(data, len) : 0;
	unsigned long long kept = 0;
	*from_cache = has_st && rom_cache_get(path, *mtime, &kept, hex) && kept == *spot;
	if (!*from_cache) sha1_hex(data, len, hex);
	return has_st;
}

static bool rom_hash_check(const char *path, const uint8_t *data, size_t len, const char *want, char hex[41]) {
	bool cached;
	long long mt;
	unsigned long long sp;
	bool has_st = rom_hash_get(path, data, len, hex, &cached, &mt, &sp);
	if (!strcmp(hex, want)) {
		if (has_st && !cached) rom_cache_put(path, mt, sp, hex);
		return true;
	}
	if (cached) {
		sha1_hex(data, len, hex);
		if (!strcmp(hex, want)) { rom_cache_put(path, mt, sp, hex); return true; }
	}
	return false;
}

/* ---- Discovery ---- */
/* The other versions of the games on the cartridges, by their header's
 * game code (android/.../RomLook.java's and src/core/ios.m's) */
static const RomRefusal others[] = {
	{ SLOT_BN6, "BR6E", "BN6 Cybeast Falzar, not Gregar" },
	{ SLOT_BN6, "BR6P", "BN6 Cybeast Falzar (Europe), not Gregar" },
	{ SLOT_BN6, "BR6J", "Rockman EXE 6 Falzar (Japan), not Gregar" },
	{ SLOT_BN6, "BR5P", "BN6 Cybeast Gregar (Europe), not the USA or Japanese version" },
	{ SLOT_BN5, "BRKE", "BN5 Team Colonel is a GBA game. Use Double Team DS (USA)" },
	{ SLOT_BN5, "BRBE", "BN5 Team ProtoMan is a GBA game. Use Double Team DS (USA)" },
	{ SLOT_BN5, "BRKP", "BN5 Team Colonel (Europe) is a GBA game. Use Double Team DS (USA)" },
	{ SLOT_BN5, "BRKJ", "BN5 Team of Colonel (Japan) is a GBA game. Use Twin Leaders DS (Japan)" },
	{ SLOT_BN5, "BRBP", "BN5 Team ProtoMan (Europe) is a GBA game. Use Double Team DS (USA)" },
	{ SLOT_BN5, "BRBJ", "BN5 Team of Blues (Japan) is a GBA game. Use Twin Leaders DS (Japan)" },
};

const RomRefusal *rom_other(const char code[4]) {
	for (size_t i = 0; i < sizeof others / sizeof *others; ++i)
		if (!memcmp(code, others[i].code, 4)) return &others[i];
	return NULL;
}

bool rom_bn5_gba(const uint8_t *head, long size) {
	const RomRefusal *r = rom_other((const char *)head + 0xAC);
	return r && r->slot == SLOT_BN5 && size == ROM_SIZE;
}

static const char *rejected[ROM_SLOTS];

static const char *wrong_edition(const char code[4]) {
	const RomRefusal *r = rom_other(code);
	if (!r) return NULL;
	rejected[r->slot] = r->why;
	return r->why;
}

const char *rom_problem(void) {
	unsigned missing = roms_missing();
	for (int s = 0; s < ROM_SLOTS; ++s)
		if ((missing & (1u << s)) && rejected[s]) return rejected[s];
	return NULL;
}

const RomLayout *rom_edition(const char code[4]) {
	for (size_t i = 0; i < sizeof layouts / sizeof *layouts; ++i)
		if (!memcmp(code, layouts[i].code, 4)) return &layouts[i];
	return NULL;
}

bool rom_load_file(const char *path, char *msg, size_t msglen) {
	const char *file = strrchr(path, '/');
	file = file ? file + 1 : path;
	/* (the header's game code first: a folder of other games' ROMs, a 3DS's
	 * or an emulator's, is passed over without reading each whole; a .zip's
	 * ROM is unpacked only that far, docs/engine/zipped-roms.md) */
	uint8_t head[0xB0];
	long size = rom_file_head(path, head, sizeof head);
	if (size == ROM_FILE_NONE) { snprintf(msg, msglen, "%s holds no .gba or .nds", file); return false; }
	if (size < 0) {
		snprintf(msg, msglen, rom_file_zipped(path) ? "Cannot unzip %s" : "Cannot open %s", file);
		return false;
	}
	const char *code = rom_code(head), *why = wrong_edition(code);
	if (!rom_edition(code) && (why || xrom_of_code(code) >= 0)) {
		/* (another of the games: BN5's DS card is none of the wrong size) */
		if (why) snprintf(msg, msglen, "%s", why);
		else snprintf(msg, msglen, "%s is %s, not BN6 Gregar", file, xrom_edition(code)->name);
		return false;
	}
	if (size != ROM_SIZE) { snprintf(msg, msglen, "%s is not an 8 MB GBA ROM", file); return false; }
	if (!rom_edition(code)) { snprintf(msg, msglen, "%s is not a supported ROM (game code %.4s)", file, code); return false; }
	uint8_t *data = malloc(ROM_SIZE);
	if (!data) { snprintf(msg, msglen, "Not enough memory to read %s", file); return false; }
	if (!rom_file_read(path, data, ROM_SIZE)) { free(data); snprintf(msg, msglen, "Short read on %s", file); return false; }
	char hex[41] = "";
	for (size_t i = 0; i < sizeof layouts / sizeof *layouts; ++i) {
		if (!memcmp(code, layouts[i].code, 4) && rom_hash_check(path, data, ROM_SIZE, layouts[i].sha1, hex)) {
			if (layouts[i].jp && !rom_jp_prepare(data, layouts[i].jp)) {
				free(data);
				snprintf(msg, msglen, "Not enough memory to read %s", file);
				return false;
			}
			if (layouts[i].jp) rom_letters(data);
			free(R.data);
			R.data = data;
			R.version = (RomVersion)i;
			R.layout = &layouts[i];
			snprintf(R.path, sizeof R.path, "%s", path);
			xrom_find_beside();
			return true;
		}
	}
	free(data);
	snprintf(msg, msglen, "%s is not a supported ROM (SHA-1 %.12s...)", file, hex);
	return false;
}

bool rom_find_close;

/* ---- Extra ROMs (docs/multirom/) ---- */

/* Battle Network 5's net areas (docs/multirom/): their maps' descriptors
 * lie one after another from group 0x90's (0x90:0-1 ACDC Area 1-2, then the
 * next groups' as 0x90:2 on), named as BN5's own map labels name them.
 * Each takes over a map whose group keeps the descriptor's palette: the
 * Undernet's, the Graveyard's and the Underground's set their own over it.
 * Their battles are BN5's own maps' by its game's numbers (0x91 Oran Area,
 * 0x92 SciLab, 0x93 End Area, 0x94 the Undernet and Nebula Area, 0x86 the
 * rest of each), an act's layers through the area's maps in BN5's order
 * (docs/rom/bn5-battles.md, BN5 guest battles), fought in BN6's engine (issue
 * #82). Their guardians may be BN5's own Navis where its net maps' records
 * have them roam (xguard: docs/game/bosses/bn5-navis.md); Nebula Area's and
 * the Undernet's acts draw from both nets' Navis by band (run.h). */
static const NetAreaDef bn5_areas[] = {
	{ 0x90, 0, 0x110040, 0x0030, false, 0x13, 0, 0, 0, { { 0x90, 1 } }, .xrom = 1 + XROM_BN5_DS_US, .over = { 0x90, 0 }, .like = 0, .narrows = 2,
		.leads = 1, .lay = 31, .name = "ACDC Area", .short_name = "ACDC Area", .motto = "The net of Lan's old hometown", .xsong = 0x13, .xnavi = 60, .xnavi2 = 62, .xbg = 8, .xlooks = XLOOK_CUBE,
		.xbattles = { { 0x90, 0 }, { 0x90, 1 }, { 0x86, 0 } }, .xguard = { BN5_NAVI_KNIGHTMAN } },   /* ACDC Area 1: cyan platforms framed by rims, green walkways and their pale joins; ACDC Area 2 in the same tiles and colours */
	{ 0x90, 5, 0x8000, 0x8000, false, 0x13, 0, 0, 0, { { 0x90, 4 }, { 0x90, 6 } }, .plate_layout = true, .pad_rooms = 64, .apart = NET_APART_PLATFORMS, .skip_styles = 0x2006, .narrows = 2,
		.xrom = 1 + XROM_BN5_DS_US, .over = { 0x94, 1 }, .like = 2,
		.leads = 3, .lay = 64, .name = "SciLab Area", .short_name = "SciLab", .motto = "The net Dad's lab once ran", .xsong = 0x13, .xnavi = 60, .xnavi2 = 62, .xbg = 10, .xlooks = XLOOK_CUBE,
		.xbattles = { { 0x92, 0 }, { 0x92, 1 }, { 0x86, 2 } }, .xguard = { BN5_NAVI_TOMAHAWKMAN } },   /* SciLab 2, 1 and 4: green circuits in cyan lips and pale octagon hubs, ears at their corners, told by shape (TILES_BY_SHAPE: its paths' panels turn green and cyan by turns); its maps hold no platform bigger than a 3x3 hub, so every room up to 64 panels and the arena are drawn as its hubs (pad_rooms), their rims and ears framing them; its orange exit paths left out off the hubs (SKIP_OFF_PADS | hue buckets 1-2) */
	{ 0x90, 7, 0x1001002, 0, false, 0x13, 0, 0, 0, { { 0x90, 8 }, { 0x90, 9 } }, .xrom = 1 + XROM_BN5_DS_US, .over = { 0x91, 1 }, .like = 1,
		.leads = 3, .sides = 16, .name = "End Area", .short_name = "End Area", .motto = "Highways to the old net's end", .xsong = 0x13, .xnavi = 60, .xnavi2 = 62, .xbg = 15, .xlooks = XLOOK_CUBE,
		.xbattles = { { 0x93, 0 }, { 0x86, 3 }, { 0x93, 1 } }, .xguard = { BN5_NAVI_NUMBERMAN, BN5_NAVI_TOADMAN } },   /* End Area 1-3: one-wide yellow roads in grey, rings round posts and grey pads; no floor two wide but the pads, so every room is drawn as one and the way kept one wide (TILES_ONE_WIDE, issue #164) */
	{ 0x90, 13, 0xC980, 0x8440, false, 0x13, 0, 0, 0, { { 0x90, 14 } }, .xrom = 1 + XROM_BN5_DS_US, .over = { 0x92, 0 }, .like = 4, .narrows = 4, .plate_layout = true,
		.leads = 1, .lay = 31 | 64, .name = "Nebula Area", .short_name = "Nebula", .motto = "Where Nebula once ruled", .xsong = 0x14, .xnavi = 60, .xbg = 25, .xlooks = XLOOK_DARK_WALL,
		.xbattles = { { 0x86, 6 }, { 0x94, 3 }, { 0x86, 7 } } },   /* Nebula Area 2 and 4: small purple platforms with an emblem, on long cobbled paths whose stones turn purple and teal by turns: told by shape among its hues (purple, teal, magenta), not its pale arrows; its plates purple to their rims, stones at their corners, as plain platform floor (TILES_NO_PAD_LOOK: in its pads' look every room wider than a plate was its paths' cobbles round a plate), its floor picked tile by tile round panels laid whole (lay 31 | 64; docs/world/level-design/nebula-tiles.md) */
	{ 0x90, 3, 0x20008000, 0x8000, false, 0x13, 0, 0, 0, { { 0x90, 2 } }, .plate_layout = true, .pad_rooms = 64, .lay = 11, .skip_styles = 0x21C1, .recolour = 0x524231,
		.xrom = 1 + XROM_BN5_DS_US, .over = { 0x92, 1 }, .like = 3,
		.name = "Oran Area", .short_name = "Oran Area", .motto = "The net of Oran Isle's mines", .xsong = 0x13, .xnavi = 60, .xbg = 9,
		.xbattles = { { 0x91, 0 }, { 0x91, 1 }, { 0x86, 1 } }, .xguard = { BN5_NAVI_SHADOWMAN } },   /* Oran Area 2 and 1: olive circuits in grey lips and orange octagon hubs, ears at their corners, told by shape; Oran Area 1's raised cream platforms and green walkways in its hubs' and circuits' shades (banks 3 and 4 as 1 and 2, its mint ones as 2: recolour); every room up to 64 panels and the arena drawn as its hubs (pad_rooms); off the hubs, its brown planks and its blue and purple arrow panels left out (SKIP_OFF_PADS | hue buckets 0, 6-8): one walkway look; its maps' panels laid whole (TILES_WHOLE): its circuits ran in pieces of other paths tile by tile; its hubs one floor with the circuits that meet them, not drawn apart (BN5 joins a circuit to a hub's side in one piece of art: drawn apart, every join was a jumble of docks), and a panel taken up laid again, an end's panels lending no other panel art (lay 11: its circuits' straight runs whole; docs/world/level-design/oran-tiles.md) */
	{ 0x90, 11, 0x20008000, 0x8000, false, 0x14, 0, 0, 0, { { 0x90, 12 } }, .apart = NET_APART_PLATFORMS, .looks = 1u << LOOK_STATUE | 1u << LOOK_BRAZIER, .emblem = 0x7D37,
		.recolour = 0x21, .xrom = 1 + XROM_BN5_DS_US, .over = { 0x92, 0 }, .like = 5,
		.lay = 15 | 32 | 128, .name = "Undernet", .short_name = "Undernet", .motto = "The old depths, still burning", .xsong = 0x14, .xnavi = 60, .xbg = 24,
		.xbattles = { { 0x94, 0 }, { 0x94, 1 }, { 0x86, 5 } }, .xguard = { BN5_NAVI_COLONEL } },   /* Undernet 2 and 3: mauve stone plates with a radial seam and lava at their corners, on cobbled paths, told by shape; their raised courts' pale stone and purple slime in the plates' shades (bank 2 as bank 1: recolour); its plates' purple cross its emblem; BN6's statue and braziers, which its number doors count (docs/world/level-design/); its maps' panels laid whole (TILES_WHOLE): its plates' corners with their lava whole */
	/* (the Liberation Missions' nine maps, group 0x86, mission n's 0x86:n-1: a
	 * dark layer's board drawn in its mission's framed panels, backdrop and
	 * colours, BN5's own panel looks over them, docs/game/liberation/building/mission-look.md, Each
	 * mission's own look; never a run's dressing, its battles BN6's) */
#define LIB_MAP(n) { 0x86, n, 0xC000, 0x8000, false, 0x13, 0, 0, 0, { { 0 } }, .xrom = 1 + XROM_BN5_DS_US, .over = { 0x90, 0 }, .like = 0, \
		.name = "Dark area", .short_name = "Dark area", .motto = "", .xsong = 0x13, .xnavi = 60, .held = true, .sides = 64 }
	LIB_MAP(0), LIB_MAP(1), LIB_MAP(2), LIB_MAP(3), LIB_MAP(4), LIB_MAP(5), LIB_MAP(6), LIB_MAP(7), LIB_MAP(8),
#undef LIB_MAP
};

/* Battle Network 4's net areas (docs/rom/bn4.md),
 * each dressing the BN6 area it is like in runs by the seed (run_dress;
 * admitted by the owner's call of 5 November 2026, docs/multirom/bn4.md):
 * --net-biome xN draws one, BN4's areas numbered after BN5's (x15 ACDC
 * Area to x19 the Undernet, x20 on the Comp and homepage looks and
 * the other palettes of the countries and the deep).
 * Their battles are BN6's (no xbattles: BN4's records are its own,
 * docs/rom/bn4.md, Battle records); their guardians, in half the runs, the
 * Navis its net's records set in each (docs/game/bosses/bn4-navis.md), else
 * BN6's; their bystanders BN6's; their battle backgrounds the map's own (BN4_MAP_BACKDROPS),
 * their themes the net, Undernet and Comp songs. */
static const NetAreaDef bn4_areas[] = {
	{ BN4_GROUP_ACDC, 2, 0x2008000, 0x8000, false, 0x13, 0, 0, 0, { { BN4_GROUP_ACDC, 0 }, { BN4_GROUP_ACDC, 1 } }, .pad_rooms = 64, .apart = NET_APART_PLATFORMS, .narrows = 2,
		.skip_styles = 0x90C5, .xrom = 1 + XROM_BN4_RED_SUN_US, .over = { 0x90, 0 }, .like = 0, .xguard = { BN4_V1_GUTSMAN, BN4_V1_AQUAMAN },
		.lay = 64 | 128, .name = "ACDC Area", .short_name = "ACDC Area", .motto = "The net of the old ACDC Town", .xsong = 0x12, .xbg = 4 },   /* ACDC Area 3, 1 and 2: white walkways in green rims, rounded at their turns, and framed squares of four by four, told by shape; its squares its pads (TILES_SQUARE_PADS), so every room up to 64 panels and the arena drawn as one, their frames framing them, and while its tiles are picked every larger room and each block two wide alone too (netmap.c, framed); its cyan roads and its hubs, ringed in azure and yellow round red, lend no tiles (SKIP_ANY_PIXEL | SKIP_QUARTER | hue buckets 0, 2, 6 and 7: a quarter of a panel's top in them, where its squares' teal frame lines are a few pixels of the roads' hue): a second walkway look, laid tile by tile among the white */
	{ BN4_GROUP_TOWN, 2, 0xE300A000, 0x8000, false, 0x13, 0, 0, 0, { { BN4_GROUP_TOWN, 0 } }, .apart = NET_APART_PLATFORMS, .skip_styles = 0x028C,
		.xrom = 1 + XROM_BN4_RED_SUN_US, .over = { 0x91, 1 }, .like = 1, .xguard = { BN4_V1_FIREMAN, BN4_V1_ROLL },
		.leads = 1, .lay = 128, .plate_layout = true, .name = "Town Area", .short_name = "Town Area", .motto = "The net between the towns", .xsong = 0x12, .xbg = 5 },   /* Town Area 3 and 1: pale cyan walkways a panel wide in blue rims, told by shape, and Town Area 3's blue-framed squares, its pads (TILES_SQUARE_PADS); its maps lay no floor wider than a walkway but those squares (Town Area 1 a lattice of walkways round holes, whose hole rims a field took), so every room is drawn as one and the way kept one wide (TILES_ONE_WIDE); its yellow roads and Town Area 1's pink warp lend no walkway tiles (hue buckets 2, 3, 7 and 9), and Town Area 3's lower blue paths, which pass under its roads inside their walls' rings, are no floor of its level (TILES_OUTER_FLOOR); Town Area 3 lends its squares alone (TILES_PADS_ALONE: its other floor is roads, hubs and those paths, whose pieces the walkways took at their ends and turns), so the walkways are Town Area 1's, in colours Town Area 3's squares never show (TILES_MORE_COLOURS); its maps' panels laid whole (TILES_WHOLE): a square on its blue slab, both its marks */
	{ BN4_GROUP_PARK, 0, 0x3802C001, 0x1000, false, 0x13, 0, 0, 0, { { 0 } }, .apart = NET_APART_PLATFORMS, .skip_styles = 0x8006, .narrows = 1,
		.xrom = 1 + XROM_BN4_RED_SUN_US, .over = { 0x92, 1 }, .like = 3, .xguard = { BN4_V1_WOODMAN },
		.lay = 32 | 128, .name = "Park Area", .short_name = "Park Area", .motto = "The net under the park", .xsong = 0x12, .xbg = 6 },   /* Park Area 1: pink walkways in blue rims, peach framed platforms, told by shape, the pale pink walkway floor however wide (TILES_WALK_HUE: grey, the peach hue bucket 0); its orange and yellow paths lend its walkways no tiles (SKIP_ANY_PIXEL | hue buckets 1-2; plain floor in the map's data, docs/rom/bn4.md), and are found and learned apart as its roads, which a layer's way to its exit is drawn in (docs/world/level-design/roads.md); its other maps' looks, mixed in, doubled the seams; its one platform touches no walkway (a ramp climbs to it), so its platforms are drawn apart, whole, a walkway ending at their rim (the owner's call, 13 November 2026); that platform read as one where its overpass crosses over it and the walls ring its far half (TILES_UNDER, TILES_INNER_WALLS), and its panels laid whole (TILES_WHOLE): its frame, its corners' marks and the wall on its upper edges; its small rooms platforms as the large (TILES_NO_PAD_LOOK: its one pad is its Navi's round hub, whose look a square room took in pieces) */
	{ BN4_GROUP_COUNTRIES, 2, 0x2800C006, 0x0008, false, 0x13, 0, 0, 0, { { 0 } }, .apart = NET_APART_PLATFORMS, .narrows = 2,
		.skip_styles = 0x8040, .xrom = 1 + XROM_BN4_RED_SUN_US, .over = { 0x94, 1 }, .like = 2, .xguard = { BN4_V1_THUNDERMAN, BN4_V1_WINDMAN },
		.lay = 15 | 32 | 128, .name = "Net countries", .short_name = "Countries", .motto = "The nets of far countries", .xsong = 0x12, .xbg = 0x14 },   /* the countries' third map: green floor in red and yellow rims, cream framed platforms drawn apart, told by shape, the green walkway floor however wide (TILES_WALK_HUE: hue bucket 3, the cream and its frames 1 and 2), where its middles stood in the platforms' as green blotches; its cyan arrows lend no tiles (SKIP_ANY_PIXEL | hue bucket 6); each country has its own look (which country is which map is not traced); its maps' panels laid whole (TILES_WHOLE), its small rooms platforms as the large, not pads (TILES_NO_PAD_LOOK): every room its framed cream platform */
	{ BN4_GROUP_UNDERNET, 4, 0x20008000, 0x8000, false, 0x14, 0, 0, 0, { { BN4_GROUP_UNDERNET, 2 } }, .apart = NET_APART_PLATFORMS, .narrows = 1,
		.joint_hues = 0x1000, .emblem = 0x75C0, .xrom = 1 + XROM_BN4_RED_SUN_US, .over = { 0x92, 0 }, .like = 5, .xguard = { BN4_V1_SEARCHMAN, BN4_V1_JUNKMAN },
		.leads = 1, .lay = 32, .sides = 1 | 4 | SIDES_RUNS, .name = "Undernet", .short_name = "Undernet", .motto = "Older depths, darker still", .xsong = 0x13, .xbg = 8 },   /* the Undernet 5 and 3: orange cushions a panel each on paths a panel wide, grey square plates framed in steel with orange corners, drawn apart, told by shape; its steel joints, grey among the cushions, in a look of their own at the paths' ends, turns and crossings (JOINT_GREY, 0x1000, src/map/tiles.h); its plates plain, as the Undernet 5 lays them, the Undernet 3's blue cross its emblem (its middle's blue, 0x75C0, shown nowhere else); Black Earth (0x94:6-7) learned separately; its maps' panels laid whole (TILES_WHOLE): its cushions' paths without other paths' scraps at their joints */
	/* BN4's Comp and HP maps are separate looks. Keep each with its own
	 * palette and scripts, even where the sheet is shared. The map we draw
	 * over is a BN6 net map whose loader preserves the imported palette. */
#define BN4_COMPUTER(area, theme, bg) .xrom = 1 + XROM_BN4_RED_SUN_US, .over = { 0x90, 0 }, \
		.like = area, .song = 0x13, .xsong = theme, .xbg = bg
	/* Grey plates and live red lines, separated by hue. Shape alone mixes
	 * the two on every edge and turns whole platforms into switches. */
	{ .group = BN4_GROUP_TOWER, .number = 0, .more = { { BN4_GROUP_TOWER, 1 } }, .styles = 0x20001000, .walk_styles = 3,
		.lay = 15, BN4_COMPUTER(14, 0x0F, 0),
		.name = "ElecTower Comp", .short_name = "ElecTower", .motto = "The tower's live wires" },
	{ .group = BN4_GROUP_TOY, .number = 0, .more = { { BN4_GROUP_TOY, 1 }, { BN4_GROUP_TOY, 2 } }, .styles = 0x21008000, .walk_styles = 0x8000,
		.plate_layout = true, .shape_leads = 3,
		.pad_rooms = 64, .apart = NET_APART_PLATFORMS, .lay = 32 | 128, BN4_COMPUTER(11, 0x10, 1),
		.name = "ToyRobo Comp", .short_name = "ToyRobo", .motto = "Inside the park's robots" },
	{ .group = BN4_GROUP_METEOR, .number = 0, .more = { { BN4_GROUP_METEOR, 1 }, { BN4_GROUP_METEOR, 2 }, { BN4_GROUP_METEOR, 3 } },
		.styles = 0x2000C000, .walk_styles = 0x8000, .lay = 15, BN4_COMPUTER(15, 0x11, 10),
		.name = "Meteor Comp", .short_name = "Meteor", .motto = "The net in outer space" },
#define BN4_HP(n, area, bg, title, words) { .group = BN4_GROUP_HP, .number = n, .styles = 0x2000C000, .walk_styles = 0x8000, \
		.lay = 15, BN4_COMPUTER(area, BN4_SONG_NET, bg), .name = title, .short_name = title, .motto = words }
	BN4_HP(0, 16, 2, "Aqua HP", "A sea of little crests"),
	BN4_HP(1, 9, 11, "Pink HP", "Four rings round a garden"),
	BN4_HP(2, 17, 12, "Lime HP", "A long walk in green"),
	BN4_HP(3, 18, 13, "Amber HP", "A staircase in gold"),
#define BN4_COMP(g, area, bg) { .group = g, .number = 0, .more = { { BN4_GROUP_COMP, 7 } }, .styles = 0x2000C000, .walk_styles = 0x8000, \
		.lay = 15, BN4_COMPUTER(area, BN4_SONG_NET, bg), .name = "Panel Comp", .short_name = "Panel", .motto = "Green paths in golden panels" }
	BN4_COMP(BN4_GROUP_COMP, 8, 3),
	BN4_COMP(BN4_GROUP_COMP + 1, 10, 3),
	{ .group = BN4_GROUP_UNDERNET, .number = BN4_MAP_BLACK_EARTH + 1, .more = { { BN4_GROUP_UNDERNET, BN4_MAP_BLACK_EARTH } },
		.styles = 0x2000C000, .walk_styles = 0x8000, .apart = NET_APART_PLATFORMS, .lay = 32 | 128,
		BN4_COMPUTER(4, BN4_SONG_UNDERNET, 17), .name = "Black Earth", .short_name = "BlackEarth", .motto = "Beyond the old Undernet" },
	BN4_HP(4, 16, 14, "Gold HP", "A circuit in gold"),
	BN4_HP(5, 9, 15, "Arrow HP", "Three arrows out"),
	BN4_HP(6, 17, 16, "Grid HP", "A garden of squares"),
	/* Its paths are a panel wide. The other two HP maps on this sheet
	 * supply room interiors. Keep their outlines clear of the purple rings. */
	{ .group = BN4_GROUP_HP, .number = 7, .more = { { BN4_GROUP_HP, 4 }, { BN4_GROUP_HP, 5 } },
		.styles = 0x2000E000, .walk_styles = 0x8000, .skip_styles = 0x83A0, .lay = 15,
		BN4_COMPUTER(18, BN4_SONG_NET, 22), .name = "Ring HP", .short_name = "Ring HP", .motto = "Five rings in violet" },
	/* The last group repeats the panel maps. Give its battles the same
	 * artwork with the alternate palette cycle (docs/rom/bn4.md). */
	BN4_COMP(BN4_GROUP_COMP + 2, 10, BN4_BG_PANEL_TINT),
#undef BN4_HP
#undef BN4_COMP
	{ .group = BN4_GROUP_TOY, .number = 3, .styles = 0x2000C000, .walk_styles = 0x8000,
		.lay = 15, BN4_COMPUTER(11, 0x20, 18),
		.name = "Dracky Comp", .short_name = "Dracky", .motto = "The park after dark" },
#undef BN4_COMPUTER
	/* The countries share a sheet, but their floors and colours differ.
	 * Keep the same act, bystanders and guardians across all four. */
#define BN4_COUNTRY(n, bg) .group = BN4_GROUP_COUNTRIES, .number = n, .walk_styles = 0x8000, \
		.xrom = 1 + XROM_BN4_RED_SUN_US, .over = { 0x94, 1 }, .like = 2, \
		.xguard = { BN4_V1_THUNDERMAN, BN4_V1_WINDMAN }, .song = 0x13, .xsong = BN4_SONG_NET, .xbg = bg, \
		.name = "Net countries", .short_name = "Countries", .motto = "The nets of far countries"
	{ BN4_COUNTRY(0, 7), .styles = 0x22008000, .pad_rooms = 64, .skip_styles = 0x9078, .apart = NET_APART_PLATFORMS, .lay = 32 | 128 },
	/* The other countries supply room shapes for the fit. bn4_net.c
	 * lays the second map's pale roads and whole green rings. */
	{ BN4_COUNTRY(1, 19), .styles = 0x2000E000, .skip_styles = 0x8030, .lay = 15,
		.more = { { BN4_GROUP_COUNTRIES, 3 }, { BN4_GROUP_COUNTRIES, 2 } } },
	{ BN4_COUNTRY(3, 21), .styles = 0x2000C000, .apart = NET_APART_PLATFORMS, .lay = 32 | 128 },
#undef BN4_COUNTRY
	{ .group = BN4_GROUP_UNDERNET, .number = 3, .styles = 0x2000C000, .walk_styles = 0x8000,
		.apart = NET_APART_PLATFORMS, .lay = 32 | 128, .xrom = 1 + XROM_BN4_RED_SUN_US, .over = { 0x92, 0 }, .like = 5,
		.xguard = { BN4_V1_SEARCHMAN, BN4_V1_JUNKMAN }, .song = 0x14, .xsong = BN4_SONG_UNDERNET, .xbg = 8,
		.name = "Undernet", .short_name = "Undernet", .motto = "Older depths, darker still" },
	/* Town 4 keeps its script. Learn Park's rooms for the fit, then
	 * draw Town's own blue rings and connectors (bn4_net.c). */
	{ .group = BN4_GROUP_TOWN, .number = 3, .more = { { BN4_GROUP_PARK, 0 }, { BN4_GROUP_PARK, 2 } },
		.styles = 0x2000E000, .walk_styles = 0x8000, .lay = 15, .skip_styles = 0x8030,
		.xrom = 1 + XROM_BN4_RED_SUN_US, .over = { 0x91, 1 }, .like = 1, .xguard = { BN4_V1_FIREMAN, BN4_V1_ROLL },
		.song = 0x13, .xsong = BN4_SONG_NET, .xbg = 5, .name = "Town Area", .short_name = "Town Area", .motto = "The net between the towns" },
	{ .group = BN4_GROUP_METEOR, .number = 4, .more = { { BN4_GROUP_METEOR, 0 }, { BN4_GROUP_METEOR, 3 } },
		.styles = 0x2000E000, .walk_styles = 0x8000, .lay = 15, .xrom = 1 + XROM_BN4_RED_SUN_US,
		.over = { 0x90, 0 }, .like = 15, .song = 0x13, .xsong = 0x11, .xbg = 10,
		.name = "Meteor Comp", .short_name = "Meteor", .motto = "The net in outer space" },
};

/* BN4's tables as docs/rom/bn4.md found them; its battle backgrounds and
 * map routines named in bn4.h, as their records are 9 words to BN5's 7; its
 * battle themes copied as a run's music starts, as a game's that lends
 * areas (src/audio/xsong.c); its prelude BN6's, BN4 has none of its own
 * named. Blue Moon has its own pointer trees, the same areas and slot; the
 * remaining reads use the common view prepared in rom_blue.c. */
#define BN4_SHARED .rw_groups = 6, .net_groups = 21, .areas = bn4_areas, .nareas = (int)(sizeof bn4_areas / sizeof *bn4_areas), \
	.battle_songs = { BN4_SONG_BATTLE, BN4_SONG_BOSS }, .bg_words = 9, .tag = "BN4"
#define RED_SUN BN4_SHARED, .map_table_rw = 0x028304u, .map_table = 0x02831Cu, .coord_table_rw = 0x028F04u, .coord_table = 0x028F1Cu, \
	.song_table = 0x155FF8u, .sprite_lists = 0x02793Cu, .battle_bgs = 0x08563Cu, .battle_bg_anims = 0x085A50u, \
	.battle_bg_scroll = 0x085488u, .map_enters = 0x026634u, .map_anims = 0x026688u, .file = "bn4rs.gba"
#define BLUE_MOON BN4_SHARED, .map_table_rw = 0x028308u, .map_table = 0x028320u, .coord_table_rw = 0x028F08u, .coord_table = 0x028F20u, \
	.song_table = 0x15600Cu, .sprite_lists = 0x027940u, .battle_bgs = 0x085648u, .battle_bg_anims = 0x085A5Cu, \
	.battle_bg_scroll = 0x085494u, .map_enters = 0x026638u, .map_anims = 0x02668Cu, .file = "bn4bm.gba"

/* BN5's in the view prepared from the DS cartridge (rom_ds.c) */
#define DOUBLE_TEAM .map_table_rw = 0x0331B4u, .map_table = 0x0331CCu, .coord_table_rw = 0x033FACu, .coord_table = 0x033FC4u, \
	.rw_groups = 6, .net_groups = 21, .areas = bn5_areas, .nareas = (int)(sizeof bn5_areas / sizeof *bn5_areas), \
	.song_table = BN5_DS_SONGS, .sprite_lists = 0x03272Cu, .battle_songs = { 0x15, 0x16 }, .battle_bgs = 0x08C5E8u, \
	.battle_bg_anims = 0x08C9DCu, .battle_bg_scroll = 0x08C39Cu, .map_enters = 0x031414u, .map_anims = 0x031468u, \
	.tag = "BN5", .title = { BN5_DS_TITLE, BN5_DS_TITLE_MAP, BN5_DS_TITLE_PAL }, .prelude_song = 0x1C, .file = "bn5ds.nds", .win_songs = { BN5_SONG_VICTORY, BN5_SONG_FANFARE }

static const XRomLayout xlayouts[XROM_COUNT] = {
	/* (tables found by their structure beside BN6's own, docs/rom/) */
	[XROM_BN5_DS_US] = { "Mega Man Battle Network 5: Double Team DS (USA)", "251ac54ed93e680a64b2fc51f2b806d6b768acfc", "A5TE", DOUBLE_TEAM, .ds = &rom_ds_us },
	[XROM_BN4_RED_SUN_US] = { "Mega Man Battle Network 4: Red Sun (USA)", "a97e96a7da03abd70f7953328e511b9fa29179f1", "B4WE", RED_SUN,
		.title = { 0x7F0D0C, 0x7F3EB4, 0x7F0AE8 } },
};

/* The other cartridges that fill a slot. A Japanese one is laid out as its
 * USA edition before anything reads it (rom_jp.h). */
static const XRomLayout editions[] = {
	{ "Rockman EXE 5 DS: Twin Leaders (Japan)", "91c0e8cbab2b1887e73f9f0275514965f51f29b8", "A5TJ", DOUBLE_TEAM, .ds = &rom_ds_jp },
	{ "Mega Man Battle Network 4: Blue Moon (USA)", "5e017c803ddc768efb8010314b46bc17e9757f71", "B4BE", BLUE_MOON,
		.title = { 0x7F07B4, 0x7F3DC4, 0x7F0590 } },
	{ "Rockman EXE 4: Tournament Red Sun (Japan)", "7efe1b77c39b58e1400af5392bec313003fa7861", "B4WJ", RED_SUN, .jp = &rom_jp_bn4rs,
		.title = { 0x7DA1CC, 0x7DDE08, 0x7D9C0C } },
	{ "Rockman EXE 4: Tournament Blue Moon (Japan)", "c4302ada1ff652c740dff51df6dec801fd5b7854", "B4BJ", BLUE_MOON, .jp = &rom_jp_bn4bm,
		.title = { 0x7D9D2C, 0x7DD93C, 0x7D976C } },
};

XRom XR[XROM_COUNT];

/* (B4BE and B4BJ to B4WE and B4WJ) */
static bool blue_moon(const XRomLayout *l) { return l && l->code[2] == 'B'; }
bool xrom_blue_moon(void) { return blue_moon(XR[XROM_BN4_RED_SUN_US].layout); }

const NetAreaDef *net_area_def(int area) {
	if (area < 0) return NULL;
	if (area < NET_AREAS) return R.layout ? &R.layout->net_area[area] : NULL;
	int k = area - NET_AREAS;
	for (int i = 0; i < XROM_COUNT && k < XAREAS_MAX; ++i) {
		if (k < xlayouts[i].nareas) return XR[i].data ? &xlayouts[i].areas[k] : NULL;
		k -= xlayouts[i].nareas;
	}
	return NULL;
}

const XRomLayout *xrom_layout(int xrom) { return xrom >= 0 && xrom < XROM_COUNT ? &xlayouts[xrom] : NULL; }

#ifdef __EMSCRIPTEN__
/* A local HTTP server on the player's LAN may lack Web Crypto. */
const char *cw_rom_digest(void);
EMSCRIPTEN_KEEPALIVE const char *cw_rom_digest(void) {
	static char hex[41];
	const char *path = "/tmp/cw-rom.gba";
	uint8_t head[1];
	long len = rom_file_head(path, head, sizeof head);
	hex[0] = 0;
	if (len != ROM_SIZE && len != BN5_DS_SIZE) return hex;
	size_t n = (size_t)len;
	uint8_t *data = malloc(n);
	if (data && rom_file_read(path, data, n)) sha1_hex(data, n, hex);
	free(data);
	return hex;
}

/* The page stages one archive in MEMFS. Only the verified cartridge ever
 * reaches IndexedDB. Use the same ZIP reader as a desktop selection. */
int cw_rom_unpack(void);
EMSCRIPTEN_KEEPALIVE int cw_rom_unpack(void) {
	const char *zip = "/tmp/cw-rom.zip";
	uint8_t head[0xB0];
	long size = rom_file_head(zip, head, sizeof head);
	if (size == ROM_FILE_NONE) return 0;
	if (size != ROM_SIZE && size != BN5_DS_SIZE) return -1;
	size_t n = (size_t)size;
	uint8_t *data = malloc(n);
	bool ok = data && rom_file_read(zip, data, n);
	if (ok) {
		FILE *out = fopen("/tmp/cw-rom.gba", "wb");
		ok = out && fwrite(data, 1, n, out) == n;
		if (out) ok = fclose(out) == 0 && ok;
	}
	free(data);
	return ok ? 1 : -1;
}
#endif

/* A sum of words and a sum of those sums, which tells their order too. The
 * bytes start on a word and end on one. */
typedef struct { uint32_t sum, order; } Sums;

static void sums_add(Sums *s, const uint8_t *data, size_t n) {
	const uint8_t *p = __builtin_assume_aligned(data, 4);
	uint32_t sum = s->sum, order = s->order;
	for (size_t i = 0; i < n; i += 4) {
		uint32_t w;
		memcpy(&w, p + i, 4);
		order += sum += w;
	}
	*s = (Sums){ sum, order };
}

static uint32_t sums_of(Sums s) { return s.sum ^ rol(s.order, 16); }

/* Hash and gather the DS cartridge in one pass, including inside a ZIP.
 * Both the file and each chunk are multiples of a SHA-1 block. */
typedef struct {
	Sha1 hash;
	Sums sums;               /* of the chunks wanted */
	const uint8_t *wanted;   /* the chunks that hold something of the view's */
	DsSource *src;
	uint8_t *view;
	uint32_t off;
	bool whole;              /* every chunk read, for its SHA-1 */
} DsRead;

static void ds_chunk(void *ctx, const uint8_t *data, size_t n) {
	DsRead *r = ctx;
	if (r->whole) for (size_t i = 0; i < n; i += 64) sha1_block(&r->hash, data + i);
	if (r->wanted[r->off / ROM_FILE_CHUNK]) {
		sums_add(&r->sums, data, n);
		rom_ds_feed(r->src, r->view, data, r->off, (uint32_t)n);
	}
	r->off += (uint32_t)n;
}

/* The view made from the cartridge. `kept` 0 checks the SHA-1 of the whole
 * file and of the view, and gives the sums of both to keep. A start that
 * has them reads the two fifths of the file it wants and checks their sums
 * (5 of a PSP's 6 seconds, docs/rom/bn5-ds.md). Either way nothing looks
 * into the bytes before their own check has passed. */
static bool ds_view(const char *path, uint8_t *view, const XRomLayout *layout, unsigned long long *kept) {
	uint8_t wanted[BN5_DS_SIZE / ROM_FILE_CHUNK];
	char hex[41];
	DsSource *src = rom_ds_source(layout->ds);
	if (!src) return false;
	for (uint32_t i = 0; i < sizeof wanted; ++i) wanted[i] = rom_ds_feed(src, view, NULL, i * ROM_FILE_CHUNK, ROM_FILE_CHUNK);
	DsRead r = { .hash = sha1_initial, .wanted = wanted, .src = src, .view = view, .whole = !*kept };
	bool ok = rom_file_chunks(path, BN5_DS_SIZE, r.whole ? NULL : wanted, ds_chunk, &r);
	uint32_t read = sums_of(r.sums);
	if (r.whole) sha1_end(r.hash, NULL, r.off, 0, hex);
	ok = ok && (r.whole ? !strcmp(hex, layout->sha1) : read == (uint32_t)(*kept >> 32)) && rom_ds_prepare(view, src);
	free(src);
	if (!ok) return false;
	Sums made = { 0, 0 };
	sums_add(&made, view, ROM_SIZE);
	if (!r.whole) return sums_of(made) == (uint32_t)*kept;
	/* Pin the complete result, including the code, art and audio. */
	sha1_hex(view, ROM_SIZE, hex);
	*kept = (unsigned long long)read << 32 | sums_of(made);
	return !strcmp(hex, layout->ds->view);
}

static bool ds_load(const char *path, uint8_t *view, const XRomLayout *layout) {
	long long mtime;
	bool keeps = rom_time(path, BN5_DS_SIZE, &mtime);
	unsigned long long kept = 0;
	char hex[41];
	const bool known = keeps && rom_cache_get(path, mtime, &kept, hex) && !strcmp(hex, layout->sha1);
	if (known && ds_view(path, view, layout, &kept)) return true;
	/* (another file, or a build that makes the view another way) */
	if (known) memset(view, 0, ROM_SIZE);
	kept = 0;
	if (!ds_view(path, view, layout, &kept)) return false;
	if (keeps) rom_cache_put(path, mtime, kept, layout->sha1);
	return true;
}

bool xrom_load(const char *path) {
	uint8_t head[0xB0];
	long size = rom_file_head(path, head, sizeof head);
	if (size < (long)sizeof head) return false;
	const char *code = rom_code(head);
	int id = xrom_of_code(code);
	if (id < 0) { wrong_edition(code); return false; }
	if (XR[id].data) return false;
	const XRomLayout *layout = xrom_edition(code);
	bool ds = layout->ds != NULL, whole = size == (ds ? (long)BN5_DS_SIZE : (long)ROM_SIZE);
	uint8_t *data = !whole ? NULL : ds ? calloc(ROM_SIZE, 1) : malloc(ROM_SIZE);
	char hex[41] = "";
	if (whole && !data) return false;
	bool ok = whole && (ds ? ds_load(path, data, layout) : rom_file_read(path, data, ROM_SIZE) && rom_hash_check(path, data, ROM_SIZE, layout->sha1, hex) &&
		(!layout->jp || rom_jp_prepare(data, layout->jp)));
	if (!ok) {
		rejected[1 + id] = ds ? "Check your copy of BN5 Double Team DS or Twin Leaders DS." : "Check your copy of BN4 Red Sun or Blue Moon.";
		free(data);
		return false;
	}
	if (blue_moon(layout)) rom_blue_prepare(data);
	XR[id] = (XRom){ data, layout, "" };
	snprintf(XR[id].path, sizeof XR[id].path, "%s", path);
	return true;
}

const XRomLayout *xrom_edition(const char *code) {
	for (int i = 0; i < XROM_COUNT; ++i)
		if (!memcmp(code, xlayouts[i].code, 4)) return &xlayouts[i];
	for (size_t i = 0; i < sizeof editions / sizeof *editions; ++i)
		if (!memcmp(code, editions[i].code, 4)) return &editions[i];
	return NULL;
}

int xrom_of_code(const char *code) {
	const XRomLayout *l = xrom_edition(code);
	for (int i = 0; l && i < XROM_COUNT; ++i)
		if (!strcmp(l->tag, xlayouts[i].tag)) return i;
	return -1;
}

const char *rom_code(const uint8_t *head) {
	const char *ds = (const char *)head + BN5_DS_CODE;
	return xrom_of_code(ds) >= 0 ? ds : (const char *)head + 0xAC;
}

/* Any DS game's header: its logo's checksum, one on every card (docs/rom/bn5-ds.md) */
static bool ds_header(const uint8_t *head) { return head[BN5_DS_LOGO_SUM] == 0x56 && head[BN5_DS_LOGO_SUM + 1] == 0xCF; }

static bool xrom_missing(void) { return (roms_missing() & ~ROM_BN6_BIT) != 0; }

/* The folders asked for a ROM so far */
static char *places[12];

static void place_note(const char *dir) {
	size_t i = 0;
	while (i < sizeof places / sizeof *places && places[i] && strcmp(places[i], dir)) ++i;
	if (i < sizeof places / sizeof *places && !places[i]) places[i] = strdup(dir);
}

const char *rom_place(int i) { return i >= 0 && i < (int)(sizeof places / sizeof *places) ? places[i] : NULL; }

int xrom_find(const char *dir) {
	place_note(dir);
	DIR *d = xrom_missing() ? opendir(dir) : NULL;
	if (d) {
		struct dirent *e;
		while (xrom_missing() && (e = readdir(d))) {
			if (!rom_file_ours(e->d_name)) continue;
			char path[1024];
			snprintf(path, sizeof path, "%s/%s", dir, e->d_name);
			xrom_load(path);
		}
		closedir(d);
	}
	int have = 0;
	for (int i = 0; i < XROM_COUNT; ++i) have += XR[i].data != NULL;
	return have;
}

int xrom_find_beside(void) {
	char dir[1024];
	snprintf(dir, sizeof dir, "%s", R.path);
	char *slash = strrchr(dir, '/'), *back = strrchr(dir, '\\');
	if (back > slash) slash = back;
	if (slash) *slash = 0;
	else snprintf(dir, sizeof dir, ".");
	return xrom_find(dir);
}

bool rom_find(const char *dir, char *msg, size_t msglen) {
	rom_find_close = false;
	place_note(dir);
	DIR *d = opendir(dir);
	snprintf(msg, msglen, "Put your Mega Man Battle Network 6: Cybeast Gregar ROM (USA or Japan) in %s", dir);
	if (!d) return false;
	struct dirent *e;
	bool found = false;
	char last[512] = "";
	while (!found && (e = readdir(d))) {
		if (!rom_file_ours(e->d_name)) continue;
		char path[1024];
		snprintf(path, sizeof path, "%s/%s", dir, e->d_name);
		/* (a zip that holds no ROM, an archive among the downloads, is no near
		 * miss, nor is a DS game: BN5's is looked for below) */
		char why[512];
		uint8_t head[BN5_DS_LOGO_SUM + 2] = { 0 };
		found = rom_load_file(path, why, sizeof why);
		if (found) break;
		long size = rom_file_head(path, head, sizeof head);
		if (size == ROM_FILE_NONE || (size >= (long)sizeof head && (ds_header(head) || xrom_of_code(rom_code(head)) >= 0))) continue;
		snprintf(last, sizeof last, "%s", why);
	}
	closedir(d);
	/* Show the other verified slots even when Gregar is missing. */
	if (!found) xrom_find(dir);
	if (!found && last[0]) snprintf(msg, msglen, "%s", last);
	rom_find_close = !found && last[0];
	return found;
}

bool rom_find_in(const char *const *dirs, size_t count, char *msg, size_t n) {
	char first[512] = "", close[512] = "";
	for (size_t i = 0; i < count; ++i) place_note(dirs[i]);
	for (size_t i = 0; i < count; ++i) {
		if (rom_find(dirs[i], msg, n)) {
			/* rom_load_file has checked BN6's neighbours already. */
			for (size_t k = 0; k < count && xrom_missing(); ++k)
				if (k != i) xrom_find(dirs[k]);
			return true;
		}
		if (!i) snprintf(first, sizeof first, "%s", msg);
		if (rom_find_close && !close[0]) snprintf(close, sizeof close, "%s", msg);
	}
	rom_find_close = close[0] != 0;
	snprintf(msg, n, "%s", close[0] ? close : first);
	return false;
}
