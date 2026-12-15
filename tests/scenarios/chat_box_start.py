"""Issue #1017: a button held through a chat leaves BN6's chat box drawn.
START held on the map switches BG0 off (the map label kept out of the
field the PET menu stands on, pet_menu_label), and BG0 holds the chat box
too: held through the archive Mr.Prog's talk in Lan's HP, the box went and
his mugshot and words stood on the floor. In a chat START opens no PET, so
BG0 stays drawn; SELECT held the same. Off the chat, START held still
hides the label as before."""

HOME = '--scene home --run-depth 7 --seed 3'
FREE = ('until', 'held=none', 600)
ARRIVED = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]
# (in front of the archive's Mr.Prog, his talk open: home_archive.py's spot)
TALK = [('do', 'place -144 84 3; wait 10'), ('do', 'press A; wait 40'), ('expect', 'chat=open')]

MANY = {
    'start-held': dict(
        GUARDS="START held through the archive Prog's talk: BG0, his chat box's layer, stays drawn.",
        START=HOME,
        STEPS=ARRIVED + TALK + [
            ('do', 'hold START 30'),
            ('expect', 'chat=open'),
            ('expect', 'bg0=shown'),
        ]),
    'select-held': dict(
        GUARDS="SELECT held through the archive Prog's talk: BG0 stays drawn.",
        START=HOME,
        STEPS=ARRIVED + TALK + [
            ('do', 'hold SELECT 30'),
            ('expect', 'chat=open'),
            ('expect', 'bg0=shown'),
        ]),
    'start-held-on-the-map': dict(
        GUARDS="START held on the map, no chat: BG0 off for the PET menu's field, as before.",
        START=HOME,
        STEPS=ARRIVED + [
            ('do', 'hold START 1'),
            ('expect', 'bg0=hidden'),
        ]),
}
