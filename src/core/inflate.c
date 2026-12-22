/* DEFLATE unpacked, after the shape of Mark Adler's puff (zlib's contrib/):
 * canonical Huffman tables decoded a bit at a time. Slower than zlib, but a
 * ROM is unpacked once at a start, and it keeps zlib out of every build. */
#include "inflate.h"

#include <stdlib.h>
#include <string.h>

#define MAXBITS 15
#define MAXLCODES 286
#define MAXDCODES 30
#define FIXLCODES 288

typedef struct {
	short count[MAXBITS + 1];
	short symbol[FIXLCODES];
} Huff;

typedef struct {
	InflateRead read;
	void *ctx;
	uint8_t buf[4096];
	size_t at, n;
	uint32_t bitbuf;
	int bitcnt;
	bool bad;      /* (the input ran out) */
	uint8_t *out;
	InflateWrite emit;
	void *to;
	size_t n_out, got;
	bool full;
	Huff fixed_len, fixed_dist;   /* the fixed codes' tables, once a block needs them */
	bool fixed_built;
} Inf;

static int byte_in(Inf *s) {
	if (s->at == s->n) {
		s->n = s->bad ? 0 : s->read(s->ctx, s->buf, sizeof s->buf);
		s->at = 0;
		if (!s->n) { s->bad = true; return 0; }
	}
	return s->buf[s->at++];
}

static int bits(Inf *s, int need) {
	uint32_t val = s->bitbuf;
	while (s->bitcnt < need) {
		val |= (uint32_t)byte_in(s) << s->bitcnt;
		s->bitcnt += 8;
	}
	s->bitbuf = val >> need;
	s->bitcnt -= need;
	return (int)(val & ((1u << need) - 1));
}

/* One byte out; false once out is full, which ends the unpacking. */
static bool put(Inf *s, uint8_t b) {
	size_t i = s->emit ? s->got % INFLATE_WINDOW : s->got;
	s->out[i] = b;
	++s->got;
	if (s->emit && (i + 1 == INFLATE_WINDOW || s->got == s->n_out))
		s->emit(s->to, s->out, i + 1);
	if (s->got == s->n_out) s->full = true;
	return !s->full;
}

static int stored(Inf *s) {
	s->bitbuf = 0;
	s->bitcnt = 0;
	unsigned len = (unsigned)byte_in(s);
	len |= (unsigned)byte_in(s) << 8;
	unsigned nlen = (unsigned)byte_in(s);
	nlen |= (unsigned)byte_in(s) << 8;
	if (s->bad) return 2;
	if (len != (~nlen & 0xFFFFu)) return -2;
	while (len--) {
		uint8_t b = (uint8_t)byte_in(s);
		if (s->bad) return 2;
		if (!put(s, b)) return 0;
	}
	return 0;
}

static int decode(Inf *s, const Huff *h) {
	int code = 0, first = 0, index = 0;
	for (int len = 1; len <= MAXBITS; ++len) {
		code |= bits(s, 1);
		int count = h->count[len];
		if (code - count < first) return h->symbol[index + (code - first)];
		index += count;
		first += count;
		first <<= 1;
		code <<= 1;
	}
	return -10;
}

/* The table for n code lengths; 0 for a complete code, above 0 for an
 * incomplete one, below 0 for one oversubscribed. */
static int construct(Huff *h, const short *length, int n) {
	memset(h->count, 0, sizeof h->count);
	for (int sym = 0; sym < n; ++sym) h->count[length[sym]]++;
	if (h->count[0] == n) return 0;
	int left = 1;
	for (int len = 1; len <= MAXBITS; ++len) {
		left <<= 1;
		left -= h->count[len];
		if (left < 0) return left;
	}
	short offs[MAXBITS + 1];
	offs[1] = 0;
	for (int len = 1; len < MAXBITS; ++len) offs[len + 1] = (short)(offs[len] + h->count[len]);
	for (int sym = 0; sym < n; ++sym)
		if (length[sym]) h->symbol[offs[length[sym]]++] = (short)sym;
	return left;
}

static const short lbase[29] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
                                 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258 };
static const short lext[29] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0 };
static const short dbase[30] = { 1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513,
                                 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577 };
static const short dext[30] = { 0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13 };

/* A copy of len bytes from dist back; false once out is full. */
static int copy_back(Inf *s, int len, int dist) {
	if ((size_t)dist > s->got) return -11;
	while (len--) {
		size_t i = s->got - (size_t)dist;
		if (!put(s, s->out[s->emit ? i % INFLATE_WINDOW : i])) return 1;
	}
	return 0;
}

static int codes(Inf *s, const Huff *lencode, const Huff *distcode) {
	for (;;) {
		int sym = decode(s, lencode);
		if (s->bad) return 2;
		if (sym < 0) return sym;
		if (sym == 256) return 0;
		if (sym < 256) {
			if (!put(s, (uint8_t)sym)) return 0;
			continue;
		}
		sym -= 257;
		if (sym >= 29) return -10;
		int len = lbase[sym] + bits(s, lext[sym]);
		int dsym = decode(s, distcode);
		if (s->bad) return 2;
		if (dsym < 0 || dsym >= 30) return -10;
		int dist = dbase[dsym] + bits(s, dext[dsym]);
		if (s->bad) return 2;
		int err = copy_back(s, len, dist);
		if (err) return err > 0 ? 0 : err;
	}
}

static int fixed(Inf *s) {
	if (!s->fixed_built) {
		short lengths[FIXLCODES];
		int sym = 0;
		for (; sym < 144; ++sym) lengths[sym] = 8;
		for (; sym < 256; ++sym) lengths[sym] = 9;
		for (; sym < 280; ++sym) lengths[sym] = 7;
		for (; sym < FIXLCODES; ++sym) lengths[sym] = 8;
		construct(&s->fixed_len, lengths, FIXLCODES);
		for (sym = 0; sym < MAXDCODES; ++sym) lengths[sym] = 5;
		construct(&s->fixed_dist, lengths, MAXDCODES);
		s->fixed_built = true;
	}
	return codes(s, &s->fixed_len, &s->fixed_dist);
}

/* A dynamic block's code lengths, literal/length and distance together. */
static int code_lengths(Inf *s, short *lengths, int nlen, int ndist, int ncode) {
	static const short order[19] = { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 };
	int index = 0;
	for (; index < ncode; ++index) lengths[order[index]] = (short)bits(s, 3);
	for (; index < 19; ++index) lengths[order[index]] = 0;
	Huff lencode;
	if (s->bad) return 2;
	if (construct(&lencode, lengths, 19) != 0) return -4;
	index = 0;
	while (index < nlen + ndist) {
		int symbol = decode(s, &lencode);
		if (s->bad) return 2;
		if (symbol < 0) return symbol;
		if (symbol < 16) {
			lengths[index++] = (short)symbol;
			continue;
		}
		short len = 0;
		if (symbol == 16) {
			if (index == 0) return -5;
			len = lengths[index - 1];
			symbol = 3 + bits(s, 2);
		} else if (symbol == 17) symbol = 3 + bits(s, 3);
		else symbol = 11 + bits(s, 7);
		if (index + symbol > nlen + ndist) return -6;
		while (symbol--) lengths[index++] = len;
	}
	return 0;
}

static int dynamic(Inf *s) {
	int nlen = bits(s, 5) + 257, ndist = bits(s, 5) + 1, ncode = bits(s, 4) + 4;
	if (s->bad) return 2;
	if (nlen > MAXLCODES || ndist > MAXDCODES) return -3;
	short lengths[MAXLCODES + MAXDCODES] = { 0 };
	int err = code_lengths(s, lengths, nlen, ndist, ncode);
	if (err) return err;
	if (lengths[256] == 0) return -9;
	Huff lencode, distcode;
	err = construct(&lencode, lengths, nlen);
	if (err && (err < 0 || nlen != lencode.count[0] + lencode.count[1])) return -7;
	err = construct(&distcode, lengths + nlen, ndist);
	if (err && (err < 0 || ndist != distcode.count[0] + distcode.count[1])) return -8;
	return codes(s, &lencode, &distcode);
}

static bool unpack(InflateRead read, void *ctx, uint8_t *out, size_t n_out, size_t *got, InflateWrite emit, void *to) {
	/* (its buffer and tables off the stack of the systems with little, and
	 * its own: a ROM may be read on two threads at once, rom_share.h) */
	Inf *s = calloc(1, sizeof *s);
	if (!s) return false;
	s->read = read;
	s->ctx = ctx;
	s->out = out;
	s->emit = emit;
	s->to = to;
	s->n_out = n_out;
	s->full = n_out == 0;
	int err = 0, last = 0;
	while (!s->full && !last && !err) {
		last = bits(s, 1);
		int type = bits(s, 2);
		if (s->bad) err = 2;
		else if (type == 0) err = stored(s);
		else if (type == 1) err = fixed(s);
		else if (type == 2) err = dynamic(s);
		else err = -1;
	}
	if (got) *got = s->got;
	bool ok = s->full || (!err && !s->bad);
	free(s);
	return ok;
}

bool inflate_stream(InflateRead read, void *ctx, uint8_t *out, size_t n_out, size_t *got) {
	return unpack(read, ctx, out, n_out, got, NULL, NULL);
}

bool inflate_chunks(InflateRead read, void *ctx, uint8_t *window, size_t n_out, InflateWrite emit, void *to) {
	size_t got;
	return emit && unpack(read, ctx, window, n_out, &got, emit, to) && got == n_out;
}

typedef struct {
	const uint8_t *in;
	size_t left;
} Mem;

static size_t mem_read(void *ctx, uint8_t *buf, size_t n) {
	Mem *m = ctx;
	if (n > m->left) n = m->left;
	if (!n) return 0;
	memcpy(buf, m->in, n);
	m->in += n;
	m->left -= n;
	return n;
}

bool inflate_raw(const uint8_t *in, size_t n_in, uint8_t *out, size_t n_out, size_t *got) {
	Mem m = { in, n_in };
	return inflate_stream(mem_read, &m, out, n_out, got);
}
