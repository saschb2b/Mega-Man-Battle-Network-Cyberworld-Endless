/* Text archives in the game's text script language (bn6f
 * text_script_commands.inc), written into the free ROM space. */
#ifndef CW_TEXT_H
#define CW_TEXT_H

#include <stdbool.h>
#include <stdint.h>

#define TEXT_MAX_SCRIPTS 48   /* (the Net Square's L chat takes 35: its twelve emotes, issue #176) */
#define TEXT_MAX_BYTES 5500   /* (a layer's words, 3100 at most, are half as long again on a Japanese BN6: two bytes a small letter) */

typedef struct {
	uint8_t buf[TEXT_MAX_BYTES];
	uint16_t off[TEXT_MAX_SCRIPTS];
	int len, n;
	bool full;   /* something did not fit (and was left out) */
} TextArchive;

void ta_begin(TextArchive *t);
/* `s` (rom_text.h's strings) in the game's codes, at most `max` bytes;
 * returns how many. */
int ta_encode(const char *s, uint8_t *out, int max);
/* Starts the next script; returns its index. */
int ta_script(TextArchive *t);
void ta_bytes(TextArchive *t, const uint8_t *b, int n);
/* `s`; '\n' breaks the line. */
void ta_text(TextArchive *t, const char *s);
void ta_open(TextArchive *t);            /* E8 00: open the chat box */
void ta_wait(TextArchive *t);            /* E7 00: wait for A */
void ta_clear(TextArchive *t);           /* F2 */
void ta_end(TextArchive *t);             /* E6 */
void ta_mugshot(TextArchive *t, int m);  /* F5 00 m */

/* The speakers' faces (the game's mugshots; docs/rom/). Townsfolk of
 * sprite list 5 have the face of their sprite less 0x20, Navis of list 6
 * that of their sprite. */
#define FACE_NONE    -1
#define FACE_LAN     0x00
#define FACE_MAYL    0x01
#define FACE_DEX     0x02
#define FACE_YAI     0x03
#define FACE_MICK    0x14
#define FACE_ROLL    0x38
#define FACE_GUTS    0x39
#define FACE_GLIDE   0x3A
#define FACE_MICK_NAVI 0x57
#define FACE_CHAUD   0x04
#define FACE_DAD     0x05
#define FACE_MOM     0x06
#define FACE_ELDER   0x19   /* an old man with a cane */
#define FACE_WILY    0x1D
#define FACE_MEGAMAN 0x37
#define FACE_CLERK   0x33   /* AsterLand's clerk, the Order Service's (docs/rom/world.md, Home's shops) */
#define FACE_PROG    0x3C   /* Mr. Prog */
#define FACE_NAVI    0x3E   /* a Normal Navi, the Net Dealers' own */
#define FACE_NAVI_ROSE  0x3F /* ... the same face in rose, in brown */
#define FACE_NAVI_BROWN 0x40
#define FACE_TECH    0x45   /* GirlNavi, the NaviCust vendor (shop 3's keeper, 0x42, is the Net Dealer's GreenNavi on the map) */
#define FACE_HEEL    0x43   /* a HeelNavi */
#define FACE_HEEL_RED 0x44  /* ... in red */
#define FACE_TECH_GOLD 0x46 /* GirlNavi in gold */
#define FACE_LAB     0x41   /* BN6's teal Navi, the Battle Lab's keeper (docs/game/battle-lab.md) */
#define FACE_CAMP_MAN   0x10   /* the base camp's two (docs/game/base-camp.md): a man in a white coat, */
#define FACE_CAMP_WOMAN 0x16   /* ... a woman in a light one, glasses on both */
#define FACE_BEAST   0x58   /* MegaMan in Gregar's BeastOut */

/* A page of a chat: `face`, then the box opened (first) or cleared, `s`
 * word-wrapped to the box (20 characters a line; '\n' breaks the line, a
 * new box every three lines), waiting for A. */
void ta_page(TextArchive *t, int face, const char *s, bool first);
/* `s` word-wrapped as a page's text is, into whatever box is open: its
 * pages apart by a wait for A and a clear, the last left to the caller. */
void ta_wrap(TextArchive *t, const char *s);
/* Pages of a conversation into the script under way (ta_talk's boxes);
 * `first` opens the chat box, and is cleared. */
void ta_pages(TextArchive *t, const char *boxes, int face, bool *first);
/* A conversation: chat boxes split by '|', each with `face` or the one its
 * speaker mark names ("@L Leave it to us!": L Lan, M MegaMan, D Dad, P Mr.
 * Prog, B MegaMan's beast, C Chaud, Y Mayl, H HeelNavi, N no face,
 * E the other MegaMan on the rebuilt Net; R Roll, G GutsMan, I Glide,
 * X Dex, A Yai, K Mick, T Tab, O Mom, J an old man, W Wily; whoever got
 * lost: 1 a Normal Navi, 2 in rose, 3 in brown, 4 GirlNavi, 5 in gold, 6 a
 * HeelNavi in red; S and F the base camp's man and woman, Z Lan with his
 * eyes shut), and right after it his mood ("@D! NO!", xpeople_face). */
int ta_talk(TextArchive *t, const char *boxes, int face);
/* The face a box's mark names (`*s` then past it), or `face`. */
int ta_speaker(const char **s, int face);
/* The same, one box (or as many as `s` fills). */
int ta_say(TextArchive *t, int face, const char *s);
/* Script `i` of one of the game's own text archives (`a`, `n` bytes: u16
 * offsets, then the scripts) as a chat box on the map says it, read from
 * the player's ROM, never written into the code: its characters, line
 * breaks, waits and page clears into `out` (`max` bytes at most), the
 * positioning it has for another screen (ts_position_text and _arrow, a
 * BBS post's) left out, to its hold (ts_wait_hold); how many bytes, 0
 * where it holds anything else or overruns. */
int ta_rom_pages(const uint8_t *a, int n, int i, uint8_t *out, int max);
/* The archive's bytes (u16 offsets, then the scripts) into `out`
 * (TEXT_ARCHIVE_MAX bytes); returns their length. */
#define TEXT_ARCHIVE_MAX (TEXT_MAX_SCRIPTS * 2 + TEXT_MAX_BYTES)
int ta_build(const TextArchive *t, uint8_t *out);
/* The archive's bytes as a hash (FNV-1a), for the debug log: a change that
 * should leave the chats as they were shows whether it did. */
uint32_t ta_hash(const TextArchive *t);
/* Writes the archive; bus address or 0. */
uint32_t ta_commit(TextArchive *t);

#endif
