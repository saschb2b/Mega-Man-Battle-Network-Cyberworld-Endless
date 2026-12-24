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
// The ROMs the game takes: each slot's editions, told by the header's game
// code, checked by SHA-1 and kept in ROM_DIR, where the game finds all three
// at startup. A Japanese cartridge's copy has the USA one's name: one copy
// fills the slot. `tag` names it in a note, `version` under its cartridge;
// `title` is its title picture in the file as it is (docs/rom/graphics.md),
// and the slot's `print` what of it the label shows: from column `x`, `w`
// wide, round row `mid` (src/launcher/launcher_label.c's crop).
const JA = LANG === 'ja';
const DS_SIZE = 32 * 1024 * 1024;
const ROMS = {
	bn6: { named: JA ? 'BN6 グレイガ' : 'BN6 Gregar', size: ROM_SIZE, code: 0xAC, print: { x: 8, w: 224, mid: 64 }, editions: [
		{ code: 'BR5E', sha1: '89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6', file: 'bn6g.gba', title: { tiles: 0x7F3040, map: 0x7F7CFC, pal: 0x7F2E40 },
			tag: JA ? '北米版 BN6 Cybeast Gregar' : 'BN6 Cybeast Gregar (USA)', version: JA ? 'Cybeast Gregar（北米版）' : 'Cybeast Gregar (USA)' },
		{ code: 'BR5J', sha1: '48472efa4657db47cd3b6d146d9fe9fe730c4439', file: 'bn6g.gba', title: { tiles: 0x7F892C, map: 0x7FD658, pal: 0x7F872C },
			tag: JA ? '日本版『ロックマンエグゼ6 電脳獣グレイガ』' : 'BN6 Gregar (Japan)', version: JA ? '電脳獣グレイガ（日本版）' : 'Gregar (Japan)' },
	] },
	bn5: { named: JA ? 'BN5 DS' : 'BN5 Double Team DS', size: DS_SIZE, code: 0x0C, print: { x: 6, w: 242, mid: 96 }, editions: [
		{ code: 'A5TE', sha1: '251ac54ed93e680a64b2fc51f2b806d6b768acfc', file: 'bn5ds.nds', title: { tiles: 0x1692C00, map: 0x169EE00, pal: 0x169EC00 },
			tag: JA ? '北米版 BN5 Double Team DS' : 'BN5 Double Team DS (USA)', version: JA ? 'Double Team DS（北米版）' : 'Double Team DS (USA)' },
		{ code: 'A5TJ', sha1: '91c0e8cbab2b1887e73f9f0275514965f51f29b8', file: 'bn5ds.nds', title: { tiles: 0x99A400, map: 0x9A6600, pal: 0x9A6400 },
			tag: JA ? '日本版『ロックマンエグゼ5 DS ツインリーダーズ』' : 'BN5 Twin Leaders DS (Japan)', version: JA ? 'DS ツインリーダーズ（日本版）' : 'Twin Leaders DS (Japan)' },
	] },
	bn4: { named: JA ? 'BN4 レッドサン・ブルームーン' : 'BN4 Red Sun or Blue Moon', size: ROM_SIZE, code: 0xAC, print: { x: 2, w: 236, mid: 60 }, editions: [
		{ code: 'B4WE', sha1: 'a97e96a7da03abd70f7953328e511b9fa29179f1', file: 'bn4rs.gba', title: { tiles: 0x7F0D0C, map: 0x7F3EB4, pal: 0x7F0AE8 },
			tag: JA ? '北米版 BN4 Red Sun' : 'BN4 Red Sun (USA)', version: JA ? 'Red Sun（北米版）' : 'Red Sun (USA)' },
		{ code: 'B4WJ', sha1: '7efe1b77c39b58e1400af5392bec313003fa7861', file: 'bn4rs.gba', title: { tiles: 0x7DA1CC, map: 0x7DDE08, pal: 0x7D9C0C },
			tag: JA ? '日本版『ロックマンエグゼ4 トーナメント レッドサン』' : 'BN4 Red Sun (Japan)', version: JA ? 'レッドサン（日本版）' : 'Red Sun (Japan)' },
		{ code: 'B4BE', sha1: '5e017c803ddc768efb8010314b46bc17e9757f71', file: 'bn4bm.gba', title: { tiles: 0x7F07B4, map: 0x7F3DC4, pal: 0x7F0590 },
			tag: JA ? '北米版 BN4 Blue Moon' : 'BN4 Blue Moon (USA)', version: JA ? 'Blue Moon（北米版）' : 'Blue Moon (USA)' },
		{ code: 'B4BJ', sha1: 'c4302ada1ff652c740dff51df6dec801fd5b7854', file: 'bn4bm.gba', title: { tiles: 0x7D9D2C, map: 0x7DD93C, pal: 0x7D976C },
			tag: JA ? '日本版『ロックマンエグゼ4 トーナメント ブルームーン』' : 'BN4 Blue Moon (Japan)', version: JA ? 'ブルームーン（日本版）' : 'Blue Moon (Japan)' },
	] },
};
const codeAt = (head, at) => String.fromCharCode(...head.subarray(at, at + 4));
// The slot and the edition a file's header names; null for any other game
function editionOf(head) {
	for (const [id, slot] of Object.entries(ROMS)) {
		const rom = slot.editions.find((r) => r.code === codeAt(head, slot.code));
		if (rom) return { id, rom };
	}
	return null;
}
// Battle Network 6's and 5's other versions, by their game code: a player
// who has one is told which it is (on the Japanese page in Japanese, the
// Japanese versions by their own titles)
const OTHERS = JA ? {
	BR6E: 'BN6 Cybeast Falzar です。必要なのは Gregar（グレイガ）',
	BR6P: '欧州版の Cybeast Falzar です。必要なのは日本版か北米版の Gregar（グレイガ）',
	BR6J: '日本版『ロックマンエグゼ6 電脳獣ファルザー』です。必要なのは『電脳獣グレイガ』',
	BR5P: '欧州版の Cybeast Gregar です。必要なのは日本版か北米版',
	BRKE: 'BN5 Team Colonel です。必要なのは北米版の Double Team DS',
	BRBE: 'BN5 Team ProtoMan です。必要なのは北米版の Double Team DS',
	BRBP: '欧州版の Team ProtoMan です。必要なのは北米版の Double Team DS',
	BRBJ: '日本版『ロックマンエグゼ5 チーム オブ ブルース』です。必要なのは『ロックマンエグゼ5 DS ツインリーダーズ』',
	BRKP: '欧州版の Team Colonel です。必要なのは北米版の Double Team DS',
	BRKJ: '日本版『ロックマンエグゼ5 チーム オブ カーネル』です。必要なのは『ロックマンエグゼ5 DS ツインリーダーズ』',
} : {
	BR6E: 'BN6 Cybeast Falzar, not Gregar',
	BR6P: 'BN6 Cybeast Falzar (Europe), not Gregar',
	BR6J: 'Rockman EXE 6 Falzar (Japan), not Gregar',
	BR5P: 'BN6 Cybeast Gregar (Europe), not the USA or Japanese version',
	BRKE: 'BN5 Team Colonel, choose Double Team DS (USA)',
	BRBE: 'BN5 Team ProtoMan, choose Double Team DS (USA)',
	BRBP: 'BN5 Team ProtoMan (Europe), choose Double Team DS (USA)',
	BRBJ: 'Rockman EXE 5 Team of Blues (Japan), choose Twin Leaders DS (Japan)',
	BRKP: 'BN5 Team Colonel (Europe), choose Double Team DS (USA)',
	BRKJ: 'Rockman EXE 5 Team of Colonel (Japan), choose Twin Leaders DS (Japan)',
};
const OTHER_OF = (code) => /^BR[BK]/.test(code) ? 'bn5' : 'bn6';
// "not BN6 Gregar or BN5 Double Team DS", the games offered named
function otherGame() {
	const names = Object.values(ROMS).map((slot) => slot.named);
	if (JA) return names.join(' でも ') + ' でもありません';
	return 'not ' + names.slice(0, -1).join(', ') + ' or ' + names[names.length - 1];
}
// The ROMs among `ids`, by their short names: "BN5", "BN5 and BN4"
function tags(ids) {
	const t = ids.map((id) => id.toUpperCase());
	return t.length > 1 ? t.slice(0, -1).join(', ') + (JA ? ' と ' : ' and ') + t[t.length - 1] : t.join('');
}

// The page's other words, in its language
const W = JA ? {
	stopped: (what) => 'エンジンが止まりました：' + what,
	today: '今日 ',
	runSaved: (when) => 'ランのセーブ：' + when + '。', ready: '準備OK。',
	missing: (what) => 'あと ' + what + ' のROMを追加してください。',
	chooseRoms: '複数のROMをまとめて選べます。', dropRoms: 'ROMをまとめて選ぶか、ここにドロップしてください。',
	noRoms: '対応するROMが見つかりません。フォルダとその直下のサブフォルダを確認してください。',
	emptyZip: 'ZIP内に .gba または .nds がありません', addFiles: 'ROMを追加', pickFiles: 'ROMを選ぶ',
	cartReady: '：準備OK', cartNeeded: '：必須、選んでください',
	game: 'ゲーム',
	notGba: 'GBA または DS の ROM を選んでください', changed: (tag) => tag + 'ですが、中身が違います（パッチ済み、切り詰め、または吸い出しの不良）',
	loading: '少々お待ちください。エンジンを読み込んでいます。',
	checking: (files) => (files.length === 1 ? files[0].name : files.length + ' 個のファイル') + 'を確認中…',
	unreadable: '読み込めませんでした',
	gbaMusic: 'BN5の曲をGBA版で鳴らします。ゲームの Options で変えられます。',
	zipped: (name) => name + ' は圧縮されています。先に展開してください。', refused: (name, why) => name + '：' + why + '。',
	more: (n) => 'ほか ' + n + ' 件。',
	savesNeedRom: 'SAVES を開くには、先に3本のROMをセットしてください。',
	savesAtTitle: 'SAVES はタイトル画面で開きます。ランの途中では開けません。',
	savesPick: '「バックアップを読み込む」を押して、ファイルを選んでください。',
	backedUp: (file) => 'バックアップを保存しました：' + file + '。',
	forget: 'このブラウザから ROM とすべてのセーブを消しますか？',
	keptIn: 'あり', keptNotYet: 'まだ', keptNone: 'まだなし', never: 'まだなし',
	move: '移動', fast: '早送り',
	smooth: (on) => 'なめらか表示：' + (on ? 'オン' : 'オフ'),
	sound: (word) => 'サウンド：' + ({ soft: 'ソフト', mgba: 'mGBA' }[word] || 'GBA'),
} : {
	stopped: (what) => 'The engine stopped: ' + what,
	today: 'Today ',
	runSaved: (when) => 'Run saved ' + when + '.', ready: 'Ready to play.',
	missing: (what) => 'Add ' + what + ' to play.',
	chooseRoms: 'Choose one or more ROMs together.', dropRoms: 'Choose your ROMs together or drop files or a folder here.',
	noRoms: 'No matching ROMs. Look for the USA or Japanese versions in this folder or one level inside it.',
	emptyZip: 'no .gba or .nds file in this ZIP', addFiles: 'Add ROMs', pickFiles: 'Choose ROMs',
	cartReady: ': ready', cartNeeded: ': needed, choose it',
	game: 'Game',
	notGba: 'expected a GBA or DS ROM', changed: (tag) => tag + ', but changed: patched, trimmed or a bad dump',
	loading: 'One moment: the engine is still loading.',
	checking: (files) => 'Checking ' + (files.length === 1 ? files[0].name : files.length + ' files') + '…',
	unreadable: 'could not be read',
	gbaMusic: "BN5 now plays its GBA music. The game's Options change it.",
	zipped: (name) => name + ' could not be opened. Extract the ROM first.', refused: (name, why) => name + ': ' + why + '.',
	more: (n) => 'and ' + n + ' more.',
	savesNeedRom: 'Add all three ROMs before opening SAVES.',
	savesAtTitle: 'SAVES opens on the title: go there first.',
	savesPick: 'Choose the file with Load backup.',
	backedUp: (file) => 'Backup saved: ' + file + '.',
	forget: 'Remove your ROMs and all saves from this browser?',
	keptIn: 'In', keptNotYet: 'Not yet', keptNone: 'None yet', never: 'Never',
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

const verified = new Map();
function kept(id) { return verified.has(id); }
async function restoreRoms() {
	const damaged = [];
	for (const [id, slot] of Object.entries(ROMS)) for (const file of new Set(slot.editions.map((r) => r.file))) {
		if (kept(id)) break;
		const path = ROM_DIR + '/' + file;
		try {
			if (!Module.FS.analyzePath(path).exists) continue;
			const bytes = Module.FS.readFile(path), is = editionOf(bytes);
			const rom = is && is.id === id ? is.rom : slot.editions.find((r) => r.file === file);
			if (bytes.length === slot.size && await sha1(bytes) === rom.sha1) verified.set(id, rom);
			else damaged.push(W.refused(file, W.changed(rom.tag)));
		} catch (e) { damaged.push(W.refused(file, W.unreadable)); }
	}
	return damaged;
}

// Last write across all personal checkpoints, including a set with a gap.
function lastRun() {
	let latest = 0;
	for (const prefix of ['', '2-', '3-']) {
		try {
			const time = Module.FS.stat(DATA + '/savedata/' + prefix + 'run.sav').mtime;
			latest = Math.max(latest, Number(time));
		} catch (e) { /* free slot */ }
	}
	return latest ? when(new Date(latest)) : null;
}
function when(d) {
	if (!d || isNaN(d)) return null;
	const today = new Date().toDateString() === d.toDateString();
	return today ? W.today + d.toTimeString().slice(0, 5) : d.toLocaleDateString(LANG, { day: 'numeric', month: 'short' });
}

// What is kept, in words
function keptWords() {
	const missing = Object.keys(ROMS).filter((id) => !kept(id));
	if (missing.length === Object.keys(ROMS).length) return touchPlay ? W.chooseRoms : W.dropRoms;
	if (missing.length) return W.missing(tags(missing));
	const run = lastRun();
	return run ? W.runSaved(run) : W.ready;
}

function complete() { return Object.keys(ROMS).every(kept); }

function offer(note) {
	const full = complete();
	$('insert').hidden = full;
	$('pick').hidden = full;
	$('pick').querySelector('span').textContent = verified.size ? W.addFiles : W.pickFiles;
	$('pick-folder').hidden = full || !('webkitdirectory' in $('folder'));
	$('play').hidden = !full;
	for (const id of Object.keys(ROMS)) showCart(id);
	say(note ? note + '\n' + keptWords() : keptWords(), !!note);
	if (full) $('play').focus({ preventScroll: true });
}

// ---- the cartridges: an open spot, or the cartridge with its game's title ----

const drawn = {};

function showCart(id) {
	const cart = $('cart-' + id), rom = verified.get(id), caption = cart.querySelector('.caption');
	cart.classList.toggle('in', !!rom);
	cart.setAttribute('aria-label', rom ? rom.tag + W.cartReady : id.toUpperCase() + ' ' + caption.textContent + W.cartNeeded);
	if (!rom || drawn[id]) return;
	drawn[id] = true;
	caption.textContent = rom.version;
	try {
		label(Module.FS.readFile(ROM_DIR + '/' + rom.file), rom.title, ROMS[id].print, cart.querySelector('canvas'));
	} catch (e) { /* (a blank label) */ }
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

// A game's title into its label, as src/launcher/launcher_label.c prints it:
// 8-bit tiles (packed on the GBA after four bytes of their own), a map 32
// tiles wide, each pixel of the label the mean of the light it covers
function label(rom, title, print, canvas) {
	const ds = rom.length === DS_SIZE, tiles = ds ? rom.subarray(title.tiles) : lz77(rom, title.tiles).subarray(4), rows = ds ? 192 : 160;
	const u16 = (o) => rom[o] | rom[o + 1] << 8, light = Array.from({ length: 32 }, (_, i) => (i / 31) ** 2.2);
	const colour = (x, row) => {
		const y = Math.min(Math.max(row, 0), rows - 1), e = u16(title.map + 2 * ((y >> 3) * 32 + (x >> 3)));
		return u16(title.pal + 2 * tiles[(e & 0x3FF) * 64 + (e & 0x800 ? 7 - (y & 7) : y & 7) * 8 + (e & 0x400 ? 7 - (x & 7) : x & 7)]);
	};
	const { width: w, height: h } = canvas, ctx = canvas.getContext('2d'), img = ctx.createImageData(w, h);
	const wide = print.w / w, top = print.mid - wide * h / 2;
	for (let i = 0; i < w * h; ++i) {
		const sum = [0, 0, 0];
		for (let k = 0; k < 64; ++k) {
			const c = colour(Math.floor(print.x + wide * (i % w + ((k & 7) + 0.5) / 8)), Math.floor(top + wide * (Math.floor(i / w) + ((k >> 3) + 0.5) / 8)));
			for (let j = 0; j < 3; ++j) sum[j] += light[c >> 5 * j & 31];
		}
		for (let j = 0; j < 3; ++j) img.data[i * 4 + j] = Math.round((sum[j] / 64) ** (1 / 2.2) * 255);
		img.data[i * 4 + 3] = 255;
	}
	ctx.putImageData(img, 0, 0);
	// (a cartridge's label has round corners, a card's its lower left cut)
	const cut = ds ? [[0, h - 4, 1], [0, h - 3, 2], [0, h - 2, 3], [0, h - 1, 4]] : [[0, 0, 1], [w - 1, 0, 1], [0, h - 1, 1], [w - 1, h - 1, 1]];
	for (const [x, y, n] of cut) ctx.clearRect(x, y, n, 1);
}

function start() {
	if (!ready || started || checking || !complete()) return;
	started = true;
	$('menu-place').textContent = W.game;
	document.body.classList.add('playing');
	track('game-start', { input: touchPlay ? 'touch' : 'keys' });
	gate.hidden = true;
	if (touchPlay) {
		// (the canvas takes its size from the page: SDL follows it, rotations too)
		document.body.classList.add('touch-play');
		canvas.style.removeProperty('width');
		canvas.style.removeProperty('height');
		if (document.documentElement.requestFullscreen) document.documentElement.requestFullscreen({ navigationUI: 'hide' }).catch(() => {});
		keepAwake();
		Module.callMain(['--rom-dir', ROM_DIR, '--data-dir', DATA, '--window', '--touch', '--smooth-motion', smoothOn() ? 'on' : 'off'].concat(soundArgs()));
		return;
	}
	fit();
	window.scrollTo(0, 0);
	canvas.focus();
	Module.callMain(['--rom-dir', ROM_DIR, '--data-dir', DATA, '--window', '--size', '240x160', '--smooth-motion', smoothOn() ? 'on' : 'off'].concat(soundArgs()));
}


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
	if (file.size > DS_SIZE + ROM_SIZE) return null;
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
	const is = editionOf(head);
	if (!is) {
		const code = codeAt(head, 0xAC), other = OTHERS[code], slot = other && OTHER_OF(code);
		return { slot, why: other || otherGame(), reason: other ? 'version' : 'other-game', gba: slot === 'bn5' && file.size === ROM_SIZE && file };
	}
	const { id, rom } = is, changed = W.changed(rom.tag);
	if (file.size !== ROMS[id].size) return { slot: id, why: changed, reason: 'size' };
	const bytes = new Uint8Array(await file.arrayBuffer());
	if ((await sha1(bytes)) !== rom.sha1) return { slot: id, why: changed, reason: 'changed' };
	if (kept(id)) return { id, duplicate: true };
	// (BN6's in place of any .gba but the extra ROMs': the page kept one ROM before)
	const FS = Module.FS, extra = (name) => name === BN5_GBA || Object.keys(ROMS).some((k) => k !== 'bn6' && ROMS[k].editions.some((r) => r.file === name));
	for (const name of FS.readdir(ROM_DIR))
		if (name === rom.file || (id === 'bn6' && /\.gba$/i.test(name) && !extra(name))) FS.unlink(ROM_DIR + '/' + name);
	FS.writeFile(ROM_DIR + '/' + rom.file, bytes);
	verified.set(id, rom);
	return { id };
}

// BN5's GBA version fills no slot. Chosen beside the DS ROM it is kept for its
// music alone (src/audio/bn5_gba.h), which settings.ini turns on as the game's
// Options would.
const BN5_GBA = 'bn5c.gba';
async function takeMusic(file) {
	const FS = Module.FS, path = DATA + '/settings.ini', line = 'bn5_music = gba', had = /^bn5_music *=.*$/m;
	FS.writeFile(ROM_DIR + '/' + BN5_GBA, new Uint8Array(await file.arrayBuffer()));
	const old = FS.analyzePath(path).exists ? FS.readFile(path, { encoding: 'utf8' }) : '';
	FS.writeFile(path, had.test(old) ? old.replace(had, line) : old + line + '\n');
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
	let took = 0, matched = false, music = null;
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
		} else if (r.gba && !music) {
			music = { name: file.name, ...r };   // (the DS ROM may still come)
		} else {
			refused.push(r.zipped ? W.zipped(file.name) : W.refused(file.name, r.why));
			track('rom-rejected', { reason: r.reason });
		}
	}
	const keep = music && kept('bn5') && await takeMusic(music.gba).then(() => true, () => false);
	if (music && !keep) {
		refused.push(W.refused(music.name, kept('bn5') ? W.unreadable : music.why));
		track('rom-rejected', { reason: music.reason });
	}
	for (const [id, why] of close) if (!kept(id)) refused.push(why);
	if (library && !matched && !refused.length) refused.push(W.noRoms);
	checking = false;
	$('play').disabled = $('rom').disabled = $('folder').disabled = false;
	if (took || keep) persist();
	if (!refused.length && took && complete()) { start(); return; }
	const lines = refused.slice(0, 4);
	if (refused.length > 4) lines.push(W.more(refused.length - 4));
	offer(lines.join('\n'));
	if (keep && !lines.length) say(W.gbaMusic + '\n' + keptWords());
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
	if (checking || !complete()) { say(W.savesNeedRom); return false; }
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
	for (const id of Object.keys(ROMS)) $('kept-' + id).textContent = kept(id) ? W.keptIn : W.keptNotYet;
	$('kept-run').textContent = lastRun() || W.keptNone;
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
