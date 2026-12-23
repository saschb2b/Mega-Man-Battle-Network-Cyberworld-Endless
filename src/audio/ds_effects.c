/* ds_effects.h: the effects' players, each a DS driver (ds_state.h) with a
 * sequence for every effect that sounds. */
#include "ds_effects.h"

#include <stddef.h>
#include <string.h>

#include "bytes.h"
#include "ds_state.h"

#define ROW 32               /* an SSAR's list of its sequences: each a place, a bank, a volume, two priorities and a player */
#define ROW_BYTES 12
#define NO_ROW 0xFFFFFFFFu
#define COMMANDS_AT 24       /* where it says where they start */

static DsEffects players[DS_EFFECTS_PLAYERS];
static bool on[DS_EFFECTS_PLAYERS];   /* one sounds, or may */

/* The effect's row in the archive, NULL none: nor of another bank, whose are voices */
static const uint8_t *row_of(int id) {
	const DsMusic *music = rom_ds_songs();
	if (!music || id < BN5_DS_SFX_FIRST || id > BN5_DS_SFX_LAST) return NULL;
	const uint8_t *row = music->effects + ROW + ROW_BYTES * id;
	return get32(row) != NO_ROW && !get16(row + 4) ? row : NULL;
}

bool ds_effect_has(int id) { return row_of(id) != NULL; }

/* ---- the DS's rule for its places ---- */

static bool ends(const DsEffects *e, int slot) { return !e->sequence[slot].commands; }

static void cut(DsEffects *e, int slot) {
	ds_seq_cut(&e->driver, &e->sequence[slot]);
	e->effect[slot].id = 0;
}

/* The place an effect of `player` at `priority` takes: the first free one;
 * or, where the player has its most already, the lowest's of its own, which
 * is cut for it. -1 where that one is the higher */
static int place(DsEffects *e, int player, int priority) {
	int count = 0, first = -1, low = -1;
	for (int i = 0; i < DS_EFFECTS_MOST; ++i) {
		DsEffect *x = &e->effect[i];
		if (ends(e, i)) x->id = 0;
		if (!x->id && first < 0) first = i;
		if (!x->id || x->player != player) continue;
		++count;
		if (low < 0 || x->priority < e->effect[low].priority) low = i;
	}
	if (low < 0 || count < rom_ds_songs()->most[player]) return first;
	if (e->effect[low].priority > priority) return -1;
	cut(e, low);
	return low;
}

int ds_effect_load(DsEffects *e, int id) {
	const DsMusic *music = rom_ds_songs();
	const uint8_t *row = row_of(id);
	if (!row) return -1;
	const uint8_t *commands = music->effects + get32(music->effects + COMMANDS_AT);
	int player = row[9] % DS_SOUND_PLAYERS, slot = place(e, player, row[8]);
	if (slot < 0) return -1;
	e->effect[slot] = (DsEffect){ .id = id, .player = (uint8_t)player, .priority = row[8] };
	e->sequence[slot] = (DsSequence){ .track = e->track[slot], .tracks = DS_EFFECT_TRACKS,
		.bank = music->effect_bank.instruments, .waves = music->effect_bank.waves,
		.fader = ds_song_decibels(row[6]), .priority = row[7] };
	ds_seq_start(&e->sequence[slot], commands, get32(row));
	return slot;
}

void ds_effects_clear_all(DsEffects *e) {
	memset(e, 0, sizeof *e);
	ds_driver_clear(&e->driver, e->sequence, DS_EFFECTS_MOST);
}

/* ---- the players ---- */

void ds_effects_drop(DsEffectsPlayer p) {
	if (on[p]) ds_effects_clear_all(&players[p]);
	on[p] = false;
}

void ds_effect_start(DsEffectsPlayer p, int id) {
	if (!ds_effect_has(id)) return;
	ds_out_init();
	if (!on[p]) ds_effects_clear_all(&players[p]);
	on[p] = true;
	ds_effect_load(&players[p], id);
}

void ds_effects_cut(DsEffectsPlayer p) {
	for (int i = 0; on[p] && i < DS_EFFECTS_MOST; ++i) cut(&players[p], i);
}

void ds_effects_mix(DsEffectsPlayer p, int16_t *out, int frames, int share) {
	int32_t to = share * (DS_FULL >> 8) * DS_LOUDNESS >> 8;
	if (on[p] && !ds_out_mix(&players[p].driver, out, frames, to, p == DS_EFFECTS_OF_CLIP ? DS_TO_CLIP : DS_TO_DEVICE)) ds_effects_drop(p);
}

static void louder(uint8_t *than, int loud) {
	if (loud > *than) *than = (uint8_t)loud;
}

int ds_effects_heard(DsEffectsPlayer p, DsEffectHeard *out) {
	const DsEffects *e = &players[p];
	int n = 0;
	for (int i = 0; on[p] && i < DS_EFFECTS_MOST; ++i) {
		if (!e->effect[i].id || ends(e, i)) continue;
		DsEffectHeard h = { .id = e->effect[i].id };
		for (const DsTrack *t = e->track[i]; t < e->track[i] + DS_EFFECT_TRACKS; ++t)
			for (unsigned c = t->head; c != DS_NONE; c = e->driver.channel[c].next) {
				const DsChannel *channel = &e->driver.channel[c];
				int loud = (ds_channel_loudness(channel) >> 3) * ds_voice_loudness(&channel->voice) >> 8;
				louder(channel->kind == DS_WAVE ? &h.wave : channel->kind == DS_PULSE ? &h.pulse : &h.noise, loud);
			}
		out[n++] = h;
	}
	return n;
}
