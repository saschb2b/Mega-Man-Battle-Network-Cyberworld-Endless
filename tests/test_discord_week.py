#!/usr/bin/env python3
"""tools/discord_week.py's post, without Discord or a server: the week's
words with three entries on last week's Board, two, one and none (an open
board to take each time, never a word on how few dived), the role
pinged only where it is given, a server's answer held to what /week says
(nothing else reaches the post), and a server that does not answer posting
nothing, and a week posted remembered so it is not sent twice. No network
but this machine's own: a stand-in for the server and for Discord."""
import copy
import http.server
import json
import os
import subprocess
import sys
import tempfile
import threading
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import discord_week as dw  # noqa: E402

failed = 0


def expect(ok, what):
    global failed
    if not ok:
        failed += 1
        print('FAIL:', what)


def refused(answer, now=None):
    try:
        dw.checked(answer, now)
    except dw.NoWeek:
        return True
    return False


MONDAY = 1796601600     # Monday 7 December 2026, 00:00 UTC
FULL = {'week': 2970, 'starts': MONDAY, 'ends': MONDAY + dw.WEEK, 'dives': 0, 'last_week': 2969, 'last_dives': 5,
        'last': [{'name': 'Gamma', 'layer': 10, 'won': True, 'minutes': 55},
                 {'name': 'Mega_Fan-2', 'layer': 10, 'won': True, 'minutes': 70},
                 {'name': 'Delta', 'layer': 5, 'won': False, 'minutes': 31}]}


def answer(count, dived=None):
    a = copy.deepcopy(FULL)
    a['last'] = a['last'][:count]
    a['last_dives'] = count if dived is None else dived
    return a


# (three on last week's Board: the week's dates, its end as Discord's own time, the three in order, how many dived)
text = dw.post(dw.checked(FULL, now=MONDAY + 1200))['content']
expect(text.startswith('the net shifted -> this week\'s deepnet is open (dec 7-dec 13 utc)'), 'the week and its dates first')
expect(f'<t:{MONDAY + dw.WEEK}:R>' in text, 'the week\'s end as a time Discord shows')
expect('last week\'s top three, as reported:\n1. Gamma -> layer 10, cleared in 55 min\n'
       '2. Mega\\_Fan\\-2 -> layer 10, cleared in 70 min\n3. Delta -> layer 5, 31 min\n5 navis dived\n'
       'the board is open -> nobody has posted yet, first dive leads' in text,
       'the three as the Board orders them, a name\'s underscore no emphasis')
expect('gate in lan\'s hp' in text and 'same layers' in text and 'thread' in text, 'the way there, the shared layers, the thread')
plain = text.replace(f'<t:{MONDAY + dw.WEEK}:R>', '')
for name in ('Gamma', 'Mega\\_Fan\\-2', 'Delta'):
    plain = plain.replace(name, '')
expect(plain == plain.lower(), 'lowercase but for the names')
expect(not any(word in text for word in ('prize', 'reward', 'winner', 'wins')), 'nothing promised for a rank')

# (two, one and nobody: the mark to beat where there is one, the open board every time, no word on how few)
OPEN = 'the board is open -> nobody has posted yet, first dive leads'
two = dw.post(dw.checked(answer(2)))['content']
expect('last week\'s top two, as reported:\n1. Gamma' in two and 'navis dived' not in two, 'two, no count after them')
one = dw.post(dw.checked(answer(1)))['content']
expect('last week\'s best, as reported:\nGamma -> layer 10, cleared in 55 min\n' + OPEN in one and '1. ' not in one, 'one')
none = dw.post(dw.checked(answer(0)))['content']
expect('\n\n' + OPEN + '\n\n' in none and 'last week' not in none and 'as reported' not in none, 'nobody: the open board alone')
for text in (two, one, none):
    expect(OPEN in text and not any(word in text for word in ('only', 'just one', 'nobody dived', 'empty', 'sorry')),
           'an invitation, never an apology')
# (a post made later in the week, by hand: who is on the Board already)
late = dw.post(dw.checked(dict(answer(1), dives=4)))['content']
expect('4 on the board already -> go deeper' in late and OPEN not in late, 'dives on this week\'s Board named')
for count in range(4):
    expect(len(dw.post(dw.checked(answer(count)), role='4' * 19)['content']) <= dw.CONTENT, f'{count}: fits Discord')

# (the role: pinged where given, never everyone)
m = dw.post(dw.checked(FULL), role='1572980251020099784')
expect(m['content'].startswith('<@&1572980251020099784> the net shifted')
       and m['allowed_mentions'] == {'parse': [], 'roles': ['1572980251020099784']}, 'the role pinged')
m = dw.post(dw.checked(FULL))
expect('<@' not in m['content'] and m['allowed_mentions'] == {'parse': [], 'roles': []}, 'no role, no ping')
expect(set(m) == {'username', 'avatar_url', 'content', 'allowed_mentions'}, 'text alone: no embed, no picture')

# (the server's answer held to a week's: what is not one posts nothing)
expect(not refused(FULL, MONDAY) and not refused(FULL, MONDAY + dw.WEEK - 1), 'the week it is')
expect(refused(FULL, MONDAY - 1) and refused(FULL, MONDAY + dw.WEEK), 'another week than now')
for what, change in (('no object', lambda a: []),
                     ('a field missing', lambda a: {k: v for k, v in a.items() if k != 'ends'}),
                     ('a week of eight days', lambda a: dict(a, ends=a['ends'] + 86400)),
                     ('more entries than the Board\'s three', lambda a: dict(a, last=a['last'] + a['last'][:1])),
                     ('more entries than dives', lambda a: dict(a, last_dives=2)),
                     ('a name the Board cannot show', lambda a: dict(a, last=[dict(a['last'][0], name='@everyone')])),
                     ('a name with a link', lambda a: dict(a, last=[dict(a['last'][0], name='discord.gg/x')])),
                     ('a name too long', lambda a: dict(a, last=[dict(a['last'][0], name='A' * 17)])),
                     ('layer 11', lambda a: dict(a, last=[dict(a['last'][0], layer=11)])),
                     ('a win short of the last layer', lambda a: dict(a, last=[dict(a['last'][2], won=True)])),
                     ('minutes as words', lambda a: dict(a, last=[dict(a['last'][0], minutes='55')])),
                     ('an entry that is no object', lambda a: dict(a, last=['Gamma']))):
    expect(refused(change(copy.deepcopy(FULL))), f'refused: {what}')

# (a server that does not answer: tried again, then no week; one that answers at the second try is read)
calls = []


def down(req, timeout):
    calls.append(req.full_url)
    raise OSError('connection refused')


try:
    dw.read('http://127.0.0.1:9/week', tries=3, opener=down, sleep=lambda s: None)
    expect(False, 'a server that is down is no week')
except dw.NoWeek:
    expect(len(calls) == 3, 'tried three times')


class Answer:
    def __init__(self, body):
        self.body = body

    def __enter__(self):
        return self

    def __exit__(self, *a):
        return False

    def read(self):
        return self.body


def second(req, timeout):
    calls.append(req.full_url)
    if len(calls) < 5:
        raise OSError('restarting')
    return Answer(json.dumps(FULL).encode())


expect(dw.read('http://127.0.0.1:9/week', opener=second, sleep=lambda s: None) == FULL, 'read at the second try')
try:
    dw.read('http://127.0.0.1:9/week', tries=1, opener=lambda req, timeout: Answer(b'<html>502</html>'))
    expect(False, 'a page that is no JSON is no week')
except dw.NoWeek:
    pass

# (the command: without the webhook nothing is read or sent and the run is green; a server that is down fails a
# dry run with one line; --from is a dry run's alone)
tool = os.path.join(ROOT, 'tools', 'discord_week.py')
env = {k: v for k, v in os.environ.items() if not k.startswith(('DISCORD_WEEK_', 'CYBERWORLD_WEEK_'))}
run = subprocess.run([sys.executable, tool, '--url', 'http://127.0.0.1:9/week'], env=env, capture_output=True, text=True)
expect(run.returncode == 0 and 'nothing read and nothing sent' in run.stdout, 'no webhook: nothing sent, no failure')
sample = os.path.join(ROOT, 'tests', 'discord_week', 'three.json')
run = subprocess.run([sys.executable, tool, '--dry-run', '--from', sample], env=env, capture_output=True, text=True)
expect(run.returncode == 0 and json.loads(run.stdout)['content'].startswith('the net shifted'), 'a dry run from a file')
run = subprocess.run([sys.executable, tool, '--from', sample], env=dict(env, DISCORD_WEEK_WEBHOOK='http://127.0.0.1:9/'),
                     capture_output=True, text=True)
expect(run.returncode != 0 and 'dry run' in run.stderr, '--from never sends')

# (a week is posted once: the file remembers it, another week's or a broken file's is no record)
with tempfile.TemporaryDirectory() as folder:
    kept = os.path.join(folder, 'sub', 'posted.json')
    expect(dw.posted(kept, 2970) is None, 'no file: not posted')
    dw.remember(kept, 2970, '123')
    expect(dw.posted(kept, 2970) == '123' and dw.posted(kept, 2971) is None, 'this week remembered, the next not')
    with open(kept, 'w') as f:
        f.write('[1, 2')
    expect(dw.posted(kept, 2970) is None, 'a broken file is no record')

    # (the command against stand-ins: sent once, a second run sends nothing, --again sends, a refusal remembers nothing)
    start = int(time.time()) // dw.WEEK * dw.WEEK - 3 * 86400      # (a Monday 00:00 UTC, this week's or the one before)
    start += dw.WEEK if start + dw.WEEK <= time.time() else 0
    now = dict(FULL, starts=start, ends=start + dw.WEEK)
    sent, refuse = [], []

    class Stand(http.server.BaseHTTPRequestHandler):
        def do_GET(self):
            self.answer(200, now)

        def do_POST(self):
            body = json.loads(self.rfile.read(int(self.headers['Content-Length'])))
            if refuse:
                self.answer(404, {'message': 'Unknown Webhook'})
                return
            sent.append(body)
            self.answer(200, {'id': str(900 + len(sent)), 'channel_id': '7'})

        def answer(self, code, value):
            body = json.dumps(value).encode()
            self.send_response(code)
            self.send_header('Content-Type', 'application/json')
            self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def log_message(self, *a):
            pass

    stand = http.server.HTTPServer(('127.0.0.1', 0), Stand)
    threading.Thread(target=stand.serve_forever, daemon=True).start()
    base = f'http://127.0.0.1:{stand.server_port}'
    kept = os.path.join(folder, 'posted.json')
    live = dict(env, DISCORD_WEEK_WEBHOOK=base + '/hook')

    def go(*more):
        return subprocess.run([sys.executable, tool, '--url', base + '/week', '--posted', kept, *more], env=live,
                              capture_output=True, text=True)

    refuse.append(True)
    run = go()
    expect(run.returncode != 0 and 'Discord answered 404' in run.stderr and not os.path.exists(kept),
           'a post Discord refused is not remembered')
    refuse.clear()
    run = go()
    expect(run.returncode == 0 and len(sent) == 1 and 'posted, message 901' in run.stdout, 'the week sent')
    expect(dw.posted(kept, 2970) == '901', 'and remembered')
    run = go()
    expect(run.returncode == 0 and len(sent) == 1 and 'posted already (message 901)' in run.stdout, 'not sent twice')
    run = go('--again')
    expect(run.returncode == 0 and len(sent) == 2 and dw.posted(kept, 2970) == '902', '--again sends it once more')
    now['week'] = 2971
    run = go()
    expect(run.returncode == 0 and len(sent) == 3 and dw.posted(kept, 2971) == '903', 'the next week is sent')
    run = go('--dry-run')
    expect(run.returncode == 0 and len(sent) == 3 and '"content"' in run.stdout, 'a dry run prints, whatever was posted')
    stand.shutdown()

print(f'discord_week: {failed} failed')
sys.exit(1 if failed else 0)
