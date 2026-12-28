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

ALLOCATOR_PORT = {
'func_801034E0': r'''typedef struct {
    s32 unk_00;
    s32 unk_04;
    u32 start;
    u32 flags : 8;
    u32 size : 24;
} Block801034E0;

typedef struct {
    u32 block;
    s32 unk_04;
} Heap801034E0;

void func_801035A4(void);
void *func_80103E10(void);
extern Heap801034E0 D_8004AD78;
extern unsigned char pc_game_heap[];
extern u32 D_80000318;

void func_801034E0(void) {
    Block801034E0 *p;
    func_801035A4();
    D_8004AD78.block = (u32)(unsigned long)func_80103E10();
    p = (Block801034E0 *)(unsigned long)D_8004AD78.block;
    D_8004AD78.unk_04 = 0;
    p->start = (u32)(unsigned long)pc_game_heap;
    p->size = 0x4F0000; /* PC: same usable heap size as the original 0x80110000.. window */
}
''',
'func_801035A4': r'''typedef s32 M2C_UNK; typedef s16 M2C_UNK16;
M2C_UNK func_8011BA20(M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_8004A5A0; extern s8 *D_8004AD70; extern s32 D_8004AD80;
void func_801035A4(void) {
    s32 temp_a1; s16 temp_v0, var_a2; s32 temp_v0_2; s32 temp;
    D_8004AD70 = (s8 *)&D_8004A5A0;
    func_8011BA20(&D_8004A5A0, 0, 0x7D0);
    var_a2 = 0;
    do {
        temp_a1 = var_a2;
        if (temp_a1 < 0x63) {
            temp_v0_2 = temp_a1 * 5;
            temp_v0_2 <<= 2;
            temp = temp_v0_2 + 0x10;
            *(u32 *)(D_8004AD70 + temp) = (u32)(unsigned long)(D_8004AD70 + (temp_v0_2 + 0x14));
        }
        temp_v0 = var_a2 + 1; var_a2 = temp_v0;
        *(s8 *)(D_8004AD70 + temp_a1 * 20 + 0xC) = 0;
    } while (temp_v0 < 0x64);
    *(D_8004AD70 + 0xC) = 2;
    D_8004AD80 = *(s32 *)(D_8004AD70 + 0x10);
}
''',
'func_80103E10': r'''typedef struct Node {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u32 state : 8;
    u32 size : 24;
    u32 next;
} Node;
extern u32 D_8004AD70;
extern u32 D_8004AD80;
s32 func_80103878(s32, s32, s32);
s8 *func_8011BA20(s8 *, s8, s32);

static inline Node *take(Node *n) {
    if (n->next != 0) {
        D_8004AD80 = n->next;
    }
    n->unk0 = 0;
    n->unk4 = 0;
    n->unk8 = 0;
    n->size = 0;
    n->state = 1;
    return n;
}

Node *func_80103E10(void) {
    Node *n;
    Node *last;
    Node *blk;
    s16 i;

retry:
    if (((Node *)(unsigned long)D_8004AD80)->state == 0) {
        n = (Node *)(unsigned long)D_8004AD80;
        return take(n);
    }
    for (last = n = (Node *)(unsigned long)D_8004AD70; n != NULL; n = (Node *)(unsigned long)n->next) {
        last = n;
        if (n->state == 0) {
            return take(n);
        }
    }
    for (n = (Node *)(unsigned long)D_8004AD70; n != NULL; n = (Node *)(unsigned long)n->next) {
        if (n->state == 2) {
            n->state = 0;
            blk = (Node *)(unsigned long)func_80103878(2000, 4, 0);
            func_8011BA20((s8 *)blk, 0, 2000);
            for (i = 0; i < 100; i++) {
                if (i < 99) {
                    blk[i].next = (u32)(unsigned long)&blk[i + 1];
                }
                blk[i].state = 0;
            }
            blk->state = 2;
            last->next = (u32)(unsigned long)blk;
            goto retry;
        }
    }
    return NULL;
}
''',
'func_80103660': r'''typedef struct Blk103660 {
    u32 next;
    u32 unk_04;
    u32 addr;
    u32 flags : 8;
    u32 size : 24;
} Blk103660;
typedef struct { u32 head; u32 used; } List103660;
extern List103660 D_8004AD78;
extern Blk103660 *D_8004AD84;
extern Blk103660 *D_8004AD88;
void func_80103BD8(void);
Blk103660 *func_80103E10(void);
void func_80103FA8(Blk103660 *);
void memBlockAppend(void *, void *);

u32 func_80103660(u32 size, s32 shift, s32 arg2, s32 flags) {
    Blk103660 *block;
    Blk103660 *node;
    u32 align = 1 << shift;
    u32 aligned;
    u32 need;
    u32 addr;

    if (flags & 8) {
        for (block = (Blk103660 *)(unsigned long)D_8004AD78.head; block != NULL; block = (Blk103660 *)(unsigned long)block->next) {
            if (block->size >= size) {
                addr = block->addr; aligned = (addr + (align - 1)) & -align;
                need = size + (aligned - addr);
                if (block->size >= need) {
                    block->addr += need;
                    D_8004AD88 = NULL;
                    D_8004AD84 = NULL;
                    block->size -= need;
                    func_80103BD8();
                    return aligned;
                }
            }
        }
    } else {
        block = (Blk103660 *)(unsigned long)D_8004AD78.head;
        node = func_80103E10();
        for (; block != NULL; block = (Blk103660 *)(unsigned long)block->next) {
            if (block->size >= size) {
                addr = block->addr; aligned = (addr + (align - 1)) & -align;
                need = size + (aligned - addr);
                if (block->size >= need) {
                    if (D_8004AD78.used != 0) {
                        memBlockAppend(node, (Blk103660 *)(unsigned long)D_8004AD78.used);
                    } else {
                        D_8004AD78.used = (u32)(unsigned long)node;
                    }
                    node->addr = aligned;
                    node->size = size;
                    node->flags |= flags;
                    D_8004AD88 = node;
                    D_8004AD84 = block;
                    block->addr += need;
                    block->size -= need;
                    func_80103BD8();
                    return node->addr;
                }
            }
        }
        func_80103FA8(node);
    }
    return 0;
}
''',
'memBlockAppend': r'''void memBlockAppend(void *arg0, void *arg1) {
    u8 *var_a1 = (u8 *)arg1;
    u8 *var_v0 = NULL;
    if (var_a1 != NULL) {
        do {
            var_v0 = var_a1;
            var_a1 = (u8 *)(unsigned long)*(u32 *)var_v0;
        } while (var_a1 != NULL);
    }
    if (var_v0 != NULL) {
        *(u32 *)var_v0 = (u32)(unsigned long)arg0;
        *(u32 *)((u8 *)arg0 + 4) = (u32)(unsigned long)var_v0;
    }
}
''',
'func_80103FA8': r'''extern u32 D_8004AD78;
extern void *D_8004AD80;
void func_80103FA8(void *arg0) {
    u32 next = *(u32 *)arg0;
    u32 prev = *(u32 *)((u8 *)arg0 + 4);
    u32 *root = &D_8004AD78;
    if (prev != 0) {
        *(u32 *)(unsigned long)prev = next;
    }
    if (next != 0) {
        *(u32 *)(unsigned long)(next + 4) = prev;
    }
    if ((u32)(unsigned long)arg0 == root[0]) {
        root[0] = next;
    }
    if ((u32)(unsigned long)arg0 == root[1]) {
        root[1] = next;
    }
    *(u8 *)((u8 *)arg0 + 0xC) = 0;
    D_8004AD80 = arg0;
}
''',
'func_80103BD8': r'''typedef struct Block {
    u32 next;
    u32 prev;
    u32 addr;
    u32 tag : 8;
    u32 size : 24;
} Block;
extern u32 D_8004AD78;
void func_80103FA8(void *);
s32 func_80104130(void);
Block **func_80104154(s32);

static Block *pc_alloc_head(void) {
    return (Block *)(unsigned long)*(u32 *)&D_8004AD78;
}

void func_80103BD8(void) {
    Block *node;
    Block *next;
    Block *a;
    Block *b;
    Block **list;
    s16 count;
    s16 i;
    s16 j;
    u8 swapped;

    if (pc_alloc_head() != NULL) {
        for (a = pc_alloc_head(); a != NULL; a = b) {
            b = (Block *)(unsigned long)a->next;
            if (a->size == 0) {
                func_80103FA8(a);
            }
        }
        list = func_80104154((s16)func_80104130() * 4);
        if (list != NULL) {
            count = 0;
            for (a = pc_alloc_head(); a != NULL; a = (Block *)(unsigned long)a->next) {
                list[count++] = a;
            }
            do {
                swapped = 0;
                for (i = 0; i < count - 1; i++) {
                    node = list[i];
                    a = list[i + 1];
                    if (node->addr > a->addr) {
                        swapped = 1;
                        list[i] = a;
                        list[i + 1] = node;
                    }
                }
            } while (swapped);
            for (i = 0; i < count - 1;) {
                a = list[i];
                b = list[i + 1];
                if (a->addr + a->size == b->addr) {
                    a->size += b->size;
                    func_80103FA8(b);
                    for (j = i + 1; j < count - 1; j++) {
                        list[j] = list[j + 1];
                    }
                    i = 0;
                    count--;
                } else {
                    i++;
                }
            }
        }
    }
}
''',
}

def transform_source(name: str, text: str) -> str:
    if name in ALLOCATOR_PORT:
        return ALLOCATOR_PORT[name]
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
