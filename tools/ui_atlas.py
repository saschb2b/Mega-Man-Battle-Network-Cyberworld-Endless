#!/usr/bin/env python3
"""Build a local, offline UI Atlas from the PET design system and real frames."""
import argparse
import base64
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

import cw
import cw_pictures as pics
import in_docker
import scenarios
import ui_capture
import ui_design
import ui_stories

OUT = Path(cw.ROOT) / '.build' / 'ui-atlas'


def render(data):
    # No fetch or web server. Treat source text (including a ref supplied
    # on the command line) as data, even when it contains a closing tag.
    template = Path(__file__).with_suffix('.html').read_text(encoding='utf-8')
    payload = json.dumps(data, separators=(',', ':')).replace('<', r'\u003c')
    return template.replace('/* ATLAS_DATA */', payload)


def write(out, data):
    out.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=out.parent) as tmp:
        stage = Path(tmp)
        ui_design.export(stage, data)
        page = stage / 'index.html'
        page.write_text(render(data), encoding='utf-8')
        out.mkdir(exist_ok=True)
        for file in stage.rglob('*.md'):
            target = out / file.relative_to(stage)
            target.parent.mkdir(exist_ok=True)
            file.replace(target)
        page.replace(out / page.name)


def changed(sample):
    return sample['oldTimes'] is not None and (sample['times'] != sample['oldTimes'] or
        any(any(v['differences']) for v in sample['views'].values()))


def generate(data, stories, args):
    reply = cw.Reply()
    if not cw.ready(reply):
        raise SystemExit(reply.text)
    if in_docker.wanted():
        if args.ref:
            raise SystemExit('--ref needs a native host build, as in tools/cw.py')
        return in_docker.run(__file__, sys.argv[1:])
    if pics.Image is None:
        raise SystemExit('UI Atlas requires Pillow. Install it with python3 -m pip install Pillow.')
    missing = {'bn6', 'bn5', 'bn4'} - scenarios.have_roms().keys()
    if missing:
        raise SystemExit('Missing game data in CYBERWORLD_ROM_DIR: ' + ', '.join(sorted(missing)))
    scenarios.guard()
    OUT.parent.mkdir(exist_ok=True)
    ref, sha = cw.ref_binary(args.ref) if args.ref else (None, None)
    rev = ''
    if shutil.which('git'):
        rev = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], cwd=cw.ROOT, capture_output=True, text=True).stdout
    data.update(ref=sha, build=rev.strip() or 'local', stories={})
    errors = changes = 0
    for i, story in enumerate(stories, 1):
        try:
            sample = ui_capture.capture(story, cw.BIN, ref, args.native)
        except (ValueError, KeyError, OSError, SystemExit) as exc:
            print(f'FAIL {story.key}: {exc}', flush=True)
            errors += 1
            continue
        data['stories'][story.key] = sample
        status = 'captured'
        if ref:
            if changed(sample):
                changes += 1
                status = ', '.join(f"{mode} {sum(v['differences'])} changed pixels" for mode, v in sample['views'].items())
                if sample['times'] != sample['oldTimes']:
                    status += ' · timing changed'
            else:
                status = 'identical'
        print(f'{i}/{len(stories)} {story.key} · {status}', flush=True)
    if errors:
        raise SystemExit(f'{errors} stories failed. The previous atlas was left in place.')
    if args.site_frames:
        # Keep candidates out of the public tree until someone checks them.
        stage = OUT.parent / 'ui-frames'
        stage.mkdir(exist_ok=True)
        for key, sample in data['stories'].items():
            frames = next(iter(sample['views'].values()))['frames']
            shot = frames[len(frames) // 2]
            (stage / f'ui-{key}.png').write_bytes(base64.b64decode(shot.split(',', 1)[1]))
        print(f'{len(stories)} whole frames for review in {stage}')
        return 0
    write(OUT, data)
    print(f'{OUT / "index.html"} · {len(stories)} stories' + (f', {changes} changed vs {sha}' if ref else ''))
    return int(bool(changes and args.fail_on_diff))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('names', metavar='NAME', nargs='*', help='story, concept or C helper (default all)')
    parser.add_argument('--check', action='store_true', help='validate the design system without ROMs')
    parser.add_argument('--list', action='store_true', help='list examples and helpers without ROMs')
    parser.add_argument('--site-frames', action='store_true', help='stage whole native examples for review in .build/ui-frames')
    parser.add_argument('--native', action='store_true', help='skip 720x480 display replays')
    parser.add_argument('--ref', help='repeat against a Git commit')
    parser.add_argument('--fail-on-diff', action='store_true', help='fail on pixel or timing changes with --ref')
    args = parser.parse_args()
    if args.site_frames and args.ref:
        parser.error('--site-frames cannot be used with --ref')
    if args.fail_on_diff and not args.ref:
        parser.error('--fail-on-diff needs --ref')
    try:
        stories = ui_stories.stories()
        data = ui_design.design(stories)
        stories = ui_design.select(data, stories, args.names)
        if args.site_frames:
            args.native = True
            keys = {k for k, frame in ui_design.public_frames(data['pages']).items() if not frame['paired']}
            stories = [s for s in stories if s.key in keys]
            if not stories:
                parser.error('no public examples selected')
    except (ValueError, KeyError) as e:
        parser.error(str(e))
    if args.list:
        for page in data['parts'] + data['pages']:
            keys = [s.key for s in stories if s.key in page['stories']]
            if keys:
                print(f"{page['group']} / {page['id']} · {', '.join(keys)}\n  {' '.join(page['symbols'])}")
    if args.check or args.list:
        print(f"{len(data['parts'])} parts, {len(data['pages'])} topics, {len(data['symbols'])} helpers, {len(stories)} stories selected")
        return 0
    return generate(data, stories, args)


if __name__ == '__main__':
    sys.exit(main())
