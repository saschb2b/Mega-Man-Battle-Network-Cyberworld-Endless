"""0.30.0's cut: the title, the shots in their order (cinema_shots.py) and
where its parts begin. Frames are the game's, 60 a second; a beat of the
music is 24, a bar 96, and from the jack-in on every shot begins on a beat."""
from trailers.cinema_shots import Shot, length, starts

VERSION = '0.30.0'
TITLE = 'Lifeline'                     # the update's name (the owner, 25 December: "lifeline is good")

NAME = [                               # the logo and the name over the Net: he runs, and beams out as it rings away
    Shot('name', 192, 'net', 38, push=(5.5, 5.7), drift=((0, 18), (0, 14.5))),
]
NIGHT = [                              # one sound at a time: a lab, a promise, the ground, the dark
    Shot('night', 192, 'night', 186, push=(6.3, 6.5), fade=(30, 0)),
    Shot('late', 216, 'night', 448, push=(6.5, 6.64), says=((453, 492, 579), (580, 613, 693))),    # "You promised your boys breakfast."
    Shot('quake', 120, 'night', 938, push=(6.6, 6.7), says=((977, 993, 1103),)),
    Shot('wall', 120, 'night', 1232, push=(6.35, 6.65), speed=1.55),
    Shot('line', 24, 'dark', 282, push=(6.65, 6.65), speed=0.5),
    Shot('out', 96, 'dark', 340, push=(6.6, 6.42)),                            # the city, block by block
    Shot('stars', 48, 'dark', 922, push=(6.42, 6.55), fade=(0, 18)),
    Shot('six', 48, 'morning', 146, push=(6.45, 6.52), fade=(14, 0)),
    Shot('wake', 96, 'morning', 392, push=(6.52, 6.66), says=((397, 420, 525),)),                  # "Lan! Wake up! It's your dad!"
]
DOWN = [                               # the way down, and how far it goes
    Shot('jack-in', 72, 'jack-in', 20, push=(6.5, 6.6), says=((20, 66, 97),)),
    Shot('plug', 24, 'jack-in', 192, push=(6.6, 6.7)),
    Shot('dive', 96, 'jack-in', 216, push=(6.3, 6.6), speed=0.875),
    Shot('face', 96, 'jack-in', 300, push=(6.6, 6.72)),
    Shot('endless', 96, 'endless', 15, push=(6.4, 6.55), says=((19, 86, 169),)),                   # "Whoa... So this is the Endless Net."
    Shot('galaxy', 192, 'galaxy', 12, push=(6.74, 6.3)),
    Shot('nebula', 96, 'nebula', 183, push=(6.3, 6.6)),
    Shot('fight', 48, 'burner', 145, push=(6.6, 6.52)),
    Shot('strike', 48, 'giga', 22, push=(6.45, 6.6)),
    Shot('window', 72, 'window', 226, push=(6.35, 6.45), says=((226, 260, 377),)),                 # "...Is Dad home yet?"
    Shot('window-2', 72, 'window', 469, push=(6.45, 6.55), says=((469, 512, 563),)),               # "Not yet. Go to bed,Lan."
    Shot('asleep', 96, 'window', 1192, push=(6.55, 6.72), says=((1197, 1229, 1373),)),             # "...Good night,Lan."
    Shot('ringing', 48, 'unknown', 176, push=(6.4, 6.46)),
    Shot('unknown', 72, 'unknown', 4, push=(6.46, 6.6), says=((4, 44, 167),)),
    Shot('gone', 24),
]
FRIENDS = [                            # who comes along
    Shot('help', 96, 'call', 785, push=(6.35, 6.45), says=((785, 842, 925),)),                     # "Someone keeps calling for help."
    Shot('hang', 96, 'call', 927, push=(6.45, 6.55), says=((927, 990, 1067),)),                    # "They hang up before we can answer."
    Shot('stay', 96, 'call', 1639, push=(6.55, 6.72), says=((1639, 1676, 1781),)),                 # "I'll stay on the line!"
    Shot('roll', 192, 'roll', 44, push=(6.3, 6.68)),
    Shot('stranger', 96, 'stranger', 300, push=(6.4, 6.52), hold=(374, 22), says=((293, 358, 381),)),    # "Who'd go THAT deep for a stranger?"
    Shot('club', 96, 'stranger', 382, push=(6.52, 6.64), speed=0.94, says=((383, 413, 475),)),
    Shot('cafe', 96, 'cafe', 100, push=(6.6, 6.4)),
    Shot('gutsman', 96, 'gutsman', 146, push=(6.35, 6.6), speed=0.92, says=((145, 200, 235),)),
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
    Shot('meteor', 24, 'meteor', 0, push=(6.6, 6.62)),
    Shot('volcano', 24, 'volcano', 28, push=(6.62, 6.64)),
    Shot('beast', 48, 'beast', 116, push=(6.64, 6.7), speed=0.75),             # (its two white flashes on the bar's last two hits)
]
CLIMAX = [                             # one small light, the fall, the name, and the room after it
    Shot('light', 72, 'light', 6, push=(6.6, 6.6), speed=0.42),
    Shot('breath', 24),
    Shot('deep', 96, 'deep', 0, push=(6.5, 6.74)),
    Shot('title', 240),
    Shot('five', 144, 'morning', 574, push=(6.5, 6.6), fade=(14, 16), hold=(640, 54), says=((589, 624, 645),)),    # "...Five more minutes..."
    Shot('coffee', 384, 'counter', 0, push=(6.6, 6.74), drift=((-25, 0), (-22, 0)), fade=(16, 14)),       # (the maker's note beside it)
    Shot('end', 192),
]
PARTS = dict(name=NAME, night=NIGHT, down=DOWN, friends=FRIENDS, rest=REST, climax=CLIMAX)
SHOTS = [s for part in PARTS.values() for s in part]
AT = starts(SHOTS)
BEGINS = {name: AT[part[0].name] for name, part in PARTS.items()}
FRAMES = length(SHOTS)
