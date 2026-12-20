"""BN4 chips in a local NetBattle. Each GBA must receive the same
ten-bit hand and run the chip. Only the loadout is supplied. The deal,
the three picks and the Buster bug all come from Gregar itself."""

START = '--scene emu --dev quiet,arena,arenaseed=71,arenadelay=1,arenalag=0,arenaroll=7,arenabn4='
OPEN = [('until', 'arenamode=4', 1000), ('do', 'wait 35')]
OK = [('do', 'press START; wait 10; press A'), ('until', 'arenaphase=12', 720)]
# The Giga chip comes in the third hand. Take the five * chips each
# time, wait for the gauge, open the Custom screen again.
NEXT = [
    ('do', 'press A; press RIGHT; ' * 4 + 'press A'), ('expect', 'arenapicks=5'), *OK,
    ('until', 'arenagauge=16384', 900),
    ('repeat', 'press R; wait 10', 'arenamode=4', 30),
]
CHAIN = [
    *OPEN, ('expect', 'arenadeck~587/26'),
    ('repeat', 'press A; wait 10', 'arenapicks=1'), *OK,
    ('expect', 'arenahand0=587'), ('expect', 'arenahand1=587'),
    ('expect', 'arenabugs0~6/1 0/0'), ('expect', 'arenabugs1~6/1 0/0'),
    ('repeat', 'press A; wait 25', 'arenabugs0~6/1 6/1', 18),
    ('expect', 'arenabugs1~6/1 6/1'),
]


def darkneo(bass):
    return [
        *OPEN, *NEXT, *NEXT, ('expect', f'arenadeck~528/26 587/26 {bass}/5'),
        ('do', 'press A; press RIGHT; ' * 2 + 'press A'), ('expect', 'arenapicks=3'), *OK,
        ('expect', 'arenahand0=605'), ('expect', 'arenahand1=605'),
        ('repeat', 'press A; wait 25', 'arenanavi0=13', 24), ('expect', 'arenanavi1=13'),
        ('until', 'arenaresult=1', 1000),
    ]


def game(which, steps):
    return dict(START=START + str(which), NEEDS=('bn5', 'bn4'), STEPS=steps)


MANY = {'bugchain': game(1, CHAIN), 'bass': game(2, darkneo(301)), 'bassanly': game(3, darkneo(306))}
