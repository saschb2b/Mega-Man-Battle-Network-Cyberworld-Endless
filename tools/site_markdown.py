#!/usr/bin/env python3
"""The site's markdown, rendered with the standard library alone: what the
releases' notes write (tools/site_versions.py) and what the wiki's articles
write (tools/site_wiki.py; docs/project/wiki.md). Headings, paragraphs,
lists, tables, quotes, fenced code, rules, and a block of the text's own
HTML kept as it is; in a line, code, links, pictures, strong and emphasis.
"""
import html
import re

BLOCK_TAGS = {'p', 'div', 'h1', 'h2', 'h3', 'h4', 'h5', 'h6', 'table', 'details', 'summary', 'hr', 'br',
              'ul', 'ol', 'li', 'figure', 'section', 'blockquote', 'pre', 'video', 'center'}
TAG = re.compile(r'</?[A-Za-z][A-Za-z0-9-]*(?:\s[^<>]*)?/?>')


def esc(text):
    """Text as HTML: its entities kept"""
    return re.sub(r'&(?!#?\w+;)', '&amp;', text).replace('<', '&lt;').replace('>', '&gt;')


def inline(text):
    """A line's markdown: code, escapes, its own HTML, links, strong and emphasis"""
    keep = []

    def stash(s):
        keep.append(s)
        return f'\x00{len(keep) - 1}\x00'

    text = re.sub(r'(`+)(.+?)\1', lambda m: stash('<code>' + esc(m.group(2).strip()) + '</code>'), text)
    text = re.sub(r'<(https?://[^>\s]+)>', lambda m: stash(f'<a href="{html.escape(m.group(1))}">{esc(m.group(1))}</a>'), text)
    text = re.sub(r'\\([\\`*_{}\[\]()#+\-.!|<>~])', lambda m: stash(esc(m.group(1))), text)
    text = TAG.sub(lambda m: stash(m.group(0)), text)
    text = re.sub(r'!\[([^\]]*)\]\(([^)\s]+)\)',
                  lambda m: stash(f'<img src="{html.escape(m.group(2))}" alt="{html.escape(m.group(1))}">'), text)
    text = re.sub(r'\[([^\[\]]+)\]\(([^)\s]+)\)',
                  lambda m: stash(f'<a href="{html.escape(m.group(2))}">{emphasis(esc(m.group(1)))}</a>'), text)
    text = emphasis(esc(text))
    while '\x00' in text:
        text = re.sub(r'\x00(\d+)\x00', lambda m: keep[int(m.group(1))], text)
    return text


def emphasis(text):
    text = re.sub(r'\*\*(.+?)\*\*', r'<strong>\1</strong>', text)
    text = re.sub(r'(?<!\w)__(.+?)__(?!\w)', r'<strong>\1</strong>', text)
    text = re.sub(r'\*([^*\s](?:[^*]*[^*\s])?)\*', r'<em>\1</em>', text)
    return re.sub(r'(?<![\w\\])_([^_\s](?:[^_]*[^_\s])?)_(?!\w)', r'<em>\1</em>', text)


def html_block(line):
    """A line that opens a block of the notes' own HTML: a block tag, or a lone tag"""
    m = re.match(r'\s{0,3}<(/?)([A-Za-z][A-Za-z0-9-]*)', line)
    return bool(m) and (m.group(2).lower() in BLOCK_TAGS or bool(TAG.fullmatch(line.strip())))


def starts_block(line):
    return bool(re.match(r'\s{0,3}(#{1,6}\s|[-*+]\s|\d+[.)]\s|>|\||```|(-{3,}|\*{3,}|_{3,})\s*$)', line)) \
        or html_block(line)


def cells(row):
    row = row.strip()
    row = row[1:] if row.startswith('|') else row
    row = row[:-1] if row.endswith('|') and not row.endswith('\\|') else row
    return [c.strip() for c in re.split(r'(?<!\\)\|', row)]


def markdown(md, shift=1):
    """The notes' markdown as HTML, its headings `shift` levels down (the
    page's own headings above them)"""
    lines, out, i = md.split('\n'), [], 0
    while i < len(lines):
        line = lines[i]
        if not line.strip():
            i += 1
        elif re.match(r'\s{0,3}(-{3,}|\*{3,}|_{3,})\s*$', line):
            out.append('<hr>')
            i += 1
        elif re.match(r'\s{0,3}#{1,6}\s', line):
            m = re.match(r'\s{0,3}(#{1,6})\s+(.*?)(?:\s+#+)?\s*$', line)
            n = min(6, len(m.group(1)) + shift)
            out.append(f'<h{n}>{inline(m.group(2))}</h{n}>')
            i += 1
        elif line.startswith('```'):
            j = i + 1
            while j < len(lines) and not lines[j].startswith('```'):
                j += 1
            out.append('<pre><code>' + esc('\n'.join(lines[i + 1:j])) + '</code></pre>')
            i = j + 1
        elif html_block(line):
            j = i
            while j < len(lines) and lines[j].strip():
                j += 1
            out.append('\n'.join(lines[i:j]))
            i = j
        elif line.lstrip().startswith('|') and i + 1 < len(lines) and re.match(r'\s*\|?\s*:?-+', lines[i + 1]):
            head, aligns = cells(line), cells(lines[i + 1])
            align = ['right' if a.endswith(':') and not a.startswith(':') else 'center' if a.startswith(':') and a.endswith(':')
                     else None for a in aligns]
            j, rows = i + 2, []
            while j < len(lines) and lines[j].lstrip().startswith('|'):
                rows.append(cells(lines[j]))
                j += 1

            def row(cs, tag):
                styled = ['' if k >= len(align) or not align[k] else ' style="text-align:%s"' % align[k] for k in range(len(cs))]
                return '<tr>' + ''.join(f'<{tag}{styled[k]}>{inline(c)}</{tag}>' for k, c in enumerate(cs)) + '</tr>'
            out.append('<div class="table"><table><thead>' + row(head, 'th') + '</thead><tbody>'
                       + ''.join(row(r, 'td') for r in rows) + '</tbody></table></div>')
            i = j
        elif re.match(r'\s{0,3}([-*+]|\d+[.)])\s', line):
            ordered = bool(re.match(r'\s{0,3}\d', line))
            items, j = [], i
            while j < len(lines) and lines[j].strip():
                m = re.match(r'\s{0,3}(?:[-*+]|\d+[.)])\s+(.*)', lines[j])
                if m:
                    items.append(m.group(1))
                elif starts_block(lines[j]):
                    break
                else:
                    items[-1] += ' ' + lines[j].strip()
                j += 1
            tag = 'ol' if ordered else 'ul'
            out.append(f'<{tag}>' + ''.join(f'<li>{inline(t)}</li>' for t in items) + f'</{tag}>')
            i = j
        elif line.lstrip().startswith('>'):
            j = i
            while j < len(lines) and lines[j].lstrip().startswith('>'):
                j += 1
            out.append('<blockquote>' + markdown('\n'.join(re.sub(r'^\s*>\s?', '', l) for l in lines[i:j]), shift)
                       + '</blockquote>')
            i = j
        else:
            j = i + 1
            while j < len(lines) and lines[j].strip() and not starts_block(lines[j]):
                j += 1
            out.append('<p>' + inline(' '.join(l.strip() for l in lines[i:j])) + '</p>')
            i = j
    return '\n'.join(out)
