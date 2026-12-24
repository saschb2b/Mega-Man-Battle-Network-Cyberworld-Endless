"""Reproducible UI states. Reuse scenarios up to a named state, then sample
the real screen at regular intervals. A story may serve several concepts."""
from dataclasses import dataclass
from pathlib import Path
import runpy
from types import SimpleNamespace
from typing import Sequence

# (a story whose picture moves to the sound: the game renders it, unheard)
SOUND = 'CYBERWORLD_AUDIO_OFFLINE=1 CYBERWORLD_AUDIO_DUMP=/dev/null '


@dataclass(frozen=True)
class Story:
    key: str
    label: str
    start: str
    expect: str
    steps: Sequence = ()
    frames: int = 1
    stride: int = 1
    device: str = ''
    second: bool = False

    def setup(self):
        return [('do', step) if isinstance(step, str) else step for step in self.steps]


def scenario(name):
    path = Path(__file__).resolve().parents[1] / 'tests' / 'scenarios' / (name + '.py')
    return SimpleNamespace(**runpy.run_path(str(path)))


def through(case, expect):
    """Reuse the scenario up to a named assertion, even when its setup grows."""
    steps = case['STEPS']
    at = next(i for i, step in enumerate(steps) if step[0] in ('expect', 'until') and step[1] == expect)
    return steps[:at + 1]


def keynote(scene, box):
    """SciLab's show from that scene of it to that page of its talk."""
    return ['keynote ' + scene, ('until', 'keynote~3 ', 900), ('repeat', 'press A; wait 20', box, 60)]


def stories():
    hp = scenario('home_hp')
    controls = scenario('screens_controls')
    swap = scenario('home_forms').MANY['swap']
    songs = scenario('home_pet').MANY
    jukebox, run_song = songs['jukebox-pictures'], songs['jukebox-run-song']
    new_song = scenario('capsule').MANY['new-song']
    joins = scenario('extras_battler').MANY['rare-joins-the-card']
    way = scenario('layer_way')
    train = scenario('layer_train')
    gift = scenario('run_opening_gift')
    job = scenario('home_requests')
    archive = scenario('home_archive')
    spar = scenario('home_spar')
    lab = scenario('home_lab')
    den = scenario('virus_partner')
    week = scenario('weekly_dive')
    cafe = scenario('netcafe')
    shop = cafe.MANY['shop-first']
    tab = shop['STEPS'] + cafe.TAB_MENU
    operator = scenario('lab_operator')
    games = scenario('den_games')
    end = scenario('screens_summary')
    duel = scenario('battle_duel')
    gates = scenario('layer_gates')
    red = scenario('red_data')
    bench = scenario('programs_workshop').MANY['what-fits']
    server = scenario('programs_found').MANY['server-program']
    boss = scenario('battle_guardian')
    dream = scenario('dream_land')
    board = scenario('liberation_board')
    setup = hp.ARRIVED + hp.PANEL + [('until', 'wayready=yes', 200)]
    opening = gift.MANY['reroll']['START']
    paid = job.ARRIVED + job.COURIER + [job.PAGED, ('repeat', 'wait 4', 'requestfx=clear', 35)]
    emblem = paid + [('repeat', 'wait 4', 'capsule~news emblem', 60)]
    counted = job.MANY['counted-kept-paid']
    receipt = job.home(7, 10, 'job=3,jobstate=2')
    summary = [('until', 'title=summary', 12000), 'wait 70']
    return [
        Story('route', 'Next act', hp.HOME, 'waypage=on', setup, 12, 4),
        Story('revisit', 'Revisit areas', hp.HOME, 'waypage=back', [*setup, 'press R; wait 30'], 12, 4),
        Story('missed', 'Signal lost', hp.HOME + ' --dev missed', 'wayrow=2', hp.ARRIVED + [
            ('do', hp.PAD), ('until', 'ways=up', 300), ('expect', 'waykinds=line line missed'), 'press DOWN; press DOWN; wait 150']),
        Story('fork', 'Risk and price', way.FORK, 'screen=route', way.ARRIVE + way.PANEL + ['wait 50; press DOWN; wait 18']),
        Story('train', 'Three ways, one open', train.START, 'wayto=Rescue train', [*train.TO_THE_PAD, 'press DOWN; wait 6; press DOWN; wait 150']),
        Story('gift', 'Dive Gift · memory', opening, 'giftroll=ready', gift.OPEN),
        Story('chip', 'Dive Gift · chip', opening, 'pickof=chip', gift.OPEN + ['press DOWN; wait 18'], device='Keyboard'),
        Story('chip-pad', 'Dive Gift · chip', opening + ' --pad xbox', 'pickof=chip', gift.OPEN + ['press PAD.dpdown; wait 18'], device='Xbox'),
        Story('program', 'Dive Gift · program', opening, 'pickof=program', gift.OPEN + ['press DOWN; press DOWN; wait 18']),
        Story('reroll', 'Reroll · cancel selected', opening, 'giftroll=no', gift.OPEN + ['press R; wait 12']),
        Story('workshop', 'Workshop · what fits then', bench['START'], 'workfits=3', through(bench, 'workfits=3') + ['wait 24']),
        Story('compress', 'Workshop · compressing', bench['START'], 'working=yes', through(bench, 'workfits=3') + ['wait 24; press A; wait 2'], 14, 3),
        Story('log', 'Navi Log', 'pet/navi-log', 'screen=navi-log', frames=10, stride=5),
        Story('log-later', 'Navi Log · a finished page and a new Emblem elsewhere', 'pet/navi-log --dev emblems=59', 'category=Folders II',
              ['press L; wait 40'], frames=10, stride=5),
        Story('replays', 'Navi Log · Replays', 'pet/navi-log', 'replay=grid', ['press SELECT; wait 12']),
        Story('request', 'Request BBS', receipt, 'accept=browse',
              job.ARRIVED + job.COURIER + [job.PAGED, job.FREE] + job.POSTS + ['wait 36']),
        Story('clear', 'Request clear', receipt, 'requestfx=clear', paid, 12, 5),
        Story('emblem', 'Capsule · new Emblem', receipt, 'emblemnotice=First request', emblem, 14, 3),
        # (which song it is goes by the cartridges there are)
        Story('new-song', 'Capsule · new song', new_song['START'], 'capsule~news recording', new_song['STEPS'][:1], 14, 3),
        Story('joins', 'Capsule · a virus joins', joins['START'], 'capsule~news virus', through(joins, 'capsule~news virus'), 16, 12),
        Story('count', 'Capsule · request count', counted['START'], 'capsulesays=Speed Busting! 1/3',
              through(counted, 'capsulesays=Speed Busting! 1/3'), 12, 4),
        Story('mail-news', "Capsule · SciLab's mail", 'hp', 'capsule~news mail', ['keynote mail', ('until', 'chat=open', 600),
              ('repeat', 'mash A 60; wait 20', 'capsule~news mail', 20)], 14, 3),
        Story('keynote', 'Keynote · the way to it', 'hp', 'keynote~box 1/2', keynote('virus', 'keynote~box 1/2') + ['wait 30'], 12, 4),
        Story('keynote-fast', 'Keynote · its button', 'hp', 'keynote~box 1/3', keynote('time', 'keynote~box 1/3') + ['wait 20'], 12, 4),
        Story('keynote-capsule', 'Keynote · one more thing', 'hp', 'keynote~box 4/6', keynote('capsule', 'keynote~box 4/6'), 14, 6),
        Story('archive', 'Archive · spares', archive.HOME, 'screen=archive', archive.ARRIVED + archive.SPARES + archive.OPEN),
        Story('spar', 'Practice rounds', spar.HOME + ' --dev viruses=0x10000', 'screen=spar', spar.ARRIVED + spar.SCREEN + ['wait 36']),
        Story('operator', 'Real-Op · chip dock', operator.START, 'opbattle=active',
              operator.ARRIVE + operator.FIELD + operator.BATTLE, 12, 3),
        Story('dream-name', 'Dream Land · its name', dream.FIRST_RUN, 'dreamname=up', ['wait 150'], 14, 8),
        Story('dream', 'Dream Land · the third of six', dream.FIRST_RUN, 'dreamat=3', dream.NAMED_IT + ['press RIGHT; wait 60; press RIGHT; wait 27'], 14, 6),
        Story('dream-own', 'Dream Land · its own lines', dream.straight_to(dream.DREW_IT), 'dreamat=2', dream.NAMED_IT + ['press RIGHT; wait 27'], 14, 6),
        Story('lab', 'Battle Lab', lab.HOME, 'lab~builder', lab.ARRIVED + lab.KEEPER + ['wait 30']),
        Story('net-tag', 'NetCafe · Net Tag', cafe.ROLL, 'tag~guard', cafe.TAG + ['press A'], 12, 4),
        Story('guts-quake', 'NetCafe · Guts Quake', cafe.HOME, 'quake~hits 0 dodge', cafe.QUAKE + ['hold A 1; wait 117; hold LEFT 1'], 16, 6),
        Story('wind-patrol', 'NetCafe · Wind Patrol', cafe.HOME, 'wind~lane 0', cafe.PATROL + ['press UP; hold A 1'], 12, 2),
        Story('fire-crew', 'NetCafe · Fire Crew', cafe.HOME, 'crew~at 1 0', cafe.CREW + ['press UP; press RIGHT; hold A 1'], 12, 2),
        Story('rush-order', 'NetCafe · Rush Order', shop['START'], 'packgame~cover 0', tab + cafe.RUSH),
        Story('energy-converter', 'NetCafe · Energy Converter', shop['START'], 'convert~play', tab + cafe.CONVERT + [cafe.pick(1), cafe.PAIR], 12, 4),
        Story('cafe-shift', 'NetCafe · Cafe Shift', cafe.HOME, 'brew~step 1', cafe.SHIFT + ['press A; wait 24'], 12, 3),
        Story('den', 'Virus Den', den.HOME, 'screen=den', den.ENTER + ['press L; wait 36'], 12, 6),
        Story('school', 'Den · echo the call', games.SCHOOL, 'school~0 notes 2', games.OPEN, 10, 4),
        Story('duel', 'Rival encounter', duel.MANY['won']['START'], 'chat=open',
              ['wait 150; mash A 300; wait 20', ('repeat', 'mash A 60; wait 30', 'chat=closed'),
               ('until', 'chat=open', 1200)], 10, 4),
        Story('invitation', 'Challenge · later', duel.MANY['won']['START'], 'duelanswer=later', duel.OFFER, 10, 4),
        Story('accept', 'Challenge · take', duel.MANY['won']['START'], 'duelanswer=take', duel.OFFER + ['press LEFT; wait 5']),
        Story('vault', 'Vault · locked', gates.VAULT, 'vaultlock=vault', gates.ARRIVE + ['by vault; wait 10; press A; wait 40']),
        Story('scan', 'Vault · chip scan', gates.MANY['vault-pays-one-chip']['START'], 'pickof=chip',
              gates.ARRIVE + ['by vault; wait 10; press A; wait 1'], 16, 3),
        Story('server', "Server · a program beside its chips", server['START'], 'pickof=program', through(server, 'pickof=program') + ['wait 24']),
        Story('guardian', 'Guardian announced', boss.START, 'card=title',
              [('until', 'staging=approach', 3000), ('repeat', 'wait 4', 'card=title', 90)], 16, 5),
        Story('act', 'Arrival · unknown guardian', hp.HOME, 'card=area',
              setup + ['press A; wait 4', ('repeat', 'wait 4', 'card=area', 300)], 16, 6),
        Story('dive', "Arrival · the week's dive", week.DIVE, 'card=area', [('repeat', 'wait 4', 'card=area', 300)], 16, 6),
        Story('arrival', 'Arrival · Undernet', way.FORK, 'card=area', way.MANY['way-taken-shown']['STEPS'], 16, 6),
        Story('save', 'Capsule · run saved', hp.HOME, 'capsule~news saved', hp.ARRIVED + [('repeat', 'wait 4', 'capsule~news saved', 30)], 12, 4),
        Story('red-data', 'Red Data · Untrap held', red.TRAP, 'choice=1/3', red.OFFER),
        Story('map', 'Layer map', way.MIDDLE, 'map=open', way.ARRIVE + ['press SELECT; wait 60'], 10, 6),
        Story('board', 'Liberation board', board.DARK, 'board=move', board.BRIEFED),
        Story('result', 'Result', end.LOST, 'page=result', summary),
        Story('records', 'Records', end.LOST, 'page=records', summary + [('repeat', 'press A; wait 30', 'page=records', 6)]),
        Story('statistics', 'First start', scenario('screens_first_start').ASK, 'screen=statistics-question', ['wait 65']),
        Story('launcher', 'Cartridge slots', 'launcher', 'screen=launcher'),
        Story('title', 'Title menu', 'title', 'title=menu', ['press START; wait 50']),
        Story('setup', 'Jack-in setup', 'setup', 'title=setup'),
        Story('saves', 'Saves', 'saves', 'screen=saves'),
        Story('display', 'Display settings', 'options/display', 'screen=options-display', frames=7, stride=3),
        Story('audio', 'Audio settings', 'options/audio', 'screen=options-audio'),
        Story('game', 'Game settings', 'options/game', 'screen=options-game'),
        Story('defaults', 'Reset page', 'options/audio', 'defaults=no', ['press START; wait 10']),
        Story('keys', 'Keyboard', 'controls', 'device=keyboard', device='Keyboard'),
        Story('pad', 'Controller', controls.PAD, 'device=controller',
              ['wait 60; press PAD.dpup; wait 6', *controls.OPEN], device='Xbox'),
        Story('pet', 'PET menu', 'pet', 'screen=pet'),
        Story('library', 'Library', 'pet/library', 'screen=library'),
        Story('forms', 'Forms · empty', 'pet/forms', 'screen=forms'),
        Story('swap', 'Forms · swap', swap['START'], 'forms~at SpoutCross taken ElecCross',
              through(swap, 'forms~at SpoutCross taken ElecCross')),
        Story('looks', 'Colours', 'pet/looks', 'screen=looks', frames=12, stride=6),
        Story('jukebox', 'Jukebox · empty', 'jukebox', 'screen=jukebox'),
        Story('recording', 'Jukebox · playing', jukebox['START'], 'jukebox~playing bn4:10',
              through(jukebox, 'jukebox~playing bn4:10'), 10, 4),
        Story('run-song', 'Capsule · song on the run', SOUND + run_song['START'], 'capsule~song title',
              through(run_song, 'capsule~song title'), 14, 14),
        Story('player', 'Capsule · open', SOUND + run_song['START'], 'capsule~open',
              through(run_song, 'capsule~song title') + ['press CAPSULE'], 16, 3),
        Story('spares', 'Trade · spare chips', 'hp', 'screen=town', ['chip 20 F 1; chip 1 A 1; wait 8; trade list; wait 35']),
        Story('trade', 'Trade offer', 'hp', 'screen=town', ['trade deal 20 5 411 12; wait 35']),
        Story('link', 'Reconnect', 'hp', 'screen=town', ['reconnect 12; wait 45']),
        Story('folder', 'Folder · reference', 'pet/folder', 'screen=folders'),
        Story('status', 'Status · reference', 'pet/megaman', 'screen=status'),
        Story('mail', 'Mail · reference', 'pet/mail', 'screen=mail'),
        Story('item', 'Key items · reference', 'pet/keyitem', 'screen=keyitem'),
        Story('lower', 'Folder · second display', 'pet/folder', 'screen=folders', second=True),
        Story('custom', 'Battle · second display', 'battle', 'screen=battle', second=True),
    ]
