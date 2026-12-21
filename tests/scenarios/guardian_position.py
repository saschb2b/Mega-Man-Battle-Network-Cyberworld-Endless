"""Agergo100's DiveMan and SpoutMan meetings (#1327, #1331).
Wait outside the arena, walk in and try to leave during both sides of
the conversation. The bridge is safe. The battle starts at the mark."""


def meeting(navi, seed, fast=False, facing=None):
    return dict(
        START=f'CYBERWORLD_STATE_POS=1 --scene emu --seed {seed} --run-depth 3 --guardian {navi} --dev quiet,onehit',
        STEPS=[
            ('do', 'wait 150; mash A 300; wait 20; by arena; wait 60'),
            ('repeat', 'press A; wait 40', 'chat=closed'),
            ('do', 'by arena; wait 10; hold AHEAD 8; wait 150'),
            ('expect', 'staging=off'),
            ('expect', 'chat=closed'),
            ('expect', 'known=no'),
            ('do', 'hold AHEAD' + ('+FAST 36' if fast else ' 65')),
            ('until', 'chat=open', 600),
            ('expect', 'met=beside'),
        ] + ([('expect', f'fieldbody={facing}')] if facing else []) + [
            ('keep', 'pos'),
            ('do', 'hold DOWN 45; hold LEFT+DOWN 12'),
            ('expect', 'met=beside'),
            ('same', 'pos'),
            ('do', 'press A; wait 12; hold UP+RIGHT 24'),
            ('expect', 'met=beside'),
            ('repeat', 'press A; wait 25', 'battle=guardian', 24),
        ])


MANY = {
    'diveman': meeting(13, 3),
    'spoutman': meeting(6, 2, fast=True),
    # GroundMan's treads and drill share the same facing (#1329).
    'groundman-left': meeting(9, 1, facing='left'),
    'groundman-right': meeting(9, 2, facing='right'),
}
