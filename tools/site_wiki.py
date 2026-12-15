#!/usr/bin/env python3
"""The site's wiki (web/wiki/, web/ja/wiki/): one markdown file an article,
rendered at build time with the standard library alone into MediaWiki's
structure as the roguelike wikis on wiki.gg apply it (docs/project/wiki.md
has the structure, the sources' format and the manual of style).

  web/wiki/pages/Page_Name.md      an article; web/ja/wiki/pages/ its Japanese one
  web/wiki/navboxes/NAME.txt       a navbox, both languages' words in it
  web/wiki/categories/Name.md      a category's own words (optional; ja beside it)
  web/wiki/sidebar.txt             the sidebar's content groups
  web/wiki/planned.txt             articles in flight: a link to one is no fault yet (empty since the
                                   wiki took the FAQ's place; while it names a page, no sitemap)
  web/wiki/template.html           the frame (web/ja/wiki/template.html the Japanese)

build.py site calls build(), which writes wiki/Page_Name/index.html for each
article (wiki/ itself is Main_Page), wiki/Category/Name/, wiki/Special/AllPages/,
a stub for each redirect and wiki/search.json, and takes the sources out of
the built site; the articles are in the sitemap while planned.txt names no page.
tests/test_wiki.py holds what check() finds to nothing.

  python3 tools/site_wiki.py OUT       # the wiki into OUT/ (web/ copied there first)
  python3 tools/site_wiki.py --check   # what is wrong with the sources, in words
"""
import html
import json
import os
import re
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import site_markdown  # noqa: E402
import site_versions  # noqa: E402
from site_versions import GITHUB, SITE_URL  # noqa: E402

WEB = os.path.join(ROOT, 'web')
LANGS = {'en': '', 'ja': 'ja/'}
MAIN = 'Main_Page'
# (a page's name in its address: MediaWiki's, underscores for spaces)
SLUG = re.compile(r"[A-Za-z0-9][A-Za-z0-9_()'.,!&+-]*")
# (MediaWiki's namespaces as folders: a colon in a file's name is refused by
# Windows and by GitHub's artifacts, docs/project/wiki.md, What was bent)
SPACES = {'Category': 'Category/', 'Special': 'Special/'}
SOURCES = ('pages', 'navboxes', 'categories', 'sidebar.txt', 'planned.txt', 'template.html')
BRANCH = 'dev'
LISTS = ('categories', 'sources', 'redirects')


# ---- the sources ----

def read(path):
    with open(path, encoding='utf-8') as f:
        return f.read()


def front(text):
    """A source's frontmatter and its body: `key: value` lines between two
    rules; a key with nothing after it takes the indented `Label: value`
    lines under it, in order (the infobox's rows)"""
    m = re.match(r'---\n(.*?)\n---\n?', text, re.S)
    if not m:
        return {}, text
    meta, rows = {}, None
    for line in m.group(1).split('\n'):
        if not line.strip() or line.lstrip().startswith('#'):
            continue
        key, _, value = line.partition(':')
        if line[0] in ' \t' and rows is not None:
            rows.append((key.strip(), value.strip()))
        elif value.strip():
            meta[key.strip()], rows = value.strip(), None
        else:
            rows = meta[key.strip()] = []
    for key in LISTS:
        meta[key] = [v.strip() for v in meta.get(key, '').split(',') if v.strip()] if isinstance(meta.get(key, ''), str) else []
    return meta, text[m.end():]


def plain(text):
    """Marked-up words as plain text"""
    text = re.sub(r'\[\[:?([^\]|]*)\|([^\]]*)\]\]', r'\2', text)
    text = re.sub(r'\[\[:?([^\]]*)\]\]', lambda m: m.group(1).replace('_', ' '), text)
    text = re.sub(r'!?\[([^\]]*)\]\([^)]*\)', r'\1', text)
    text = re.sub(r'<[^>]+>', '', text)
    return html.unescape(re.sub(r'[*`]|(?<!\w)_|_(?!\w)', '', text)).strip()


def anchor(text):
    """A heading's id, as MediaWiki writes it"""
    return re.sub(r"[^\w\-.()!',]", '', re.sub(r'\s+', '_', text.strip()))


def headings(body):
    """An article's headings in order: (level, words, anchor)"""
    out, seen, fence = [], {}, False
    for line in body.split('\n'):
        if line.startswith('```'):
            fence = not fence
        m = None if fence else re.match(r'\s{0,3}(#{1,6})\s+(.*?)(?:\s+#+)?\s*$', line)
        if m:
            words = plain(m.group(2))
            a = anchor(words) or 'section'
            seen[a] = seen.get(a, 0) + 1
            out.append((len(m.group(1)), words, a if seen[a] == 1 else f'{a}_{seen[a]}'))
    return out


def groups(text):
    """A navbox's or the sidebar's groups: a line `Name | 名前`, then indented
    lines of members, commas between them (a page's name, or `Words=address`
    for a link out); `key: value` lines before the first group are its facts"""
    facts, out = {}, []
    for line in text.split('\n'):
        if not line.strip() or line.lstrip().startswith('#'):
            continue
        if line[0] in ' \t' and out:
            for member in filter(None, (m.strip() for m in line.split(','))):
                words, _, url = member.partition('=')
                out[-1]['members'].append({'words': words.strip(), 'url': url.strip()} if url else {'page': member.replace(' ', '_')})
        elif re.match(r'[\w.]+:\s', line) and not out:
            key, _, value = line.partition(':')
            facts[key.strip()] = value.strip()
        else:
            en, _, ja = line.partition('|')
            out.append({'en': en.strip(), 'ja': ja.strip() or en.strip(), 'members': []})
    return facts, out


class Wiki:
    """The wiki's sources read: every article in both languages, the
    navboxes, the sidebar, the planned pages and the categories' words"""
    def __init__(self, src=WEB):
        self.src = src
        self.pages = {lang: {} for lang in LANGS}
        self.cats = {lang: {} for lang in LANGS}
        self.navboxes, self.planned, self.uses = [], {}, []
        for lang, prefix in LANGS.items():
            base = os.path.join(src, prefix, 'wiki')
            for kind, into in (('pages', self.pages), ('categories', self.cats)):
                folder = os.path.join(base, kind)
                for name in sorted(os.listdir(folder)) if os.path.isdir(folder) else ():
                    if name.endswith('.md'):
                        meta, body = front(read(os.path.join(folder, name)))
                        into[lang][name[:-3]] = {'slug': name[:-3], 'lang': lang, 'meta': meta, 'body': body,
                                                 'file': os.path.relpath(os.path.join(folder, name), src).replace(os.sep, '/'),   # (a URL's: / on Windows too)
                                                 'title': meta.get('title') or name[:-3].replace('_', ' ')}
        base = os.path.join(src, 'wiki')
        folder = os.path.join(base, 'navboxes')
        for name in sorted(os.listdir(folder)) if os.path.isdir(folder) else ():
            if name.endswith('.txt'):
                facts, grouped = groups(read(os.path.join(folder, name)))
                self.navboxes.append({'name': name[:-4], 'facts': facts, 'groups': grouped})
        self.sidebar = groups(read(os.path.join(base, 'sidebar.txt')))[1] if os.path.isfile(os.path.join(base, 'sidebar.txt')) else []
        if os.path.isfile(os.path.join(base, 'planned.txt')):
            for line in read(os.path.join(base, 'planned.txt')).split('\n'):
                if line.strip() and not line.startswith('#'):
                    en, _, ja = line.partition('|')
                    self.planned[en.strip().replace(' ', '_')] = ja.strip()
        rels = [r for r in site_versions.releases() if r['date']]
        self.newest = rels[0] if rels else {'version': '', 'date': None}
        self.versions = {r['version']: r['date'] for r in rels}
        # A History entry can land with its change on dev. Only the current
        # draft may stand in for a date, and only until the release is dated.
        draft = os.path.join(ROOT, 'docs', 'releases', 'unreleased.md')
        title = re.search(r'^title: .*?(\d+\.\d+\.\d+) \(draft\)', read(draft), re.M) if os.path.isfile(draft) else None
        self.draft = title[1] if title and title[1] not in self.versions else None
        self.templates, self.words = {}, {}
        for lang, prefix in LANGS.items():
            path = os.path.join(src, prefix, 'wiki', 'template.html')
            text = read(path if os.path.isfile(path) else os.path.join(WEB, prefix, 'wiki', 'template.html'))
            m = re.search(r'<script type="application/json" id="wiki-words">(.*?)</script>\n?', text, re.S)
            self.words[lang] = json.loads(m.group(1))
            self.templates[lang] = text[:m.start()] + text[m.end():]

    def articles(self, lang='en'):
        """The articles but the Main Page, by title"""
        return sorted((p for s, p in self.pages[lang].items() if s != MAIN), key=lambda p: p['title'].lower())

    def categories(self, lang='en'):
        """Each category's members, by title"""
        out = {}
        for p in self.articles(lang):
            for c in p['meta']['categories']:
                out.setdefault(c.replace(' ', '_'), []).append(p)
        return out

    def title(self, slug, lang):
        """A page's name in a language: its article's title, the planned
        one's, or the address's words"""
        if slug.startswith('Category:'):
            name = slug[len('Category:'):]
            own = self.cats[lang].get(name) or self.cats['en'].get(name)
            return self.words[lang]['category'] + ':' + (own['title'] if own else name.replace('_', ' '))
        if slug in self.pages[lang]:
            return self.pages[lang][slug]['title']
        return (lang == 'ja' and self.planned.get(slug)) or slug.replace('_', ' ')

    def exists(self, slug):
        if slug.startswith('Category:'):
            return slug[len('Category:'):] in self.categories()
        return slug in self.pages['en']

    def redirects(self):
        """Old titles and where each leads"""
        return {old.replace(' ', '_'): p['slug'] for p in self.pages['en'].values() for old in p['meta']['redirects']}

    def section(self, slug, name, lang):
        """A section's heading in a language, by its English anchor (a
        Japanese page's sections are its English page's, by position)"""
        en, own = self.pages['en'].get(slug), self.pages[lang].get(slug)
        marks = [a for _, _, a in headings(en['body'])] if en else []
        words = [w for _, w, _ in headings(own['body'])] if own else []
        k = marks.index(name) if name in marks else -1
        return words[k] if 0 <= k < len(words) else name.replace('_', ' ')

    def boxes(self, slug):
        """Every navbox that lists a page, or is its class's"""
        return [b for b in self.navboxes if b['facts'].get('page') == slug
                or any(m.get('page') == slug for g in b['groups'] for m in g['members'])]


# ---- a page's place ----

def folder(slug):
    """A page's folder under wiki/ ('' the Main Page's)"""
    if slug == MAIN:
        return ''
    space, _, name = slug.partition(':')
    return (SPACES[space] + name if name and space in SPACES else slug) + '/'


class Here:
    """Where a page stands: its language, its name and the ways from it to
    the wiki's root, the language's home page and the site's root"""
    def __init__(self, lang, slug):
        self.lang, self.slug = lang, slug
        depth = folder(slug).count('/')
        self.wiki = '../' * depth or './'
        self.home = '../' * (depth + 1)
        self.up = self.home + ('../' if lang != 'en' else '')
        self.url = SITE_URL + LANGS[lang] + 'wiki/' + folder(slug)

    def to(self, slug):
        return html.escape(self.wiki + folder(slug) if folder(slug) or self.wiki != './' else './')


# ---- an article's text ----

class Text:
    """An article's markdown rendered: wiki links, the build's own words
    ({{version}}), pictures as figures, headings with their anchors"""
    def __init__(self, wiki, here):
        self.wiki, self.here, self.keep = wiki, here, []

    def stash(self, s):
        self.keep.append(s)
        return f'\x02{len(self.keep) - 1}\x02'

    def link(self, target, words=None):
        w, here = self.wiki, self.here
        target, _, section = target.strip().partition('#')
        slug = target.lstrip(':').strip().replace(' ', '_') or here.slug
        w.uses.append((here.lang, here.slug, slug, section))
        there = w.words[here.lang]
        label = site_markdown.inline(words) if words else html.escape(w.title(slug, here.lang))
        if section and not words:
            # (a link to a section under no words: the section's heading in the reader's
            # language, after its page's title where the page is another)
            name = html.escape(w.section(slug, section, here.lang))
            label = label + ' § ' + name if target else name
        frag = '#' + html.escape(section) if section else ''
        if not target:
            return f'<a href="{frag}">{label}</a>'
        if not w.exists(slug):
            tip = html.escape(there['redlink'].format(title=w.title(slug, here.lang)))
            return f'<a class="new" href="{here.to(slug)}{frag}" title="{tip}" rel="nofollow">{label}</a>'
        return f'<a href="{here.to(slug)}{frag}">{label}</a>'

    def magic(self, m):
        name, _, arg = m.group(1).partition('|')
        w, lang = self.wiki, self.here.lang
        if name == 'version':
            return w.newest['version']
        if name == 'version_date':
            return site_versions.when(w.newest['date'], lang) or ''
        if name == 'articles':
            return str(len(w.articles()))
        if name == 'v':
            line = m.string.rfind('\n', 0, m.start()) + 1
            entry = m.string[line:m.start()] == '- '
            if entry and arg == w.draft:
                label = '開発中' if lang == 'ja' else 'In development'
                return self.stash(f'<a href="{GITHUB}/blob/{BRANCH}/CHANGELOG.md#unreleased">{label}</a>')
            w.uses.append((lang, self.here.slug, 'version:' + arg, ''))
            link = f'<a href="{self.here.home}versions/#{site_versions.anchor(arg)}">{html.escape(arg)}</a>'
            # History entries start a list item with the version. Inline
            # references and the infobox's Since row keep the short link.
            date = w.versions.get(arg)
            if date and entry:
                link = f'<time datetime="{date}">{site_versions.when(date, lang, short=True)}</time> ' + link
            return self.stash(link)
        return m.group(0)

    def figure(self, m):
        """A paragraph of pictures alone: one a thumb at the right, more a gallery"""
        shots = re.findall(r'!\[([^\]]*)\]\(([^)\s]+)\)', m.group(0))
        figs = ''.join(f'<figure><img src="\x01{html.escape(src)}" alt="{html.escape(plain(cap))}">'
                       + (f'<figcaption>{self.inline(cap)}</figcaption>' if cap else '') + '</figure>' for cap, src in shots)
        return self.stash(f'<div class="{"thumb" if len(shots) == 1 else "gallery"}">{figs}</div>')

    def marks(self, text):
        """The wiki's own marks in a text, outside its code"""
        parts = re.split(r'(```.*?```|`[^`\n]+`)', text, flags=re.S)
        for k in range(0, len(parts), 2):
            t = re.sub(r'\{\{([a-z_]+(?:\|[^{}|]*)?)\}\}', self.magic, parts[k])
            t = re.sub(r'\[\[([^\[\]|]+)(?:\|([^\[\]]+))?\]\]', lambda m: self.stash(self.link(m.group(1), m.group(2))), t)
            parts[k] = t
        return ''.join(parts)

    def done(self, text):
        while '\x02' in text:
            text = re.sub(r'\x02(\d+)\x02', lambda m: self.keep[int(m.group(1))], text)
        text = text.replace('href="site:', f'href="{self.here.home}')
        text = re.sub(r'<a href="(https?://[^"]+)"', r'<a class="external" href="\1"', text)
        return site_versions.pictures(text, self.here.up)

    def inline(self, text):
        return site_markdown.inline(self.marks(text))

    def line(self, text):
        return self.done(self.inline(text))

    def block(self, body, anchors=None):
        """The body as HTML and its headings: (level, HTML, anchor); a
        Japanese page's anchors are its English page's, by position"""
        own = headings(body)
        text = self.marks(body)
        text = re.sub(r'(?m)^(?:[ \t]*!\[[^\]]*\]\([^)\s]+\)[ \t]*\n?)+$', self.figure, text)
        text, found, k = self.done(site_markdown.markdown(text, shift=0)), [], 0

        def head(m):
            nonlocal k
            a = anchors[k] if anchors and k < len(anchors) else own[k][2] if k < len(own) else f'section_{k}'
            k += 1
            found.append((int(m.group(1)), m.group(2), a))
            return f'<h{m.group(1)} id="{html.escape(a)}">{m.group(2)}</h{m.group(1)}>'
        return re.sub(r'<h([1-6])>(.*?)</h\1>', head, text), found


def contents(found, words):
    """The table of contents, numbered as MediaWiki numbers it"""
    out, count, base = [], [], min(level for level, _, _ in found)
    for level, text, a in found:
        depth = level - base
        count = count[:depth + 1] + [0] * (depth + 1 - len(count))
        count[depth] += 1
        number = '.'.join(str(max(1, n)) for n in count)
        out.append(f'<li class="l{depth + 1}"><a href="#{html.escape(a)}"><span class="n">{number}</span> {re.sub(r"<a [^>]*>|</a>", "", text)}</a></li>')
    return (f'<nav class="toc" aria-labelledby="toc-title"><h2 id="toc-title">{words["contents"]}</h2>'
            f'<ol>{"".join(out)}</ol></nav>')


def infobox(text, page):
    meta = page['meta']
    rows = meta.get('infobox') if isinstance(meta.get('infobox'), list) else []
    if not rows and not meta.get('image'):
        return ''
    out = [f'<aside class="infobox"><h2 class="infobox-title">{html.escape(page["title"])}</h2>']
    if meta.get('image'):
        cap = meta.get('caption', '')
        out.append(f'<figure><img src="\x01{html.escape(meta["image"])}" alt="{html.escape(plain(cap) or page["title"])}">'
                   + (f'<figcaption>{text.inline(cap)}</figcaption>' if cap else '') + '</figure>')
    out.append('<table>')
    for label, value in rows:
        out.append(f'<tr><th scope="row">{text.inline(label)}</th><td>{text.inline(value)}</td></tr>' if value
                   else f'<tr><th class="sub" colspan="2">{text.inline(label)}</th></tr>')
    return text.done(''.join(out) + '</table></aside>')


def members(wiki, here, group):
    """A group's links, each a list item"""
    text = Text(wiki, here)
    out = []
    for m in group['members']:
        if 'url' in m:
            out.append(f'<li><a class="external" href="{html.escape(m["url"])}">{html.escape(m["words"])}</a></li>')
        elif m['page'] == here.slug:
            out.append(f'<li><strong class="self">{html.escape(wiki.title(m["page"], here.lang))}</strong></li>')
        else:
            out.append(f'<li>{text.link(m["page"])}</li>')
    return ''.join(out)


def navbox(wiki, here, box):
    lang, facts = here.lang, box['facts']
    title = html.escape(facts.get('title.' + lang) or facts.get('title') or box['name'].replace('_', ' '))
    if facts.get('page') and facts['page'] != here.slug:
        title = Text(wiki, here).link(facts['page'], title)
    rows = ''.join(f'<tr><th scope="row">{html.escape(g[lang])}</th><td><ul>{members(wiki, here, g)}</ul></td></tr>'
                   for g in box['groups'])
    return (f'<nav class="navbox" aria-label="{html.escape(re.sub(r"<[^>]+>", "", title))}"><table>'
            f'<tr><th class="navbox-title" colspan="2">{title}</th></tr>{rows}</table></nav>')


def catlinks(wiki, here, cats):
    if not cats:
        return ''
    text = Text(wiki, here)
    links = ''.join(f'<li>{text.link(":Category:" + c, html.escape(wiki.title("Category:" + c.replace(" ", "_"), here.lang).split(":", 1)[1]))}</li>'
                    for c in cats)
    return f'<div class="catlinks"><b>{wiki.words[here.lang]["categories"]}</b><ul>{links}</ul></div>'


def article(wiki, page):
    """An article's content: hatnote, infobox, lead, contents, body,
    navboxes and categories, in Wikipedia's order"""
    here = Here(page['lang'], page['slug'])
    text, meta, words = Text(wiki, here), page['meta'], wiki.words[page['lang']]
    en = wiki.pages['en'].get(page['slug'])
    body, found = text.block(page['body'], [a for _, _, a in headings(en['body'])] if en and page['lang'] != 'en' else None)
    box = infobox(text, page)
    # (the lead: what stands before the first section; with an infobox the two
    # are one block, so that a phone can put the box under the lead)
    lead, mark, rest = body.partition('<h2 id=') if box or meta.get('toc') != 'no' else (body, '', '')
    top = f'<p class="hatnote">{text.line(meta["hatnote"])}</p>' if meta.get('hatnote') else ''
    top += f'<div class="wiki-top">{box}<div class="lead">{lead}</div></div>' if box else lead
    if len(found) >= 4 and meta.get('toc') != 'no':
        top += contents(found, words)
    return (top + mark + rest + ''.join(navbox(wiki, here, b) for b in wiki.boxes(page['slug']))
            + catlinks(wiki, here, meta['categories']))


def listing(wiki, here, pages, extra=()):
    """Pages under their first letters, in columns"""
    rows = sorted([(p['title'], Text(wiki, here).link(p['slug'])) for p in pages] + list(extra), key=lambda r: r[0].lower())
    out, letter = [], None
    for title, link in rows:
        first = title[:1].upper()
        if first != letter:
            out.append(('</ul>' if letter else '') + f'<h3>{html.escape(first)}</h3><ul>')
            letter = first
        out.append(f'<li>{link}</li>')
    return '<div class="listing">' + ''.join(out) + ('</ul>' if letter else '') + '</div>'


def category(wiki, lang, name):
    here = Here(lang, 'Category:' + name)
    words, pages = wiki.words[lang], wiki.categories(lang).get(name, [])
    own = wiki.cats[lang].get(name)
    intro = Text(wiki, here).block(own['body'])[0] if own else ''
    count = f'<p class="count">{words["category_count"].format(count=len(pages))}</p>'
    return intro + count + listing(wiki, here, pages)


def all_pages(wiki, lang):
    here = Here(lang, 'Special:AllPages')
    words = wiki.words[lang]
    moved = [(old.replace('_', ' '), f'<i class="redirect">{html.escape(old.replace("_", " "))}</i> → {Text(wiki, here).link(to)}')
             for old, to in wiki.redirects().items()]
    count = f'<p class="count">{words["allpages_count"].format(count=len(wiki.articles(lang)))}</p>'
    return count + listing(wiki, here, wiki.articles(lang), moved)


# ---- the frame ----

def sidebar(wiki, here, source):
    """Navigation, the content groups, Tools and the other language"""
    lang, words = here.lang, wiki.words[here.lang]
    text = Text(wiki, here)
    out = [f'<h2 class="label">{words["navigation"]}</h2><ul>'
           f'<li>{text.link(MAIN, words["mainpage"])}</li>'
           f'<li><a href="{here.to("Special:AllPages")}">{words["allpages"]}</a></li>'
           f'<li><a href="{here.to("Special:AllPages")}" data-wiki-random>{words["random"]}</a></li>'
           f'<li><a href="{here.home}versions/">{words["versions"]}</a></li></ul>']
    for g in wiki.sidebar:
        out.append(f'<h2 class="label">{html.escape(g[lang])}</h2><ul>{members(wiki, here, g)}</ul>')
    tools = []
    if source:
        tools += [f'<li><a class="external" href="{GITHUB}/edit/{BRANCH}/web/{source}" data-umami-event="wiki-edit">{words["edit"]}</a></li>',
                  f'<li><a class="external" href="{GITHUB}/commits/{BRANCH}/web/{source}">{words["history"]}</a></li>']
    tools.append(f'<li><a class="external" href="{GITHUB}/issues/new" data-umami-event="wiki-report">{words["report"]}</a></li>')
    other = 'ja' if lang == 'en' else 'en'
    out.append(f'<h2 class="label">{words["tools"]}</h2><ul>{"".join(tools)}</ul>')
    out.append(f'<h2 class="label">{words["languages"]}</h2><ul><li><a href="{here.up}{LANGS[other]}wiki/{html.escape(folder(here.slug))}"'
               f' hreflang="{other}" lang="{other}">{words["other"]}</a></li></ul>')
    return text.done(''.join(out))


def page(wiki, lang, slug, title, content, summary, kind, source=None, index=True):
    """A page of the wiki in its language's frame"""
    here, words = Here(lang, slug), wiki.words[lang]
    main = slug == MAIN
    other = 'ja' if lang == 'en' else 'en'
    fill = {
        'title': html.escape(title),
        'history': (f'<a href="#History">{html.escape(wiki.section(slug, "History", lang))} ↓</a>'
                    if '<h2 id="History">' in content else ''),
        'pagetitle': html.escape(words['site'] if main else f'{title}{words["sep"]}{words["site"]}'),
        'description': html.escape(summary),
        'canonical': html.escape(here.url),
        'en': html.escape(Here('en', slug).url), 'ja': html.escape(Here('ja', slug).url),
        'robots': '' if index else '<meta name="robots" content="noindex">\n',
        'up': here.up, 'home': here.home, 'wiki': here.wiki,
        'other': f'{here.up}{LANGS[other]}wiki/{html.escape(folder(slug))}',
        'kind': words[kind], 'class': 'main-page' if main else kind,
        'sidebar': sidebar(wiki, here, source), 'content': content,
    }
    return re.sub(r'\{wiki:(\w+)\}', lambda m: fill.get(m.group(1), m.group(0)), wiki.templates[lang])


def stub(wiki, lang, old, to):
    """An old title's page: it forwards, and says where to"""
    url, title = html.escape('../' + folder(to)), html.escape(wiki.title(to, lang))
    return (f'<!doctype html>\n<html lang="{lang}">\n<head>\n<meta charset="utf-8">\n<title>{title}</title>\n'
            f'<meta name="robots" content="noindex">\n<link rel="canonical" href="{html.escape(Here(lang, to).url)}">\n'
            f'<meta http-equiv="refresh" content="0; url={url}">\n'
            f'<script>location.replace({json.dumps(html.unescape(url))} + location.hash);</script>\n</head>\n'
            f'<body>\n<p>{wiki.words[lang]["redirect"]} <a href="{url}">{title}</a></p>\n</body>\n</html>\n')


def search(wiki, lang):
    """The search's index: each article's title, address, summary, headings and words"""
    moved = {}
    for old, to in wiki.redirects().items():
        moved.setdefault(to, []).append(old.replace('_', ' '))
    out = []
    for slug, p in sorted(wiki.pages[lang].items()):
        body = plain(re.sub(r'\{\{[^{}]*\}\}|^\s*</?[a-z][^>]*>\s*$', '', p['body'], flags=re.M))
        out.append({'t': p['title'], 'u': folder(slug), 's': plain(p['meta'].get('summary', '')),
                    'h': [w for _, w, _ in headings(p['body'])], 'r': moved.get(slug, []),
                    'x': ' '.join(re.sub(r'^#+\s*|\|', ' ', body, flags=re.M).split())})
    return out


def rendered(wiki):
    """Every file of the built wiki, by its path under the site's root"""
    out, wiki.uses = {}, []
    for lang, prefix in LANGS.items():
        base, words = prefix + 'wiki/', wiki.words[lang]
        for slug, p in wiki.pages[lang].items():
            title = words['site'] if slug == MAIN and not p['meta'].get('title') else p['title']
            out[base + folder(slug) + 'index.html'] = page(wiki, lang, slug, title, article(wiki, p),
                                                           plain(p['meta'].get('summary', '')), 'article', p['file'])
        for name in wiki.categories('en'):
            title = wiki.title('Category:' + name, lang)
            out[base + SPACES['Category'] + name + '/index.html'] = page(
                wiki, lang, 'Category:' + name, title, category(wiki, lang, name),
                words['category_summary'].format(title=title.split(':', 1)[1]), 'category',
                wiki.cats[lang][name]['file'] if name in wiki.cats[lang] else None)
        out[base + SPACES['Special'] + 'AllPages/index.html'] = page(
            wiki, lang, 'Special:AllPages', words['allpages'], all_pages(wiki, lang), words['allpages_summary'], 'special', index=False)
        for old, to in list(wiki.redirects().items()) + ([(MAIN, MAIN)] if MAIN in wiki.pages[lang] else []):
            out[base + old + '/index.html'] = stub(wiki, lang, old, to)
        out[base + 'search.json'] = json.dumps(search(wiki, lang), ensure_ascii=False, separators=(',', ':'))
    return out


# ---- what is wrong with the sources ----

def check(wiki, out=None):
    """The sources' faults, each a line: a page without its other language
    or out of step with it, a link to a page that is neither there nor
    planned, a section no page has, a navbox's or the sidebar's member
    likewise, a source that names a file that is not there"""
    bad = []
    out = out if out is not None else rendered(wiki)
    en, ja = wiki.pages['en'], wiki.pages['ja']
    moved = wiki.redirects()
    for slug in sorted(set(en) | set(ja)):
        if not SLUG.fullmatch(slug):
            bad.append(f'{slug}: a page\'s name is letters, digits, underscores and ()\'.,!&+- alone')
        if slug in SPACES or slug in moved:
            bad.append(f'{slug}: the name is taken (a namespace\'s folder, or another page\'s old title)')
        if slug not in en or slug not in ja:
            bad.append(f'{slug}: no {"English" if slug not in en else "Japanese"} page (web/{"" if slug not in en else "ja/"}wiki/pages/{slug}.md)')
            continue
        a, b = en[slug], ja[slug]
        if [h[0] for h in headings(a['body'])] != [h[0] for h in headings(b['body'])]:
            bad.append(f'ja {slug}: the same headings as the English page, level by level '
                       f'({[h[0] for h in headings(a["body"])]} against {[h[0] for h in headings(b["body"])]})')
        shots = [re.findall(r'!\[[^\]]*\]\(([^)\s]+)\)', p['body']) + [p['meta'].get('image')] for p in (a, b)]
        if shots[0] != shots[1]:
            bad.append(f'ja {slug}: the same pictures as the English page, in order')
        versions = [re.findall(r'\{\{v\|([^}]+)\}\}', p['body']) for p in (a, b)]
        if versions[0] != versions[1]:
            bad.append(f'ja {slug}: the same version links as the English page, in order')
        rows = [len(p['meta'].get('infobox') or []) if isinstance(p['meta'].get('infobox'), list) else 0 for p in (a, b)]
        if rows[0] != rows[1]:
            bad.append(f'ja {slug}: the infobox\'s rows as the English page\'s ({rows[0]} against {rows[1]})')
        for key in ('categories', 'redirects', 'sources'):
            if a['meta'][key] != b['meta'][key]:
                bad.append(f'ja {slug}: the same {key} as the English page')
        for p in (a, b):
            me = f'{p["lang"]} {slug}'
            for key in ('title', 'summary'):
                if not p['meta'].get(key):
                    bad.append(f'{me}: no {key} in its frontmatter')
            if not p['meta']['sources'] and slug != MAIN:
                bad.append(f'{me}: no sources in its frontmatter (the docs it rests on)')
            if any(level == 1 for level, _, _ in headings(p['body'])):
                bad.append(f'{me}: a heading of the first level (the title is the page\'s; sections start at ##)')
            for shot in re.findall(r'!\[[^\]]*\]\(([^)\s]+)\)', p['body']) + [p['meta'].get('image')]:
                if shot and not (site_versions.site_file(shot) and os.path.isfile(site_versions.site_file(shot))):
                    bad.append(f'{me}: the picture {shot} is not one of docs/screenshots (shots/) or docs/clips (clips/)')
        for source in a['meta']['sources']:
            if not os.path.exists(os.path.join(ROOT, source)):
                bad.append(f'en {slug}: its source {source} is not there')
        if slug != MAIN and not re.match(r"\s*(?:<[^>]+>\s*)*(?:\S+\s+){0,6}?\*\*", a['body']):
            bad.append(f'en {slug}: the lead opens with the page\'s name in bold')
    # (every link: its page there or planned, its section one the page has)
    for lang, frm, slug, section in sorted(set(wiki.uses)):
        me = f'{lang} {frm}'
        if slug.startswith('version:'):
            if slug[len('version:'):] not in wiki.versions:
                bad.append(f'{me}: {{{{v|{slug[8:]}}}}} names no released version')
        elif slug in moved:
            bad.append(f'{me}: links [[{slug}]], an old title: link [[{moved[slug]}]]')
        elif not wiki.exists(slug):
            if slug not in wiki.planned:
                bad.append(f'{me}: a red link, [[{slug}]]: no such page, and web/wiki/planned.txt does not name it')
        elif section and section not in [h[2] for h in headings(en[slug]['body'])]:
            bad.append(f'{me}: [[{slug}#{section}]] names a section that page does not have')
    for path, text in out.items():
        if path.endswith('.html'):
            kept = re.sub(r'<(code|pre|script)\b.*?</\1>', '', text, flags=re.S)
            for leftover in ('](', '**', '[[', ']]', '{{', '{wiki:', '<p>|', '<p>- ', '<p>#', '\x00', '\x01', '\x02'):
                if leftover in kept:
                    bad.append(f'{path}: markdown left as text ({leftover!r})')
    return bad


def sitemap(wiki):
    """The articles' addresses for the site's sitemap: none while planned.txt
    names a page, so that search engines are not sent to a wiki of red links
    (the file is empty since the switch-over from the FAQ; docs/project/wiki.md)"""
    return [] if wiki.planned else ['wiki/' + folder(slug) for slug in sorted(wiki.pages['en'])]


def build(out, src=WEB):
    """The wiki in a built site (out/ as web/ copied): its pages written,
    its sources taken out; returns the articles' addresses for the sitemap"""
    wiki = Wiki(src)
    for lang, prefix in LANGS.items():
        for name in SOURCES:
            path = os.path.join(out, prefix, 'wiki', name)
            if os.path.isdir(path):
                shutil.rmtree(path)
            elif os.path.isfile(path):
                os.remove(path)
    for path, text in rendered(wiki).items():
        os.makedirs(os.path.dirname(os.path.join(out, path)), exist_ok=True)
        with open(os.path.join(out, path), 'w', encoding='utf-8') as f:
            f.write(text)
    return sitemap(wiki)


if __name__ == '__main__':
    if '-h' in sys.argv[1:] or '--help' in sys.argv[1:]:   # the usage, and no folder made
        print(__doc__)
        sys.exit(0)
    if sys.argv[1:] == ['--check']:
        problems = check(Wiki())
        print('\n'.join(problems) or 'the wiki\'s sources are whole')
        sys.exit(1 if problems else 0)
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    shutil.copytree(WEB, sys.argv[1], dirs_exist_ok=True)
    build(sys.argv[1])
