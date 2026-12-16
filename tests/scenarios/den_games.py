"""The three story games start from the host's card and stay off the battle clock."""

HOME = 'CYBERWORLD_STATE_POS=1 --scene home --run-depth 7 --seed 3 --dev god,onehit,viruses='
MANOR, CASTLE, SCHOOL = (HOME + hex(2 | 1 << ai) for ai in (12, 4, 2))
ENTER = [
    ('do', 'wait 590; mash A 600; wait 60; place 176 118 3; wait 30; press A; wait 175'),
    ('expect', 'place=Virus Den'), ('keep', 'pos'), ('keep', 'folder'),
    ('do', 'press L; wait 22; press RIGHT; wait 13; press UP; wait 13'),
]
OPEN = ENTER + [('do', 'press A; wait 81')]
BACK = [('do', 'press B; wait 28'), ('expect', 'pond~game 0'), ('same', 'pos'), ('same', 'folder')]
# The first call grows from two signals. The last three include a repeat.
TUNE = ['DOWN', 'LEFT', 'RIGHT', 'UP', 'RIGHT', 'RIGHT', 'DOWN']


def repeat_call(n):
    return [
        ('until', f'school~2 notes {n} step 0', 380),
        ('do', '; '.join(f'press {key}; wait 9' for key in TUNE[:n])),
        ('expect', f'school~4 notes {n} step 0'),
    ]


MANY = {
    'walk-up': dict(
        GUARDS="Select beside Swordy opens its own game. Back out before impact and leave the folder alone.",
        START=CASTLE,
        STEPS=ENTER[:2] + [
            ('do', 'place -126 160 1; wait 15'), ('expect', 'garden=near 4'),
            ('keep', 'pos'), ('keep', 'folder'), ('do', 'hold SELECT 75; wait 4'),
            ('expect', 'play~4 window 0'), ('do', 'hold UP 9'),
            ('expect', 'castle~cut 1 swing 9'),
        ] + BACK + [('expect', 'pond~keepsakes 0')],
    ),
    'manor-lights': dict(
        GUARDS="Hold through entry, flip just four on impact, solve in three and keep the new puzzle and record.",
        START=MANOR,
        STEPS=ENTER + [
            ('expect', 'den~12 action 0'), ('do', 'hold A 120; wait 3'),
            ('expect', 'manor~39168 lit 4 at 0 0 moves 0 cast 0'),
            ('do', 'press UP; press LEFT; hold A 15'), ('expect', 'manor~lit 4 at 0 0 moves 0 cast 15'),
            ('do', 'hold A 1'), ('expect', 'manor~lit 8 at 0 0 moves 1 cast 16'),
            ('do', 'hold A 65; wait 4; press RIGHT; press RIGHT; press A; wait 60'),
            ('expect', 'manor~lit 12 at 2 0 moves 2'), ('do', 'press LEFT; press DOWN; press DOWN; press A; wait 119'),
            ('expect', 'manor~65535 lit 16 at 1 2 moves 3'), ('expect', 'story~240 best 240 round 0 care 1'),
            ('expect', 'pond~keepsakes 4'), ('do', 'press A; wait 49'),
            ('expect', 'manor~39270 lit 8 at 0 0 moves 0'), ('expect', 'story~0 best 240 round 1 care 1'),
        ] + BACK + [('restart', MANOR)] + OPEN + [
            ('expect', 'manor~39270 lit 8 at 0 0 moves 0'), ('expect', 'story~0 best 240 round 1 care 1'),
        ] + BACK,
    ),
    'last-wick': dict(
        GUARDS="Leaving during a cast spends nothing. The last wick ends an unsolved wall and earns care.",
        START=MANOR,
        STEPS=OPEN + [('do', 'hold A 19')] + BACK + [
            ('expect', 'pond~keepsakes 0'), ('restart', MANOR),
        ] + OPEN + [
            ('expect', 'story~0 best 0 round 0 care 0'), ('do', 7 * 'press A; wait 56; ' + 'press A; wait 124'),
            ('expect', 'manor~39168 lit 4 at 0 0 moves 8'), ('expect', 'story~40 best 40 round 0 care 1'),
            ('expect', 'play~replay 1'),
        ] + BACK,
    ),
    'castle-cut': dict(
        GUARDS="Read the two reaches and find the better cut in every mixed group. Score on contact only.",
        START=CASTLE,
        STEPS=OPEN + [
            ('do', 'wait 183; hold UP+RIGHT 8; wait 4'), ('expect', 'castle~0 cut 0 swing 0 time 0 wide 2 long 0'),
            ('do', 'hold UP 15'), ('expect', 'castle~cut 1 swing 15'), ('expect', 'story~0 best 0'),
            ('do', 'hold UP 1'), ('expect', 'story~32 best 0'), ('expect', 'pond~hits 1'),
            ('do', 'hold UP 45; wait 4'), ('expect', 'castle~1 cut 0 swing 0'), ('expect', 'castle~wide 0 long 1'),
            ('do', 'press RIGHT; wait 55; press UP; wait 55; press RIGHT; wait 55'),
            ('expect', 'castle~wide 2 long 1 streak 4'), ('expect', 'story~120 best 0'),
            ('do', 'press UP; wait 55; press UP; wait 55'), ('expect', 'castle~wide 1 long 2 streak 6'),
            ('do', 'press RIGHT; wait 55; press UP; wait 55; press RIGHT; wait 55; press RIGHT; wait 110'),
            ('expect', 'story~420 best 420 round 0 care 1'), ('expect', 'pond~keepsakes 8'),
            ('expect', 'castle~streak 10'), ('expect', 'play~replay 1'),
        ] + BACK,
    ),
    'castle-miss': dict(
        GUARDS="Taking the smaller group breaks the chain. A timeout advances the rack and clears the chain too.",
        START=CASTLE,
        STEPS=OPEN + [
            ('do', 'press UP; wait 51; press UP; wait 55'), ('expect', 'story~42 best 0'),
            ('expect', 'castle~streak 0'), ('do', 'press UP; wait 50'), ('expect', 'castle~streak 1'),
            ('do', 'wait 150'), ('expect', 'castle~streak 0'), ('do', 'wait 1020'),
            ('expect', 'story~74 best 74 round 0 care 1'), ('expect', 'play~replay 1'),
        ] + BACK,
    ),
    'school-call': dict(
        GUARDS="Watch safely, then echo a growing call up to seven, including the repeated direction.",
        START=SCHOOL,
        STEPS=OPEN + [
            ('expect', 'school~0 notes 2'), ('do', 'press A; hold RIGHT 85; wait 8'),
            ('expect', 'school~2 notes 2 step 0 lives 2'),
        ] + sum((repeat_call(n) for n in range(2, 8)), []) + [
            ('do', 'wait 120'), ('expect', 'story~270 best 270 round 0 care 1'),
            ('expect', 'pond~keepsakes 16'), ('expect', 'play~replay 1'),
            ('do', 'press A; wait 50'), ('expect', 'school~0 notes 2 step 0 lives 2'),
            ('expect', 'story~0 best 270 round 1 care 1'),
        ] + BACK,
    ),
    'school-retry': dict(
        GUARDS="Show the missed note, replay the same call and never pay twice for the same prefix.",
        START=SCHOOL,
        STEPS=OPEN + [
            ('do', 'press A; wait 97; press DOWN; press RIGHT'),
            ('expect', 'school~3 notes 2 step 1 lives 1 signal 3'), ('expect', 'story~10 best 0'),
            ('until', 'school~2 notes 2 step 0 lives 1', 200), ('do', 'press DOWN'),
            ('expect', 'story~10 best 0'), ('do', 'press RIGHT; wait 109'),
            ('expect', 'story~10 best 10 round 0 care 1'), ('expect', 'play~replay 1'),
        ] + BACK,
    ),
    'school-zero': dict(
        GUARDS="A scoreless round still counts, survives a restart and leaves a keepsake without a new best.",
        START=SCHOOL,
        STEPS=OPEN + [
            ('do', 'press A; wait 97; press UP; wait 158; press UP; wait 123'),
            ('expect', 'story~0 best 0 round 0 care 1'), ('expect', 'pond~keepsakes 16'),
            ('restart', SCHOOL),
        ] + OPEN + [('expect', 'story~0 best 0 round 1 care 1'), ('expect', 'pond~keepsakes 16')] + BACK,
    ),
}
