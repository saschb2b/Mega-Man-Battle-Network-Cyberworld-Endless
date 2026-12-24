"""A guardian remembers the form MegaMan beat him in, and names it when they
meet again ("Your TenguCross won't work twice!", guardian_lines.c): one of
Falzar's Crosses, and TenguCross apart from a Soul, which shares its form
in BN6's engine (RIVAL_FORM_TENGU, src/core/rivals.h). The autopilot walks
to his door and the run goes on from there without it, since it takes no
form by itself."""

DOOR = [
    ('until', 'battle=guardian', 6000),
    ('expect', 'guardianform=0'),
]


def again(dev):
    """CONTINUE at his door, by hand, to his battle's first Custom screen"""
    return [
        ('restart', f'--scene title --guardian 2 --dev {dev}'),
        ('repeat', 'press START; wait 40', 'title=menu'),
        ('expect', 'cursor=continue'),
        ('repeat', 'press A; wait 40', 'scene=emu'),
        ('repeat', 'mash A 30; wait 10', 'phase=custom', 120),
        ('expect', 'battle=guardian'),
        ('do', 'wait 60'),
    ]


FIGHT = [('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'), ('repeat', 'wait 10', 'custom>0', 60)]
# (a buster shot in each row: he jumps between them)
WON = [('repeat', 'mash B 30; press UP; mash B 30; press DOWN; mash B 30; press DOWN; mash B 30; press UP', 'phase=results', 12),
       ('repeat', 'mash A 30; wait 10', 'guardian~beaten', 60)]


def cross(n, name, kept):
    return dict(
        GUARDS=f'ElecMan beaten in {name}: his record keeps it, and the next run meets him with it.',
        START=f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 2 --setup short,0,0,0,{n} --dev onehit,quiet,god',
        STEPS=[*DOOR, *again('onehit,quiet,god'), ('do', 'press UP; wait 30; press A; wait 60'), *FIGHT, ('expect', f'form={name}'), *WON,
               ('expect', f'guardianform={kept}'),
               ('restart', f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 5 --run-depth 3 --guardian 2 --setup short,0,0,0,{n} --dev onehit,quiet,god'),
               ('until', 'staging=pose', 6000),
               ('expect', f'guardianform={kept}')])


MANY = {
    'tomahawkcross': cross(7, 'TomahawkCross', 7),
    'tengucross': cross(8, 'TenguCross', 0x20),
    'soul': dict(
        GUARDS="ElecMan beaten in ToadSoul, on TenguCross's form: his record keeps no Cross.",
        NEEDS=('bn5',),
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 2 --dev onehit,quiet,god,form=2,souls=0x20,folder=181',
        STEPS=[*DOOR, *again('onehit,quiet,god,form=2,souls=0x20,folder=181'),
               ('repeat', 'press A; wait 10', 'handpicks=1'), ('expect', 'unite=lit'),
               ('do', 'press START; wait 10; press DOWN; wait 10; press A'), ('until', 'unite=chosen', 600),
               ('do', 'press START; wait 10; press A'), ('until', 'united=12', 900),
               ('expect', 'form=TenguCross'), *WON, ('expect', 'guardianform=8')]),
}
