"""Sample the game's native canvas and its final display, driven by the
same verified story. No game state, cartridge data or saves in the output."""
import base64
import io
from pathlib import Path
import shlex
import tempfile

import cw
import cw_pictures as pics
import play
import scenarios


def play_story(story, binary, display=None):
    """The remote pipe stops *between* frames. --screen-shot uses the
    zero-based frame being drawn. Schedule the display replay one earlier."""
    with tempfile.TemporaryDirectory(dir=Path(cw.ROOT) / '.build', prefix='ui-') as home:
        spec = 'CYBERWORLD_ONLINE_LOCAL=1 ' + story.start
        if story.start == 'launcher':
            # The launcher shows the save directory and fills the entire
            # window. Anchor that path at ~ and render at the requested
            # size directly so the frame includes the title and buttons.
            spec = f'HOME={shlex.quote(home)} ' + spec
            if not display:
                spec += ' --size 240x160'
        paths = []
        if display:
            paths = [Path(home) / f'd{i}.bmp' for i in range(len(display))]
            shots = ','.join(f'{at-1}:{play.short(p)}' for at, p in zip(display, paths))
            spec += f' --size 720x480 --screen-shot {shots}'
        scenarios.LIVE.add(home)
        try:
            route, screen = cw.begin(home, spec, seed=1, binary=binary, keep_bin=False)
            _, _, _, _, state = cw.batch(home, route or '', picture=False)
            if screen and not cw.condition(f'screen={screen}')(state):
                raise ValueError(f'route missed {screen}')
            kept = {}
            for step in story.setup():
                try:
                    state, _ = scenarios.step_run(home, step, state, kept)
                except scenarios.Failed as e:
                    raise ValueError(f'{step} · {e.args[0]}') from e
            if not cw.condition(story.expect)(state):
                key = story.expect.split('=')[0].split('~')[0]
                got = next((s for s in state.splitlines() if s.startswith(key + ' ')), 'missing')
                raise ValueError(f'expected {story.expect}, got {got}')
            first = int(scenarios.words(state, ['frame'])['frame'].split()[-1])
            times = [first + i * story.stride for i in range(story.frames)]
            if display:
                if times != display:
                    raise ValueError(f'display replay arrived at {first}, expected {display[0]}')
                if len(times) > 1:
                    cw.batch(home, f'wait {times[-1] - first}', picture=False)
                images = [pics.load(p) for p in paths]
                if any(im.size != (720, 480) for im in images):
                    raise ValueError('wrong display size')
            elif story.second:
                _, _, _, paths, _ = cw.batch(home, 'second', picture=False)
                images = [pics.load(p) for p in paths]
            else:
                commands = 'shot' + f'; wait {story.stride}; shot' * (story.frames - 1)
                _, _, shots, _, _ = cw.batch(home, commands)
                if [t for t, _ in shots] != times:
                    raise ValueError('wrong native sample times')
                images = [pics.game(pics.load(p)) for _, p in shots]
                if any(im.size != (240, 160) for im in images):
                    raise ValueError('wrong logical size')
            return times, images, int(scenarios.words(state, ['uidensity'])['uidensity'].split()[-1])
        finally:
            play.stop(home)
            scenarios.LIVE.discard(home)


def encoded(im):
    buf = io.BytesIO()
    im.save(buf, 'PNG', compress_level=3)
    return 'data:image/png;base64,' + base64.b64encode(buf.getvalue()).decode('ascii')


def capture(story, binary, reference=None, native=False):
    """Compare corresponding samples. A timing shift is reported separately."""
    old_times, old, _ = play_story(story, reference) if reference else (None, None, None)
    times, images, density = play_story(story, binary)
    views = {}
    for mode in (['second'] if story.second else ['native'] if native else ['native', 'display']):
        if mode == 'display':
            _, images, density = play_story(story, binary, times)
            if reference:
                _, old, _ = play_story(story, reference, old_times)
        view = dict(size=images[0].size, density=density, frames=[encoded(im) for im in images])
        if reference:
            # An unchanged sample can reuse the current image in the viewer.
            diffs = [0 if a == b else pics.difference(a, b)[0] for a, b in zip(old, images)]
            view.update(before=[encoded(im) if n else None for im, n in zip(old, diffs)], differences=diffs)
        views[mode] = view
    return dict(label=story.label, device=story.device, times=times, oldTimes=old_times,
                expect=story.expect, views=views)
