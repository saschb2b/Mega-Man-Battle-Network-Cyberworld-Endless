"""The cloud's push beside the Net Square's link (issue #1045): a system
linked to a cloud slot on the Square's own server goes into the Square;
what it writes there is pushed a few seconds later over the relay's own
connection, and the Square's link stays up through it and after, never
dropped and resumed. The push had taken over the one connection the
socket layer kept, the Square's link reading the push's bytes and then a
connection closed under it: a drop and a resume on the desktops, and on
Android the game closed outright (docs/engine/saves.md, Beside a visit
or a dive)."""
import scenarios_online as online
from scenarios_online import soon

# (a slot's secret, as SAVES' TURN ON writes it: linked, nothing pushed yet, so the first push makes the slot)
LINKED = 'secret ' + '5a' * 32 + '\ngeneration 0\nhash 00000000\nsynced 0\n'

MANY = {
    'push-in-square': dict(START=online.HOME, SERVER=True,
                           FILES={'netpass.ini': online.SEEN_SQUARE, 'cloud.ini': LINKED}, STEPS=online.course(
        ('expect', 'cloud=idle'),
        online.into_square(),
        ('expect', 'link=up'),
        ('expect', 'resumes=0'),
        soon('cloudends=1', '', 1800),                 # the push of what the visit wrote, its exchange ended
        ('expect', 'cloudtrouble=fine'),
        ('expect', 'cloudgen=1'),
        ('do', 'wait 300'),                            # the Square's link five seconds on
        ('expect', 'link=up'),
        ('expect', 'resumes=0'),
        ('expect', 'visit=square'),
    )),
}
