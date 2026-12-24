"""SciLab's keynote (docs/game/keynote.md): its mail comes once a first run
is over and MegaMan is out on the Net, on a new run and in one that goes
on, the Data Capsule opens the show, and the game stands afterwards as it
stood. It is told of till it has been seen, three starts at most, then lies
in E-Mail for good: there it plays again as its letter is closed."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scenarios_online as online  # noqa: E402
from home_jackin import FREE, JACK_IN  # noqa: E402
from home_pet import CONTINUE, PET, entry, left_on  # noqa: E402

ON = 'CYBERWORLD_KEYNOTE=on CYBERWORLD_STATE_POS=1 '
TITLE = ON + '--scene title --dev quiet'
FIRST = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 3 --run-depth 2 --dev quiet'
LAYER = FIRST + ',runs=1'   # (a run behind them: the mail waits for the first one's end)
HELD = 'pos hp zenny bugfrags folder chips subchips'
HOME, NET = HELD + ' megaman place portals ahead', HELD + ' layer area'

NEW_GAME = [
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('repeat', 'press UP; wait 10', 'cursor=new', 4),
    ('repeat', 'press A; wait 40', 'title=setup|title=leaving|scene=emu'),
    ('repeat', 'press START; wait 60', 'scene=emu'),
    ('until', "place=Lan's Room", 2000),
    ('do', 'wait 40; mash A 460; wait 30'), FREE,               # Dad's call paged
]
# a run quit on its first layer, its words paged: the save of a version without the keynote
OLD_SAVE = [('do', 'wait 150; mash A 300; wait 20'), ('repeat', 'mash A 60; wait 30', 'chat=closed'), ('until', 'screen=map', 600),
            ('expect', 'mail=3 unread 3')]
# the PET rings and MegaMan tells whose mail it is, then the capsule offers it
RINGS = [('until', 'chat=open', 1500), ('expect', 'keynotemail=told 0 seen 0 due'), ('repeat', 'mash A 60; wait 20', 'capsule~news mail', 20)]
OPENS = [('do', 'press CAPSULE; wait 20'), ('until', 'screen=keynote', 60)]
# in the hall START leaves the show; or A pages all of it
SKIPPED = [('until', 'keynote~3 ', 900), ('do', 'wait 200; press START'), ('until', 'screen!=keynote', 60), ('do', 'wait 30')]
WATCHED = [('until', 'keynote~3 ', 900), ('repeat', 'mash A 120', 'screen!=keynote', 120), ('do', 'wait 30')]
SEEN = ('expect', 'keynotemail~seen 1 quiet')
NOTHING_SAID = [('do', 'wait 500'), ('expect', 'chat=closed'), ('expect', 'capsule!~mail')]


def letter(row):
    """E-Mail opened from the PET's menu, the letter in that row read and closed."""
    return [('do', entry('mail')), ('expect', 'screen=mail'), ('do', 'press DOWN; wait 12; ' * row + 'wait 10'),
            ('repeat', 'press A; wait 40', 'screen=keynote', 12)]


MANY = {
    'first-run': dict(
        GUARDS="A profile's first run has no mail of the keynote, not on CONTINUE either: the night of the blackout is behind it. The run after "
               "it, lost on its second act, has it.",
        START=FIRST,
        STEPS=OLD_SAVE + [('restart', TITLE), *CONTINUE, *NOTHING_SAID, ('expect', 'keynotemail=told 0 seen 0 quiet'), ('expect', 'mail=3 unread 3'),
            ('restart', ON + 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 4 --dev fragile'), ('until', 'title=summary', 14000),
            ('restart', TITLE)] + NEW_GAME + JACK_IN[:2] + RINGS + [('until', 'keynotemail=told 1 seen 0 quiet', 900)]),
    'new-game': dict(
        GUARDS="NEW GAME, the jack-in and Lan's HP's greeting: the PET rings, MegaMan has mail, the capsule's button opens the "
               "keynote, and all of it watched leaves home, MegaMan's place and the run as they were.",
        START=TITLE + ',runs=1',
        STEPS=NEW_GAME + JACK_IN[:2] + RINGS + [('keep', HOME)] + OPENS + WATCHED + [
            ('same', HOME), SEEN, ('expect', 'held=none'), ('expect', 'mail=1 unread 0'),
            ('do', 'hold UP+RIGHT 30; wait 5'), ('expect', "place=Lan's HP"),
        ]),
    'old-save': dict(
        GUARDS="CONTINUE of a run saved before there was a keynote: its mail comes on the layer, START leaves the show, the run "
               "goes on where it stood, and it is told of no more; its letter in E-Mail, closed, plays it again and leaves the list open.",
        START=LAYER,
        STEPS=OLD_SAVE + [('restart', TITLE), *CONTINUE] + RINGS + [('keep', NET)] + OPENS + SKIPPED + [
            ('expect', 'screen=map'), ('same', NET), SEEN, ('expect', 'mail=4 unread 3'),
            ('restart', TITLE), *CONTINUE, ('same', NET), *NOTHING_SAID, SEEN, ('expect', 'mail=4 unread 3'),
            ('do', 'press START; wait 40'), *letter(3), *SKIPPED,       # (the lab's own are put first on a layer)
            ('expect', 'screen=mail'), ('repeat', 'press B; wait 40', 'screen=map'), ('same', NET),
        ]),
    'not-watched': dict(
        GUARDS="The keynote's mail left unwatched: the next two starts the capsule alone offers it, then nothing does, and the mail "
               "waits in E-Mail, NEW.",
        START=LAYER,
        STEPS=OLD_SAVE + [('restart', TITLE), *CONTINUE] + RINGS + [('until', 'keynotemail=told 1 seen 0 quiet', 900)] + [
            step for told in (2, 3) for step in (
                ('restart', TITLE), *CONTINUE, ('until', 'capsule~news mail', 900), ('expect', 'chat=closed'),
                ('until', f'keynotemail=told {told} seen 0 quiet', 900))] + [
            ('restart', TITLE), *CONTINUE, *NOTHING_SAID, ('expect', 'keynotemail=told 3 seen 0 quiet'), ('expect', 'mail=4 unread 4'),
        ]),
    'next-run': dict(
        GUARDS="The keynote seen in one run: the next one's mail is in Lan's E-Mail from the start, read, nobody tells of it in "
               "Lan's HP; its letter closed in Lan's room plays the show, and Lan stands there as before.",
        START=LAYER,
        STEPS=OLD_SAVE + [('restart', TITLE), *CONTINUE] + RINGS + OPENS + SKIPPED + [('restart', TITLE)] + NEW_GAME + [
            ('expect', 'mail=1 unread 0'), ('keep', HOME), ('do', 'press START; wait 40'), *letter(0), *SKIPPED,
            ('expect', 'screen=mail'), ('repeat', 'press B; wait 40', 'screen=town'), ('same', HOME)] + JACK_IN + [
            ('until', 'held=none', 900), *NOTHING_SAID, SEEN, ('expect', "place=Lan's HP"),
        ]),
    'quit-in-the-hall': dict(
        GUARDS="The game quit, and reset by its chord, in the middle of the keynote: CONTINUE each time has the run where it was, and the mail is told of no more.",
        START=LAYER,
        STEPS=OLD_SAVE + [('restart', TITLE), *CONTINUE] + RINGS + [('keep', NET)] + OPENS + [
            ('until', 'keynote~3 ', 900), ('do', 'mash A 600'), ('expect', 'screen=keynote'),
            ('restart', TITLE), *CONTINUE, ('same', NET), *NOTHING_SAID, SEEN, ('expect', 'mail=4 unread 3'),
            ('do', 'press START; wait 40'), *letter(3), ('until', 'keynote~3 ', 900), ('do', 'mash A 600'), ('expect', 'screen=keynote'),
            ('do', 'hold A+B+SELECT+START 10; wait 30'), ('until', 'scene=title', 600), *CONTINUE, ('same', NET), *NOTHING_SAID, SEEN,
        ]),
    'in-the-square': dict(
        GUARDS="Its letter closed in the Net Square, where the others go on: a note sends Lan home for it and the PET stays open; the "
               "same letter closed in Lan's HP plays it.",
        NEEDS=online.NEEDS, SERVER=True,
        START=ON + online.HOME,
        STEPS=online.course(
            online.paged(), ('do', 'keynote mail'), RINGS, ('until', 'keynotemail=told 1 seen 0 quiet', 900),
            online.into_square()[2:], ('repeat', 'press START; wait 40', 'visit=pet', 6),
            ('do', 'press DOWN; ' * 4 + 'press A; wait 60'), ('expect', 'screen=mail'),   # (BN6's own rows alone there)
            ('repeat', 'press A; wait 40', 'squarenote=Watch it back home', 12),
            ('expect', 'visit=pet'), ('expect', 'screen=mail'),
            ('repeat', 'press B; wait 45', 'visit=square', 8),
            online.home_again(), ('expect', 'keynotemail=told 1 seen 0 quiet'),
            ('do', 'press START; wait 40'), letter(0), SKIPPED, SEEN,
        )),
    'over-a-song': dict(
        GUARDS="A Jukebox song on the layer rests while the keynote plays and goes on after it, the run's as before.",
        START=LAYER + ',recordings',
        FILES=left_on('0 13'),
        STEPS=OLD_SAVE + [('restart', TITLE + ',recordings'), *CONTINUE, ('until', 'runmusic=bn6:13 plays', 600)] + RINGS + [('keep', NET)] + OPENS + [
            ('until', 'keynote~3 ', 900), ('do', 'wait 60'), ('expect', 'runmusic!~plays')] + SKIPPED + [
            ('same', NET), ('until', 'runmusic=bn6:13 plays', 120), SEEN,
        ]),
    'over-a-ds-song': dict(
        GUARDS="A layer's song of Double Team DS, on the DS's own driver: gone while the keynote plays, on again after it.",
        START=LAYER + ' --net-biome x0', NEEDS=('bn5',),
        STEPS=OLD_SAVE[:3] + [
            ('expect', 'dsmusic~13 plays'), ('keep', NET), ('do', 'keynote start'), ('until', 'keynote~3 ', 900), ('do', 'wait 60'),
            ('expect', 'dsmusic=none')] + SKIPPED[1:] + [('until', 'dsmusic~13 plays', 120), ('same', NET),
        ]),
}
