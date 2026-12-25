"""0.30.0's cut: the title, the shots in their order (cinema_shots.py) and
where its five parts begin. Frames are the game's, 60 a second; a beat of
the music is 24, a bar 96, and from the jack-in on every shot begins on a beat."""
from trailers.cinema_shots import Shot, length, starts

VERSION = '0.30.0'
TITLE = 'Lifeline'                     # the update's name, as the title card and the end card write it

NIGHT = [                              # one sound at a time: a lab, a promise, the ground, the dark
    Shot('black', 72),
    Shot('night', 232, 'night', 162, push=(6.3, 6.5), fade=(36, 0)),
    Shot('late', 236, 'night', 440, push=(6.5, 6.64)),                         # "You promised your boys breakfast."
    Shot('quake', 128, 'night', 938, push=(6.6, 6.7)),
    Shot('wall', 132, 'night', 1232, push=(6.35, 6.65), speed=1.45),
    Shot('line', 24, 'dark', 282, push=(6.65, 6.65), speed=0.5),
    Shot('out', 120, 'dark', 340, push=(6.6, 6.42)),                           # the city, block by block
    Shot('stars', 72, 'dark', 922, push=(6.42, 6.6), fade=(0, 18)),
    Shot('six', 62, 'morning', 138, push=(6.45, 6.52), fade=(18, 0)),
    Shot('wake', 122, 'morning', 354, push=(6.52, 6.66)),                      # "Lan! Wake up! It's your dad!"
]
DOWN = [                               # the way down, and how far it goes
    Shot('jack-in', 72, 'jack-in', 24, push=(6.5, 6.6)),
    Shot('plug', 216, 'jack-in', 176, push=(6.6, 6.74)),
    Shot('galaxy', 168, 'galaxy', 90, push=(6.74, 6.3)),
    Shot('nebula', 120, 'nebula', 40, push=(6.3, 6.6)),
    Shot('window', 96, 'window', 452, push=(6.35, 6.48)),                      # "I'm not waiting for him!"
    Shot('window-2', 96, 'window', 632, push=(6.48, 6.62)),
    Shot('ringing', 48, 'unknown', 176, push=(6.4, 6.46)),
    Shot('unknown', 120, 'unknown', 6, push=(6.46, 6.66)),
    Shot('gone', 24),
]
FRIENDS = [                            # who comes along
    Shot('nine', 96, 'nine', 300, push=(6.4, 6.55), hold=(376, 20)),           # "...We need someone who'll wait."
    Shot('bus', 96, 'bus', 20, push=(6.6, 6.45)),
    Shot('roll', 192, 'roll', 44, push=(6.3, 6.68)),
    Shot('stranger', 96, 'stranger', 300, push=(6.4, 6.52), hold=(374, 22)),   # "Who'd go THAT deep for a stranger?"
    Shot('club', 96, 'stranger', 382, push=(6.52, 6.64), speed=0.94),
    Shot('cafe', 96, 'cafe', 100, push=(6.6, 6.4)),
    Shot('gutsman', 96, 'gutsman', 146, push=(6.35, 6.6), speed=0.92),
    Shot('hammer', 96, 'hammer', 90, push=(6.5, 6.72)),
]
REST = [                               # the rest, quickly: two beats each
    Shot('train', 48, 'train', 104, push=(6.4, 6.6), label="ChargeMan's train"),
    Shot('lamp', 48, 'lamp', 48, push=(6.6, 6.4), label='Blackouts'),
    Shot('spirits', 48, 'spirits', 53, push=(6.4, 6.6), label='Restless spirits'),
    Shot('fire', 48, 'fire', 84, push=(6.6, 6.45), label='Firestorms'),
    Shot('cartridges', 48, 'cartridges', 8, push=(6.5, 6.6)),                  # (it says what it is)
    Shot('capsule', 48, 'capsule', 60, push=(6.6, 6.5), label='Your own songs'),
    Shot('starfish', 48, 'starfish', 39, push=(6.45, 6.6), label='Virus Pets'),
    Shot('keynote', 48, 'keynote', 351, push=(6.6, 6.5), label="SciLab's keynote"),
    Shot('dream', 96, 'dream', 0, push=(6.4, 6.6)),                            # (so does this one)
    Shot('light', 72, 'light', 6, push=(6.6, 6.6), speed=0.42),
    Shot('deep', 72, 'deep', 24, push=(6.5, 6.74)),
]
NAME = [                               # the title, and the room after it
    Shot('title', 216),
    Shot('five', 120, 'morning', 574, push=(6.5, 6.6), fade=(14, 16), hold=(640, 30)),     # "...Five more minutes..."
    Shot('end', 192),
]
PARTS = dict(night=NIGHT, down=DOWN, friends=FRIENDS, rest=REST, name=NAME)
SHOTS = [s for part in PARTS.values() for s in part]
AT = starts(SHOTS)
BEGINS = {name: AT[part[0].name] for name, part in PARTS.items()}
FRAMES = length(SHOTS)
