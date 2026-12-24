/* options_text.h. Menu words, short and plain: what each line opens or
 * sets, and the choices as docs/GUIDE.md's Screen and Sound say them; the
 * Display page's notes short enough for the box beside its scene. */
#include "options_text.h"

#include <stdio.h>


/* (in OptionsWord's order, its name beside each) */
static const char *const words[] = {
	"Options",   /* OW_TITLE */
	"Controls",   /* OW_CONTROLS */
	"Which buttons and keys are A, B, L, R, START and SELECT",   /* OW_CONTROLS_NOTE */
	"Audio",   /* OW_AUDIO */
	"Sound",   /* OW_SOUND */
	"GBA",   /* OW_GBA */
	"As a GBA plays it: BN6's own mix, crisp and bright",   /* OW_GBA_NOTE */
	"Soft",   /* OW_SOFT */
	"The Legacy Collection's balance: softer highs, less deep bass",   /* OW_SOFT_NOTE */
	"Display",   /* OW_DISPLAY */
	"Game",   /* OW_GAME */
	"Fullscreen",   /* OW_FULLSCREEN */
	"Over the whole screen (F11)",   /* OW_FULLSCREEN_ON_NOTE */
	"In a window you can size (F11)",   /* OW_FULLSCREEN_OFF_NOTE */
	"Scale",   /* OW_SCALE */
	"Auto",   /* OW_AUTO */
	"Integer",   /* OW_WHOLE */
	"Fill",   /* OW_FILL */
	"Stretch",   /* OW_STRETCH */
	"Whole pixels, filling a small screen",   /* OW_AUTO_NOTE */
	"Every pixel the same size",   /* OW_WHOLE_NOTE */
	"As big as the screen holds",   /* OW_FILL_NOTE */
	"The whole screen, stretched",   /* OW_STRETCH_NOTE */
	"Smooth motion",   /* OW_SMOOTH */
	"Mixed frames: smooth at 90 Hz and up",   /* OW_SMOOTH_ON_NOTE */
	"Sharp frames: best at 60 or 120 Hz",   /* OW_SMOOTH_OFF_NOTE */
	"On",   /* OW_ON */
	"Off",   /* OW_OFF */
	"INFORMATION",   /* OW_INFORMATION */
	"Music",   /* OW_MUSIC */
	"The game's music plays",   /* OW_MUSIC_ON_NOTE */
	"No music: play your own over the game",   /* OW_MUSIC_OFF_NOTE */
	"Effects",   /* OW_EFFECTS */
	"The sounds of menus, chips and battles play",   /* OW_EFFECTS_ON_NOTE */
	"No sounds from menus, chips or battles",   /* OW_EFFECTS_OFF_NOTE */
	"Fast forward",   /* OW_FAST */
	"FAST's button speeds up walks, talk and fades. Fights keep BN6's pace",   /* OW_FAST_ON_NOTE */
	"The game always at the GBA's pace: FAST's button does nothing",   /* OW_FAST_OFF_NOTE */
	"Vibration",   /* OW_VIBRATION */
	"Weak",   /* OW_WEAK */
	"Medium",   /* OW_MEDIUM */
	"Strong",   /* OW_STRONG */
	"The controller rumbles on hits, your attacks, counters and deletes",   /* OW_VIBRATION_ON_NOTE */
	"No rumble: the controller stays still",   /* OW_VIBRATION_OFF_NOTE */
	"Trigger effects",   /* OW_TRIGGERS */
	"L's trigger clicks at a full Custom gauge, FAST's where it can run",   /* OW_TRIGGERS_ON_NOTE */
	"Both triggers pull free, as on any controller",   /* OW_TRIGGERS_OFF_NOTE */
	"Colour correction",   /* OW_COLOUR */
	"Darker and softer, as on a GBA",   /* OW_COLOUR_GBA_NOTE */
	"The colours as the game stores them",   /* OW_COLOUR_OFF_NOTE */
	"VBA",   /* OW_VBA */
	"DS",   /* OW_NDS */
	"PSP",   /* OW_PSP */
	"As VBA showed it: darker still",   /* OW_COLOUR_VBA_NOTE */
	"On the first DS: dimmer, softer",   /* OW_COLOUR_NDS_NOTE */
	"On a PSP: bright and warmer",   /* OW_COLOUR_PSP_NOTE */
	"Frame blending",   /* OW_BLEND */
	"Simple",   /* OW_SIMPLE */
	"Smart",   /* OW_SMART */
	"LCD",   /* OW_LCD */
	"LCD fast",   /* OW_LCD_FAST */
	"Every frame on its own, sharp",   /* OW_BLEND_OFF_NOTE */
	"Each frame half the last",   /* OW_SIMPLE_NOTE */
	"Mixed only where it flickers",   /* OW_SMART_NOTE */
	"A GBA's fade over four frames",   /* OW_LCD_NOTE */
	"A longer trail, less work",   /* OW_LCD_FAST_NOTE */
	"LCD 3x",   /* OW_LCD3X */
	"Each pixel striped red, green, blue",   /* OW_LCD3X_ON_NOTE */
	"Plain pixels, no stripes or lines",   /* OW_LCD3X_OFF_NOTE */
	"Depth lighting",   /* OW_VOXEL */
	"Sun, shadows and depth on the world",   /* OW_VOXEL_ON_NOTE */
	"The world as BN6 draws it",   /* OW_VOXEL_OFF_NOTE */
	"3D depth",   /* OW_STEREO */
	"The 3D slider sets the world's depth",   /* OW_STEREO_ON_NOTE */
	"The picture flat, as BN6 draws it",   /* OW_STEREO_OFF_NOTE */
	"DEFAULT",   /* OW_DEFAULT */
	"Display back as it came?",   /* OW_ASK_DISPLAY */
	"Audio back as it came?",   /* OW_ASK_AUDIO */
	"Fast forward, Run, A's reach and Real-Op HUD back as they came?",   /* OW_ASK_GAME */
	"mGBA",   /* OW_MGBA */
	"mGBA's Audio Filter, as in RetroArch: its low-pass softens the highs",   /* OW_MGBA_NOTE */
	"Output",   /* OW_OUTPUT */
	"Speakers",   /* OW_SPEAKERS */
	"Headphones",   /* OW_HEADPHONES */
	"Mono",   /* OW_MONO */
	"The game's stereo, left and right as it plays them",   /* OW_SPEAKERS_NOTE */
	"Crossfeed: each ear hears a little of the other side, as from speakers",   /* OW_HEADPHONES_NOTE */
	"Both sides the same: for one speaker, one earbud or one ear",   /* OW_MONO_NOTE */
	"The game's music, quieter: each step down is 3 dB",   /* OW_MUSIC_LOW_NOTE */
	"Menus, chips and battles quieter: each step down is 3 dB",   /* OW_EFFECTS_LOW_NOTE */
	"Touch controls",   /* OW_TOUCH */
	"Shown at a touch on the screen, hidden at a button or key",   /* OW_TOUCH_AUTO_NOTE */
	"Never shown while a controller or the keyboard plays",   /* OW_TOUCH_OFF_NOTE */
	"Return to title",   /* OW_TO_TITLE */
	"Back to the title screen, for CONTINUE and SAVES",   /* OW_TO_TITLE_NOTE */
	"Return to the title?",   /* OW_ASK_TITLE */
	"Discord",   /* OW_DISCORD */
	"Your friends on Discord see you play, and how far the run has come",   /* OW_DISCORD_ON_NOTE */
	"Discord shows nothing of the game",   /* OW_DISCORD_OFF_NOTE */
	"Run",   /* OW_RUN */
	"Hold B",   /* OW_HOLD_B */
	"Always",   /* OW_ALWAYS */
	"B held runs on the field, as in BN6",   /* OW_RUN_HOLD_NOTE */
	"MegaMan and Lan run on the field, B held walks. In battle B is the buster",   /* OW_RUN_ALWAYS_NOTE */
	"A's reach",   /* OW_REACH */
	"BN6",   /* OW_BN6 */
	"Wide",   /* OW_WIDE */
	"A answers what MegaMan faces and touches, as in BN6",   /* OW_REACH_BN6_NOTE */
	"On the Net A turns MegaMan to what is near and walks him up to it",   /* OW_REACH_WIDE_NOTE */
	"Real-Op HUD",   /* OW_OP_HUD */
	"Detailed",   /* OW_DETAILED */
	"Real-Op chips show class, element, power and gauge cost",   /* OW_OP_HUD_DETAILED_NOTE */
	"Clean Real-Op chip tabs with class colour, name, code and power",   /* OW_OP_HUD_SIMPLE_NOTE */
	"Saves",   /* OW_SAVES */
	"Export, import, or sync your saves across devices",   /* OW_SAVES_NOTE */
	"ROMs",   /* OW_ROMS */
	"Check your ROMs or choose a ROM folder",   /* OW_ROMS_NOTE */
	"BN5 music",   /* OW_BN5_MUSIC */
	"BN5's songs as Double Team DS plays them",   /* OW_BN5_DS_NOTE */
	"BN5's songs as its GBA versions play them",   /* OW_BN5_GBA_NOTE */
};
_Static_assert(sizeof words / sizeof *words == OW_COUNT, "a word for each OptionsWord");

const char *options_word(OptionsWord w) { return (unsigned)w < OW_COUNT ? words[w] : ""; }

void options_title_ask(char *out, size_t n, const char *where) {
	if (where) snprintf(out, n, "%s %s.", words[OW_ASK_TITLE], where);
	else snprintf(out, n, "%s", words[OW_ASK_TITLE]);
}

const char *options_level_word(int level) {
	static const char *const levels[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9", "10" };
	return level <= 0 ? words[OW_OFF] : levels[level > 10 ? 9 : level - 1];
}

const char *options_sound_note(void) {
	return "\n# sound: gba plays the game's sound as a GBA makes it, a bright hiss above\n"
		"# the music and all; soft gives it the Legacy Collection's balance, as\n"
		"# measured from it: the highs and the deepest bass taken down; mgba puts\n"
		"# it through mGBA's Audio Filter, the low-pass RetroArch's mGBA has, at\n"
		"# low_pass's level. Options (the title's menu, or the PET's in a run)\n"
		"# changes it too.\n";
}

const char *options_low_pass_note(void) {
	return "\n# low_pass: mGBA's Audio Filter Level, 5 to 95 (%), when sound is mgba:\n"
		"# the higher, the more of the highs it takes. 60 is mGBA's own default.\n";
}

const char *options_output_note(void) {
	return "\n# output: speakers plays the game's stereo as it is; headphones lets each\n"
		"# ear hear a little of the other side, lower and later, as from speakers\n"
		"# in a room (bs2b's crossfeed); mono plays both sides together on each,\n"
		"# for one speaker, one earbud or hearing on one side. Options' Audio\n"
		"# changes it too.\n";
}

const char *options_music_note(void) {
	return "\n# music: how loud the game's music plays, 10 (its own level) down to 1,\n"
		"# each step 3 dB quieter, or 0 (off) for none, so your own can play over\n"
		"# it; its sounds play on, as effects says. Options' Audio changes it too.\n";
}

const char *options_effects_note(void) {
	return "\n# effects: how loud the game's sounds play, its menus', chips' and\n"
		"# battles': 10 (their own level) down to 1, each step 3 dB quieter, or 0\n"
		"# (off) for none. With music at 0 as well, the game makes no sound.\n"
		"# Options' Audio changes it too.\n";
}

const char *options_bn5_music_note(void) {
	return "\n# bn5_music: whose songs BN5's are. ds plays them as Double Team DS does;\n"
		"# gba as its GBA versions do, from a Team Colonel or Team ProtoMan ROM\n"
		"# in the ROM folder beside the other three. Songs only the DS has stay\n"
		"# its own. Options' Audio changes it too, where such a ROM is there.\n";
}

const char *options_screen_note(void) {
	return "\n# screen: whole (or integer) draws the game's picture at the largest whole\n"
		"# scale, every pixel the same size; fill makes it as big as the screen\n"
		"# holds, each pixel's edge a little soft; auto fills where a whole scale\n"
		"# would leave it a quarter smaller or more (a 640 x 480 screen), else\n"
		"# whole; stretch covers the whole screen, the picture out of its shape.\n"
		"# Options' Display changes it too.\n";
}

const char *options_smooth_note(void) {
	return "\n# smooth_motion: the game runs at the GBA's 60 frames a second. A 90, 144\n"
		"# or 165 Hz screen shows each frame for one refresh or two (or two or\n"
		"# three) in turn, which reads as judder. on mixes the two latest frames at\n"
		"# every refresh, so motion is even, a little blurred and a frame later;\n"
		"# off shows the game's own frames, sharp (best on 60 and 120 Hz). Options'\n"
		"# Display changes it too.\n";
}

const char *options_fast_note(void) {
	return "\n# fast_forward: how much faster the game runs while fast forward is on:\n"
		"# 2x, 3x or 4x, or off. It runs on the net and in town, in chats, fades\n"
		"# and a battle's opening and close; never in the fight, on BN6's menus or\n"
		"# online. Its button, FAST in keys.ini and pad.ini (Tab or Space, a\n"
		"# controller's right trigger), turns it on and off; held, it is the other\n"
		"# way while held. Options changes it too.\n";
}

const char *options_fast_music_note(void) {
	return "\n# fast_music: on, the music plays at its own pace while fast forward runs\n"
		"# the game; off, it plays faster with the game.\n";
}

const char *options_run_note(void) {
	return "\n# run: hold_b runs while B is held on the field, as in BN6; always runs\n"
		"# there with no button held, and B held walks. Battles, menus and chats\n"
		"# keep B as it is. Options changes it too.\n";
}

const char *options_reach_note(void) {
	return "\n# reach: how far A answers on the Net. bn6 is BN6's own: A talks to the\n"
		"# Navi and opens the Mystery Data MegaMan faces and touches. wide turns\n"
		"# him to the one near him and walks him up to one a step or two away,\n"
		"# never over a gap or off a ledge. The real world is BN6's either way.\n"
		"# Options changes it too.\n";
}

const char *options_realop_hud_note(void) {
	return "\n# realop_hud: how the 3-chip bar draws in Real Operation. detailed shows\n"
		"# each chip's class shell, rank crest, element emblem, live boosted power\n"
		"# and quarter-gauge cost cells; simple shows cleaner class tabs with icon,\n"
		"# name, code and power. Options' Game page changes it too.\n";
}

const char *options_vibration_note(void) {
	return "\n# vibration: how strongly the controller rumbles on a fight's beats (a hit,\n"
		"# by its damage; the charged shot ready and fired; a counter; a deletion;\n"
		"# Beast Out and a Cross; MegaMan's defeat), on his attacks as each sounds\n"
		"# and on a jack-in: strong, medium, weak or off. Never while fast forward\n"
		"# runs. Options' Audio changes it too.\n";
}

const char *options_triggers_note(void) {
	return "\n# trigger_effects: on, a DualSense's triggers click: the one that is L or R\n"
		"# once the Custom gauge is full, FAST's where fast forward can run (as\n"
		"# pad.ini maps them); off, both pull free. Options' Audio changes it too.\n";
}

const char *options_touch_note(void) {
	return "\n# touch_controls: auto shows the buttons on a touch screen from its first\n"
		"# touch until a key or a controller's button is pressed; off keeps them\n"
		"# away while a controller is connected or the keyboard plays (a screen\n"
		"# with neither still shows them at a touch, or nothing could be pressed).\n"
		"# Options changes it too.\n";
}

const char *options_colour_note(void) {
	return "\n# colour_correction: gba shows the game's colours as a GBA's own screen\n"
		"# does, darker and softer, by mGBA's Color Correction (its libretro core's,\n"
		"# step for step); vba, nds and psp run libretro's handheld colour shaders\n"
		"# over the picture as RetroArch does: VisualBoyAdvance's GBA colours, the\n"
		"# first DS's screen, a PSP 1000's or 2000's; off as the game stores them.\n"
		"# Options' Display changes it too.\n";
}

const char *options_blend_note(void) {
	return "\n# interframe_blending: each frame mixed with the ones before, by mGBA's\n"
		"# Interframe Blending: simple (half and half with the one before), smart\n"
		"# (that only where a pixel flickers), lcd_ghosting (a GBA screen's fade\n"
		"# over the next four frames) or lcd_ghosting_fast (a running mix that\n"
		"# costs less); off shows every frame on its own. Options' Display changes\n"
		"# it too.\n";
}

const char *options_lcd3x_note(void) {
	return "\n# lcd3x: on draws RetroArch's lcd3x shader over the picture at the\n"
		"# screen's own pixels: each of the game's pixels striped red, green and\n"
		"# blue, a dark line through each row, the picture darker for it. Not on\n"
		"# the 3DS. Options' Display changes it too.\n";
}

const char *options_voxel_note(void) {
#ifdef __3DS__
	return "\n# depth_3d: on, the 3D slider gives the picture depth: the world goes\n"
		"# back into the screen, what stands at its feet's depth, the HUD and\n"
		"# chat boxes flat at the screen; off, the slider does nothing. On as it\n"
		"# comes. Options' Display changes it too.\n";
#endif
	return "\n# depth_lighting: on lights the world as the game runs: a sun with soft\n"
		"# shadows, shaded sides, a glow off what is bright and what is far a\n"
		"# little out of focus, on the net, in town and in battle; on the net's\n"
		"# layers the camera also looks from a little lower. Menus and the HUD\n"
		"# stay as they are. Not on the 3DS (its depth_3d instead) or the Vita.\n"
		"# Options' Display changes it too.\n";
}

const char *options_fullscreen_note(void) {
	return "\n# fullscreen: on starts the game borderless over the whole screen, off in\n"
		"# a window. Alt+Enter or F11 switch it while it runs, as Options' Display\n"
		"# does, and each keeps it here; --fullscreen or --window come first.\n";
}
