"""A partner's chip must carry its own power on the shared field. The lead
has 100 HP, each partner has 73. Both have the same chip in hand."""


def shared(chip, lead, partner, needs=(), count=2, later=None):
    powers = ' '.join(f'{seat}:{partner}' for seat in range(1, count))
    return dict(
        START=f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --dev quiet,folder={chip},partycore={count},partybot=1,partyhp=73',
        NEEDS=needs, GUARDS=f'Chip {chip} at 100 HP for the lead and 73 HP for each partner',
        STEPS=[
            ('until', 'partycustom=chips', 3000),
            ('until', f'partyhand~1:{chip}', 1600),
            ('do', 'wait 30'),
            ('expect', f'partyhand~0:{chip}'),
            ('expect', f'partyhand~1:{chip}'),
            ('expect', 'mark0~hp 100 '),
            ('expect', 'mark1~hp 73 '),
            # (one that grows with the Custom gauge, a point in four frames or twelve: how far it is by now hangs on the walk to the battle)
            ('repeat', 'wait 1', f'partypower=0:{lead} {powers}', 40) if later else ('expect', f'partypower=0:{lead} {powers}'),
        ] + ([
            ('do', 'wait 50'),
            ('repeat', 'wait 1', f'partypower=0:{later} 1:{later}', 60),
        ] if later else []))


BOTH = ('bn4', 'bn5')
MANY = {
    'numberball': shared(138, 0, 73),
    'muramasa': shared(85, 0, 27),
    'numbrbl1': shared(683, 0, 73, BOTH),
    'numbrbl2': shared(684, 0, 73, BOTH),
    'numbrbl3': shared(685, 0, 73, BOTH, 4),
    'drkcanon': shared(695, 0, 27, BOTH),
    'custswrd': shared(430, 11, 11, BOTH, later=16),
    'cusvolt': shared(474, 12, 12, BOTH, later=28),
    'sp': shared(516, 80, 80, BOTH),
    'plain': shared(1, 40, 40),
}
