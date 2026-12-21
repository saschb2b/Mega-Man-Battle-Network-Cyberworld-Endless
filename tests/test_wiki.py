#!/usr/bin/env python3
"""The site's wiki (web/wiki/, web/ja/wiki/) as tools/site_wiki.py makes it
(docs/project/wiki.md): its sources whole (site_wiki.check: every English
article with its Japanese one, the same headings, pictures, infobox rows,
categories; no red link outside planned.txt; every [[link#Section]] a
section there is; no markdown left as text), and every page it writes as
search engines and visitors meet it: its language, canonical address and
hreflang links, the bar's link to the other language, every link to a file
and an anchor that is there, the Japanese page with the English page's ids,
pictures, scripts and styles, the search's index listing every article. A
small wiki of its own (tests/wiki/) holds what the real articles do not
exercise, and each fault check() is to find is put into it and looked for.
Standard library only; build.py test runs it after tests/test_site.py."""
import copy
import html
import html.parser
import json
import os
import re
import sys
import urllib.parse

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WEB = os.path.join(ROOT, 'web')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import site_versions  # noqa: E402
import site_wiki  # noqa: E402

SITE_URL = site_wiki.SITE_URL
LANGS = site_wiki.LANGS
LOCALES = {'en': 'en_US', 'ja': 'ja_JP'}
# (what build.py site puts beside the pages; tests/test_site.py)
BUILT = {'shots/': os.path.join(ROOT, 'docs', 'screenshots'), 'clips/': os.path.join(ROOT, 'docs', 'clips')}
MADE = ('licenses/', 'LICENSE.txt', site_versions.FEED)

failed = 0


def check(ok, what):
    global failed
    if not ok:
        failed += 1
        print('FAIL:', what)


class Page(html.parser.HTMLParser):
    """A written page's facts: language, the head's links and metas, ids,
    pictures, scripts and styles, and every link with its class"""
    def __init__(self, path, text):
        super().__init__()
        self.path, self.text, self.lang = path, text, None
        self.links, self.metas, self.ids, self.media, self.code, self.urls, self.lang_links = [], {}, [], [], [], [], []
        self.feed(text)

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
        if tag == 'a' and 'lang' in (a.get('class') or '').split():
            self.lang_links.append(a)
        if tag != 'link' or a.get('rel') not in ('canonical', 'alternate'):
            self.urls += [(a[k], (a.get('class') or '').split()) for k in ('href', 'src', 'poster') if a.get(k)]

    def site(self, url):
        full = urllib.parse.urljoin('https://site/' + self.path, url)
        if not full.startswith('https://site/'):
            return None
        return urllib.parse.unquote(urllib.parse.urlsplit(full).path[1:])

    def head(self, rel, **want):
        return [l for l in self.links if l.get('rel') == rel and all(l.get(k) == v for k, v in want.items())]


def pages_of(wiki, name):
    """A wiki's sources whole, and its written pages as visitors meet them"""
    out = site_wiki.rendered(wiki)
    for problem in site_wiki.check(wiki, out):
        check(False, f'{name}: {problem}')
    pages = {path: Page(path, text) for path, text in out.items() if path.endswith('.html')}
    stubs = {path for path, p in pages.items() if 'http-equiv="refresh"' in p.text}
    for path, p in pages.items():
        lang = 'ja' if path.startswith('ja/') else 'en'
        rest = path[len(LANGS[lang]):-len('index.html')]
        me = f'{name} {path}'
        check(p.lang == lang, f'{me}: lang="{lang}"')
        if path in stubs:
            check(len(p.head('canonical')) == 1 and 'noindex' in p.text, f'{me}: a redirect names where it leads, and is not indexed')
            continue
        url = SITE_URL + LANGS[lang] + rest
        other = 'ja' if lang == 'en' else 'en'
        check([l.get('href') for l in p.head('canonical')] == [url], f'{me}: its canonical address is {url}')
        check(p.metas.get('og:url') == [url], f'{me}: og:url is its address')
        check(p.metas.get('og:locale') == [LOCALES[lang]] and p.metas.get('og:locale:alternate') == [LOCALES[other]],
              f'{me}: og:locale {LOCALES[lang]}, its alternate {LOCALES[other]}')
        for code, href in (('en', SITE_URL + rest), ('ja', SITE_URL + 'ja/' + rest), ('x-default', SITE_URL + rest)):
            check([l.get('href') for l in p.head('alternate', hreflang=code)] == [href], f'{me}: hreflang {code} is {href}')
        langs = [a for a in p.lang_links if a.get('hreflang') == other]
        check(len(langs) == 1 and p.site(langs[0].get('href', '')) + 'index.html' == LANGS[other] + rest + 'index.html',
              f'{me}: the bar links to the same page in {other}')
        design = [p.site(u) for u, classes in p.urls if 'design' in classes]
        check(design == [LANGS[lang] + 'design/'], f'{me}: the bar links to Design in {lang}')
        check('umami.saschb2b.com/script.js' in p.text, f'{me}: the visit counter as the other pages have it')
        check(p.text.count('<h1') == 1, f'{me}: one first-level heading, the title')
        check(len(p.ids) == len(set(p.ids)), f'{me}: no id twice ({sorted(i for i in set(p.ids) if p.ids.count(i) > 1)})')
        for u, classes in p.urls:
            if u.startswith('mailto:') or urllib.parse.urlsplit(u).scheme not in ('', 'http', 'https'):
                continue
            there = p.site(u)
            if there is None or there.startswith(MADE):
                continue
            frag = urllib.parse.urlsplit(u).fragment
            if there.endswith('/') or there == '':
                there += 'index.html'
            if there in pages:
                check(not frag or there in stubs or frag in pages[there].ids, f'{me}: {u} names an anchor its page has')
                continue
            if 'new' in classes:      # a red link: its page is planned (check() above), not written
                continue
            if there == LANGS[lang] + 'wiki/search.json':
                continue
            file = next((os.path.join(folder, there[len(prefix):]) for prefix, folder in BUILT.items() if there.startswith(prefix)),
                        os.path.join(WEB, there))
            check(os.path.isfile(file), f'{me}: {u} leads to a file ({os.path.relpath(file, ROOT)})')
        # (its Japanese page in step: the same ids, pictures, scripts and styles)
        if lang == 'en':
            ja = pages.get('ja/' + path)
            check(ja is not None, f'{me}: its Japanese page')
            if ja:
                check(p.ids == ja.ids, f'ja/{path}: the English page\'s ids, in order ({sorted(set(p.ids) ^ set(ja.ids))})')
                check(p.media == ja.media, f'ja/{path}: the same pictures and clips, in order')
                check(sorted(p.code) == sorted(ja.code), f'ja/{path}: the same scripts and styles')
    # the search's index lists every article
    for lang, prefix in LANGS.items():
        index = json.loads(out[prefix + 'wiki/search.json'])
        want = sorted(site_wiki.folder(slug) for slug in wiki.pages[lang])
        check(sorted(e['u'] for e in index) == want, f'{name} {prefix}wiki/search.json: every article listed')
        check(all(e['t'] and e['s'] for e in index), f'{name} {prefix}wiki/search.json: each with its title and summary')
    return out, pages


# ---- the site's own wiki ----

real = site_wiki.Wiki()
out, pages = pages_of(real, 'web')
check('wiki/index.html' in out and 'wiki/Cyberworld_Endless/index.html' in out, 'web: the Main Page and Cyberworld_Endless')
check(f'>{real.newest["version"]}</a>' in out['wiki/Cyberworld_Endless/index.html'],
      f'web: Cyberworld_Endless names the newest version, {real.newest["version"]}, from the CHANGELOG')
for lang, prefix in LANGS.items():
    layers = out[prefix + 'wiki/Layers/index.html']
    check('<a href="#History">' in layers and f'<time datetime="{real.versions["0.28.0"]}">' in layers,
          f'{lang}: layer history links to the section and dates the release')
    if real.draft and '{{v|' + real.draft + '}}' in real.pages[lang]['Layers']['body']:
        check('CHANGELOG.md#unreleased' in layers and f'versions/#{site_versions.anchor(real.draft)}' not in layers,
              f'{lang}: the draft points to the changelog until it has a release date')
    for name in site_wiki.SOURCES:
        check(os.path.exists(os.path.join(WEB, prefix, 'wiki', name)) or name in ('categories', 'navboxes', 'sidebar.txt', 'planned.txt'),
              f'web/{prefix}wiki/{name} is there')
    check(set(real.words[lang]) == set(real.words['en']), f'web/{prefix}wiki/template.html: the same words for the build as the English one')
# (no address with a colon: Windows and GitHub's artifacts refuse the file)
check(not any(':' in path for path in out), 'web: no written file has a colon in its name')
# (every page a branch may plan is a name an article can take)
for slug in real.planned:
    check(site_wiki.SLUG.fullmatch(slug.replace('Category:', '')) is not None, f'planned.txt: {slug} is a page\'s name')
for g in real.sidebar:
    check(g['members'], f'sidebar.txt: the group {g["en"]} has members')

# ---- a small wiki with every part (tests/wiki/) ----

small = site_wiki.Wiki(os.path.join(ROOT, 'tests', 'wiki'))
out, pages = pages_of(small, 'tests/wiki')
arena, desk = out['wiki/Arena_(online)/index.html'], out["wiki/Lan's_desk/index.html"]
ja_arena = out['ja/wiki/Arena_(online)/index.html']
for old in ('Ring', 'Old_arena'):
    stub = out.get(f'wiki/{old}/index.html', '')
    check('url=../Arena_(online)/' in stub, f'tests/wiki: the old title {old} forwards to Arena_(online)')
check('url=../' in out['wiki/Main_Page/index.html'], 'tests/wiki: Main_Page forwards to wiki/')
check('class="hatnote"' in arena and 'class="infobox"' in arena and 'class="sub"' in arena, 'tests/wiki: hatnote, infobox and its sub-heading')
check(arena.index('class="hatnote"') < arena.index('class="infobox"') < arena.index('class="lead"') < arena.index('class="toc"')
      < arena.index('id="Behavior"') < arena.index('class="navbox"') < arena.index('class="catlinks"'),
      'tests/wiki: an article in Wikipedia\'s order (hatnote, infobox, lead, contents, sections, navboxes, categories)')
check('class="toc"' in arena and 'class="toc"' not in desk, 'tests/wiki: contents from four headings up, none under')
check('<span class="n">1.1</span>' in arena, 'tests/wiki: the contents number a sub-section 1.1')
check(arena.count('class="navbox"') == 2 and desk.count('class="navbox"') == 1, 'tests/wiki: a page carries every navbox that lists it')
check('class="navbox"' in out['wiki/Places/index.html'], 'tests/wiki: a class\'s page carries its navbox')
check('class="thumb"' in arena and 'class="gallery"' in arena and '<video' in arena, 'tests/wiki: a thumb, a gallery, a clip as a video')
check('href="../Lan\'s_desk/#Drawers"' in html.unescape(arena), 'tests/wiki: a link to a section')
check('id="Drawers"' in desk and 'id="Drawers_2"' in desk, 'tests/wiki: a heading named twice takes a number')
check('>Lan&#x27;s desk § Drawers</a>' in arena and '<a href="#Notes">Notes</a>' in arena,
      'tests/wiki: a link to a section under no words is named by the section (after its page, where that is another)')
check('>熱斗の机 § 引き出し</a>' in ja_arena and '<a href="#Notes">メモ</a>' in ja_arena,
      'tests/wiki: on a Japanese page such a link takes the section\'s Japanese heading')
check('class="new"' in arena and 'page does not exist' in arena, 'tests/wiki: a red link to a planned page')
check('予定のページ' in ja_arena, 'tests/wiki: a planned page\'s Japanese title on a Japanese page')
check('id="Behavior"' in ja_arena and 'ふるまい' in ja_arena, 'tests/wiki: a Japanese heading takes the English page\'s anchor')
check('href="../../versions/"' in arena and 'href="../../versions/"' in ja_arena, 'tests/wiki: a site: link leads to the language\'s own page')
check('<code>[[not a link]]</code>' in out['wiki/Places/index.html'], 'tests/wiki: wiki marks in code stay as written')
check('class="table"' in out['wiki/Places/index.html'], 'tests/wiki: a table')
cat = out['wiki/Category/Places/index.html']
check(all(f'{n}/"' in cat for n in ('Arena_(online)', 'Places')) and 'Where things happen' in cat and '3 pages' in cat,
      'tests/wiki: a category lists its members under its own words')
check('カテゴリ:場所' in out['ja/wiki/Category/Places/index.html'], 'tests/wiki: a category\'s Japanese name')
check('Ring' in out['wiki/Special/AllPages/index.html'] and "Lan's desk" in html.unescape(out['wiki/Special/AllPages/index.html']),
      'tests/wiki: All pages lists the articles and the old titles')
check('edit/dev/web/wiki/pages/Arena_(online).md' in arena and 'edit/dev/web/ja/wiki/pages/Arena_(online).md' in ja_arena,
      'tests/wiki: Edit this page opens the article\'s own file')
check([e['r'] for e in json.loads(out['wiki/search.json']) if e['u'] == 'Arena_(online)/'] == [['Ring', 'Old arena']],
      'tests/wiki: the search knows an article\'s old titles')

# (a page both written and planned is no fault: the sections' branches write their
# pages and leave planned.txt alone, so that no two of them change one file)
both = copy.deepcopy(small)
both.planned.update({'Places': '場所', "Lan's_desk": ''})
check(site_wiki.check(both) == [], f'tests/wiki: a page written and still planned passes ({site_wiki.check(both)[:2]})')
check('class="new" href="../Places/' not in site_wiki.rendered(both)['wiki/Arena_(online)/index.html'],
      'tests/wiki: a link to a page written and still planned is no red link')

# (the sitemap lists the wiki only once no page is planned: no search engine sent to red links)
check(site_wiki.sitemap(both) == [], 'tests/wiki: no article in the sitemap while planned.txt names a page')
both.planned.clear()
both.pages['en']["Arena_(online)"]['body'] = both.pages['en']["Arena_(online)"]['body'].replace('[[Planned_page]]', 'nothing')
check(site_wiki.sitemap(both) == ['wiki/Arena_(online)/', "wiki/Lan's_desk/", 'wiki/', 'wiki/Places/'],
      f'tests/wiki: every article in the sitemap once none is planned ({site_wiki.sitemap(both)})')


# ---- each fault, put in and found ----

def broken(change, want):
    wiki = copy.deepcopy(small)
    change(wiki)
    found = site_wiki.check(wiki)
    check(any(want in f for f in found), f'tests/wiki: check() finds "{want}" ({found[:3]})')


def add(lang, slug, text):
    def change(wiki):
        wiki.pages[lang][slug]['body'] += '\n\n' + text
    return change


broken(add('en', 'Places', 'See [[Nowhere]].'), 'a red link, [[Nowhere]]')
broken(add('ja', 'Places', '[[Nowhere]]へ。'), 'ja Places: a red link')
broken(add('en', 'Places', "[[Lan's_desk#Shelf]]"), 'names a section that page does not have')
broken(add('en', 'Places', '[[Ring]]'), 'an old title')
broken(add('en', 'Places', '{{v|9.9.9}}'), 'names no released version')
broken(add('en', 'Places', '- {{v|0.1.0}}: first appearance.'), 'the same version links as the English page')
broken(add('en', 'Places', '## One more'), 'the same headings as the English page')
broken(add('ja', 'Places', '![x](shots/title.png)'), 'the same pictures as the English page')
broken(add('en', 'Places', '![x](shots/no-such-shot.png)'), 'is not one of docs/screenshots')
broken(add('en', 'Places', '# Top'), 'a heading of the first level')
broken(add('en', 'Places', 'A [broken link]( here) and **bold'), 'markdown left as text')
broken(lambda w: w.pages['ja'].pop('Places'), 'Places: no Japanese page')
broken(lambda w: w.pages['ja']['Arena_(online)']['meta']['infobox'].pop(), 'the infobox\'s rows as the English page\'s')
broken(lambda w: w.pages['ja']['Places']['meta'].update(categories=['Places']), 'the same categories as the English page')
broken(lambda w: w.pages['en']['Places']['meta'].update(sources=['no-such-file.md']), 'its source no-such-file.md is not there')
broken(lambda w: w.pages['en']['Places']['meta'].update(summary=''), 'no summary in its frontmatter')
broken(lambda w: w.pages['en']['Places'].update(body='Places are where things happen.'), 'the lead opens with the page\'s name in bold')
broken(lambda w: w.navboxes[0]['groups'][0]['members'].append({'page': 'Missing_member'}), 'a red link, [[Missing_member]]')
broken(lambda w: w.sidebar[0]['members'].append({'page': 'Missing_side'}), 'a red link, [[Missing_side]]')
broken(lambda w: w.pages['en'].update({'Bad name': w.pages['en']['Places']}), 'a page\'s name is letters')

if failed:
    sys.exit(f'{failed} wiki checks failed')
print('all wiki checks passed')
