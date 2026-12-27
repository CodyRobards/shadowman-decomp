#!/usr/bin/env python3
import subprocess, re, collections, json
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
OBJ=Path('/home/d00mnukem/Decomp/shadowman-decomp/pc-port/generated/obj')
objs=sorted(OBJ.glob('*.o'))
def syms(p):
    d=subprocess.run(['nm','-P',str(p)],capture_output=True,text=True).stdout
    defs=set(); und=set()
    for line in d.splitlines():
        parts=line.split()
        if len(parts)<2: continue
        name,typ=parts[0],parts[1]
        if typ=='U': und.add(name)
        elif typ in ('T','D','B','R','W','V','C','S','G','A'): defs.add(name)
    return defs,und
all_defs=collections.defaultdict(list); all_und=collections.defaultdict(set)
with ThreadPoolExecutor(8) as ex:
    for p,(d,u) in zip(objs, ex.map(syms, objs)):
        for n in d: all_defs[n].append(p.stem)
        for n in u: all_und[n].add(p.stem)
print('objects',len(objs),'defined',len(all_defs),'undefined names',len(all_und))
missing=sorted(set(all_und)-set(all_defs))
print('missing',len(missing))
# categorize
auto=[]
other=[]
for n in missing:
    if re.match(r'[DB]_[0-9A-Fa-f]+$', n) or n.startswith('jtbl_') or n.startswith('D_') or n.startswith('B_'):
        auto.append(n)
    else:
        other.append(n)
print('data-like',len(auto),'other',len(other))
print('OTHER:')
print(', '.join(other))
# duplicates
dups={n:v for n,v in all_defs.items() if len(v)>1}
print('dups', len(dups), list(dups.items())[:20])
Path('/tmp/pc-missing.json').write_text(json.dumps({'missing':missing,'data':auto,'other':other,'dups':dups},indent=1))
# sample data names
print('data sample', auto[:80])
