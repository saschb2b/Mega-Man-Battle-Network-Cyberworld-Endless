"""The haunted net (docs/game/field-games.md, Five strikes): BN6's
EvilSpirits hover on the layers above a Nest, the floor red and their song
on. Near them an A opens the game's own aim; whoever stands beside MegaMan
after a strike bites. Once the last is gone they have turned into BugFrags,
and the layer is quiet for good."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from layer_firestorm import ARRIVE, CONTINUE, WIN  # noqa: E402

KNIFE, SWORD, AXE, GUN = range(4)
FREE = ('until', 'held=none', 900)
PAGED = ('repeat', 'press A; wait 30', 'chat=closed', 20)
# (as he first comes near them: a word, before the first aim)
SEEN = [('do', 'by strike1'), ('until', 'chat=open', 200), PAGED, FREE]
# (the last one gone: what is said of it, and what they turned into)
OVER = [('until', 'chat=open', 900), ('repeat', 'press A; wait 30', 'held=none', 30)]


def haunt(depth=16, seed=2, dev='quiet', biome=4, more=''):
    return f'CYBERWORLD_STATE_POS=1 --scene emu --net-biome {biome} --run-depth {depth} --seed {seed} --dev {dev}{more}'


def struck(weapon):
    """From where he stands: the aim, the weapon, the strike."""
    return [('do', 'press A'), ('until', 'aim=knife', 200), ('do', 'wait 10' + '; press DOWN; wait 10' * weapon + '; press A; wait 60')]


def strike(n, weapon):
    """The n-th of the strikes the field was made from, with its weapon."""
    return [('do', f'by strike{n}; wait 30'), *struck(weapon)]


def at(n, weapon):
    """The n-th spirit, from the nearest side of it."""
    return [('do', f'by spirit{n}; wait 30'), *struck(weapon)]


HAUNTED = [('expect', 'areagame=spirits'), ('expect', 'haunted=1'), ('expect', 'hauntsong=on')]
QUIET = [('expect', 'spirits=0'), ('expect', 'haunted=0'), ('expect', 'hauntsong=off')]
WALK = 'hold LEFT 40; hold RIGHT 40'

MANY = {
    'cleared': dict(
        GUARDS='The three strikes the field was made from, in their order: nobody bites, they turn into a BugFrag each and one for the '
               'knife to spare, and the layer has its own floor and song again, after a CONTINUE too.',
        START=haunt(),
        STEPS=[
            *ARRIVE, *HAUNTED, ('expect', 'spirits=6'), ('expect', 'strikes=2 1 1 0'),
            *SEEN,
            *strike(1, SWORD), FREE, ('expect', 'spirits=4'),
            *strike(2, AXE), FREE, ('expect', 'spirits=1'), ('expect', 'strikes=2 0 0 0'),
            *strike(3, KNIFE), *OVER, *QUIET,
            ('expect', 'hp=100/100'), ('expect', 'bugfrags=7'),
            *CONTINUE, *QUIET, ('expect', 'bugfrags=7'),
        ]),
    'bitten': dict(
        GUARDS='Two are left beside MegaMan after a strike, and later one: a twentieth of his max HP each. With the last '
               'strike gone they stay where they are, an A opens nothing, and the floor stays red.',
        START=haunt(seed=3, dev='quiet,hp=200/200'),
        STEPS=[
            *ARRIVE, *HAUNTED, *SEEN,
            *at(6, KNIFE), ('until', 'chat=open', 600), PAGED, FREE, ('expect', 'spirits=5'), ('expect', 'hp=180/200'),
            *at(1, KNIFE), FREE, ('expect', 'spirits=4'), ('expect', 'hp=180/200'),
            *at(2, SWORD), FREE, ('expect', 'spirits=3'),
            *at(3, AXE), *OVER,
            ('expect', 'strikes=0 0 0 0'), ('expect', 'spirits=2'), ('expect', 'hp=170/200'),
            ('do', 'press A; wait 60'), ('expect', 'aim=none'), ('expect', 'held=none'), *HAUNTED,
        ]),
    'the-last-hp': dict(
        GUARDS='A bite of more than MegaMan has leaves him one.',
        START=haunt(seed=3, dev='quiet,hp=200/9'),
        STEPS=[
            *ARRIVE, *SEEN,
            *at(6, KNIFE), ('until', 'chat=open', 600), PAGED, FREE, ('expect', 'hp=1/200'), ('expect', 'screen=map'),
        ]),
    'fights-until-then': dict(
        GUARDS='Random battles go on while they are out; back from one, and after a CONTINUE, the spirits, the strikes and the song are '
               'as MegaMan left them. Once they are gone the layer has no more battles.',
        START=haunt(dev='god'),
        STEPS=[
            *ARRIVE, *HAUNTED, *SEEN,
            *strike(1, SWORD), FREE, ('expect', 'spirits=4'),
            ('repeat', WALK, 'screen=battle', 90), *WIN,
            *HAUNTED, ('expect', 'battles=1'), ('expect', 'spirits=4'), ('expect', 'strikes=2 0 1 0'),
            *CONTINUE,
            *HAUNTED, ('expect', 'spirits=4'), ('expect', 'strikes=2 0 1 0'),
            *strike(2, AXE), FREE, *strike(3, KNIFE), *OVER, *QUIET, ('expect', 'encounters=off'),
            ('do', '; '.join([WALK] * 60)), ('expect', 'battles=1'), ('expect', 'encounters=off'),
        ]),
    'from-behind': dict(
        GUARDS='The second layer: nine of them, some to be hit three times or once from behind. The five strikes they were made from '
               'clear them all without a bite.',
        START=haunt(depth=17, seed=3),
        STEPS=[
            *ARRIVE, *HAUNTED, ('expect', 'spirits=9'), ('expect', 'strikes=2 2 1 1'),
            *SEEN,
            *strike(1, SWORD), FREE, ('expect', 'spirits=7'),
            *strike(2, GUN), FREE, ('expect', 'spirits=6'),
            *strike(3, SWORD), FREE, ('expect', 'spirits=4'),
            *strike(4, KNIFE), FREE, ('expect', 'spirits=3'),
            *strike(5, AXE), *OVER, *QUIET,
            ('expect', 'hp=100/100'), ('expect', 'bugfrags=10'),
        ]),
    'someone-beside-them': dict(
        GUARDS='The Net Dealer stands three panels off: an A at him is his, and no aim opens over his words or as they end.',
        START=haunt(),
        STEPS=[
            *ARRIVE, *SEEN,
            ('do', 'by shop; press A; wait 60'), ('expect', 'chat=open'), ('expect', 'aim=none'),
            ('repeat', 'press B; wait 30', 'held=none', 30), ('do', 'wait 60'), ('expect', 'aim=none'), ('expect', 'held=none'),
        ]),
    'walls-until-they-go': dict(
        GUARDS='The spirits stand in MegaMan\'s way until they are struck, and then he walks over where they hovered.',
        START=haunt(),
        STEPS=[
            *ARRIVE, *SEEN,
            ('do', 'by strike1; wait 10; hold AHEAD 40; wait 10'), ('expect', 'panel~42 36 '), ('expect', 'spirits=6'),
            *strike(1, SWORD), FREE, ('expect', 'spirits=4'),
            ('do', 'by strike1; wait 10; hold AHEAD 32; wait 10'), ('expect', 'panel~41 36 '),
        ]),
    'left-before-a-strike': dict(
        GUARDS='A CONTINUE before the first strike has all of them, all the strikes and their counter, the floor red and the song on.',
        START=haunt(),
        STEPS=[*ARRIVE, *CONTINUE, *HAUNTED, ('expect', 'spirits=6'), ('expect', 'strikes=2 1 1 0')]),
    'on-an-older-net': dict(
        GUARDS='An act dressed as BN5\'s Nebula Area: the same field on its own floor, and quiet once they are gone.',
        START=haunt(), NEEDS=('bn5', 'bn4'),
        STEPS=[
            *ARRIVE, *HAUNTED, ('expect', 'spirits=6'), *SEEN,
            *strike(1, SWORD), FREE, *strike(2, AXE), FREE, *strike(3, KNIFE), *OVER, *QUIET,
            ('expect', 'hp=100/100'), ('expect', 'bugfrags=7'),
        ]),
    'left-again': dict(
        GUARDS='B puts the aim away without a strike, and MegaMan walks on.',
        START=haunt(),
        STEPS=[
            *ARRIVE, *SEEN,
            ('do', 'by strike1; wait 30; press A'), ('until', 'aim=knife', 200), ('do', 'wait 10; press DOWN; wait 10'), ('expect', 'aim=sword'),
            ('do', 'press B; wait 60'), ('expect', 'held=none'), ('expect', 'aim=none'), ('expect', 'strikes=2 1 1 0'), ('expect', 'spirits=6'),
        ]),
    'the-short-net': dict(
        GUARDS='The short net\'s third act lies above its Nest, whatever its area.',
        START='CYBERWORLD_STATE_POS=1 --scene emu --net-biome 1 --run-depth 7 --seed 3 --dev quiet --setup short,0,0,0',
        STEPS=[*ARRIVE, *HAUNTED, ('expect', 'spirits>=4')]),
    'switched-off': dict(
        GUARDS='Area games off on the EXTRAS page: no spirits, the layer as it was.',
        START=haunt(more=' --setup endless,0,0,0,0,128'),
        STEPS=[*ARRIVE, ('expect', 'areagame=none')]),
    'the-act-walked': dict(
        GUARDS='The autopilot past the spirits of both layers and out by their exits, and nothing of theirs on the guardian\'s.',
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --net-biome 4 --run-depth 16 --seed 3 --dev quiet,god,onehit,hp=1000',
        STEPS=[
            ('expect', 'areagame=spirits'),
            ('until', 'layer=17', 30000), ('expect', 'areagame=spirits'),
            ('until', 'layer=18', 30000), ('expect', 'areagame=none'),
        ]),
}
