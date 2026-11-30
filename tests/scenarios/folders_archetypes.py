"""Issue #865's archetypes on the shelf (docs/game/meta/decisions.md, Issue
865's archetypes): Ember, Tide and Breaker locked on a new profile, looked
at and never taken; Tide opened by a Fire guardian deleted (BlastMan, by the
autopilot), Ember not by the same win outside HeatCross; and a run
started with either draws from its own 30 (Ember's first chip GrasSeed F,
Tide's TrnArrw1 A, dealt in a battle's hand). Ember's own milestone, a
guardian deleted in HeatCross, is test_folders' (the guardian's record of
the form his last battle was won in). Breaker opens with a battle won
with three of the enemies' panels standing or fewer (Geddon's holes, the
Mettaur deleted before they fill again), and not with a plain win."""

SETUP = '--scene setup'
FOLDER_ROW = ('repeat', 'press DOWN; wait 6', 'row=folder', 8)
# (a Mettaur's battle on a layer, onehit: the Custom screen closed with
# `pick` pressed first, the chip used where one was picked, then the buster
# at the Mettaur in MegaMan's row until it is deleted; the results passed)
def mettaur(pick, use):
    return [
        ('do', 'foes 01@52'),
        ('until', 'battlestep=custom', 900),
        ('do', f'wait 30; {pick}press START; wait 20; press A'),
        ('until', 'battlestep=fight', 600),
        ('do', f'wait 30; {use}' + 'hold B 4; wait 20; ' * 6),
        ('until', 'battlestep=won', 900),
        ('do', 'wait 60; mash A 240; wait 60'),
        ('expect', 'screen!=battle'),
    ]


# (a run's first layer, MegaMan free on it, a Mettaur's battle at once: the hand dealt)
def first_hand(folder):
    return f'layer --seed 15 --net-biome 0 --setup short,{folder},0,0 --dev god,quiet,onehit'

MANY = {
    'locked-on-a-new-profile': dict(
        GUARDS='Ember, Tide and Breaker locked, their hints shown, A on them refused: the run keeps Standard.',
        START=SETUP, STEPS=[
            FOLDER_ROW,
            ('expect', 'shelf~Ember:locked,Tide:locked,Breaker:locked'),
            ('do', 'press LEFT; wait 6'),             # round the shelf: the last, Breaker
            ('expect', 'folderlook=Breaker'),
            ('expect', 'folderstate=locked'),
            ('do', 'press A; wait 6'),
            ('expect', 'startfolder=Standard'),
            ('do', 'press LEFT; wait 6'),
            ('expect', 'folderlook=Tide'),
            ('expect', 'folderstate=locked'),
            ('do', 'press A; wait 6'),
            ('expect', 'startfolder=Standard'),
            ('do', 'press LEFT; wait 6'),
            ('expect', 'folderlook=Ember'),
            ('expect', 'folderstate=locked'),
            ('do', 'press LEFT; wait 6'),             # past any id no folder holds, to the folder before
            ('expect', 'folderlook!=Ember'),
            ('expect', 'folderstate=locked'),
        ]),
    'tide-opens-with-a-fire-guardian': dict(
        GUARDS='BlastMan deleted as the act\'s guardian: Tide open at the next setup and taken; Ember still locked.',
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 12 --dev onehit,god', STEPS=[
            ('until', 'guardian=BlastMan beaten', 12000),
            ('restart', SETUP),
            ('expect', 'shelf~Ember:locked,Tide:open'),
            FOLDER_ROW,
            ('do', 'press LEFT; wait 6; press LEFT; wait 6'),   # past Breaker, the last
            ('expect', 'folderlook=Tide'),
            ('expect', 'startfolder=Tide'),
        ]),
    'an-ember-run-draws-from-ember': dict(
        GUARDS="A run started with Ember: its folder is Ember's, and a battle's hand comes from it.",
        START=first_hand(9), STEPS=[
            ('expect', 'startfolder=Ember'),
            ('expect', 'folder~first GrasSeed F'),
            ('do', 'foes 01@52'),
            ('until', 'drawn~68F|drawn~20F|drawn~107|drawn~110H', 900),
        ]),
    'a-tide-run-draws-from-tide': dict(
        GUARDS="A run started with Tide: its folder is Tide's, and a battle's hand comes from it.",
        START=first_hand(10), STEPS=[
            ('expect', 'startfolder=Tide'),
            ('expect', 'folder~first TrnArrw1 A'),
            ('do', 'foes 01@52'),
            ('until', 'drawn~24A|drawn~27T|drawn~69A', 900),
        ]),
    'a-breaker-run-draws-from-breaker': dict(
        GUARDS="A run started with Breaker: its folder is Breaker's, and a battle's hand comes from it.",
        START=first_hand(11), STEPS=[
            ('expect', 'startfolder=Breaker'),
            ('expect', 'folder~first AreaGrab B'),
            ('do', 'foes 01@52'),
            ('until', 'drawn~163B|drawn~89A|drawn~167A|drawn~101A', 900),
        ]),
    'breaker-opens-on-thin-ground': dict(
        GUARDS="Geddon used, the Mettaur deleted before the holes fill: a win on one enemy panel, Breaker open at the next setup.",
        START=first_hand(0), STEPS=[
            ('do', 'chip 167 A 30'),
            *mettaur('press A; wait 20; ', 'wait 60; hold A 6; wait 30; hold A 6; wait 150; '),
            ('restart', SETUP),
            ('expect', 'shelf~Breaker:open'),
        ]),
    'breaker-not-by-a-plain-win': dict(
        GUARDS="The same Mettaur deleted by the buster, its side whole: Breaker still locked.",
        START=first_hand(0), STEPS=[
            *mettaur('', ''),
            ('restart', SETUP),
            ('expect', 'shelf~Breaker:locked'),
        ]),
}
