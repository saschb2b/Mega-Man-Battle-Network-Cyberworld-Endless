/* The handoff to the optional phone and the keys of the signal picker.
 * The phone may light a pulse. Only the player's own keys cut a line. */
#include "crosstalk_state.h"

#include "audio.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "platform_radio.h"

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

void director_radio_keys(uint32_t keys) {
	uint32_t now = CT.frame ? keys & ~CT.was : 0;
	CT.was = keys;
	++CT.frame;
	radio_phone_update();
	if (CT.go) {
		if (--CT.go == 0) {
			CT.chosen = CT.cursor;
			flag_set(MAPSLOT_MD_FLAG + CT.chosen);
			CT.up = false;
			D.checkpoint = true;
		}
		return;
	}
	if (!(keys & KEY_A)) CT.ready = true;
	if (CT.pairing) {
		if (now & (KEY_B | KEY_R)) pair();
		return;
	}
	if (now & KEY_R) { pair(); return; }
	if (now & (KEY_LEFT | KEY_RIGHT)) {
		CT.cursor = (CT.cursor + (now & KEY_LEFT ? 2 : 1)) % 3;
		audio_sfx(SFX_CURSOR);
	} else if ((now & KEY_A) && CT.frame >= 18 && CT.ready) {
		CT.go = 16;
		audio_sfx(SFX_CONFIRM);
	}
}
