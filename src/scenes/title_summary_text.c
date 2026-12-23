/* title_summary_text.h. Menu words, short and plain: the screens' names,
 * outcome tags, fight kinds and telemetry labels, as BN6's RESULT names
 * DeleteTime and Busting LV. */
#include "title_summary_text.h"

#include <stdio.h>

#include "game.h"
#include "run.h"

/* (in SummaryText's order, its name beside each) */
static const char *const words[] = {
	"RESULT",        /* SM_RESULT */
	"RECORDS",       /* SM_RECORDS */
	"NAVIGATOR",     /* SM_NAVIGATOR */
	"INFORMATION",   /* SM_INFORMATION */
	"DELETED",       /* SM_DELETED */
	"CLEARED",       /* SM_CLEARED */
	"DIVE OVER",     /* SM_DIVE_OVER */
	"The Nest",      /* SM_FALLEN */
	"Unknown Foe",   /* SM_UNKNOWN_FOE */
	"REACHED",       /* SM_REACHED */
	"VIRUSES",       /* SM_VIRUSES */
	"NAVIS",         /* SM_NAVIS */
	"LIBRARY",       /* SM_LIBRARY */
	"BEST",          /* SM_BEST */
	"THIS WEEK",     /* SM_WEEK */
	"NEW",           /* SM_NEW */
	"WEEKLY DIVE",   /* SM_DIVE */
	"CREW",          /* SM_CREW */
	"BOARD",         /* SM_PLACE */
	"Finds stay in the Deep Net. CONTINUE is your own run.",   /* SM_DIVE_BACK */
	"Finds stay in the Deep Net. NEW GAME is your own run.",   /* SM_DIVE_NEW */
	"A typed seed's net. It opens nothing and sets no record",   /* SM_SEEDED */
	"Folder",        /* SM_FOLDER */
	"Form",          /* SM_FORM */
	"Net",           /* SM_NET */
	"Short",         /* SM_NET_SHORT */
	"Endless",       /* SM_NET_ENDLESS */
	"Deep Net",      /* SM_NET_DEEP */
};
const char *summary_text(SummaryText w) {
	_Static_assert(sizeof words / sizeof *words == SM_COUNT, "a word for each SummaryText");
	return (unsigned)w < SM_COUNT ? words[w] : "";
}

const char *summary_fight_kind(int kind) {
	switch (kind) {
	case END_SUPER_BOSS: return "SUPER BOSS";
	case END_GUARDIAN:   return "GUARDIAN";
	case END_DUEL:       return "RIVAL DUEL";
	case END_GATE:       return "NAVI GATE";
	case END_COPY:       return "GLITCH COPY";
	case END_SERVER:     return "SERVER";
	case END_DARKLOID:   return "DARK LAYER";
	case END_CREW:       return "CREW BATTLE";
	case END_WON:        return "SHORT NET";
	case END_VIRUS:      return "VIRUS SQUAD";
	default:             return "";
	}
}

const char *summary_fight_key(int kind) {
	switch (kind) {
	case END_SUPER_BOSS: return "superboss";
	case END_GUARDIAN:   return "guardian";
	case END_DUEL:       return "duel";
	case END_GATE:       return "gate";
	case END_COPY:       return "copy";
	case END_SERVER:     return "server";
	case END_DARKLOID:   return "darkloid";
	case END_CREW:       return "crew";
	case END_WON:        return "won";
	case END_VIRUS:      return "virus";
	default:             return "none";
	}
}

const char *summary_crew(char *buf, size_t n, int fought, int won) {
	if (!fought) snprintf(buf, n, "None");
	else snprintf(buf, n, "%d/%d won", won, fought);
	return buf;
}

/* an English place's ending: 1st, 2nd, 3rd, 4th, 11th, 21st (the PET's font has no "#") */
static const char *ordinal(int n) {
	if (n % 100 >= 11 && n % 100 <= 13) return "th";
	return n % 10 == 1 ? "st" : n % 10 == 2 ? "nd" : n % 10 == 3 ? "rd" : "th";
}

const char *summary_place(char *buf, size_t n, int place) {
	if (place > 0) snprintf(buf, n, "%d%s", place, ordinal(place));
	else snprintf(buf, n, "%s", place ? "No link" : "Asking...");
	return buf;
}

const char *summary_layer(char *buf, size_t n, int layer) {
	snprintf(buf, n, "Layer %d", layer);
	return buf;
}

const char *summary_library(char *buf, size_t n, int count, int added) {
	if (added) snprintf(buf, n, "%d (+%d)", count, added);
	else snprintf(buf, n, "%d", count);
	return buf;
}

const char *summary_hp(char *buf, size_t n, int hp, int max_hp) {
	snprintf(buf, n, "HP %d/%d", hp, max_hp);
	return buf;
}

const char *summary_extra_foes(char *buf, size_t n, int extra) {
	snprintf(buf, n, "+%d", extra);
	return buf;
}

const char *summary_band(char *buf, size_t n, const char *helpers, const char *off) {
	if (helpers && off) snprintf(buf, n, "HELP:%s OFF:%s", helpers, off);
	else if (helpers) snprintf(buf, n, "HELP:%s", helpers);
	else snprintf(buf, n, "OFF:%s", off ? off : "");
	return buf;
}

const char *summary_band_count(char *buf, size_t n, int on, int off) {
	if (on && off) snprintf(buf, n, "HELP:%d OFF:%d", on, off);
	else if (on) snprintf(buf, n, "HELP:%d ON", on);
	else snprintf(buf, n, "OFF:%d", off);
	return buf;
}

const char *summary_threat(char *buf, size_t n, int threat) {
	snprintf(buf, n, "THREAT %d", threat);
	return buf;
}

const char *summary_net_mode(char *buf, size_t n, int mode, int threat) {
	const char *base = summary_text(mode == RUN_SHORT ? SM_NET_SHORT : SM_NET_ENDLESS);
	if (threat > 0) snprintf(buf, n, "%s  Threat %d", base, threat);
	else snprintf(buf, n, "%s", base);
	return buf;
}

const char *summary_form(char *buf, size_t n, const char *form_name, const char *cross_navi) {
	if (cross_navi && *cross_navi) snprintf(buf, n, "%s (%s)", form_name, cross_navi);
	else snprintf(buf, n, "%s", form_name ? form_name : "");
	return buf;
}

const char *summary_seed(char *buf, size_t n, const char *code) {
	snprintf(buf, n, "SEED %s", code);
	return buf;
}
