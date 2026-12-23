/* story.h. */
#include "story.h"

#include <stdint.h>

#include "save.h"

int story_dev_told, story_dev_noted;

bool story_told(int scene) { return (profile.story | (uint32_t)story_dev_told) >> scene & 1; }
bool story_noted(int note) { return (profile.story_more | (uint32_t)story_dev_noted) >> note & 1; }
