"""The update box (docs/engine/updates.md; src/core/options_news.c): a newer
version found at the start opens its news over the title's menu once; B
says Later and it does not open again, in this session or the next;
Options shows the version on a line of its own, whose A opens the box
again; and with Updates off the game looks for nothing. Where the copy is
updated from the releases page (CYBERWORLD_UPDATE_WAY=releases), A shows
that page's QR code and any button goes back; and the last update's outcome
(CYBERWORLD_UPDATE_PENDING, as settings.ini's update_pending says it) is told
once: one that went in, and one that did not, whose box asks again though
Later was said. The newer version is made up and served on this machine
alone ({update}); the download page without a browser must still leave a way to
get the file. The .deb lands in a test home's Downloads. A bad digest must
leave a retry in the box, and a good one must never quit the game."""

# (the game told where to look, and which version it counts as; settings:
# a headless start reads settings.ini, where a Later and the switch are kept)
START = 'CYBERWORLD_UPDATE_URL={update} CYBERWORLD_UPDATE_FROM=0.1.0 --scene title --dev settings'
MENU = ('repeat', 'press START; wait 40', 'title=menu')
GAME_PAGE = [
    ('repeat', 'press SELECT; wait 40', 'screen~options', 3),
    ('repeat', 'press L; wait 20', 'screen=options-game', 3),
]

RELEASES = 'CYBERWORLD_UPDATE_WAY=releases ' + START
WENT_IN = 'CYBERWORLD_UPDATE_PENDING=0.1.0 ' + START    # (the version this build counts as: it went in)
NOT_IN = 'CYBERWORLD_UPDATE_PENDING=99.0.0 ' + START    # (newer than this build: it did not)

DEB = 'HOME={dir} XDG_CONFIG_HOME={dir} CYBERWORLD_UPDATE_WAY=deb ' + START
PACKAGE = DEB.replace('{update}', '{update}/deb')

MANY = {
    'deb-download-and-reopen': dict(START=PACKAGE, STEPS=[
        MENU,
        ('until', 'screen=update-box', 20000),
        ('do', 'wait 30; shot; press A'),
        ('until', 'update=downloaded', 20000),
        ('do', 'wait 10; shot'),
        ('expect', 'screen=update-box'),
        ('expect', 'updateview=installer-failed'),  # no desktop in a headless game
        ('expect', 'package=cyberworld-endless-99.0.0.deb'),
        ('do', 'press B; wait 20; press SELECT; wait 40'),
        ('expect', 'line=update'),
        ('do', 'press A; wait 40'),
        ('expect', 'updateview=saved'),
        ('do', 'press A; wait 10'),
        ('expect', 'updateview=installer-failed'),
        ('do', 'press B; wait 10'),
        ('expect', 'screen=options-game'),
        ('restart', PACKAGE),
        ('until', 'update=found', 20000),
        MENU,
        ('do', 'wait 60'),
        ('expect', 'screen=title'),                # no false "not installed" and re-offer
        ('do', 'press SELECT; wait 40; press A; wait 40; press A'),
        ('until', 'update=downloaded', 20000),
        ('expect', 'package=cyberworld-endless-99.0.0-2.deb'),  # first file left alone
    ]),
    'deb-no-downloads-folder': dict(START=PACKAGE.replace('HOME={dir} ', 'HOME={dir}/missing/home ', 1), STEPS=[
        MENU,
        ('until', 'screen=update-box', 20000),
        ('do', 'wait 30; press A'),
        ('until', 'update=failed', 20000),
        ('expect', 'screen=update-box'),
        ('expect', 'updatefailure=write'),
    ]),
    'deb-download-unavailable': dict(START=DEB.replace('{update}', '{update}/offline'), STEPS=[
        MENU,
        ('until', 'screen=update-box', 20000),
        ('do', 'wait 30; press A'),
        ('until', 'update=failed', 20000),
        ('expect', 'updatefailure=transfer'),
        ('do', 'press B; wait 20; press SELECT; wait 40'),
        ('expect', 'line=update'),
        ('do', 'press A; wait 40'),
        ('until', 'update=failed', 20000),
        ('expect', 'screen=update-box'),
    ]),
    'deb-retry-after-a-bad-checksum': dict(START=DEB.replace('{update}', '{update}/retry'), STEPS=[
        MENU,
        ('until', 'screen=update-box', 20000),
        ('do', 'wait 30; press A'),
        ('until', 'update=failed', 20000),
        ('do', 'wait 10; shot'),
        ('expect', 'screen=update-box'),
        ('expect', 'updatefailure=check'),
        ('do', 'press A'),
        ('until', 'update=downloaded', 20000),
        ('expect', 'package=cyberworld-endless-99.0.0.deb'),
    ]),
    'no-browser-keeps-the-update-on-screen': dict(START=DEB, STEPS=[
        MENU,
        ('until', 'screen=update-box', 20000),
        ('do', 'wait 30; shot; press A; wait 20; shot'),
        ('expect', 'screen=update-box'),
        ('expect', 'updateview=browser-failed'),
        ('do', 'press A; wait 10'),
        ('expect', 'updatecode=shown'),
        ('do', 'press B; wait 10; press B; wait 20'),
        ('expect', 'updateview=notes'),
        ('do', 'press B; wait 10'),
        ('expect', 'screen=title'),
        ('do', 'press SELECT; wait 40; press A; wait 40; press START; wait 10'),
        ('expect', 'updateview=browser-failed'),
        ('do', 'press B; wait 10; press B; wait 10'),
        ('expect', 'screen=options-game'),
    ]),
    'the-releases-way-shows-a-qr-code': dict(START=RELEASES, STEPS=[
        MENU,
        ('until', 'screen=update-box', 20000),
        ('expect', 'updatecode=hidden'),
        ('do', 'wait 30; press A; wait 10'),      # A: the release page's code
        ('expect', 'screen=update-box'),
        ('expect', 'updatecode=shown'),
        ('do', 'press B; wait 10'),               # any button back to the news
        ('expect', 'updatecode=hidden'),
        ('do', 'press B; wait 20'),               # then B is Later
        ('expect', 'screen=title'),
    ]),
    'the-last-update-is-told': dict(START=WENT_IN, STEPS=[
        ('until', 'update=found', 20000),
        ('expect', 'updated=0.1.0'),
        MENU,
        ('until', 'screen=update-box', 20000),
        ('do', 'wait 30; press B; wait 20'),      # Later, kept for 99.0.0
        ('restart', NOT_IN),                      # the update to it did not go in
        ('until', 'update=found', 20000),
        ('expect', 'missed=99.0.0'),
        MENU,
        ('until', 'screen=update-box', 20000),    # asked again, Later or not
        ('do', 'wait 30; press B; wait 20'),
        ('expect', 'screen=title'),
        ('do', 'press SELECT; wait 40'),          # Options on the version's line
        ('expect', 'line=update'),
    ]),
    'the-box-opens-once-and-b-is-later': dict(START=START, STEPS=[
        MENU,
        ('until', 'screen=update-box', 20000),
        ('expect', 'update=found'),
        ('expect', 'newversion=99.0.0'),
        ('do', 'wait 30; press RIGHT; wait 6; press B; wait 20'),   # a page on, then Later
        ('expect', 'screen=title'),
        ('expect', 'title=menu'),
        ('do', 'wait 200'),
        ('expect', 'screen=title'),               # once: not over the menu again
        ('do', 'press SELECT; wait 40'),          # Options opens on the version's line
        ('expect', 'screen=options-game'),
        ('expect', 'line=update'),
        ('do', 'press A; wait 40'),               # its A: the box again
        ('expect', 'screen=update-box'),
        ('do', 'press B; wait 20'),
        ('expect', 'screen=options-game'),
        ('restart', START),                       # the next start finds it again, and asks nothing: Later is kept
        MENU,
        ('until', 'update=found', 20000),
        ('do', 'wait 200'),
        ('expect', 'screen=title'),
        ('expect', 'title=menu'),
    ]),
    'updates-off-looks-for-nothing': dict(START=START, STEPS=[
        MENU,
        ('until', 'screen=update-box', 20000),
        ('do', 'wait 30; press B; wait 20'),
        *GAME_PAGE,
        ('repeat', 'press DOWN; wait 6', 'line=updates', 8),
        ('expect', 'value=On'),
        ('do', 'press A; wait 6'),
        ('expect', 'value=Off'),
        ('expect', 'update=none'),                # off at once: its line gone
        ('do', 'press B; wait 20'),
        ('restart', START),
        MENU,
        ('do', 'wait 600'),                       # (a look answers in a few frames here)
        ('expect', 'screen=title'),
        *GAME_PAGE,
        ('repeat', 'press DOWN; wait 6', 'line=updates', 8),
        ('expect', 'value=Off'),
        ('expect', 'update=none'),                # nothing was looked for, and nothing found
    ]),
}
