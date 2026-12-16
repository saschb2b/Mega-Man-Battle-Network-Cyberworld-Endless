// The page around the browser build (cyberworld.js, from `build.py web`).
// The player's ROMs and the game's saves live in IndexedDB under
// /cyberworld-endless (its own name: every project page of a github.io user
// shares one origin): each ROM file is read here, checked, written there and
// never leaves the browser.
'use strict';

const ROM_SIZE = 8 * 1024 * 1024;
// (the engine's build, which build.py fills in: its .wasm fetched by it, so
// a browser never pairs a kept one with a new cyberworld.js)
const ENGINE_VERSION = '';
const DATA = '/cyberworld-endless', ROM_DIR = DATA + '/rom';
// The ROMs the game takes, each told by its header's game code, checked by
// its SHA-1 and kept under its own name in ROM_DIR, where the game finds
// BN5's beside BN6's (src/core/rom.c): BN6's, which a run needs, and BN5's,
// optional, whose net areas, viruses, Navis and chips then join runs, fought in
// BN6's engine (docs/multirom/). An extra ROM is taken where the game offers it
// (offered: rom.c's xrom_offered): BN5's and either US BN4 edition's, whose viruses visit
// a run's battles (?dev=showbn4, from before BN4 was offered, changes nothing now).
// The names and words of Android's ROM page.
const JA = LANG === 'ja';
const ROMS = {
	bn6: { code: 'BR5E', sha1: '89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6', file: 'bn6g.gba', tag: JA ? '北米版 BN6 Cybeast Gregar' : 'BN6 Cybeast Gregar (USA)', named: 'BN6 Gregar' },
	bn5: { code: 'BRKE', sha1: '5f472f78d8de2df01d5039e045c043cb40969a39', file: 'bn5c.gba', tag: JA ? '北米版 BN5 Team Colonel' : 'BN5 Team Colonel (USA)', named: 'BN5 Team Colonel or Double Team DS', version: 'Team Colonel' },
	bn4: { code: 'B4WE', sha1: 'a97e96a7da03abd70f7953328e511b9fa29179f1', file: 'bn4rs.gba', tag: JA ? '北米版 BN4 Red Sun' : 'BN4 Red Sun (USA)', named: 'BN4 Red Sun or Blue Moon', version: 'Red Sun' },
};
const DOUBLE_TEAM = { code: 'A5TE', size: 32 * 1024 * 1024, sha1: '251ac54ed93e680a64b2fc51f2b806d6b768acfc', file: 'bn5ds.nds', tag: JA ? '北米版 BN5 Double Team DS' : 'BN5 Double Team DS (USA)', version: 'Double Team DS' };
const BLUE_MOON = { code: 'B4BE', sha1: '5e017c803ddc768efb8010314b46bc17e9757f71', file: 'bn4bm.gba', tag: JA ? '北米版 BN4 Blue Moon' : 'BN4 Blue Moon (USA)', version: 'Blue Moon' };
function editions(id) { return id === 'bn4' ? [ROMS.bn4, BLUE_MOON] : id === 'bn5' ? [ROMS.bn5, DOUBLE_TEAM] : [ROMS[id]]; }
const SHOW_BN4 = new URLSearchParams(location.search).get('dev') === 'showbn4';
// Battle Network 6's and 5's other versions, by their game code: a player
// who has one is told which it is (on the Japanese page in Japanese, the
// Japanese versions by their own titles)
const OTHERS = JA ? {
	BR6E: 'BN6 Cybeast Falzar です。必要なのは Gregar',
	BR6P: '欧州版の Cybeast Falzar です。必要なのは北米版の Gregar',
	BR6J: '日本版『ロックマンエグゼ6 電脳獣ファルザー』です。必要なのは北米版の BN6 Cybeast Gregar',
	BR5P: '欧州版の Cybeast Gregar です。必要なのは北米版',
	BR5J: '日本版『ロックマンエグゼ6 電脳獣グレイガ』です。必要なのは北米版の BN6 Cybeast Gregar',
	BRBE: 'BN5 Team ProtoMan です。必要なのは北米版の Team Colonel または Double Team DS',
	BRBP: '欧州版の Team ProtoMan です。必要なのは北米版の Team Colonel または Double Team DS',
	BRBJ: '日本版『ロックマンエグゼ5 チーム オブ ブルース』です。BN5 は北米版の Team Colonel または Double Team DS',
	BRKP: '欧州版の Team Colonel です。必要なのは北米版',
	BRKJ: '日本版『ロックマンエグゼ5 チーム オブ カーネル』です。BN5 は北米版の Team Colonel または Double Team DS',
	B4BJ: '日本版『ロックマンエグゼ4 トーナメント ブルームーン』です。必要なのは北米版',
	B4WJ: '日本版『ロックマンエグゼ4 トーナメント レッドサン』です。必要なのは北米版',
} : {
	BR6E: 'BN6 Cybeast Falzar, not Gregar',
	BR6P: 'BN6 Cybeast Falzar (Europe), not Gregar (USA)',
	BR6J: 'Rockman EXE 6 Falzar (Japan), not BN6 Gregar (USA)',
	BR5P: 'BN6 Cybeast Gregar (Europe), not the USA version',
	BR5J: 'Rockman EXE 6 Gregar (Japan), not the USA version',
	BRBE: 'BN5 Team ProtoMan, not Team Colonel',
	BRBP: 'BN5 Team ProtoMan (Europe), not Team Colonel (USA)',
	BRBJ: 'Rockman EXE 5 Team of Blues (Japan), not BN5 Team Colonel (USA)',
	BRKP: 'BN5 Team Colonel (Europe), not the USA version',
	BRKJ: 'Rockman EXE 5 Team of Colonel (Japan), not the USA version',
	B4BJ: 'Rockman EXE 4 Blue Moon (Japan), not the USA version',
	B4WJ: 'Rockman EXE 4 Red Sun (Japan), not the USA version',
};
// (each named where its game is offered: BN4's while BN4's is)
const OTHER_OF = (code) => code.startsWith('B4') ? 'bn4' : /^BR[BK]/.test(code) ? 'bn5' : 'bn6';
// "not BN6 Gregar or BN5 Team Colonel", the games offered named
function otherGame() {
	const names = Object.keys(ROMS).filter(offered).map((id) => ROMS[id].named);
	if (JA) return names.join(' でも ') + ' でもありません';
	return 'not ' + (names.length > 2 ? names.slice(0, -1).join(', ') + ' or ' + names[names.length - 1] : names.join(' or '));
}
// The offered extra ROMs among `ids`, by their short names: "BN5", "BN5 and BN4"
function tags(ids) {
	const t = ids.map((id) => id.toUpperCase());
	return t.length > 1 ? t.slice(0, -1).join(', ') + (JA ? ' と ' : ' and ') + t[t.length - 1] : t.join('');
}

// The page's other words, in its language
const W = JA ? {
	stopped: (what) => 'エンジンが止まりました：' + what,
	today: '今日 ',
	runSaved: (when) => 'ランのセーブ：' + when + '。', ready: '準備OK。',
	extraCan: (what) => '\n今すぐプレイするか、任意の ' + what + ' を追加できます。',
	extraIn: (what) => what + ' が入りました。北米版 BN6 グレイガを追加してください。',
	chooseRoms: '複数のROMをまとめて選べます。', dropRoms: 'ROMをまとめて選ぶか、ここにドロップしてください。',
	noRoms: '対応するROMが見つかりません。フォルダとその直下のサブフォルダを確認してください。',
	emptyZip: 'ZIP内に .gba または .nds がありません', addFiles: 'ROMを追加', pickFiles: 'ROMを選ぶ',
	cartReady: '：準備OK', cartNeeded: '：必須、選んでください', cartOptional: '：任意、選んでください',
	game: 'ゲーム',
	notGba: 'GBA または DS の ROM を選んでください', changed: (tag) => tag + 'ですが、中身が違います（パッチ済み、切り詰め、または吸い出しの不良）',
	loading: '少々お待ちください。エンジンを読み込んでいます。',
	checking: (files) => (files.length === 1 ? files[0].name : files.length + ' 個のファイル') + 'を確認中…',
	unreadable: '読み込めませんでした',
	zipped: (name) => name + ' は圧縮されています。先に展開してください。', refused: (name, why) => name + '：' + why + '。',
	more: (n) => 'ほか ' + n + ' 件。',
	savesNeedRom: 'SAVES を開くには、先に BN6 の ROM を選んでください。',
	savesAtTitle: 'SAVES はタイトル画面で開きます。ランの途中では開けません。',
	savesPick: '「バックアップを読み込む」を押して、ファイルを選んでください。',
	backedUp: (file) => 'バックアップを保存しました：' + file + '。',
	forget: 'このブラウザから ROM とすべてのセーブを消しますか？',
	keptIn: 'あり', keptNotYet: 'まだ', keptOptional: 'なし（任意）', keptNone: 'まだなし', never: 'まだなし',
	move: '移動', fast: '早送り',
	smooth: (on) => 'なめらか表示：' + (on ? 'オン' : 'オフ'),
	sound: (word) => 'サウンド：' + ({ soft: 'ソフト', mgba: 'mGBA' }[word] || 'GBA'),
} : {
	stopped: (what) => 'The engine stopped: ' + what,
	today: 'Today ',
	runSaved: (when) => 'Run saved ' + when + '.', ready: 'Ready to play.',
	extraCan: (what) => '\nYou can add ' + what + ' now or later.',
	extraIn: (what) => what + (what.includes(' and ') ? ' are' : ' is') + ' ready. Add BN6 Gregar (USA) to play.',
	chooseRoms: 'Choose one or more ROMs together.', dropRoms: 'Choose your ROMs together or drop files or a folder here.',
	noRoms: 'No matching ROMs. Check the USA versions in this folder or one level inside it.',
	emptyZip: 'no .gba or .nds file in this ZIP', addFiles: 'Add ROMs', pickFiles: 'Choose ROMs',
	cartReady: ': ready', cartNeeded: ': needed, choose it', cartOptional: ': optional, choose it',
	game: 'Game',
	notGba: 'expected a GBA or DS ROM', changed: (tag) => tag + ', but changed: patched, trimmed or a bad dump',
	loading: 'One moment: the engine is still loading.',
	checking: (files) => 'Checking ' + (files.length === 1 ? files[0].name : files.length + ' files') + '…',
	unreadable: 'could not be read',
	zipped: (name) => name + ' could not be opened. Extract the ROM first.', refused: (name, why) => name + ': ' + why + '.',
	more: (n) => 'and ' + n + ' more.',
	savesNeedRom: 'Choose your BN6 ROM before opening SAVES.',
	savesAtTitle: 'SAVES opens on the title: go there first.',
	savesPick: 'Choose the file with Load backup.',
	backedUp: (file) => 'Backup saved: ' + file + '.',
	forget: 'Remove your ROMs and all saves from this browser?',
	keptIn: 'In', keptNotYet: 'Not yet', keptOptional: 'Not in (optional)', keptNone: 'None yet', never: 'Never',
	move: 'Move', fast: 'Fast',
	smooth: (on) => 'Smooth motion: ' + (on ? 'on' : 'off'),
	sound: (word) => 'Sound: ' + ({ soft: 'soft', mgba: 'mGBA' }[word] || 'GBA'),
};

const $ = (id) => document.getElementById(id);
const canvas = $('canvas'), stage = $('stage'), gate = $('gate'), statusLine = $('status'), app = $('app'), menu = $('menu');
let ready = false, started = false;
// a phone or tablet: the game takes the whole screen and draws its own buttons
// (?touch=1 or ?touch=0 decides it for a screen that tells it wrong)
const touchParam = new URLSearchParams(location.search).get('touch');
const touchPlay = touchParam ? touchParam === '1' : window.matchMedia('(pointer: coarse)').matches;

// the screen's line, and the menu's while it is open (refused files stand out)
function say(text, refused) {
	statusLine.textContent = text;
	statusLine.classList.toggle('refused', !!refused);
	$('menu-note').textContent = menu.hidden ? '' : text;
}

// ---- the engine ----

let syncing = false, syncAgain = false;
function persist() {
	// IndexedDB takes one sync at a time; a write during one waits for the next
	if (syncing) { syncAgain = true; return; }
	syncing = true;
	Module.FS.syncfs(false, (err) => {
		syncing = false;
		if (err) console.warn('saving to IndexedDB failed', err);
		if (syncAgain) { syncAgain = false; persist(); }
	});
}

var Module = {
	canvas,
	locateFile: (path, prefix) => prefix + path + (ENGINE_VERSION && path.endsWith('.wasm') ? `?v=${ENGINE_VERSION}` : ''),
	print: (t) => console.log(t),
	printErr: (t) => console.warn(t),
	persist,
	savesPick: pickSaves,
	savesDownload: downloadSaves,
	preRun: [() => {
		const FS = Module.FS;
		FS.mkdir(DATA);
		FS.mount(Module.IDBFS, {}, DATA);
		Module.addRunDependency('idbfs');
		FS.syncfs(true, (err) => {
			if (err) console.warn('reading IndexedDB failed', err);
			try { FS.mkdir(ROM_DIR); } catch (e) { /* already there */ }
			Module.removeRunDependency('idbfs');
		});
	}],
	onRuntimeInitialized: async () => {
		// (BN4 offered for review as --dev showbn4 offers it on the ROMs screen)
		if (SHOW_BN4) Module.ccall('cw_rom_research', null, [], []);
		for (const [id, rom] of Object.entries(ROMS))
			if (id !== 'bn6' && Module.ccall('cw_rom_offered', 'number', ['string'], [rom.code]) === 1) offers.add(id);
		const damaged = await restoreRoms();
		ready = true;
		offer(damaged.join('\n'));
		if (waiting) {
			takeRoms(waiting.files, waiting.library);
			waiting = null;
		}
	},
	onAbort: (what) => { say(W.stopped(what)); track('engine-stopped', { reason: String(what).slice(0, 60) }); },
	// the game's Options changed the sound, or smooth motion: the menu's button follows
	cwSound: (word) => { keepSound(word); },
	cwSmooth: (on) => { keepSmooth(on); },
};

// whether the game takes ROM `id` (ROMS): BN6's, and an extra one's where
// it is offered (src/core/rom.c's cw_rom_offered), once the engine is up
const offers = new Set(['bn6']);
function offered(id) { return offers.has(id); }

// A damaged browser copy must leave its slot open for a replacement.
const verified = new Map();
function kept(id) { return offered(id) && verified.has(id); }
async function restoreRoms() {
	const damaged = [];
	for (const id of Object.keys(ROMS).filter(offered)) for (const rom of editions(id)) {
		if (kept(id)) break;
		const path = ROM_DIR + '/' + rom.file;
		try {
			if (!Module.FS.analyzePath(path).exists) continue;
			if (Module.FS.stat(path).size === (rom.size || ROM_SIZE) && await sha1(Module.FS.readFile(path)) === rom.sha1) verified.set(id, rom);
			else damaged.push(W.refused(rom.file, W.changed(rom.tag)));
		} catch (e) { damaged.push(W.refused(rom.file, W.unreadable)); }
	}
	return damaged;
}

// When `path` was last written, as Nintendo's apps date a save: today's by
// its hour, an older one by its day; null where there is none
function writtenAt(path) {
	let t;
	try { t = Module.FS.stat(path).mtime; } catch (e) { return null; }
	return when(t instanceof Date ? t : new Date(t));
}
function when(d) {
	if (!d || isNaN(d)) return null;
	const today = new Date().toDateString() === d.toDateString();
	return today ? W.today + d.toTimeString().slice(0, 5) : d.toLocaleDateString(LANG, { day: 'numeric', month: 'short' });
}

// What is kept, in words
function keptWords() {
	const run = writtenAt(DATA + '/savedata/run.sav');
	const extras = Object.keys(ROMS).filter((id) => id !== 'bn6' && offered(id)), missing = extras.filter((id) => !kept(id));
	if (kept('bn6')) return (run ? W.runSaved(run) : W.ready) + (missing.length ? W.extraCan(tags(missing)) : '');
	if (missing.length < extras.length) return W.extraIn(tags(extras.filter(kept)));
	return touchPlay ? W.chooseRoms : W.dropRoms;
}

function complete() { return Object.keys(ROMS).filter(offered).every(kept); }

// A player can launch with BN6, or finish adding ROMs without a reload.
function offer(note) {
	const six = kept('bn6'), full = complete();
	$('insert').hidden = six;
	$('pick').hidden = full;
	$('pick').classList.toggle('secondary', six);
	$('pick').querySelector('span').textContent = six ? W.addFiles : W.pickFiles;
	$('pick-folder').hidden = full || !('webkitdirectory' in $('folder'));
	$('play').hidden = !six;
	for (const id of Object.keys(ROMS)) showCart(id);
	say(note ? note + '\n' + keptWords() : keptWords(), !!note);
	if (six) $('play').focus({ preventScroll: true });
}

// ---- the cartridges: an open spot, or the cartridge with its game's face ----

const FACES = {   // the label's mugshot: sprite list 8 (src/launcher/launcher_art.c, docs/rom/)
	bn6: { lists: 0x031CC4, face: 0x37 },   // MegaMan
	bn5: { lists: 0x03272C, face: 0x45 },   // Colonel
	bn4: { lists: 0x02793C, face: 0x61 },   // Duo (src/emu/bn4.h's BN4_MUGSHOT_FACE)
};
const drawn = {};

function showCart(id) {
	const cart = $('cart-' + id), here = kept(id);
	cart.hidden = !offered(id);
	cart.classList.toggle('in', here);
	const rom = verified.get(id) || ROMS[id];
	const tag = !here && id !== 'bn6' ? id.toUpperCase() + ' ' + cart.querySelector('.caption').textContent : rom.tag;
	cart.setAttribute('aria-label', tag + (here ? W.cartReady : id === 'bn6' ? W.cartNeeded : W.cartOptional));
	if (!here || drawn[id]) return;
	drawn[id] = true;
	if (id !== 'bn6') {
		cart.classList.toggle('double-team', rom === DOUBLE_TEAM);
		cart.classList.toggle('blue-moon', rom === BLUE_MOON);
		cart.querySelector('.sub').textContent = rom === DOUBLE_TEAM ? 'DS' : id === 'bn5' ? 'Colonel' : rom.version;
		cart.querySelector('.caption').textContent = rom.version + (JA ? '（北米版）' : ' (USA)');
	}
	try {
		const art = rom === DOUBLE_TEAM ? { offset: 0x46FE00 } : rom === BLUE_MOON ? { ...FACES.bn4, lists: 0x027940 } : FACES[id];
		face(Module.FS.readFile(ROM_DIR + '/' + rom.file), art, cart.querySelector('canvas'));
	} catch (e) { /* (a label without its face) */ }
}

// GBA LZ77 (the BIOS's type 0x10), as src/core/rom.c reads it
function lz77(d, at) {
	if (d[at] !== 0x10) return null;
	const n = d[at + 1] | d[at + 2] << 8 | d[at + 3] << 16, out = new Uint8Array(n);
	let p = at + 4, o = 0;
	while (o < n) {
		let flags = d[p++];
		for (let i = 0; i < 8 && o < n; ++i, flags <<= 1) {
			if (flags & 0x80) {
				const v = d[p] << 8 | d[p + 1];
				p += 2;
				const len = (v >> 12) + 3, dist = (v & 0xFFF) + 1;
				if (dist > o) return null;
				for (let k = 0; k < len && o < n; ++k, ++o) out[o] = out[o - dist];
			} else out[o++] = d[p++];
		}
	}
	return out;
}

// A mugshot's first frame into `canvas` (40 x 48), read from the ROM as
// src/gfx/gfx.c reads a sprite: the list's pointer (compressed or not),
// its animation's first frame, its objects' tiles in their palette
function face(rom, where, canvas) {
	const u32 = (b, o) => (b[o] | b[o + 1] << 8 | b[o + 2] << 16 | b[o + 3] << 24) >>> 0;
	const list = where.offset ? 0 : u32(rom, where.lists + 8 * 4) - 0x08000000;
	const ptr = where.offset ? 0x08000000 + where.offset : u32(rom, list + where.face * 4);
	let b;
	if (ptr & 0x80000000) {
		const d = lz77(rom, (ptr & 0x7FFFFFFF) - 0x08000000);
		if (!d) return;
		b = d.subarray(8);
	} else b = rom.subarray(ptr - 0x08000000 + 4);
	const f = u32(b, 0), tiles = u32(b, f), pals = u32(b, f + 4) + 4, mini = u32(b, f + 8), objtab = u32(b, f + 12);
	const tdata = b.subarray(tiles + 4, tiles + 4 + u32(b, tiles));
	const objs = objtab + u32(b, objtab + b[mini + u32(b, mini)] * 4);
	const dims = [[[8, 8], [16, 16], [32, 32], [64, 64]], [[16, 8], [32, 8], [32, 16], [64, 32]], [[8, 16], [8, 32], [16, 32], [32, 64]]];
	const parts = [];
	for (let o = objs; !(b[o] === 0xFF && b[o + 1] === 0xFF) && parts.length < 64; o += 5) {
		if ((b[o + 4] & 3) > 2) continue;
		const [w, h] = dims[b[o + 4] & 3][b[o + 3] & 3];
		parts.push({ tile: b[o], x: (b[o + 1] << 24) >> 24, y: (b[o + 2] << 24) >> 24, w, h, hf: b[o + 3] & 0x40, vf: b[o + 3] & 0x80, bank: b[o + 4] >> 4 });
	}
	if (!parts.length) return;
	const minx = Math.min(...parts.map((p) => p.x)), miny = Math.min(...parts.map((p) => p.y));
	const ctx = canvas.getContext('2d'), img = ctx.createImageData(canvas.width, canvas.height);
	for (const p of parts)
		for (let y = 0; y < p.h; ++y)
			for (let x = 0; x < p.w; ++x) {
				const t = p.tile + (y >> 3) * (p.w >> 3) + (x >> 3), at = t * 32 + (y & 7) * 4 + ((x & 7) >> 1);
				const ci = at < tdata.length ? ((x & 1) ? tdata[at] >> 4 : tdata[at] & 15) : 0;
				if (!ci) continue;
				const c = b[pals + p.bank * 32 + ci * 2] | b[pals + p.bank * 32 + ci * 2 + 1] << 8;
				const X = p.x - minx + (p.hf ? p.w - 1 - x : x), Y = p.y - miny + (p.vf ? p.h - 1 - y : y);
				if (X < 0 || Y < 0 || X >= canvas.width || Y >= canvas.height) continue;
				const k = (Y * canvas.width + X) * 4;
				// (five bits to eight as src/gfx/gfx.h's bgr555 spreads them)
				const r = c & 31, g = c >> 5 & 31, bl = c >> 10 & 31;
				img.data[k] = r << 3 | r >> 2;
				img.data[k + 1] = g << 3 | g >> 2;
				img.data[k + 2] = bl << 3 | bl >> 2;
				img.data[k + 3] = 255;
			}
	ctx.putImageData(img, 0, 0);
}

function start() {
	if (!ready || started || checking || !kept('bn6')) return;
	started = true;
	$('menu-place').textContent = W.game;
	document.body.classList.add('playing');
	track('game-start', { input: touchPlay ? 'touch' : 'keys', bn5: kept('bn5') ? 'yes' : 'no' });
	gate.hidden = true;
	if (touchPlay) {
		// (the canvas takes its size from the page: SDL follows it, rotations too)
		document.body.classList.add('touch-play');
		canvas.style.removeProperty('width');
		canvas.style.removeProperty('height');
		if (document.documentElement.requestFullscreen) document.documentElement.requestFullscreen({ navigationUI: 'hide' }).catch(() => {});
		keepAwake();
		Module.callMain(['--rom-dir', ROM_DIR, '--data-dir', DATA, '--window', '--touch', '--smooth-motion', smoothOn() ? 'on' : 'off'].concat(soundArgs(), devArgs()));
		return;
	}
	fit();
	window.scrollTo(0, 0);
	canvas.focus();
	Module.callMain(['--rom-dir', ROM_DIR, '--data-dir', DATA, '--window', '--size', '240x160', '--smooth-motion', smoothOn() ? 'on' : 'off'].concat(soundArgs(), devArgs()));
}

// (?dev=showbn4: the game told too, so that it reads BN4's file kept here)
function devArgs() { return SHOW_BN4 ? ['--dev', 'showbn4'] : []; }

// the screen stays on while the game plays (asked again when the tab returns)
async function keepAwake() {
	try { if (navigator.wakeLock) await navigator.wakeLock.request('screen'); } catch (e) { /* not granted */ }
}
document.addEventListener('visibilitychange', () => { if (started && touchPlay && document.visibilityState === 'visible') keepAwake(); });

// ---- the ROMs ----

async function sha1(bytes) {
	if (!crypto.subtle) {
		const path = '/tmp/cw-rom.gba';
		Module.FS.writeFile(path, bytes);
		try { return Module.ccall('cw_rom_digest', 'string', [], []); }
		finally { Module.FS.unlink(path); }
	}
	const digest = await crypto.subtle.digest('SHA-1', bytes);
	return Array.from(new Uint8Array(digest), (b) => b.toString(16).padStart(2, '0')).join('');
}

// Limit staging to ordinary single-game archives. The engine's ZIP reader
// extracts the first .gba or .nds into temporary memory, outside of saved data.
async function unpack(file) {
	if (file.size > DOUBLE_TEAM.size + ROM_SIZE) return null;
	const FS = Module.FS, zip = '/tmp/cw-rom.zip', gba = '/tmp/cw-rom.gba';
	try {
		FS.writeFile(zip, new Uint8Array(await file.arrayBuffer()));
		const result = Module.ccall('cw_rom_unpack', 'number', [], []);
		if (!result) return { why: W.emptyZip, reason: 'empty-zip' };
		return result === 1 ? new Blob([FS.readFile(gba)]) : null;
	} finally {
		for (const path of [zip, gba]) if (FS.analyzePath(path).exists) FS.unlink(path);
	}
}

// A supported game code is only a candidate. Check the size and digest
// before replacing anything or telling the player a cartridge is ready.
async function checkRom(file) {
	if (/\.zip$/i.test(file.name)) {
		file = await unpack(file);
		if (file && file.why) return file;
	}
	if (!file || /\.(7z|rar)$/i.test(file.name)) return { zipped: true, reason: 'zipped' };
	const head = new Uint8Array(await file.slice(0, 0xB0).arrayBuffer());
	if (head.length < 0xB0) return { why: W.notGba, reason: 'other-game' };
	const ds = String.fromCharCode(...head.subarray(12, 16));
	const code = ds === DOUBLE_TEAM.code ? ds : String.fromCharCode(...head.subarray(0xAC, 0xB0));
	const id = Object.keys(ROMS).find((k) => offered(k) && editions(k).some((r) => r.code === code));
	const other = OTHERS[code] && offered(OTHER_OF(code)) ? OTHERS[code] : null;
	if (!id) return { slot: other && OTHER_OF(code), why: other || otherGame(), reason: other ? 'version' : 'other-game' };
	const rom = editions(id).find((r) => r.code === code);
	const changed = W.changed(rom.tag);
	if (file.size !== (rom.size || ROM_SIZE)) return { slot: id, why: changed, reason: 'size' };
	const bytes = new Uint8Array(await file.arrayBuffer());
	if ((await sha1(bytes)) !== rom.sha1) return { slot: id, why: changed, reason: 'changed' };
	if (kept(id)) return { id, duplicate: true };
	// (BN6's in place of any .gba but the extra ROMs': the page kept one ROM before)
	const FS = Module.FS, extra = (name) => Object.keys(ROMS).some((k) => k !== 'bn6' && editions(k).some((r) => r.file === name));
	for (const name of FS.readdir(ROM_DIR))
		if (name === rom.file || (id === 'bn6' && /\.gba$/i.test(name) && !extra(name))) FS.unlink(ROM_DIR + '/' + name);
	FS.writeFile(ROM_DIR + '/' + rom.file, bytes);
	verified.set(id, rom);
	return { id };
}

// Look one level into a chosen folder. Ignore ordinary library contents,
// but explain a wrong edition when we still need its slot.
const candidate = (name) => /\.(gba|nds|zip)$/i.test(name);
let checking = false, waiting = null;
async function takeRoms(files, library = false) {
	if (started || checking) return;
	if (!ready) { waiting = { files, library }; say(W.loading); return; }
	checking = true;
	$('play').disabled = $('rom').disabled = $('folder').disabled = true;
	say(W.checking(files));
	const refused = [], close = new Map();
	let took = 0, matched = false;
	for (const file of files) {
		if (library && complete()) break;
		const r = await checkRom(file).catch(() => ({ why: W.unreadable, reason: 'unreadable' }));
		if (r.id) {
			matched = true;
			if (r.duplicate) continue;
			++took;
			track('rom-accepted', { rom: r.id });
		} else if (library) {
			if (r.slot && !close.has(r.slot)) close.set(r.slot, W.refused(file.name, r.why));
		} else {
			refused.push(r.zipped ? W.zipped(file.name) : W.refused(file.name, r.why));
			track('rom-rejected', { reason: r.reason });
		}
	}
	for (const [id, why] of close) if (!kept(id)) refused.push(why);
	if (library && !matched && !refused.length) refused.push(W.noRoms);
	checking = false;
	$('play').disabled = $('rom').disabled = $('folder').disabled = false;
	if (took) persist();
	if (!refused.length && took && complete()) { start(); return; }
	const lines = refused.slice(0, 4);
	if (refused.length > 4) lines.push(W.more(refused.length - 4));
	offer(lines.join('\n'));
}

for (const input of [$('rom'), $('folder')]) input.addEventListener('change', () => {
	const files = Array.from(input.files);
	input.value = '';
	if (input === $('folder')) takeRoms(files.filter((f) => candidate(f.name) && f.webkitRelativePath.split('/').length <= 3), true);
	else if (files.length) takeRoms(files);
});
$('play').addEventListener('click', start);
for (const id of Object.keys(ROMS)) $('cart-' + id).addEventListener('click', () => { if (ready && !started) $('rom').click(); });

// FileSystemDirectoryReader may deliver many batches for a large library.
async function collectFolder(dir, files, children) {
	const reader = dir.createReader();
	for (;;) {
		const entries = await new Promise((ok, fail) => reader.readEntries(ok, fail));
		if (!entries.length) return;
		for (const e of entries) {
			if (e.isDirectory && children) await collectFolder(e, files, false);
			else if (e.isFile && candidate(e.name)) files.push(await new Promise((ok, fail) => e.file(ok, fail)));
		}
	}
}

document.addEventListener('dragover', (e) => {
	e.preventDefault();
	if (!started && e.dataTransfer.types.includes('Files')) gate.classList.add('dragging');
});
document.addEventListener('dragleave', (e) => { if (!e.relatedTarget) gate.classList.remove('dragging'); });
document.addEventListener('drop', async (e) => {
	e.preventDefault();
	gate.classList.remove('dragging');
	const files = Array.from(e.dataTransfer.files);
	if (files.length === 1 && /\.cwsave$/i.test(files[0].name)) {
		if (openSaves()) importSavesFile(files[0]);
		return;
	}
	if (started || checking) return;
	const items = Array.from(e.dataTransfer.items || []).filter((item) => item.kind === 'file');
	const entries = items.map((item) => item.webkitGetAsEntry?.());
	if (!entries.some((e) => e?.isDirectory)) {
		if (files.length) takeRoms(files);
		return;
	}
	const batch = items.filter((_, i) => !entries[i]?.isDirectory).map((item) => item.getAsFile()).filter(Boolean);
	try {
		for (const entry of entries) if (entry?.isDirectory) await collectFolder(entry, batch, true);
	} catch (err) { offer(W.unreadable); return; }
	takeRoms(batch, true);
});

// ---- the SAVES screen owns the file format, preview and restore ----
// The page only hands a selected file to the core and downloads the file
// the core made. Savedata remains in IndexedDB, as every other save does.

const SAVES_PICKED = '/tmp/cw-import.cwsave';

// SAVES over the title, never in a run (the core says 0 there: the run's
// progress is the title's to keep first)
function openSaves() {
	if (!ready) { say(W.loading); return false; }
	if (!kept('bn6')) { say(W.savesNeedRom); return false; }
	if (!started) start();
	if (!Module.ccall('cw_saves_open', 'number', [], [])) { say(W.savesAtTitle); return false; }
	closeMenu();
	canvas.focus();
	return true;
}

// The core's IMPORT: a browser opens its file chooser only from a click of
// the player's own, so the menu's Load backup is shown for it; the core
// lets go of its wait at B or after a minute
function pickSaves() {
	openMenu();
	$('menu-note').textContent = W.savesPick;
	$('import').focus();
}

function pickedSaves(path) {
	Module.ccall('cw_saves_import', null, ['string'], [path]);
	canvas.focus();
}

function takeSaves(e) {
	const file = e.target.files[0];
	e.target.value = '';
	if (!file) { pickedSaves(''); return; }
	return importSavesFile(file);
}

async function importSavesFile(file) {
	try {
		Module.FS.writeFile(SAVES_PICKED, new Uint8Array(await file.arrayBuffer()));
		pickedSaves(SAVES_PICKED);
	} catch (err) {
		say(W.refused(file.name, W.unreadable), true);
		pickedSaves('');
	}
}

function downloadSaves(path, name) {
	try {
		const bytes = Module.FS.readFile(path), a = document.createElement('a');
		a.href = URL.createObjectURL(new Blob([bytes], { type: 'application/octet-stream' }));
		a.download = name;
		document.body.appendChild(a);
		a.click();
		a.remove();
		setTimeout(() => URL.revokeObjectURL(a.href), 1000);
		try { localStorage.setItem('cw-backup-at', String(Date.now())); } catch (e) { /* not kept */ }
		say(W.backedUp(name));
		track('saves-export');
		return true;
	} catch (err) {
		console.warn('downloading saves failed', err);
		return false;
	}
}

$('export').addEventListener('click', openSaves);
// (the chooser opened in the click itself, as the player's own gesture)
$('import').addEventListener('click', () => { if (openSaves()) $('saves-file').click(); });
$('saves-file').addEventListener('change', takeSaves);
$('saves-file').addEventListener('cancel', () => pickedSaves(''));

$('forget').addEventListener('click', () => {
	if (!confirm(W.forget)) return;
	track('forget-rom');
	const req = indexedDB.deleteDatabase(DATA);
	req.onsuccess = req.onerror = req.onblocked = () => location.reload();
});

// Keep every 240x160 frame whole. Calculate the largest integer scale in
// device pixels first, then use any spare height for one line of key hints.
function fit() {
	if (touchPlay && started) return;
	const dpr = window.devicePixelRatio || 1;
	const full = document.fullscreenElement === app;
	const width = window.innerWidth - (full ? 0 : 24);
	if (!started) {
		const chooser = Math.min(900, width);
		app.parentElement.style.setProperty('--sw', chooser + 'px');
		app.style.setProperty('--px', Math.max(1.25, chooser / 240) + 'px');
		return;
	}
	const height = window.innerHeight - (full ? 0 : app.querySelector('.pet-band').offsetHeight + 12);
	const scale = Math.max(1, Math.floor(Math.min(width / 240, height / 160) * dpr));
	const size = 240 * scale / dpr + 'px';
	app.style.setProperty(full ? '--fw' : '--sw', size);
	$('hints').hidden = full || height - 160 * scale / dpr < 44;
}

window.addEventListener('resize', fit);
document.addEventListener('fullscreenchange', fit);
function toggleFullscreen() {
	closeMenu();
	if (document.fullscreenElement) document.exitFullscreen();
	else app.requestFullscreen().catch(() => {});
	if (started) canvas.focus();
}
for (const button of [$('fullscreen'), $('expand')]) {
	button.hidden = !document.fullscreenEnabled;
	button.addEventListener('click', toggleFullscreen);
}

// ---- the PET menu: over the game, which waits under it (cw_set_paused) ----

function plates() { return Array.from(menu.querySelectorAll('.menu-body:not([hidden]) .plate:not([hidden])')); }

// the cursor: on the plate the keys or the pointer last chose, one only
function cursorTo(plate) {
	for (const li of menu.querySelectorAll('.menu li.cursor')) li.classList.remove('cursor');
	if (plate) plate.parentElement.classList.add('cursor');
}
menu.addEventListener('focusin', (e) => { if (e.target.classList.contains('plate')) cursorTo(e.target); });
menu.addEventListener('mouseover', (e) => {
	const plate = e.target.closest('.plate');
	if (plate && document.activeElement !== plate) plate.focus({ preventScroll: true });
});

function showKept() {
	$('kept-bn6').textContent = kept('bn6') ? W.keptIn : W.keptNotYet;
	for (const id of Object.keys(ROMS).filter((k) => k !== 'bn6')) {
		$('kept-' + id).textContent = kept(id) ? W.keptIn : W.keptOptional;
		$('kept-' + id).hidden = $('kept-' + id).previousElementSibling.hidden = !offered(id);
	}
	$('kept-run').textContent = writtenAt(DATA + '/savedata/run.sav') || W.keptNone;
	let at = null;
	try { at = localStorage.getItem('cw-backup-at'); } catch (e) { /* not kept */ }
	$('kept-backup').textContent = at ? when(new Date(Number(at))) : W.never;
}

function openMenu() {
	if (!menu.hidden) return;
	if (started) Module.ccall('cw_set_paused', null, ['number'], [1]);
	if (ready) showKept();
	$('menu-note').textContent = '';
	$('menu-main').hidden = false;
	$('menu-controls').hidden = true;
	menu.hidden = false;
	$('continue').focus();
	track('menu-open');
}

function closeMenu() {
	if (menu.hidden) return;
	menu.hidden = true;
	if (started) { Module.ccall('cw_set_paused', null, ['number'], [0]); canvas.focus(); }
	else $('menu-open').focus();
}

$('menu-open').addEventListener('click', openMenu);
$('menu-close').addEventListener('click', closeMenu);
$('continue').addEventListener('click', closeMenu);
menu.addEventListener('click', (e) => { if (e.target === menu) closeMenu(); });
function showControls() {
	openMenu();
	$('menu-main').hidden = true;
	$('menu-controls').hidden = false;
	$('menu-close').focus({ preventScroll: true });
	menu.querySelector('.menu-panel').scrollTop = 0;
}
$('keys-open').addEventListener('click', showControls);
$('show-controls').addEventListener('click', showControls);
$('hide-controls').addEventListener('click', () => { $('menu-controls').hidden = true; $('menu-main').hidden = false; $('show-controls').focus(); });
// F1 opens and closes it, Esc closes it, the arrows walk its plates
document.addEventListener('keydown', (e) => {
	if (e.key === 'F1') { e.preventDefault(); e.stopPropagation(); if (menu.hidden) openMenu(); else closeMenu(); return; }
	if (menu.hidden) return;
	if (e.key === 'Escape') { e.preventDefault(); closeMenu(); return; }
	if (e.key === 'ArrowDown' || e.key === 'ArrowUp' || e.key === 'Tab') {
		e.preventDefault();
		const list = plates();
		if (e.key === 'Tab') list.push($('menu-close'));
		const i = list.indexOf(document.activeElement);
		const forward = e.key === 'ArrowDown' || (e.key === 'Tab' && !e.shiftKey);
		list[((i < 0 && !forward ? 0 : i) + (forward ? 1 : list.length - 1)) % list.length].focus();
	}
	// (none of it reaches the game, which waits)
	e.stopPropagation();
}, true);

// ---- the keys under the screen: the keyboard's, or a controller's once one is used ----

function showHints() {
	const pad = navigator.getGamepads && Array.from(navigator.getGamepads()).some(Boolean);
	const keys = pad
		? [['A', 'A'], ['B', 'B'], ['L R', 'L R'], ['Start', 'Start'], ['Back', 'Select'], ['RT', W.fast]]
		: [['WASD', W.move], ['J', 'A'], ['K', 'B'], ['Q E', 'L R'], ['Enter', 'Start'], ['Bksp', 'Select'], ['Tab', W.fast]];
	$('hints').innerHTML = keys.map(([k, what]) => '<span>' + k.split(' ').map((c) => '<kbd>' + c + '</kbd>').join('') + what + '</span>').join('');
	fit();
}
window.addEventListener('gamepadconnected', showHints);
window.addEventListener('gamepaddisconnected', showHints);
showHints();

// Smooth motion: the game's 60 frames mixed at each refresh of a 90, 144 or
// 165 Hz screen, which shows them unevenly otherwise (remembered here, and
// switched while the game runs; the game's Options' Display sets it too,
// and tell the button: Module.cwSmooth)
function smoothOn() { try { return localStorage.getItem('cw-smooth') === 'on'; } catch (e) { return false; } }
function showSmooth() {
	const on = smoothOn();
	$('smooth-label').textContent = W.smooth(on);
	$('smooth').setAttribute('aria-pressed', on ? 'true' : 'false');
}
function keepSmooth(on) {
	try { localStorage.setItem('cw-smooth', on ? 'on' : 'off'); } catch (e) { /* not kept */ }
	showSmooth();
}
$('smooth').addEventListener('click', () => {
	const on = !smoothOn();
	keepSmooth(on);
	track('smooth-motion', { state: on ? 'on' : 'off' });
	if (started) Module.ccall('cw_set_smooth', null, ['number'], [on ? 1 : 0]);
});
showSmooth();

// Sound: as a GBA plays it, soft, the Legacy Collection's balance, or
// mGBA's Audio Filter, each press the next (the game's Options set it too,
// and tell the button: Module.cwSound); SoundFilter's order
const SOUNDS = ['gba', 'soft', 'mgba'];
function soundSet() { try { return localStorage.getItem('cw-sound'); } catch (e) { return null; } }
function soundWord() { const v = soundSet(); return SOUNDS.includes(v) ? v : 'gba'; }
// (passed at the start only once chosen: else settings.ini's)
function soundArgs() { const v = soundSet(); return SOUNDS.includes(v) ? ['--sound', v] : []; }
function showSound() {
	const word = soundWord();
	$('sound-label').textContent = W.sound(word);
	$('sound').setAttribute('aria-pressed', word !== 'gba' ? 'true' : 'false');
}
function keepSound(word) {
	try { localStorage.setItem('cw-sound', SOUNDS.includes(word) ? word : 'gba'); } catch (e) { /* not kept */ }
	showSound();
}
$('sound').addEventListener('click', () => {
	const next = SOUNDS[(SOUNDS.indexOf(soundWord()) + 1) % SOUNDS.length];
	keepSound(next);
	track('sound', { state: next });
	if (started) Module.ccall('cw_set_sound', null, ['number'], [SOUNDS.indexOf(next)]);
});
showSound();

// the last writes before the tab goes away
window.addEventListener('pagehide', () => { if (ready) persist(); });
