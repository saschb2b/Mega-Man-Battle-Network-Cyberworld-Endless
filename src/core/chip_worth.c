/* How useful a chip is to a run (chip_worth.h). */
#include "chip_worth.h"

#include <stddef.h>
#include <stdint.h>

#include "chip_power.h"
#include "chips.h"
#include "data.h"
#include "xchips.h"

typedef struct { uint16_t first, last; uint8_t worth; } Row;

/* What a chip counts that does nothing for a run: under the least of the others (AirShot's 4 MB) */
enum { NO_USE = 2 };

/* The chips a run sees otherwise than their MB, by the first and the last id
 * of a row: BN6's, BN5's and BN4's by the registry's
 * (docs/game/progression/chip-worth.md: each one's reason) */
static const Row own[] = {
	/* of use in every folder and nearly every battle */
	{ 177, 177, 48 },   /* Invisibl */
	{ 558, 558, 48 },   /* Invis */
	{ 163, 163, 42 },   /* AreaGrab */
	{ 179, 179, 38 },   /* Barr100 */
	{ 456, 456, 36 },   /* Blinder */
	{ 438, 438, 34 },   /* RedFrut1 */
	{ 80, 81, 34 },     /* WindRack, StepSwrd */
	{ 52, 52, 34 },     /* Tornado */
	{ 50, 50, 30 },     /* AirHocky */
	{ 146, 149, 28 },   /* Fanfare, Discord, Timpani, Silence */
	{ 91, 91, 24 },     /* TrplShot */
	{ 178, 178, 18 },   /* Barrier */
	{ 162, 162, 16 },   /* PanlGrab */
	{ 192, 192, 14 },   /* Atk+10 */
	/* of use to less than their MB says: by MegaMan's HP, for one folder, for one kind of virus or field */
	{ 85, 85, 45 },     /* Muramasa */
	{ 151, 152, 40 },   /* Guardian, Anubis */
	{ 195, 195, 40 },   /* Atk+30 */
	{ 138, 138, 35 },   /* NumbrBl */
	{ 602, 602, 30 },   /* BlakWeap */
	{ 197, 197, 26 },   /* ElemTrap */
	{ 213, 213, 26 },   /* Geddon3 */
	{ 563, 563, 26 },   /* FirePlus */
	{ 193, 193, 24 },   /* Navi+20 */
	{ 70, 70, 22 },     /* PoisSeed */
	{ 167, 167, 16 },   /* Geddon */
	{ 212, 212, 16 },   /* Geddon2 */
	{ 426, 426, 16 },   /* LavaSeed */
	{ 457, 457, 14 },   /* NrthWind */
	{ 176, 176, 12 },   /* BugFix */
	{ 211, 211, 12 },   /* Geddon1 */
	{ 69, 69, 10 },     /* IceSeed */
	{ 429, 429, 10 },   /* SeaSeed */
	{ 68, 68, 8 },      /* GrasSeed */
	/* nothing to hit before the field or the foe has what they need */
	{ 86, 88, 14 },     /* MchnSwrd, ElemSwrd, AssnSwrd */
	{ 134, 137, 14 },   /* Snake, SumnBlk1 to 3 */
	{ 292, 292, 14 },   /* Poltrgst */
	{ 458, 461, 14 },   /* AntiFire, AntiWatr, AntiElec, AntiWood */
	{ 480, 482, 14 },   /* WavePit, RedWave, MudWave */
	{ 677, 679, 14 },   /* Ligtnin1 to 3 */
	{ 703, 704, 14 },   /* JunkMan, JunkMnSP */
	{ 689, 694, 12 },   /* AquaUp1 to 3, GreenWd1 to 3 */
	{ 188, 188, 12 },   /* AntiSwrd */
	{ 198, 198, 12 },   /* ColArmy */
	{ 165, 165, 12 },   /* GrabRvng */
	{ 431, 431, 10 },   /* Slasher */
	{ 164, 164, 8 },    /* GrabBnsh */
	/* against another player's MegaMan, not a virus */
	{ 172, 172, NO_USE },   /* SloGauge */
	{ 185, 186, NO_USE },   /* Uninstll, AntiNavi */
	{ 189, 189, NO_USE },   /* AntiRecv */
	{ 732, 732, NO_USE },   /* SignlRed */
};

/* Chips that hit though their card shows no number and their record strikes
 * nothing outright: BugRSwrd and the sun's guns of BN5 and BN4 */
static const uint16_t quiet[] = { 305, 639, 640, 641, 699, 942 };

bool chip_attacks(int id) {
	for (size_t i = 0; i < sizeof quiet / sizeof *quiet; ++i)
		if (quiet[i] == id) return true;
	return chip_direct(id) || chip_power_fresh(id) != CHIP_POWER_NONE;
}

/* The three games rate a chip alike up to here. Past it BN5 and BN4 give the
 * last of a chip's versions 40 to 76 MB, where BN6 gives 30 to 46 for the same
 * damage (a DrilArm of 70 is 51 MB in BN5, 32 in BN6): their standard attack
 * chips count two fifths of the rest */
enum { ALIKE = 30 };
static int on_bn6s_scale(int id, int mb) {
	bool theirs = chips_bn5(id) || chips_bn4(id);
	return theirs && mb > ALIKE && chip_standard(id) && chip_attacks(id) ? ALIKE + (mb - ALIKE) * 2 / 5 : mb;
}

int chip_worth(int id) {
	for (size_t i = 0; i < sizeof own / sizeof *own; ++i)
		if (id >= own[i].first && id <= own[i].last) return own[i].worth;
	if (xchips_for_dark(id)) return NO_USE;
	ChipInfo ci;
	chip_info(id, &ci);
	return on_bn6s_scale(id, ci.mb);
}
