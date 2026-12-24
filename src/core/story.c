/* story.h. */
#include "story.h"

#include <stdint.h>

#include "run.h"
#include "save.h"

int story_dev_told, story_dev_noted;

bool story_told(int scene) { return (profile.story | (uint32_t)story_dev_told) >> scene & 1; }
bool story_noted(int note) { return (profile.story_more | (uint32_t)story_dev_noted) >> note & 1; }

int story_closer(void) { return (int)((profile.story_more | (uint32_t)story_dev_noted) >> NOTE_CLOSER & 3); }

static int act_last(int closer) {
	int act = (run.mode == RUN_SHORT ? 2 : 3) - closer;
	return 3 * (act < 1 ? 1 : act);
}
int story_stands_on(void) { return act_last(story_closer()); }
int story_stood_on(void) { return act_last(0); }

void story_comes_closer(void) {
	if (story_closer() < STORY_ACTS_CLOSER) profile.story_more += 1u << NOTE_CLOSER;
}
