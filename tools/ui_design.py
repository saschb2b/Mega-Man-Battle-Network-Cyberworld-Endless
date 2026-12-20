"""Read the PET design system from its OKF concepts and C headers. The
local ODSF projection and the story viewer share this same small index."""
import json
from pathlib import Path
import re

import layers

ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / 'docs' / 'design'
HEADER = ROOT / 'src' / 'gfx' / 'pet_look.h'
PROMPTS = ROOT / 'src' / 'core' / 'controls_prompt.h'
GROUPS = ('Foundations', 'Components', 'Patterns', 'Motion', 'Screens')
LINK = re.compile(r'\[([^\]]+)\]\(([\w-]+)\.md\)')


def tokens(source):
    """Literal colour roles and metrics. Keep frame counts out of spacing."""
    out = {'colors': {}, 'spacing': {}, 'motion': {}}
    for key, value in re.findall(r'^#define (LOOK_\w+)\s+([^/\n]+)', source, re.M):
        color = re.fullmatch(r'rgba\((\d+), *(\d+), *(\d+), *255\)', value.strip())
        if color:
            out['colors'][key] = '#%02x%02x%02x' % tuple(map(int, color.groups()))
        elif value.strip().isdigit():
            out['motion' if key == 'LOOK_FADE_IN' else 'spacing'][key] = int(value)
        else:
            raise ValueError(f'unknown PET token {key}: {value}')
    return out


def concept(path):
    # The fields the viewers need have one-line scalars or JSON flow
    # lists. Leave provenance, tags and other OKF fields intact on export.
    text = path.read_text(encoding='utf-8')
    _, head, body = text.split('---\n', 2)
    raw = dict(line.split(': ', 1) for line in head.splitlines() if ': ' in line and not line.startswith(' '))
    page = dict(id=path.stem, type=raw['type'], group=raw['group'])
    for k in ('title', 'description', 'symbols', 'stories', 'site', 'ja'):
        page[k] = json.loads(raw[k])
    page['related'] = [key for label, key in LINK.findall(body)]
    page['sections'] = []
    for section in re.split(r'^##? ', body, flags=re.M)[1:]:
        title, _, words = section.partition('\n')
        if title != 'Related':
            page['sections'].append([title, ' '.join(words.split())])
    if not page['related'] or not page['stories'] or page['group'] not in GROUPS:
        raise ValueError(f'{path}: need a group, related concept and story')
    for section in ('Structure', 'Behaviour', 'Review'):
        if not dict(page['sections']).get(section):
            raise ValueError(f'{path}: missing {section}')
    if page['site']['story'] not in page['stories'] or len(page['ja']) != 3 or not all(page['ja']):
        raise ValueError(f'{path}: need a listed site story and Japanese title, description and structure')
    clip = page['site'].get('clip')
    if clip and not re.fullmatch('[a-z0-9-]+', clip):
        raise ValueError(f'{path}: invalid clip name')
    return page


def references(pages):
    """Index real definitions and callers, including uses in other features."""
    wanted = {name for page in pages for name in page['symbols']}
    public = {name for header in (HEADER, PROMPTS) for name in layers.declared(header.read_text())
              if name.startswith(('look_', 'control_'))}
    if public - wanted:
        raise ValueError('uncatalogued PET helpers: ' + ', '.join(sorted(public - wanted)))
    names = '|'.join(map(re.escape, sorted(wanted)))
    calls = re.compile(r'\b(' + names + r')\s*\(')
    defs = re.compile(r'^(?:static )?(?:inline )?\w+ (' + names + r')\([^;{}]*\)\s*\{', re.M)
    refs = {name: dict(uses=[]) for name in wanted}
    for path in sorted((ROOT / 'src').rglob('*')):
        if path.suffix not in ('.h', '.c'):
            continue
        text = path.read_text(encoding='utf-8')
        if not calls.search(text):
            continue
        code = layers.strip(text)
        filename = path.relative_to(ROOT).as_posix()
        for name in defs.findall(code):
            refs[name]['file'] = filename
        if path.suffix == '.c':
            for name in sorted(set(calls.findall(defs.sub(' {', code)))):
                refs[name]['uses'].append(filename)
    missing = [name for name, ref in refs.items() if 'file' not in ref]
    if missing:
        raise ValueError('missing PET definitions: ' + ', '.join(sorted(missing)))
    return refs


def validate(pages, stories):
    import cw
    import play
    import scenarios
    ids = {p['id'] for p in pages}
    keys = {s.key for s in stories}
    if len(keys) != len(stories):
        raise ValueError('duplicate story id')
    if {p['group'] for p in pages} != set(GROUPS):
        raise ValueError('incomplete design groups')
    for page in pages:
        for field, pool in [('related', ids), ('stories', keys)]:
            if set(page[field]) - pool:
                raise ValueError(f"{page['id']}: unknown {field} {sorted(set(page[field]) - pool)}")
    orphans = keys - {key for page in pages for key in page['stories']}
    if orphans:
        raise ValueError('stories missing from design system: ' + ', '.join(sorted(orphans)))
    for s in stories:
        if not re.fullmatch('[a-z][a-z0-9-]*', s.key) or not 1 <= s.frames <= 16 or s.stride < 1 or (s.second and s.frames != 1):
            raise ValueError(f'{s.key}: invalid id or sample range')
        steps = s.setup() + [('expect', s.expect)]
        for step in steps:
            if not step or step[0] not in ('do', 'expect', 'repeat', 'until', 'keep', 'same'):
                raise ValueError(f'{s.key}: unsupported step {step!r}')
        # Share the scenario runner's argument, input and state checks.
        errors = scenarios.problems(s.key, dict(start=s.start, steps=steps, guards=s.label, needs=()))
        if errors:
            raise ValueError('\n'.join(errors))
        route, _, _, _ = cw.parse_start(s.start)
        play.steps(route)


def catalog():
    index = (DOCS / 'index.md').read_text(encoding='utf-8')
    order = [key for _, key in LINK.findall(index)]
    if sorted(order) != sorted(p.stem for p in DOCS.glob('*.md') if p.stem != 'index'):
        raise ValueError('list each design concept once in docs/design/index.md')
    pages = [concept(DOCS / (key + '.md')) for key in order]
    public = {p['site']['story'] for p in pages}
    labels = [p['site']['story'] for p in pages if 'label' in p['site']]
    if sorted(public) != sorted(labels) or any(len(p['site'].get('label', ['', ''])) != 2 for p in pages):
        raise ValueError('each public story needs one English and Japanese label')
    return dict(pages=pages, tokens=tokens(HEADER.read_text()), groups=GROUPS)


def design(stories):
    data = catalog()
    validate(data['pages'], stories)
    data['symbols'] = references(data['pages'])
    return data


def select(data, stories, names):
    """By story, concept or helper. Include stories of its direct drawing clients."""
    chosen = set()
    for name in names:
        if name in data['symbols']:
            uses = data['symbols'][name]['uses']
            pages = [p for p in data['pages'] if name in p['symbols'] or any(
                data['symbols'][fn]['file'] in uses for fn in p['symbols'])]
        else:
            pages = [p for p in data['pages'] if p['id'] == name]
        found = {key for p in pages for key in p['stories']} | {s.key for s in stories if s.key == name}
        if not found:
            raise ValueError(f'no story, concept or helper named {name!r} (see --list)')
        chosen.update(found)
    return [s for s in stories if not names or s.key in chosen]


def export(out, data):
    """Project just the design subtree as a standalone ODSF bundle. The
    repository's parent OKF index and its unrelated topics stay as they are."""
    index = (DOCS / 'index.md').read_text(encoding='utf-8')
    (out / 'index.md').write_text('---\nokf_version: "0.2"\nodsf_version: "0.2"\n---\n\n' + index, encoding='utf-8')
    for page in data['pages']:
        key = page['id']
        source = (DOCS / (key + '.md')).read_text(encoding='utf-8')
        fields = ''
        if key == 'palette':
            fields += 'tokens: ' + json.dumps(data['tokens']) + '\n'
        if 'stories' not in data or any(s in data['stories'] for s in page['stories']):
            fields += f'examples: ["index.html#{key}"]\n'
        (out / (key + '.md')).write_text('---\n' + fields + source[4:], encoding='utf-8')
