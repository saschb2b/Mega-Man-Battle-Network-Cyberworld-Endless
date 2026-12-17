#!/usr/bin/env python3
"""The project's MCP server for agents (docs/devtools/agents-tools.md):
tools/cw.py's shot, play and build as tools, each answering in one call
with a few lines of text and the picture inline. It keeps no state of its
own (the games are tools/play.py's folders in .build/play, the other
commits' builds in .build/cw/ref), so it can restart at any time. Python's
standard library and Pillow only: MCP's stdio transport is JSON-RPC 2.0,
a message a line.

Registered in the repository's .mcp.json as "cyberworld"; to try it by
hand, `python3 tools/cw_mcp.py` and a line such as
{"jsonrpc":"2.0","id":1,"method":"tools/list"}.
"""
import base64
import contextlib
import json
import os
import sys
import traceback

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cw  # noqa: E402
import cw_pictures as pics  # noqa: E402
import cw_routes  # noqa: E402

INSTRUCTIONS = (
    'Headless Cyberworld. Start with [VAR=value] [route] [game flags], e.g. "layer --seed 3". Routes: '
    + ', '.join(cw_routes.ROUTES) + '. Input at 60 fps: press A [frames] (6 then release 6), hold UP+RIGHT 30, '
    'wait 60, mash A 80, shot, second or play.py dev steps. Conditions test a state line: '
    'key OP value (= != > >= < <= ~ contains !~ lacks), | means OR. See docs/devtools/agents-tools.md.')


def string(help_text):
    return {'type': 'string', 'description': help_text}


COMMON = {
    'start': string('Route or options, e.g. jukebox --seed 4'),
    'do': string('play.py input, e.g. press A; wait 60'),
    'until': string('Advance in 60-frame batches, e.g. layer>=2'),
    'expect': string('Fail unless true at end, e.g. screen=map'),
    'strict': {'type': 'boolean', 'description': 'Fail missed until or route'},
    'limit': {'type': 'integer', 'default': cw.LIMIT},
    'every': {'type': 'integer', 'description': 'Sheet every N frames, max 24'},
    'picture': {'type': 'boolean', 'description': 'False for state only', 'default': True},
    'scale': {'type': 'integer', 'minimum': 1, 'maximum': 4, 'description': 'Default 2, sheets 1'},
    'full': {'type': 'boolean', 'description': 'Whole canvas'},
}
TOOLS = [
    {'name': 'shot',
     'description': 'Fresh game from title or start (seed 1). Rebuild if stale. Return state and picture.',
     'inputSchema': {'type': 'object', 'properties': {
         **COMMON,
         'state': string('full (default), none or keys like hp,layer'),
         'ref': string('Compare pixels and state with this git ref'),
     }}},
    {'name': 'play',
     'description': 'Keep game between calls. start restarts it. Return changes and picture. do "stop" ends it.',
     'inputSchema': {'type': 'object', 'required': ['name'], 'properties': {
         'name': {'type': 'string'},
         'fresh': {'type': 'boolean', 'description': 'Reset profile first'},
         **COMMON,
         'state': string('changes (default), full, none or keys like hp,layer'),
     }}},
    {'name': 'build',
     'description': 'Quiet build.py with diagnostics.',
     'inputSchema': {'type': 'object', 'properties': {
         'what': {'type': 'string', 'enum': ['host', 'linux', 'test', 'lint'], 'default': 'host'},
     }}},
]


def call(name, args):
    """A tool's reply (cw.Reply) for its arguments."""
    pick = {k: args[k] for k in ('do', 'until', 'limit', 'every', 'picture', 'scale', 'full', 'state', 'expect', 'strict') if k in args}
    if name == 'shot':
        return cw.shot(args.get('start') or 'title', ref=args.get('ref'), **pick)
    if name == 'play':
        return cw.play_game(args['name'], start=args.get('start'), fresh=bool(args.get('fresh')), **pick)
    if name == 'build':
        return cw.build(args.get('what') or 'host')
    return cw.Reply(f'no tool {name}', error=True)


def content(reply):
    out = [{'type': 'text', 'text': reply.text or 'ok'}]
    for im in reply.images:
        out.append({'type': 'image', 'data': base64.b64encode(pics.png(im)).decode(), 'mimeType': 'image/png'})
    return {'content': out, 'isError': bool(reply.error)}


def answer(msg):
    """The response to one message, None for a notification."""
    method, mid, params = msg.get('method'), msg.get('id'), msg.get('params') or {}
    if mid is None:
        return None
    if method == 'initialize':
        result = {'protocolVersion': params.get('protocolVersion', '2025-06-18'), 'capabilities': {'tools': {}},
                  'serverInfo': {'name': 'cyberworld', 'version': '1'}, 'instructions': INSTRUCTIONS}
    elif method == 'tools/list':
        result = {'tools': TOOLS}
    elif method == 'tools/call':
        try:
            # (stdout is the protocol's: anything printed goes to stderr)
            with contextlib.redirect_stdout(sys.stderr):
                result = content(call(params.get('name'), params.get('arguments') or {}))
        except Exception:
            result = {'content': [{'type': 'text', 'text': traceback.format_exc(limit=4)}], 'isError': True}
    elif method == 'ping':
        result = {}
    else:
        return {'jsonrpc': '2.0', 'id': mid, 'error': {'code': -32601, 'message': f'no method {method}'}}
    return {'jsonrpc': '2.0', 'id': mid, 'result': result}


def main():
    os.chdir(cw.ROOT)
    for line in sys.stdin:
        if not line.strip():
            continue
        try:
            msg = json.loads(line)
        except ValueError:
            continue
        reply = answer(msg)
        if reply is not None:
            sys.stdout.write(json.dumps(reply) + '\n')
            sys.stdout.flush()


if __name__ == '__main__':
    main()
