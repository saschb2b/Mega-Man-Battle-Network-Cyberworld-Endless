/* A solo Archive Battle carries a separate folder. Build the record from
 * zero so a program, form, injury or crew bonus cannot follow its owner. */
#include "arena_folder.h"

#include <string.h>

#include "archive_folder.h"
#include "arena_words.h"
#include "director.h"
#include "online_visit.h"
#include "square_arena.h"
#include "square_team.h"
#include "talk.h"

void square_arena_edit(void) {
	if (!square_arena_idle() || square_team_on()) talk_start(arena_folder_wait_words(), FACE_PROG);
	else director_archive_online();
}

bool arena_archive_load(OnlineLoadout *l) {
	ArchiveFolder f;
	if (!archive_folder_current(&f)) return false;
	memset(l, 0, sizeof *l);
	memcpy(l->folder, f.chips, sizeof l->folder);
	l->regular = f.regular;
	memcpy(l->tag, f.tag, sizeof l->tag);
	l->hp = l->base_hp = l->max_hp = ARCHIVE_HP;
	l->attack = l->speed = l->charge = ARCHIVE_BUSTER - 1;
	l->regular_mb = ARCHIVE_REG;
	l->mega_limit = ARCHIVE_MEGA;
	l->giga_limit = ARCHIVE_GIGA;
	const OnlineLoadout *own = online_visit_loadout();
	if (own && own->looked) { l->looked = true; l->look = own->look; }
	return true;
}

bool arena_archive_valid(const OnlineLoadout *l) {
	if (l->hp != ARCHIVE_HP || l->max_hp != ARCHIVE_HP || l->base_hp != ARCHIVE_HP ||
	    l->attack != ARCHIVE_BUSTER - 1 || l->speed != ARCHIVE_BUSTER - 1 || l->charge != ARCHIVE_BUSTER - 1 ||
	    l->regular_mb != ARCHIVE_REG || l->mega_limit != ARCHIVE_MEGA || l->giga_limit != ARCHIVE_GIGA ||
	    l->crosses || l->souls || l->beast || l->pulled || l->call_hp) return false;
	for (unsigned i = 0; i < sizeof l->board; ++i) if (l->board[i]) return false;
	for (unsigned i = 0; i < sizeof l->grid; ++i) if (l->grid[i]) return false;
	ArchiveFolder f = { .regular = l->regular, .tag = {l->tag[0], l->tag[1]} };
	memcpy(f.chips, l->folder, sizeof f.chips);
	return archive_folder_check(&f, false) < 0;
}
