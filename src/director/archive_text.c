/* The Archive terminal. The completion rule stays beside the chips:
 * one column of filed codes, one of gaps, even on an empty Pack. */
#include "archive_screen.h"

#include <stdio.h>
#include "archive.h"
#include "archive_folder.h"
#include "chip_entry.h"
#include "bn6_chips.h"
#include "chips.h"
#include "controls_prompt.h"
#include "meta.h"
#include "pet_look.h"

static void label(int x, int y, const char *s, SDL_Color c) {
	look_text(x, y, s, c, LOOK_NAVY_LO, TEXT_LEFT);
}

static void center(int x, int y, const char *s, SDL_Color c) {
	look_caps(x - look_caps_width(s) / 2, y, s, c, LOOK_NAVY_LO);
}

static void action(int x, int y, int w, const char *s, bool active, bool enabled) {
	look_box(x, y, w, 15, active ? LOOK_BAND : LOOK_NAVY_LO);
	if (active) look_corners(x, y, w, 15);
	center(x + w/2, y + 5, s, !enabled ? LOOK_DIM : active ? LOOK_GOLD : LOOK_TEXT);
}

static void status(const ArchiveScreen *a, int x, int y) {
	look_screen(x, y, 240, 160, "CHIP ARCHIVE");
	char s[64];
	snprintf(s, sizeof s, "%d CODE%s", a->codes, a->codes == 1 ? "" : "S");
	look_caps(x+228-look_caps_width(s),y+5,s,LOOK_GOLD,LOOK_GREEN_LO);
	int target = archive_next_step(a->kinds);
	look_panel(x+6, y+16, 228, 17);
	snprintf(s, sizeof s, "%d complete", a->kinds);
	label(x+10, y+18, s, LOOK_TEXT);
	int max = target ? target : a->kinds;
	fill_rect(x+98, y+22, 46, 6, LOOK_NAVY_LO);
	fill_rect(x+99, y+23, 44*a->kinds/max, 4, LOOK_GOLD);
	if (target) snprintf(s, sizeof s, "GIFT %d/%d", a->kinds, target);
	else snprintf(s, sizeof s, "3-CHIP GIFT");
	center(x+187, y+22, s, LOOK_GOLD);
	int focus = a->item < 0 ? a->action : -1;
	action(x+6, y+34, 65, profile.archive_manual ? "AUTO OFF" : "AUTO ON", focus == FILE_AUTO, true);
	snprintf(s, sizeof s, "SEND ALL %d", a->pack.count);
	action(x+73, y+34, 79, s, focus == FILE_SEND, a->pack.count > 0);
	action(x+154, y+34, 80, "ARENA FOLDER", focus == FILE_ARENA, true);
}

static void row(const ArchiveScreen *a, int n, int x, int y) {
	FileRow r = a->rows[n];
	char name[20], s[24], filed[6] = {0}, need[6] = {0};
	int mask = archive_mask(r.id), m = 0, k = 0;
	const uint8_t *rec = chips_record(r.id);
	chips_name(r.id, name, sizeof name);
	for (int i = 0; i < r.total; ++i) {
		int code = rec[BN6_CHIP_CODES + i];
		char c = code == 26 ? '*' : (char)('A'+code);
		if (mask & (1<<i)) filed[m++] = c;
		else need[k++] = c;
	}
	if (a->item == n) {
		fill_rect(x+11, y, 213, 12, LOOK_NAVY_LO);
		look_cursor(x+12, y+1);
	}
	label(x+24, y, name, LOOK_TEXT);
	if (a->tab == FILE_READY) {
		snprintf(s, sizeof s, "%c", r.code == 26 ? '*' : 'A'+r.code);
		label(x+106, y, s, r.held ? LOOK_ORANGE : LOOK_GOLD);
		if (r.held) look_caps(x+116, y+4, "FOOD", LOOK_ORANGE, LOOK_NAVY_LO);
	} else {
		snprintf(s, sizeof s, "%d/%d", r.have, r.total);
		label(x+112, y, s, LOOK_EDGE_HI);
	}
	look_text_cells(x+148, y, m ? filed : "-", LOOK_GOLD, LOOK_NAVY_LO, 8);
	look_text_cells(x+189, y, k ? need : "-", LOOK_TEXT, LOOK_NAVY_LO, 8);
}

static void desk(const ArchiveScreen *a, int x, int y) {
	status(a,x,y);
	const char *tabs[] = { "READY", "MISSING", "DONE" };
	look_tabs(x+5,y+50,230,3,a->tab,tabs);
	SDL_Rect win = {x+6,y+66,228,65};
	look_window(win.x,win.y,win.w,win.h,0,true);
	look_scroll(win,0,a->first,FILE_ROWS,a->n);
	char s[32];
	snprintf(s, sizeof s, "%d %s%s", a->n, a->tab == FILE_READY ? "SPARE" : "KIND", a->n == 1 ? "" : "S");
	look_caps(x+23, y+72, s, LOOK_EDGE_HI, LOOK_NAVY_LO);
	center(x+121, y+72, a->tab == FILE_READY ? "SEND" : "CODES", LOOK_EDGE_HI);
	center(x+163, y+72, "FILED", LOOK_GOLD);
	center(x+203, y+72, "NEED", LOOK_TEXT);
	if (!a->n) {
		const char *empty[] = { "No new spares to file.", "No missing codes yet.", "No complete chips yet." };
		look_text(x+120, y+92, empty[a->tab], LOOK_TEXT, LOOK_NAVY_LO, TEXT_CENTER);
	}
	for (int i = 0; i < FILE_ROWS && i+a->first < a->n; ++i) row(a, i+a->first, x, y+78+i*12);
}

static void info(const ArchiveScreen *a, int x, int y) {
	char s[96];
	look_panel(x+6,y+131,228,25);
	const char *what = "MENU";
	if (a->item < 0) what = a->action == FILE_AUTO ? "TOGGLE" : a->action == FILE_ARENA ? "OPEN" : "SEND";
	else if (a->tab == FILE_READY) what = "SEND";
	if (a->report.sent) snprintf(s, sizeof s, "+%u filed, +%u complete", a->report.sent, a->report.filled);
	else if (a->notice == 2) snprintf(s, sizeof s, "Pack changed. Check spares.");
	else if (a->item < 0 && a->action == FILE_ARENA) snprintf(s, sizeof s, "File codes for more copies.");
	else if (a->item < 0 && a->action == FILE_SEND && a->pack.kept) snprintf(s, sizeof s, "Kept %d for your partner.", a->pack.kept);
	else if (a->item < 0 && a->action == FILE_SEND) snprintf(s, sizeof s, "One spare per missing code.");
	else if (a->item < 0) snprintf(s, sizeof s, "%s", profile.archive_manual ? "Off. Send spares by hand." : "Auto files after Guardians.");
	else if (a->tab == FILE_DONE) snprintf(s, sizeof s, "All codes filed for good!");
	else if (a->tab == FILE_NEED) snprintf(s, sizeof s, "File all codes to finish.");
	else if (a->rows[a->item].held) snprintf(s, sizeof s, "Kept for your partner's meal.");
	else snprintf(s, sizeof s, "Folder chips stay safe.");
	label(x+11,y+131,s,LOOK_TEXT);
	control_hint(x+10,y+143,BTN_A,what);
	if (a->pack.count) control_hint(x+81,y+143,BTN_START,"SEND ALL");
	control_hint(x+228-control_hint_width(BTN_B,"BACK"),y+143,BTN_B,"BACK");
}

static void arena(const ArchiveScreen *a, int x, int y) {
	look_screen(x,y,240,160,"ARENA FOLDER");
	center(x+207,y+5,"1 VS 1",LOOK_GOLD);
	look_window(x+7,y+18,226,52,0,false);
	label(x+30,y+26,"Edit Archive Folder",LOOK_TEXT);
	label(x+30,y+45,"Load preset",LOOK_TEXT);
	look_text(x+170,y+45,meta_folder(a->preset)->name,LOOK_GOLD,LOOK_NAVY_LO,TEXT_CENTER);
	if (meta_folders_open() > 1) {
		look_arrow(x+118,y+48,false);
		look_arrow(x+213,y+48,true);
	}
	look_cursor(x+16,y+27+a->action*19);
	look_panel(x+7,y+72,226,67);
	char s[64];
	if (a->invalid >= 0) {
		uint16_t e = a->draft.chips[a->invalid];
		char name[24];
		chips_name((int)chip_entry_id(e), name, sizeof name);
		snprintf(s,sizeof s,"File %s %c for copies.", name, chip_entry_code(e)==26 ? '*' : 'A'+(int)chip_entry_code(e));
		label(x+14,y+78,s,LOOK_GOLD);
		label(x+14,y+94,"Edit again or discard.",LOOK_TEXT);
	} else {
		snprintf(s,sizeof s,"%d HP    Buster Lv%d",ARCHIVE_HP,ARCHIVE_BUSTER);
		label(x+14,y+78,a->notice == 3 ? "Arena folder saved!" : a->notice == 2 ? "Couldn't open the editor." : s,LOOK_GOLD);
		label(x+14,y+94,"One copy per Library chip.",LOOK_TEXT);
	}
	label(x+14,y+109,"File codes for more copies.",LOOK_TEXT);
	label(x+14,y+124,"Your run keeps its folder.",LOOK_EDGE_HI);
	control_hint(x+13,y+141,BTN_A,a->action ? "LOAD" : "EDIT");
	control_hint(x+225-control_hint_width(BTN_B,"BACK"),y+141,BTN_B,"BACK");
}

static void question(const ArchiveScreen *a, int x, int y) {
	char s[80];
	look_window(x+13,y+49,214,65,0,false);
	if (a->confirm == FILE_ALL) snprintf(s,sizeof s,"Send %d spare%s?",a->pack.count,a->pack.count==1?"":"s");
	else if (a->confirm == FILE_REPLACE) snprintf(s,sizeof s,"Replace with %s?",meta_folder(a->preset)->name);
	else if (a->confirm == FILE_DISCARD) snprintf(s,sizeof s,"Discard these edits?");
	else {
		FileRow r = a->rows[a->item];
		char name[24];
		chips_name(r.id,name,sizeof name);
		snprintf(s,sizeof s,"Send %s %c?",name,r.code == 26 ? '*' : 'A'+r.code);
	}
	look_text(x+120,y+57,s,LOOK_TEXT,LOOK_NAVY_LO,TEXT_CENTER);
	const char *sub = a->confirm == FILE_MEAL ? "Your partner needs this!" : a->arena ? "Only the Arena folder." :
		a->pack.kept ? "Partner food stays here." : "One per missing code.";
	look_text(x+120,y+72,sub,LOOK_GOLD,LOOK_NAVY_LO,TEXT_CENTER);
	action(x+46,y+90,68,"NO",!a->yes,true);
	action(x+126,y+90,68,"YES",a->yes,true);
}

void archive_screen_draw(const ArchiveScreen *a, int x, int y) {
	if (a->arena) arena(a,x,y);
	else { desk(a,x,y); info(a,x,y); }
	if (a->confirm) question(a,x,y);
}
