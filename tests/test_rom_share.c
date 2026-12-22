/* The ROMs' copy between two devices (src/launcher/rom_share.h), without a
 * ROM: its messages, and both ends in one process over the loopback, with
 * files of made-up bytes. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#include "rom_share_wire.h"

static int failures;
#define CHECK(condition) do { if (!(condition)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); ++failures; } } while (0)
/* `condition` within ten seconds */
#define UNTIL(condition) do { uint32_t since = SDL_GetTicks(); while (!(condition) && SDL_GetTicks() - since < 10000) SDL_Delay(2); CHECK(condition); } while (0)

/* ---- the messages ---- */

static void names(void) {
	char out[SHARE_NAME];
	share_name_clean("living-room", 11, out);
	CHECK(!strcmp(out, "living-room"));
	share_name_clean("a\n\x1b[31m\"%s\xc3\xa9", 12, out);
	CHECK(!strcmp(out, "a31ms"));
	share_name_clean("  .hidden ", 10, out);
	CHECK(!strcmp(out, "hidden"));
	share_name_clean("\xe3\x83\xad", 3, out);
	CHECK(!strcmp(out, "another device"));
	share_name_clean("abcdefghijklmnopqrstuvwxyz", 26, out);
	CHECK(strlen(out) == SHARE_NAME - 1);
}

static void messages(void) {
	/* (byte by byte, as another version of the game will send it) */
	uint8_t query[SHARE_QUERY_BYTES] = { 'C', 'W', 'R', 'S', 1, 'Q', 0x89, 0xAB, 0xCD, 0xEF }, answer[SHARE_ANSWER_BYTES];
	uint32_t nonce = 0;
	CHECK(share_query_read(query, sizeof query, &nonce) && nonce == 0x89ABCDEFu);
	CHECK(!share_query_read(query, sizeof query - 1, &nonce));
	query[4] = SHARE_VERSION + 1;
	CHECK(!share_query_read(query, sizeof query, &nonce));

	unsigned have = 0;
	SharePeer who = { 0 };
	share_answer_write(answer, 7, 5, SHARE_PORT, "desk");
	CHECK(share_answer_read(answer, sizeof answer, 7, &have, &who));
	CHECK(have == 5 && who.port == SHARE_PORT && !strcmp(who.name, "desk"));
	CHECK(!share_answer_read(answer, sizeof answer, 8, &have, &who));       /* another's search */
	CHECK(!share_answer_read(answer, sizeof answer - 1, 7, &have, &who));
	CHECK(!share_query_read(answer, sizeof answer, &nonce));
	share_answer_write(answer, 7, 0, SHARE_PORT, "desk");                  /* a host with nothing */
	CHECK(!share_answer_read(answer, sizeof answer, 7, &have, &who));
	share_answer_write(answer, 7, 5, 0, "desk");
	CHECK(!share_answer_read(answer, sizeof answer, 7, &have, &who));
}

static void addresses(void) {
	CHECK(share_near(SHARE_LOOPBACK));
	CHECK(share_near(0xC0A80117u));    /* 192.168.1.23 */
	CHECK(share_near(0x0A000001u));    /* 10.0.0.1 */
	CHECK(share_near(0xAC100001u) && share_near(0xAC1FFFFEu));    /* 172.16.0.1, 172.31.255.254 */
	CHECK(share_near(0xA9FE0101u));    /* 169.254.1.1 */
	CHECK(!share_near(0xAC200001u));   /* 172.32.0.1 */
	CHECK(!share_near(0xC0A90101u));   /* 192.169.1.1 */
	CHECK(!share_near(0x08080808u) && !share_near(0));
}

/* ---- the two ends ---- */

static const uint32_t SIZES[SHARE_SLOTS] = { 300000, 70000, 5 };
static uint16_t port;
static unsigned landed;            /* the slots whose bytes came as sent */
static ShareKept verdict[SHARE_SLOTS];

static uint8_t byte_of(int slot, size_t at) { return (uint8_t)(at * 31 + at / 251 + (size_t)slot * 7); }

static ShareKept keep(int slot, const uint8_t *data, size_t n) {
	bool same = n == SIZES[slot];
	for (size_t i = 0; same && i < n; ++i) same = data[i] == byte_of(slot, i);
	if (same) landed |= 1u << slot;
	return verdict[slot];
}

/* The host's files: slot `shorted` (-1 none) a byte short of its size,
 * slot `unread` (-1 none) gone from its disk */
static int shorted = -1, unread = -1;

static bool load(int slot, ShareFile *out) {
	out->size = SIZES[slot] - (slot == shorted);
	out->data = malloc(out->size);
	if (!out->data || slot == unread) return false;
	for (size_t i = 0; i < out->size; ++i) out->data[i] = byte_of(slot, i);
	return true;
}

static void answer(bool yes) { share_host_answer(share_host().call, yes); }

static bool hosting(void) {
	for (port = 27950; port < 28050; ++port) if (share_host_start("desk", 7, port, true, load)) return true;
	return false;
}

static bool finds(SharePeer *who) {
	share_search(port, true);
	return share_found(who);
}

/* The slots of `want` asked of `host`, up to its player's question */
static void ask(const SharePeer *host, unsigned want) {
	uint32_t sizes[SHARE_SLOTS];
	for (int s = 0; s < SHARE_SLOTS; ++s) sizes[s] = want & (1u << s) ? SIZES[s] : 0;
	landed = 0;
	CHECK(share_take_start(host, "deck", sizes, keep));
	CHECK(!share_take_start(host, "deck", sizes, keep));   /* one copy at a time */
	UNTIL(share_host().state == HOST_ASKED);
	CHECK(share_host().want == want && !strcmp(share_host().who.name, "deck") && share_host().who.addr == SHARE_LOOPBACK);
	CHECK(share_take().state == TAKE_ASKING && !share_take().kept);
}

/* The copy over as `end`, the host's side as `sent`, and searches answered again */
static void ends(ShareTakeState end, ShareSent sent, unsigned kept) {
	UNTIL(share_take().state == end);
	CHECK(share_take().kept == kept);
	share_take_end();
	CHECK(share_take().state == TAKE_IDLE);
	UNTIL(share_host().state == HOST_ON);
	CHECK(share_host().last == sent);
}

static void copies(const SharePeer *host) {
	ask(host, 7);
	answer(true);
	ends(TAKE_DONE, SENT_ALL, 7);
	CHECK(landed == 7);

	ask(host, 2);                      /* what is there already is not sent again */
	answer(true);
	ends(TAKE_DONE, SENT_ALL, 2);
	CHECK(landed == 2);

	ask(host, 7);
	share_host_answer(share_host().call - 1, true);   /* a yes meant for the one before */
	CHECK(share_host().state == HOST_ASKED);
	answer(false);
	CHECK(share_host().state == HOST_ON);     /* the question gone at once */
	ends(TAKE_DECLINED, SENT_NONE, 0);
	CHECK(!landed);

	ask(host, 7);
	share_take_cancel();
	ends(TAKE_CANCELLED, SENT_NONE, 0);

	ask(host, 7);                      /* a size that is not the game's: nothing of it kept */
	shorted = 1;
	answer(true);
	ends(TAKE_WRONG, SENT_CUT, 1);
	CHECK(landed == 1);
	shorted = -1;

	ask(host, 7);                      /* nothing sent where one of them cannot be read */
	unread = 2;
	answer(true);
	ends(TAKE_DECLINED, SENT_UNREAD, 0);
	unread = -1;

	verdict[1] = SHARE_WRONG;          /* the right size, and the check says no */
	ask(host, 7);
	answer(true);
	ends(TAKE_WRONG, SENT_CUT, 1);
	verdict[1] = SHARE_UNWRITTEN;
	ask(host, 7);
	answer(true);
	ends(TAKE_UNWRITTEN, SENT_CUT, 1);
	verdict[1] = SHARE_KEPT;
}

/* Whatever else calls the port is not asked about, and the host goes on */
static void strangers(void) {
	uint8_t call[SHARE_CALL_BYTES];
	memset(call, 'x', sizeof call);
	ShareSock s = share_connect(SHARE_LOOPBACK, port);
	CHECK(s != SHARE_NO_SOCK && share_connected(s, 1000) == 1);
	CHECK(share_send(s, call, sizeof call, 1000) == (int)sizeof call);
	int got = 0;
	for (int i = 0; !got && i < 50; ++i) got = share_recv(s, call, 1, 100);
	CHECK(got < 0);
	share_close(s);
	CHECK(share_host().state == HOST_ON && share_host().last != SENT_ALL);
}

static void both_ends(void) {
	SharePeer host = { 0 };
	CHECK(hosting());
	UNTIL(finds(&host));
	CHECK(!strcmp(host.name, "desk") && host.port == port && host.addr == SHARE_LOOPBACK);
	copies(&host);
	strangers();
	share_search_stop();

	/* the host turned off: nobody finds it, and a call finds nobody */
	share_host_stop();
	CHECK(share_host().state == HOST_OFF);
	for (uint32_t since = SDL_GetTicks(); SDL_GetTicks() - since < 300;) { CHECK(!finds(&host)); SDL_Delay(10); }
	share_search_stop();
	CHECK(share_take_start(&host, "deck", SIZES, keep));
	UNTIL(share_take().state == TAKE_NO_ANSWER);
	share_take_end();

	/* on again; and a question open when it goes is a no */
	CHECK(share_host_start("desk", 7, port, true, load));
	ask(&host, 4);
	share_host_stop();
	UNTIL(share_take().state == TAKE_DECLINED);
	share_take_end();
}

int main(void) {
	names();
	messages();
	addresses();
	both_ends();
	if (failures) { fprintf(stderr, "%d ROM sharing checks failed\n", failures); return 1; }
	puts("rom share: ok");
	return 0;
}
