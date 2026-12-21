/* What the cash can buy. Keep the same seed's receipts and stock together
 * across rebuilds. These limits describe purchasing power, so re-centring
 * the first-cycle tables cannot hide a new windfall. */
#include "economy_report.h"

#include <stdlib.h>

#include "bn6.h"
#include "economy.h"
#include "net.h"
#include "pacing.h"
#include "run.h"

enum { CYCLES = 6, HP_LIMIT = (BN6_HP_MEMORY_LIMIT - 100) / 20 };

typedef struct {
	double field, battles, guardian, jobs, stock, spent, wallet;
	double act[PACING_ACTS];
	int visits, answers, max_job, missing;
	int share[ECON_RUNS_MAX];
} Cycle;

typedef struct {
	int fragments, memories, wallet;
	int cash, capped_cash;
} Shopper;

/* On the middle layer, after exploring, buy the dealer's answer first,
 * one HPMemory if it still helps, then the priciest other chip if it fits.
 * Savings cross the Nest. A request can only pay after the guardian. */
static void spend(Shopper *s, Cycle *c, EconLayer v) {
	++c->visits;
	if (!v.answer) ++c->missing;
	else if (s->wallet >= v.answer) {
		s->wallet -= v.answer;
		++c->answers;
	}
	if (s->memories < HP_LIMIT && v.memory && s->wallet >= v.memory) {
		s->wallet -= v.memory;
		++s->memories;
	}
	if (s->wallet >= v.extra) s->wallet -= v.extra;
}

static void play_cycle(Shopper *s, Cycle *c, int cycle, int r) {
	int start = s->wallet, earned = 0, stock = 0;
	for (int i = 1; i <= CYCLE_LAYERS; ++i) {
		int d = cycle * CYCLE_LAYERS + i;
		EconLayer v = economy_layer(d, &s->fragments);
		if (!layer_in_act(d)) {
			s->cash = v.cash;
			s->capped_cash = v.capped_cash;
		}
		c->field += v.field;
		c->battles += v.battles;
		c->guardian += v.guardian;
		s->memories += v.memories;
		int job = is_boss_depth(d) ? (s->memories >= HP_LIMIT ? s->capped_cash : s->cash) : 0;
		if (s->capped_cash > c->max_job) c->max_job = s->capped_cash;
		c->jobs += job;
		int income = v.field + v.battles + v.guardian + job;
		s->wallet += income;
		earned += income;
		stock += v.stock;
		c->act[pacing_act(d)] += income;
		if (layer_in_act(d) == 1) spend(s, c, v);
	}
	c->stock += stock;
	c->spent += start + earned - s->wallet;
	c->wallet += s->wallet;
	c->share[r] = stock ? (int)(1000.0 * earned / stock + 0.5) : 1000;
}

static int compare_share(const void *a, const void *b) {
	int x = *(const int *)a, y = *(const int *)b;
	return (x > y) - (x < y);
}

static int cycle_row(FILE *out, Cycle *c, int cycle, int threat, int n) {
	int first = cycle * CYCLE_LAYERS + 1;
	int price = econ_tier_price(ECON_GOOD_TIER, first);
	qsort(c->share, (size_t)n, sizeof *c->share, compare_share);
	double median = c->share[n / 2] / 10.0, high = c->share[9 * n / 10] / 10.0;
	double answers = 100.0 * c->answers / c->visits;
	int peak = 0;
	for (int a = 1; a < PACING_ACTS; ++a) if (c->act[a] > c->act[peak]) peak = a;
	int retail = econ_retail(price / 100, threat) * 100;
	double buys = c->act[peak] / n / retail;
	double reserve = c->wallet / n / retail;
	fprintf(out, "%3d %3d-%-3d %6.0f %6.0f %6.0f %6.0f %6d %7.0f %5.1f %5.1f %7.0f %7.0f %5.1f %4d %5.2f %5.2f",
		threat, first, first + CYCLE_LAYERS - 1, c->field / n, c->battles / n, c->guardian / n, c->jobs / n, c->max_job,
		c->stock / n, median, high, c->spent / n, c->wallet / n, answers, first + peak * 3, buys, reserve);
	const char *failed[] = {
		c->missing ? "missing answer" : NULL,
		answers < (threat >= 6 ? 50 : 70) ? "answer affordability" : NULL,
		c->max_job > price / 2 ? "job" : NULL,
		buys > 4.5 ? "peak act" : NULL,
		reserve > 8 ? "savings" : NULL,
		median > 45 || (!threat && median < 15) ? "p50" : NULL,
		high > 55 ? "p90" : NULL,
	};
	int flags = 0;
	for (size_t i = 0; i < sizeof failed / sizeof *failed; ++i)
		if (failed[i]) { fprintf(out, " !%s", failed[i]); ++flags; }
	fputc('\n', out);
	return flags;
}

int economy_spending(FILE *out, int runs) {
	static const int threats[] = { 0, 3, 6 };
	fprintf(out, "\nEndless spending, %d runs per threat. Open all data. Take at most one cash job per act, the highest payable,\n"
		"settled on return. Start at 100 HP, keep free memories, no DarkChips. Buy the middle dealer's answer, HPMemory\n"
		"below the cap and the dearest other chip in order if affordable. Wallet carries. Battles include field gems.\n"
		"Per cycle means except max job (including cap swaps), p50/p90 of income as %% of all chip stock per seed,\n"
		"answer %% bought, richest act's first layer, its mean income and the ending reserve in tier-2 chips.\n"
		"! if an answer is missing, job > 0.5 base chips, act > 4.5 chips, reserve > 8 chips, p50 > 45%%, p90 > 55%%\n"
		"or (threat 0) p50 < 15%% or answers < 70%% (50%% at threat 6).\n"
		"thr  layers   data battle  guard   jobs    max   stock   p50   p90   spent  wallet   ans peak chips saved\n", runs);
	Cycle *cycles = calloc(CYCLES, sizeof *cycles);
	if (!cycles) return 1;
	int flagged = 0;
	for (unsigned t = 0; t < sizeof threats / sizeof *threats; ++t) {
		for (int r = 0; r < runs; ++r) {
			economy_start_run(r, threats[t]);
			Shopper s = { 0 };
			for (int k = 0; k < CYCLES; ++k) play_cycle(&s, &cycles[k], k, r);
		}
		for (int k = 0; k < CYCLES; ++k) {
			flagged += cycle_row(out, &cycles[k], k, threats[t], runs);
			cycles[k] = (Cycle){ 0 };
		}
	}
	free(cycles);
	return flagged;
}
