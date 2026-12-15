/* The handoff to the optional phone and the keys of the signal picker.
 * The phone may light a pulse. Only the player's own keys cut a line. */
#include "crosstalk_state.h"

#include "audio.h"
#include "director.h"
#include "director_keys.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "platform_radio.h"
#include "fork_words.h"
#include "talk.h"

void radio_phone_close(void) {
	radio_close();
	CT.pairing = CT.paired = CT.error = false;
	CT.size = 0;
}

void radio_phone_update(void) {
	if (CT.ping) --CT.ping;
	if (CT.echo) --CT.echo;
	if (!CT.size) return;
	int event = radio_poll();
	if (event == RADIO_CLOSED) {
		CT.size = 0;
		CT.error = true;
		CT.paired = false;
	} else if (event == RADIO_JOIN || event == RADIO_PULSE) {
		CT.pairing = false;
		CT.paired = true;
		if (event == RADIO_PULSE) {
			CT.echo = CT.ping;
			CT.ping = 64;
		}
	}
}

static void pair(void) {
	if (CT.paired || CT.pairing) {
		radio_phone_close();
		audio_sfx(SFX_CANCEL);
		return;
	}
	char url[96];
	if (radio_listen(url, sizeof url)) CT.size = qr_make(url, CT.code);
	CT.pairing = true;
	CT.error = !CT.size;
	if (CT.error) radio_close();
	audio_sfx(CT.error ? SFX_ERROR : SFX_DESC_OPEN);
}

/* A held on the way onto a pad cannot cut it. Walking away changes
 * nothing. L is what MegaMan hears here, as on the rest of the Net. */
bool director_radio_action(bool a, bool l, bool r) {
	if (!director_radio_at() && !(CT.field && CT.dock && !D.map_shown && r)) return false;
	if (r) {
		CT.was = KEY_R;
		pair();
	} else if (l) {
		talk_start(fork_radio_read(CT.cursor, CT.paired), FACE_MEGAMAN);
	} else if (a) {
		CT.chosen = CT.cursor;
		flag_set(RADIO_CUT_FLAG + CT.chosen);
		D.checkpoint = true;
		CT.go = 24;
		audio_sfx(SFX_CONFIRM);
	}
	return true;
}

void director_radio_keys(uint32_t keys) {
	uint32_t now = keys & ~CT.was;
	CT.was = keys;
	radio_phone_update();
	if (CT.pairing && (now & (KEY_B | KEY_R))) pair();
}
