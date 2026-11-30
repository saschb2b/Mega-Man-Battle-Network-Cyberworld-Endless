#!/usr/bin/env python3
"""discord_week.py: the week's DeepNet's post in the Discord server's
#net-square (docs/project/discord.md, The week's DeepNet there), sent
through the channel's webhook every Monday shortly after 00:00 UTC, when
the official server's week turns (.github/workflows/discord-week.yml).

The post is made from the server's GET /week (server/README.md; week.py's
`public`): the new week is open and when it closes, last week's top three
as the mark to beat ("as reported": a depth is a claim, and nothing is
given for one), this week's Board open to take, the way there, and an
invitation to show a dive in the post's thread. One message a week, plain text in the owner's voice, a ping
only for the role members gave themselves.

  DISCORD_WEEK_WEBHOOK  #net-square's webhook's address (a secret: never in
                        the repository); none, and nothing is read or sent
  DISCORD_WEEK_ROLE     the DeepNet pings role's id (a repository
                        variable); none, and the post pings nobody
  CYBERWORLD_WEEK_URL   another server's /week (the official one's else)

  python3 tools/discord_week.py --dry-run               # the post as JSON, from the server's answer
  python3 tools/discord_week.py --dry-run --from FILE   # from a /week answer kept in a file
  python3 tools/discord_week.py                         # sent, where the webhook is set
  python3 tools/discord_week.py --posted FILE           # sent once a week: FILE remembers the week posted
  python3 tools/discord_week.py --posted FILE --again   # sent although FILE says this week was

A week is posted once: with --posted, the week sent is written to FILE,
and a run that finds this week there sends nothing (the workflow keeps
FILE in a cache a week, so a schedule GitHub starts late after a run by
hand posts no second message). --again posts all the same.

Where the server does not answer, or answers what is no week's, nothing is
posted and the run fails: Discord stays quiet, the run's log says why.
"""
import argparse
import json
import os
import re
import sys
import time
import urllib.error
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from release_notes import REPO  # noqa: E402

URL = 'https://cyberworld.saschb2b.com/week'
NAME = 'Cyberworld Endless'
WEEK = 7 * 24 * 3600
TOP = 3                     # last week's entries shown at most (the Board's own three: protocol.json's week_last_top)
LAYERS = 10                 # the short net's layers (protocol.json's week_layers)
BOARD_NAME = re.compile(r'[A-Za-z0-9][A-Za-z0-9 _-]{0,15}')    # a name as HELLO takes it (server's protocol.py)
CONTENT = 2000              # Discord's limit on a message's text
MONTHS = 'jan feb mar apr may jun jul aug sep oct nov dec'.split()
COUNTS = {2: 'two', 3: 'three'}


class NoWeek(Exception):
    """The server's answer is no week's, or there was none."""


def read(url, tries=3, pause=20, opener=urllib.request.urlopen, sleep=time.sleep):
    """GET /week's JSON, tried `tries` times `pause` seconds apart (a
    redeploy takes the server away for a minute)."""
    why = None
    for attempt in range(tries):
        if attempt:
            sleep(pause)
        try:
            req = urllib.request.Request(url, headers={'User-Agent': 'cyberworld-week-post', 'Accept': 'application/json'})
            with opener(req, timeout=20) as r:
                return json.loads(r.read().decode('utf-8'))
        except (OSError, ValueError) as e:      # (URLError and HTTPError are OSErrors; ValueError a body that is no JSON)
            why = e
    raise NoWeek(f'{url} did not answer with a week ({why})')


def checked(answer, now=None):
    """The answer held to what /week says, so nothing else reaches the
    post: whole numbers, a week a week long (the one `now` is in, where
    given), three entries at most, each a name the Board could show."""
    def whole(value, low, high):
        return isinstance(value, int) and not isinstance(value, bool) and low <= value <= high
    try:
        if not isinstance(answer, dict):
            raise NoWeek('not an object')
        week, starts, ends = answer['week'], answer['starts'], answer['ends']
        dives, last_dives, last = answer['dives'], answer['last_dives'], answer['last']
        if not (whole(week, 0, 0xFFFF) and whole(starts, 0, 2 ** 40) and ends == starts + WEEK):
            raise NoWeek('no week of seven days')
        if now is not None and not starts <= now < ends:
            raise NoWeek('not the week it is now')
        if not (whole(dives, 0, 10 ** 6) and whole(last_dives, 0, 10 ** 6) and isinstance(last, list)
                and len(last) <= min(TOP, last_dives)):
            raise NoWeek('its counts do not add up')
        entries = []
        for e in last:
            if not (isinstance(e, dict) and isinstance(e['name'], str) and BOARD_NAME.fullmatch(e['name'])
                    and whole(e['layer'], 1, LAYERS) and isinstance(e['won'], bool) and whole(e['minutes'], 0, 0xFFFF)
                    and (not e['won'] or e['layer'] == LAYERS)):
                raise NoWeek('an entry the Board could not show')
            entries.append(dict(name=e['name'].rstrip(), layer=e['layer'], won=e['won'], minutes=e['minutes']))
    except (KeyError, TypeError) as e:
        raise NoWeek(f'a field missing or of the wrong kind ({e})') from e
    return dict(week=week, starts=starts, ends=ends, dives=dives, last_dives=last_dives, last=entries)


def dates(week):
    """The week's Monday to Sunday in UTC, as the Board says it: "nov 30-dec 6"."""
    first, final = time.gmtime(week['starts']), time.gmtime(week['ends'] - 1)
    return f'{MONTHS[first.tm_mon - 1]} {first.tm_mday}-{MONTHS[final.tm_mon - 1]} {final.tm_mday}'


def shown(name):
    """A Board's name as Discord shows it letter for letter (its underscores no emphasis)"""
    return re.sub(r'([\\_*~`|>#\[\]()-])', r'\\\1', name)


def entry(e):
    took = f'{e["minutes"]} min'
    return f'{shown(e["name"])} -> layer {e["layer"]}, ' + (f'cleared in {took}' if e['won'] else took)


def last_week(week):
    """Last week's Board as the mark to beat: its top three, two or one.
    None where nobody posted: the post then speaks of the open board alone."""
    last, dived = week['last'], week['last_dives']
    if not last:
        return None
    if len(last) == 1:
        return 'last week\'s best, as reported:\n' + entry(last[0])
    lines = [f'last week\'s top {COUNTS[len(last)]}, as reported:']
    lines += [f'{place}. {entry(e)}' for place, e in enumerate(last, 1)]
    if dived > len(last):
        lines.append(f'{dived} navis dived')
    return '\n'.join(lines)


def board(week):
    """This week's Board as an invitation: open to take, or who is on it already"""
    if not week['dives']:
        return 'the board is open -> nobody has posted yet, first dive leads'
    return f'{week["dives"]} on the board already -> go deeper'


def post(week, role=None):
    """The webhook's message: text alone, the role's ping where one is given.
    It is there to push the week's net (the owner, 29 November 2026): an
    invitation whatever last week's Board held, never a word on how few."""
    mark = last_week(week)
    words = [
        f'the net shifted -> this week\'s deepnet is open ({dates(week)} utc)\n'
        f'one net for every navi, as many dives as you like. how deep do you get? it closes <t:{week["ends"]}:R>',
        (mark + '\n' if mark else '') + board(week),
        'how to get there -> the gate in lan\'s hp, then the portal by the board in the square\'s plaza. '
        'the board reads on every game, a dive needs the full netpass (bn6, bn5 and bn4)\n'
        'dived it? start a thread on this post and show the picture',
    ]
    return {
        'username': NAME,
        'avatar_url': f'https://raw.githubusercontent.com/{REPO}/main/linux/icons/256.png',
        'content': (f'<@&{role}> ' if role else '') + '\n\n'.join(words),
        'allowed_mentions': {'parse': [], 'roles': [role] if role else []},
    }


def send(webhook, message):
    """POST to the webhook (wait=true: Discord answers with the message)"""
    url = webhook + ('&' if '?' in webhook else '?') + 'wait=true'
    req = urllib.request.Request(url, data=json.dumps(message).encode(), method='POST', headers={
        'Content-Type': 'application/json', 'User-Agent': 'cyberworld-week-post'})
    with urllib.request.urlopen(req, timeout=60) as r:
        return json.loads(r.read() or b'{}')


def posted(path, week):
    """The message this week was posted as, where `path` remembers it; None
    where it holds another week, nothing, or what is no record."""
    try:
        with open(path, encoding='utf-8') as f:
            kept = json.load(f)
        return str(kept.get('message') or 'unknown') if kept.get('week') == week else None
    except (OSError, ValueError, AttributeError):
        return None


def remember(path, week, message):
    """The week posted and its message's id written to `path`"""
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    with open(path, 'w', encoding='utf-8') as f:
        json.dump({'week': week, 'message': message}, f)
        f.write('\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--dry-run', action='store_true', help='print the message; send nothing')
    ap.add_argument('--url', default=os.environ.get('CYBERWORLD_WEEK_URL', '').strip() or URL, help='the server\'s /week')
    ap.add_argument('--from', dest='file', help='a /week answer kept in a file, in the server\'s place (a dry run only)')
    ap.add_argument('--posted', metavar='FILE', help='where the week posted is remembered: a week found there is not sent again')
    ap.add_argument('--again', action='store_true', help='send although --posted\'s file says this week was')
    a = ap.parse_args()
    if a.file and not a.dry_run:
        sys.exit('week: --from is a dry run\'s; the post is made from the server\'s own answer')
    role = os.environ.get('DISCORD_WEEK_ROLE', '').strip() or None
    if role and not re.fullmatch(r'[0-9]{5,25}', role):
        sys.exit('week: DISCORD_WEEK_ROLE is no role\'s id')
    webhook = os.environ.get('DISCORD_WEEK_WEBHOOK', '').strip()
    if not a.dry_run and not webhook:
        print('week: DISCORD_WEEK_WEBHOOK is not set, nothing read and nothing sent')
        return
    try:
        if a.file:
            with open(a.file, encoding='utf-8') as f:
                week = checked(json.load(f))
        else:
            week = checked(read(a.url), now=time.time())
    except (NoWeek, OSError, ValueError) as e:
        sys.exit(f'week: nothing posted: {e}')
    message = post(week, role)
    if len(message['content']) > CONTENT:
        sys.exit(f'week: the post does not fit Discord: {len(message["content"])} over {CONTENT}')
    if a.dry_run:
        print(json.dumps(message, indent=2, ensure_ascii=False))
        return
    before = posted(a.posted, week['week']) if a.posted else None
    if before and not a.again:
        print(f'week {week["week"]}: posted already (message {before}), nothing sent; --again sends it once more')
        return
    try:
        answer = send(webhook, message)
    except urllib.error.HTTPError as e:
        sys.exit(f'week: Discord answered {e.code}: {e.read().decode(errors="replace")[:300]}')
    except OSError as e:
        sys.exit(f'week: Discord did not answer ({e})')
    if a.posted:
        remember(a.posted, week['week'], answer.get('id'))
    print(f'week {week["week"]}: posted, message {answer.get("id")} in channel {answer.get("channel_id")}')


if __name__ == '__main__':
    main()
