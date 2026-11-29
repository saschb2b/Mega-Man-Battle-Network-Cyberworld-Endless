"""The Undernet's door and what lies behind it (docs/GUIDE.md, Places to
find; docs/game/bosses/super-bosses.md; docs/game/ways-on.md): the Undernet's
way at a layer's exit pad taken and left, the Undernet's layer and its exit a layer deeper on the run's
own; its golden gate shut without three ScrtData, opened and refused with
them; the Secret Area behind it, its guardian beaten, and its exit back
to the run's own layers."""

ARRIVE = [('do', 'wait 150; mash A 300; wait 20'), ('repeat', 'mash A 60; wait 30', 'chat=closed')]
# (a question of the run's own starts on No: LEFT goes round to Yes)
YES = 'press LEFT; press A; wait 20'
NO = 'press A; wait 20'
# (the golden gate's starts on Yes while no super boss is known behind it, and on No once Bass waits there)
OTHER = 'press LEFT; press A; wait 20'
FIRST = 'press A; wait 20'
# (the run quit and continued with the autopilot, which walks to the exit pad; quiet: no random battles)
CONTINUE = [
    ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene title --dev quiet'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 2400),
]
# (the exit pad of a layer that forks, stepped on: the ROUTE panel up, its second row the Undernet's)
PANEL = [('do', 'by exit; wait 2'), ('until', 'ways=up', 300), ('expect', 'waykinds=line undernet')]
TAKE = [('until', 'wayready=yes', 200), ('repeat', 'press A; wait 30', 'ways=none', 10)]
# (act 2's first layer: its exit pad forks; Liberation and the Glitch layer off, so its second row is the Undernet's)
WARP = '--scene emu --seed 9 --run-depth 4 --setup endless,0,0,0,0,5 --dev quiet'
# (a run begun on the Undernet's layer, its golden gate there)
UNDERNET = '--scene emu --seed 9 --run-depth 4 --dev quiet,side=1'

MANY = {
    'warp-taken': dict(
        GUARDS="The Undernet's row on the exit pad's panel: the Undernet's layer in the act's second layer's place, its golden "
               "gate there; a quit and CONTINUE keeps it; its exit leads to the guardian's layer, on the run's own.",
        START=WARP,
        STEPS=[
            *ARRIVE,
            ('expect', 'darkwarp=here'),
            ('expect', 'sidelayer=none'),
            ('expect', 'layer=4'),
            ('expect', 'area!=the Undernet'),
            *PANEL,
            ('do', 'press DOWN; wait 10'),
            ('expect', 'wayrow=1'),
            *TAKE,
            ('until', 'sidelayer=undernet', 600),
            ('until', 'chat=open', 1200),             # the Undernet's arrival
            ('repeat', 'mash A 60; wait 30', 'chat=closed'),
            ('until', 'screen=map', 600),
            ('expect', 'layer=5'),
            ('expect', 'area=the Undernet'),
            ('expect', 'goldgate=here'),
            *CONTINUE,
            ('expect', 'sidelayer=undernet'),
            ('expect', 'area=the Undernet'),
            ('until', 'layer=6', 20000),              # the autopilot to its exit
            ('expect', 'sidelayer=none'),
            ('expect', 'area!=the Undernet'),
        ]),
    'warp-refused': dict(
        GUARDS="The panel left with B, twice: MegaMan stays on the run's layer; a CONTINUE and the autopilot take its own way on.",
        START=WARP,
        STEPS=[
            *ARRIVE,
            *PANEL,
            ('do', 'press B; wait 60'),
            ('expect', 'ways=none'),
            ('expect', 'sidelayer=none'),
            ('do', 'by exitside; wait 30'),
            *PANEL,
            ('do', 'press B; wait 120'),
            ('expect', 'sidelayer=none'),
            ('expect', 'darkwarp=here'),
            ('expect', 'screen=map'),
            *CONTINUE,
            ('until', 'layer=5', 20000),
            ('expect', 'sidelayer=none'),
        ]),
    'gate-shut': dict(
        GUARDS="The golden gate without three ScrtData: its words, no way in.",
        START=UNDERNET + ' --talk gate:800',
        STEPS=[
            *ARRIVE,
            ('expect', 'goldgate=here'),
            ('expect', 'scrtdata=0'),
            ('until', 'chat=open', 900),
            ('repeat', FIRST, 'chat=closed', 30),     # no question: its words alone
            ('do', 'wait 120'),
            ('expect', 'sidelayer=undernet'),
            ('expect', 'screen=map'),
        ]),
    'gate-refused': dict(
        GUARDS="The golden gate's No with three ScrtData held: they are kept, MegaMan stays in the Undernet.",
        START=UNDERNET + ' --talk scrtdata:600,gate:800',
        STEPS=[
            *ARRIVE,
            ('until', 'scrtdata=3', 900),
            ('until', 'chat=open', 900),
            ('repeat', OTHER, 'chat=closed', 30),     # No
            ('do', 'wait 120'),
            ('expect', 'sidelayer=undernet'),
            ('expect', 'scrtdata=3'),
        ]),
    'gate-bass-refused': dict(
        GUARDS="With the title's S held Bass waits behind the golden gate, and its question starts on No: an A paged "
               'through its words opens nothing.',
        START=UNDERNET + ' --marks 08 --talk scrtdata:600,gate:800',
        STEPS=[
            *ARRIVE,
            ('until', 'scrtdata=3', 900),
            ('until', 'chat=open', 900),
            ('repeat', FIRST, 'chat=closed', 30),     # No, the cursor's own
            ('do', 'wait 120'),
            ('expect', 'sidelayer=undernet'),
            ('expect', 'scrtdata=3'),
        ]),
    'gate-opened': dict(
        GUARDS="The golden gate's Yes with three ScrtData: the Secret Area at the same depth, a guardian waiting in it.",
        START=UNDERNET + ' --talk scrtdata:600,gate:800',
        STEPS=[
            *ARRIVE,
            ('until', 'scrtdata=3', 900),
            ('until', 'chat=open', 900),
            ('repeat', FIRST, 'sidelayer=secret', 30),   # Yes, the cursor's own
            ('until', 'chat=open', 1200),             # the Secret Area's arrival
            ('repeat', 'mash A 60; wait 30', 'chat=closed'),
            ('until', 'screen=map', 600),
            ('expect', 'layer=4'),
            ('expect', 'area~Secret'),
            ('expect', 'guardian~waiting'),
            ('expect', 'goldgate=none'),
        ]),
    'secret-area-cleared': dict(
        GUARDS="The Secret Area's guardian beaten and its Guardian Data taken, by the autopilot: its exit leads a layer "
               "deeper, back on the run's own layers.",
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 9 --run-depth 4 --dev quiet,god,onehit,hp=1000,side=2',
        STEPS=[
            ('expect', 'sidelayer=secret'),
            ('until', 'guardian~fighting', 12000),
            ('until', 'guardian~done', 12000),
            ('until', 'layer=5', 12000),
            ('expect', 'sidelayer=none'),
            ('expect', 'area!=the Secret Area'),
        ]),
}
