"""Win with the field's green Mystery Data intact. A player froze on the
second RESULT against Catack and Armadill. Writing a folder entry there
doubled the chip code, sending O and P past the code texts and paying
Zenny for Q through *. Check both rewards and what reached the map."""


def battle(seed, wait, foes, reward, find, chips, zenny, *, gem=False, older=False):
    # Gentle keeps the area's own formations. Seed 34 has the reported
    # pair and the data naturally. One frame changes which prize BN6 draws
    # (so does a talk before it, with an update more or less in it: talk.c,
    # and so do the Undernet's lookouts: game=-1 leaves them out).
    area = 5 if older else 2
    dev = 'quiet,god,hp=1000,game=-1' + (',gem' if gem else '')
    return dict(
        START=f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed {seed} --net-biome {area} --run-depth 8 --setup endless,0,0,4 --dev {dev}',
        NEEDS=('bn5', 'bn4') if older else (),
        STEPS=[
            ('do', f'wait {wait}'),
            ('keep', 'chips zenny'),
            ('do', 'battle; wait 400; wipe'),  # finish before an attack breaks the data
            ('until', 'phase=results', 900),
            ('expect', f'enemynames={foes}'),
            ('expect', f'reward={reward}'),
            ('expect', f'gemreward={find}'),
            ('until', 'lastbattle=won', 900),
            ('expect', 'screen=map'),
            ('moved', 'chips', chips),
            ('moved', 'zenny', zenny),
        ],
    )


MANY = {
    'chip': battle(34, 419, 'Catack+Armadill', 'chip 123 L', 'chip 110 P', 2, 0),
    'zenny': battle(34, 426, 'Catack+Armadill', 'zenny 450', 'zenny 2560', 0, 3010),
    'other-foes': battle(5, 419, 'FgtrPlne+Puffy', 'chip 104 G', 'chip 151 O', 2, 0, gem=True),
    'star': battle(5, 416, 'FgtrPlne+Puffy', 'zenny 350', 'chip 191 *', 1, 350, gem=True),
    # Keep the BN5 prize and a BN4 chip above 511 in the same results.
    'wide': battle(11, 415, 'Skarab+ShakeyEX', 'chip 441 S', 'chip 567 *', 2, 0, gem=True, older=True),
}
