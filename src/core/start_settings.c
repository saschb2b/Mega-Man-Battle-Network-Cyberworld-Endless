/* start_settings.h. The player's settings.ini, line by line, into the
 * parts each line sets. */
#include "start_settings.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn5_gba.h"
#include "display.h"
#include "fast_forward.h"
#include "feel_out.h"
#include "field_buttons.h"
#include "options_text.h"
#include "platform.h"
#include "sound_filter.h"
#include "sound_heard.h"
#include "touch.h"

/* one line of settings.ini, its `key` and `val`, set where it is a line of
 * the sound, fast forward, the run, A's reach, the feel, the touch controls or the frame log */
static void setting_read(const char *key, const char *val) {
	if (!strcmp(key, "sound")) sound_filter_set(sound_filter_read(val));
	if (!strcmp(key, "low_pass")) sound_low_pass_set(atoi(val));
	if (!strcmp(key, "output")) sound_output_set(sound_output_read(val));
	bool on = strcmp(val, "off") && strcmp(val, "no") && strcmp(val, "0");
	if (!strcmp(key, "music")) sound_heard_set(sound_heard_read(val), sound_heard_effects());
	if (!strcmp(key, "effects")) sound_heard_set(sound_heard_music(), sound_heard_read(val));
	if (!strcmp(key, "bn5_music")) bn5_gba_want(!strcmp(val, "gba"));
	if (!strcmp(key, "fast_forward")) fast_speed_set(fast_speed_read(val));
	if (!strcmp(key, "fast_music")) fast_music_set(on);
	if (!strcmp(key, "run")) run_always_set(run_read(val));
	if (!strcmp(key, "reach")) reach_wide_set(reach_read(val));
	if (!strcmp(key, "realop_hud")) realop_hud_simple_set(realop_hud_read(val));
	if (!strcmp(key, "vibration")) feel_set_level(feel_level_read(val));
	if (!strcmp(key, "trigger_effects")) feel_set_triggers(on);
	if (!strcmp(key, "touch_controls")) touch_set_off(!strcmp(val, "off"));
	/* (not written by default: for a report of a machine's pacing) */
	if (!strcmp(key, "frame_log")) platform_frame_log = !strcmp(val, "on") || !strcmp(val, "yes") || !strcmp(val, "1");
}

void settings_unread(void) { reach_wide_set(true); }

/* settings.ini in the data folder, made with the defaults where it is
 * missing: the display's lines (display.h), the sound, the music and
 * the effects heard (sound_heard.h), fast forward's speed (fast_forward.h),
 * the controller's vibration and trigger effects (feel_out.h), the touch
 * controls kept away or not (touch.h, written once Options sets it), the
 * run held or always (field_buttons.h), A's reach on the Net (field_buttons.h), the
 * frame log */
void settings_load(const char *path) {
	FILE *f = fopen(path, "r");
	if (!f) {
		f = fopen(path, "w");
		if (!f) return;
		fprintf(f, "# Cyberworld Endless: settings. Delete this file for the defaults.\n%ssmooth_motion = off\n%sscreen = auto\n%ssound = gba\n"
			"%slow_pass = %d\n%soutput = speakers\n%smusic = %d\n%seffects = %d\n%sfast_forward = %s\n%sfast_music = on\n%srun = %s\n%sreach = %s\n%srealop_hud = %s\n%svibration = %s\n%strigger_effects = on\n"
			"%scolour_correction = off\n%sinterframe_blending = off\n%slcd3x = off\n%s%s = %s\n",
			options_smooth_note(), options_screen_note(), options_sound_note(), options_low_pass_note(), SOUND_LOW_PASS_DEFAULT,
			options_output_note(), options_music_note(), SOUND_LEVELS, options_effects_note(), SOUND_LEVELS,
			options_fast_note(), fast_speed_word(FAST_DEFAULT), options_fast_music_note(), options_run_note(), run_word(false), options_reach_note(), reach_word(false), options_realop_hud_note(), realop_hud_word(false), options_vibration_note(), feel_level_word(FEEL_DEFAULT), options_triggers_note(),
			options_colour_note(), options_blend_note(), options_lcd3x_note(), options_voxel_note(), display_depth_key(), display_depth_default() ? "on" : "off");
		fclose(f);
		platform_persist();
		return;
	}
	char line[256];
	while (fgets(line, sizeof line, f)) {
		char key[64], val[64];
		if (line[0] == '#' || sscanf(line, " %63[a-z0-9_] = %63s", key, val) != 2 || display_setting(key, val)) continue;
		setting_read(key, val);
	}
	fclose(f);
	/* (the screen setting read after the window opened; logged where it
	 * changed the scale, as the display line before it was printed with
	 * the default's) */
	if (P.renderer && !P.headless) platform_relayout();
}
