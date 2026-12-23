#!/usr/bin/env python3
"""The agents' tools without the ROM (tools/cw.py, cw_mcp.py, cw_routes.py,
cw_pictures.py): every route's input reads as play.py's commands, a start's
words, a state's changes and an until's tests, the pictures' cut, sheet and
comparison, a build's complaints told from its command lines, and the MCP
server's answers. Standard library and Pillow; build.py test runs it."""
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import cw  # noqa: E402
import cw_mcp  # noqa: E402
import cw_pictures as pics  # noqa: E402
import cw_routes  # noqa: E402
import play  # noqa: E402
import scenarios  # noqa: E402
import scenarios_fuzz as fuzz  # noqa: E402

failed = 0


def check(ok, what):
    global failed
    if not ok:
        failed += 1
        print('FAIL', what)


def routes():
    for name, (start, commands, screen) in cw_routes.ROUTES.items():
        seq = play.steps(commands)
        check(seq and screen and all(isinstance(a, str) for a in start), f'route {name} reads')
        check('--scene' in start, f'route {name} names its scene')
    try:
        cw_routes.route('nowhere')
        check(False, 'an unknown route is refused')
    except SystemExit as e:
        check('jukebox' in str(e.code), 'an unknown route names the routes')


def starts():
    commands, args, env, screen = cw.parse_start('CYBERWORLD_AUTOPILOT=1 layer --seed 3')
    check(env == {'CYBERWORLD_AUTOPILOT': '1'}, 'a start\'s variables')
    check(args[:2] == ['--scene', 'emu'] and args[-2:] == ['--seed', '3'], 'a route\'s options, then the given ones')
    check(screen == 'map' and 'mash A' in commands, 'a route\'s input and screen')
    commands, args, env, screen = cw.parse_start('--scene emu --net-biome 3')
    check(not commands and screen is None and args == ['--scene', 'emu', '--net-biome', '3'], 'options alone')
    seed, rest = cw.take_seed(['--scene', 'town', '--seed', '2', '--seed', '0x10'], 1)
    check(seed == 16 and rest == ['--scene', 'town'], 'the last --seed taken out')
    check(cw.take_seed(['--scene', 'title'], 1) == (1, ['--scene', 'title']), 'the default seed')


def states():
    old = 'frame 10\nscreen map\ndoing walking\nhp 100/100\nlayer 1\nnear object 3 4\nnear folk 5 6\n'
    new = 'frame 90\nscreen battle\ndoing battle\nhp 80/100\nlayer 1\ncustom gauge 50%\n'
    got = cw.changes(old, new)
    check('doing battle (was walking)' in got and 'hp 80/100 (was 100/100)' in got, 'a changed line says what it was')
    check('custom gauge 50%' in got and not any(g.startswith(('layer', 'frame', 'screen')) for g in got), 'new lines; the same left out')
    check('near gone' in got, 'a word gone')
    check(cw.changes('gameframe 5\nlayer 1\n', 'gameframe 9\nlayer 1\n') == [] and cw.changes('gameframe 5\n', 'layer 1\n') == ['layer 1'],
          "the game's frame count left out of what changed, as the frame is")
    check(cw.changes('', new)[0] == 'doing battle', 'a first state whole')
    check(cw.headline(new, 80) == 'frame 90 · screen battle · 80 frames run', 'the headline')
    t = cw.condition('layer>=2|screen=battle')
    check(t(new) and not t(old), 'an until\'s any')
    check(cw.condition('hp<90')(new) and not cw.condition('hp<90')(old), 'a number\'s first figures')
    check(cw.condition('doing~bat')(new) and cw.condition('doing!=walking')(new), 'contains, differs')
    check(not cw.condition('guardian=done')(new), 'a word missing never passes')
    try:
        cw.condition('layer two')
        check(False, 'a bad until is refused')
    except SystemExit:
        pass


def compact():
    """State filtering doesn't narrow the actual checks or the next delta."""
    from unittest.mock import patch
    import tempfile
    from pathlib import Path

    state = 'frame 40\nscreen map\nhp 80/100\nlayer 2\nnear navi\nnear prog'
    got = cw.Reply()
    cw.describe(got, 'near,hp', state)
    check(got.text == 'hp 80/100\nnear navi\nnear prog', 'named fields include every matching line')
    cw.expect_state(got, 'layer>=2', state)
    check(not got.error, 'expect tests the whole state')
    cw.expect_state(got, 'layer=1', state)
    check(got.error and 'got layer 2' in got.text, 'a failed predicate shows its actual value')
    check(play.prepare('wait 10', picture=False)[0] == [(10, '')], 'no implicit screenshot in state-only batches')
    check(play.prepare('shot; second; wait 10', picture=False)[0] == ['shot', ('second',), (10, '')], 'explicit captures remain')
    check(play.prepare('wait 10')[0][-1] == 'shot', 'regular play still takes a picture')

    # Comparison runs two begins in threads. Redirecting stdout there can
    # swallow the final reply even when both games and the comparison pass.
    out = sys.stdout

    def launch(*args):
        check(sys.stdout is out, 'concurrent launches leave process stdout alone')
    with patch.object(play, 'launch', side_effect=launch), patch.object(cw, 'batch'):
        cw.begin('unused', 'title')
    with patch.object(cw, 'ready', side_effect=AssertionError('started an invalid check')):
        check(cw.shot(expect='no operator').error, 'validate predicates before launch')
    with tempfile.TemporaryDirectory() as h:
        with patch.object(play, 'send', return_value=('ok 40', [], [], state)) as send:
            r = cw.turn(h, 'wait 10', until='layer=3', limit=30, picture=False, state='hp', strict=True)
            check(r.error and 'not reached' in r.text and 'hp 80/100' in r.text, 'a strict timeout fails with evidence')
            check(all('shot' not in call[0][1] for call in send.call_args_list), 'no pictures while waiting')
            check((Path(h) / 'cw_state.txt').read_text() == state, 'a filtered turn records full state')
            check(not cw.turn(h, '', until='layer=3', limit=30, picture=False).error, 'ordinary exploratory waits stay nonfatal')
        g = dict(h=os.path.join(h, 'shot'), ran=40, state=state, passed=None, screen='title', shots=[], seconds=[])
        with patch.object(cw, 'ready', return_value=True), patch.object(cw, 'one_shot', return_value=g):
            r = cw_mcp.call('shot', {'picture': False, 'state': 'layer', 'expect': 'hp>90'})
            check(r.error and 'got hp 80/100' in r.text and 'layer 2' in r.text and 'near' not in r.text, 'MCP predicate and selection')
            check(cw.shot(picture=False, strict=True).error, 'a strict route miss fails')


def verification():
    """Replay the arguments, rerun the process and keep the full evidence for each exit."""
    import contextlib
    import io
    from pathlib import Path
    import tempfile
    from unittest.mock import patch
    import verify

    done = []

    def result(argv, cwd, stdout, stderr):
        done.append(argv[1:])
        if argv[-1] == 'routes':
            stdout.write(b'PASS  routes/layer\n' * 1000 + b'SKIP  routes/a  needs bn5 in roms\n1000 passed, 1 skipped\n')
            return subprocess.CompletedProcess(argv, 0)
        stdout.write(b'FAIL expected layer=3, got layer 2\nmisleading success\n')
        return subprocess.CompletedProcess(argv, 7)

    with tempfile.TemporaryDirectory() as d, patch.object(verify.subprocess, 'run', side_effect=result):
        work = Path(d)
        args = ['scenarios', 'routes', '+', 'probe', 'layer --seed 3', '--expect', 'layer=3', '+', 'tiles']
        for command in (args, ['-']):
            with contextlib.redirect_stdout(io.StringIO()) as out:
                code = verify.run(command, work)
            check(code == 7 and 'FAIL expected' in out.getvalue(), 'child error preserved even with a misleading tail')
            check('SKIP' in out.getvalue() and '1000 passed' in out.getvalue() and len(out.getvalue()) < 400, 'compact evidence')
        check(len(done) == 4 and done[:2] == done[2:] and done[1] == [
            'tools/cw.py', 'shot', '--strict', '--no-picture', 'layer --seed 3', '--expect', 'layer=3'],
            'replay preserves argument boundaries, stops at failure and never reuses a verdict')
        for log in ('last.log', 'previous.log'):
            check((work / log).read_bytes().count(b'PASS  routes/layer') == 1000, 'full log kept')
        for bad in (['lint', '--update'], ['scenarios', '+'], ['probe', 'layer', '+', 'unknown']):
            try:
                verify.run(bad, work)
                check(False, 'bad verification accepted')
            except SystemExit:
                pass
        check(len(done) == 4, 'invalid batch refused before any step')


def agent_context():
    import guide
    from pathlib import Path
    import tempfile

    sections, rows = guide.topics()
    check({'code', 'merge', 'docs', 'shared', 'claims', 'design', 'rom', 'device'} <= set(sections), 'task rules reachable')
    check(len(rows) >= 30 and 'scenarios' in rows['engine'] and 'scenarios --fuzz' in rows['checkpoint'] and
          '171 -5' in rows['town'] and 'old_checkpoint' in rows['release'], 'check table includes specialist steps')
    check(any('devtools/play.md' in name for name in guide.find(['game kept'])), 'index search finds the playtest')
    check((Path(ROOT) / 'AGENTS.md').stat().st_size < 8192, 'keep root instructions short, place details in the guide')
    scripts = Path(ROOT) / '.claude/skills/playtest-loop/scripts'

    def script(name, *args):
        return subprocess.check_output([sys.executable, str(scripts / name), *args], text=True, timeout=30)
    recent = script('persona_prompt.py', '--recent')
    check(recent.count('## Session ') == 3 and '## Lessons so far' not in recent, 'bounded playtest history')
    with tempfile.TemporaryDirectory() as d:
        path = Path(d) / 'input'
        path.write_text('patch')
        for flags in ([], ['--running']):
            prompt = script('persona_prompt.py', '78', str(path), str(path), str(path), 'kai3', *flags)
            check('{{' not in prompt and 'play kai3' in prompt and 'play/kai3/' in prompt and 'notes-s78' in prompt,
                  'persona name and session substituted')
            check(('notes-s77' in prompt) == (not flags) and ('already running' in prompt) == bool(flags), 'first call fits the profile')
        dest = Path(d) / 'report'
        path.write_text(json.dumps({'message': {'role': 'assistant', 'content': [{'type': 'text', 'text': 'Session 78\nShort report'}]}}))
        script('save_report.py', str(path), str(dest))
        check(dest.read_text() == 'Session 78\nShort report\n', 'save even a short report verbatim')


def pictures():
    Image = pics.Image
    canvas = Image.new('RGB', (256, 192), (0, 0, 0))
    canvas.paste((200, 0, 0), (8, 16, 248, 176))
    g = pics.game(canvas)
    check(g.size == (240, 160) and g.getpixel((0, 0)) == (200, 0, 0), 'the game cut from the canvas')
    check(pics.game(canvas, full=True).size == (256, 192), 'the canvas whole')
    check(pics.game(Image.new('RGB', (400, 240))).size == (400, 240), 'another canvas kept whole')
    check(pics.scaled(g, 2).size == (480, 320) and pics.scaled(g, 9).size == (960, 640), 'scales 1-4')
    s = pics.sheet([g] * 7, list(range(7)), 1)
    check(s.size == (6 * 240 + 5 * 2, 2 * (160 + pics.LABEL_H) + 2), 'a sheet in rows of six')
    check(s.getpixel((2, 159)) == (200, 0, 0), 'a sheet\'s label off the frame (BN6 names the chip at its foot)')
    b = g.copy()
    b.putpixel((10, 20), (0, 0, 0))
    b.putpixel((30, 25), (0, 0, 0))
    check(pics.difference(g, b) == (2, (10, 20, 31, 26)), 'what differs and where')
    check(pics.difference(g, g.copy()) == (0, None), 'the same')
    check(pics.side_by_side([(g, b)], [5], 1).size == (484, 160), 'old beside new')
    check(pics.tokens((480, 320)) == 204 and pics.tokens((768, 576)) == 589, 'a picture\'s tokens')
    check(pics.tokens((3000, 3000)) < 1600, 'a big picture scaled down first')
    check(pics.png(g)[:4] == b'\x89PNG', 'PNG bytes')


def builds():
    werror = 'gcc -Werror -c -o build/host/obj/scenes/scene_error.o src/scenes/scene_error.c'
    check(cw.COMPILED.match(werror) and not cw.DIAG.search(werror), 'a command line is no complaint')
    check(cw.DIAG.search('src/core/options.c:58:9: error: expected \';\''), 'an error')
    check(cw.DIAG.search('src/x.c:3:1: warning: unused variable'), 'a warning')
    check(cw.DIAG.search('make: *** [Makefile:12: build/host/x.o] Error 1'), 'make\'s')
    check(cw.build('nothing').error, 'an unknown build refused')


def server():
    init = cw_mcp.answer({'jsonrpc': '2.0', 'id': 1, 'method': 'initialize', 'params': {'protocolVersion': '2025-03-26'}})
    check(init['result']['protocolVersion'] == '2025-03-26' and 'tools' in init['result']['capabilities'], 'initialize')
    tools = cw_mcp.answer({'jsonrpc': '2.0', 'id': 2, 'method': 'tools/list'})['result']['tools']
    check([t['name'] for t in tools] == ['shot', 'play', 'build'], 'the tools')
    check(len(json.dumps(tools)) + len(cw_mcp.INSTRUCTIONS) < 4000, 'the tools\' descriptions stay short (every session reads them)')
    check(cw_mcp.answer({'jsonrpc': '2.0', 'method': 'notifications/initialized'}) is None, 'no answer to a notification')
    check(cw_mcp.answer({'jsonrpc': '2.0', 'id': 3, 'method': 'nothing'})['error']['code'] == -32601, 'an unknown method')
    bad = cw_mcp.answer({'jsonrpc': '2.0', 'id': 4, 'method': 'tools/call', 'params': {'name': 'build', 'arguments': {'what': 'nothing'}}})
    check(bad['result']['isError'], 'a tool\'s refusal is its error')
    if pics.Image:
        reply = cw.Reply('frame 1')
        reply.images.append(pics.Image.new('RGB', (4, 4)))
        c = cw_mcp.content(reply)['content']
        check(c[0] == {'type': 'text', 'text': 'frame 1'} and c[1]['type'] == 'image' and c[1]['mimeType'] == 'image/png', 'text and a picture')
    # (the server over its pipe: a message a line, nothing else on stdout)
    lines = '\n'.join(json.dumps(m) for m in ({'jsonrpc': '2.0', 'id': 1, 'method': 'initialize', 'params': {}},
                                                {'jsonrpc': '2.0', 'method': 'notifications/initialized'},
                                                {'jsonrpc': '2.0', 'id': 2, 'method': 'ping'})) + '\n'
    out = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'cw_mcp.py')], input=lines, capture_output=True, text=True,
                         timeout=60).stdout.splitlines()
    check([json.loads(line)['id'] for line in out] == [1, 2], 'the pipe answers each request once')


def old_checkpoints():
    """tools/old_checkpoint.py's reading of states: the words that point into the free space, the regions they lie
    in, and what a release's state still holds where this build's own run has another (no game, no ROM)."""
    import struct
    import tempfile
    import old_checkpoint as oc
    table = oc.regions('#define EMU_FREE 0x08800000u\n#define FREE_A (EMU_FREE + 0x000100u)\n#define FREE_A_END (EMU_FREE + 0x000200u)\n'
                       '#define FREE_B (EMU_FREE + 0x480000u)  /* b */\n#define RAM_X 0x02010000u\n')
    check(table == [(0x08800100, 'FREE_A'), (0x08C80000, 'FREE_B')], "the header's regions, their ends and the RAM's left out")
    check(oc.region(table, 0x08C80071) == ('FREE_B', 0x08C80000) and oc.region(table, 0x08800000) is None, 'an address in its region, none before the first')
    check(oc.layer_of('frame 3\nlayer 12\n') == 12 and oc.layer_of('frame 3\n') == 0 and oc.words('doing battle\ndoing map\n')['doing'] == 'battle',
          "a state's layer and first words")

    def state(iwram=(), ewram=()):
        b = bytearray(oc.STATE_SIZE)
        for base, at, words_ in ((oc.STATE_IWRAM, oc.IWRAM, iwram), (oc.STATE_EWRAM, oc.EWRAM, ewram)):
            for addr, v in words_:
                struct.pack_into('<I', b, base + addr - at, v)
        return bytes(b)
    with tempfile.TemporaryDirectory() as d:
        files = {}
        # the release's state: a call into its code in IWRAM, a song's place and a sprite's in EWRAM
        files['saved'] = state([(0x03007254, 0x08D90071)], [(0x02007F10, 0x089C0000), (0x0200B820, 0x08C82D00), (0x02001000, 0x08800280)])
        # ... continued by this build: the call still the release's, the song this build's since, the rest as it was
        files['old'] = state([(0x03007254, 0x08D90071)], [(0x02007F10, 0x089C5000), (0x0200B820, 0x08C82D00), (0x02001000, 0x08800280)])
        # this build's own run: its own call, another song, the sprite elsewhere
        files['mine'] = state([(0x03007254, 0x08D900B1)], [(0x02007F10, 0x089C7000), (0x0200B820, 0x08C82D60), (0x02001000, 0x08800280)])
        for name, b in files.items():
            with open(os.path.join(d, name), 'wb') as f:
                f.write(b)
        check(oc.free_pointers(oc.ram(os.path.join(d, 'saved'))[0], oc.IWRAM) == {0x03007254: 0x08D90071}, "a state's IWRAM words into the free space")
        got = oc.carried('HEAD', None, os.path.join(d, 'saved'), os.path.join(d, 'old'), os.path.join(d, 'mine'), True)
        check('1 bytes differ' in got[0] and got[1].strip().startswith('03007254: 71'), "IWRAM's routines: the release's byte beside this build's")
        check("as this build's own run has them 1, written by this build since 1" in got[2] and got[2].endswith('none: 2'),
              'the words counted: the same, written since, the release\'s own still')
        check(sum('03007254 -> 08d90071 (this build 08d900b1)' in line or '0200b820 -> 08c82d00 (this build 08c82d60)' in line for line in got) == 2
              and not any('02007f10' in line for line in got), "the release's own words listed, this build's since left out")
        with open(os.path.join(d, 'short'), 'wb') as f:
            f.write(b'\0' * 64)
        try:
            oc.ram(os.path.join(d, 'short'))
            check(False, 'a file too short for a state is refused')
        except oc.Failed:
            pass


def scenario_files():
    """tools/scenarios.py without the game: every scenario of tests/scenarios
    reads, one written wrong is refused with why, a name finds its own, and a
    step's test of the state holds or fails as the state says."""
    every = scenarios.load()
    check(len(every) >= 4 and 'liberation-rules-end' in every, 'the scenarios are found')
    for name, s in every.items():
        for line in scenarios.problems(name, s):
            check(False, line)
    check(all(f'routes/{name}' in every for name in cw_routes.ROUTES), 'a scenario a route')
    check(every['routes/darkloid/shademan']['needs'] == ('bn5',), "BN5's routes need its ROM")
    good = dict(guards='issue #1: a thing', start='--scene emu', needs=(), steps=[('keep', 'hp'), ('same', 'hp')])
    good['known'] = ''
    check(not scenarios.problems('good', good), 'a scenario that reads')
    check(scenarios.problems('bad', {**good, 'known': 669}), 'refused: a KNOWN that is no line of words')
    lost, won = dict(ok=False, lines=['     step 2: not so']), dict(ok=True, lines=[])
    check(scenarios.verdict(won, '') == ('PASS', False, []) and scenarios.verdict(lost, '')[:2] == ('FAIL', True), 'a scenario passes or fails')
    check(scenarios.verdict(lost, 'issue #1: wrong')[:2] == ('KNOWN', False), 'a known bug shown is no failure of the run')
    check(scenarios.verdict(won, 'issue #1: wrong')[:2] == ('FAIL', True), 'a known bug gone fails until its KNOWN goes')
    for what, change in (('no word on what it guards', dict(guards='')), ('a ROM nobody has', dict(needs=('bn9',))),
                         ('no steps', dict(steps=[])), ('a step unknown', dict(steps=[('hope', 'hp=1')])),
                         ('a test that does not read', dict(steps=[('expect', 'hp is 1')])),
                         ('a command play.py has none of', dict(steps=[('do', 'jump 3')])),
                         ('a limit that is no number', dict(steps=[('until', 'layer>=2', 'soon')])),
                         ('a restart on no route', dict(steps=[('restart', 'nowhere')])),
                         ('same of a word never kept', dict(steps=[('keep', 'hp'), ('same', 'zenny')]))):
        check(scenarios.problems('bad', {**good, **change}), f'refused: {what}')
    check(set(scenarios.chosen(every, ['routes/pet'])) == {n for n in every if n.startswith('routes/pet')}, 'a name finds those it starts')
    check(list(scenarios.chosen(every, ['liberation-rules-end'])) == ['liberation-rules-end'], 'a name finds its own')
    try:
        scenarios.chosen(every, ['nothing-of-the-kind'])
        check(False, 'an unknown scenario is refused')
    except SystemExit as e:
        check('liberation-rules-end' in str(e.code), 'an unknown scenario names the scenarios')
    state = 'frame 9\nscreen battle\nhp 80/100\nzenny 150\nrules plain'
    kept = {}
    check(scenarios.step_run(None, ('expect', 'rules=plain'), state, kept) == (state, 0), 'an expect that holds')
    scenarios.step_run(None, ('keep', 'hp zenny'), state, kept)
    check(kept == {'hp': 'hp 80/100', 'zenny': 'zenny 150'}, "a keep's lines")
    scenarios.step_run(None, ('same', 'hp zenny'), state, kept)
    for step, later in ((('expect', 'rules=liberation'), state), (('same', 'zenny'), state.replace('150', '0')),
                        (('same', 'hp'), 'frame 10\nscreen title'), (('keep', 'layer'), state)):
        try:
            scenarios.step_run(None, step, later, kept)
            check(False, f'{step} fails where the state says otherwise')
        except scenarios.Failed as e:
            check(e.args[0], f'{step} says what it found')


def quit_fuzz():
    """tools/scenarios_fuzz.py without the game: a game's plan comes from the
    fuzz's seed alone, a state's situation is the player's, the checkpoint
    and the map before a box are followed, and a CONTINUE is judged by its
    quit's situation."""
    plan = fuzz.plan(7, 3, 4)
    check(plan == fuzz.plan(7, 3, 4) and plan != fuzz.plan(7, 4, 4) and plan != fuzz.plan(8, 3, 4), "a game's plan is its seed's and its number's")
    check(len(plan['quits']) == 4 and plan['pilot'] in ('1', 'weak') and fuzz.DEPTHS[0] <= plan['depth'] <= fuzz.DEPTHS[1] and
          all(fuzz.GAP[0] <= gap <= fuzz.GAP[1] and 0 <= extra <= fuzz.EDGE_AFTER for gap, _, extra in plan['quits']), "a plan's numbers in their bounds")
    check(fuzz.plan(7, 3, 2)['quits'] == plan['quits'][:2], 'fewer quits are the first of more')

    def state(**lines):
        base = dict(scene='emu', screen='map', where='layer', doing='map', chat='closed', talk='none', gameframe='100', hp='80/100',
                    zenny='150', bugfrags='2', quit='here', saves='1', layer='2', area='Seaside Area', scrtdata='0')
        return {k: v for k, v in {**base, **lines}.items() if v is not None}
    town = state(where='town', screen='town', quit='checkpoint', layer=None, area=None, scrtdata=None)
    for want, s, won in (('map', state(), False), ('box', state(chat='open'), False), ('box', state(talk='director'), False),
                         ('box', state(screen='reward-pick'), False), ('box', state(doing='menu'), False),
                         ('battle', state(screen='battle', doing='battle', battlestep='fight'), False),
                         ('won', state(screen='battle', doing='battle', battlestep='won'), True), ('won', state(doing='other'), True),
                         ('guardian', state(guardian='BlastMan fighting', doing='battle'), False),
                         ('guardian', state(guardian='BlastMan beaten'), True), ('map', state(guardian='??? waiting'), False),
                         ('home', town, False), (None, dict(scene='title', screen='title'), False),
                         (None, state(doing='gameover'), False), (None, dict(scene='emu', where='none'), False)):
        check(fuzz.situation(s, won) == want, f'a state of {want}: {fuzz.situation(s, won)}')
    check(fuzz.read('frame 9\nscreen map\nhp 80/100\nguardian ??? waiting\nmap one\nmap two') ==
          dict(frame='9', screen='map', hp='80/100', guardian='??? waiting', map='one'), "a state's lines by their first word")

    # a game followed: its checkpoint, a box, a battle won
    first = state(saves='0', quit='checkpoint')
    t = fuzz.track()
    check(fuzz.follow(t, first) == 'map' and not t['saved'], 'no checkpoint yet')
    saved = state()
    fuzz.follow(t, saved, 30)
    check(t['saved'] == [first, saved], 'a checkpoint saved between two states: either')
    walked = state(gameframe='130')
    fuzz.follow(t, walked, 30)
    box = state(chat='open', quit='talk', hp='100/100', gameframe='160')
    check(fuzz.follow(t, box, 30) == 'box' and t['before'] == [walked, box] and t['saved'] == [first, saved], 'a box: the states since the map')
    fight = state(screen='battle', doing='battle', battlestep='fight', quit='checkpoint', gameframe='190')
    check(fuzz.follow(t, fight, 30) == 'battle' and not t['won'], 'a battle under way')
    result = state(screen='battle', doing='battle', battlestep='won', quit='after', gameframe='220')
    check(fuzz.follow(t, result, 30) == 'won' and t['won'], "a battle's RESULT")
    fade = state(doing='other', quit='after', zenny='300', gameframe='250')
    check(fuzz.follow(t, fade, 30) == 'won', '... won until MegaMan is free')
    check(fuzz.follow(t, state(zenny='300', gameframe='280'), 30) == 'map' and not t['won'] and t['free'], '... and the map after it')
    for _ in range(3):
        fuzz.follow(t, state(zenny='300', gameframe='280'), 30)
    check(t['still'] == 90, "the frames the game's count stands")
    fuzz.follow(t, state(zenny='300', gameframe='281'), 30)
    check(t['still'] == 0 and t['frames'] == 330, '... and goes on')
    after = fuzz.track(saved)
    check(after['saved'] == [saved] and not after['free'], "a CONTINUE's state is its checkpoint")

    # a CONTINUE judged
    kept = state(zenny='300', hp='60/100')
    check(not fuzz.judge('map', kept, dict(kept), [saved], [kept]), 'the map: all of it back')
    check(any('zenny 300 kept, 150 found' in line for line in fuzz.judge('map', kept, state(hp='60/100'), [saved], [kept])), 'the map: zenny gone back')
    check(any(line.startswith('layer') for line in fuzz.judge('map', state(layer='3'), state(), [saved], [])), 'the map: the layer gone back')
    check(not fuzz.judge('won', result, state(zenny='300', hp='90/100'), [saved], []), "a won battle: its reward come, the RESULT's HP another")
    check(fuzz.judge('won', fade, state(), [saved], []) == ['zenny 300 kept, 150 found'], 'a won battle lost')
    onward = state(layer='3', area='Sky Area', zenny='300', guardian='??? waiting')
    check(not fuzz.judge('won', fade, onward, [saved], []), 'a won battle on the exit: the game run on to the next layer')
    check(fuzz.judge('won', fade, state(layer='4', zenny='300'), [saved], []), '... and no further')
    check(fuzz.judge('map', state(zenny='300'), onward, [saved], []), 'the map, the run kept here: the next layer is another')
    check(not fuzz.judge('battle', fight, dict(saved), [first, saved], []), 'a battle under way: the last checkpoint')
    check(fuzz.judge('battle', state(zenny='300', doing='battle'), state(zenny='0'), [saved], []) ==
          ['zenny 300 kept, 0 found (150 at the last checkpoint)'], 'a battle under way: further back than the checkpoint')
    check(any(line.startswith('layer') for line in fuzz.judge('battle', state(layer='3'), state(), [saved], [])), 'a battle: another layer')
    check(not fuzz.judge('box', box, dict(walked), [saved], [walked, box]), 'a box: the run as it stood before it')
    check(not fuzz.judge('box', box, dict(box), [saved], [walked, box]), '... or as it stands')
    check(fuzz.judge('box', state(chat='open', zenny='300'), state(zenny='0'), [saved], [state(zenny='300')]) ==
          ['zenny 300 kept, 0 found (300 since the map)'], 'a box: further back than the map before it')
    door = state(guardian='BlastMan waiting')
    check(not fuzz.judge('guardian', state(guardian='BlastMan fighting', hp='10/100'), dict(door), [door], []), "a guardian's fight: the door")
    unmet = state(guardian='??? waiting')
    check(not fuzz.judge('guardian', state(guardian='BlastMan fighting'), dict(door), [unmet], []), '... his name known since: the profile has met him')
    check(fuzz.judge('guardian', state(guardian='BlastMan fighting'), state(guardian='BlastMan done'), [unmet], []), '... but not his end')
    # Seed 7/4 quit during the pan with the pick already claimed.
    opening = state(guardian='DiveMan beaten', staging='opening', data='taken', exitpad='shut', hp='90/200')
    clear = state(guardian='DiveMan done', staging='off', data='taken', exitpad='open', hp='90/200')
    crystal = state(guardian='DiveMan beaten', data='waiting', hp='90/100')
    check(not fuzz.judge('guardian', opening, clear, [crystal], []), 'the pick taken before the barrier lifts')
    for key, wrong in [('guardian', 'DiveMan beaten'), ('guardian', 'BlastMan done'), ('hp', '90/100'),
                       ('exitpad', 'shut'), ('data', 'waiting'), ('layer', '3')]:
        check(fuzz.judge('guardian', opening, {**clear, key: wrong}, [crystal], []), f'the pick taken, {key} lost')
    check(fuzz.judge('guardian', dict(opening, data='waiting'), clear, [crystal], []), 'no early opening before the pick')
    check(fuzz.judge('map', door, dict(unmet), [], []) == ['guardian BlastMan waiting kept, ??? waiting found'], 'a guardian heard of, forgotten')
    check(not fuzz.judge('home', town, dict(saved), [saved], []), 'the town before its save: the layer left')
    check(fuzz.judge('home', town, dict(scene='emu', where='none'), [town], [])[0] == 'where town kept, none found', 'the town: no run found')
    check(fuzz.judge('map', kept, dict(scene='emu', where='layer'), [saved], [])[0] == 'layer 2 kept, None found', 'a line gone is told')

    # the bugs known
    for k in fuzz.KNOWN:
        check(k['kind'] in ('map', 'won', 'box', 'battle', 'guardian', 'home') and k['what'] and k['kept'], f'a known bug reads: {k["what"][:40]}')
        check(fuzz.known(k['kind'], state(**k['kept'])) == k['what'], 'a known bug is told from its quit')
    check(fuzz.known('map', state()) is None, 'a quit on the map with the run kept here is no known bug')


def scenario_cast():
    """tools/scenarios_online.py without the game: a step's game read from
    its name, a cast written wrong refused with why (an address of its own
    above all: a scenario reaches this machine alone), the places put in,
    a game told online or not by its state, and the server of this machine
    started, stopped and started again on its port."""
    import socket
    import tempfile
    import scenarios_online as online
    check(online.split(('@beta', 'do', 'press A')) == ('beta', ('do', 'press A')), "a step's game is its first word")
    check(online.split(('expect', 'hp=1')) == ('', ('expect', 'hp=1')), 'a step of no name is the first game\'s')
    good = dict(guards='a thing', start='--scene home --dev online={server},onlinename={name}', needs=(), known='', server=True,
                games={'beta': '--scene home --dev online={server}'}, files={'network.ini': 'server={server}\nname={name}\n'},
                steps=[('keep', 'hp'), ('@beta', 'keep', 'hp'), ('@beta', 'same', 'hp'), ('server', 'stop'), ('server', 'start')])
    check(not scenarios.problems('good', good), 'a scenario with a server and another game reads')
    check(not scenarios.problems('good', {**good, 'server': dict(network='--way 40 --no-udp')}), 'a scenario over a bad network reads')
    for what, change in (('an address of its own in a start', dict(start='--scene home --dev online=ws://127.0.0.1:8765/presence')),
                         ('the official server in a file', dict(files={'network.ini': 'server=wss://cyberworld.saschb2b.com/presence\n'})),
                         ('--dev online on a word of its own', dict(start='--scene home --dev online=somewhere')),
                         ('an address in another game', dict(games={'beta': '--scene home --dev online=wss://example.org/presence'})),
                         ('{server} with no SERVER', dict(server=None, steps=[('keep', 'hp')])),
                         ('a server step with no SERVER', dict(server=None, start='--scene home', games={}, files={}, steps=[('server', 'stop')])),
                         ('a server step that is neither', dict(steps=[('server', 'restart')])),
                         ('a step in a game nobody started', dict(steps=[('@gamma', 'do', 'press A')])),
                         ('a game named as the first', dict(games={'alpha': '--scene home'})),
                         ('a SERVER of settings unknown', dict(server=dict(port=80))),
                         ("a relay told where to go", dict(server=dict(network='--way 40 --to example.org:80'))),
                         ("same in a game of a word only another kept", dict(steps=[('keep', 'hp'), ('@beta', 'same', 'hp')])),
                         ('another game on no route', dict(games={'beta': 'nowhere'}))):
        check(scenarios.problems('bad', {**good, **change}), f'refused: {what}')
    # (every scenario there is: none names an address, the routes' and the offline ones' among them)
    for name, s in scenarios.load().items():
        check(not online.written(name, s), f'{name} reaches this machine alone')
    check(online.online('scene emu\nvisit square') and online.online('visit home\ndivelink on'), 'a game in a visit or on a linked dive is online')
    check(not online.online('scene emu\nvisit home\ndivelink off') and not online.online('scene title'), 'a game at home or on the title is not')
    check(online.course(('do', 'wait 1'), [('do', 'wait 2'), ('do', 'wait 3')]) == [('do', 'wait 1'), ('do', 'wait 2'), ('do', 'wait 3')], 'a course is flat')
    check(online.at('beta', ('do', 'wait 1')) == [('@beta', 'do', 'wait 1')] and online.at('', ('do', 'wait 1')) == [('do', 'wait 1')], 'steps as a game\'s')
    for steps in (online.into_square(), online.into_square('beta'), online.home_again(), online.yes('beta'), online.pick('chat=closed'), online.soon('visit=home')):
        check(not scenarios.problems('good', {**good, 'steps': steps}), 'the common steps read')
    with tempfile.TemporaryDirectory() as tmp:
        cast = online.Cast(os.path.join(tmp, 'g'), good, None, None, None)
        check(set(cast.h) == {'', 'beta'} and cast.h['beta'].endswith('g--beta'), 'each game its folder')
        nowhere = cast.placed('{nowhere}', '')
        check(nowhere.startswith('ws://127.0.0.1:') and cast.placed('{nowhere}', 'beta') == nowhere, 'nowhere is one address of this machine')
        try:
            socket.create_connection(('127.0.0.1', int(nowhere.split(':')[2].split('/')[0])), 1).close()
            check(False, 'nothing answers nowhere')
        except OSError:
            pass
        check(cast.placed('{name} {identity}', '') != cast.placed('{name} {identity}', 'beta') and cast.placed('{name}', 'beta') == 'Beta'
              and len(cast.placed('{identity}', '')) == 32, 'each game its name and identity')
        check(cast.placed('{dir} {roms}', '') == '{dir} {roms}', "another's places are left as they are")
        server = online.Server(os.path.join(tmp, 'server'), settings=dict(capacity=2, host='0.0.0.0'))
        try:
            cast.server = server
            check(cast.placed('{server}', 'beta') == server.url and server.url == f'ws://127.0.0.1:{server.port}/presence', 'the server\'s address')
            ini = open(server.ini).read()
            check('host = 127.0.0.1' in ini and 'capacity = 2' in ini and '0.0.0.0' not in ini, 'a setting is set, never the host: this machine alone')
            socket.create_connection(('127.0.0.1', server.port), 2).close()
            server.stop()
            try:
                socket.create_connection(('127.0.0.1', server.port), 1).close()
                check(False, 'a stopped server answers nobody')
            except OSError:
                pass
            server.start()
            socket.create_connection(('127.0.0.1', server.port), 2).close()
        finally:
            server.stop()
            cast.close()


def input_limit():
    """shot --input past its 512 steps is refused with the count and the limit, never cut short (src/dev/capture.c):
    the refusal is at the command line, before any game starts, so the host binary alone shows it (skipped without one)."""
    if not os.path.exists(cw.BIN):
        print('agents\' tools: the --input limit skipped (no host build: python3 tools/cw.py build host)')
        return
    if os.name == 'nt':   # (the host binary is Linux's: build.py test on Windows skips it, CI runs it)
        print("agents' tools: the --input limit skipped on Windows (the host binary runs in Docker)")
        return
    try:
        r = subprocess.run([cw.BIN, '--input', ','.join(['0:'] * 513)], capture_output=True, text=True, timeout=60)
        check(r.returncode == 2 and '513 steps' in r.stderr and 'limit is 512' in r.stderr,
              'a 513-step --input is refused with its count and the limit')
    except subprocess.TimeoutExpired:
        check(False, 'a 513-step --input is refused, not run cut short')


def helps():
    """--help and -h answer the usage and start nothing, wherever they stand; a name that starts with a dash is refused."""
    import contextlib
    import io
    import shutil
    import tempfile
    import types

    def run(module, argv, names):
        calls = []
        saved = {n: getattr(module, n) for n in names}
        def stand_in(n):   # records the start; answers as cw's functions do
            def call(*a, **k):
                calls.append(n)
                return types.SimpleNamespace(text='', error=None)
            return call
        for n in names:
            setattr(module, n, stand_in(n))
        old, out, code = sys.argv, io.StringIO(), 'none'
        sys.argv = argv
        try:
            with contextlib.redirect_stdout(out):
                module.main()
        except SystemExit as e:
            code = e.code
        finally:
            sys.argv = old
            for n, f in saved.items():
                setattr(module, n, f)
        return code, out.getvalue(), calls

    code, text, calls = run(cw, ['cw.py', 'play', '--help'], ['play_game'])
    check(code == 0 and 'cw.py play NAME' in text and not calls, 'cw.py play --help answers its usage and starts no game')
    code, text, calls = run(cw, ['cw.py', 'shot', '--help'], ['shot'])
    check(code == 0 and 'cw.py shot' in text and not calls, 'cw.py shot --help starts nothing')
    code, text, calls = run(cw, ['cw.py', '--help'], ['play_game', 'shot', 'build', 'prune'])
    check(code == 0 and 'cw.py play' in text and not calls, 'cw.py --help answers its usage')
    code, text, calls = run(cw, ['cw.py', 'play', '--bogus'], ['play_game'])
    check(code not in (0, 'none') and not calls, 'a play name that starts with a dash is refused, and no game starts')
    code, text, calls = run(play, ['play.py', 'start', '--help'], ['cmd_start', 'cmd_do', 'cmd_stop', 'cmd_replay'])
    check(code == 0 and 'play.py start NAME' in text and not calls, 'play.py start --help starts no game')
    code, text, calls = run(play, ['play.py', 'do', '--help', 'press A'], ['cmd_start', 'cmd_do', 'cmd_stop', 'cmd_replay'])
    check(code == 0 and not calls, 'play.py do --help runs no commands')
    code, text, calls = run(play, ['play.py', 'start', '--fresh'], ['cmd_start', 'cmd_do', 'cmd_stop', 'cmd_replay'])
    check(code not in (0, 'none') and not calls, 'play.py refuses a name that starts with a dash')
    # site_versions makes a folder named by its argument: run it in a scratch folder, where a --help folder would show
    tmp = tempfile.mkdtemp(prefix='help-')
    try:
        r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'site_versions.py'), '--help'], cwd=tmp,
                           capture_output=True, text=True, timeout=120)
        check(r.returncode == 0 and 'site_versions' in r.stdout and os.listdir(tmp) == [],
              'site_versions.py --help prints its usage and makes no folder')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def scenario_interrupt():
    """Interrupting outer build.py / verify.py during a multiplayer scenario stops all its games and servers
    and leaves unrelated runs in other folders untouched (issue #1156)."""
    # (the Square's scenario is skipped where another game's ROM is missing, and nothing of it starts)
    if os.name == 'nt' or not os.path.exists(cw.BIN) or not {'bn6', *scenarios.online.NEEDS} <= set(scenarios.have_roms()):
        print("agents' tools: scenario_interrupt skipped (needs POSIX, host build and the three games' ROMs)")
        return
    import glob
    import shutil
    import signal
    import tempfile
    import time

    def alive(pid):
        try:
            os.kill(pid, 0)
            return True
        except OSError:
            return False

    # A mock process in another folder (representing another worktree's run) must stay alive.
    other_dir = tempfile.mkdtemp(prefix='other-wt-')
    other = subprocess.Popen([sys.executable, '-c', 'import time; time.sleep(60)'], start_new_session=True)
    with open(os.path.join(other_dir, 'pid'), 'w') as f:
        f.write(str(other.pid))
    try:
        for label, cmd in (
            ('build.py', [sys.executable, os.path.join(ROOT, 'build.py'), 'scenarios', '--jobs', '2', 'online-square/walk']),
            ('verify.py', [sys.executable, os.path.join(ROOT, 'tools', 'verify.py'), 'scenarios', '--jobs', '2', 'online-square/walk']),
        ):
            proc = subprocess.Popen(cmd, cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            pids = []
            try:
                for _ in range(200):
                    if proc.poll() is not None:
                        break
                    files = glob.glob(os.path.join(ROOT, '.build', 'scenarios', 'online-square--walk*', 'pid'))
                    if len(files) >= 3:
                        pids = []
                        for path in files:
                            try:
                                pids.append(int(open(path).read()))
                            except (OSError, ValueError):
                                pass
                        if len(pids) >= 3:
                            break
                    time.sleep(0.1)
                check(len(pids) >= 3, f'{label}: started both games and server before SIGTERM (got {len(pids)})')
                proc.send_signal(signal.SIGTERM)
                rc = proc.wait(timeout=20)
                check(rc == 128 + signal.SIGTERM, f'{label}: exited with SIGTERM status ({rc})')
                left = [pid for pid in pids if alive(pid)]
                check(not left, f'{label}: all games and server exited after SIGTERM (still alive: {left})')
                check(other.poll() is None and alive(other.pid), f'{label}: concurrent process in another folder untouched')
            finally:
                if proc.poll() is None:
                    proc.kill()
                    proc.wait(timeout=5)
                scenarios.stop_left()
    finally:
        try:
            os.killpg(other.pid, signal.SIGKILL)
        except OSError:
            pass
        other.wait(timeout=5)
        shutil.rmtree(other_dir, ignore_errors=True)


def main():
    for part in (routes, starts, states, compact, verification, agent_context, pictures, builds, server, old_checkpoints, scenario_files, quit_fuzz, scenario_cast, scenario_interrupt, helps, input_limit):
        if part is pictures and not pics.Image:
            print('agents\' tools: the pictures skipped (no Pillow here)')
            continue
        part()
    print(f'agents\' tools: {failed} failed')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
