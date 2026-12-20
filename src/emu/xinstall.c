/* The tracks' installs in their order (xinstall.h). */
#include "xinstall.h"

#include "chip_targets.h"
#include "emu.h"
#include "rom.h"
#include "soullook.h"
#include "soulproxy.h"
#include "soulunite.h"
#include "xbracket.h"
#include "xchips_code.h"
#include "xchips_install.h"
#include "xinstall_log.h"
#include "xnavi_bn4.h"
#include "xnavi_bn4_chip.h"
#include "xnavi_bn4_sounds.h"
#include "xnavi_install.h"
#include "xnavi_player.h"
#include "xnavi_objects.h"
#include "xsea.h"
#include "xstrike.h"

/* before each frame where BN4's ROM is read: a Navi chip's Navi's rooms (xnavi_bn4_chip.h), then the pool's pointing; BN4's
 * united Soul's room (soullook.h) */
static void bn4_frame(void) {
	xnavi_bn4_chip_frame(false);
	xnavi_bn4_sounds_frame();
	soullook_frame();
}

void xinstall_core(int families, int navis) {
	if (!emu_ready()) return;
	/* Only isolated headless fixtures can start with partial sets. Keep
	 * their selection here, before any installer reads the cartridge. */
	bool bn5 = xrom_loaded(XROM_BN5_DS_US), bn4 = xrom_loaded(XROM_BN4_RED_SUN_US);
	bool team = bn5 && navis == XNAVI_BN5;
	xlog_begin();
	/* (BN5's engine objects moved once, before any install whose code runs one: the Navis', the chips' muzzle flashes, WuNote's
	 * image) */
	if (team || (bn5 && families == XVIRUS_FAMILIES)) xnavi_objects_install();
	if (team || navis == XNAVI_CONTROL) xnavi_install_all(navis);
	/* (BN5's DarkMegaMan, one of the player's kind, after BN5's Navis where they are: xnavi_player.h) */
	if (team) xnavi_player_install();
	/* (BN5's chips' code where its ROM is read, before the families that spawn its copies; again, from the chip registry's
	 * install, it does nothing) */
	if (bn5) xchips_code_install();
	/* (BN5's Navis that spawn the chips' copies of their types, after that code: DarkProto's shield and blade) */
	if (team) {
		xnavi_install_after_chips();
		xchips_boss_install();
	}
	/* (BN4's chips' code where its ROM is read: its own region and numbers, after BN5's so both find the grown tables) */
	if (bn4) xchips_bn4_code_install();
	xvirus_install(families, bn5, bn4);
	/* Install BN4's Navi chips after the Navis whose attack objects they use. */
	if (bn4 && families == XVIRUS_FAMILIES) {
		if (navis != XNAVI_NONE) {
			for (int i = 0; i < xnavi_bn4_count; ++i) xnavi_install(xnavi_bn4[i]);
			xchips_bn4_navi_install();
		}
		emu_before_frame(bn4_frame);
	}
	xsea_install();   /* (BN5's sea's submerge, where its lava and sea came in with its families) */
	/* (BN5's obstacle strike, a Navi Colonel's side's as ColonelSoul's: the Souls' moved code first, its soldier among it, which
	 * spawns the other tracks' copies of the types it shares; the Souls' own install, soulunite.c, finds it there) */
	if (team) xstrike_install();
	xlog_end();
	/* (BN6's chips that find their targets by NameID aimed at the moved foes too, issue #523: BN6's core alone, as no
	 * NetBattle meets a moved foe) */
	chip_targets_install();
	/* (BN4's bracket screen, where its ROM is read: a main mode of its own, outside the battles' installs) */
	if (bn4) xbracket_install();
}

bool xinstall_bn5(void) {
	xinstall_core(XVIRUS_FAMILIES, XNAVI_BN5);
	if (!xchips_install()) return false;
	/* (the Souls' as game_hooks.c installs them, written down too) */
	xlog_begin();
	if (soulproxy_install(0)) soulunite_install(0, 0);
	xlog_end();
	return true;
}
