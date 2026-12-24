/* Options' words (options_text.c): its pages, its lines, their notes,
 * the Display and Audio pages' choices, START's hint and question, settings.ini's notes for the display's
 * lines, the sound, mGBA's filter's level, the output, the music, the
 * effects, fast forward and the
 * controller's vibration and trigger effects,
 * in the plain style of the game's menus (docs/voice/rules.md), apart from the
 * logic that says when. */
#ifndef CW_OPTIONS_TEXT_H
#define CW_OPTIONS_TEXT_H

#include <stdbool.h>
#include <stddef.h>

typedef enum {
	OW_TITLE,           /* the head's name */
	OW_CONTROLS, OW_CONTROLS_NOTE,   /* the Game page's lines */
	OW_AUDIO,           /* the pages' names: Display, Audio, Game */
	OW_SOUND,           /* the Audio page's line */
	OW_GBA, OW_GBA_NOTE,
	OW_SOFT, OW_SOFT_NOTE,
	OW_DISPLAY, OW_GAME,
	OW_FULLSCREEN, OW_FULLSCREEN_ON_NOTE, OW_FULLSCREEN_OFF_NOTE,   /* the Display page's lines */
	OW_SCALE,
	OW_AUTO, OW_WHOLE, OW_FILL, OW_STRETCH,   /* (in DisplayScale's order) */
	OW_AUTO_NOTE, OW_WHOLE_NOTE, OW_FILL_NOTE, OW_STRETCH_NOTE,
	OW_SMOOTH, OW_SMOOTH_ON_NOTE, OW_SMOOTH_OFF_NOTE,
	OW_ON, OW_OFF,
	OW_INFORMATION,     /* the information box's label, KeyItem's */
	OW_MUSIC, OW_MUSIC_ON_NOTE, OW_MUSIC_OFF_NOTE,   /* the Audio page's lines (sound_heard.h) */
	OW_EFFECTS, OW_EFFECTS_ON_NOTE, OW_EFFECTS_OFF_NOTE,
	OW_FAST, OW_FAST_ON_NOTE, OW_FAST_OFF_NOTE,   /* the Game page's fast forward line (fast_forward.h) */
	OW_VIBRATION, OW_WEAK, OW_MEDIUM, OW_STRONG,   /* the Audio page's controller lines (feel_out.h; FEEL_WEAK's order) */
	OW_VIBRATION_ON_NOTE, OW_VIBRATION_OFF_NOTE,
	OW_TRIGGERS, OW_TRIGGERS_ON_NOTE, OW_TRIGGERS_OFF_NOTE,
	OW_COLOUR, OW_COLOUR_GBA_NOTE, OW_COLOUR_OFF_NOTE,   /* the Display page's GBA screen (display.h); its GBA is OW_GBA */
	OW_VBA, OW_NDS, OW_PSP, OW_COLOUR_VBA_NOTE, OW_COLOUR_NDS_NOTE, OW_COLOUR_PSP_NOTE,   /* (the shaders', LcdColour's order) */
	OW_BLEND, OW_SIMPLE, OW_SMART, OW_LCD, OW_LCD_FAST,   /* (LcdBlend's order from Simple; Off OW_OFF) */
	OW_BLEND_OFF_NOTE, OW_SIMPLE_NOTE, OW_SMART_NOTE, OW_LCD_NOTE, OW_LCD_FAST_NOTE,   /* (LcdBlend's order) */
	OW_LCD3X, OW_LCD3X_ON_NOTE, OW_LCD3X_OFF_NOTE,
	OW_VOXEL, OW_VOXEL_ON_NOTE, OW_VOXEL_OFF_NOTE,
	OW_STEREO, OW_STEREO_ON_NOTE, OW_STEREO_OFF_NOTE,   /* the same line on the 3DS: its 3D screen */
	OW_DEFAULT,         /* START's hint on the band: the page's lines back */
	OW_ASK_DISPLAY, OW_ASK_AUDIO, OW_ASK_GAME,   /* ... its question, a page each (PAGE_*'s order) */
	OW_MGBA, OW_MGBA_NOTE,   /* the Sound line's third (SoundFilter's order after OW_SOFT) */
	OW_OUTPUT, OW_SPEAKERS, OW_HEADPHONES, OW_MONO,   /* the Audio section's Output (sound_filter.h; SoundOutput's order) */
	OW_SPEAKERS_NOTE, OW_HEADPHONES_NOTE, OW_MONO_NOTE,
	OW_MUSIC_LOW_NOTE, OW_EFFECTS_LOW_NOTE,   /* Music's and Effects' notes under the game's own level */
	OW_TOUCH, OW_TOUCH_AUTO_NOTE, OW_TOUCH_OFF_NOTE,   /* the Game page's touch controls line (touch.h) */
	OW_TO_TITLE, OW_TO_TITLE_NOTE, OW_ASK_TITLE,   /* ... its Return to title in a run, and its question */
	OW_DISCORD, OW_DISCORD_ON_NOTE, OW_DISCORD_OFF_NOTE,   /* ... its Discord line, the desktops' (discord.h) */
	OW_RUN, OW_HOLD_B, OW_ALWAYS, OW_RUN_HOLD_NOTE, OW_RUN_ALWAYS_NOTE,   /* ... its Run line (field_buttons.h) */
	OW_REACH, OW_BN6, OW_WIDE, OW_REACH_BN6_NOTE, OW_REACH_WIDE_NOTE,   /* ... its A's reach line (field_buttons.h) */
	OW_OP_HUD, OW_DETAILED, OW_OP_HUD_DETAILED_NOTE, OW_OP_HUD_SIMPLE_NOTE,   /* ... its Real-Op HUD line (field_buttons.h) */
	OW_SAVES, OW_SAVES_NOTE, OW_ROMS, OW_ROMS_NOTE,   /* ... its Saves and ROMs lines on the title */
	OW_BN5_MUSIC, OW_BN5_DS_NOTE, OW_BN5_GBA_NOTE,   /* the Audio page's BN5 music (bn5_gba.h): OW_NDS or OW_GBA */
	OW_COUNT
} OptionsWord;
const char *options_word(OptionsWord w);
/* Return to title's question with where the run goes on from (`where`,
 * the quit prompt's line; NULL: none to say), into `out` */
void options_title_ask(char *out, size_t n, const char *where);
/* Music's and Effects' value at `level` (sound_heard.h): its number, or Off */
const char *options_level_word(int level);

/* settings.ini's lines before the sound line: what it is */
const char *options_sound_note(void);
/* ... before mGBA's filter's level and the output's */
const char *options_low_pass_note(void);
const char *options_output_note(void);
/* ... before the music's and the effects' */
const char *options_music_note(void);
const char *options_effects_note(void);
/* ... before BN5's music's */
const char *options_bn5_music_note(void);
/* ... before the display's: screen, smooth_motion, fullscreen and the
 * GBA's screen's colour_correction, interframe_blending and lcd3x */
const char *options_screen_note(void);
const char *options_smooth_note(void);
const char *options_fullscreen_note(void);
const char *options_colour_note(void);
const char *options_blend_note(void);
const char *options_lcd3x_note(void);
const char *options_voxel_note(void);
/* ... before fast forward's */
const char *options_fast_note(void);
const char *options_fast_music_note(void);
/* ... before the run's */
const char *options_run_note(void);
/* ... before A's reach */
const char *options_reach_note(void);
/* ... before Real-Op HUD */
const char *options_realop_hud_note(void);
/* ... before the controller's vibration and trigger effects */
const char *options_vibration_note(void);
const char *options_triggers_note(void);
/* ... before the touch controls' */
const char *options_touch_note(void);

#endif
