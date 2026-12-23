/* call_words.h. Nobody says what is going on here either: his father
 * stops for a moment, and then he is kind. */
#include "call_words.h"

const char *call_thanks_words(bool gift) {
	return gift ? "@L Thanks for the Mr.Prog,Dad!|@D+ The Archiver? Sure!|@L No,the one with the GIFT! On layer 1!|@D? ......|@D+ ...You're welcome."
		: "@L Thanks for the Mr.Prog,Dad!|@D+ The Archiver? Sure!|@L No,the one who patched us up!|@D? ......|@D+ ...You're welcome.";
}
