/* boss_field.h: BN6's fixed battles, its story's and its guests', then its
 * areas' random ones, where the SP Navis roam. */
#include "boss_field.h"

#include "bn6_battler.h"
#include "data.h"
#include "formations.h"
#include "rom.h"
#include "run.h"

#define BUS 0x08000000u

/* (MegaMan against him alone: BN6 has scripted fights with a virus beside a Navi) */
static bool his(const Formation *f, int id) { return f->n == 1 && f->ent[0].id == id; }

static bool battle_of(int id, Formation *out) {
	if (!R.data || id < 0) return false;
	for (uint32_t r = BN6_BATTLE_LIST0 - BUS; r + 16 <= ROM_SIZE && R.data[r] != 0xFF; r += 16)
		if (formation_read(r, out) && his(out, id)) return true;
	for (int b = 0; b < BIOME_COUNT; ++b) {
		const Formation *list;
		for (int i = 0, n = formations_of(b, &list); i < n; ++i)
			if (his(&list[i], id)) {
				*out = list[i];
				return true;
			}
	}
	return false;
}

void boss_field_set(Encounter *e) {
	Foe *navi = &e->foes[0];
	Formation f;
	int v = navi->version;
	navi->col = 4;
	navi->row = 1;
	e->player = e->nobj = 0;
	while (v >= 0 && !battle_of(enemy_id(1, navi->family, v), &f)) --v;
	if (v < 0) return;
	navi->col = (f.ent[0].panel & 15) - 1;
	navi->row = (f.ent[0].panel >> 4) - 1;
	e->player = f.player;
	for (int i = 0; i < f.nobj && e->nobj < MAX_FIELD_OBJS; ++i) {
		/* (an SP's Mystery Data is his area's, not his) */
		if (f.obj[i].kind >> 4 == FIELD_GEM) continue;
		e->obj[e->nobj].kind = f.obj[i].kind;
		e->obj[e->nobj].panel = f.obj[i].panel;
		e->obj[e->nobj++].arg = f.obj[i].id;
	}
}
