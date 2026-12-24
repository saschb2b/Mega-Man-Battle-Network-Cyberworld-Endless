/* title_setup_text.h. Menu words, short and plain: what each row sets,
 * and in the information box what the choice under the cursor does, as
 * KeyItem's says what an item is. */
#include "title_setup_text.h"

#include <stdio.h>
#include "save.h"
#include "xchips_text.h"

const char *setup_partner_note(char *buf, size_t n, int ai, int editing) {
	if (editing) return "Choose a chip code.|{A}Keep {B}Undo";
	if (!ai) return "{<>}Bring one from your card|Its chip takes a Mega slot.";
	const PartnerHistory *h = &profile.den[ai];
	int form = partner_home_form(ai);
	if (!h->runs) {
		char call[32];
		xchips_text_call(call, sizeof call, ai, form);
		snprintf(buf, n, "%s   1 Mega   %dMB|%s|{A}Pick code", partner_rank(form), partner_mb(form), call);
		return buf;
	}
	snprintf(buf, n, "%s   1 Mega   %dMB|%u calls   %u KOs|{A}Pick code", partner_rank(form), partner_mb(form),
		h->last_calls, h->last_finishes);
	return buf;
}

/* (in SetupWord's order, its name beside each) */
static const char *const words[] = {
	"JACK-IN SETUP",   /* SW_TITLE */
	"JACK IN",   /* SW_START_HINT */
	"RUN",   /* SW_TAB_RUN */
	"HELP",   /* SW_TAB_HELP */
	"EXTRAS",   /* SW_TAB_EXTRAS */
	"Net",   /* SW_NET */
	"Folder",   /* SW_FOLDER */
	"Power",   /* SW_POWER */
	"Threat",   /* SW_THREAT */
	"Partner",   /* SW_PARTNER */
	"Form",   /* SW_FORM */
	"Pick one starting power. Guardians still give theirs.",   /* SW_POWER_NOTE */
	"Short",   /* SW_SHORT */
	"Endless",   /* SW_ENDLESS */
	"None",   /* SW_NONE */
	"On",   /* SW_ON */
	"Off",   /* SW_OFF */
	"NEXT",   /* SW_NEXT */
	"JACK IN!",   /* SW_JACK_IN */
	"INFORMATION",   /* SW_INFORMATION */
	"NEW",   /* SW_NEW */
	"Three acts, then the Nest",   /* SW_SHORT_NOTE */
	"Three acts, then the Nest. Win it for the endless net",   /* SW_SHORT_WIN_NOTE */
	"The net repeats, harder each time",   /* SW_ENDLESS_NOTE */
	"The net as it comes",   /* SW_THREAT0_NOTE */
	"The net as it comes. Win it for threat 1",   /* SW_THREAT0_WIN_NOTE */
	"Delete a Cross Navi to start in his Cross",   /* SW_CROSS_NONE_NOTE */
	"From the first battle",   /* SW_CROSS_CHOSEN_NOTE */
	"Start in more: delete Navis",   /* SW_CROSS_MORE */
	"Your other runs stay saved.|Next, choose your helpers.",   /* SW_KEEP_NOTE */
	"Next, the helpers: each on or off. A helped run's summary names them",   /* SW_NEXT_HELP_NOTE */
	"Next, the extras: what the run adds to BN6, each on or off",   /* SW_NEXT_EXTRAS_NOTE */
	"Into the net with these. They stay for the next run",   /* SW_GO_NOTE */
	"Crosses and BeastOut. Guardians give Crosses",   /* SW_FORM_CROSS_NOTE */
	"BN5's Souls. Guardians give Souls",   /* SW_FORM_BN5_NOTE */
	"BN4's Souls. Guardians give Souls",   /* SW_FORM_BN4_NOTE */
	"More forms: delete BN5's or BN4's Navis",   /* SW_FORM_MORE */
	"BN5's Souls and folder. Guardians give Souls",   /* SW_FORM_BN5_START_NOTE: with the Standard folder, BN5's own start */
	"BN4's Souls and folder. Guardians give Souls",   /* SW_FORM_BN4_START_NOTE */
	"From the first battle. Guardians give the rest",   /* SW_START_REST_NOTE */
	"Win a Soul to start with it",   /* SW_SOUL_NONE_NOTE */
	"SoulT+1",   /* SW_SOULT */
	"Each unison a turn longer, from the first battle",   /* SW_SOULT_NOTE */
	"LOCKED",   /* SW_LOCKED */
	"Seed",   /* SW_SEED */
	"Random",   /* SW_RANDOM */
	"A new net each time.|{A}Type a seed",   /* SW_SEED_RANDOM_NOTE */
	"Same seed, setup, ROMs and|version: the same net",   /* SW_SEED_NOTE */
	"Opens nothing. No record",   /* SW_SEED_QUIET */
	"Up or Down turns the digit.|{<>}Move   {A}Done",   /* SW_SEED_EDIT_NOTE */
	"{B}Undo",   /* SW_SEED_UNDO */
};
const char *setup_word(SetupWord w) {
	_Static_assert(sizeof words / sizeof *words == SW_COUNT, "a word for each SetupWord");
	return (unsigned)w < SW_COUNT ? words[w] : "";
}

const char *setup_seed_code(char *buf, size_t n, uint32_t seed) {
	snprintf(buf, n, "%08X", (unsigned)seed);
	return buf;
}

/* (its costs said: BN6's own weakness, which a playtester was told wrong;
 * and "break it": a playtester knew it from BN6, a newer player would not) */
const char *setup_cross_note(char *buf, size_t n, const char *strong, const char *weak) {
	if (strong) snprintf(buf, n, "%s.|%s hits do 2x and break it", strong, weak);
	else snprintf(buf, n, "From the first battle. %s hits do 2x and break it", weak);
	return buf;
}

const char *setup_form_best(char *buf, size_t n, int rung) {
	if (rung < 0) snprintf(buf, n, "No win yet in this form");
	else snprintf(buf, n, "Best win: threat %d", rung);
	return buf;
}

const char *setup_helper_note(char *buf, size_t n, const char *about, const char *more) {
	if (more) snprintf(buf, n, "%s. %s", about, more);
	else snprintf(buf, n, "%s", about);
	return buf;
}

const char *setup_folder_count(char *buf, size_t n, int open, int all) {
	snprintf(buf, n, "%d/%d", open, all);
	return buf;
}

/* (the kind of deed, never the deed: "Opens when something big falls") */
const char *setup_folder_hint(char *buf, size_t n, const char *hint) {
	snprintf(buf, n, "Opens %s", hint);
	return buf;
}

/* (heard: the deed, as the summary says it, "Delete any guardian to open it") */
const char *setup_folder_heard(char *buf, size_t n, const char *opens) {
	snprintf(buf, n, "%c%s to open it", opens[0] >= 'a' && opens[0] <= 'z' ? opens[0] - 'a' + 'A' : opens[0], opens + 1);
	return buf;
}
