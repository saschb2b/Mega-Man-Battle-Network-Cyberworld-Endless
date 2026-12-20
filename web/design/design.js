// Every destination is an anchor in the static guide. Enhance it in place
// so history, language switching and links from Markdown agree.
(() => {
	const picker = document.querySelector('.picker');
	const search = picker.querySelector('input');
	const select = picker.querySelector('select');
	const topics = [...document.querySelectorAll('.topics a')];
	const modes = [...document.querySelectorAll('.modes a')];
	const pages = [...document.querySelectorAll('.examples article')];
	const other = document.querySelector('.pet-bar .lang');
	const byId = id => document.getElementById(id);
	const modeFor = id => ['components', 'compositions'].includes(id.split('/')[0]) ? id.split('/')[0] : 'guide';
	const title = document.title;
	let current, mode;
	function mark(link, active) {
		if (active) link.setAttribute('aria-current', 'location');
		else link.removeAttribute('aria-current');
	}
	function filter() {
		const term = search.value.toLowerCase().trim();
		for (const link of topics) {
			const id = link.hash.slice(1);
			link.hidden = term ? !byId(id).textContent.toLowerCase().includes(term) : modeFor(id) !== mode;
		}
		for (const group of document.querySelectorAll('.topics div')) {
			group.hidden = !group.querySelector('a:not([hidden])');
		}
		picker.querySelector('p').hidden = topics.some(a => !a.hidden);
	}
	function pickMode() {
		select.replaceChildren();
		const top = modes.find(link => modeFor(link.hash.slice(1)) === mode);
		if (mode !== 'guide') select.append(new Option(top.textContent, mode));
		for (const section of document.querySelectorAll('.topics div:not([hidden])')) {
			const group = document.createElement('optgroup');
			group.label = section.querySelector('h2').textContent;
			for (const link of section.querySelectorAll('a')) {
				group.append(new Option(link.textContent, link.hash.slice(1)));
			}
			select.append(group);
		}
	}
	function show(event) {
		const target = byId(location.hash.slice(1));
		const next = target?.closest('.examples article') || pages[0];
		const section = target?.matches('.sheet') ? target.id : next.id;
		const changed = current !== next;
		current = next;
		const previousMode = mode;
		mode = modeFor(current.id);
		document.title = current.querySelector('h2').textContent + ' · ' + title;
		for (const page of pages) {
			page.hidden = page !== current;
			if (page.hidden) page.querySelector('video')?.pause();
		}
		for (const sheet of current.querySelectorAll('.sheet')) sheet.hidden = (sheet.id || current.id) !== section;
		for (const link of current.querySelectorAll('.sections a')) mark(link, link.hash.slice(1) === section);
		for (const link of modes) mark(link, modeFor(link.hash.slice(1)) === mode);
		for (const link of topics) mark(link, link.hash.slice(1) === current.id);
		if (changed) {
			search.value = '';
			filter();
			pickMode();
			select.value = current.id;
			const active = document.querySelector('.topics [aria-current]');
			const aside = picker.parentNode;
			if (previousMode !== mode || !active) aside.scrollTop = 0;
			if (active && (active.offsetTop < aside.scrollTop + picker.offsetHeight ||
				active.offsetTop + active.offsetHeight > aside.scrollTop + aside.clientHeight)) {
				aside.scrollTop = active.offsetTop - aside.clientHeight / 2;
			}
		}
		other.hash = section;
		if (event || location.hash) {
			if (event && changed && document.activeElement !== select) current.querySelector('h2').focus({preventScroll: true});
			document.querySelector('.modes').scrollIntoView({block: 'start'});
		}
	}
	// Reuse the overview cards. Specs and Accessibility keep the same example.
	for (const page of pages) {
		const selectors = page.querySelectorAll('.variant');
		if (!selectors.length) continue;
		const examples = page.querySelectorAll('.grid .tile');
		if (examples.length < 2) continue;
		for (const menu of selectors) {
			menu.hidden = false;
			for (const link of examples) menu.append(new Option(link.querySelector('strong').textContent));
			menu.onchange = () => {
				for (const otherMenu of selectors) {
					otherMenu.selectedIndex = menu.selectedIndex;
					otherMenu.nextElementSibling.replaceWith(examples[menu.selectedIndex].cloneNode(true));
				}
			};
		}
	}
	for (const list of document.querySelectorAll('.anatomy')) {
		const frame = list.closest('.specimen').querySelector('.frame');
		list.previousElementSibling.hidden = false;
		const buttons = [...list.querySelectorAll('button')];
		function highlight(button) {
			frame.querySelector('i')?.remove();
			const region = button?.parentNode.querySelector('template').content;
			if (region) frame.append(region.cloneNode(true));
		}
		for (const button of buttons) {
			const row = button.parentNode;
			button.hidden = false;
			button.onclick = () => {
				const active = button.getAttribute('aria-pressed') === 'false';
				for (const b of buttons) b.setAttribute('aria-pressed', String(active && b === button));
				highlight(active ? button : null);
			};
			row.onmouseenter = () => highlight(button);
			row.onfocusin = () => {
				highlight(button);
				const image = frame.getBoundingClientRect();
				const item = row.getBoundingClientRect();
				if (item.left < image.right && item.top < image.bottom) {
					window.scrollBy(0, item.top - image.bottom - 8);
				}
			};
			row.onmouseleave = row.onfocusout = () => highlight(list.querySelector('[aria-pressed="true"]'));
		}
	}
	for (const link of document.querySelectorAll('.samples a')) {
		link.onclick = event => {
			if (event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
			event.preventDefault();
			const hero = link.closest('.preview').querySelector('.example');
			hero.href = link.href;
			const frame = link.querySelector('.frame').cloneNode(true);
			frame.querySelector('img').alt = link.textContent;
			hero.querySelector('.frame').replaceWith(frame);
			link.parentNode.querySelector('[aria-current]').removeAttribute('aria-current');
			link.setAttribute('aria-current', 'true');
			if (hero.getBoundingClientRect().top < 80) hero.scrollIntoView({block: 'center'});
		};
	}
	select.onchange = () => { location.hash = select.value; };
	search.oninput = filter;
	search.onkeydown = event => {
		if (event.key === 'Enter') topics.find(a => !a.hidden)?.click();
	};
	window.addEventListener('hashchange', show);
	// A fresh deep link also gets the browser’s native anchor scroll on load.
	window.addEventListener('load', () => {
		if (location.hash) document.querySelector('.modes').scrollIntoView({block: 'start'});
	});
	picker.hidden = false;
	show();
})();
