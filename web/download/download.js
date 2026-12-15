// Download links start at the GitHub releases page. The live release supplies
// direct URLs, sizes and the 3DS QR code. Without script every system is listed.
'use strict';

const WORDS = LANG === 'ja' ? {
	device: 'この端末', files: 'GitHubでファイルを見る', missing: tag => `${tag}にはありません`,
	download: 'ダウンロード', copy: 'コピー', copied: 'コピーしました', selected: '選択しました',
	qr: tag => `3DS版のQRコード（${tag}）`,
} : {
	device: 'This device', files: 'View files on GitHub', missing: tag => `Unavailable in ${tag}`,
	download: 'Download', copy: 'Copy', copied: 'Copied', selected: 'Selected',
	qr: tag => `QR code of the 3DS title's link, ${tag}`,
};

const device = detectPlatform();
const entries = [...document.querySelectorAll('#systems [data-os]')];

// Build both pickers from the actual downloads. A link like download/#3ds
// selects the same build on desktop, mobile, Back and language changes.
(() => {
	const picker = document.querySelector('.picker');
	const nav = picker.querySelector('nav');
	const select = picker.querySelector('select');
	const language = document.querySelector('.pet-bar .lang');
	const links = new Map();
	for (const heading of document.querySelectorAll('#systems .group')) {
		const group = document.createElement('optgroup');
		group.label = heading.textContent;
		select.append(group);
		nav.append(heading.cloneNode(true));
		for (const entry of heading.nextElementSibling.children) {
			const os = entry.dataset.os;
			const name = PLATFORMS[os];
			group.append(new Option(name, os));
			const link = document.createElement('a');
			link.href = '#' + os;
			link.append(entry.querySelector('.icon').cloneNode(), name);
			nav.append(link);
			links.set(os, link);
			if (os === device && device !== 'browser') {
				const badge = document.createElement('span');
				badge.className = 'device';
				badge.textContent = WORDS.device;
				entry.querySelector('.name').append(badge);
			}
			for (const a of entry.querySelectorAll('[data-umami-event]')) {
				a.dataset.umamiEventPlatform = os;
				a.dataset.umamiEventSlot = os === device ? 'best' : 'list';
			}
		}
	}
	function choose() {
		const asked = location.hash.slice(1);
		const os = links.has(asked) ? asked : device;
		select.value = os;
		language.hash = os;
		for (const entry of entries) {
			const active = entry.dataset.os === os;
			const link = links.get(entry.dataset.os);
			entry.hidden = !active;
			if (active) link.setAttribute('aria-current', 'location');
			else link.removeAttribute('aria-current');
		}
	}
	choose();
	picker.hidden = false;
	document.querySelector('.downloads').classList.add('ready');
	select.addEventListener('change', () => { location.hash = select.value; });
	window.addEventListener('hashchange', () => {
		// In-page links such as #rom leave the current build selected.
		if (location.hash && !links.has(location.hash.slice(1))) return;
		choose();
		const top = document.getElementById('systems');
		if (top.getBoundingClientRect().top < 72) top.scrollIntoView();
	});
})();

// ---- Copy: the ROM's checksum, the AltStore source's address ----

document.addEventListener('click', async (e) => {
	const button = e.target.closest('button.copy');
	if (!button) return;
	try {
		await navigator.clipboard.writeText(button.dataset.copy);
		button.textContent = WORDS.copied;
	} catch (err) {
		// (no clipboard: the text selected, to copy by hand)
		const code = button.parentElement.querySelector('code');
		if (code) getSelection().selectAllChildren(code);
		button.textContent = WORDS.selected;
	}
	setTimeout(() => { button.textContent = WORDS.copy; }, 2000);
});

// ---- the files: the newest GitHub release, an alpha's pre-release too ----

// a phone or tablet, whatever system the page was asked for
const OWN_TAB = ['android', 'ios'].includes(device);

(async () => {
	const repo = 'saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless';
	const hint = document.getElementById('release-hint');
	// Keep the fallback links usable through a slow or unavailable API.
	for (const link of document.querySelectorAll('[data-asset]')) {
		// A trip to the release list isn't a download.
		link.removeAttribute('data-umami-event');
		if (!link.classList.contains('get')) continue;
		link.dataset.format = link.textContent;
		link.textContent = WORDS.files;
	}
	let release;
	try {
		// (releases/latest skips pre-releases, and the 0.x alphas are ones:
		// the newest published release of any kind, the list's first)
		const res = await fetch(`https://api.github.com/repos/${repo}/releases?per_page=10`, { headers: { Accept: 'application/vnd.github+json' } });
		if (!res.ok) throw new Error(res.status);
		release = (await res.json()).find((r) => !r.draft);
		if (!release?.assets?.length) throw new Error('none');
	} catch (e) {
		return;
	}
	const date = new Date(release.published_at).toLocaleDateString(LANG, { year: 'numeric', month: 'short', day: 'numeric' });
	hint.replaceChildren();
	const notes = document.createElement('a');
	notes.href = release.html_url;
	notes.textContent = release.tag_name;
	notes.dataset.umamiEvent = 'outbound';
	notes.dataset.umamiEventTo = 'release';
	hint.append(notes, ` · ${date}`);
	const find = (names) => names.split(' ').map((n) => release.assets.find((x) => x.name === n)).find(Boolean);
	for (const a of document.querySelectorAll('[data-asset], [data-needs]')) {
		const asset = find(a.dataset.asset || a.dataset.needs);
		const main = a.classList.contains('get');
		if (!asset) {
			a.setAttribute('aria-disabled', 'true');
			a.removeAttribute('href');
			a.removeAttribute('data-umami-event');
			if (main) a.textContent = WORDS.missing(release.tag_name);
			continue;
		}
		// SideStore and AltStore have their own protocol links.
		if (a.dataset.needs) continue;
		a.href = asset.browser_download_url;
		a.dataset.umamiEvent = 'download';
		if (OWN_TAB) { a.target = '_blank'; a.rel = 'noopener'; }
		a.dataset.umamiEventFile = asset.name;
		a.dataset.umamiEventVersion = release.tag_name;
		if (asset.digest) a.title = asset.digest;
		if (main) {
			a.textContent = LANG === 'ja' ? a.dataset.format + 'をダウンロード' : WORDS.download + ' ' + a.dataset.format;
			const size = document.createElement('span');
			size.className = 'size';
			size.textContent = (asset.size / 1048576).toFixed(1) + ' MB';
			a.append(' ', size);
		}
	}
	// the 3DS title's link as a QR code, for FBI's Remote Install, which
	// downloads a CIA and installs it on the HOME Menu
	const cia = release.assets.find((x) => x.name === 'cyberworld-endless.cia');
	const modules = cia && typeof qr === 'function' ? qr(cia.browser_download_url) : null;
	if (modules) for (const code of document.querySelectorAll('.qr .code')) code.replaceChildren(qrSvg(modules, WORDS.qr(release.tag_name)));
})();

// ---- after a download: a thank-you, every time ----

// A download (a link to a release's file, which the list's are once the
// release is read, or a button adding the AltStore source, the iPhone's way
// to the app) opens a mail from Saschb2b beside it: thanks, a coffee, the
// Discord, the repository and its issues. The download goes on as without it: the dialog
// opens after the click has done its work, and its own links open a new
// tab, never over the download's navigation. The 3DS's QR code is scanned
// by FBI, not clicked here: it has no thanks. Shown after every download.
//
// Where the browser shows the file's address in place of this page (an
// app's own browser, some phones'), the mail went with the page. So a
// download is remembered for this tab until its mail is closed or one of
// its links taken, and the page shown again within ten minutes (Back from
// the empty page) opens the mail it owes.
(() => {
	const dialog = document.getElementById('thanks');
	if (!dialog || typeof dialog.showModal !== 'function') return;
	const DOWNLOAD = 'a[href*="/releases/download/"], a[href*="/releases/latest/download/"], a[data-needs]:not([aria-disabled="true"])';
	const KEY = 'cw-thanks', OWED_FOR = 10 * 60 * 1000;
	let from = null;
	let pressedOutside = false;

	// Keep the initial choice short. Once the file is on its way, leave
	// the selected system's steps open behind the thank-you.
	function showSteps() {
		const steps = document.querySelector('.builds .entry:not([hidden]) .how');
		if (steps) steps.open = true;
	}

	// (the download whose mail is still owed: its system and when)
	const owe = (platform) => {
		try { sessionStorage.setItem(KEY, JSON.stringify({ platform, at: Date.now() })); } catch (e) { /* no storage: the mail once, as before */ }
	};
	const settle = () => {
		try { sessionStorage.removeItem(KEY); } catch (e) { /* nothing kept */ }
	};
	const owed = () => {
		try {
			const kept = JSON.parse(sessionStorage.getItem(KEY));
			if (kept && Date.now() - kept.at < OWED_FOR) return kept;
		} catch (e) { /* none */ }
		settle();
		return null;
	};

	document.addEventListener('click', (e) => {
		const link = e.target.closest(DOWNLOAD);
		if (!link || dialog.open) return;
		const platform = link.dataset.umamiEventPlatform || 'website';
		from = link;
		if (link.closest('.builds')) showSteps();
		owe(platform);
		setTimeout(() => {
			if (dialog.open) return;
			dialog.showModal();
			track('thanks-open', { platform, on: 'download' });
		});
	});
	// (the page shown again, loaded anew or kept as it was left: the mail
	// still open there is the one owed)
	window.addEventListener('pageshow', () => {
		const kept = owed();
		if (!kept || dialog.open) return;
		if (kept.platform !== 'website') showSteps();
		dialog.showModal();
		track('thanks-open', { platform: kept.platform, on: 'return' });
	});
	dialog.querySelector('.close').addEventListener('click', () => dialog.close());
	// (Tab goes round the window, from its last link to Close and back)
	dialog.addEventListener('keydown', (e) => {
		if (e.key !== 'Tab') return;
		const stops = dialog.querySelectorAll('a[href], button');
		const first = stops[0], last = stops[stops.length - 1];
		if (document.activeElement !== (e.shiftKey ? first : last)) return;
		e.preventDefault();
		(e.shiftKey ? last : first).focus();
	});
	// (a click on the dialog itself is outside its window; a press that began
	// in the window, text selected and let go outside, is not one; a link of
	// the mail taken is the mail read)
	dialog.addEventListener('pointerdown', (e) => { pressedOutside = e.target === dialog; });
	dialog.addEventListener('click', (e) => {
		if (e.target.closest('a[href]')) settle();
		if (e.target === dialog && pressedOutside) dialog.close();
		pressedOutside = false;
	});
	// (back to the link the download came from, as the keyboard left it)
	dialog.addEventListener('close', () => {
		settle();
		if (from && from.isConnected) from.focus({ preventScroll: true });
		from = null;
	});
})();

// A QR code's modules as an SVG, dark on white with its quiet zone.
function qrSvg(modules, label) {
	const ns = 'http://www.w3.org/2000/svg', n = modules.length + 8;
	const svg = document.createElementNS(ns, 'svg');
	svg.setAttribute('viewBox', `0 0 ${n} ${n}`);
	svg.setAttribute('shape-rendering', 'crispEdges');
	svg.setAttribute('role', 'img');
	svg.setAttribute('aria-label', label);
	const back = document.createElementNS(ns, 'rect');
	back.setAttribute('width', n);
	back.setAttribute('height', n);
	back.setAttribute('fill', '#fff');
	let d = '';
	modules.forEach((row, y) => row.forEach((dark, x) => { if (dark) d += `M${x + 4} ${y + 4}h1v1h-1z`; }));
	const path = document.createElementNS(ns, 'path');
	path.setAttribute('d', d);
	path.setAttribute('fill', '#000');
	svg.append(back, path);
	return svg;
}
