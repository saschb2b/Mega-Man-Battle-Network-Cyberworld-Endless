"""A layer on the spare homepage one of home's rooms had borrowed
(docs/world/home/lans-hp.md, issue #1439). Home was set up beside the first
way's layer, and told its rooms by their map alone: another way's layer, or
a trip back's, opened as the Virus Den, the NetCafe or its washroom, with
no way out. The seeds put each room's homepage on a way."""

DEN, CAFE = ' --dev viruses=1', ' --dev friends=3'
FREE = ('until', 'held=none', 600)
ARRIVED = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]
PANEL = [('do', 'place 267 0 1; wait 10; hold UP+RIGHT 25'), ('until', 'ways=up', 300)]
TAKE = [('until', 'wayready=yes', 200), ('repeat', 'press A; wait 30', 'ways=none', 10),
        ('until', 'where=layer', 900), ('repeat', 'mash A 60', 'held=none', 30)]
SECOND = PANEL + [('do', 'press DOWN; wait 10')]
HOME = [('do', 'home; wait 60'), ('until', "place=Lan's HP", 1500)] + ARRIVED


def home(depth, seed, dev):
    return f'--scene home --run-depth {depth} --seed {seed}{dev}'


def way(area, layer):
    return SECOND + [('expect', 'wayto=' + area)] + TAKE + [
        ('expect', f'layer={layer}'), ('expect', 'area=' + area), ('expect', 'backdrop=own')]


MANY = {
    'den': dict(
        GUARDS="The second way's ACDC HP on the homepage the Virus Den had: layer 10 in its own colours, no den.",
        START=home(10, 14, DEN), STEPS=ARRIVED + way('ACDC HP', 10)),
    'cafe': dict(
        GUARDS="The second way's homepage on the one Roll's NetCafe had: layer 4, its own balloons and no cafe.",
        START=home(4, 12, CAFE), STEPS=ARRIVED + way('Aquarium HP', 4)),
    'washroom': dict(
        GUARDS="The second way's Sky HP on the homepage the cafe's washroom had is layer 4.",
        START=home(4, 14, CAFE), STEPS=ARRIVED + way('Sky HP', 4)),
    'back': dict(
        GUARDS="A trip back to ACDC HP over the den is layer 8, and home again the den stands as it did.",
        START=home(10, 5, DEN), STEPS=ARRIVED + PANEL + [
            ('do', 'press R; wait 20'), ('expect', 'wayto=ACDC HP')] + TAKE + [
            ('expect', 'layer=8'), ('expect', 'area=ACDC HP'), ('expect', 'back=from layer 10'),
        ] + HOME + [
            ('do', 'wait 60; place 144 60 3; wait 10; hold DOWN+RIGHT 40; wait 200'),
            ('expect', 'place=Virus Den'), ('expect', 'bay=Virus Den'),
        ]),
    'back-second-slot': dict(
        GUARDS="ACDC HP waits behind the pad, so the den has the other homepage: a trip back to Green HP over it is layer 5.",
        START=home(10, 61, DEN), STEPS=ARRIVED + PANEL + [
            ('do', 'press R; wait 20; press DOWN; wait 10'), ('expect', 'wayto=Green HP')] + TAKE + [
            ('expect', 'layer=5'), ('expect', 'area=Green HP'), ('expect', 'backdrop=own'),
        ]),
    'next-visit': dict(
        GUARDS="The den's homepage at one visit, the next act's first way: ACDC HP behind its own backdrop, not the den's.",
        START=home(9, 1, DEN), STEPS=ARRIVED + PANEL + TAKE + [
            ('expect', 'layer=9'),
        ] + HOME + PANEL + [('expect', 'wayto=ACDC HP')] + TAKE + [
            ('expect', 'layer=10'), ('expect', 'area=ACDC HP'), ('expect', 'backdrop=own'),
        ]),
}
