"""Home Away from Home. Additional shots and the visit to the Net Square.

The server and three games are local to the capture. Two friends standing
on the gems give the plaza its live signs. See tests/scenarios/online_square.py.
The third follows the floor lights into the ring.
"""
import build
import trailer_online as online
from trailers import v0_29_0_action as action
from trailers import v0_29_0_home as home


def promenade():
    gate = online.PAGED + '0:place 16 72 3,285:,'

    def player(name, script, film=False):
        return dict(name=name, script=gate + script, files={'netpass.ini': 'stamps=1\n'},
                    first=1380 if film else None, last=1940, frames=1941, bn5=False)

    return dict(seed=120, games=[
        player('mira', '0:place 212 44 3,420:'),
        player('dex', '0:place 20 -148 3,420:'),
        player('lan', '50:,48:DOWN+LEFT,35:,94:UP+RIGHT+B,95:,70:RIGHT,95:', True)])


def take(start, steps):
    script, (first, last) = build.n24_script(steps + '; shot')
    return start.split(), {}, script, first, last


EDIT = ('press START; wait 48; press A; wait 68; press A; wait 48; press A; wait 60; '
        'hold DOWN 136; shot; hold DOWN 49; wait 100')
TV = build.N24_ROOM + 'place -62 80 3; wait 10; hold DOWN 24; wait 300; place -44 -109 7; wait 20; shot; wait 280'
SIGNAL = '--scene emu --seed 4 --run-depth 5 --setup endless,0,0,0,0,5 --dev side=5,crosstalk=2'
PAD = ('wait 150; mash A 300; wait 60; shot; hold DOWN 43; hold RIGHT 21; wait 26; '
       'press A; wait 70; hold UP 33; wait 4; hold DOWN+LEFT 211; wait 36')
EXTRA = {
    'vp-folder': home.take(home.DEN + home.TEAM + EDIT),
    'living-room': take('--scene town --seed 2', TV),
    'signals': take(SIGNAL, PAD),
}
SCENES = {**home.SCENES, **action.SCENES, **EXTRA}
BN6_ONLY = home.BN6_ONLY + action.BN6_ONLY + tuple(EXTRA)
MARKS = {'promenade-lan': 94, 'living-room': 65, 'vp-folder': 18, 'signals': 12}
