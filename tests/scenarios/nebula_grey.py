"""BN5's flame becomes the full boss before the title, facing MegaMan
from either approach. He holds his pose over the chat, is gone in battle
and sinks back into the flame before the crystal can appear."""

def meeting(seed, facing):
    return dict(
        NEEDS=('bn5',),
        START=f'CYBERWORLD_AUTOPILOT=1 --scene emu --run-depth 18 --seed {seed} --dev legend=22,quiet,god,onehit',
        STEPS=[
            ('until', 'staging=approach', 12000),
            ('expect', 'nebula=hidden'),
            ('repeat', 'wait 5', 'vignette=dark', 50),
            ('expect', 'nebula=hidden'),
            ('repeat', 'wait 5', f'nebula={facing}', 40),
            ('expect', 'staging=approach'),
            ('until', 'card=grand', 240),
            ('expect', 'met=beside'),
            ('expect', 'vignette=clear'),
            ('until', 'chat=open', 480),
            ('expect', f'nebula={facing}'),
            ('expect', 'camera=arena'),
            ('until', 'battle=guardian', 1500),
            ('expect', 'nebula=hidden'),
            ('until', 'guardian~beaten', 7000),
            ('repeat', 'wait 5', 'staging=logout', 200),
            ('expect', f'nebula={facing}'),
            ('expect', 'camera=arena'),
            ('repeat', 'wait 5', 'nebula=hidden', 20),
            ('expect', 'staging=logout'),
            ('until', 'data=fresh|data=waiting', 300),
            ('expect', 'vignette=clear'),
            ('expect', 'barrier=shut'),
            ('expect', 'camera=megaman'),
            ('until', 'exitpad=open', 4000),
            ('expect', 'barrier=open'),
        ])


MANY = {'left': meeting(2, 'left'), 'right': meeting(4, 'right')}
