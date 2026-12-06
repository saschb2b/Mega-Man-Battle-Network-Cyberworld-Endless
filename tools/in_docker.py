#!/usr/bin/env python3
"""The tools' road through Docker where this machine's Python cannot run the
game's Linux build: Windows (docs/devtools/windows.md). tools/play.py,
tools/cw.py's shot and play, tools/scenarios.py and tools/square_tour.py
start themselves again in a container of `cyberworld-tools` (the build image
with Pillow, docker/Dockerfile.tools) with the worktree at /src and the ROM
folder (CYBERWORLD_ROM_DIR) at /rom, read-only; on Linux and macOS nothing
here runs and they run as they always have.

A game that lives between calls (tools/play.py's and tools/cw.py play's
NAME) lives in a container of its own, named for the worktree and NAME,
which `stop` removes; every other call runs in one that ends with it. What
the tools print with the container's /src/ is printed with the worktree's
own path. user() is the -u every tool gives docker run: the user's own ids,
1000:1000 where the platform has none (Windows)."""
import hashlib
import os
import re
import subprocess
import sys
import threading

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IMAGE = 'cyberworld-tools'   # docker/Dockerfile.tools
GUEST = '/src'
GUEST_ROMS = '/rom'
# (the environment a tool reads, carried into the container; the ROM folder is /rom there)
CARRIED = re.compile(r'^(CYBERWORLD_|CW_|SDL_)')


def user():
    """docker run's -u: this user's ids, 1000:1000 where the platform has none."""
    return f'{getattr(os, "getuid", lambda: 1000)()}:{getattr(os, "getgid", lambda: 1000)()}'


def wanted():
    """Whether a tool that runs the game must go through Docker: on Windows,
    and never inside the container itself."""
    return os.name == 'nt' and not os.environ.get('CYBERWORLD_IN_DOCKER')


def rom_dir():
    return os.environ.get('CYBERWORLD_ROM_DIR', os.path.expanduser('~/.cache/mmbn-ref/roms'))


def _build_py():
    import importlib.util
    spec = importlib.util.spec_from_file_location('build', os.path.join(ROOT, 'build.py'))
    mod = importlib.util.module_from_spec(spec)
    was, sys.dont_write_bytecode = sys.dont_write_bytecode, True   # (no __pycache__ beside build.py)
    try:
        spec.loader.exec_module(mod)
    finally:
        sys.dont_write_bytecode = was
    return mod


def docker():
    """`docker` on the engine build.py uses."""
    bp = _build_py()
    return ['docker'] + (['--context', bp.CONTEXT] if bp.CONTEXT else []), bp


def guest(arg):
    """An argument naming a path in the worktree, as the container sees it."""
    if not os.path.isabs(arg):
        return arg
    full = os.path.normcase(os.path.abspath(arg))
    root = os.path.normcase(ROOT)
    if full == root:
        return GUEST
    if full.startswith(root + os.sep):
        return GUEST + '/' + os.path.relpath(os.path.abspath(arg), ROOT).replace(os.sep, '/')   # (its own case)
    return arg


def workdir():
    """The container's working folder: this one's, where it is in the worktree."""
    g = guest(os.getcwd())
    return g if g.startswith(GUEST) else GUEST


def environment():
    """-e for the variables a tool reads, the ROM folder as the container's."""
    out = ['-e', 'HOME=/tmp', '-e', 'CYBERWORLD_IN_DOCKER=1', '-e', f'CYBERWORLD_ROM_DIR={GUEST_ROMS}',
           '-e', 'PYTHONUNBUFFERED=1', '-e', 'PYTHONDONTWRITEBYTECODE=1']
    for k, v in sorted(os.environ.items()):
        if CARRIED.match(k) and k not in ('CYBERWORLD_ROM_DIR', 'CYBERWORLD_IN_DOCKER'):
            out += ['-e', f'{k}={guest(v)}']
    return out


def mounts():
    roms = rom_dir()
    if not os.path.isdir(roms):
        sys.exit(f'no ROM folder {roms}: set CYBERWORLD_ROM_DIR to the folder of BN6\'s ROM (docs/devtools/windows.md)')
    return ['-v', f'{ROOT}:{GUEST}', '-v', f'{roms}:{GUEST_ROMS}:ro']


def ensure_image(cmd, bp):
    """cyberworld-tools, built where it is missing (over cyberworld-build)."""
    probe = cmd + ['image', 'inspect', IMAGE]
    if subprocess.call(probe, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL) == 0:
        return
    bp.ensure_image(bp.IMAGE)
    build = cmd + ['build', '-t', IMAGE, '-f', os.path.join(ROOT, 'docker', 'Dockerfile.tools'), os.path.join(ROOT, 'docker')]
    if subprocess.call(build) != 0:
        sys.exit(f'docker build of {IMAGE} failed')


def _relay(stream, out):
    """A stream's lines with the container's /src/ as the worktree's path."""
    host = ROOT.replace(os.sep, '/') + '/'
    reader = out
    for line in iter(stream.readline, b''):
        if reader is None:
            continue   # (no one reads on, `| head`: drained, or the container blocks on a full pipe for good)
        text = line.decode('utf-8', 'replace')
        text = re.sub(r'(?<![\w./])/src/', lambda _: host, text)
        try:
            reader.write(text.encode('utf-8'))   # (bytes: Windows' console code page would mangle the game's words)
            reader.flush()
        except OSError:
            reader = None
    stream.close()


def _run(args):
    p = subprocess.Popen(args, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    threads = [threading.Thread(target=_relay, args=(p.stdout, sys.stdout.buffer)),
               threading.Thread(target=_relay, args=(p.stderr, sys.stderr.buffer))]
    for t in threads:
        t.start()
    try:
        code = p.wait()
    except KeyboardInterrupt:
        p.terminate()
        code = p.wait()
    for t in threads:
        t.join()
    return code


def session_name(name):
    """The container a long-lived game NAME lives in: the worktree's and NAME's."""
    tree = hashlib.sha1(os.path.normcase(ROOT).encode()).hexdigest()[:8]
    return f'cw-play-{tree}-' + re.sub(r'[^A-Za-z0-9_.-]', '_', name)


def running(cmd, container):
    p = subprocess.run(cmd + ['inspect', '-f', '{{.State.Running}}', container], capture_output=True, text=True)
    return p.returncode == 0 and p.stdout.strip() == 'true'


def run(script, argv, session=None, need=False, stop=False):
    """`python3 script argv` in the container, its exit code; with `session`
    in game NAME's own container, made where it is not running (`need`: an
    exit instead, the game must be running; `stop`: removed after). A
    container made afresh starts with no game: an old one's pid file goes."""
    cmd, bp = docker()
    tool = ['python3', guest(os.path.abspath(script)), *[guest(a) for a in argv]]
    if session is None:
        ensure_image(cmd, bp)
        return _run(cmd + ['run', '--rm', '--init', '-u', user(), *mounts(), *environment(), '-w', workdir(), IMAGE, *tool])
    container = session_name(session)
    if not running(cmd, container):
        subprocess.run(cmd + ['rm', '-f', container], capture_output=True)
        pid = os.path.join(ROOT, '.build', 'play', session, 'pid')
        if os.path.exists(pid):
            os.remove(pid)
        if stop:
            print(f'stopped {session}')
            return 0
        if need:
            sys.exit(f'no game {session}: start it first (its container {container} is not running)')
        ensure_image(cmd, bp)
        made = subprocess.run(cmd + ['run', '-d', '--init', '--name', container, '-u', user(), *mounts(), *environment(),
                                     '-w', GUEST, IMAGE, 'sleep', 'infinity'], capture_output=True, text=True)
        if made.returncode:
            sys.exit(f'the container {container} did not start: {made.stderr.strip()}')
    code = _run(cmd + ['exec', '-u', user(), *environment(), '-w', workdir(), container, *tool])
    if stop:
        subprocess.run(cmd + ['rm', '-f', container], capture_output=True)
    return code
