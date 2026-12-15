"""The chip archive (docs/game/meta/archive.md, issue #918): the archive's
Mr.Prog in Lan's HP lists the spares (copies past the folders') in codes
the archive lacks and takes the one picked out of the Pack, the folders
untouched; and once enough kinds are archived, the first layer's gift
offers a pack of them, every chip of it given."""

HOME = '--scene home --run-depth 7 --seed 3'
FREE = ('until', 'held=none', 600)
ARRIVED = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]
# (a Cannon B in the folder's first slot over its Cannon A, and one more in
# the pack: Cannon A and Cannon B both spares; the Prog's list looked at
# again within 120 frames)
SPARES = [('do', 'chip 1 B 1; wait 150'), ('expect', 'archive=prog kinds 0 pack 0 offers 2 1A 1B')]
# (in front of him, his talk paged to the list, its first chip picked
# until the Pack holds `left`, his word paged)
def send(left):
    return [
        ('do', 'place -144 84 3; wait 10'),
        ('repeat', 'press A; wait 40', f'chips={left}', 30),
        ('repeat', 'press A; wait 40', 'chat=closed', 10),
        FREE,
    ]


# (the first layer's gift talk paged to its pick screen, as layer_first.py's)
GIFT = [('until', 'talk=director', 600), ('repeat', 'press A; wait 20', 'pickat=1/3', 40), ('expect', 'screen=reward-pick')]


MANY = {
    'sends-a-spare': dict(
        GUARDS="A spare Cannon A sent: one copy fewer in the Pack, the folder as it was, the list down to Cannon B; then Cannon B too, and none left.",
        START=HOME,
        STEPS=ARRIVED + SPARES + [('keep', 'folder')] + send(31) + [
            ('expect', 'archive=prog kinds 0 pack 0 offers 1 1B'),
            ('same', 'folder'),
        ] + send(30) + [
            ('expect', 'archive=prog kinds 0 pack 0 offers 0'),
            ('same', 'folder'),
        ]),
    'no-spare-nothing-listed': dict(
        GUARDS="With every chip of the Pack in a folder, the Prog lists nothing to send.",
        START=HOME,
        STEPS=ARRIVED + [('expect', 'archive=prog kinds 0 pack 0 offers 0')],
    ),
    'gift-pack': dict(
        GUARDS="Thirty kinds archived: the first layer's gift offers a pack of two chips, and taking it gives both.",
        START='--scene emu --dev quiet,archive=30',
        STEPS=GIFT + [
            ('expect', 'chips=30'),
            ('repeat', 'press DOWN; wait 10', 'pickof=chip', 4),
            ('until', 'pickready=yes', 300),
            ('do', 'press A; wait 30'),
            ('until', 'chat=open', 300),
            ('repeat', 'press A; wait 30', 'held=none'),
            ('expect', 'chips=32'),
        ]),
}
