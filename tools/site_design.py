"""Static bilingual guide to the PET. Read only the design concepts, PET
header and reviewed public media. Never depend on a build of the game."""
from html import escape
from pathlib import Path

import ui_design

PAGES = {'en': 'design/', 'ja': 'ja/design/'}
JA = dict(zip(ui_design.GROUPS, ('基本', 'パーツ', 'パターン', '動き', '画面')))
MARK = '<!-- design:catalog -->'
TOPICS = '<!-- design:topics -->'


def measurements(key, tokens):
    group = {'palette': 'colors', 'type-and-space': 'spacing', 'timing': 'motion'}.get(key)
    if not group:
        return ''
    unit = {'colors': '', 'spacing': ' px', 'motion': ' f'}[group]
    items = []
    for name, value in tokens[group].items():
        swatch = f'<i style="background:{value}"></i>' if group == 'colors' else ''
        items.append(f'<li>{swatch}<code>{name}</code> <b>{value}{unit}</b></li>')
    return '<ul class="tokens">' + ''.join(items) + '</ul>'


def fill(text, lang, data):
    if text.count(MARK) != 1 or text.count(TOPICS) != 1:
        raise ValueError(f'{lang} design page needs one catalogue marker')
    ja = lang == 'ja'
    root = '../../' if ja else '../'
    pages = data['pages']
    titles = {p['id']: escape(p['ja'][0] if ja else p['title']) for p in pages}
    # A full frame selected for one entry also illustrates its shared parts.
    labels = {p['site']['story']: escape(p['site']['label'][int(ja)]) for p in pages if 'label' in p['site']}
    nav, articles = [], []
    for group in data['groups']:
        label = JA[group] if ja else group
        nav.append(f'<div><h2>{label}</h2>')
        for page in pages:
            if page['group'] != group:
                continue
            key, site = page['id'], page['site']
            title = titles[key]
            desc, detail = page['ja'][1:] if ja else (page['description'], dict(page['sections'])['Structure'])
            nav.append(f'<a href="#{key}">{title}</a>')
            main = site['story']
            png = f'{root}shots/ui-{main}.png'
            samples = [main] + [s for s in page['stories'] if s != main and s in labels]
            strip = ''
            if len(samples) > 1:
                links = []
                for name in samples:
                    src = f'{root}shots/ui-{name}.png'
                    current = ' aria-current="true"' if name == main else ''
                    links.append(f'<a href="{src}"{current}><img src="{src}" alt="" loading="lazy">{labels[name]}</a>')
                strip = '<div class="samples">' + ''.join(links) + '</div>'
            example = f'<a class="example" href="{png}"><img src="{png}" alt="{title}" loading="lazy"></a>'
            if 'clip' in site:
                clip = root + 'clips/' + site['clip']
                watch = '動画を見る' if ja else 'Watch in play'
                example += (f'<details><summary>{watch}</summary>'
                            f'<video playsinline controls muted preload="none" poster="{clip}.png" aria-label="{title}">'
                            f'<source src="{clip}.webm" type="video/webm"><source src="{clip}.mp4" type="video/mp4">'
                            '</video></details>')
            related = ''.join(f'<a href="#{k}">{titles[k]}</a>' for k in page['related'])
            more = '関連項目' if ja else 'Related'
            source = '仕様書（英語）' if ja else 'Design notes'
            notes = root + 'design/' + key + '.md'
            articles.append(f'''<article id="{key}">
<div class="specimen panel">
<div class="preview">{example}</div>
<div class="copy"><small>{label}</small><h2 tabindex="-1">{title}</h2>
<p>{escape(desc)}</p><p>{escape(detail)}</p>
<a class="notes" href="{notes}" hreflang="en">{source} ↗</a></div>
</div>
{strip}
{measurements(key, data['tokens'])}
<div class="related"><b>{more}</b>{related}</div>
</article>''')
        nav.append('</div>')
    text = text.replace(TOPICS, '<div class="topics">' + '\n'.join(nav) + '</div>')
    return text.replace(MARK, '<div class="examples">' + '\n'.join(articles) + '</div>')


def build(out):
    data = ui_design.catalog()
    for lang, page in PAGES.items():
        path = Path(out) / page / 'index.html'
        path.write_text(fill(path.read_text(encoding='utf-8'), lang, data), encoding='utf-8')
    ui_design.export(Path(out) / PAGES['en'], data)
