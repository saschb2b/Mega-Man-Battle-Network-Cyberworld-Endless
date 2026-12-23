"""Stay on the line (docs/game/friend-duties/stay-on-the-line.md). Somebody
lost hums on the night phone and the player follows with Roll's heart. A
call is remembered and paid once, whichever way it ends."""

FLAG = 'CYBERWORLD_FRIENDS=1 CYBERWORLD_STATE_POS=1 '
FREE = ('until', 'held=none', 600)
GEAR = 'hp zenny bugfrags folder chips'


def dive(depth, seed=2, dev=''):
    return f'{FLAG}--scene emu --seed {seed} --run-depth {depth} --dev quiet,friends=7{dev}'


# (B closes whatever the arrival has to say)
MEET = [('do', 'wait 190; mash B 400; wait 60'), ('repeat', 'mash B 65; wait 40', 'held=none', 30), FREE,
        ('expect', 'duty=Roll project 7')]
ASK = ('do', 'by patrol; wait 22; press A; wait 80')


def rows(n):
    return ('repeat', 'press A; wait 90', f'choice=1/{n}', 14)


def ring(row=1, of=2):
    return [ASK, rows(of), ('do', 'wait 30; ' + 'press DOWN; wait 20; ' * (row - 1) + 'press A; wait 24'), ('expect', 'dutystage=1')]


# Nobody can read the line for the scenario, so it goes by the state's word for it.
SING = [('repeat', 'hold UP 3', 'rollgo!=up', 60), ('repeat', 'hold DOWN 3', 'rollgo!=down', 60), ('repeat', 'wait 3', 'rollgo!=stay', 200)] * 260
HOME = [('until', 'roll~home', 300), ('until', 'dutystage=0', 1200)]
PICK = [('repeat', 'press A; wait 70', 'pick~friend', 14), ('do', 'wait 60')]
TAKE = [('do', 'press A; wait 60'), ('repeat', 'press A; wait 70', 'patrol~away', 14), FREE]
SAVE = [('do', 'press START; wait 40; press UP; wait 10; press A; wait 60'), ('expect', 'chat=open'),
        ('repeat', 'press A; wait 20', 'chat=closed', 40), FREE]
CONTINUE = [('restart', FLAG + '--scene title --dev quiet'), ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=continue'), ('repeat', 'press A; wait 40', 'scene=emu')]

MANY = {
    'sung': dict(
        GUARDS="Sing with a caller to the end. Quit before the thanks, CONTINUE and take Roll's chip once. She is gone after it.",
        START=dive(1), STEPS=MEET + ring() + [('expect', 'roll~who 0')] + SING + HOME + [
            ('expect', 'dutytimes=1 last 1 news 1'), ('expect', 'rollring~calls 0 again 0 known 1'), ('expect', 'emblems~[Every note]'),
            ('keep', GEAR),
        ] + PICK + [('expect', 'offers=chip:221'), ('expect', 'rollchip=221*'), ('same', GEAR)] + CONTINUE + PICK + [
            ('expect', 'offers=chip:221'), ('expect', 'dutytimes=1 last 1 news 1'), ('same', 'chips folder'),
        ] + TAKE + [('moved', 'chips', 1), ('expect', 'spares=1: 221*')] + SAVE + [('keep', GEAR)] + CONTINUE + [
            ('until', 'patrol~away', 1200), ('do', 'wait 200'), FREE, ('expect', 'patrol~away'), ('same', GEAR),
        ]),
    'heart': dict(
        GUARDS="The heart goes where the player leads it and nowhere else. The band and the light answer to the two of them.",
        START=dive(1), STEPS=MEET + ring() + [
            ('expect', 'rollcall~heart 90'), ('until', 'roll~sings', 300), ('do', 'wait 90'),
            ('expect', 'rollcall~heart 90'), ('expect', 'rollcall~light 0 helped 0'),
        ] + SING[:150] + [('expect', 'rollcall!~light 0 '), ('do', 'hold DOWN 90'), ('expect', 'rollcall~heart 106'), ('expect', 'rollcall~ on 0 ')]),
    'hung-up': dict(
        GUARDS="Leave a caller alone. Roll hums one bar for them, then the line goes dead. There is still a thank-you, and the same Navi rings again.",
        START=dive(1), STEPS=MEET + ring() + [
            ('keep', GEAR), ('until', 'rollcall~helped 1', 900), ('expect', 'roll~sings'),
            ('until', 'roll~dead', 900), ('until', 'dutystage=0', 600), ('expect', 'dutytimes=0 last 2 news 2'),
            ('expect', 'emblems!~[Every note]'),
        ] + CONTINUE + [
            ('repeat', 'press A; wait 70', 'patrol~away', 20), FREE, ('same', GEAR), ('expect', 'subchips~minienrg 1'), ('restart', dive(1, 3)),
        ] + MEET + [('expect', 'rollring~who 0 calls 1 again 1')]),
    'not-now': dict(
        GUARDS="No at the question costs nothing. No at the prize leaves Roll waiting with it.",
        START=dive(1), STEPS=MEET + [
            ('keep', GEAR), ASK, rows(2), ('do', 'press B; wait 60'), FREE, ('expect', 'patrol~duty'), ('expect', 'dutystage=0'),
            ('do', 'press A; wait 80'), rows(2), ('do', 'wait 30; press A; wait 24'), ('expect', 'dutystage=1'),
        ] + SING + HOME + PICK + [
            ('do', 'press B; wait 60'), FREE, ('expect', 'patrol~duty'), ('same', GEAR), ('do', 'press A; wait 80'),
        ] + PICK + [('expect', 'offers=chip:221')] + TAKE + [('moved', 'chips', 1)]),
    'patched-up': dict(
        GUARDS="Further down MegaMan can ask to be patched up instead of taking a chip.",
        START=dive(10, dev=',hp=300/20'), STEPS=MEET + [('expect', 'hp=20/300')] + ring(2, 3) + [
            ('expect', 'rollring~prize 2'), ('keep', 'chips folder zenny'),
        ] + SING + HOME + CONTINUE + [
            ('expect', 'hp=20/300'), ('repeat', 'press A; wait 70', 'patrol~away', 20), FREE, ('expect', 'hp=300/300'), ('same', 'chips folder zenny'),
        ]),
    'comes-late': dict(
        GUARDS="Further down she comes as a stronger chip, in a code it really has, and leaves his HP alone.",
        START=dive(10, dev=',hp=300/20'), STEPS=MEET + ring(1, 3) + [('expect', 'rollring~prize 1')] + SING + HOME + PICK + [
            ('expect', 'offers=chip:222'), ('expect', 'rollchip=222R'), ('keep', 'chips'),
        ] + TAKE + [('moved', 'chips', 1), ('expect', 'spares=1: 222R'), ('expect', 'hp=20/300')]),
    'gift-first': dict(
        GUARDS="Mr.Prog's Dive Gift or Roll, never both. With his in the bag she says thanks another way.",
        START=dive(1), STEPS=MEET + [
            ('do', 'by gift; wait 10; press A; wait 60'), ('repeat', 'press A; wait 60', 'pick~gift', 14), ('do', 'wait 60; press A; wait 60'),
            ('repeat', 'press A; wait 60', 'chat=closed', 14), FREE, ('keep', 'chips folder'),
        ] + ring() + SING + HOME + [('repeat', 'press A; wait 70', 'patrol~away', 20), FREE, ('same', 'chips folder')]),
}
