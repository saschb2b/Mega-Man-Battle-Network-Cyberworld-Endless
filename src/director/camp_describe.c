/* camp.h's state in words, for a headless run (docs/devtools/scenarios.md):
 * reads only. */
#include "camp.h"

#include "camp_drawing.h"
#include "camp_room.h"
#include "camp_screens.h"
#include "camp_stage.h"
#include "director_echo.h"
#include "dream_land.h"
#include "low_note.h"
#include "save.h"
#include "town.h"

void camp_describe(FILE *f) {
	static const char *const places[] = { [AT_LAB] = "lab", [AT_NEST] = "nest", [AT_DARK] = "dark", [AT_HOME] = "home", [AT_HOUSE] = "house" };
	static const char *const shots[] = { [SHOT_NONE] = "none", [SHOT_AIMS] = "aims", [SHOT_FIRES] = "fires", [SHOT_FALLS] = "falls", [SHOT_DREAMS] = "dreams" };
	fprintf(f, "storytold %x\nstorynoted %x\nstorynow %d\nstorycount %d\nstorycall %d\ncampmorning %d\ncamp %d\n", (unsigned)profile.story, (unsigned)profile.story_more,
		profile.story_now, profile.story_count, town_call, camp.morning, camp.scene);
	layer_story_describe(f);
	fprintf(f, "lownotes %d\n", low_note_count());
	if (camp_playing()) fprintf(f, "campbeat %d\ncampplace %s\ncampcount %d\ncampline %d\ncampblack %d\ncampback %s\ncampcard %s\ncampshot %s\n", camp.beat, places[camp.place], camp_count_shown(),
		camp.chat ? camp.line : -1, camp.black, camp.past ? "yes" : "no", !camp.result ? "none" : camp.runs_on ? "runs-on" : "up", shots[camp.shot]);
	if (camp_playing()) fprintf(f, "campclean %s\ncampposes %s\n", camp_story_clean() ? "yes" : "no", camp_room_poses() ? "own" : "stray");
	if (camp_playing() && (camp.scene == CAMP_RISES || camp.scene == CAMP_DOOR)) fprintf(f, "campdeep %d\n", camp_deep_shown());
	if (camp_playing() && camp.scene == CAMP_DOOR) fprintf(f, "campholds %d\ncamplamp %s\n", camp_door_holds(), camp.lamp.to ? "on" : "off");
	if (camp.scene == CAMP_DREAMS) dream_land_describe(f);
	if (camp_playing() && camp.scene == CAMP_DREW) fprintf(f, "campdraws %d\ncampdrawn %d\n", camp.rows, camp_drawing_done());
}
