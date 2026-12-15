"""Both approaches to each multipart boss. The actor faces MegaMan before
the title, stays through the chat, gives the battle its field and disappears
before the data arrives. Only Nebula Grey darkens the edges."""


def meeting(depth, seed, facing, legend=0, game=None):
    dev = (f'legend={legend},' if legend else '') + 'quiet,hp=1000,god,onehit'
    dark = [
        ('repeat', 'wait 5', 'vignette=dark', 50),
        ('expect', 'fieldbody=hidden'),
    ] if legend == 22 else []
    return dict(
        NEEDS=(game,) if game else (),
        START=f'CYBERWORLD_AUTOPILOT=1 --scene emu --run-depth {depth} --seed {seed} --dev {dev}',
        STEPS=[
            ('until', 'staging=approach', 18000),
            ('expect', 'fieldbody=hidden'),
            ('expect', 'vignette=clear'),
        ] + dark + [
            ('repeat', 'wait 5', f'fieldbody={facing}', 50),
            ('expect', 'staging=approach'),
            ('expect', 'vignette=dark' if legend == 22 else 'vignette=clear'),
            ('until', 'card=grand', 240),
            ('expect', 'met=beside'),
            ('expect', 'vignette=clear'),
            ('until', 'chat=open', 480),
            ('expect', f'fieldbody={facing}'),
            ('until', 'screen=battle', 1800),
            ('do', 'wait 4'),  # two field frames still belong to BN6's battle transition
            ('expect', 'fieldbody=hidden'),
            ('until', 'guardian~beaten', 10000),
            ('repeat', 'wait 4', 'staging=logout', 400),
            ('expect', f'fieldbody={facing}'),
            ('expect', 'camera=arena'),
            ('repeat', 'wait 4', 'fieldbody=hidden', 20),
            ('expect', 'staging=logout'),
            ('until', 'data=fresh|data=waiting', 300),
            ('expect', 'vignette=clear'),
            ('expect', 'barrier=shut'),
            ('expect', 'camera=megaman'),
            ('until', 'exitpad=open', 6000),
            ('expect', 'barrier=open'),
        ])


MANY = {}
for side, index in (('left', 0), ('right', 1)):
    MANY[f'grey-{side}'] = meeting(18, (2, 4)[index], side, 22, 'bn5')
    MANY[f'duo-{side}'] = meeting(18, (3, 4)[index], side, 58, 'bn4')
    MANY[f'gregar-{side}'] = meeting(19, (6, 2)[index], side)
    MANY[f'bass4-{side}'] = meeting(15, (3, 5)[index], side, 47, 'bn4')
    MANY[f'bass5-{side}'] = meeting(15, (2, 5)[index], side, 21, 'bn5')

# After a win Bass returns as SP. His next Net's record is XX. Their
# version bytes are 3 and 1, in that order. Duo SP's armour turns gold.
for depth, navi, name, palette in ((15, 47, 'BassSP', 7), (34, 47, 'BassXX', 9), (37, 58, 'Duo SP', 10)):
    MANY['bass4-left']['STEPS'] += [
        ('restart', f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth {depth} --dev legend={navi},quiet,god'),
        ('until', 'card=grand', 18000),
        ('expect', f'cardsays~{name}'),
        ('expect', f'fieldpalette={palette}'),
    ]
