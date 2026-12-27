#!/usr/bin/env python3
"""Prototype Shadowman 64-bit PC build: generate patched sources and compile all objects with gcc."""
import sqlite3, subprocess, os, re, sys, time, json, shutil
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

REPO = Path('/home/d00mnukem/Decomp/shadowman-decomp')
PROG = REPO / 'progress'
OUT = REPO / 'pc-port' / 'generated'
DB = '/home/d00mnukem/Decomp-RetroReversing/.decomp/project-databases/7.sqlite3'
CC = os.environ.get('PC_CC', 'gcc')
FLAGS = ['-std=gnu17', '-DPORT=1', '-O0', '-g', '-fno-strict-aliasing', '-fno-stack-protector',
         '-Wno-error=int-conversion', '-Wno-error=incompatible-pointer-types',
         '-Wno-error=implicit-function-declaration', '-Wno-error=return-type', '-Wno-error=implicit-int',
         '-Wno-error=pointer-to-int-cast', '-Wno-error=int-to-pointer-cast', '-w']

SKIP = {'func_80113D80','func_80113EA0','osSpTaskStartGo','osViBlack','osViSetEvent','func_80116200','osViSwapBuffer',
        'osCreateMesgQueue','func_80116C40','func_80116D80','func_80116EB0','func_80116FE0','func_80117040',
        'osSetTimer','__osSetTimerIntr','__osInsertTimer','memcpy','str_len'}

def sanitize_header(text: str) -> str:
    out=[]
    for line in text.splitlines(keepends=True):
        if re.search(r'\btypedef\s+char\s+\w*(?:assert|check)\w*\s*\[', line):
            out.append('/* PC: removed console size/offset assert */\n')
        else:
            out.append(line)
    return ''.join(out)

def has_two_arg_sqrtf(text: str) -> bool:
    if re.search(r'sqrtf\s*\([^()]*,[^()]*\)', text):
        return True
    if re.search(r'\(\s*f32\s*\(\s*\*\s*\)\s*\(\s*f32\s*,\s*f32\s*\)\s*\)\s*sqrtf', text):
        return True
    return False

def transform_source(name: str, text: str) -> str:
    # Two-argument game math routine named sqrtf collides with host libc sqrtf.
    if name == 'sqrtf' or has_two_arg_sqrtf(text):
        text = re.sub(r'\bsqrtf\b', 'game_sqrtf2', text)
    # remove non-standard/local memcpy declarations so the header's standard prototype is used
    lines = text.splitlines(keepends=True)
    out=[]
    for line in lines:
        if re.search(r'\bmemcpy\s*\(', line) and re.search(r';\s*(?:/\*.*\*/\s*)?$', line) and not re.match(r'\s*return\b', line):
            out.append('/* PC: removed conflicting memcpy declaration */\n')
            continue
        out.append(line)
    text = ''.join(out)
    if name == 'func_80103060':
        text = text.replace('''    p = (u32 *)((u32)D_4A440 | 0x80000000);
    for (i = 0; i < (u32)D_34280; i += 4) {
        *p++ = 0;
    }
''', '''    /* PC: the host loader zero-initializes .bss; the N64 boot's alias-based clear loop is skipped. */
    (void)p; (void)i;
''')
    if name == '__osSetFpcCsr':
        text = text.replace('return __builtin_mips_exchange_fcsr(value);', 'return 0; /* PC: FCSR is not on x86_64 */')
    if name == 'func_80106A90':
        text = re.sub(r'__asm__\([^;]*\);', '/* PC: MIPS asm tail (osViBlack copy loop) omitted */;', text)
    if name == 'func_802368F0':
        text = text.replace('game_sqrtf2(dx * dx + dz * dz)', '__builtin_sqrtf(dx * dx + dz * dz)')
    if name == 'func_8023B8B8':
        text = text.replace('D_8002D400++;', '*(s32 *)&D_8002D400 += 1;')
        text = text.replace('D_8002D404 += size;', '*(s32 *)&D_8002D404 += size;')
    return text

def generate():
    for sub in ('src', 'include', 'obj', 'data'):
        d = OUT / sub
        if d.exists(): shutil.rmtree(d)
        d.mkdir(parents=True)
    # headers
    for p in (PROG/'include').glob('*.h'):
        text = sanitize_header(p.read_text(errors='replace'))
        if p.name == 'common.h':
            # our header edit added a PORT-only memcpy declaration; remove it so local declarations don't conflict
            text = text.replace('void *memcpy(void *, const void *, unsigned long);\n', '')
        if 'game_sqrtf2' not in text:
            text += '\nf32 game_sqrtf2(f32, f32); /* PC: Shadowman two-argument atan2-like routine, renamed from sqrtf */\n'
        (OUT/'include'/p.name).write_text(text)
    db=sqlite3.connect('file:'+DB+'?mode=ro', uri=True); db.row_factory=sqlite3.Row
    ctx_units={r['unit'] for r in db.execute("select distinct unit from context_history where project_id=7 and unit != ''")}
    funcs=[]
    for r in db.execute("select name,unit from functions where project_id=7 and status='matched' and matched_source is not null and gone_mark is null"):
        if r['name'] in SKIP: continue
        unit = r['unit'] if r['unit'] in ctx_units else ''
        header = f'common_{unit}.h' if unit else 'common.h'
        src = (PROG/'src'/(r['name']+'.c')).read_text(errors='replace')
        (OUT/'src'/(r['name']+'.c')).write_text(transform_source(r['name'], src))
        funcs.append((r['name'], header, False))
    # data units
    for p in sorted((PROG/'data').glob('*.c')):
        text = p.read_text(errors='replace')
        (OUT/'data'/p.name).write_text(text)
    return funcs

def compile_one(item):
    name, header, is_data = item
    if is_data:
        src = OUT/'data'/name; obj = OUT/'obj'/('data_'+name[:-2]+'.o')
    else:
        src = OUT/'src'/(name+'.c'); obj = OUT/'obj'/(name+'.o')
    argv=[CC, *FLAGS, '-include', header, '-I', str(OUT/'include'), '-c', str(src), '-o', str(obj)]
    try:
        d=subprocess.run(argv, capture_output=True, text=True, timeout=120)
    except subprocess.TimeoutExpired:
        return name, -3, 'timeout'
    return name, d.returncode, (d.stderr or d.stdout)[-1500:]

if __name__ == '__main__':
    t0=time.time()
    funcs=generate()
    items=[(n,h,False) for n,h,_ in funcs]+[(p.name,'common.h',True) for p in sorted((OUT/'data').glob('*.c'))]
    print('generated', len(funcs), 'functions and', len(items)-len(funcs), 'data units')
    fails=[]
    with ThreadPoolExecutor(8) as ex:
        for n,rc,err in ex.map(compile_one, items):
            if rc!=0: fails.append((n,rc,err))
    print('compiled', len(items)-len(fails), 'of', len(items), 'objects in', round(time.time()-t0,1),'s; fails', len(fails))
    Path('/tmp/pc-port-fails.json').write_text(json.dumps(fails,indent=1))
    for n,rc,err in fails[:40]:
        print('---',n,rc); print(err[:1000])
