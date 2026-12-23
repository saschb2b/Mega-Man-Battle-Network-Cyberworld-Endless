/* second_text.h. The Crosses' weaknesses and gifts are powers.c's, from
 * BN6's own Cross tutorials; the Cybeast's turns and its Attack+30 are
 * BN6's Cybeast tutorial's (bn6f TextScriptDadCybeastTut: "Each turn you
 * spend as a Cybeast will decrease your EmotionCounter by 1", tired at 0,
 * and "don't press the CybeastButton" then: he would BeastOver), Full
 * Synchro's x2 its battle tutorial's. Each verified in a battle played
 * through tools/play.py (docs/rom/pet-and-second-screen.md, the second screen's battle). */
#include "second_text.h"

#include <stdio.h>

#include <string.h>

#include "bn6.h"
#include "data.h"
#include "forms.h"
#include "guardians.h"
#include "job_words.h"
#include "library_pages.h"
#include "meta.h"
#include "navicust.h"
#include "net.h"
#include "powers.h"
#include "run.h"
#include "save.h"
#include "shop.h"
#include "soulteam.h"
#include "trader.h"

void second_cross_lines(int navi, char *out, size_t n) {
	const char *strong = powers_cross_strength(navi), *navis = powers_cross_on_navis(navi);
	snprintf(out, n, "Weak to %s%s%s%s%s", powers_cross_weakness(navi) ? powers_cross_weakness(navi) : "?",
		strong ? "|" : "", strong ? strong : "", navis ? "|" : "", navis ? navis : "");
}

void second_beast_lines(int turns, char *out, size_t n) {
	if (turns > 0)
		snprintf(out, n, "%d turn%s as a Cybeast|Elementless attack chips that don't dim the screen: Attack+30",
			turns, turns == 1 ? "" : "s");
	else snprintf(out, n, "MegaMan is tired:|a Beast Out now ends in BeastOver");
}

const char *second_soul_name(int soul) {
	static char name[24];
	if (soul_cross(soul)) return forms_power_name(run.form, BN5_BASS_GOLD + soul - SOUL_GOLD);
	int navi = soul >= BN5_NAVI_COLONEL && soul <= BN5_NAVI_TOADMAN ? guardian_of_older(soul) : 0;
	const char *n = navi ? guardian(navi)->name : "";
	size_t len = strlen(n);
	/* (as BN5 names them: ShadowSoul, ColonelSoul) */
	if (len > 3 && !strcmp(n + len - 3, "Man")) len -= 3;
	snprintf(name, sizeof name, "%.*s%s", (int)len, n, navi ? "Soul" : "");
	return name;
}

void second_unite_lines(const SecondState *s, char *name, size_t nn, char *out, size_t n) {
	const char *soul = second_soul_name(s->unite_soul);
	snprintf(name, nn, "UNITE");
	if (soul_cross(s->unite_soul) && s->unite_state != 1)
		snprintf(out, n, "%s|%s|Replaces your current form", soul, s->unite_state == 2 ? "Unites next turn" : "3 turns");
	else if (s->unite_state == 1 || !*soul) snprintf(out, n, "Pick a chip of a Soul's kind last|Not while worried or dark|Each Soul once a battle");
	else if (s->unite_state == 2) snprintf(out, n, "%s%s|Unites as the turn begins|A Soul or a Cross: not both", soul, s->unite_chaos ? ": Chaos Unison" : "");
	else if (s->unite_chaos) snprintf(out, n, "%s: Chaos Unison|1 turn|Takes the DarkChip picked last: no max HP for it", soul);
	else snprintf(out, n, "%s|3 turns|Takes the chip picked last|A Soul or a Cross: not both", soul);
}

void second_button_lines(const SecondState *s, char *out, size_t n) {
	ChipInfo ci;
	if (s->soul_chip) chip_info(s->soul_chip, &ci);
	snprintf(out, n, "A drops the chip picked last in|His charged shot fires it next turn|B gives it back%s%s", s->soul_chip ? "|In it: " : "",
		s->soul_chip ? ci.name : "");
}

/* his Cross or Beast Out, as BN6_BATTLE_FORM names it */
static int form_line(int form, int turns, SecondStateLine *out) {
	const char *cross = powers_cross_name(form > BN6_FORM_CROSS_BEAST && form < BN6_FORM_BEAST_OVER ? form - BN6_FORM_CROSS_BEAST : form);
	if (form == BN6_FORM_BEAST_OVER) {
		snprintf(out->name, sizeof out->name, "BeastOver!");
		snprintf(out->line, sizeof out->line, "The Cybeast runs wild");
	} else if (form == BN6_FORM_BEAST || (form > BN6_FORM_CROSS_BEAST && cross)) {
		snprintf(out->name, sizeof out->name, "Beast Out");
		if (turns > 0) snprintf(out->line, sizeof out->line, "%d more turn%s", turns, turns == 1 ? "" : "s");
		else snprintf(out->line, sizeof out->line, "The last turn");
	} else if (form >= 1 && cross) {
		snprintf(out->name, sizeof out->name, "%s", cross);
		snprintf(out->line, sizeof out->line, "Weak to %s", powers_cross_weakness(form));
	} else return 0;
	return 1;
}

/* the Soul he is united with (BN5's in BN6's engine), its turns left (0:
 * it ends as the next turn starts) */
static int soul_line(const SecondState *s, SecondStateLine *out) {
	snprintf(out->name, sizeof out->name, "%s", second_soul_name(s->soul));
	if (s->soul_chaos) snprintf(out->line, sizeof out->line, "Chaos Unison");
	else if (s->soul_turns > 0) snprintf(out->line, sizeof out->line, "%d more turn%s", s->soul_turns, s->soul_turns == 1 ? "" : "s");
	else snprintf(out->line, sizeof out->line, "The last turn");
	return 1;
}

int second_state_lines(const SecondState *s, SecondStateLine *out, int most) {
	int form = s->form, turns = s->beast_turns;
	bool beast = s->beast, synchro = s->synchro;
	int k = most <= 0 ? 0 : s->soul && form == BN6_FORM_PROXY ? soul_line(s, out) : form_line(form, turns, out);
	bool beastly = form == BN6_FORM_BEAST || (form > BN6_FORM_CROSS_BEAST && form <= BN6_FORM_BEAST_OVER);
	if (k < most && beast && turns == 0 && !beastly) {
		snprintf(out[k].name, sizeof out[k].name, "Tired");
		snprintf(out[k].line, sizeof out[k].line, "No Beast Out now!");
		++k;
	}
	if (k < most && synchro) {
		snprintf(out[k].name, sizeof out[k].name, "Full Synchro");
		snprintf(out[k].line, sizeof out[k].line, "The next chip x2");
		++k;
	}
	return k;
}

void second_program_lines(const SecondState *s, char *out, size_t n) {
	static const char *const kinds[] = { [NAVI_PART] = "program part|Goes on the command line",
		[NAVI_PLUS] = "plus part|Stays off the command line", [NAVI_EITHER] = "part|On the command line or off it" };
	const char *color = navicust_color_name(s->nc_shape.color);
	char where[40];
	if (s->nc_on == NC_LIST) snprintf(where, sizeof where, "%d to place%s", s->nc_copies, s->nc_fits ? ": it fits" : ": no room now");
	else snprintf(where, sizeof where, "%s", s->nc_on == NC_PLACED ? "On the board" : s->nc_fits ? "Held: it fits" : "Held: no room now");
	snprintf(out, n, "%c%s %s|%s|%s", *color ? *color - 'a' + 'A' : ' ', *color ? color + 1 : "",
		kinds[s->nc_shape.kind <= NAVI_EITHER ? s->nc_shape.kind : NAVI_EITHER], where,
		s->nc_turns ? "L and R turn it" : "No Spin of its colour: won't turn");
}

const char *second_program_does(int program) {
	static char does[160];
	const char *about = navicust_about(program), *colon = about ? strchr(about, ':') : NULL;
	snprintf(does, sizeof does, "%s", colon ? colon + 1 + (colon[1] == ' ') : "");
	if (*does >= 'a' && *does <= 'z') *does = (char)(*does - 'a' + 'A');
	return does;
}

const char *second_run_line(bool bug) { return bug ? "RUN now would bring a bug:" : "RUN now: no bug"; }

const char *second_board_rules(void) {
	return "Program parts on the command line, plus parts off it, no colour beside its own";
}

void second_home_next(int where, const char *landmark_at, char *out, size_t n) {
	if (where == SECOND_HOME_HP) snprintf(out, n, "Follow the link ahead. R jacks out to Lan's room");
	else if (where == SECOND_HOME_ROOM) snprintf(out, n, "R at Lan's PC jacks MegaMan in");
	else if (where == SECOND_HOME_UP) snprintf(out, n, "Lan's PC, up in his room, jacks MegaMan in");
	else snprintf(out, n, "R at the %s jacks MegaMan in", landmark_at && *landmark_at ? landmark_at : "port");
}

const char *second_setup_head(void) { return save_slot_weekly() ? "The dive" : "The run"; }

void second_home_setup(char *out, size_t n) {
	const FolderInfo *f = meta_folder(run.folder);
	if (save_slot_weekly()) {
		snprintf(out, n, "This week's Deep Net|What you find stays here|%s folder", f && f->name ? f->name : "Standard");
		return;
	}
	int k = snprintf(out, n, "%s net", run.mode == RUN_SHORT ? "Short" : "Endless");
	if (k > 0 && (size_t)k < n && run.threat) k += snprintf(out + k, n - (size_t)k, ", threat %d", run.threat);
	if (k > 0 && (size_t)k < n && f && f->name) k += snprintf(out + k, n - (size_t)k, "|%s folder", f->name);
	if (k > 0 && (size_t)k < n && powers_cross_name(run.cross)) snprintf(out + k, n - (size_t)k, ", %s", powers_cross_name(run.cross));
}

void second_home_clock(char *out, size_t n) {
	if (!run.clock) { if (n) out[0] = 0; return; }
	snprintf(out, n, "%d notch%s: guardians' HP +%d%%", run.clock, run.clock == 1 ? "" : "es", run.clock * RUN_CLOCK_PERCENT);
}

void second_home_ways(const DirectorWay *ways, int n, char *out, size_t size) {
	size_t k = 0;
	int backs = 0;
	if (size) out[0] = 0;
	for (int i = 0; i < n && k + 1 < size; ++i) {
		const char *area = guardian_area_in_text(ways[i].biome, LAYER_NORMAL);
		const char *who = ways[i].navi && guardian_known(ways[i].navi) ? guardian(ways[i].navi)->name : "???";
		/* (on or back, as Lan's HP's tags tell them: issue #110; the ways
		 * back on one line, which the panel cut as a fourth, session 73) */
		int w = !ways[i].back ? snprintf(out + k, size - k, "%sOn: %s (%s), %s", k ? "|" : "", area, who, i ? "link" : "Net link")
			: backs++ ? snprintf(out + k, size - k, ", %s", area) : snprintf(out + k, size - k, "%sBack: %s", k ? "|" : "", area);
		if (w < 0 || (size_t)w >= size - k) break;
		k += (size_t)w;
	}
	if (backs && k + 1 < size) snprintf(out + k, size - k, ", a notch%s", backs > 1 ? " each" : "");
}

void second_home_job(char *out, size_t n) {
	static const char *const who[JOB_ASKERS] = { "NetBattler", "The club", "The lab" };
	const Job *j = &run.job;
	if (!j->kind || j->asker >= JOB_ASKERS) { if (n) out[0] = 0; return; }
	snprintf(out, n, "%s: %s", who[j->asker], j->state == JOB_DONE ? "Done! Collect at home" :
		j->state == JOB_FAILED ? "Request failed" : job_progress(j));
}

const char *second_hour_name(int hour) {
	static const char *const names[4] = { "Morning", "Afternoon", "Evening", "Night" };
	return names[hour < 0 ? 0 : hour > 3 ? 3 : hour];
}

/* rows' values as numbers */
static int rows_of(SecondRow *out, int most, const char *const *names, const int *values, int n, int keep) {
	int k = 0;
	for (int i = 0; i < n && k < most; ++i)
		if (values[i] || i < keep) {
			out[k].name = names[i];
			snprintf(out[k++].value, sizeof out[0].value, "%d", values[i]);
		}
	return k;
}

int second_record(SecondRow *out, int most) {
	static const char *const names[] = { "Runs", "Best layer", "Guardians beaten", "Viruses deleted", "Short nets won" };
	const int values[] = { profile.runs, profile.best_depth, profile.bosses, profile.viruses, profile.short_wins };
	return rows_of(out, most, names, values, 5, 2);
}

int second_status(SecondRow *out, int most, int max_hp, int base_hp) {
	static const char *const names[] = { "Layer", "Guardians beaten", "Viruses deleted", "Max HP", "Programs' HP" };
	const int values[] = { run_reached(), run.bosses_beaten, run.viruses_deleted, max_hp, max_hp - base_hp };
	int k = rows_of(out, most, names, values, 5, 4);
	if (k && !strcmp(out[k - 1].name, "Programs' HP")) snprintf(out[k - 1].value, sizeof out[0].value, "+%d", max_hp - base_hp);
	if (k < most && bn5_cross(run.soul_start)) {
		out[k].name = "Power brought";
		snprintf(out[k++].value, sizeof out[0].value, "%s", forms_power_name(run.form, run.soul_start));
	} else if (k < most && powers_cross_name(run.cross)) {
		out[k].name = "Cross brought";
		snprintf(out[k++].value, sizeof out[0].value, "%s", powers_cross_name(run.cross));
	}
	return k;
}

int second_library(SecondRow *out, int most) {
	/* (a page each, src/library/: its slots filled of those a run can hand out; then what this run added) */
	static const char *const entries[LIB_ENTRIES] = { "BN6", "BN5", "BN4" };
	int k = 0;
	for (int e = 0; e < LIB_ENTRIES && k < most; ++e) {
		int held, of;
		library_count(e, -1, meta_library_has, &held, &of);
		if (!of) continue;
		out[k].name = entries[e];
		snprintf(out[k++].value, sizeof out[0].value, "%d/%d", held, of);
	}
	if (k < most) {
		out[k].name = "New this run";
		snprintf(out[k++].value, sizeof out[0].value, "%d", meta_library_new());
	}
	return k;
}

const char *second_library_line(void) { return "Every chip MegaMan held in any run stays in the Library, and each run begins with it"; }

int second_mail_rows(SecondRow *out, int most, const char *subject, int unread, int shown) {
	int k = 0;
	if (k < most && *subject) {
		out[k].name = "Subject";
		snprintf(out[k++].value, sizeof out[0].value, "%s", subject);
	}
	if (k < most) {
		out[k].name = "New mail";
		snprintf(out[k++].value, sizeof out[0].value, "%d of %d", unread, shown);
	}
	return k;
}

const char *second_mail_none(void) { return "No mail"; }

const char *second_accessing(void) { return "ACCESSING"; }

void second_layer_next(int guardian_navi, char *out, size_t n) {
	/* (a super boss unnamed until met, as MegaMan senses him: docs/
	 * docs/game/bosses/super-bosses.md) */
	if (super_boss(guardian_navi) && !guardian_known(guardian_navi))
		snprintf(out, n, "%s waits at the end", guardian_navi == SUPER_BASS ? "A dark signal" : "Something huge");
	else if (run_legend_is(guardian_navi) && !guardian_known(guardian_navi)) snprintf(out, n, "%s", legend_signal());
	else if (guardian_navi) snprintf(out, n, "The exit opens once %s is deleted", guardian(guardian_navi)->name);
	else snprintf(out, n, "Find the exit pad");
}

const char second_nets[] = "BN6 + BN5 + BN4";

/* (where a chip's copies are, a shop's and the Library's) */
static const char *const copies_in[2] = { "In the folder", "In the pack" };

int second_copies(SecondRow *out, int most, int folder, int pack) {
	const int values[2] = { folder, pack };
	return rows_of(out, most, copies_in, values, 2, 2);
}

void second_held_lines(const SecondState *s, char *out, size_t n) {
	if (s->sh_kind == BN6_SHOP_KIND_CHIP) snprintf(out, n, "%s: %d|%s: %d", copies_in[0], s->sh_folder, copies_in[1], s->sh_pack);
	else if (s->sh_kind == BN6_SHOP_KIND_PROGRAM) snprintf(out, n, "Held: %d|On the board: %d", s->sh_held, s->sh_placed);
	else if (s->sh_kind == BN6_SHOP_KIND_ITEM) snprintf(out, n, "Held: %d", s->sh_held);
	else if (n) *out = 0;
}

/* (BN6's own trader lines: "Insert 3 BtlChips?", the Special's 10, the
 * BugFrag Trader's 10 BugFrags, each from the Pack; the prize a chip new
 * to the Library, trader.c) */
const char *second_trader_name(int kind) {
	return kind == TRADER_BUGFRAG ? "BugFrag Trader" : kind == TRADER_SPECIAL ? "Chip Trader Special" : "Chip Trader";
}

void second_trader_lines(int kind, int pack_chips, char *out, size_t n) {
	if (kind == TRADER_BUGFRAG) snprintf(out, n, "Takes 10 BugFrags|Gives a chip new to the Library");
	else snprintf(out, n, "Takes %d chips from the Pack|Gives a chip new to the Library|The Pack holds %d", kind == TRADER_SPECIAL ? 10 : 3, pack_chips);
}

/* (the run's own: docs/game/progression/structure.md's 20-HP HPMemory, shop.h's keys) */
void second_item_name(int id, char *out, size_t n) {
	const char *name = shop_heal_name(id);
	if (name) snprintf(out, n, "%s", name);
	else item_name(id, out, n);
}

const char *second_item_does(int id) {
	switch (id) {
	case 0x70: return "Max HP +20, kept for the run";
	case ITEM_RUSH_FOOD: return "Calls Rush over a gap: one held for each of its panels, one eaten";
	case ITEM_WWW_ID: return "Opens every skull door of the Undernet";
	case SUB_UNTRAP: return "Makes the next Red Data safe to open";
	case SUB_MINI_ENERGY: return "25% of max HP, at least 50 HP. One heal per shop.";
	case SUB_HALF_ENERGY: return "Half of max HP. One heal per shop.";
	case SUB_FULL_ENERGY: return "All missing HP. One heal per shop.";
	case SUB_UNLOCKER: return "Opens a purple Mystery Data";
	default: return "";
	}
}
