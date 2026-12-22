/* Files from one device to another on the local network (rom_share.c;
 * docs/engine/rom-sharing.md): the ROMs screen's own small protocol, which
 * knows slots, sizes and bytes and nothing of ROMs (launcher_share.c does).
 *
 * The host answers searches (UDP) and calls (TCP) on one port, from a home
 * network's own addresses alone. A caller names the slots it lacks, the
 * host's player is asked, and only then do the files go. The receiver
 * checks and keeps each one as it lands. Neither side names a path to the
 * other. */
#ifndef CW_ROM_SHARE_H
#define CW_ROM_SHARE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "share_sock.h"

#define SHARE_PORT 27913      /* searches and copies both, the game's own */
#define SHARE_NAME 21         /* a device's name as shown, with its end */
#define SHARE_SLOTS 3
#define SHARE_SEARCH_MS 2000  /* between a receiver's searches */
#define SHARE_SEEN_MS 7000    /* a host is there this long after its last answer: three searches */
#define SHARE_ASK_MS 60000    /* the host's player has this long to answer */

typedef struct {
	uint32_t addr;
	uint16_t port;
	char name[SHARE_NAME];
} SharePeer;

/* ---- the host ---- */

typedef enum {
	HOST_OFF,       /* not sharing */
	HOST_ON,        /* searches and calls answered */
	HOST_ASKED,     /* a device waits for share_host_answer */
	HOST_SENDING,
} ShareHostState;
/* How the last copy went (SENT_UNREAD: allowed, and a file could not be read) */
typedef enum { SENT_NONE, SENT_ALL, SENT_CUT, SENT_UNREAD } ShareSent;
typedef struct {
	ShareHostState state;
	ShareSent last;
	SharePeer who;   /* the device asking, or the last one that did */
	unsigned call;   /* its call's number: an answer names the one it is for */
	unsigned want;   /* the slots it lacks, a bit each */
	int percent;
} ShareHost;

/* A slot's file, read whole on the host's own thread once its player said
 * yes: malloc'd, the host's to free */
typedef struct { uint8_t *data; uint32_t size; } ShareFile;
typedef bool (*ShareLoad)(int slot, ShareFile *out);

/* Sharing slots `have` as `name` begun (again: goes on); false where the
 * port is taken. `local`: this machine's loopback alone (a test's) */
bool share_host_start(const char *name, unsigned have, uint16_t port, bool local, ShareLoad load);
/* Everything stopped, a copy too */
void share_host_stop(void);
ShareHost share_host(void);
/* The player's answer to call `call`; nothing where another has come since */
void share_host_answer(unsigned call, bool yes);

/* ---- the receiver ---- */

/* Each frame while something is lacked: searches sent, answers taken */
void share_search(uint16_t port, bool local);
void share_search_stop(void);
/* A host that is there: the same one while it answers, another where the
 * player's last one said no */
bool share_found(SharePeer *out);

/* A file landed whole, on the copy's own thread: checked and written by
 * the game's part, SHARE_KEPT or why not */
typedef enum { SHARE_KEPT, SHARE_WRONG, SHARE_UNWRITTEN } ShareKept;
typedef ShareKept (*ShareKeep)(int slot, const uint8_t *data, size_t n);

typedef enum {
	TAKE_IDLE,
	TAKE_ASKING,      /* the host's player has not answered yet */
	TAKE_COMING,
	TAKE_DONE,        /* and from here on over: share_take_end */
	TAKE_DECLINED,
	TAKE_NO_ANSWER,   /* no connection, or nobody there to say yes */
	TAKE_LOST,        /* cut in the middle; what was kept stays */
	TAKE_WRONG,       /* a file that is not what it should be */
	TAKE_UNWRITTEN,   /* no room, or a folder that takes no file */
	TAKE_CANCELLED,
} ShareTakeState;
typedef struct {
	ShareTakeState state;
	SharePeer from;
	unsigned kept;    /* slots kept so far, a bit each */
	int slot;         /* the one coming, -1 none */
	int part;         /* ... its percent, and the whole copy's */
	int percent;
} ShareTake;

/* The slots with a size (the only one taken for each) asked of `from`, as
 * `name`; false where a copy runs already or no thread starts */
bool share_take_start(const SharePeer *from, const char *name, const uint32_t sizes[SHARE_SLOTS], ShareKeep keep);
ShareTake share_take(void);
/* The copy told to stop: TAKE_CANCELLED once its thread has heard */
void share_take_cancel(void);
/* The copy over (cut where it still runs), back to TAKE_IDLE */
void share_take_end(void);

/* ---- the wire's pieces, tested on their own ---- */

/* A name fit to show: letters, digits and a few marks of the engine's own
 * font, whatever another device sent ("another device" where nothing is left) */
void share_name_clean(const char *raw, size_t n, char out[SHARE_NAME]);
#define SHARE_QUERY_BYTES 10
#define SHARE_ANSWER_BYTES 33
#define SHARE_CALL_BYTES 27
void share_query_write(uint8_t out[SHARE_QUERY_BYTES], uint32_t nonce);
bool share_query_read(const uint8_t *data, size_t n, uint32_t *nonce);
void share_answer_write(uint8_t out[SHARE_ANSWER_BYTES], uint32_t nonce, unsigned have, uint16_t port, const char *name);
bool share_answer_read(const uint8_t *data, size_t n, uint32_t nonce, unsigned *have, SharePeer *from);

#endif
