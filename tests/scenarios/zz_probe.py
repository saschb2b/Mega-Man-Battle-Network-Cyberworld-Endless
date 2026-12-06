"""A probe of the team board: Colonel alone liberating after phase 4, its BonusPanel taken (not kept)."""
import sys
sys.path.insert(0, '/src/tests/scenarios')
from liberation_board import RESULT, Course
c = Course(('expect', 'mate1=Colonel 200/200 ready'))
for _ in range(4):
    c.command('next').take().win(1)
    c.add(RESULT, ('repeat', 'press A; wait 20', 'inplay=Colonel', 40), ('repeat', 'press A; wait 20', 'board=move', 40))
    c.command('next').take().win(1).paged()
c.add(('do', 'press R; wait 10'), ('repeat', 'press A; wait 20', 'inplay=Colonel', 40), ('repeat', 'press A; wait 20', 'board=move', 40))
c.bonus()
for _ in range(6):
    c.command('next').take().win(1)
    c.add(RESULT, ('repeat', 'press A; wait 20', 'inplay=MegaMan', 40), ('repeat', 'press A; wait 20', 'board=move', 40))
    c.passed('next').add(('repeat', 'press A; wait 20', 'board=move', 60))
    c.add(('do', 'press R; wait 10'), ('repeat', 'press A; wait 20', 'inplay=Colonel', 40), ('repeat', 'press A; wait 20', 'board=move', 40))
c.add(('expect', 'darkholes=99'))
MANY = {'probe': dict(START='CYBERWORLD_EMU_DEBUG=1 --scene emu --seed 5 --run-depth 5 --dev dark,god,souls=1', GUARDS='the board fights', STEPS=c.steps, NEEDS=('bn5',))}
