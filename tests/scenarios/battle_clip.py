"""Save a battle video from RESULT or the deletion summary. Cancel, save
again and continue without paying the reward twice or reviving the run."""

START = '--scene emu --seed 1 --run-depth 2 --dev onehit,fragile'
ARRIVE = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('expect', 'clip=none'),
]
CUSTOM = [
    ('until', 'phase=custom', 1200),
    ('expect', 'clip=playing'),
]
FIGHT = [
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('repeat', 'mash B 30', 'down>=1'),
]
SAVE = [
    ('expect', 'clip=ready'),
    ('clip', 'none'),
    ('do', 'shot; hold SELECT 1'),
    ('expect', 'clip=saving'),
    ('expect', 'clipframes>=1'),
    ('do', 'wait 3; shot; press B'),
    ('expect', 'clip=ready'),
    ('clip', 'none'),
    ('do', 'press SELECT'),
    ('until', 'clip=saved|clip=retry', 1800),
    ('expect', 'clip=saved'),
    ('do', 'shot; press SELECT'),
    ('expect', 'clip=saved'),
]
DUEL = ARRIVE + [('do', 'foes 01@52')] + CUSTOM
VICTORY = FIGHT + [
    ('until', 'phase=results', 1200),
    ('do', 'wait 100'),
    ('expect', 'result=won'),
    ('keep', 'viruses battles reward'),
]
BACK = [
    ('same', 'viruses battles reward'),
    ('repeat', 'press A; wait 20', 'lastbattle=won', 40),
    ('expect', 'clip=none'),
    ('expect', 'viruses=1'),
    ('expect', 'battles=1'),
]
WON = DUEL + VICTORY
WIN = WON + SAVE + [('clip', 'win')] + BACK
NO_FOLDER = WON + [
    ('do', 'wait 60'),
    ('do', 'press SELECT'),
    ('expect', 'clip=retry'),
    ('do', 'press SELECT'),
    ('expect', 'clip=retry'),
] + BACK
DELETED = CUSTOM + FIGHT + [
    ('until', 'doing=gameover|scene=title', 3000),
    ('repeat', 'press A; wait 60', 'scene=title', 30),
    ('do', 'wait 30'),
    ('expect', 'page=result'),
    ('expect', 'ended=deleted'),
] + SAVE + [
    ('clip', 'loss'),
    ('expect', 'page=result'),
    ('expect', 'ended=deleted'),
    ('repeat', 'press A; wait 40', 'page=records'),
    ('do', 'press SELECT; wait 15'), ('expect', 'screen=navi-log'),
    ('do', 'press B; wait 15'), ('expect', 'page=records'),
    ('do', 'press LEFT; wait 16'), ('expect', 'page=result'), ('expect', 'clip=saved'),
    ('repeat', 'press A; wait 40', 'page=records'),
    ('repeat', 'press A; wait 40', 'title=start'),
    ('expect', 'clip=none'),
]
LOSS = ARRIVE + [('do', 'foes 01@52 01@41 01@63')] + DELETED
PACK = ARRIVE + [('do', 'foes 01@52 07@41 0D@63')] + DELETED
CROSS = DUEL + [('do', 'press UP; wait 30; press A; wait 60')] + VICTORY + [
    ('expect', 'form=HeatCross'),
] + SAVE + [('clip', 'win')] + BACK
MANY = {
    'look': dict(START=START + ',look=3.2,4.4,5.1', STEPS=WIN),
    'cross': dict(START=START + ' --setup short,0,0,0,1', STEPS=CROSS),
    'pack': dict(START=START, STEPS=PACK),
    'win': dict(START=START, STEPS=WIN),
    'loss': dict(START=START, STEPS=LOSS),
    'blocked': dict(START=START, FILES={'replays': 'in the way'}, STEPS=NO_FOLDER),
    'threaded': dict(START='CYBERWORLD_EMU_THREAD=1 ' + START, NEEDS=['bn5', 'bn4'], STEPS=WIN),
    'guardian': dict(START='CYBERWORLD_AUTOPILOT=1 --pad xbox --scene emu --seed 3 --run-depth 3 --guardian 1 --dev fragile,quiet',
                     STEPS=[('until', 'scene=title', 12000), ('expect', 'ended=deleted'),
                            ('do', 'wait 35; press PAD.dpup')] + SAVE + [('clip', 'loss')]),
}
