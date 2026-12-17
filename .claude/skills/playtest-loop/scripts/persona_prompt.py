#!/usr/bin/env python3
"""persona_prompt.py N LAST NOTES GOALS [NAME] [--running]: the persona's prompt for session N.
--recent prints the latest entry and the two prior session headings.

persona.md below its line, with {{ORDINAL}}, {{N}} and {{N-1}} filled in and
the three {{...}} blocks (the last session, the patch notes, the goals) taken
from the files LAST, NOTES and GOALS. Prints the prompt; fails where a
placeholder is left. NAME (kai2, kai3, ...) runs another instance beside
kai: its play.py session and its folder in .build/play/ are NAME's.
--running: the developers started NAME's game already (a fresh profile,
or a test start with `-- --scene emu --run-depth D`): the prompt says
never to pass `start` or `fresh`, but to stop and start the game itself
for a quit-and-CONTINUE test (session 76's kai7 skipped those, told
never to start it).
"""
import os
import re
import sys


def ordinal(n):
    suffix = 'th' if 10 <= n % 100 <= 20 else {1: 'st', 2: 'nd', 3: 'rd'}.get(n % 10, 'th')
    return f'{n}{suffix}'


def recent(here):
    """Three scores for the trend, then the latest session in full."""
    with open(os.path.join(here, '..', 'lessons.md'), encoding='utf-8') as f:
        sessions = re.split(r'(?=^## Session [0-9])', f.read(), flags=re.M)[1:]
    for session in sessions[-3:-1]:
        print(session.splitlines()[0])
    if sessions:
        print(sessions[-1].strip())


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    if sys.argv[1:] == ['--recent']:
        return recent(here)
    args = [a for a in sys.argv[1:] if a != '--running']
    running = len(args) != len(sys.argv) - 1
    if len(args) not in (4, 5):
        sys.exit(__doc__.strip().splitlines()[0])
    n = int(args[0])
    last, notes, goals = (open(p).read().strip() for p in args[1:4])
    name = args[4] if len(args) == 5 else 'kai'
    if not re.fullmatch(r'kai\d*', name):
        sys.exit('NAME is kai, kai2, kai3, ...')
    with open(os.path.join(here, '..', 'persona.md'), encoding='utf-8') as f:
        body = f.read().split('\n---\n', 1)[1]
    start = ('Your game is already running. Never restart it on the first call. Inspect it without input.'
             if running else
             'Read the latest entry in `.build/play/{{NAME}}/diary.md` and `notes-s{{N-1}}.md` there. '
             'Your first call without input starts the title with your existing profile.')
    body = body.replace('{{START}}', start).replace('{{NAME}}', name)
    body = body.replace('{{ORDINAL}}', ordinal(n)).replace('{{N-1}}', str(n - 1)).replace('{{N}}', str(n))
    for key, text in (('LAST SESSION', last), ('PATCH NOTES', notes), ('GOALS', goals)):
        body, k = re.subn(r'\{\{' + key + r':[^}]*\}\}', lambda _m, t=text: t, body)
        if k != 1:
            sys.exit(f'persona.md has {k} {{{{{key}: ...}}}} blocks, not one')
    left = re.findall(r'\{\{[^}]*\}\}', body)
    if left:
        sys.exit(f'left unfilled: {left}')
    print(body.strip())


if __name__ == '__main__':
    main()
