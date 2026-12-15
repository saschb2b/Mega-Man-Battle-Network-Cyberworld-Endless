// The wiki's search and its Random page, over the index the build writes
// (wiki/search.json, tools/site_wiki.py): each article's title, old titles,
// summary, headings and words. Typed words are looked up in the visitor's
// browser; nothing typed is sent anywhere. Without the script the search's
// box leads to All pages.
'use strict';

(() => {
	const form = document.querySelector('.wiki-search');
	if (!form) return;
	const input = form.querySelector('input');
	const list = form.querySelector('ul');
	const root = form.dataset.root;
	let index = null;
	let loading = null;

	function load() {
		loading = loading || fetch(form.dataset.index).then((r) => r.json()).then((d) => { index = d; }, () => { index = []; });
		return loading;
	}

	// (every typed word must be somewhere in the article; where decides its place)
	function score(page, terms) {
		const title = page.t.toLowerCase();
		const old = page.r.join('\n').toLowerCase();
		const heads = page.h.join('\n').toLowerCase();
		const summary = page.s.toLowerCase();
		const words = page.x.toLowerCase();
		let total = 0;
		for (const term of terms) {
			let s = 0;
			if (title === term) s = 200;
			else if (title.startsWith(term)) s = 120;
			else if (title.includes(term)) s = 80;
			else if (old.includes(term)) s = 60;
			else if (heads.includes(term)) s = 30;
			else if (summary.includes(term)) s = 20;
			else if (words.includes(term)) s = 5;
			if (!s) return 0;
			total += s;
		}
		return total;
	}

	function show() {
		const terms = input.value.toLowerCase().split(/\s+/).filter(Boolean);
		list.textContent = '';
		if (!terms.length || !index) { list.hidden = true; return; }
		const found = index.map((p) => [score(p, terms), p]).filter(([s]) => s > 0)
			.sort((a, b) => b[0] - a[0] || a[1].t.localeCompare(b[1].t)).slice(0, 8);
		for (const [, p] of found) {
			const li = document.createElement('li');
			const a = document.createElement('a');
			a.className = 'row';
			a.href = root + p.u;
			a.dataset.umamiEvent = 'wiki-search-open';
			const b = document.createElement('b');
			b.textContent = p.t;
			const s = document.createElement('span');
			s.textContent = p.s;
			a.append(b, s);
			li.append(a);
			list.append(li);
		}
		if (!found.length) {
			const li = document.createElement('li');
			li.className = 'none';
			const all = document.createElement('a');
			all.href = form.action;
			all.textContent = input.dataset.all;
			li.append(index.length ? input.dataset.none : input.dataset.error, ' ', all);
			list.append(li);
		}
		list.hidden = false;
	}

	input.addEventListener('focus', (e) => {
		if (!list.contains(e.relatedTarget)) load().then(show);
	});
	form.addEventListener('focusout', (e) => {
		if (!form.contains(e.relatedTarget)) list.hidden = true;
	});
	input.addEventListener('input', () => load().then(show));
	form.addEventListener('submit', (e) => {
		e.preventDefault();
		load().then(() => { show(); const first = list.querySelector('a.row'); if (first) location.href = first.href; });
	});
	// up and down through the finds, as on the PET; Escape closes them
	form.addEventListener('keydown', (e) => {
		const rows = [...list.querySelectorAll('a')];
		if (e.key === 'Escape' && !list.hidden) {
			e.preventDefault();
			input.focus();
			list.hidden = true;
			return;
		}
		if (list.hidden || (e.key !== 'ArrowDown' && e.key !== 'ArrowUp') || !rows.length) return;
		e.preventDefault();
		const i = rows.indexOf(document.activeElement);
		const next = e.key === 'ArrowDown' ? i + 1 : i - 1;
		if (next < 0 || next >= rows.length) input.focus();
		else rows[next].focus();
	});
	document.addEventListener('click', (e) => { if (!form.contains(e.target)) list.hidden = true; });
	// (All pages opened by the search without the script: its ?q= looked up now)
	const asked = new URLSearchParams(location.search).get('q');
	if (asked) { input.value = asked; load().then(show); }

	// Random page: any article but this one
	for (const a of document.querySelectorAll('[data-wiki-random]')) {
		a.addEventListener('click', (e) => {
			e.preventDefault();
			load().then(() => {
				const here = new URL('.', location.href).href;
				const others = (index || []).map((p) => new URL(root + p.u, location.href).href).filter((u) => u !== here);
				location.href = others.length ? others[Math.floor(Math.random() * others.length)] : a.href;
			});
		});
	}
})();
