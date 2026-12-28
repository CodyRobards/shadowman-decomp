#!/usr/bin/env python3
import json, re, os, sys, subprocess, sqlite3, time
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
REPO=Path('/home/d00mnukem/Decomp/shadowman-decomp')
PROG=REPO/'progress'; OUT=REPO/'pc-port'/'generated'; AUTO=OUT/'auto'; AUTO.mkdir(exist_ok=True)
missing=json.loads(Path('/tmp/pc-missing.json').read_text())['missing']

# collect declarations from headers and sources
texts=[]
for p in list((PROG/'include').glob('*.h'))+list((PROG/'src').glob('*.c')):
    try: texts.append(p.read_text(errors='replace'))
    except Exception: pass
blob='\n'.join(texts)
# collect known addresses for room estimate
addrs=set()
db=sqlite3.connect('file:/home/d00mnukem/Decomp-RetroReversing/.decomp/project-databases/7.sqlite3?mode=ro', uri=True)
for (a,) in db.execute('select address from symbols where project_id=7'):
    if isinstance(a,int): addrs.add(a)
for n in missing:
    m=re.match(r'(?:D|B|jtbl)_([0-9A-Fa-f]+)$', n)
    if m: addrs.add(int(m.group(1),16))
sorted_addrs=sorted(addrs)

def addr_of(n):
    m=re.match(r'(?:D|B|jtbl)_([0-9A-Fa-f]+)$', n)
    return int(m.group(1),16) if m else None

def room_for(n):
    a=addr_of(n)
    if a is None: return 0x1000
    import bisect
    i=bisect.bisect_right(sorted_addrs,a)
    gap=(sorted_addrs[i]-a) if i<len(sorted_addrs) else 0x1000
    if gap<=0 or gap>0x10000: gap=0x1000
    return max(16,gap)

def declared_size(n):
    # find extern declarations of n, estimate largest size
    best=0
    for m in re.finditer(r'extern\b([^;{}]*?)\b'+re.escape(n)+r'\s*((?:\[[^\]]*\])*)\s*;', blob):
        typ=m.group(1)
        dims=re.findall(r'\[([^\]]*)\]', m.group(2))
        base=8 if '*' in typ else 1
        for kw,sz in (('double',8),('f64',8),('s64',8),('u64',8),('float',4),('f32',4),('s32',4),('u32',4),('int',4),('short',2),('s16',2),('u16',2),('char',1),('u8',1),('s8',1)):
            if re.search(r'\b'+kw+r'\b', typ): base=sz; break
        count=1; ok=True
        for d in dims:
            d=d.strip()
            try: count*=int(d,0) if d else 1
            except Exception: ok=False; break
        if dims and any(not d.strip() for d in dims): ok=False
        if ok: best=max(best, base*count)
    return best

data_names=[n for n in missing if n not in ('memcpy','sqrt','sqrtf','str_len') and (re.match(r'(?:D|B|jtbl)_[0-9A-Fa-f]+$', n) or n.startswith(('gAudio','gl_','kRo_','sStr_','D_'))) and not n.startswith('func_') and not n.startswith('__os') and not n.startswith('os') and not n.startswith('al')]
func_names=[n for n in missing if n not in data_names and n not in ('memcpy','sqrt','sqrtf','str_len','_GLOBAL_OFFSET_TABLE_')]
print('data',len(data_names),'funcs',len(func_names))
# zeroed data
lines=['/* Auto-generated zeroed storage for missing data symbols (PC port prototype). */','#include <stdint.h>','']
for n in sorted(data_names):
    sz=max(room_for(n), declared_size(n), 16)
    lines.append(f'_Alignas(16) unsigned char {n}[{sz}];')
(AUTO/'zeroed_missing.c').write_text('\n'.join(lines)+'\n')
# function stubs
lines=['/* Auto-generated weak stubs for missing runtime functions (PC port prototype). */','#include <stdio.h>','#include <stdint.h>','']
special = {
 'func_80116920': 'long func_80116920(void) { fprintf(stderr, "[stub] func_80116920 (OS init)\\n"); return 0; }',
 'func_80116790': 'long func_80116790(uintptr_t t, uintptr_t id, uintptr_t entry, uintptr_t arg, uintptr_t sp, uintptr_t pri) { fprintf(stderr, "[stub] func_80116790 t=%lx id=%lx entry=%lx arg=%lx sp=%lx pri=%lx\\n", (unsigned long)t,(unsigned long)id,(unsigned long)entry,(unsigned long)arg,(unsigned long)sp,(unsigned long)pri); return 0; }',
 'func_801171A0': 'long func_801171A0(uintptr_t t) { fprintf(stderr, "[stub] func_801171A0 t=%lx\\n", (unsigned long)t); return 0; }',
}
for n in sorted(func_names):
    if n in special:
        lines.append(special[n])
    else:
        lines.append(f'long {n}() __attribute__((weak)); long {n}() {{ return 0; }}')
(AUTO/'stubs_missing.c').write_text('\n'.join(lines)+'\n')
# main
(AUTO/'pc_main.c').write_text(r'''
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <signal.h>
#include <execinfo.h>
#include <unistd.h>
extern void func_80103060(void);
unsigned char pc_game_heap[0x500000] __attribute__((aligned(16)));
unsigned long str_len(const char *s) { return (unsigned long)strlen(s); }
static void segv(int sig) {
    void *bt[64]; int n = backtrace(bt, 64);
    fprintf(stderr, "[pc] signal %d; backtrace:\n", sig);
    backtrace_symbols_fd(bt, n, 2);
    _exit(128 + sig);
}
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    signal(SIGSEGV, segv); signal(SIGBUS, segv); signal(SIGILL, segv); signal(SIGABRT, segv);
    fprintf(stderr, "[pc] calling func_80103060\n");
    func_80103060();
    fprintf(stderr, "[pc] func_80103060 returned\n");
    return 0;
}
''')
# compile auto
cc='gcc'; flags=['-std=gnu17','-O0','-g','-w']
for n in ['zeroed_missing.c','stubs_missing.c','pc_main.c']:
    extra=['-fno-omit-frame-pointer'] if n=='pc_main.c' else []
    d=subprocess.run([cc,*flags,*extra,'-c',str(AUTO/n),'-o',str(AUTO/(n[:-2]+'.o'))],capture_output=True,text=True)
    if d.returncode: print('compile fail',n,d.stderr[-2000:]); sys.exit(1)
# link
objs=sorted((OUT/'obj').glob('*.o'))+sorted(AUTO.glob('*.o'))
binp=OUT/'bin'/'shadowman-pc'; binp.parent.mkdir(exist_ok=True)
argv=['gcc','-no-pie','-rdynamic','-Wl,--allow-multiple-definition','-o',str(binp),*[str(o) for o in objs],'-lm','-lpthread']
print('linking',len(objs),'objects...')
d=subprocess.run(argv,capture_output=True,text=True)
print('link rc',d.returncode)
if d.returncode:
    print(d.stderr[-4000:])
else:
    print('built',binp)
    info=subprocess.run(['readelf','-h',str(binp)],capture_output=True,text=True).stdout
    print('\n'.join(l for l in info.splitlines() if 'Type' in l or 'Entry' in l))
PYEND=None
