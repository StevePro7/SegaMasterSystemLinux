"""Call-graph report for dev/source/original_game_z80.s (analysis aid, not part of the build)."""
import re, sys, collections

src = open(sys.argv[1] if len(sys.argv) > 1 else '../dev/source/original_game_z80.s').read().split('\n')
lab = re.compile(r'^(_?[A-Za-z]\w*)(::?)\s*$')
glob = re.compile(r'^(_LABEL_[0-9A-F]+_|_orig_\w+|orig_entry_\w+)::?\s*$')
ref = re.compile(r'(_LABEL_[0-9A-F]+_|_DATA_[0-9A-F]+_|orig_entry_\w+|_orig_\w+)')

routines = collections.OrderedDict()   # name -> dict(start, end, lines, calls, data)
cur = None
section = ''
for n, line in enumerate(src, 1):
    if line.startswith('; ----'):
        section = line[7:].strip()
        continue
    m = glob.match(line)
    if m:
        cur = m.group(1)
        routines[cur] = dict(start=n, lines=0, calls=set(), data=set(), section=section, ops=[])
        continue
    m = re.match(r'^(_DATA_[0-9A-F]+_|_orig_\w+):', line)
    if m:
        cur = m.group(1)
        routines[cur] = dict(start=n, lines=0, calls=set(), data=set(), section=section, isdata=True, ops=[])
        continue
    if cur is None:
        continue
    r = routines[cur]
    r['lines'] += 1
    s = line.strip()
    if s.startswith('.db') or s.startswith('.dw'):
        r.setdefault('isdata', True)
    for t in ref.findall(line):
        if t == cur:
            continue
        (r['data'] if t.startswith('_DATA') else r['calls']).add(t)
    r['ops'].append(s)

code = {k: v for k, v in routines.items() if not v.get('isdata') and k.startswith('_LABEL')}
if '--leaves' in sys.argv:
    for k, v in code.items():
        callees = {c for c in v['calls'] if c in code}
        print(f"{k:14} line {v['start']:5} {v['lines']:4} ops  callees={len(callees)} {v['section']}")
