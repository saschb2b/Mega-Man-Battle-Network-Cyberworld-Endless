"""The bilingual PET guide, component comparisons and complete screens.
All three are static projections of the same OKF concepts and reviewed frames."""
from html import escape
from pathlib import Path

import ui_design

PAGES = {'en': 'design/', 'ja': 'ja/design/'}
JA = dict(zip(ui_design.GROUPS, ('基本', 'パーツ', 'パターン', '動き', '画面')), Atoms='アトム')
MARK = '<!-- design:catalog -->'
TOPICS = '<!-- design:topics -->'
MODES = '<!-- design:modes -->'
JA['Screen patterns'] = '画面パターン'
SECTIONS = {'': ('Overview', '概要'), '/specs': ('Specs', '仕様'),
            '/guidelines': ('Guidelines', '指針'), '/accessibility': ('Accessibility', '使いやすさ')}


class Guide:
    def __init__(self, data, lang):
        self.ja = lang == 'ja'
        self.root = '../../' if self.ja else '../'
        self.tokens = data['tokens']
        self.pages = data['pages']
        self.parts = data['parts']
        self.sites = ui_design.public_frames(self.pages)
        self.titles = {p['id']: escape(p['ja'][0] if self.ja else p['title']) for p in self.pages + self.parts}
        self.labels = {s: escape(site['label'][self.ja]) for s, site in self.sites.items()}

    def t(self, en, ja):
        return ja if self.ja else en

    def description(self, page):
        return escape(page['ja'][1] if self.ja else page['description'])

    def group(self, group):
        return JA[group] if self.ja else group

    def highlight(self, story, box):
        w, h = self.sites[story]['size']
        x, y, width, height, _ = box
        return (f'<i aria-hidden="true" style="left:{100*x/w:.3f}%;top:{100*y/h:.3f}%;'
                f'width:{100*width/w:.3f}%;height:{100*height/h:.3f}%"></i>')

    def frame(self, story, box=None, *, labelled=False):
        w, h = self.sites[story]['size']
        src = f'{self.root}shots/{self.sites[story]["file"]}.png'
        mark = self.highlight(story, box) if box else ''
        alt = self.labels[story] if labelled else ''
        return (f'<span class="frame"><img src="{src}" width="{w}" height="{h}" '
                f'alt="{alt}" loading="lazy">{mark}</span>')

    def specs(self, page):
        units = {'colors': '', 'spacing': ' px', 'motion': self.t(' frames', ' フレーム')}
        items = []
        for group, values in self.tokens.items():
            for name, value in values.items():
                if name in page['roles']:
                    chip = f'<i style="background:{value}"></i>' if group == 'colors' else ''
                    items.append(f'<li>{chip}<code>{name}</code> <b>{value}{units[group]}</b></li>')
        helpers = ' '.join(f'<code>{escape(fn)}()</code>' for fn in page['symbols'])
        return (f'<h3>{self.t("Shared PET tokens", "PETの共通トークン")}</h3>'
                f'<ul class="tokens">{"".join(items)}</ul>'
                f'<h3>{self.t("Implementation", "実装")}</h3><div class="helpers">{helpers}</div>'
                f'<p><code>python3 build.py ui-atlas {page["id"]}</code></p>')

    def rules(self, do, avoid):
        return (f'<div class="rules"><div><h3>✓ {self.t("Do", "使い方")}</h3><p>{escape(do)}</p></div>'
                f'<div><h3>× {self.t("Don’t", "避けること")}</h3><p>{escape(avoid)}</p></div></div>')

    def related(self, page):
        links = ''.join(f'<a href="#{key}">{self.titles[key]}</a>' for key in page['related'])
        links += ''.join(f'<a href="#components/{key}">{self.titles[key]}</a>' for key in page.get('compare', []))
        folder = 'parts/' if 'variants' in page else ''
        notes = f'{self.root}design/{folder}{page["id"]}.md'
        return (f'<div class="related"><b>{self.t("Related", "関連項目")}</b>{links}'
                f'<a href="{notes}" hreflang="en">{self.t("Design notes", "仕様書（英語）")} ↗</a></div>')

    def card(self, href, frame, name, caption):
        return f'<a class="tile" href="#{href}">{frame}<strong>{name}</strong><span>{caption}</span></a>'

    def components(self):
        blocks = []
        for group in ui_design.PART_GROUPS:
            cards = []
            for part in self.parts:
                if part['group'] != group:
                    continue
                key = part['id']
                story, box = next(iter(part['variants'].items()))
                cards.append(self.card('components/' + key, self.frame(story, box),
                                       self.titles[key], self.description(part)))
            blocks.append(f'<h3>{self.group(group)}</h3><div class="grid">{"".join(cards)}</div>')
        return self.article('components', self.t('Component library', 'コンポーネント一覧'), ''.join(blocks))

    def sections(self, key, title):
        links = ''.join(f'<a href="#{key}{path}">{label[self.ja]}</a>' for path, label in SECTIONS.items())
        return f'<nav class="sections" aria-label="{title}">{links}</nav>'

    def part_links(self, heading, parts):
        links = ''.join(f'<a href="#components/{key}">{self.titles[key]}</a>' for key in parts)
        return f'<div class="related"><b>{heading}</b>{links}</div>' if links else ''

    def component(self, part):
        key = part['id']
        path = 'components/' + key
        rules = dict(part['sections'])
        if self.ja:
            do, avoid, spec, access = part['ja'][2:]
        else:
            do, avoid, spec, access = (rules[k] for k in ('Do', 'Don’t', 'Specs', 'Accessibility'))
        variants = [self.card('compositions/' + story, self.frame(story, box),
                              self.labels[story], escape(box[-1][self.ja])) for story, box in part['variants'].items()]
        label = self.t('Compare variations' if len(variants) > 1 else 'In context', '使用例')
        more = ''
        if len(variants) > 3:
            count = len(variants) - 3
            show = self.t('More examples', 'ほかの例')
            more = f'<details class="more"><summary>{show} ({count})</summary><div class="grid">{"".join(variants[3:])}</div></details>'
        toggle = self.t('Highlight part', '部品を強調')
        children = self.part_links(self.t('Can include', '構成部品'), part['contains'])
        parents = self.part_links(self.t('Used in', '使用先'), [p['id'] for p in self.parts if key in p['contains']])
        topic = part['related'][0]
        selector = self.t('Show example', '使用例を表示')
        preview = f'<div class="preview"><select class="variant" aria-label="{selector}" hidden></select>{variants[0]}</div>'
        body = f'''{self.sections(path, self.titles[key])}
<div class="sheet"><p class="lead">{self.description(part)}</p>
<div class="compare"><h3>{label}</h3><label><input type="checkbox" checked> {toggle}</label></div>
<div class="grid">{"".join(variants[:3])}</div>{more}{children}{parents}</div>
<div class="sheet" id="{path}/specs"><div class="specimen">{preview}
<div><h3>{self.t("Anatomy and layout", "構成と配置")}</h3><p>{escape(spec)}</p>
{self.specs(part)}</div></div></div>
<div class="sheet" id="{path}/guidelines">{self.rules(do, avoid)}
{children}{parents}<div class="related"><a href="#{topic}/guidelines">{self.titles[topic]} · {self.t("Behaviour", "動作")} →</a></div></div>
<div class="sheet" id="{path}/accessibility"><div class="specimen">{preview}
<div><h3>{self.t("Check in play", "プレイ中の確認")}</h3><p>{escape(access)}</p>
<a href="#{topic}/accessibility">{self.titles[topic]} · {self.t("Review", "確認項目")} →</a></div></div></div>
{self.related(part)}'''
        return self.article(path, self.titles[key], body, self.group(part['group']))

    def in_frame(self, story):
        return [part for part in self.parts if story in part['variants']]

    def compositions(self):
        cards = []
        for story, title in self.labels.items():
            parts = ' · '.join(self.titles[p['id']] for p in self.in_frame(story))
            cards.append(self.card('compositions/' + story, self.frame(story), title, parts))
        return self.article('compositions', self.t('Screen compositions', '画面構成一覧'),
                            f'<div class="grid">{"".join(cards)}</div>')

    def composition(self, story):
        rows = []
        for part in self.in_frame(story):
            key = part['id']
            box = part['variants'][story]
            caption = escape(box[-1][self.ja])
            locate = self.t('Highlight', '強調')
            rows.append(f'<li><button type="button" aria-pressed="false" hidden '
                        f'aria-label="{locate} {self.titles[key]}">{len(rows)+1:02}</button>'
                        f'<div><a href="#components/{key}">{self.titles[key]} ↗</a><span>{caption}</span></div>'
                        f'<template>{self.highlight(story, box)}</template></li>')
        src = f'{self.root}shots/{self.sites[story]["file"]}.png'
        topics = ''.join(f'<a href="#{p["id"]}">{self.titles[p["id"]]}</a>' for p in self.pages
                         if story in p['stories'] or story in p['site'].get('pairs', {}))
        hint = self.t('Select a number to highlight a part. Select its name to compare variations.',
                      '番号を選ぶと位置が分かります。名前から使い分けを比較できます。')
        body = f'''<div class="specimen">
<a class="example" href="{src}">{self.frame(story, labelled=True)}</a>
<div><p class="inspect-hint" hidden>{hint}</p><ul class="anatomy">{"".join(rows)}</ul></div></div>
<div class="related"><b>{self.t("In the guide", "ガイド")}</b>{topics}</div>'''
        return self.article('compositions/' + story, self.labels[story], body, self.t('Composition', '画面構成'))

    def preview(self, page):
        site = page['site']
        main = site['story']
        samples = [main] + [s for s in page['stories'] if s != main and s in self.labels]
        samples.extend(site.get('pairs', {}))
        strip = ''
        if len(samples) > 1:
            links = []
            for name in samples:
                current = ' aria-current="true"' if name == main else ''
                links.append(f'<a href="#compositions/{name}"{current}>{self.frame(name)}{self.labels[name]}</a>')
            strip = '<div class="samples">' + ''.join(links) + '</div>'
        inspect = self.t('Explore composition', '画面構成を見る')
        example = f'<a class="example" href="#compositions/{main}">{self.frame(main, labelled=True)}<b>{inspect} →</b></a>'
        if 'clip' in site:
            clip = self.root + 'clips/' + site['clip']
            watch = self.t('Watch in play', '動画を見る')
            example += (f'<details><summary>{watch}</summary>'
                        f'<video playsinline controls muted preload="none" poster="{clip}.png" aria-label="{self.titles[page["id"]]}">'
                        f'<source src="{clip}.webm" type="video/webm"><source src="{clip}.mp4" type="video/mp4">'
                        '</video></details>')
        return f'<div class="preview">{example}{strip}</div>'

    def topic(self, page):
        key = page['id']
        rules = dict(page['ja_rules'], Structure=page['ja'][2]) if self.ja else dict(page['sections'])
        states = ''
        if page['states']:
            pairs = ''.join(f'<dt>{escape(a[self.ja])}</dt><dd>{escape(b[self.ja])}</dd>' for a, b in page['states'])
            states = f'<h3>{self.t("States", "状態")}</h3><dl>{pairs}</dl>'
        parts = self.part_links(self.t('Parts', '部品'), [p['id'] for p in self.parts if key in p['related']])
        body = f'''{self.sections(key, self.titles[key])}
<div class="specimen">{self.preview(page)}
<div class="copy">
<div class="sheet"><p class="lead">{self.description(page)}</p>
<h3>{self.t("Structure", "構成")}</h3><p>{escape(rules["Structure"])}</p>{parts}</div>
<div class="sheet" id="{key}/specs">{self.specs(page)}</div>
<div class="sheet" id="{key}/guidelines">{self.rules(rules["Usage"], rules["Avoid"])}
<h3>{self.t("Behaviour", "動作")}</h3><p>{escape(rules["Behaviour"])}</p>{states}</div>
<div class="sheet" id="{key}/accessibility"><h3>{self.t("Accessibility", "使いやすさ")}</h3>
<p>{escape(rules["Accessibility"])}</p><h3>{self.t("Review in play", "プレイ中の確認")}</h3>
<p>{escape(rules["Review"])}</p></div></div></div>
{self.related(page)}'''
        return self.article(key, self.titles[key], body, self.group(page['group']))

    @staticmethod
    def article(key, title, body, group=''):
        crumb = f'<small>{group}</small>' if group else ''
        return f'<article class="panel" id="{key}">{crumb}<h2 tabindex="-1">{title}</h2>\n{body}\n</article>'

    def fill(self, text):
        if any(text.count(marker) != 1 for marker in (MODES, TOPICS, MARK)):
            raise ValueError('design template needs one marker each for modes, topics and catalogue')
        menu = [('components', self.t('Components', '部品')), ('compositions', self.t('Compositions', '画面構成')),
                (self.pages[0]['id'], self.t('Guide', 'ガイド'))]
        modes = ''.join(f'<a href="#{key}">{label}</a>' for key, label in menu)
        nav = []
        for prefix, pages in [('components/', self.parts), ('', self.pages)]:
            for group in dict.fromkeys(p['group'] for p in pages):
                links = ''.join(f'<a href="#{prefix}{p["id"]}">{self.titles[p["id"]]}</a>'
                                for p in pages if p['group'] == group)
                nav.append(f'<div><h2>{self.group(group)}</h2>{links}</div>')
        links = ''.join(f'<a href="#compositions/{s}">{name}</a>' for s, name in self.labels.items())
        nav.append(f'<div><h2>{menu[1][1]}</h2>{links}</div>')
        text = text.replace(TOPICS, '<div class="topics">' + '\n'.join(nav) + '</div>')
        text = text.replace(MODES, f'<nav class="modes" aria-label="PET">{modes}</nav>')
        articles = [self.components(), *map(self.component, self.parts), self.compositions(),
                    *map(self.composition, self.sites), *map(self.topic, self.pages)]
        return text.replace(MARK, '<div class="examples">' + '\n'.join(articles) + '</div>')


def fill(text, lang, data):
    return Guide(data, lang).fill(text)


def build(out):
    data = ui_design.catalog()
    for lang, page in PAGES.items():
        path = Path(out) / page / 'index.html'
        path.write_text(fill(path.read_text(encoding='utf-8'), lang, data), encoding='utf-8')
    ui_design.export(Path(out) / PAGES['en'], data)
