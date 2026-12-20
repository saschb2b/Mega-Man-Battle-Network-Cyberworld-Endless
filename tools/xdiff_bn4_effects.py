"""Frame-exact effects of a BN4 chip played by a native BN6 twin.

The two engines can use different art, sounds and intermediate objects for
the same hit. An explicit effect_hp spec checks the two combatants and
their HP through the entire fight against a measured timeline. See
docs/devtools/differential.md, A BN4 chip's spec.
"""


def combatants(frame, megaman_id):
    """The same two roles in both engines, MegaMan first. A missing or extra actor fails the check."""
    actors = [obj for obj in frame['objs'] if obj.kind == 'T1']
    player = [obj for obj in actors if obj.role[:2] == ('T1', megaman_id)]
    if len(actors) != 2 or len(player) != 1:
        return None
    actors.remove(player[0])
    return tuple((o.role, o.o8(0x12), o.o8(0x13), o.o16(0x24)) for o in player + actors)


def compare_hp(spec, ta, tb, lag, megaman_id):
    """Check both traces at every fight frame, including the frames before, between and after the hits."""
    rows = spec['effect_hp']
    if (len(rows) < 2 or rows[0][0] != 1 or rows[-1][0] > spec['frames'] or
            any(a[0] >= b[0] or a[1:] == b[1:] for a, b in zip(rows, rows[1:]))):
        raise SystemExit('effect_hp needs the initial HP at t1 and each change as [fight frame, MegaMan HP, foe HP]')
    barrier = dict(spec.get('barrier_hp', []))
    shield = None
    changes = {t: (player, foe) for t, player, foe in rows}
    fa, fb = ta['frames'], tb['frames']
    if len(fa) != spec['frames'] or len(fb) != len(fa) + lag:
        return 'FAIL', None, [f'  effect_hp expected {spec["frames"]} frames and lag {lag}, got {len(fa)} and {len(fb)}']
    for frame, song4, song6, count in spec.get('effect_sounds', ()):
        if not (1 <= frame <= len(fa) and count > 0):
            raise SystemExit('effect_sounds needs [fight frame, BN4 song, BN6 song, count]')
        for trace, song in ((fa, song4), (fb[lag:], song6)):
            heard = [f['t'] - trace[0]['t'] + 1 for f in trace for _, s in f['sounds'] if s == song]
            if heard != [frame] * count:
                return 'FAIL', frame, [f'  expected {count} of song {song} at t{frame}, heard at {heard}']
    for t, (a, b) in enumerate(zip(fa, fb[lag:]), 1):
        if a['t'] != t or b['t'] != t + lag:
            return 'FAIL', t, [f'  missing fight frame at t{t}']
        if t in changes:
            expected = changes[t]
        left, right = combatants(a, megaman_id), combatants(b, megaman_id)
        if left is None or left != right or tuple(c[3] for c in left) != expected:
            return 'FAIL', t, [f'  t{t} expected HP {expected}, BN4 {left}, BN6 {right}']
        if 'barrier_hp' in spec:
            if t in barrier:
                shield = barrier[t]
            for f, kind in ((a, 4), (b, 6)):
                data = next(o.coll for o in f['objs'] if o.role[:2] == ('T1', megaman_id))
                # Both traces are in Gregar's collision layout. Each game's
                # native kind must remain in force even between charges.
                actual = data[6], data[0x16], data[0x17]
                if actual != (kind if shield is not None else 0, shield or 0, 0):
                    return 'FAIL', t, [f'  t{t} barrier kind {kind} expected HP {shield}, got {actual}']
    return 'PASS', None, [f'  effect_hp checked positions and HP in both games over {len(fa)} fight frames, changes {changes}']
