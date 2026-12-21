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
		.question = "This way home...|@A Glide! You've passed me twice!"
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
		.call = "Hey,Lan! Your dad wants a lesson!"
		        "|@D It's for the night crew,Mick."
		        "|@D You let that kid figure it out himself."
		        "|@D Could you two teach my rookies?"
		        "|@K OK!|@L Hey,your hand's shaking!|@K It's excited!!",
		.question = "@P I GOT IT!!|@K I taught him that!"
		            "|@P WHY DID IT WORK?|@K Uh..."
		            "|Dr.Hikari put us in charge of the night class."
		            "|Mick practiced everything but that part!",
		.option = { "I'll be the virus", "Ask the rookie" },
		.reply = {
			"@M Grrr!|@P NOW!|@M Whoa!!|@K See? He waited till you moved!"
			"|@M I didn't move!|Your knees did!",
			"@K OK,why DID it work?|@P I WAITED TILL IT MOVED!"
			"|@K That's what I was gonna say!|@P THEN WHY DID YOU ASK?"
		},
		.reunion = {
			"@P GRRR!!|@M Hey! That was my part!"
			"|He wanted to teach the new guys.|@K They're getting good!"
			"|@L So what do YOU do?|@K ...I play the other virus.",
			"@M What's Mick doing?|He's had his hand up a whole minute."
			"|@P YES,MICK?|@K What if it DOESN'T move?"
			"|@P ...|@K Take your time.|@L Mick!?"
		},
		.cafe = {
			"@K Grrr!|@M Grrr!!|@K You win."
			"|@L What was THAT!?|They're picking the next teacher!",
			"He learned something in class today!|@M Mick?"
			"|@K Yeah!|@M What?|@K Hang on. I'm giving you time to guess."
		},
		.later = {
			"@P GRRR!!|@K GRRR!!|@M Grrr!"
			"|...Who's supposed to delete you guys?",
			"@P ANY QUESTIONS?|@K Me! Me!!|@M Just one?"
			"|He brought a list."
		},
	},
	[FRIEND_TAB] = {
		.call = "Lan! Dr.Hikari's calling about an order!"
		        "|@D The last rest stop quit ordering supplies."
		        "|They must be swamped!|@L Huh? How do you know?"
		        "|I forget to order when I'm busy,too."
		        "|@D That's why I called you,Tab. Will you two check?",
		.question = "Welcome! Can I take your...|@M Since when do you work here?"
		            "|Since the clerk went out on a delivery."
		            "|@T Dr.Hikari sent us to check on him.|@P HIS COFFEE'S COLD AGAIN!"
		            "|@M Again!?|Can you give me a hand?",
		.option = { "I'll take orders", "I'll take his cup" },
		.reply = {
			"@M Next,please!|@P ONE HOT COFFEE!|@M For the clerk?"
			"|@P FOR YOU!|I'll go get him!",
			"@M Hey,there he is!|@P WAIT! A FRESH CUP!"
			"|@T Tell him to take his time!|@M He sat down!"
		},
		.reunion = {
			"Welcome back!|@P TWO HOT COFFEES!|@M The clerk's back?"
			"|Yep! He hired that regular!|@P ONE FOR EACH OF US!"
			"|@T Wait! Who's taking orders?|@M ...Me again!?",
			"@P HE'S ON HIS BREAK!|@M The clerk?"
			"|@P AND THE OTHER CLERK!|@M Who's the other..."
			"|Me!|@T I put breaks on the schedule.|@M Even yours,Tab?"
			"|@T ...Pass me that pencil."
		},
		.cafe = {
			"@M Welcome! Can I take your...|...place?"
			"|@M Hey! It's my day off!|Mine,too! Let's play!",
			"@T Ow!|@M Tab!?|@T My coffee's HOT!"
			"|First time he's ever finished one on his break!"
		},
		.later = {
			"@P TWO COFFEES!|@M Where's mine?|@P THREE COFFEES!"
			"|@M Uh-oh...|Yep! You're hired!",
			"@T I've got a new sign!|@M Back in five minutes?"
			"|Nope!|@P BACK WHEN THE COFFEE'S GONE!"
		},
	},
};
