/* ChargeMan's words on his train (train_words.h). The guardians are the
 * Nest's copies. This is the man himself, down here to fetch the Mr. Progs
 * the copied net has stranded, and he drives as he fights: at full steam,
 * with a "Choo,choo!!" for everything. */
#include "train_words.h"

#include <stdio.h>

#include "cross_tricks.h"
#include "guardians.h"
#include "pacing.h"
#include "run.h"
#include "script_kit.h"

void train_talk(TrainTalk *w) {
	*w = (TrainTalk){ .face = guardian_face(TRAIN_DRIVER), .keys = pacing_loop(run.depth) == 0, .cross = cross_trick(TRICK_TRAIN) != NULL,
		.copy = run_layer_guardian() == TRAIN_DRIVER && guardian_known(TRAIN_DRIVER) };
}

int ta_train_stop(TextArchive *t, const TrainTalk *w) {
	char s[300];
	snprintf(s, sizeof s, "%s|%s|Step on the pad! You drive,I'll pull!",
		w->cross ? "Choo,choo!! Hey,you've got my Cross!" : w->keys ? "Choo,choo!! Rescue train,all aboard!" : "Choo,choo!! Back for another run?",
		w->copy ? "Some fake me's at my last stop! He can't even whistle!" : "Mr.Progs are stranded all down this line!");
	return ta_talk(t, s, w->face);
}

static void before(TextArchive *t, const TrainTalk *w) {
	char s[400];
	snprintf(s, sizeof s, "%s|%s%s|Full steam ahead!!",
		w->cross ? "Hey,that's my Cross! You'll charge in half the time!" : "Choo,choo!! Rescue line!",
		w->keys ? "Stranded Mr.Progs ahead! Pick up every one!|UP and DOWN change tracks!|Hold A,then let go! Ram that last wall!" :
			w->walls > 1 ? "Two walls today! Ram 'em both!" : "Pick up every one!",
		w->copy ? "|That fake me's down the line? Flatten him!" : "");
	ta_talk(t, s, w->face);
}

static void arrived(TextArchive *t, const TrainTalk *w, int green) {
	static const char *const says[BN6_TRAIN_FACES] = {
		"We're here! ...One of them still likes me!",
		"We've arrived! Two grumps on board!",
		"We've arrived! Just one grump!",
		"Right on time! Nobody's angry! Choo,chooo!!",
	};
	char got[40];
	bool first = true;
	ta_script(t);
	ta_pages(t, says[green - 1], w->face, &first);
	ta_pages(t, "They passed my cap around for you!", w->face, &first);
	ta_give_zenny(t, w->pay[green - 1]);
	snprintf(got, sizeof got, "%d Zenny", w->pay[green - 1]);
	ta_got(t, got, &first);
	ta_end(t);
}

void ta_train(TextArchive *t, const TrainTalk *w) {
	for (int i = 0; i < TRAIN_PAYS; ++i) {
		if (i == BN6_TRAIN_BEFORE) before(t, w);
		else if (i == BN6_TRAIN_GIVEN_UP) ta_talk(t, "Four complaints!? End of the line! You're walking!|@M Sorry,ChargeMan...|@L It wasn't THAT bumpy!", w->face);
		else { ta_script(t); ta_end(t); }
	}
	for (int green = 1; green <= BN6_TRAIN_FACES; ++green) arrived(t, w, green);
}
