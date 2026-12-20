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
PART_GROUPS = ('Atoms', 'Components', 'Screen patterns')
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


def translated(values, count=2):
    return isinstance(values, list) and len(values) == count and all(isinstance(v, str) and v.strip() for v in values)


def concept(path, part=False):
    # The fields the viewers need have one-line scalars or JSON flow
    # collections. Leave provenance, tags and other OKF fields intact on export.
    text = path.read_text(encoding='utf-8')
    _, head, body = text.split('---\n', 2)
    raw = dict(line.split(': ', 1) for line in head.splitlines() if ': ' in line and not line.startswith(' '))
    page = dict(id=path.stem, type=raw['type'], group=raw['group'])
    keys = ('contains',) if part else ('stories', 'site', 'ja_rules')
    for k in ('title', 'description', 'symbols', 'roles', 'ja', *keys):
        page[k] = json.loads(raw[k])
    page['related'] = [key for _, key in LINK.findall(body)]
    if part:
        # A separate line for each frame keeps co-authored examples independent.
        page['variants'] = {}
        for line in head.partition('\nvariants:\n')[2].splitlines():
            if not line.startswith('  '):
                break
            story, _, value = line.strip().partition(': ')
            if story in page['variants']:
                raise ValueError(f'{path}: duplicate variant {story}')
            page['variants'][story] = json.loads(value)
        page['compare'] = page['related']
        page['related'] = re.findall(r'\]\(\.\./([\w-]+)\.md\)', body)
    page['sections'] = []
    for section in re.split(r'^## ', body, flags=re.M)[1:]:
        title, _, words = section.partition('\n')
        if title != 'Related':
            page['sections'].append([title, ' '.join(words.split())])
    if not page['related'] or not page['symbols']:
        raise ValueError(f'{path}: need a related concept and helper')
    required = ('Specs', 'Do', 'Don’t', 'Accessibility') if part else ('Usage', 'Structure', 'Avoid', 'Behaviour', 'Accessibility', 'Review')
    for section in required:
        if not dict(page['sections']).get(section):
            raise ValueError(f'{path}: missing {section}')
    if part:
        minimum = 1 if page['group'] == 'Screen patterns' else 2
        if page['group'] not in PART_GROUPS or len(page['variants']) < minimum or not translated(page['ja'], 6):
            raise ValueError(f'{path}: invalid part group, examples or translated rules')
        return page
    if page['group'] not in GROUPS or page['site']['story'] not in page['stories'] or not translated(page['ja'], 3):
        raise ValueError(f'{path}: need a group, listed site story and Japanese title, description and structure')
    for section in required:
        if section != 'Structure' and not page['ja_rules'].get(section, '').strip():
            raise ValueError(f'{path}: missing Japanese {section}')
    page['states'] = json.loads(raw.get('states', '[]'))
    for state in page['states']:
        if len(state) != 2 or not all(translated(pair) for pair in state):
            raise ValueError(f'{path}: need translated states and responses')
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


def concepts(folder, part=False):
    index = (folder / 'index.md').read_text(encoding='utf-8')
    order = [key for _, key in LINK.findall(index)]
    if sorted(order) != sorted(p.stem for p in folder.glob('*.md') if p.stem != 'index'):
        raise ValueError(f'list each design concept once in {folder}/index.md')
    return [concept(folder / (key + '.md'), part) for key in order]


def public_frames(pages):
    frames = {}
    for page in pages:
        site = page['site']
        labels = {site['story']: site['label']} if 'label' in site else {}
        if site['story'] in site.get('also', {}):
            raise ValueError(f"{page['id']}: duplicate public frame")
        labels.update(site.get('also', {}))
        pairs = site.get('pairs', {})
        if set(labels) - set(page['stories']):
            raise ValueError(f"{page['id']}: public story outside guide topic")
        for key, label in [*labels.items(), *pairs.items()]:
            if key in frames or not translated(label) or not re.fullmatch('[a-z0-9-]+', key):
                raise ValueError(f'{key}: need one English and Japanese label per public frame')
            # Paired console screenshots already live in the public collection.
            paired = key in pairs
            frames[key] = dict(label=label, paired=paired, file=key if paired else 'ui-' + key,
                               size=(416, 512) if paired else site.get('size', (240, 160)))
    for page in pages:
        if page['site']['story'] not in frames:
            raise ValueError(f"{page['id']}: missing public frame")
    return frames


def check_parts(pages, parts, roles):
    topics = {p['id']: p for p in pages}
    frames = public_frames(pages)
    ids = {p['id'] for p in parts}
    used = set()
    for part in parts:
        key = part['id']
        if key in topics or len(part['related']) != 1 or part['related'][0] not in topics:
            raise ValueError(f'{key}: need a distinct part id and one guide topic')
        if not part['compare'] or set(part['compare']) - (ids - {key}):
            raise ValueError(f'{key}: expected another part to compare')
        if set(part['contains']) - (ids - {key}) or (part['group'] == 'Atoms' and part['contains']):
            raise ValueError(f'{key}: invalid child part')
        if set(part['symbols']) - set(topics[part['related'][0]]['symbols']):
            raise ValueError(f'{key}: helper outside its guide topic')
        for story, variant in part['variants'].items():
            if story not in frames or len(variant) != 5 or not translated(variant[4]):
                raise ValueError(f'{key}: need a labelled public example for {story}')
            x, y, w, h, _ = variant
            width, height = frames[story]['size']
            if (not all(type(n) is int for n in (x, y, w, h)) or
                    not (0 <= x < x + w <= width and 0 <= y < y + h <= height)):
                raise ValueError(f'{key}: highlight outside {story}')
            used.add(story)
        part['stories'] = [key for key in part['variants'] if not frames[key]['paired']]
        if not part['stories']:
            raise ValueError(f'{key}: needs a reproducible story')
    if set(frames) - used:
        raise ValueError(f'no parts documented for {sorted(set(frames) - used)}')
    children = {p['id']: p['contains'] for p in parts}
    while children:
        leaves = {key for key, items in children.items() if not set(items).intersection(children)}
        if not leaves:
            raise ValueError(f'cyclic component nesting: {sorted(children)}')
        for key in leaves:
            del children[key]
    known = {name for group in roles.values() for name in group}
    for page in pages + parts:
        names = page['roles']
        if len(names) == 1 and names[0] in roles:
            names = page['roles'] = list(roles[names[0]])
        if not names or len(set(names)) != len(names) or set(names) - known:
            raise ValueError(f"{page['id']}: missing, duplicate or unknown token role {names}")


def catalog():
    pages = concepts(DOCS)
    parts = concepts(DOCS / 'parts', part=True)
    roles = tokens(HEADER.read_text())
    check_parts(pages, parts, roles)
    return dict(pages=pages, parts=parts, tokens=roles, groups=GROUPS)


def design(stories):
    data = catalog()
    validate(data['pages'], stories)
    data['symbols'] = references(data['pages'])
    return data


def select(data, stories, names):
    """By story, concept or helper. Include stories of its direct drawing clients."""
    chosen = set()
    concepts = data['pages'] + data['parts']
    for name in names:
        if name in data['symbols']:
            uses = data['symbols'][name]['uses']
            pages = [p for p in concepts if name in p['symbols'] or any(
                data['symbols'][fn]['file'] in uses for fn in p['symbols'])]
        else:
            pages = [p for p in concepts if p['id'] == name]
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
    (out / 'parts').mkdir(exist_ok=True)
    (out / 'parts/index.md').write_bytes((DOCS / 'parts/index.md').read_bytes())
    for page in data['pages'] + data['parts']:
        key = page['id']
        part = 'variants' in page
        path = Path('parts' if part else '.') / (key + '.md')
        source = (DOCS / path).read_text(encoding='utf-8')
        fields = ''
        if key == 'palette':
            fields += 'tokens: ' + json.dumps(data['tokens']) + '\n'
        if 'stories' not in data or any(s in data['stories'] for s in page['stories']):
            prefix = '../' if part else ''
            example = 'components/' + key if part and 'stories' not in data else key
            fields += f'examples: ["{prefix}index.html#{example}"]\n'
        (out / path).write_text('---\n' + fields + source[4:], encoding='utf-8')
