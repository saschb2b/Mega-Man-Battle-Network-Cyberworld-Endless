"""Deleted by a guardian: the title's summary names him and where, and
that first fight's battle data is learned; the next run knows him from
its first frame (named in the state, where a first profile reads a
strong signal, "???"), and a second deletion by him teaches nothing
new. The first loss already lets the Lab copy his version."""

# (fragile: his first hit deletes MegaMan; quiet: no battle on the way)
START = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev fragile,quiet'

# from a guardian's fight to the title, the summary's two pages read
LOST = [
    ('until', 'battle=guardian', 4000),
    ('until', 'scene=title', 8000),
    ('expect', 'title=summary'),
    ('expect', 'ended=deleted'),
    ('expect', 'cause=by HeatMan in Seaside Area'),
    ('expect', 'navis=0'),
    ('expect', 'reached=3'),
]

STEPS = [
    ('expect', 'guardian=??? waiting'),
    ('expect', 'known=no'),
    *LOST,
    ('expect', 'learned=HeatMan'),            # the first fight: his battle data
    ('repeat', 'press A; wait 40', 'page=records'),
    ('repeat', 'press A; wait 40', 'title=start'),
    # The Lab opens on the profile's real roster (no lab all). The only
    # encounter was HeatMan V1, lost on the first attempt.
    ('restart', '--scene home --run-depth 7 --seed 3'),
    ('until', 'chat=open', 900),
    ('repeat', 'mash A 60', 'chat=closed', 20),
    ('until', 'held=none', 600),
    ('do', 'lab open; wait 60; press RIGHT; wait 20; press A; wait 20; press A; wait 60; shot'),
    ('expect', 'lab=builder page foes foes 1 last none'),
    ('expect', 'labcopy=navi 1 versions 01 wins 0'),
    ('do', 'press START; wait 60'),
    ('until', 'turn=1', 600),
    ('expect', 'lab=fighting'),
    ('do', 'wait 60; shot'),
    ('expect', 'lab=fighting'),
    # the next run, dropped in before his arena again
    ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev fragile,quiet'),
    ('expect', 'guardian=HeatMan waiting'),   # known: named before he is met
    ('expect', 'known=yes'),
    ('until', 'staging=approach', 3000),
    ('repeat', 'wait 5', 'staging=pose', 24),
    ('expect', 'barrier=shut'),
    ('repeat', 'wait 5', 'chat=open', 20),   # shorter title on a rematch
    *LOST,
    ('expect', 'learned=none'),               # nothing new the second time
]
