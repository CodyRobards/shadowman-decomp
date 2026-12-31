#!/usr/bin/env python3
import json, re, os, sys, subprocess, sqlite3, time, shutil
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

abs_data=[n for n in missing if re.match(r'^D_[AB][0-9A-Fa-f]{7}$', n)]
missing=[n for n in missing if n not in abs_data]
data_names=[n for n in missing if n not in ('memcpy','sqrt','sqrtf','str_len') and (re.match(r'(?:D|B|jtbl)_[0-9A-Fa-f]+$', n) or n.startswith(('gAudio','gl_','kRo_','sStr_','D_'))) and not n.startswith('func_') and not n.startswith('__os') and not n.startswith('os') and not n.startswith('al')]
early_sym_addr={}
for line in (REPO/'build'/'game.ld').read_text(errors='replace').splitlines():
    m=re.match(r'^\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]+)\s*;', line)
    if m: early_sym_addr[m.group(1)]=int(m.group(2),16)
low_abs={n: early_sym_addr[n] for n in data_names if early_sym_addr.get(n) is not None and early_sym_addr[n] < 0x80000000}
data_names=[n for n in data_names if n not in low_abs]
# libc-provided symbols must never get weak stubs (a stub would shadow the real
# function, and conflicting declarations break stubs_missing.c).
LIBC_SYMBOLS={'memcpy','memset','memmove','sqrt','sqrtf','str_len','strlen','strcmp',
  'strncmp','strcpy','strncpy','strchr','strrchr','strstr','strcat','vsprintf',
  'vsnprintf','sprintf','snprintf','printf','fprintf','fputs','fputc','fwrite',
  'fread','fflush','stdin','stdout','stderr','_GLOBAL_OFFSET_TABLE_'}
func_names=[n for n in missing if n not in data_names and n not in low_abs and n not in LIBC_SYMBOLS]
print('data',len(data_names),'funcs',len(func_names),'abs',len(abs_data),'lowabs',len(low_abs))
# absolute hardware/ROM address symbols
if abs_data or low_abs:
    al=['/* Absolute N64 bus addresses used as symbols by matched C. */']
    for n in sorted(abs_data):
        al += [f'.globl {n}', f'.set {n}, 0x{n[2:]}']
    for n in sorted(low_abs):
        al += [f'.globl {n}', f'.set {n}, 0x{low_abs[n]:x}']
    (AUTO/'abs_data.S').write_text('\n'.join(al)+'\n')
# zeroed data
lines=['/* Auto-generated zeroed storage for missing data symbols (PC port prototype). */','#include <stdint.h>','']
for n in sorted(data_names):
    sz=max(room_for(n), declared_size(n), 0x1000)
    lines.append(f'_Alignas(16) unsigned char {n}[{sz}];')
(AUTO/'zeroed_missing.c').write_text('\n'.join(lines)+'\n')
# function stubs
lines=['/* Auto-generated weak stubs for missing runtime functions (PC port prototype). */','#include <stdio.h>','#include <stdint.h>','']
special = {
 'func_80116920': 'long func_80116920(void) __attribute__((weak)); long func_80116920(void) { fprintf(stderr, "[stub] func_80116920 (OS init)\\n"); return 0; }',
 'func_80116790': 'long func_80116790(uintptr_t t, uintptr_t id, uintptr_t entry, uintptr_t arg, uintptr_t sp, uintptr_t pri) __attribute__((weak)); long func_80116790(uintptr_t t, uintptr_t id, uintptr_t entry, uintptr_t arg, uintptr_t sp, uintptr_t pri) { fprintf(stderr, "[stub] func_80116790 t=%lx id=%lx entry=%lx arg=%lx sp=%lx pri=%lx\\n", (unsigned long)t,(unsigned long)id,(unsigned long)entry,(unsigned long)arg,(unsigned long)sp,(unsigned long)pri); return 0; }',
 'func_801171A0': 'long func_801171A0(uintptr_t t) __attribute__((weak)); long func_801171A0(uintptr_t t) { fprintf(stderr, "[stub] func_801171A0 t=%lx\\n", (unsigned long)t); return 0; }',
}
for n in sorted(func_names):
    if n in special:
        lines.append(special[n])
    else:
        lines.append(f'long {n}() __attribute__((weak)); long {n}() {{ return 0; }}')
(AUTO/'stubs_missing.c').write_text('\n'.join(lines)+'\n')
# function alias table: N64 vram/physical address -> compiled host function
db2=sqlite3.connect('file:/home/d00mnukem/Decomp-RetroReversing/.decomp/project-databases/7.sqlite3?mode=ro', uri=True)
alias_lines=['#include <stdint.h>','typedef struct { unsigned int n64; void *host; } PcAlias;']
entries=[]
for (nm,vram) in db2.execute("select name,vram from functions where project_id=7 and status='matched' and gone_mark is null order by vram"):
    if not re.match(r'^[A-Za-z_]\w*$', nm) or nm in ('sqrtf','memcpy','str_len'): continue
    # objects are built under canonical func_<VRAM> names (SDK names excluded)
    if re.match(r'^(__os|os|al|gu)[A-Z]', nm): continue
    cn = ('func_%08X' % vram) if vram else nm
    if not (OUT/'obj'/(cn+'.o')).exists(): continue
    alias_lines.append(f'extern void {cn}(void);')
    phys=vram & 0x7fffffff
    entries.append((vram,cn))
    if phys != vram: entries.append((phys,cn))
_seen_extra=set()
for _p in sorted((REPO/'pc-port'/'extra').glob('func_*.c')):
    _nm=_p.stem
    if _nm in _seen_extra or not (OUT/'obj'/(_nm+'.o')).exists(): continue
    _seen_extra.add(_nm)
    _vram=int(_nm[5:],16)
    alias_lines.append(f'extern void {_nm}(void);')
    _phys=_vram & 0x7fffffff
    entries.append((_vram,_nm))
    if _phys != _vram: entries.append((_phys,_nm))
alias_lines.append('PcAlias pc_aliases[] = {')
for a,nm in entries:
    alias_lines.append(f'  {{ 0x{a:08X}u, (void *){nm} }},')
alias_lines.append('  { 0u, 0 }')
alias_lines.append('};')
(AUTO/'pc_aliases.c').write_text('\n'.join(alias_lines)+'\n')
# main
(AUTO/'pc_main.c').write_text(r'''
#define _GNU_SOURCE
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <signal.h>
#include <execinfo.h>
#include <unistd.h>
#include <ucontext.h>
extern void func_80103060(void);
extern void pc_runtime_init(void);
extern void pc_runtime_wait(double seconds);
unsigned char pc_game_heap[0x500000] __attribute__((aligned(16)));
unsigned long str_len(const char *s) { return (unsigned long)strlen(s); }
static void segv(int sig, siginfo_t *si, void *ctx) {
    ucontext_t *uc = (ucontext_t *)ctx;
    void *bt[64]; int n = backtrace(bt, 64);
    fprintf(stderr, "[pc] signal %d addr=%p rip=%llx; backtrace:\n",
            sig, si ? si->si_addr : 0,
            uc ? (unsigned long long)uc->uc_mcontext.gregs[REG_RIP] : 0ULL);
    backtrace_symbols_fd(bt, n, 2);
    _exit(128 + sig);
}
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    static char segv_stack[262144];
    stack_t ss;
    ss.ss_sp = segv_stack;
    ss.ss_size = sizeof(segv_stack);
    ss.ss_flags = 0;
    sigaltstack(&ss, NULL);
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = segv;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaction(SIGSEGV, &sa, 0); sigaction(SIGBUS, &sa, 0); sigaction(SIGILL, &sa, 0); sigaction(SIGABRT, &sa, 0);
    pc_runtime_init();
    fprintf(stderr, "[pc] calling func_80103060\n");
    func_80103060();
    fprintf(stderr, "[pc] func_80103060 returned; waiting for game threads\n");
    pc_runtime_wait(2.5);
    fprintf(stderr, "[pc] done waiting\n");
    return 0;
}
''')
# Build a linker script placing each game data symbol at its N64 address in 0x80000000..0x800FFFFF.
sym_addr={}
for line in (REPO/'build'/'game.ld').read_text(errors='replace').splitlines():
    m=re.match(r'^\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]+)\s*;', line)
    if m: sym_addr[m.group(1)]=int(m.group(2),16)
data_file_names=[p.stem for p in (OUT/'data').glob('*.c')]
defined_data=set(data_names)|set(data_file_names)
# Pointer-typed globals stay as isolated 8-byte host pointer objects (not placed in the N64 RAM image),
# because decompiled C declares them as host pointers and writes full 8-byte values.
ptr_globals=set()
pt_rx=re.compile(r'^\s*extern\s+(?:[A-Za-z_]\w*\s+)*[A-Za-z_]\w*\s*\*+\s*([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;', re.M)
for p in (PROG/'src').glob('*.c'):
    try: ptr_globals.update(pt_rx.findall(p.read_text(errors='replace')))
    except Exception: pass
placed={}
for n in defined_data:
    a=sym_addr.get(n)
    if a is None:
        m=re.match(r'^D_([0-9A-Fa-f]+)$', n)
        if m: a=int(m.group(1),16)
    if a is not None and 0x80000000<=a<0x80100000:
        placed[n]=a
print('placing',len(placed),'data symbols at N64 addresses')
# Combined storage object: placed symbols become exact-sized arrays tiling the 1MB N64 RAM window.
sp=sorted(placed.items(), key=lambda kv: kv[1])
place_sizes={}
for i,(n,a) in enumerate(sp):
    nxt=sp[i+1][1] if i+1<len(sp) else 0x80100000
    place_sizes[n]=nxt-a
c_lines=['/* Auto-generated game data storage (N64 address image + other missing data). */','typedef unsigned char u8;']
if sp and sp[0][1]>0x80000000:
    c_lines.append(f'unsigned char pc_ram_low[{sp[0][1]-0x80000000}] __attribute__((aligned(1)));')
    place_sizes['pc_ram_low']=None
for n,a in sp:
    c_lines.append(f'unsigned char {n}[{place_sizes[n]}] __attribute__((aligned(1)));')
for n in sorted(defined_data-set(placed)):
    sz=max(room_for(n), declared_size(n), 0x1000)
    c_lines.append(f'unsigned char {n}[{sz}] __attribute__((aligned(1)));')
(AUTO/'pc_data.c').write_text('\n'.join(c_lines)+'\n')
ldv=subprocess.run(['ld','--verbose'],capture_output=True,text=True).stdout
marker='using internal linker script:\n==================================================\n'
s0=ldv.index(marker)+len(marker)
e0=ldv.index('\n==================================================',s0)
script=ldv[s0:e0]
blocks=[]
if sp and sp[0][1]>0x80000000:
    blocks.append('.bss.pc_ram_low 0x80000000 (NOLOAD) : { *(.bss.pc_ram_low) }\n')
for n,a in sp:
    blocks.append(f'.bss.{n} 0x{a:08X} (NOLOAD) : {{ *(.bss.{n} .data.{n}) }}\n')
block=''.join(blocks)
mi=re.search(r'\n\s*\.bss\s*:', script)
if not mi:
    print('could not find .bss in linker script'); sys.exit(1)
script=script[:mi.start()+1]+block+'. = 0x00700000;\n'+script[mi.start()+1:]
Path('/tmp/pc_link.ld').write_text(script)
# Low-alias numeric constant fixups: literal typed accesses such as *(f32 *)0x2000B4
# point into the big-endian ROM resource page; byte-swap them to host order at boot
# and after every low-alias resource refresh.
_low_pat=re.compile(r'\((?:const\s+)?(f64|double|f32|float|s32|u32|int|unsigned int|s16|u16|short|unsigned short)\s*\*\)\s*(?:\(unsigned long\)\s*\(unsigned int\)\s*)?0x([0-9A-Fa-f]+)')
_low_sizes={'f64':8,'double':8,'f32':4,'float':4,'s32':4,'u32':4,'int':4,'unsigned int':4,'s16':2,'u16':2,'short':2,'unsigned short':2}
_low={}
for _p in (OUT/'src').glob('*.c'):
    try: _t=_p.read_text(errors='replace')
    except Exception: continue
    for _m in _low_pat.finditer(_t):
        _a=int(_m.group(2),16); _s=_low_sizes[_m.group(1)]
        if 0x100000 <= _a < 0x300000:
            if 0x2D6D80 <= _a < 0x2D6DB4 or 0x201FD0 <= _a < 0x201FE0:
                continue
            if _a in _low and _low[_a] != _s:
                print('low fixup size conflict', hex(_a), _low[_a], _s, _p.name)
            _low[_a]=_s
_h=['#define PC_LOW_FIXUP_COUNT %d' % len(_low)]
_h.append('static const unsigned int pc_low_fixup_addr[PC_LOW_FIXUP_COUNT] = {')
_h.append(','.join('0x%X' % a for a in sorted(_low)))
_h.append('};')
_h.append('static const unsigned char pc_low_fixup_size[PC_LOW_FIXUP_COUNT] = {')
_h.append(','.join(str(_low[a]) for a in sorted(_low)))
_h.append('};')
(AUTO/'pc_low_fixups.h').write_text('\n'.join(_h)+'\n')
print('low numeric fixups', len(_low))

# compile auto
cc='gcc'; flags=['-std=gnu17','-O0','-g','-mcmodel=large','-fdata-sections','-w','-ftrivial-auto-var-init=zero']
runtime = REPO/'pc-port'/'runtime'/'pc_runtime.c'
auto_sources=['pc_data.c','stubs_missing.c','pc_aliases.c','pc_main.c']
for old in AUTO.glob('*.o'):
    try: old.unlink()
    except Exception: pass
if (AUTO/'abs_data.S').exists():
    d=subprocess.run(['gcc','-c',str(AUTO/'abs_data.S'),'-o',str(AUTO/'abs_data.o')],capture_output=True,text=True)
    if d.returncode: print('abs_data compile fail',d.stderr[-1000:]); sys.exit(1)
if runtime.is_file():
    shutil.copyfile(runtime, AUTO/'pc_runtime.c')
    auto_sources.append('pc_runtime.c')
else:
    print('runtime missing at', runtime)
for n in auto_sources:
    extra=['-fno-omit-frame-pointer'] if n=='pc_main.c' else []
    d=subprocess.run([cc,*flags,*extra,'-c',str(AUTO/n),'-o',str(AUTO/(n[:-2]+'.o'))],capture_output=True,text=True)
    if d.returncode: print('compile fail',n,d.stderr[-2000:]); sys.exit(1)
# link (exclude generated data unit objects; pc_data.o provides all storage)
objs=[o for o in sorted((OUT/'obj').glob('*.o')) if not o.name.startswith('data_')]+sorted(AUTO.glob('*.o'))
binp=OUT/'bin'/'shadowman-pc'; binp.parent.mkdir(exist_ok=True)
argv=['gcc','-no-pie','-rdynamic','-Wl,-T,/tmp/pc_link.ld','-Wl,--allow-multiple-definition','-o',str(binp),*[str(o) for o in objs],'-lm','-lpthread']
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
