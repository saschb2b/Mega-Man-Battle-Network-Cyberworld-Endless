/* effects_ds.h, and Double Team DS's effects in the game (audio.h, effects_ds_install). */
#include "effects_ds.h"

#include "audio.h"
#include "bn6.h"
#include "emu.h"
#include "emu_sound.h"
#include "hook.h"
#include "rom.h"
#include "sound_heard.h"
#include "xsong.h"

#define ASKED_MOST 32   /* a frame's: BN6 keeps its own calls of its engine in a list of as many */
/* The line of a frame's 228 its driver is told at of what the frame asked
 * for: it sounds a tick of its own later, some 72 lines, which is when BN6's
 * engine has a sound of its own heard (measured) */
#define TOLD_LINE 84
#define GBA_LINES 228

/* What a frame asked for: a stop of all, and the effects after it in their
 * order; and since the start, for the state dump, how many and the last */
static struct { bool stop; int id[ASKED_MOST], n, count, last; } asked[DS_EFFECTS_PLAYERS];

int effects_ds_of(int slot) {
	int rom = -1, id = xsong_copy_of(slot, &rom);
	return rom == XROM_BN5_DS_US && ds_effect_has(id) ? id : 0;
}

bool effects_ds_met(DsEffectsPlayer p, uint32_t pc, uint32_t r0) {
	int id = pc == BN6_M4A_SONG_START ? effects_ds_of((uint16_t)r0) : 0, i = 0;
	if (pc == BN6_M4A_ALL_STOP) {
		asked[p].stop = true;
		asked[p].n = 0;   /* (those before it would end as they begin) */
	}
	/* (asked for twice in a frame it is one, as the DS's game has it) */
	while (i < asked[p].n && asked[p].id[i] != id) ++i;
	if (id && i == asked[p].n && i < ASKED_MOST) {
		asked[p].id[asked[p].n++] = asked[p].last = id;
		++asked[p].count;
	}
	return id;
}

void effects_ds_mix(DsEffectsPlayer p, int16_t *out, int n) {
	int m = sound_heard_music(), e = sound_heard_effects(), share = sound_heard_share(e, m > e ? m : e);
	int before = asked[p].n || asked[p].stop ? n * TOLD_LINE / GBA_LINES : 0;
	ds_effects_mix(p, out, before, share);
	if (asked[p].stop) ds_effects_cut(p);
	for (int i = 0; i < asked[p].n; ++i) ds_effect_start(p, asked[p].id[i]);
	asked[p].stop = false;
	asked[p].n = 0;
	ds_effects_mix(p, out ? out + 2 * before : NULL, n - before, share);
}

void effects_ds_reset(DsEffectsPlayer p) {
	asked[p].stop = false;
	asked[p].n = 0;
	ds_effects_drop(p);
}

/* ---- the game's ---- */

/* (on the core's thread where it has one, as its frames' sound is mixed there) */
static HookAct met(HookRegs *r, void *user) {
	(void)user;
	return effects_ds_met(DS_EFFECTS_OF_GAME, r->pc, r->r[0]) ? HOOK_RETURN : HOOK_CONTINUE;
}

static void mix(int16_t *out, int n) { effects_ds_mix(DS_EFFECTS_OF_GAME, out, n); }
static void loaded(void) { effects_ds_reset(DS_EFFECTS_OF_GAME); }

void effects_ds_install(void) {
	static bool hooked;
	if (!hooked) hooked = emu_hook(BN6_M4A_SONG_START, met, NULL) && emu_hook(BN6_M4A_ALL_STOP, met, NULL);
	effects_ds_drop();
	emu_sound_beside(mix, loaded);
}

void effects_ds_drop(void) {
	emu_sync();
	effects_ds_reset(DS_EFFECTS_OF_GAME);
}

void effects_ds_describe(FILE *f) {
	DsEffectHeard h[DS_EFFECTS_MOST];
	emu_sync();
	int n = ds_effects_heard(DS_EFFECTS_OF_GAME, h);
	fprintf(f, "dseffects%s", n ? "" : " none");
	for (int i = 0; i < n; ++i) fprintf(f, " %03X", h[i].id);
	fprintf(f, " asked %d last %03X\n", asked[DS_EFFECTS_OF_GAME].count, asked[DS_EFFECTS_OF_GAME].last);
}
