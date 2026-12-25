"""BlastMan's field (docs/game/bosses/guardians.md, His field). His hot wind
crosses every panel, and only a metal cube stops it: BN6's own battles
against him stand two on the field, by his version, and MegaMan and him
where they fit. A player met him on a bare field and could not dodge."""


# (onehit: a short fight; hp=2000: his wind does not end it before that hit)
def fight(depth, version, stands, cubes, guards):
    return dict(GUARDS=guards, START=f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth {depth} --guardian 12 --dev onehit,quiet,hp=2000', STEPS=[
        ('until', 'battle=guardian', 4000),
        ('expect', f'version={version}'),
        ('until', 'phase=custom', 600),
        ('expect', f'metalcubes={cubes}'),               # each its column, then its row
        ('expect', f'megaman=stands {stands}'),
        ('expect', 'megamanpanel=plain'),
        ('until', 'guardian=BlastMan beaten', 4000),     # and the fight goes on to its end round them
    ])


MANY = {
    # (his wind comes from the right alone: the row behind the cube in the first is the shelter)
    'v1': fight(3, 0, 'column 2 row 2', '13 41', 'BlastMan V1 with the metal cubes of BN6\'s battle against him.'),
    # (from any side: the shelter is round the cube in the middle of MegaMan's area)
    'ex': fight(12, 1, 'column 1 row 2', '22 52', 'BlastMan EX with his two, and MegaMan behind the one in his area.'),
}
