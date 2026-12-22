/* launcher_share_text.h. Menu words, plain and short: two lines of the
 * smallest screen's note at most, a long device name in them. */
#include "launcher_share_text.h"

#include <stdio.h>

void copy_button_text(const char *name, char *out, size_t n) { snprintf(out, n, "COPY FROM %s", name); }

void copy_offer_text(const char *name, char *out, size_t n) {
	snprintf(out, n, "%s is on your network. Copy the missing ROMs from it.", name);
}

void copy_asking_text(const char *name, char *out, size_t n) { snprintf(out, n, "Answer Yes on %s to start the copy.", name); }

void copy_coming_text(const char *name, int percent, char *out, size_t n) { snprintf(out, n, "Copying from %s. %d%%", name, percent); }

void copy_end_text(ShareTakeState end, const char *name, char *out, size_t n) {
	switch (end) {
	case TAKE_DECLINED: snprintf(out, n, "%s declined the copy.", name); break;
	case TAKE_NO_ANSWER: snprintf(out, n, "No answer from %s. Try again.", name); break;
	case TAKE_LOST: snprintf(out, n, "Lost %s. Copy again for the rest.", name); break;
	case TAKE_WRONG: snprintf(out, n, "A ROM from %s failed its check. Try again.", name); break;
	case TAKE_UNWRITTEN: snprintf(out, n, "Could not save the ROMs. Free some space and try again."); break;
	case TAKE_CANCELLED: snprintf(out, n, "Copy cancelled."); break;
	default: if (n) out[0] = 0; break;
	}
}

void share_switch_text(const char *name, char *out, size_t n) {
	if (name) snprintf(out, n, "Devices on your network can ask %s for these ROMs. You approve each copy.", name);
	else snprintf(out, n, "Sharing is off. Turn it on to let devices on your network ask for these ROMs.");
}

void share_port_text(int port, char *out, size_t n) { snprintf(out, n, "Cannot share. Another program is using port %d.", port); }

const char *share_ask_word(ShareAskWord w) {
	static const char *const words[] = {
		"wants your ROMs. Allow it?",   /* ASK_WANTS */
		"stopped asking for your ROMs.",   /* ASK_GONE */
		"Yes",   /* ASK_YES */
		"No",   /* ASK_NO */
		"OK",   /* ASK_OK */
	};
	return words[w];
}

void share_sending_text(const char *name, int percent, char *out, size_t n) { snprintf(out, n, "Sending to %s. %d%%", name, percent); }

void share_sent_text(const char *name, bool whole, char *out, size_t n) {
	if (whole) snprintf(out, n, "%s has your ROMs.", name);
	else snprintf(out, n, "The copy to %s was cut off.", name);
}

void share_unread_text(char *out, size_t n) { snprintf(out, n, "Cannot read your ROM files. The copy was declined."); }

const char *share_setting_note(void) {
	return "\n# share_roms: on lets devices on your network ask for a copy of this\n"
		"# computer's ROMs while the game runs. You approve each copy. off answers\n"
		"# no other device.\n";
}
