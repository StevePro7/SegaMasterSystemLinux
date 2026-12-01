#!/usr/bin/env python3
"""Which instructions of the original asm does a harness test actually execute?

  python coverage.py 1 _LABEL_50A_ _LABEL_97B_      # test 1, routine range [from, to)

Builds the oracle image for the test, runs it in sz80 and reports the source lines of the
range whose first byte was never fetched (from sz80's per-address read statistics).
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import run_verify as rv


def main():
    test, lo_label, hi_label = int(sys.argv[1]), sys.argv[2], sys.argv[3]
    trials = int(sys.argv[4]) if len(sys.argv) > 4 else 2000
    d, syms = rv.build('oracle', test, trials, 0, -1)
    lo, hi = syms[lo_label], syms[hi_label]
    cmds = 'set error stack off\nrun\nstatistic rom 0x%x 0x%x\nquit\n' % (lo, hi - 1)
    out = rv.sh(['sz80', '-t', 'Z80', '-q', 'h.ihx'], d, check=False, input=cmds, timeout=600).stdout
    reads = {}
    for m in re.finditer(r'rom\[0x([0-9a-f]+)\] writes=\s*\d+ \(\s*[\d.]+%\) reads=\s*(\d+)', out):
        reads[int(m.group(1), 16)] = int(m.group(2))
    # asm.lst addresses are module-relative; the module base is the difference for the label
    lst = open(os.path.join(d, 'asm.lst')).read().splitlines()
    rel = {}
    for line in lst:
        m = re.match(r'^\s+([0-9A-F]{6})\s+(\d+) (_\w+)::?\s*$', line)
        if m:
            rel[m.group(3)] = int(m.group(1), 16)
    delta = syms[lo_label] - rel[lo_label]
    total = missed = 0
    cur = None
    for line in lst:
        m = re.match(r'^\s+([0-9A-F]{6})\s+([0-9A-Fr ]+?)\s+\[[^\]]*\]\s+\d+\s+(.*)$', line)
        if not m:
            m2 = re.match(r'^\s+([0-9A-F]{6})\s+\d+ (_\w+|al_\w+)::?\s*$', line)
            if m2 and lo <= int(m2.group(1), 16) + delta < hi:
                cur = m2.group(2)
            continue
        addr = int(m.group(1), 16) + delta
        if not (lo <= addr < hi):
            continue
        total += 1
        if reads.get(addr, 0) == 0:
            missed += 1
            print('  not executed: %04X  (after %s)  %s' % (addr, cur, m.group(3).strip()))
    print('%d of %d instructions executed in [%s, %s)' % (total - missed, total, lo_label, hi_label))


if __name__ == '__main__':
    main()
