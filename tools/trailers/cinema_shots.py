"""A cinematic cut as a list (.claude/skills/trailer/cinematic.md): what is
seen, from which frame of its take, for how long, how the picture moves and
the few words on it. The picture (cinema.py) draws the list and the music
asks it when a shot begins, so a shot made longer moves both. The standard
library alone: a build reads the music's module without the picture's.

One frame is one of the game's, 60 a second. At 150 beats a minute a tick of
the score (trailer_music.py) is one frame too, a beat 24 and a bar 96."""
from dataclasses import dataclass

FPS = 60
BPM = 150


@dataclass(frozen=True)
class Shot:
    name: str
    frames: int                     # how long it is on
    take: str = ''                  # its take (cinema_takes.py); without one, black
    first: int = 0                  # the take's frame it begins with
    push: tuple = (6.35, 6.55)      # screen pixels a game pixel, at its start and its end (6.75: the whole height)
    drift: tuple = ((0, 0), (0, 0))  # where the picture's middle stands, in game pixels from the screen's
    fade: tuple = (0, 0)            # frames out of black, and into it
    label: str = ''                 # two or three words in the corner, on from its first frame to its last
    speed: float = 1.0              # the take's frames a frame (0.5: half as fast)
    hold: tuple = (0, 0)            # (a frame of its take, how long it stands there): a chat box waits for its reader
    says: tuple = ()                # its chat boxes, in the take's frames: (the first letter's, the last one's, and when it is gone)

    def shown(self, f):
        """The take's frame that frame f of the shot shows."""
        at, still = self.hold
        reached = round((at - self.first) / self.speed) if still else self.frames
        return self.first + int(self.speed * (f if f <= reached else max(reached, f - still)))


def starts(shots):
    """{name: the frame it begins on}, each name once."""
    out, at = {}, 0
    for s in shots:
        if s.name in out:
            raise SystemExit(f'two shots called {s.name}')
        out[s.name] = at
        at += s.frames
    return out


def length(shots):
    return sum(s.frames for s in shots)


def seconds(frame):
    return frame / FPS


def seen(shots, name, take_frame):
    """The cut's frame on which a shot shows a frame of its take: what a sound is laid on."""
    s = next(x for x in shots if x.name == name)
    stood = s.hold[1] if s.hold[1] and take_frame > s.hold[0] else 0
    return starts(shots)[name] + round((take_frame - s.first) / s.speed) + stood


READ = 24                           # frames a box stands with all its letters, at least: a beat


def boxes(shots):
    """Every chat box as the cut shows it: (its shot, the frame its first letter comes on, its last one's, the one it is gone on)."""
    out, at = [], starts(shots)
    for s in shots:
        begin, end = at[s.name], at[s.name] + s.frames
        for box in s.says:
            first, last, gone = (seen(shots, s.name, f) for f in box)
            if first < end:
                out.append((s, max(first, begin), last, min(gone, end)))
    return out


def unread(shots):
    """What is wrong with them: a box a cut catches half typed, or one gone before it can be read."""
    return [f'{s.name}: its box goes {gone - last} frames after its last letter' for s, _, last, gone in boxes(shots) if gone - last < READ]
