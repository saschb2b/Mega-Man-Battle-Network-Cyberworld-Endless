// Home page. Show one moment at a time, keeping each one directly linkable.
'use strict';

const still = window.matchMedia('(prefers-reduced-motion: reduce)').matches ||
	navigator.connection?.saveData || !('IntersectionObserver' in window);

(() => {
	const scenes = document.querySelector('.scenes');
	const articles = [...scenes.querySelectorAll('article')];
	const nav = document.createElement('nav');
	nav.setAttribute('aria-labelledby', 'inside');
	const toggle = document.createElement('button');
	toggle.className = 'toggle';
	toggle.type = 'button';
	document.querySelector('.tour .band').append(toggle);
	const ja = LANG === 'ja';
	let current, clip;
	let paused = still;
	let visible = !('IntersectionObserver' in window);

	function playback() {
		toggle.textContent = paused ? (ja ? '再生' : 'Play') : (ja ? '一時停止' : 'Pause');
		toggle.classList.toggle('paused', paused);
		if (!paused && visible && !document.hidden) {
			const requested = clip;
			clip.play().catch(err => {
				if (requested === clip && err.name !== 'AbortError') {
					paused = true;
					playback();
				}
			});
		} else clip.pause();
	}

	function show(selected) {
		if (current === selected) return;
		if (clip) clip.pause();
		current = selected;
		clip = current.querySelector('video');
		if (clip.currentTime) clip.currentTime = 0;
		for (const [i, article] of articles.entries()) {
			article.inert = article !== current;
			nav.children[i].style.removeProperty('--played');
			if (article === current) nav.children[i].setAttribute('aria-current', 'location');
			else nav.children[i].removeAttribute('aria-current');
		}
		playback();
	}

	function fromAddress() {
		show(articles.find(a => '#' + a.id === location.hash) || articles[0]);
	}

	for (const [i, article] of articles.entries()) {
		const video = article.querySelector('video');
		const next = articles[(i + 1) % articles.length];
		video.controls = video.loop = false;
		const link = document.createElement('a');
		link.href = '#' + article.id;
		const thumb = new Image(81, 54);
		thumb.alt = '';
		thumb.src = video.poster;
		link.append(thumb, article.querySelector('h3').textContent);
		video.addEventListener('timeupdate', () => {
			if (video !== clip || !video.duration) return;
			const progress = video.currentTime / video.duration;
			link.style.setProperty('--played', progress);
			// Give the following clip time to buffer without fetching the whole gallery.
			if (progress > 0.7 && !still && !video.paused) next.querySelector('video').preload = 'auto';
		});
		video.addEventListener('ended', () => {
			if (video !== clip) return;
			if (!still && !paused && visible && !document.hidden) show(next);
			else {
				paused = true;
				playback();
			}
		});
		article.addEventListener('focusin', () => {
			// Keep the wiki link in place while someone is using the keyboard.
			paused = true;
			playback();
		});
		link.addEventListener('click', e => {
			if (e.ctrlKey || e.metaKey || e.shiftKey || e.altKey) return;
			e.preventDefault();
			history.replaceState(history.state, '', link.hash);
			show(article);
			track('scene', { from: article.id });
		});
		nav.append(link);
	}
	scenes.append(nav);
	toggle.addEventListener('click', () => {
		paused = !paused;
		playback();
	});
	window.addEventListener('hashchange', fromAddress);
	document.addEventListener('visibilitychange', playback);
	fromAddress();
	if ('IntersectionObserver' in window) {
		new IntersectionObserver(([entry]) => {
			visible = entry.intersectionRatio >= 0.25;
			playback();
		}, { threshold: 0.25 }).observe(scenes);
	}
})();

// The trailer plays muted in view on larger screens. Sound starts it from
// the beginning. A deliberate pause survives scrolling away and back.
(() => {
	const v = document.querySelector('video.trailer');
	const sound = document.querySelector('.theater .sound');
	const ja = LANG === 'ja';
	if (still || !window.matchMedia('(min-width: 700px)').matches) {
		v.muted = v.loop = false;
		// Leave the whole opening shot visible until the visitor presses Play.
		const watch = document.createElement('button');
		watch.className = 'watch';
		watch.textContent = ja ? 'トレーラーを再生' : 'Watch trailer';
		watch.addEventListener('click', () => {
			v.controls = true;
			watch.remove();
			v.play().catch(() => { /* native controls remain available */ });
		});
		v.addEventListener('play', () => track('trailer-play', { from: 'home' }), { once: true });
		v.after(watch);
		v.controls = false;
		return;
	}
	const toggle = document.createElement('button');
	toggle.className = 'toggle';
	sound.parentElement.prepend(toggle);
	const expand = document.createElement('button');
	expand.className = 'expand';
	expand.title = ja ? '全画面' : 'Full screen';
	if (document.fullscreenEnabled) sound.after(expand);

	let paused = false;
	function play() {
		v.play().catch(err => {
			if (err.name !== 'AbortError') v.controls = true;
		});
	}
	function update() {
		toggle.classList.toggle('paused', v.paused);
		toggle.title = v.paused ? (ja ? '再生' : 'Play trailer') : (ja ? '一時停止' : 'Pause trailer');
		sound.querySelector('span').textContent = ja ? (v.muted ? '音を出す' : '音を消す') : v.muted ? 'Sound on' : 'Sound off';
		sound.querySelector('.icon').className = 'icon ' + (v.muted ? 'i-sound' : 'i-muted');
	}
	v.controls = sound.hidden = false;
	for (const event of ['play', 'pause', 'volumechange']) v.addEventListener(event, update);
	update();
	const seen = new IntersectionObserver(([entry]) => {
		if (entry.intersectionRatio < 0.3) v.pause();
		else if (!paused) play();
	}, { threshold: 0.3 });
	seen.observe(v);
	toggle.addEventListener('click', () => {
		paused = !v.paused;
		if (paused) v.pause();
		else play();
	});
	sound.addEventListener('click', () => {
		v.muted = !v.muted;
		if (!v.muted) {
			track('trailer-sound');
			v.currentTime = 0;
			paused = false;
			play();
		}
	});
	expand.addEventListener('click', () => v.requestFullscreen().catch(() => { v.controls = true; }));
	document.addEventListener('fullscreenchange', () => { v.controls = document.fullscreenElement === v; });
})();
