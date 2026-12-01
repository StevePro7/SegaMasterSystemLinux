#!/usr/bin/env python3
"""Differential check of the C ports against the original Z80 asm, run in the SDCC Z80 simulator.

  python run_verify.py            # all tests
  python run_verify.py 1 3        # selected tests
  python run_verify.py --trials 2000 --seeds 4

Builds tools/verify/harness.c twice (tools/work/verify/oracle = pristine baseline asm, tools/work/verify/prod =
current dev/ sources), runs both in sz80 and compares the per-trial result checksums.
"""
import argparse, os, re, shutil, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
DEV = os.path.join(ROOT, 'dev')
TMP = os.path.join(ROOT, 'tools', 'work', 'verify')
SDCC = r'C:\Program Files\SDCC\bin'
ENV = dict(os.environ, PATH=SDCC + os.pathsep + os.environ['PATH'])

TESTS = {
    1: 'orig_stage_sequencer ($050A)',
    2: 'orig_stage_start ($06A9)',
    3: 'orig_stage_timer ($0934)',
    4: '$0A40 object clear (asm shim -> C)',
    5: '$0F99 pool scan (asm shim -> C)',
    6: 'gameplay soak (boot + frames, all routines)',
}
# C modules that make up the production image (compiled with the same flags as dev/build.bat).
PROD_C = ['engine/pool_manager.c', 'engine/map_manager.c', 'engine/stage_manager.c',
          'object/sprite_object.c', 'object/original_ram.c']
CFLAGS = ['-mz80', '--opt-code-speed', '--std-c99']
DATA_LOC = '0x9000'
DUMP_SIZE = 0x620 + 0x10 + 16
MUTATIONS = []   # (relative C file, old text, new text): applied to the copied sources only, to prove the harness catches bugs


def sh(cmd, cwd, check=True, input=None, timeout=300):
    r = subprocess.run(cmd, cwd=cwd, env=ENV, capture_output=True, text=True, input=input, timeout=timeout)
    if check and r.returncode != 0:
        sys.exit('FAILED: %s\n%s%s' % (' '.join(cmd), r.stdout, r.stderr))
    return r


LABEL_DEF = re.compile(r'^\s+([0-9A-F]{6})\s+\d+ ([A-Za-z_]\w*)::?\s*$')
GLOBALIZE = re.compile(r'(?m)^(_(?:LABEL|DATA)_[0-9A-F]+_):(\r?)$')


def asm_labels(text, workdir, name):
    """Assemble text; return [(label, module-relative address)] in source order."""
    os.makedirs(workdir, exist_ok=True)
    open(os.path.join(workdir, name + '.s'), 'w', newline='').write(text)
    sh(['sdasz80', '-plosgffjy', name + '.rel', name + '.s'], workdir)
    labels = []
    for line in open(os.path.join(workdir, name + '.lst')):
        m = LABEL_DEF.match(line.rstrip('\n'))
        if m:
            labels.append((m.group(2), int(m.group(1), 16)))
    return labels


def pad_before(text, label, n):
    """Insert .ds n before the line defining label (and before any label group directly above it)."""
    lines = text.split('\n')
    i = next(k for k, l in enumerate(lines) if re.match(r'^%s::?$' % re.escape(label), l.rstrip('\r')))
    while i > 0 and re.match(r'^[A-Za-z_]\w*::?$', lines[i - 1].rstrip('\r')):
        i -= 1
    lines.insert(i, '\t.ds %d' % n)
    return '\n'.join(lines)


_aligned = None


def aligned_asm():
    """(oracle_text, prod_text) with .ds padding so every label both builds share sits at the same address.

    The ports shrink/remove asm, which shifts the ROM data tables whose addresses are stored in RAM,
    so without this the two builds' RAM would differ for reasons unrelated to behaviour. Every
    $xxxx routine/table label is made global so the harness can call/inspect it by name.
    """
    global _aligned
    if _aligned:
        return _aligned
    base = GLOBALIZE.sub(r'\1::\2', open(os.path.join(HERE, 'baseline', 'original_game_z80.s'), newline='').read())
    prod = GLOBALIZE.sub(r'\1::\2', open(os.path.join(DEV, 'source', 'original_game_z80.s'), newline='').read())
    lw = os.path.join(TMP, 'layout')
    bl = asm_labels(base, lw, 'base')
    pl = asm_labels(prod, lw, 'prod')
    bd, pd = dict(bl), dict(pl)
    common = [l for l, _ in pl if l in bd]
    pad_base, pad_prod = [], []
    for prev, l in zip(common, common[1:]):
        gb, gp = bd[l] - bd[prev], pd[l] - pd[prev]
        if gb > gp:
            pad_prod.append((l, gb - gp))
        elif gp > gb:
            pad_base.append((l, gp - gb))
    for l, n in pad_prod:
        prod = pad_before(prod, l, n)
    for l, n in pad_base:
        base = pad_before(base, l, n)
    bd = dict(asm_labels(base, lw, 'base'))
    pd = dict(asm_labels(prod, lw, 'prod'))
    off = [l for l in pd if l in bd and bd[l] != pd[l]]
    if off:
        sys.exit('layout alignment failed for labels, e.g. %s' % off[:5])
    _aligned = (base, prod)
    return _aligned


def build(kind, test, trials, seed, dump):
    d = os.path.join(TMP, kind)
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d, exist_ok=True)
    extra = []
    if kind == 'oracle':
        open(os.path.join(d, 'asm.s'), 'w', newline='').write(aligned_asm()[0])
    else:
        open(os.path.join(d, 'asm.s'), 'w', newline='').write(aligned_asm()[1])
        # mirror dev/ so the relative #includes resolve
        shutil.copytree(DEV, os.path.join(d, 'dev'), ignore=shutil.ignore_patterns(
            '*.rel', '*.adb', '.vs', '.vscode', '*.sms', '*.map', '*.cdb', '*.db', '*.ilk', '*.pdb', '*.obj'))
        for rel, old, new in MUTATIONS:
            f = os.path.join(d, 'dev', rel)
            txt = open(f, newline='').read()
            if old not in txt:
                sys.exit('mutation target not found in %s: %r' % (rel, old))
            open(f, 'w', newline='').write(txt.replace(old, new, 1))
        for i, c in enumerate(PROD_C):
            sh(['sdcc'] + CFLAGS + ['--peep-file', os.path.join(DEV, 'peep-rules.txt'), '-c',
                os.path.join('dev', c), '-o', 'm%d.rel' % i], d)
            extra.append('m%d.rel' % i)
    sh(['sdasz80', '-plosgffjy', 'asm.rel', 'asm.s'], d)
    shutil.copy(os.path.join(HERE, 'glue.s'), d)
    shutil.copy(os.path.join(HERE, 'harness.c'), d)
    sh(['sdasz80', '-plosgffjy', 'glue.rel', 'glue.s'], d)
    defs = ['-DTEST=%d' % test, '-DTRIALS=%d' % trials, '-DSEED=%d' % seed, '-DDUMP=%d' % dump]
    sh(['sdcc'] + CFLAGS + defs + ['-c', 'harness.c'], d)
    sh(['sdcc', '-mz80', '--data-loc', DATA_LOC, '-o', 'h.ihx', 'harness.rel', 'glue.rel', 'asm.rel'] + extra, d)
    syms = {}
    for line in open(os.path.join(d, 'h.map')):
        m = re.match(r'\s+([0-9A-F]{8})\s+(_\w+)\s', line)
        if m:
            syms[m.group(2)] = int(m.group(1), 16)
    return d, syms


def sim_dump(d, ranges):
    cmds = 'set error stack off\nrun\n' + ''.join('dump rom 0x%x 0x%x 8\n' % (a, a + n - 1) for a, n in ranges) + 'quit\n'
    r = sh(['sz80', '-t', 'Z80', '-q', 'h.ihx'], d, check=False, input=cmds, timeout=600)
    out = r.stdout
    if 'Halted' not in out:
        return None, out
    data = {}
    for line in out.splitlines():
        m = re.match(r'^0x([0-9a-f]{4})\s+((?:[0-9a-f]{2}\s+)+)', line)
        if m:
            addr = int(m.group(1), 16)
            for i, t in enumerate(m.group(2).split()[:8]):
                data[addr + i] = int(t, 16)
    return data, out


def run_one(kind, test, trials, seed, dump):
    d, syms = build(kind, test, trials, seed, dump)
    s1, s2, dbuf, done = syms['_res_s1'], syms['_res_s2'], syms['_dump_buf'], syms['_report_done']
    ranges = [(done, 2), (s1, trials * 2), (s2, trials * 2)]
    if dump >= 0:
        ranges.append((dbuf, DUMP_SIZE))
    data, out = sim_dump(d, ranges)
    if data is None:
        return None, out
    w = lambda a: data[a] | (data[a + 1] << 8)
    if w(done) != 0xD00E:
        return None, 'harness did not finish\n' + out
    res = {'s1': [w(s1 + 2 * i) for i in range(trials)], 's2': [w(s2 + 2 * i) for i in range(trials)]}
    if dump >= 0:
        res['dump'] = [data[dbuf + i] for i in range(DUMP_SIZE)]
    return res, out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('tests', nargs='*', type=int)
    ap.add_argument('--trials', type=int, default=2000)
    ap.add_argument('--mutate', action='append', default=[], metavar='FILE|OLD|NEW', help='inject a bug into the copied sources (harness self-test)')
    ap.add_argument('--seeds', type=int, default=1, help='repeat with this many different seed offsets')
    a = ap.parse_args()
    tests = a.tests or sorted(TESTS)
    for m in a.mutate:
        MUTATIONS.append(tuple(m.split('|', 2)))
    failed = False
    for t in tests:
        total = bad = 0
        first = None
        errored = False
        for s in range(a.seeds):
            seed = s * a.trials
            o, oo = run_one('oracle', t, a.trials, seed, -1)
            p, po = run_one('prod', t, a.trials, seed, -1)
            if o is None or p is None:
                print('TEST %d %-40s ERROR\n--- oracle ---\n%s\n--- prod ---\n%s' % (
                    t, TESTS[t], oo[-1500:] if o is None else 'ok', po[-1500:] if p is None else 'ok'))
                failed = errored = True
                break
            for i in range(a.trials):
                total += 1
                if (o['s1'][i], o['s2'][i]) != (p['s1'][i], p['s2'][i]):
                    bad += 1
                    if first is None:
                        first = (seed, i)
        if errored:
            continue
        print('TEST %d %-40s %s  (%d trials, %d mismatches)' % (t, TESTS[t], 'PASS' if bad == 0 else 'FAIL', total, bad))
        if bad:
            failed = True
            seed, i = first
            o, _ = run_one('oracle', t, a.trials, seed, i)
            p, _ = run_one('prod', t, a.trials, seed, i)
            print('  first mismatch: seed offset %d trial %d' % (seed, i))
            for k in range(len(o['dump'])):
                if o['dump'][k] != p['dump'][k]:
                    if k >= 0x630:
                        print('  reg byte %d: oracle %02X prod %02X' % (k - 0x630, o['dump'][k], p['dump'][k]))
                    else:
                        addr = 0xC000 + k if k < 0x620 else 0xDE00 + (k - 0x620)
                        print('  %04X: oracle %02X  prod %02X' % (addr, o['dump'][k], p['dump'][k]))
    sys.exit(1 if failed else 0)


if __name__ == '__main__':
    main()
