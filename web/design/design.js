// The static topic links and full guide work without script. Keep the same
// fragments for direct links, browser history and switching language.
(() => {
	const picker = document.querySelector('.picker');
	const search = picker.querySelector('input');
	const select = picker.querySelector('select');
	const topics = [...document.querySelectorAll('.topics a')];
	const pages = [...document.querySelectorAll('.examples article')];
	const other = document.querySelector('.pet-bar .lang');
	const byId = id => pages.find(page => page.id === id);
	for (const section of document.querySelectorAll('.topics div')) {
		const group = document.createElement('optgroup');
		group.label = section.querySelector('h2').textContent;
		for (const link of section.querySelectorAll('a')) {
			group.append(new Option(link.textContent, link.hash.slice(1)));
		}
		select.append(group);
	}
	function filter() {
		const term = search.value.toLowerCase().trim();
		for (const link of topics) {
			const page = byId(link.hash.slice(1));
			const content = page.querySelector('.copy').textContent + ' ' + (page.querySelector('.tokens')?.textContent || '');
			link.hidden = !content.toLowerCase().includes(term);
			link.parentNode.hidden = !link.parentNode.querySelector('a:not([hidden])');
		}
		picker.querySelector('p').hidden = topics.some(a => !a.hidden);
	}
	function show(event) {
		const current = byId(location.hash.slice(1)) || pages[0];
		for (const page of pages) {
			page.hidden = page !== current;
			if (page.hidden) page.querySelector('video')?.pause();
		}
		for (const link of topics) {
			if (link.hash.slice(1) === current.id) link.setAttribute('aria-current', 'location');
			else link.removeAttribute('aria-current');
		}
		select.value = current.id;
		other.hash = current.id;
		if (event) {
			search.value = '';
			filter();
			if (document.activeElement !== select) current.querySelector('h2').focus({preventScroll: true});
			document.querySelector('.guide').scrollIntoView({block: 'start'});
		}
	}
	for (const link of document.querySelectorAll('.samples a')) {
		link.onclick = event => {
			if (event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
			event.preventDefault();
			const hero = link.closest('article').querySelector('.example');
			hero.href = hero.firstChild.src = link.href;
			hero.firstChild.alt = link.textContent;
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
	picker.hidden = false;
	show();
})();
