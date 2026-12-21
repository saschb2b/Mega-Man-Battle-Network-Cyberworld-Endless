#!/usr/bin/env python3
"""The project's pages (web/) and their Japanese ones (web/ja/), as search
engines and visitors meet them: each page's language, its canonical address,
its hreflang links to both and the bar's link to the other; the two kept in
step (the same ids, which the shared scripts look up, the same pictures and
clips, the same scripts and styles and the downloads' systems in the same
order); and every link between the pages, to their files and to their
anchors, there, the wiki's articles and sections among them. The FAQ's old
addresses (faq/, ja/faq/) are held as forwarding pages: each of its 25
letters' anchors leads to a section the wiki has, both languages by the same
map, and the FAQPage data the build writes is the wiki's article's. The
versions page is checked as the build makes
it (tools/site_versions.py over its template): every release in docs/releases
and the CHANGELOG there, newest first, in both languages, each with its links,
and its feed. The press page (press/) is held to what a writer takes from it:
the systems the downloads list, the newest release's version and date from the
build, the trailer's file, each picture a link to its file, its outbound links
counted, Capcom's notice, and no word about money; and every page's footer
leads to it. Standard library only; build.py test runs it after the C tests."""
import html.parser
import json
import os
import re
import struct
import sys
import urllib.parse
import xml.etree.ElementTree as ET

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WEB = os.path.join(ROOT, 'web')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import site_design  # noqa: E402
import ui_design  # noqa: E402
import site_versions  # noqa: E402
import site_wiki  # noqa: E402
import trailers  # noqa: E402

SITE_URL = 'https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/'
PAGES = ('', 'download/', 'play/', 'versions/', 'press/', 'design/')
DESIGN = ui_design.catalog()
LANGS = {'en': '', 'ja': 'ja/'}
LOCALES = {'en': 'en_US', 'ja': 'ja_JP'}
# what build.py site puts beside the pages: the screenshots, the clips, the
# license, and the browser build's own files (not checked, made by its build)
BUILT = {'shots/': os.path.join(ROOT, 'docs', 'screenshots'), 'clips/': os.path.join(ROOT, 'docs', 'clips')}
MADE = ('licenses/', 'play/cyberworld.js', 'play/cyberworld.wasm', site_versions.FEED)
RELEASES = site_versions.releases()

failed = 0


def check(ok, what):
    global failed
    if not ok:
        failed += 1
        print('FAIL:', what)


class Page(html.parser.HTMLParser):
    """A page's facts: its language, links in the head, metas, ids, media,
    scripts and styles, every link's address, and the elements the scripts
    read their lists from."""
    def __init__(self, path):
        super().__init__()
        self.path = path            # under web/, e.g. 'ja/download/index.html'
        self.lang = None
        self.links, self.metas = [], {}
        self.ids, self.media, self.code, self.urls = [], [], [], []
        self.systems, self.assets, self.lang_links = [], [], []
        self.trailer = {}
        self.coffee = []
        self.releases, self.rows = [], []
        with open(os.path.join(WEB, path), encoding='utf-8') as f:
            self.text = f.read()
        # (the versions page as the build fills it)
        lang = next((l for l, p in site_versions.PAGES.items() if path == p + 'index.html'), None)
        if lang:
            self.template = self.text
            self.text = site_versions.fill(self.text, lang, RELEASES)
        # (a page that names the newest release, as the build stamps it)
        lang = next((l for l, ps in site_versions.STAMPED.items() if path in [p + 'index.html' for p in ps]), None)
        if lang:
            self.text = site_versions.stamp(self.text, lang, RELEASES)
        if path in [p + 'index.html' for p in site_design.PAGES.values()]:
            self.text = site_design.fill(self.text, 'ja' if path.startswith('ja/') else 'en', DESIGN)
        self.feed(self.text)

    def handle_starttag(self, tag, attrs):
        a = dict(attrs)
        if tag == 'html':
            self.lang = a.get('lang')
        if 'id' in a:
            self.ids.append(a['id'])
        if tag == 'link':
            self.links.append(a)
            if a.get('rel') == 'stylesheet':
                self.code.append(self.site(a['href']))
        if tag == 'meta' and 'property' in a:
            self.metas.setdefault(a['property'], []).append(a.get('content'))
        if tag == 'script' and 'src' in a and not a['src'].startswith('http'):
            self.code.append(self.site(a['src']))
        if tag in ('img', 'source') and 'src' in a:
            self.media.append(self.site(a['src']))
        if tag == 'video' and 'poster' in a:
            self.media.append(self.site(a['poster']))
        if tag == 'video' and 'trailer' in a.get('class', '').split():
            self.trailer = a
        if tag == 'li' and 'data-os' in a:
            self.systems.append(a['data-os'])
        if tag == 'article' and 'release' in (a.get('class') or '').split():
            self.releases.append(a.get('id'))
        if tag == 'a' and 'row' in (a.get('class') or '').split() and a.get('href', '').startswith('#v'):
            self.rows.append(a['href'][1:])
        for k in ('data-asset', 'data-needs'):
            if k in a:
                self.assets.append(a[k])
        if tag == 'a' and 'lang' in (a.get('class') or '').split():
            self.lang_links.append(a)
        if tag == 'a' and a.get('href') == 'https://buymeacoffee.com/saschb2b' and a.get('data-umami-event-to') == 'coffee':
            self.coffee.append(a.get('data-umami-event-from'))
        # (the head's canonical and hreflang addresses are the live site's,
        # which site() leaves out)
        self.urls += [a[k] for k in ('href', 'src', 'poster') if a.get(k)]

    def site(self, url):
        """`url` as a path under the site's root ('' the home page), or None
        for one elsewhere"""
        full = urllib.parse.urljoin('https://site/' + self.path, url)
        if not full.startswith('https://site/'):
            return None
        return urllib.parse.unquote(urllib.parse.urlsplit(full).path[len('/'):])

    def head(self, rel, **want):
        return [l for l in self.links if l.get('rel') == rel and all(l.get(k) == v for k, v in want.items())]


def target(path):
    """The file a site path is, or None for one the site's build makes"""
    if path.startswith(MADE):
        return None
    if path in ('assets/logo.png', 'assets/hero.png'):
        return os.path.join(ROOT, 'linux', 'steam', os.path.basename(path))
    for prefix, folder in BUILT.items():
        if path.startswith(prefix):
            return os.path.join(folder, path[len(prefix):])
    if path.startswith('design/') and path.endswith('.md'):
        return os.path.join(ROOT, 'docs', path)
    if path == 'LICENSE.txt':
        return os.path.join(ROOT, 'LICENSE')
    return os.path.join(WEB, path + 'index.html' if path == '' or path.endswith('/') else path)


pages = {}
for lang, prefix in LANGS.items():
    for page in PAGES:
        path = prefix + page + 'index.html'
        check(os.path.isfile(os.path.join(WEB, path)), f'{path} is there')
        if os.path.isfile(os.path.join(WEB, path)):
            pages[lang, page] = Page(path)

ids_cache = {}


def ids_of(path):
    if path not in ids_cache:
        ids_cache[path] = set(Page(os.path.relpath(path, WEB)).ids) if path.startswith(WEB) else set()
    return ids_cache[path]


# the wiki as the build writes it (tools/site_wiki.py): a link into it is held to a
# written page and, with an anchor, to a section that page has
WIKI = site_wiki.rendered(site_wiki.Wiki())


def wiki_page(path):
    """A site path's written wiki page (its path in WIKI), or None"""
    there = path + 'index.html' if path.endswith('/') else path
    return there if re.match(r'(ja/)?wiki/', there) and there in WIKI else None


def wiki_ids(there):
    if there not in ids_cache:
        ids_cache[there] = set(re.findall(r'\bid="([^"]*)"', WIKI[there]))
    return ids_cache[there]


def leads(me, p, u):
    """A link of a page to the site's own: its file there, and its anchor"""
    if u.startswith(('#', 'mailto:')) or urllib.parse.urlsplit(u).scheme not in ('', 'http', 'https'):
        return
    path = p.site(u)
    if path is None:
        return
    frag = urllib.parse.unquote(urllib.parse.urlsplit(u).fragment)
    if re.match(r'(ja/)?wiki/', path) and not path.endswith(('.css', '.js')):
        there = wiki_page(path)
        check(there is not None, f'{me}: {u} leads to a page of the wiki')
        check(not frag or not there or frag in wiki_ids(there), f'{me}: {u} names a section its article has')
        return
    file = target(path)
    if file is None:
        return
    check(os.path.isfile(file), f'{me}: {u} leads to a file ({os.path.relpath(file, ROOT)})')
    if frag and file.endswith('.html') and os.path.isfile(file):
        check(frag in ids_of(file), f'{me}: {u} names an anchor its page has')


def check_design_link(p, lang):
    bar = re.search(r'<header class="pet-bar">.*?</header>', p.text, re.S)
    targets = re.findall(r'<a class="opt design" href="([^"]+)"', bar.group(0)) if bar else []
    check([p.site(u) for u in targets] == [LANGS[lang] + 'design/'], f'{p.path}: the bar links to Design in {lang}')


check_design_link(Page('404.html'), 'en')
for (lang, page), p in pages.items():
    check_design_link(p, lang)
    me = f'{LANGS[lang]}{page}index.html'
    url = SITE_URL + LANGS[lang] + page
    check(p.lang == lang, f'{me}: lang="{lang}", not {p.lang!r}')
    check([l.get('href') for l in p.head('canonical')] == [url], f'{me}: its canonical address is {url}')
    check(p.metas.get('og:url') == [url], f'{me}: og:url is its address')
    check(p.metas.get('og:locale') == [LOCALES[lang]], f'{me}: og:locale {LOCALES[lang]}')
    other = 'ja' if lang == 'en' else 'en'
    check(p.metas.get('og:locale:alternate') == [LOCALES[other]], f'{me}: og:locale:alternate {LOCALES[other]}')
    # (hreflang: both languages and the default, the English one, on both pages)
    for code, href in (('en', SITE_URL + page), ('ja', SITE_URL + 'ja/' + page), ('x-default', SITE_URL + page)):
        check([l.get('href') for l in p.head('alternate', hreflang=code)] == [href], f'{me}: hreflang {code} is {href}')
    # (the bar's link to the same page in the other language)
    langs = [a for a in p.lang_links if a.get('hreflang') == other]
    check(len(langs) == 1 and p.site(langs[0].get('href', '')) == LANGS[other] + page,
          f'{me}: the bar links to {LANGS[other]}{page} in {other}')
    # (every link to the site's own pages and files leads somewhere, and its anchor too)
    for u in p.urls:
        leads(me, p, u)
    # (the bar: Wiki where the FAQ stood, counted as the other links are)
    bar = re.search(r'<header class="pet-bar">.*?</header>', p.text, re.S)
    check(bar is not None and re.search(r'<a href="(\.\./)?wiki/" data-umami-event="go-wiki" data-umami-event-from="nav">Wiki</a>', bar.group(0)) is not None,
          f'{me}: the bar links the wiki')
    check('faq/' not in p.text, f'{me}: no link to the FAQ\'s old address')

# A new nightly can be the first item on GitHub's list and lacks most downloads.
with open(os.path.join(WEB, 'download', 'download.js'), encoding='utf-8') as f:
    check('/releases/latest`' in f.read(), 'the download links and 3DS QR code use the latest release')

# The title artwork and the link to the current release come from the build.
for lang, prefix in LANGS.items():
    home = pages[lang, '']
    design = pages[lang, 'design/']
    check('href="design/" data-umami-event="go-design"' in home.text, f'{prefix}home links the design system')
    public = ui_design.public_frames(DESIGN['pages'])
    tabs = ('', '/specs', '/guidelines', '/accessibility')
    ids = ['components'] + ['components/' + p['id'] + tab for p in DESIGN['parts'] for tab in tabs]
    ids += ['compositions'] + ['compositions/' + story for story in public]
    ids += [p['id'] + tab for p in DESIGN['pages'] for tab in tabs]
    check(ids == design.ids, f'{prefix}all parts, frames and guide sections in index order')
    check(all(u[1:] in ids for u in design.urls if u.startswith('#')), f'{prefix}all design links resolve')
    for story, site in public.items():
        with open(target('shots/' + site['file'] + '.png'), 'rb') as f:
            size = struct.unpack('>II', f.read(24)[16:])
        check(size == tuple(site.get('size', (240, 160))), f'{prefix}highlight canvas for {story}')
    for part in DESIGN['parts']:
        key = part['id']
        article = design.text.split(f'id="components/{key}"', 1)[1].split('</article>', 1)[0]
        rules = part['ja'][2:] if lang == 'ja' else dict(part['sections']).values()
        check(all(html.escape(rule) in article for rule in rules), f'{prefix}{key} usage guidance')
        check(all(f'href="#components/{key}{tab}"' in article for tab in tabs), f'{prefix}{key} section links')
        check(all(name in article for name in part['roles'] + part['symbols']), f'{prefix}{key} part specs')
        check(all(f'href="#components/{k}"' in article for k in part['contains']), f'{prefix}{key} part links')
        for story, box in part['variants'].items():
            check(f'href="#compositions/{story}"' in article and html.escape(box[4][lang == 'ja']) in article,
                  f'{prefix}{key} in {story}')
            view = design.text.split(f'id="compositions/{story}"', 1)[1].split('</article>', 1)[0]
            check(f'href="#components/{key}"' in view, f'{prefix}{story} links back to {key}')
    check('data:image' not in design.text and '.build/' not in design.text, f'{prefix}design uses only public media')
    for page in DESIGN['pages']:
        article = design.text.split(f'id="{page["id"]}"', 1)[1].split('</article>', 1)[0]
        rules = page['ja_rules'] if lang == 'ja' else dict(page['sections'])
        check(all(html.escape(r) in article for r in rules.values()), f"{prefix}rules for {page['id']}")
        check(all(name in article for name in page['roles'] + page['symbols']), f"{prefix}specs for {page['id']}")
        check('shots/ui-' + page['site']['story'] + '.png' in design.media, f"{prefix}public frame for {page['id']}")
        check(all(link in design.ids for link in page['related']), f"{prefix}related links for {page['id']}")
    check('assets/logo.png' in home.media and 'assets/hero.png' in home.media,
          f'{prefix}index.html: the shared logo and Net artwork')
    check(home.site(home.trailer.get('poster', '')) == 'clips/trailer.png',
          f'{prefix}index.html: the trailer shows its own poster before playback')
    check(trailers.CURRENT in home.trailer.get('aria-label', ''),
          f'{prefix}index.html: the player names the current trailer')
    newest = next(r['version'] for r in RELEASES if r['date'])
    check(f'<b>v{newest}</b>' in home.text, f'{prefix}index.html: the build names the latest release')
    preview = '<!-- versions:preview:0.29.0 -->'
    release = {'version': '0.29.0', 'date': None}
    previous = {'version': '0.28.0', 'date': '2026-12-14'}
    check('0.29.0' in site_versions.stamp(preview, lang, [release, previous]),
          f'{prefix}index.html: the upcoming version is labelled while undated')
    check(not site_versions.stamp(preview, lang, [dict(release, date='2027-01-01'), previous]),
          f'{prefix}index.html: the preview label expires on release')
    check(home.coffee == ['home'], f'{prefix}index.html: one link from the maker’s note')
    download = pages[lang, 'download/']
    check(download.coffee == ['download', 'thanks'], f'{prefix}download/: the note and the thank-you are counted separately')
    check({'platform', 'systems', 'rom', 'thanks'} <= set(download.ids), f'{prefix}download/: platform picker and setup')
    check({'keys-open', 'expand', 'menu-close', 'canvas'} <= set(pages[lang, 'play/'].ids),
          f'{prefix}play/: controls, fullscreen and menu around the game')

# the Japanese pages kept in step with the English ones
for page in PAGES:
    en, ja = pages.get(('en', page)), pages.get(('ja', page))
    if not en or not ja:
        continue
    me = f'ja/{page}index.html'
    missing, extra = sorted(set(en.ids) - set(ja.ids)), sorted(set(ja.ids) - set(en.ids))
    check(not missing and not extra, f'{me}: the same ids as {page}index.html (missing {missing}, extra {extra})')
    check(en.media == ja.media, f'{me}: the same pictures and clips, in order ({sorted(set(en.media) ^ set(ja.media))})')
    check(sorted(en.code) == sorted(ja.code), f'{me}: the same scripts and styles ({sorted(set(en.code) ^ set(ja.code))})')
    check(en.systems == ja.systems and en.assets == ja.assets, f'{me}: the same systems and files')
    check(en.releases == ja.releases and en.rows == ja.rows, f'{me}: the same releases in the same order')

# the FAQ's old addresses: forwarding pages, each of the 25 letters' anchors an
# article and section of the wiki that answers it (docs/project/wiki.md, The switch-over)
LETTERS = ('rom', 'bn5', 'bn4', 'online', 'netbattle', 'deepnet', 'server', 'host', 'why-rom', 'upload',
           'statistics', 'where', 'deck', 'run', 'stronger', 'deleted', 'carries', 'saves', 'keep-saves', 'keys',
           'original', 'how', 'bug', 'news')
ANSWERS = 'wiki/Frequently_asked_questions/'
moved = {}
for lang, prefix in LANGS.items():
    me = f'{prefix}faq/index.html'
    check(os.path.isfile(os.path.join(WEB, me)), f'{me} is there, forwarding')
    if not os.path.isfile(os.path.join(WEB, me)):
        continue
    p = Page(me)
    ways = dict(re.findall(r'<a id="([^"]+)" href="([^"]+)"', p.text))
    moved[lang] = ways
    check(p.lang == lang, f'{me}: lang="{lang}"')
    check(tuple(w for w in ways if w != 'all') == LETTERS and 'all' in ways,
          f'{me}: a link for each of the FAQ\'s 25 letters, by its id, and the bare address\'s ({sorted(set(ways) ^ set(LETTERS + ("all",)))})')
    check(ways.get('all') == '../' + ANSWERS, f'{me}: the bare address leads to {ANSWERS}')
    for letter, u in ways.items():
        there = wiki_page(p.site(u))
        frag = urllib.parse.unquote(urllib.parse.urlsplit(u).fragment)
        check(there is not None, f'{me}: #{letter} leads to a page of the wiki ({u})')
        check(not there or 'http-equiv="refresh"' not in WIKI[there], f'{me}: #{letter} leads to an article, not an old title ({u})')
        check(not frag or not there or frag in wiki_ids(there), f'{me}: #{letter} leads to a section its article has ({u})')
    check('<meta name="robots" content="noindex">' in p.text, f'{me}: not indexed')
    check([l.get('href') for l in p.head('canonical')] == [SITE_URL + prefix + ANSWERS], f'{me}: its canonical address is the wiki\'s article')
    check(f'<meta http-equiv="refresh" content="0; url=../{ANSWERS}">' in p.text, f'{me}: forwards without a script too')
    check('location.replace(' in p.text and 'location.hash' in p.text, f'{me}: its script reads the anchor')
    check(not p.code, f'{me}: no script or style of the old page ({p.code})')
check(moved.get('en') == moved.get('ja'), 'ja/faq/index.html: the same map as faq/index.html')
for old in ('faq/faq.css', 'faq/faq.js'):
    check(not os.path.exists(os.path.join(WEB, old)), f'{old} is gone')

# the FAQPage data (build.py's faq_structured): the wiki's article's questions and answers
import importlib.util  # noqa: E402
import tempfile  # noqa: E402
spec = importlib.util.spec_from_file_location('build', os.path.join(ROOT, 'build.py'))
build = importlib.util.module_from_spec(spec)
spec.loader.exec_module(build)
check('faq/' not in build.SITE_PAGES, 'build.py: the FAQ is no page of the sitemap')
for lang, prefix in LANGS.items():
    article = site_wiki.Wiki().pages[lang]['Frequently_asked_questions']
    asked = [words for level, words, _ in site_wiki.headings(article['body']) if level == 2]
    with tempfile.TemporaryDirectory() as tmp:
        path = os.path.join(tmp, 'index.html')
        with open(path, 'w', encoding='utf-8') as f:
            f.write(WIKI[prefix + build.SITE_FAQ])
        build.faq_structured(path)
        with open(path, encoding='utf-8') as f:
            m = re.search(r'<script type="application/ld\+json">\n(.*?)\n</script>\n</head>', f.read(), re.S)
    data = json.loads(m.group(1)) if m else {}
    got = data.get('mainEntity', [])
    check(data.get('@type') == 'FAQPage' and [q['name'] for q in got] == asked,
          f'{prefix}{build.SITE_FAQ}: its FAQPage data asks the article\'s {len(asked)} questions ({len(got)})')
    check(len(asked) >= len(LETTERS), f'{prefix}{build.SITE_FAQ}: a question for each of the FAQ\'s letters at least')
    check(all(len(q['acceptedAnswer']['text']) > 40 and '<' not in q['acceptedAnswer']['text'] for q in got),
          f'{prefix}{build.SITE_FAQ}: each answer its section\'s first paragraph, as plain words')

# the versions page: every release there, newest first, each with its links
notes = sorted(re.fullmatch(r'v(.*)\.md', n).group(1) for n in os.listdir(os.path.join(ROOT, 'docs', 'releases'))
               if re.fullmatch(r'v\d+\.\d+\.\d+\.md', n))
want = [r['version'] for r in RELEASES]
check(set(notes) <= set(want), f'versions: every notes file a release ({sorted(set(notes) - set(want))})')
check(want == sorted(want, key=site_versions.version_key, reverse=True), 'versions: the newest first')
dated = [r for r in RELEASES if r['date']]
with open(os.path.join(ROOT, 'CHANGELOG.md'), encoding='utf-8') as f:
    for v in re.findall(r'^## (\d+\.\d+\.\d+) \(', f.read(), re.M):
        check(v in want, f'versions: the CHANGELOG\'s {v} is there')
anchors = [site_versions.anchor(v) for v in want]
for lang in LANGS:
    p = pages.get((lang, 'versions/'))
    if not p:
        continue
    me = f'{LANGS[lang]}versions/index.html'
    check(p.releases == anchors, f'{me}: one article a release, newest first ({p.releases[:3]}...)')
    check(p.rows == anchors, f'{me}: one row a release in the list, newest first')
    check('\x00' not in p.text and '\x01' not in p.text and '<!-- versions:' not in p.text,
          f'{me}: the template filled, its marks gone')
    check('id="versions-words"' not in p.text, f'{me}: the words the build reads taken out')
    newest = dated[0]['version'] if dated else ''
    check(re.search(r'<b id="newest">' + re.escape(newest) + '</b>', p.text) is not None, f'{me}: the band names {newest} newest')
    for r in dated:
        check(f'releases/tag/{r["tag"]}"' in p.text, f'{me}: {r["version"]} links its GitHub release')
    # (the notes rendered: no markdown left over in a release's text)
    for leftover in ('](', '**', '<p>|', '<p>- ', '<p>## '):
        check(leftover not in re.sub(r'<code>.*?</code>', '', p.text), f'{me}: no markdown left as text ({leftover!r})')
    # (the current release's pictures are the site's own; an older one's at its tag)
    if dated and dated[0] is RELEASES[0]:
        art = p.text.split(f'id="{anchors[0]}"', 1)[1].split('<article', 1)[0]
        check('raw.githubusercontent.com' not in art or not re.search(r'raw\.githubusercontent\.com/[^"]+/docs/(screenshots|clips)/', art),
              f'{me}: the newest release\'s pictures are the site\'s')
words = {}
for lang, prefix in LANGS.items():
    p = pages.get((lang, 'versions/'))
    if p:
        m = re.search(r'<script type="application/json" id="versions-words">(.*?)</script>', p.template, re.S)
        check(m is not None, f'{prefix}versions/index.html: its words for the build')
        words[lang] = set(json.loads(m.group(1))) if m else set()
check(len(set(map(frozenset, words.values()))) <= 1, f'versions: both pages have the same words ({words})')
feed = ET.fromstring(site_versions.feed(RELEASES))
entries = feed.findall('{http://www.w3.org/2005/Atom}entry')
check(len(entries) == len(dated), f'versions/feed.xml: one entry a release ({len(entries)} of {len(dated)})')

# the press page: what a writer takes from it
check('design/' in build.SITE_PAGES, 'build.py: the design system is in the sitemap')
check('press/' in build.SITE_PAGES, 'build.py: the press page is in the sitemap')
down = pages.get(('en', 'download/'))
for lang, prefix in LANGS.items():
    p = pages.get((lang, 'press/'))
    if not p:
        continue
    me = f'{prefix}press/index.html'
    main = re.search(r'<main>.*?</main>', p.text, re.S).group(0)
    check(down is not None and p.systems == down.systems, f'{me}: the systems the downloads list, in their order')
    newest = dated[0] if dated else {'version': '', 'date': ''}
    check(re.search(r'<b id="newest">' + re.escape(newest['version']) + '</b>', p.text) is not None, f'{me}: the band names {newest["version"]} newest')
    check(f'<time datetime="{newest["date"]}">' in main and f'<time datetime="{dated[-1]["date"]}">' in main and '<!-- versions:' not in p.text,
          f'{me}: the newest release\'s day and the first one\'s, from the build')
    said = f'{len(dated)} releases since' if lang == 'en' else f'から{len(dated)}回'
    check(said in re.sub(r'<[^>]+>', '', main), f'{me}: how many releases there have been ({len(dated)})')
    # (the trailer: the player, and a link to its file)
    check('clips/trailer.mp4' in p.media and 'clips/trailer.png' in p.media, f'{me}: the trailer plays there, under its poster')
    check(re.search(r'<a [^>]*href="[^"]*clips/trailer\.mp4"', main) is not None, f'{me}: a link to the trailer\'s file')
    # (each picture a link to its file at full size: a screenshot's own, a clip's GIF)
    shots = re.findall(r'<a href="([^"]+)"[^>]*><img src="([^"]+)"', main)
    check(len(shots) >= 6 and len(shots) == main.count('<img '), f'{me}: every picture a link to its file ({len(shots)} of {main.count("<img ")})')
    for href, src in shots:
        check(href == src if src.endswith('.png') and '/shots/' in src else href == src[:-4] + '.gif',
              f'{me}: {src} links its own file ({href})')
        check(os.path.isfile(target(p.site(href))), f'{me}: {href} is a file')
    # (links off the site are counted, each with where it leads)
    for a in re.findall(r'<a [^>]*href="https?://[^>]*>', main):
        check('data-umami-event="outbound"' in a and 'data-umami-event-to="' in a, f'{me}: an outbound link counted ({a[:90]})')
    for there in ('../play/', '../download/', '../versions/', 'versions/feed.xml', 'github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless"',
                  'discord.gg/', 'saschb2b.itch.io/cyberworld-endless', 'youtube.com/@Saschb2b', '/discussions'):
        check(there in main, f'{me}: links {there}')
    check('Saschb2b' in main and 'saschb2b<' not in main, f'{me}: the maker named as Saschb2b')
    check(('© Capcom' if lang == 'en' else '© CAPCOM') in p.text, f'{me}: Capcom\'s notice')
    check('mailto:' not in p.text and 'buymeacoffee' not in p.text and 'coffee' not in p.text.lower(), f'{me}: no address to mail, no word about money')

# every page's footer leads to the press page: the pages here, and the wiki's frame
for (lang, page), p in pages.items():
    foot = re.search(r'<footer class="site">.*?</footer>', p.text, re.S)
    links = [p.site(u) for u in re.findall(r'<a [^>]*href="([^"]+)"', foot.group(0))] if foot else []
    check(LANGS[lang] + 'press/' in links, f'{LANGS[lang]}{page}index.html: its footer links the press page')
for lang, prefix in LANGS.items():
    there = prefix + 'wiki/index.html'
    foot = re.search(r'<footer class="site">.*?</footer>', WIKI.get(there, ''), re.S)
    links = [urllib.parse.urljoin('https://site/' + there, u) for u in re.findall(r'<a [^>]*href="([^"]+)"', foot.group(0))] if foot else []
    check('https://site/' + prefix + 'press/' in links, f'{there}: the wiki\'s footer links the press page')

if failed:
    sys.exit(f'{failed} site checks failed')
print('all site checks passed')
