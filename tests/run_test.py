#!/usr/bin/env python3
"""run_test.py [--khvcemu DIR] [--dump DIR] [--kh MOD|orig] [--swv MOD|orig] [--world]: boots the game in
khvcemu, headless and on a virtual clock, with the built modules in place of the originals.

A scratch copy of the dump is made (mif/ and mod/, ~2 MB) with the chosen kh.mod and swv21brew.mod, and the
emulator runs it like khvcemu's own tests/test_game.py: 11 s of game time must give more than 200 frames, no
CPU fault and a drawn title screen (over 20 % of the pixels lit) with swerve.m3g loaded by the 3D engine.
With --world it then starts a new game and plays until the first level (the training scene, training.m3g)
has loaded and run for five seconds (Continue is pressed whenever the game draws it), which exercises the 3D
engine's loader, the PNG and zlib code and the renderer. khvcemu's speed patches are not applied to a rebuilt engine (the emulator does not recognise it),
which the emulator logs. Nothing in khvcemu is changed."""
import argparse
import os
import re
import shutil
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--khvcemu', default=os.path.normpath(os.path.join(HERE, '..', '..', '..', '..')),
                    help='the khvcemu checkout (default: the one this repository sits in)')
    ap.add_argument('--dump', default=None, help="the game's dump folder with mif/ and mod/ (default khvcemu/dumps)")
    ap.add_argument('--kh', default='orig', help='kh.mod to run, or orig (default)')
    ap.add_argument('--swv', default='orig', help='swv21brew.mod to run, or orig (default)')
    ap.add_argument('--world', action='store_true', help='also start a new game and play the first level')
    ap.add_argument('--keep', action='store_true', help='keep the scratch copy of the dump')
    ap.add_argument('--log', metavar='FILE', help="write the emulator's log to FILE")
    a = ap.parse_args()
    dump = a.dump or os.path.join(a.khvcemu, 'dumps')
    sys.path.insert(0, a.khvcemu)
    import numpy as np
    from khvcemu.keys import AVK
    from khvcemu.runtime import Emulator

    tmp = tempfile.mkdtemp(prefix='khvcdecomp_run_')
    root = os.path.join(tmp, 'dump')
    shutil.copytree(os.path.join(dump, 'mif'), os.path.join(root, 'mif'))
    shutil.copytree(os.path.join(dump, 'mod'), os.path.join(root, 'mod'))
    for p in os.listdir(dump):
        if p.lower().endswith('.dat'):
            shutil.copy(os.path.join(dump, p), root)
    for name, folder, choice in (('kh.mod', '11839', a.kh), ('swv21brew.mod', '14957', a.swv)):
        if choice != 'orig':
            shutil.copy(choice, os.path.join(root, 'mod', folder, name))
    print('kh.mod: %s, swv21brew.mod: %s' % (a.kh, a.swv))

    logs = []
    opened = []

    class Rec:
        def on_file_opened(self, name, mode):
            opened.append(name.lower())

    emu = Emulator(root, os.path.join(tmp, 'data'), realtime=False, audio=False, verbose=a.world, log=logs.append)
    emu.hooks.append(Rec())

    def run(ms, keys=(), until=None, auto=False):
        events = []
        for t, k in keys:
            events += [(t, 'down', k), (t + 150, 'up', k)]
        events.sort()
        t, mark = 0, len(logs)
        while t < ms:
            while events and events[0][0] <= t:
                _, what, k = events.pop(0)
                (emu.key_down if what == 'down' else emu.key_up)(AVK[k])
            emu.advance(10)
            emu.run_due()
            t += 10
            if auto and t % 1500 == 0:
                drawn = [m.group(1) for l in logs[mark:] if 'DrawText' in l for m in [re.search(r"'(.*)'", l)] if m]
                mark = len(logs)
                if 'Continue' in drawn:
                    events += [(t, 'down', 'SOFT1'), (t + 150, 'up', 'SOFT1')]
                    events.sort()
            if until and until():
                break
        return t

    fails = []
    emu.start()
    run(11000)
    lit = float(np.count_nonzero(emu.last_frame)) / emu.last_frame.size if emu.last_frame is not None else 0.0
    print('title: %d frames, %d faults, %.0f%% of the screen lit, swerve.m3g %s' % (
        emu.frames, emu.faults, 100 * lit, 'loaded' if 'swerve.m3g' in opened else 'NOT loaded'))
    if emu.frames <= 200:
        fails.append('fewer than 200 frames in 11 s')
    if emu.faults:
        fails.append('%d CPU faults' % emu.faults)
    if lit <= 0.2:
        fails.append('the title screen is not drawn')
    if 'swerve.m3g' not in opened:
        fails.append('the 3D engine did not load swerve.m3g')
    def show(mark):
        for l in logs[mark:]:
            if 'speed patches' in l or 'fault' in l.lower() or 'exception' in l.lower() or 'unmapped' in l.lower():
                print('  ' + l.strip()[:300])
    show(0)
    mark = len(logs)

    if a.world and not fails:
        n0 = len(opened)
        t = run(90000, keys=[(500, 'SELECT')], auto=True, until=lambda: 'training.m3g' in opened[n0:])
        f0 = emu.frames
        run(5000)
        scene = [n for n in opened[n0:] if n.endswith('.m3g')]
        print('new game: the level loaded after %d ms, %d frames in the next 5 s, %d faults, m3g files: %s' % (
            t, emu.frames - f0, emu.faults, ' '.join(scene[:10])))
        show(mark)
        if emu.faults:
            fails.append('%d CPU faults after the title' % emu.faults)
        if 'training.m3g' not in opened[n0:]:
            fails.append('the first level did not load')
        elif emu.frames - f0 < 20:
            fails.append('the level does not render')
    if a.log:
        with open(a.log, 'w', encoding='utf-8') as f:
            f.write('\n'.join(logs))
    for f in fails:
        print('FAIL: ' + f)
    print('FAILED' if fails else 'OK')
    if not a.keep:
        shutil.rmtree(tmp, ignore_errors=True)
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
