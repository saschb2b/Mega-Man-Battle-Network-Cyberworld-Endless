/* What Tab has on his counter, and the carton each of them comes in. Our
 * own pictures. A letter is a colour, a dot is nothing. */
#include "duty_tab.h"

static const char key[] = "#odyrpmwsebcglknt";
static const uint32_t ink[] = {
	0x00314A, 0xF7AD21, 0xCE6B18, 0xFFE65A, 0xA5314A, 0xE75A6B, 0xFFB0BE, 0xFFFFFF, 0xA5BDD6, 0x638494,
	0x108CEF, 0x6BDEFF, 0x08BD73, 0x4AE773, 0x007B4A, 0x845231, 0xDEAD6B
};
enum { DARK = 0x00314A, TAPE = 0xDE2939, INKS = sizeof ink / sizeof *ink };

static const char *const rice[] = {
	".....###.....", "....#www#....", "...#wwwww#...", "..#wwwwwww#..", "..#wwwwwww#..", ".#wwwwwwwww#.", ".#www###www#.", "#wwww###wwww#",
	"#wwww###wwws#", "#swww###wwss#", ".#ss#####ss#.", "..#########.."
};
static const char *const yarn[] = {
	"....#####....", "...#ppppp#...", "..#ppppppr#..", ".#mmmmprrpp#.", "#pmpmprppprp#", "#ppmmrmmrrpp#", "#pprrmmrmmmp#", ".#rppprmmmpm#",
	".#pprrppmpm#.", "..#rpppppm#..", "...#ppppp#p..", "....#####..pp"
};
static const char *const comic[] = {
	".##########..", "#oyyyyyyyyy#.", "#oypppppppyw#", "#oypppppppyw#", "#oyyyyyyyyyw#", "#oybbbbyrryw#", "#oybccbyyyyw#", "#oybccbyrryw#",
	"#oybbbbyyyyw#", "#oyyyyyyyyyw#", "#oyoooooooyw#", "#oyyyyyyyyyw#", ".###########."
};
static const char *const compass[] = {
	"....#####....", "..##ooooo##..", ".#oowwwwwoo#.", ".#owwwwwrwo#.", "#owwwwwrrwwo#", "#owwwwwrrwwo#", "#owwww#rwwwo#", "#owwbb#wwwwo#",
	"#owwbbwwwwwo#", ".#owbwwwwwo#.", ".#oowwwwwdd#.", "..##ooodd##..", "....#####...."
};
static const char *const fish[] = {
	"..#########..", "..#wwwwwww#..", "...#######...", "..#ccccccc#..", ".#wwccccccb#.", "#wwcccccccbb#", "#wccdcoooccb#", "#wcdcoooo#cb#",
	"#wccdooooocb#", "#cccccoooccb#", ".#cccccccbb#.", "..#ytytyty#..", "...#######..."
};
static const char *const tea[] = {
	"..#####..", ".#wwwss#.", ".#wssse#.", ".#wssse#.", "#########", "#llgggkk#", "#llgggkk#", "#lggggkk#", "#wwwwwss#", "#wrprpws#", "#wrrrrrs#",
	"#wwrrrws#", "#wwwrwws#", "#wwwwwss#", "#lggggkk#", "#llgggkk#", "#llgggkk#", "#lggggkk#", "#lggggkk#", "#gggggkk#", "#sssssee#", ".#######."
};
static const char *const lamp[] = {
	"....###....", "...#...#...", "..#.....#..", "..#.....#..", "...#####...", "..#swwse#..", ".#sswssse#.", "###########", "#yyyywyyyo#",
	"#yyywwwyyo#", "#yywwwwwyo#", "#yywwpwwyo#", "#yywwppwyo#", "#yywopowyo#", "#yyyoooyoo#", "#oyyoooyod#", "#ooyyyyood#", "###########",
	".#sswssse#.", "#sswwsssee#", "#sssssseee#", "###########"
};
static const char *const flower[] = {
	"....##.##....", "...#yy#yy#...", "..#yyy#yyy#..", ".##yyyoyyy##.", "#yyyonnnoyyy#", "#yyonntnnoyy#", ".##nntnntn##.", "#yyonntnnoyy#",
	"#yyyonnnoyyy#", ".##yyyoyyy##.", "..#yyy#yyy#..", "...#yy#yy#...", "....##l##....", ".....#g#.###.", ".###.#g##llg#", "#lgg##g#lggk#",
	"#gglg#g#ggk#.", ".##gglgkgk#..", "...##kgk##...", ".###########.", ".#tttttttdn#.", ".###########.", "..#oooooodn#.", "..#wwwwwwws#.",
	"..#oooooodn#.", "...#oooodn#..", "...#oooodn#..", "....######..."
};
static const char *const cake[] = {
	"..............##..........", ".............#pp#.........", ".............#rp#.........", "............##wwww##......",
	"........####wwwwwwwww##...", "....####wwwwwwwwwwwwwww##.", ".###wwwwwwwwwwwwwwwwwwwws#", "#wwwwwwwwwwwwwwwwwwwwwwws#",
	"#wywwyywwwyywwwyywwwywwys#", "#yyyyyyyyyyyyyyyyyyyyyyyo#", "#pppppppppppppppppppppppr#", "#yyyyyyyyyyyyyyyyyyyyyyyo#",
	"##########################"
};
static const char *const ice[] = {
	"...##############...........", "..#wwwwwwwwwwwwww#..........", ".#mmmmmmmmcccccccc#.........", "#cmmmmmmmmccccccccc#........",
	"#mmmwwwwwwwwwwwcccb########.", "#mmmmmmmmmccccccccb#ttttttt#", "#mmmmmmmmmccccccccb#ttttttt#", "#mmmmmmmmmccccccccb#nnnnnnn#",
	"#mmmwwwwwwwwwwwcccb########.", "#cmmmmmmmmccccccccc#........", ".#ppppppppbbbbbbbb#.........", "..ppppppppbbbbbbb#..........",
	"...##############..........."
};
static const char *const radio[] = {
	".....###############......", "....#eeeeeeeeeeeeeee#.....", ".####e#############e#####.", "#llllllllllllllllllllllll#",
	"#gggggggggggggggggggggggk#", "#gggg###ggyyyyyygg###gggk#", "#ggg#sss#gyyyyyyg#sss#ggk#", "#gg#ss#ss#yyyyyy#ss#ss#gk#",
	"#gg#sssss#gggggg#sssss#gk#", "#ggg#sss#gwwgppgg#sss#ggk#", "#gggg###gggggggggg###gggk#", "#kkkkkkkkkkkkkkkkkkkkkkkk#",
	".########################."
};
static const char *const camera[] = {
	"....######..................", "...#ssssss#.................", ".##########################.", "#swwwwwwwww###s###wwwwwwwws#",
	"#sssssssss#sss#sss#s#####ss#", "#sssssssss#s#wb##s#s#yyy#ss#", "#eemmmmeee#swbbb#s#e#####ee#", "#eeppppee#s#bbbbb#s#eeeeeee#",
	"#eeppppeee#s#bbb#s#eeeeeeee#", "#eeppppeee#s##b##s#eeeeeeee#", "#eeeeeeeee#sss#sss#eeeeeeee#", "#eeeeeeeeek###s###keeeeeeee#",
	".##########################."
};
static const char *const slippers[] = {
	"...#....#........#....#....", "..#m#..#m#......#m#..#m#...", "..#m#..#m#......#m#..#m#...", "..#m#..#m#......#m#..#m#...",
	"..#m####m##.....#m####m##..", ".#wwwwwwwww#...#wwwwwwwww#.", "#wwwwwwwwwww#.#wwwwwwwwwww#", "#wwwwwwwwwww#.#wwwwwwwwwww#",
	"#ww#wwwww#ww#.#ww#wwwww#ww#", "#wwwwpppwwww#.#wwwwpppwwww#", "#wmwwwpwwwmw#.#wmwwwpwwwmw#", "#wwwwwwwwwww#.#wwwwwwwwwww#",
	".#sssssssss#...#sssssssss#.", "..#########.....#########.."
};
static const char *const umbrella[] = {
	"......................##.........###..", ".........#############yy##......#nnn#.", "........#bbbbbbbbbbbbbyybb#.....#nntn#",
	"......##bbbbccccccccccyyccb#....###nn#", ".###.#bbbbbbbbbcccccccyyccc#####nntnn#", "#sss#bbbcccccccbbbbbbbyybbbsssssntnnn#",
	".##bbwwwwwwwwwwwwwwwwwyywwwsssssnnn##.", "...##bbbbbbbbbbbbbbbbbyybbb########...", ".....##bbbbbbbbbbbbbbbyybbb#..........",
	".......##bbbbbbbbbbbbbyybb#...........", ".........#################............"
};
static const char *const chair[] = {
	".###...................", "#ntn######.............", "#ntyyyyyyy#............", "#nnooooooo#............", "#nnodddddo#............",
	"#nnodddddo#............", "#ntooooooo#............", "#ntodddddo#............", "#ntodddddo#............", "#ntooooooo#............",
	"#ntooooooo#............", "#ntn######.............", "#ntn##################.", "#nyyyyyyyyyyyyyyyyyyyy#", "#noooooooooooooooooooo#",
	"#ndddddddddddddddddddd#", "#ntn###############ntn#", "#ntn#.............#ntn#", "#ntn###############ntn#", "#ntntttttttttttttttntn#",
	"#ntnnnnnnnnnnnnnnnnntn#", "#ntn###############ntn#", "#ntn#.............#ntn#", ".###...............###."
};
static const char *const teddy[] = {
	"...####....#...........", "..#pppp####p##.........", "..#pmmmmmmmmpp#........", ".#pmmmmmmmmmmp#........", ".#mmmmmmmmmmmm#........",
	".#mmmmmmmmmmmm#........", ".#mmmm#mmmm#mm#........", ".#mmmm#mmmm#mm#........", ".#mmmmmmrrrmmm#........", ".#mmmpmmmrmmpm#........",
	"..#mmmmmmmmmm#.........", "..##mmmmmmmm#..........", ".#pppmyydyypp#.........", ".#ppmmyydyyppp#........", "#pppmmmmmmmpppp#.......",
	"#ppmmmmmmmmpppp#.......", "#pppmmmmmmmppp#...###..", "#pppmmmmmmmppp####mmm#.", "#ppppmmmmmpppppppmmmmm#", ".#ppppmmmppppppppmmrmm#",
	".#pppppppppppppppmmrmm#", "..##pppppppppppppmmmmm#", "....##ppp#########mmm#.", "......###.........###.."
};
static const char *const blanket[] = {
	".####################...", "#ccccwwccccwwccccwwcc##.", "#bbbbwwbbbbwwbbbbwwbbcc#", "#ccccwwccccwwccccwwcccc#", "#bbbbwwbbbbwwbbbbwwbbcc#",
	"#####################cc#", "#ccccwwccccwwccccwwcc##.", "#bbbbwwbbbbwwbbbbwwbbcc#", "#ccccwwccccwwccccwwcccc#", "#bbbbwwbbbbwwbbbbwwbbcc#",
	"#####################cc#", "#ccccwwccccwwccccwwcc##.", "#bbbbwwbbbbwwbbbbwwbbcc#", "#bbbbwwbbbbwwbbbbwwbbcc#", "#ccccwwccccwwccccwwcccc#",
	"#bbbbwwbbbbwwbbbbwwbbcc#", "#bbbbwwbbbbwwbbbbwwbbcc#", ".######################.", ".ws.ws.ws.ws.ws.ws.ws..."
};
static const char *const soup[] = {
	".......#w#.........#w#......", "......#ww#...#w#..#ww#......", "......#w#...#ww#..#w#.......", "......#ww#..#w#...#ww#......",
	".......#w#..#ww#...#w#......", "......#ww#...#w#..#ww#......", "......#w#...#ww#..#w#.......", "............#w#.............",
	"....####################....", "...#yyyyyyyyyyyyyyyyyyyy#...", "..#ooogggooorroooogggoooo#..", "...#ooooowwoooowwooooooo#...",
	"...######################...", "...#pmmppppppppppppprrrp#...", "..##pmmppppppppppppprrrp##..", ".#s#pmmppppppppppppprrrp#s#.",
	"#ss#pmmppppppppppppprrrp#ss#", "#ss#wwwwwwwwwwwwwwwwsssw#ss#", ".#s#wwwwwwwwwwwwwwwwsssw#s#.", "..##pmmppppppppppppprrrp##..",
	"...#pmmppppppppppppprrrp#...", "...#pmmppppppppppppprrrp#...", "...#pmmppppppppppppprrrp#...", "...#pmmppppppppppppprrrp#...",
	"....#prrrrrrrrrrrrrrrrp#....", ".....#prrrrrrrrrrrrrrp#.....", "......################......"
};
static const char *const cooler[] = {
	"........############........", ".......#ssssssssssss#.......", "......#sss########sss#......", "......#ss#ssssssss#ss#......",
	"......#s#s........s#s#......", ".......##s........s##.......", "..########################..", ".#wwwwwwwwwwwwwwwwwwwwwwww#.",
	"#wwwwwwwwwwwwwwwwwwwwwwwwww#", "#wwwwwwwwwwwwwwwwwwwwwwwwww#", "#wssssssssssssssssssssssssw#", ".#sssssssss#yyyy#sssssssss#.",
	"..##########yyyy##########..", "..#cccbbbbb#yyyy#bbbbbbbb#..", ".#bcccbbbbb######bbbbbbbbb#.", ".#bcccbbbbbbbbbbbbbbbbbbbb#.",
	".#bcccbbbbbbbbwbbbbbbbbbbb#.", ".#bcccbbbbbbwbwbwbbbbbbbbb#.", ".#bcccbbbbbbbwwwbbbbbbbbbb#.", ".#bcccbbbbbwwwwwwwbbbbbbbb#.",
	".#bcccbbbbbbbwwwbbbbbbbbbb#.", ".#bcccbbbbbbwbwbwbbbbbbbbb#.", ".#bcccbbbbbbbbwbbbbbbbbbbb#.", ".#beeeeeeeeeeeeeeeeeeeeeeb#.",
	"..#eeeeeeeeeeeeeeeeeeeeee#..", "...######################..."
};
static const char *const present[] = {
	".......####....####......", ".....##yyyy####yyyy##....", "....#yyyyyyooooyyyyyy#...", "....#yyooooooooooooyy#...", "....#yyyooyooooyooyyy#...",
	".#####yyyyyooooyyyyy####.", "#mmmmmmmmmmyyyommmmmmmmm#", "#ppppppppppppppppppppppp#", "#ppppppppppyyyoppppppppp#", "#rrrrrrrrrryyyorrrrrrrrr#",
	".#pppppppppyyyopppppprr#.", ".#pppppppppyyyopppppprr#.", ".#pppppppppyyyopppppprr#.", ".#pppppppppyyyopppppprr#.", ".#pppppppppyyyopppppprr#.",
	".#pppppppppyyyopppppprr#.", ".#pppppppppyyyopppppprr#.", ".#pppppppppyyyopppppprr#.", ".#pppppppppyyyopppppprr#.", ".#pppppppppyyyopppppprr#.",
	".#pppppppppyyyopppppprr#.", ".#pppppppppyyyopppppprr#.", ".#rrrrrrrrryyyorrrrrrrr#.", "..#####################.."
};
static const char *const rope[] = {
	".........................#############rr#....", ".......................##tttttttttttttrrt##..", ".....................##tnytttnytttnyttrrytt#.",
	"....................#tttnytttnytttnyttrrytt#.", "...................#tttttnytttnytttnytrrnytt#", "...................#tttttndtttndtttndtrrndt#.",
	"..................#tttttttndtttndtttndrrtnd#.", "..................#tnnttttttttttttttttrrt##..", "..................#tyynntt############rr#....",
	".................#ttttydn#...................", ".................#ttttttd#...................", ".................#ttttttt#...................",
	".................#tnntttt#...................", ".................#tyynntt#...................", "....#rr###########tttydnt#...................",
	"..##trrtttttttttttnytttd#....................", ".#tnyrrtnytttnytttnytttt#....................", ".#tnyrrtnytttnyttttnyttt#....................",
	"#tttnrrttnytttnytttndtt#.....................", ".#ttnrrttndtttndttttndt#.....................", ".#tttrrtttndtttndtttt##......................",
	"..##trrtttttttttttt##........................", "....#rr############.........................."
};
static const char *const lights[] = {
	"kksss...........kkk.........................", "kksss.......ssskkkkkkk......................", "..###kkkkkkkssskk.kkkkk.....................",
	".#ppp#kkkkkk###......kk.....................", "#pmmpp#....#yyy#.....kk.....................", "#pmmpp#...#ywwyy#....kkk....................",
	"#ppppp#...#ywwyy#.....kk....................", "#ppppp#...#yyyyy#.....kk....................", ".#ppp#....#yyyyy#....sss....................",
	"..###......#yyy#.....sss....................", "............###......###....................", "....................#ccc#..............sss..",
	"...................#cwwcc#.............sssk.", "...................#cwwcc#....sss...kkk###k.", "...................#ccccc#....ssskkkkk#ooo#.",
	"...................#ccccc#kkkk###kkkk#oyyoo#", "....................#ccc#kkkk#lll#...#oyyoo#", ".....................###....#lwwll#..#ooooo#",
	"............................#lwwll#..#ooooo#", "............................#lllll#...#ooo#.", "............................#lllll#....###..",
	".............................#lll#..........", "..............................###..........."
};
static const char *const sweater[] = {
	"...................########...................", ".............######kkkkkkkk######.............",
	"............#ggggg#kkkkkkkk#ggggg#............", ".############ggggg##########ggggg############.",
	"#lllgggggggg#gggggggggggggggggggg#gggggggglll#", "#lllgggggggg#gggggggggggggggggggg#gggggggglll#",
	"#lllgggggggg#gggggggggggggggggggg#gggggggglll#", "#lllgggggggg#gggggggggggggggggggg#gggggggglll#",
	"#lllgggwwwgg#ggwwwgggggwwwgggggwwwgggggwwwlll#", "#lllgwwwwwww#wwwwwwwgwwwwwwwgwwwwwwwgwwwwwlll#",
	"#lllwwwgggwwwwwgggwwwwwgggwwwwwgg#wwwwwggglll#", "#lllwgggggggwgggggggwgggggggwgggg#ggwggggglll#",
	"#lllgggggggg#gggggggggggggggggggg#gggggggglll#", ".############gggggggggggggggggggg############.",
	"............#ggggggggggggggggggkk#............", "............#ggggggggggggggggggkk#............",
	"............#gggwwwgggggwwwggggkk#............", "............#gwwwwwwwgwwwwwwwgwkk#............",
	"............#wwwgggwwwwwgggwwwwkk#............", "............#wgggggggwgggggggwgkk#............",
	"............#ggggggggggggggggggkk#............", "............#ggggggggggggggggggkk#............",
	"............#yygggggyyygggggyyykk#............", "............#yyyygyyyyyyygyyyyykk#............",
	"............#ggyyyyygggyyyyygggkk#............", "............#ggggygggggggygggggkk#............",
	"............#ggggggggggggggggggkk#............", "............#llllllllllllllllllll#............",
	"............#llllllllllllllllllll#............", "............#llllllllllllllllllll#............",
	".............####################............."
};
static const char *const sign[] = {
	".############################################.", "#ywwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwy#",
	"#yyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyy#", "#yyyyy#yyyyyyyyyyy#yyy#y####yyyyyyyyyy#yyyyyy#",
	"#yyyy###yyyyyyyyyy#yyy#y#yyy#yyyyyyyy###yyyyy#", "#yyy#####yyyyyyyyy#yyy#y#yyy#yyyyyyy#####yyyy#",
	"#yyyyy#yyyyyyyyyyy#yyy#y####yyyyyyyyyy#yyyyyy#", "#yyyyy#yyyyyyyyyyy#yyy#y#yyyyyyyyyyyyy#yyyyyy#",
	"#yyyyy#yyyyyyyyyyy#yyy#y#yyyyyyyyyyyyy#yyyyyy#", "#yyyyy#yyyyyyyyyyyy###yy#yyyyyyyyyyyyy#yyyyyy#",
	"#yyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyy#", "#oooooooooooooooooooooooooooooooooooooooooooo#",
	"#oooooooooooooooooooooooooooooooooooooooooooo#", ".############################################.",
	"...................#tttnn#....................", "...................#tttnn#....................",
	"...................#tttnn#....................", "...................#tttnn#....................",
	"...................#tttnn#....................", "...................#tttnn#....................",
	"...................#tttnn#....................", "...................#tttnn#....................",
	"...................#tttnn#....................", "...................#tttnn#....................",
	"...................#tttnn#....................", "...................#tttnn#....................",
	"...................#tttnn#....................", "...................#tttnn#....................",
	"...................#tttnn#....................", "...................#tttnn#....................",
	"....................#####....................."
};
static const char *const sock[] = {
	".....................................########.", "..###################################rprprprp#",
	".#p#ppwwwwp#ppwppppwwwwppppwwwwppppw#rprprprp#", "#w#ppppwwwwp#ppppppwwwwppppwwwwppppw#rprprprp#",
	"##wwppppwwwwp#pppppwwwwppppwwwwppppw#rprprprp#", "#wwwwppppwwwwp#ppppwwwwppppwwwwppppw#rprprprp#",
	"#pwwwwppppwwww#ppppwwwwppppwwwwppppw#rprprprp#", "#ppwwwwppppwww#ppppwwwwppppwwwwppppw#rprprprp#",
	"#pppwwwwppppww#ppppwwwwppppwwwwppppw#rprprprp#", "#ppppwwwwppppw#ppppwwwwppppwwwwppppw#rprprprp#",
	"#wppppwwwwpppp#ppppwwwwppppwwwwppppw#rprprprp#", "#wwppppwwwwppp#ppppwwwwppppwwwwppppw#rprprprp#",
	"#wwwppppwwwwpp#ppppwwwwppppwwwwppppw#rprprprp#", "#wwwwppppwwwwp#ppppwwwwppppwwwwppppw#rprprprp#",
	"#pwwwwppppwwww#######################rprprprp#", "#wwwwwwwwwwwww#......................########.",
	"#wwwwwwwwwwwww#...............................", "#wwwwwwwwwwwww#...............................",
	"#wwwwwwwwwwwww#...............................", "#ppppppppppppp#...............................",
	"#ppppppppppppp#...............................", "#ppppppppppppp#...............................",
	"#ppppppppppppp#...............................", "#wwwwwwwwwwwww#...............................",
	"#rrrrrrrrrrrrr#...............................", "#rrrrrrrrrrrrr#...............................",
	".#rrrrrrrrrrr#................................", "..#rrrrrrrrr#.................................",
	"...#rrrrrrr#..................................", "....#######..................................."
};
static const char *const flag[] = {
	"..#............................................", ".#y###########################################.",
	".#y#wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww#", "#yyy#sssssssssssssssssssssssssssssssssssssssss#",
	".#y#sssssssssssssssssssssss#################ss#", ".#y########################yyyyyyyyyyyyyyyyy##.",
	"..#.......................#yyyyyyyyyyyyyyydd#..", "..........................#ooooooooooooooodd#..",
	"..........................#ooooooooooooooodd#..", "..........................#ooooooooooooooodd#..",
	"..........................#oooooooo#oooooodd#..", "..........................#ooooo###w###ooodd#..",
	"..........................#oooo#wwwwwww#oodd#..", "..........................#ooo#wwwwwwwww#odd#..",
	"..........................#ooo#ww#www#ww#odd#..", "..........................#ooo#ww#www#ww#odd#..",
	"..........................#oo#wwwwwwwwwww#dd#..", "..........................#ooo#wwwwwwwww#odd#..",
	"..........................#ooo#w#wwwww#w#odd#..", "..........................#ooo#ww#####ww#odd#..",
	"..........................#oooo#wwwwwww#oodd#..", "..........................#ooooo###w###ooodd#..",
	"..........................#oooooooo#oooooodd#..", "..........................#ooooooooooooooodd#..",
	"..........................#ooooooooooooooodd#..", "..........................#ooooooooooooooodd#..",
	"..........................#ddddddddddddddddd#..", "..........................#ddddddddddddddddd#..",
	"...........................#################..."
};
static const char *const scarf[] = {
	"....######################################################....", "rrrrmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrr",
	"...#mwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrr#...", "rrrrmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrr",
	"...#mwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrr#...", "rrrrmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrr",
	"...#mwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrr#...", "rrrrmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrr",
	"...#mwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrrrrrwwmmmmmmwwrrr#...", "rrrrpppppppppppppppppppppppppppppppppppppppppppppppppppppprrrr",
	"....######################################################...."
};
static const char *const pan[] = {
	"..............#...............................", ".........#####e#####..........................",
	".....s.##eeeeeeeeeee##........................", ".....s#eeeeeeeyeeeeeee#.......................",
	"....s#eeeeyyyyyyyyyeeee#......................", "....seeetyyyyyyyyyyyteee#.....................",
	"...seeeyyyyyyyyyyyyyyyeee#....................", "..#seetwwwwwwwwwwwwwwyteee#...................",
	"..#ee#yyyyywwwwwwwyyyyy#ee#...................", ".#ee#tyyyyywyyyyywyyyyyt#ee#..................",
	".#ee#tyyyyywyyyyywyyyyyt#ee#..................", ".#ee#yyyyyywyyyyywyyyyyy#ee#..................",
	".#eettydddyoooooooyyyyyttee#..................", ".#e#dtydddyyyyyyyyyyyyytd#e#..................",
	"#eee#tyyyyyyyyyyyyydddyt#eee#.................", ".#ee#ttydddyyyyyyyydddtt#ee#..................",
	".#ee#dtydddyyyyyyyyyyytd#ee#..................", ".#ee#dtttyyyyyyyydddtttd#ee#..................",
	".#eee#dtttydddyyydddttd#eee#################..", ".#eeee#dtttdddyttttttd#eeee#nnnnnnnnnnnnnnnn#.",
	"..#eeee#ddtttttttttdd#eeee#nttttttttttttttttn#", "..#eeeee##ddddtdddd##eeeee#nnnnnnnnnnnnnn##nn#",
	"...#eeeeee####d####eeeeee##nnnnnnnnnnnnnnnnnn#", "....#eeeeeeeee#eeeeeeeee#..#nnnnnnnnnnnnnnnn#.",
	".....#eeeeeeeeeeeeeeeee#....################..", "......#eeeeeeeeeeeeeee#.......................",
	".......##eeeeeeeeeee##........................", ".........#####e#####..........................",
	"..............#..............................."
};

/* Its picture from the carton's corner, the colour of a carton that says
 * nothing about it, and where the sticker goes (0 there is none) */
#define PIC(a) a, sizeof a / sizeof *a
static const struct { const char *const *row; uint8_t rows, x, y; uint32_t carton; uint8_t sx, sy; } look[THINGS] = {
	[THING_RICE] = { PIC(rice), 1, 2, 0x7BCE73, 0, 0 }, [THING_YARN] = { PIC(yarn), 1, 2, 0xC6ADE7, 0, 0 },
	[THING_COMIC] = { PIC(comic), 1, 1, 0x52B5A5, 0, 0 }, [THING_COMPASS] = { PIC(compass), 1, 1, 0xB58CDE, 0, 0 },
	[THING_FISH] = { PIC(fish), 1, 1, 0, 0, 0 }, [THING_TEA] = { PIC(tea), 3, 6, 0, 4, 20 },
	[THING_LAMP] = { PIC(lamp), 2, 6, 0x525AAD, 4, 21 }, [THING_FLOWER] = { PIC(flower), 1, 2, 0, 1, 15 },
	[THING_CAKE] = { PIC(cake), 3, 1, 0, 2, 2 }, [THING_ICE] = { PIC(ice), 2, 1, 0, 2, 5 },
	[THING_RADIO] = { PIC(radio), 3, 1, 0xB58CDE, 0, 0 }, [THING_CAMERA] = { PIC(camera), 2, 1, 0, 0, 0 },
	[THING_SLIPPERS] = { PIC(slippers), 2, 1, 0x73CEB5, 0, 0 }, [THING_UMBRELLA] = { PIC(umbrella), 4, 2, 0xFFDE63, 0, 0 },
	[THING_CHAIR] = { PIC(chair), 4, 4, 0x9CD66B, 0, 0 }, [THING_TEDDY] = { PIC(teddy), 5, 5, 0xFFC6CE, 0, 0 },
	[THING_BLANKET] = { PIC(blanket), 4, 6, 0xF7DE9C, 0, 0 }, [THING_SOUP] = { PIC(soup), 2, 2, 0, 2, 2 },
	[THING_COOLER] = { PIC(cooler), 2, 3, 0, 0, 0 }, [THING_PRESENT] = { PIC(present), 3, 4, 0, 2, 2 },
	[THING_ROPE] = { PIC(rope), 2, 5, 0x6BB573, 0, 0 }, [THING_LIGHTS] = { PIC(lights), 3, 7, 0x4A529C, 0, 0 },
	[THING_SWEATER] = { PIC(sweater), 1, 0, 0xFFE794, 0, 0 }, [THING_SIGN] = { PIC(sign), 1, 1, 0x6BBDB5, 0, 0 },
	[THING_SOCK] = { PIC(sock), 1, 0, 0x73CEB5, 0, 0 }, [THING_FLAG] = { PIC(flag), 0, 2, 0x9CCE73, 0, 0 },
	[THING_SCARF] = { PIC(scarf), 1, 2, 0xB59CE7, 0, 0 }, [THING_PAN] = { PIC(pan), 1, 2, 0, 37, 21 }
};

uint32_t tab_picture(int thing, int x, int y) {
	x -= look[thing].x;
	y -= look[thing].y;
	if (x < 0 || y < 0 || y >= look[thing].rows || (size_t)x >= SDL_strlen(look[thing].row[y])) return 0;
	const char *at = SDL_strchr(key, look[thing].row[y][x]);
	return at && at - key < INKS ? 0xFF000000u | ink[at - key] : 0;
}

/* ---- the stickers: a flame, a flake of snow and two arrows ---- */

enum { STICKER = 9 };

static uint32_t sticker(int thing, int x, int y) {
	static const char *const flame[] = { "...r...", "..rr...", "..rrr..", ".rrrrr.", ".ryyrr.", ".ryyyr.", "..rrr.." };
	static const char *const flake[] = { "...b...", ".b.b.b.", "..bbb..", "bbb.bbb", "..bbb..", ".b.b.b.", "...b..." };
	static const char *const arrows[] = { ".......", ".g...g.", "ggg.ggg", ".g...g.", ".g...g.", ".g...g.", "......." };
	if (x < 0 || y < 0 || x >= STICKER || y >= STICKER) return 0;
	int in = x > 0 && x < STICKER - 1, on = y > 0 && y < STICKER - 1, stuck = tab_stickers(thing);
	if (!in && !on) return 0;
	if (!in || !on) return 0xFF000000u | DARK;
	switch ((stuck & STICK_HOT ? flame : stuck & STICK_COLD ? flake : arrows)[y - 1][x - 1]) {
	case 'r': return 0xFFDE2929u;
	case 'y': return 0xFFFFCE18u;
	case 'b': return 0xFF107BE7u;
	case 'g': return 0xFF00945Au;
	default: return 0xFFFFFFFFu;
	}
}

/* ---- the carton ---- */

static bool inside(const TabForm *f, int x, int y) {
	return x >= 0 && y >= 0 && x < f->w * SQUARE && y < f->h * SQUARE && f->mask >> (y / SQUARE * BOX_W + x / SQUARE) & 1;
}

static uint32_t blend(uint32_t a, uint32_t b, int k) {
	uint32_t c = 0;
	for (int s = 0; s < 24; s += 8) c |= (uint32_t)((int)(a >> s & 255) + ((int)(b >> s & 255) - (int)(a >> s & 255)) * k / 16) << s;
	return c;
}

static bool within(const TabForm *f, int x, int y, int far) {
	for (int i = 0; i < 9; ++i)
		if (!inside(f, x + far * (i % 3 - 1), y + far * (i / 3 - 1))) return false;
	return true;
}

/* What it says about itself has a colour and a rim of its own: red for
 * hot, ice blue for cold, white under a striped tape for glass. The light
 * comes from the top left, however it is turned. */
static uint32_t body(const TabForm *f, int thing, int x, int y) {
	if (!inside(f, x, y)) return 0;
	bool beside = inside(f, x - 1, y) && inside(f, x + 1, y), above = inside(f, x, y - 1) && inside(f, x, y + 1);
	if (!beside && !above) return 0;
	if (!within(f, x, y, 1)) return DARK;
	int stuck = tab_stickers(thing);
	if (stuck & STICK_GLASS) return within(f, x, y, 2) ? 0xF7F7EF : (x + y) / 3 % 2 ? TAPE : 0xFFFFFF;
	uint32_t c = stuck & STICK_HOT ? 0xFF6B39 : stuck & STICK_COLD ? 0x5AB5F7 : look[thing].carton, low = blend(c, DARK, 6);
	if (!inside(f, x, y - 2) || !inside(f, x - 2, y)) return blend(c, 0xFFFFFF, 9);
	if (!inside(f, x, y + 2) || !inside(f, x + 2, y)) return low;
	/* a fold where two squares meet */
	int u = x % SQUARE, v = y % SQUARE, along = u ? u : v;
	return (!u || !v) && (along == 2 || along == 3 || along == SQUARE - 4 || along == SQUARE - 3) ? low : c;
}

uint32_t tab_carton(int thing, int turn, int x, int y) {
	int sx = look[thing].sx, sy = look[thing].sy, u = x, v = y;
	for (int i = 0; i < turn; ++i) {
		int was = sx;
		sx = tab_form(thing, i)->h * SQUARE - STICKER - sy;
		sy = was;
	}
	/* (a sticker is stuck on straight, whichever way the rest of it lies) */
	uint32_t c = look[thing].sx ? sticker(thing, x - sx, y - sy) : 0;
	if (c) return c;
	for (int i = turn; i > 0; --i) {
		int was = u;
		u = v;
		v = tab_form(thing, i - 1)->h * SQUARE - 1 - was;
	}
	if (!(c = tab_picture(thing, u, v))) c = body(tab_form(thing, turn), thing, x, y);
	return c ? 0xFF000000u | c : 0;
}
