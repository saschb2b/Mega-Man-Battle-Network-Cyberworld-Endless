/* Random encounters on the game's own battle engine, with the run's enemies. */
#ifndef CW_ENCOUNTER_H
#define CW_ENCOUNTER_H

#include <stdbool.h>
#include <stdint.h>

#include "foes.h"

/* Makes the game's encounter roll return the engine's battle settings, and
 * hooks its battles: their start (EV_BATTLE_START, events.h), their
 * rewards, picked in the folder's codes half the time, and a DarkChip's
 * dark power as it runs (darkbn6.h; docs/game/meta/). */
void emu_encounters_install(void);
/* The battle the next encounter starts: enemies, area background and music. */
void emu_encounter_set(const Encounter *e);
/* The songs a battle's record names, a random battle's and a boss's: BN6's
 * themes, or another game's where the layer is one of its areas
 * (docs/multirom/), as the layer sets them. */
#define ENCOUNTER_SONG_BATTLE 0x15
#define ENCOUNTER_SONG_BOSS   0x16
extern int encounter_song[2];
/* The game whose areas the layer is drawn in (XRomId; -1 BN6's), as the
 * layer sets it: a won battle plays its win songs (win_song.c). */
extern int encounter_game;
/* The background a battle's record names: -1 for its area's own, as BN6
 * rolls them, or another game's (xbackdrop_install), as the layer sets it. */
extern int encounter_backdrop;
/* The record the last emu_encounter_set wrote (0 or 1), and which one a
 * battle's BattleSettings pointer (EV_BATTLE_START's r0) is: -1 another,
 * a story or test battle's. */
int emu_encounter_slot(void);
int emu_encounter_record(uint32_t settings);
/* The battle StartBattle was given (EV_BATTLE_START's r0), told between
 * frames: a guardian's pays zenny where his row has his chip, which his
 * Guardian Data gives; and the run's Souls handed to BN6's engine for it
 * (soulunite_held, for UNITE on its Custom screen: every battle, where the
 * Souls stand in BN6's engine with BN5's Navis, docs/multirom/). */
void emu_encounter_started(uint32_t settings);
/* The Souls MegaMan has united with in the battle under way (BN6_SOUL_USED:
 * bit n Soul n, bit 16 + n its Chaos Unison), 0 where the Souls do not
 * stand in BN6's engine */
uint32_t emu_battle_souls(void);
/* The next battle watched, until emu_battle_unwatch (the duel's: docs/
 * docs/game/rival.md): MegaMan's hits queued as EV_MEGAMAN_HIT, the first
 * enemy to spawn given `hp_cap` HP at most (0: its own), and with `spare`
 * the blow that would delete MegaMan ending the battle instead
 * (battle_spare.h). */
void emu_battle_watch(int hp_cap, bool spare);
/* ... and the watch ended: whether it spared MegaMan */
bool emu_battle_unwatch(void);
/* The battle watched pays nothing, until emu_battle_unwatch: BN6's reward pick gives no entry (0xFFFF, a row's empty
 * one), so its results screen shows no reward and its exit gives none (a test battle's, docs/game/battle-lab.md) */
void emu_battle_unpaid(void);
/* The next enemy to spawn with `from` HP given `to` instead (a guardian's
 * own, raised by the Net's clock, docs/world/home/), until
 * emu_battle_unwatch; nothing where they are the same. */
void emu_battle_hp(int from, int to);
/* Starts this battle at once (a boss); release it when the battle is on. */
void emu_battle_force(const Encounter *e);
/* One battle at a special venue, keeping the layer's background intact. */
void emu_battle_force_venue(const Encounter *e, int bg);
/* ... one of BN6's own BattleSettings (a Virus Battler's round, battle mode
 * 6: docs/world/level-design/virus-battler.md); the next emu_encounter_set
 * hands out the engine's own again */
void emu_battle_force_record(uint32_t settings);
void emu_battle_release(void);
bool emu_battle_forcing(void);
/* No random battle while held, whatever the game's roll gives (a forced
 * one still starts): a tournament's bracket between its rounds, where the
 * map entered again after BN4's screen lifts the game's own flag
 * (BN6_FLAG_NO_ENCOUNTERS) before the director's next frame */
void emu_encounters_hold(bool hold);
/* The shared dive's join-in battles (docs/online/shared-dive.md, As built):
 * while `on` (a crewmate near MegaMan, set between frames) a random battle
 * BN6's roll gives is held back, not begun, MegaMan still on the map, and
 * emu_encounter_held says so until it begins here (go: the record the roll
 * was handed, forced as a guardian's is) or is fought elsewhere (drop: the
 * party's core fought it); while one is held no other roll begins one.
 * roll_next: BN6's next roll gives a battle (the dev's battle step on a
 * dive with the crew near, so that it comes through the hold). */
void emu_encounters_offer(bool on);
bool emu_encounters_offering(void);
bool emu_encounter_held(void);
void emu_encounter_go(void);
void emu_encounter_drop(void);
void emu_encounter_roll_next(void);

#endif
