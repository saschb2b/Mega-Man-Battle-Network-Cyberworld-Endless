/* A moved chip's name in BN6's eight cells (xchips_cells.h). */
#include "xchips_cells.h"

#include <stdbool.h>

#include "bn6_chips.h"
#include "rom_text.h"

/* The names the series spelt short itself, each a letter dropped from the name as the install spells it (BN5's DS mark
 * the two letters D and S): BN4 Red Sun's own names of the chips it shares (its chips 241, 244 and 262, read from its
 * archive, the D and S letters there), BN6's of TomahawkMan; the rest the smallest cut the series' own make: "Man" as
 * "Mn" (BN5's NumbrMn[SP], ShadoMn[SP]), "Mn" as "M" before the mark (BN4's ProtoMDS), a vowel of Colonel. Their cells
 * are the name's, counted from 0 (docs/multirom/chip-registry.md, A name in eight cells, lists them all) */
static const struct { uint8_t game; uint16_t index; uint8_t cut; } cuts[] = {
	{ 5, 226, 5 },   /* GyroManDS: GyroMnDS */
	{ 5, 229, 6 },   /* NaplmMnDS: NaplmMDS */
	{ 5, 232, 1 },   /* SerchMnDS: SrchMnDS */
	{ 5, 235, 6 },   /* MagntMnDS: MagntMDS */
	{ 5, 241, 6 },   /* ProtoMnDS: ProtoMDS */
	{ 5, 244, 4 },   /* NumbrMnDS: NumbMnDS, BN4's 244 */
	{ 5, 247, 5 },   /* ColonelDS: ColonlDS */
	{ 5, 250, 6 },   /* ShadoMnDS: ShadoMDS, as BN4's ProtoMDS (its 241) */
	{ 5, 253, 3 },   /* TmhwkMnDS: TmhkMnDS, BN6's TmhkMan */
	{ 5, 256, 6 },   /* KnigtMnDS: KnigtMDS */
	{ 5, 259, 5 },   /* ToadManDS: ToadMnDS */
	{ 5, 262, 4 },   /* ShadeMnDS: ShadMnDS, BN4's 262 */
	{ 5, 265, 5 },   /* BlizManDS: BlizMnDS */
	{ 5, 268, 6 },   /* CloudMnDS: CloudMDS */
	{ 5, 271, 6 },   /* CosmoMnDS: CosmoMDS */
	{ 5, 274, 5 },   /* LarkManDS: LarkMnDS */
	{ 5, 277, 5 },   /* GridManDS: GridMnDS */
};

int xchips_cells_cut(int game, int index) {
	for (size_t i = 0; i < sizeof cuts / sizeof *cuts; ++i)
		if (cuts[i].game == game && cuts[i].index == index) return cuts[i].cut;
	return -1;
}

static bool small(int ch) { return ch >= 'a' && ch <= 'z'; }
static bool vowel(int ch) { return ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u'; }

/* a katakana, and one of the two a Japanese name reads without: the long vowel's bar and the small tsu */
#define LONG_VOWEL 0x30FC
#define SMALL_TSU 0x30C3
static bool kana(int ch) { return ch >= 0x30A1 && ch <= LONG_VOWEL; }
static bool light(int ch) { return ch == LONG_VOWEL || ch == SMALL_TSU; }

/* the letter to drop of a name's `n` (one past eight with no listed cut): the last small vowel past its first letter,
 * a Japanese name's last bar or small tsu, else its last small letter or kana there, else its last */
static int smallest_cut(const int *name, int n) {
	for (int i = n - 1; i > 0; --i)
		if (vowel(name[i]) || light(name[i])) return i;
	for (int i = n - 1; i > 0; --i)
		if (small(name[i]) || kana(name[i])) return i;
	return n - 1;
}

void xchips_cells_fit(int game, int index, char *name) {
	int ch[ROM_NAME + 1], n = 0;
	for (const char *s = name; n < ROM_NAME && (ch[n] = text_next(&s)) != 0;) ++n;
	if (n <= BN6_CHIP_NAME_CELLS) return;
	/* (a listed cut where it drops a small letter, as listed: a Japanese cartridge's name has none) */
	int cut = xchips_cells_cut(game, index);
	if (cut < 0 || cut >= n || !small(ch[cut])) cut = smallest_cut(ch, n);
	for (;; cut = smallest_cut(ch, n)) {
		for (--n; cut < n; ++cut) ch[cut] = ch[cut + 1];
		if (n <= BN6_CHIP_NAME_CELLS) break;
	}
	size_t at = 0;
	for (int i = 0; i < n; ++i) at += text_put(name + at, ROM_NAME - at, ch[i]);
}
