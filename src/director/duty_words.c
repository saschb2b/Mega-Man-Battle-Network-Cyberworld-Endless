/* Dr. Hikari calls while Lan is with the operator. The two replies
 * belong to MegaMan. Everyone else can get on with the job without him.
 * docs/game/last-one-back.md */
#include "friend_words.h"

const FriendDuty friend_duty[FRIEND_COUNT] = {
	[FRIEND_ROLL] = {
		.call = "Oh! It's your dad!|@D Someone keeps calling for help."
		        "|@D They hang up before we can answer.|...I'll wait."
		        "|@D That's why I called,Mayl.|@D Could you and Roll take tonight's calls?"
		        "|Sure!|@R I'll stay on the line!",
		.question = "Shh...|@M Roll? Where's Mayl?|@Y Right here!"
		            "|@Y It's that call Dr.Hikari told us about."
		            "|I hummed a little. He didn't hang up!"
		            "|@N ...|MegaMan,what should we try?",
		.option = { "I'll tell a story", "Hum it again" },
		.reply = {
			"@M One morning,Lan got up early...|@N ...Ha!|@L Hey!!"
			"|@N What happened next?|@Y He talked!",
			"Hmm,hmm,hmmm...|@N ...Hmm.|@M He knows it!"
			"|@N Can I sing the next part?|I'll sing with you!"
		},
		.reunion = {
			"@N Did he get to school on time?|@M That voice!"
			"|He called us every night till we found him."
			"|@Y You owe him an ending!|@L I made it!|@M It was Sunday.",
			"@N Any requests?|@M Is that our caller!?|He sang us all the way here!"
			"|@Y Now he answers with me.|@N Hmm,hmm,hmmm...|@M ...Hmm!"
		},
		.cafe = {
			"He's got a story for YOU!|@M Let's hear it!"
			"|One morning,MegaMan slept late...|@M Hey!|@L Ha!!",
			"You're on the request list!|@M I didn't request anything."
			"|Somebody requested YOU.|@M ...Hmm,hmm,hmmm?"
		},
		.later = {
			"Hold on,MegaMan! He's telling the Sunday story!"
			"|@M What's Lan doing now?|Going to school on Saturday!",
			"@N Hmm,hmm...|Shh! He got another caller!"
			"|@M ...|@N ...Hmm!|@M They got it!"
		},
	},
	[FRIEND_GLIDE] = {
		.call = "Just a minute,Lan. Dr.Hikari?"
		        "|@D Our directions led three Navis in circles."
		        "|@D Yai,you caught a mistake in my map once."
		        "|Twice!|@D Would you and Glide check the way home?"
		        "|@I I'll bring both maps.",
		.question = "This way home...|@A Glide! That sign again!?"
		            "|@M You're checking Dad's signs?|Precisely."
		            "|From here,both arrows say HOME.|@A Let's try the other way!",
		.option = { "I'll take notes", "I'll go first" },
		.reply = {
			"Thank you. I get nervous with an audience."
			"|@A We'll look away!|...Miss Yai?|@A What?|Your mirror.",
			"@M This one!|@A That's where you came in!"
			"|@M Huh!?|I did that,too.|@M You did!?|...Twice."
		},
		.reunion = {
			"Miss Yai,I got lost!|@A Good! Where!?"
			"|By the tall sign. It hid the short one."
			"|@A There! Right in MegaMan's notes!"
			"|@M That's my drawing of Glide...|@A I know!",
			"I stood where you took that turn."
			"|@M Did you see the other arrow?|No. So we put it down here."
			"|@A We tried it on ten Navis!|@M How many came back?"
			"|None!|@M ...Oh! They made it home!"
		},
		.cafe = {
			"Miss Yai put my name on the map.|@M You earned it!"
			"|And your drawing.|@M She printed THAT!?",
			"@A Glide! Another one came back!|@M Oh,no!"
			"|He wanted my autograph.|@A I told you to sign those maps!"
		},
		.later = {
			"I've found another mistake.|@M On your new map?"
			"|Your drawing. My arms are longer.",
			"@A Now he's testing the signs backwards!"
			"|@M Is it working?|Would you mind telling me where I am?"
		},
	},
	[FRIEND_MICK] = {
		.call = "Lan! It's your dad! ...I didn't do anything!"
		        "|@D Mick,some of the lost Navis hide from us."
		        "|Well,yeah! You yell their names!"
		        "|@D What would you do?"
		        "|...Sit down close by. Look the other way."
		        "|@D That's why I'm asking you."
		        "|@L Go find them,Mick!|I'm NOT gonna look! Weren't you listening!?",
		.question = "Don't look. There's somebody behind me."
		            "|@N N-No,there isn't!"
		            "|@M Who's that?|He's lost. Dr.Hikari asked us to find the shy ones."
		            "|@K Don't stare at him! He'll run!|@N ...I'm a wall.",
		.option = { "I'll look away", "I'll hide,too" },
		.reply = {
			"@M OK. I'm not looking!|@N ...|@N ...Are you still there?"
			"|@M Yep!|@N ...OK. Here I come.",
			"@M Is there room back here?|@N ...Scoot over."
			"|@M Who are we hiding from?|@N You.|@M ...Huh!?|@K Ha! Hahaha!"
		},
		.reunion = {
			"@N Shh! Nobody look!|@M What's going on?"
			"|He found three more. He's better at it than me."
			"|@K My neck hurts!|@N ...They're coming out!",
			"@M Where's your shy friend?|...I can't tell you."
			"|@N BOO!!|@M Waaaah!!|@N He jumped! MegaMan jumped!"
			"|@K He got me four times today!"
		},
		.cafe = {
			"@M Why's everybody looking at the wall?|Somebody's under the table."
			"|@M Who!?|@N N-Nobody!|...He'll come out when he's hungry.",
			"@N Ninety-nine... one hundred!|Shh! Act normal."
			"|@M You're hiding? In the middle of the cafe?"
			"|@N Found you,MegaMan!|@M I'm not even playing!"
		},
		.later = {
			"@N Shh! We're not looking!|@M At who?"
			"|@N How should I know? We're not looking!",
			"@M ...Anybody here?|@N No!|@K No!!|...No."
		},
	},
	[FRIEND_TAB] = {
		.call = "Dr.Hikari! Are you calling to order?"
		        "|@D Some lost Navis are too tired to walk home."
		        "|@D Tab,what if a customer can't come to you?"
		        "|We deliver!|@D ...|...Oh! We DELIVER!!"
		        "|@L Is there cake?|It's not for YOU,Lan!",
		.question = "One lamp... One blanket...|@P IT FITS!"
		            "|@M Who's that pack for?"
		            "|A Navi way down there. She can't take another step."
		            "|@N ...I'm fine. Really."
		            "|@T She's NOT fine. There's room for one more thing!",
		.option = { "Pack some cake", "Write her a note" },
		.reply = {
			"@M Cake! Lan can't walk past it either!|@L Hey!|@P DOWN IT GOES!"
			"|@N ...Is that CAKE!?|She's up! She's walking!",
			"@M One step at a time! From MegaMan.|@P IT DOESN'T WEIGH A THING!"
			"|@N ...|@N ...One.|@N ...Two.|@T She's walking!"
		},
		.reunion = {
			"@N Is this where the cake comes from?|@M You made it back!"
			"|She ran the last two floors!|@T We only sent one slice!"
			"|@N It was a REALLY good slice!",
			"@N One step at a time!|@M Hey! That's my note!"
			"|She signed it and sent it back down!"
			"|@T Now everybody signs it.|@N We need more paper!"
		},
		.cafe = {
			"@M Who ordered twelve cakes!?|They're for the packs!"
			"|@L All twelve...?|@T ...Eleven. I can hear your stomach,Lan.",
			"@M Can I see that note?|Sure! Hold this end."
			"|@M ...Where's the other end?|Still coming up!"
		},
		.later = {
			"@M Does every pack get cake?|Two slices!|@M Two?"
			"|Somebody always finds somebody to share with.",
			"@N Did you sign the note yet?|@M I WROTE it!"
			"|@N There's room at the bottom!"
		},
	},
};
