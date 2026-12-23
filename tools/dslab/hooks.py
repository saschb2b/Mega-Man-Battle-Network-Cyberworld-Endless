"""hooks.py SPU.cpp: the emulator's sound unit made to tell dshost.cpp of each
write to its registers, each question whether a channel still sounds and each
sample it mixes. Nothing of what it does changes."""
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
s = path.read_text()


def insert(before, new):
    global s
    assert s.count(before) == 1, before
    s = s.replace(before, new)


NAMESPACE = 'namespace melonDS\n{\n'
insert(NAMESPACE, 'void (*spu_told)(melonDS::u32 addr, melonDS::u32 val, int size);\n'
       'void (*spu_asked)(int channel, bool sounds);\nvoid (*spu_mixed)(melonDS::s16 left, melonDS::s16 right);\n' + NAMESPACE)
for bits in (8, 16, 32):
    head = f'void SPU::Write{bits}(u32 addr, u{bits} val)\n{{\n'
    insert(head, head + f'    if (spu_told) spu_told(addr, val, {bits // 8});\n')
    head = f'u{bits} SPU::Read{bits}(u32 addr)\n{{\n'
    low = 'addr & 0xF) == 3' if bits == 8 else 'addr & 0xF) < 4'
    insert(head, head + f'    if (spu_asked && addr < 0x04000500 && ({low}) '
           'spu_asked((addr >> 4) & 0xF, Channels[(addr >> 4) & 0xF].Cnt >> 31);\n')
MIC = '    NDS.Mic.Advance(spucycles << 1);\n'
insert(MIC, '    if (spu_mixed) spu_mixed(output[0], output[1]);\n' + MIC)
path.write_text(s)
