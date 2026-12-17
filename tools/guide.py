#!/usr/bin/env python3
"""Read only the rules and checks for a task, or find concepts by their index entries.

  tools/guide.py code engine maps
  tools/guide.py find guardian
"""
from pathlib import Path
import re
import sys

DOCS = Path(__file__).resolve().parents[1] / 'docs'


def topics():
    text = (DOCS / 'project' / 'agent-guide.md').read_text(encoding='utf-8')
    parts = re.split(r'^## ([a-z0-9-]+)$', text, flags=re.M)[1:]
    sections = dict(zip(parts[::2], map(str.strip, parts[1::2])))
    rows = {}
    for line in sections.pop('checks').splitlines():
        if line.startswith('| `'):
            key, change, checks = line[3:].rstrip('| ').split('|', 2)
            rows[key.rstrip('` ')] = change.strip() + '\n' + checks.strip()
    return sections, rows


def find(terms):
    """Match all words in a single index entry. Return titles and paths only."""
    matches = []
    for path in sorted(DOCS.rglob('index.md')):
        for line in path.read_text(encoding='utf-8').splitlines():
            entry = re.match(r'^\* \[(.+?)\]\(([^)]+\.md)\)', line)
            if entry:
                title, filename = entry.groups()
                name = (path.parent / filename).relative_to(DOCS.parent)
                if all(t.casefold() in f'{name} {line}'.casefold() for t in terms):
                    matches.append(f'{name}  {title}')
    return matches


def main(args):
    if args and args[0] == 'find' and args[1:]:
        hits = find(args[1:])
        if not hits:
            sys.exit('no matching index entry')
        print(*hits[:12], sep='\n')
        if len(hits) > 12:
            print(f'{len(hits) - 12} more, add a search word')
        return
    sections, rows = topics()
    all_topics = {**sections, **rows}
    if not args or args == ['--help'] or any(k not in all_topics for k in args):
        print('Rules:', *sections)
        print('Checks:', *rows)
        print('Search: tools/guide.py find WORD ...')
        if args and args != ['--help']:
            sys.exit('unknown key: ' + ', '.join(k for k in args if k not in all_topics))
        return
    for key in dict.fromkeys(args):
        print('##', key)
        print(all_topics[key])


if __name__ == '__main__':
    main(sys.argv[1:])
