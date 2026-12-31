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
FLAGS = ['-std=gnu17', '-DPORT=1', '-O0', '-g', '-mcmodel=large', '-fdata-sections', '-fno-strict-aliasing', '-fno-stack-protector', '-ftrivial-auto-var-init=zero',
         '-Wno-error=int-conversion', '-Wno-error=incompatible-pointer-types',
         '-Wno-error=implicit-function-declaration', '-Wno-error=return-type', '-Wno-error=implicit-int',
         '-Wno-error=pointer-to-int-cast', '-Wno-error=int-to-pointer-cast', '-w']

SKIP = {'func_80113D80','func_80113EA0','osSpTaskStartGo','osViSwapBuffer','func_80116200',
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
'func_802393D4': r'''typedef unsigned int u32;
void func_802393D4(u32 arg0, u32 arg1) {
    u32 next = *(u32 *)(unsigned long)(arg0 + 0);
    u32 prev = *(u32 *)(unsigned long)(arg0 + 4);
    u32 head = *(u32 *)(unsigned long)(arg1 + 0);
    *(u32 *)(unsigned long)(prev + 0) = next;
    *(u32 *)(unsigned long)(next + 4) = prev;
    *(u32 *)(unsigned long)(arg0 + 0) = head;
    *(u32 *)(unsigned long)(arg0 + 4) = arg1;
    *(u32 *)(unsigned long)(head + 4) = arg0;
    *(u32 *)(unsigned long)(arg1 + 0) = arg0;
}
''',
'func_801073F4': r'''void func_801073F4(void *arg0, void *arg1) {
    u32 *list = (u32 *)arg0;
    u32 *node = (u32 *)arg1;
    node[0] = 0;
    node[1] = list[1];
    if (list[1] != 0) {
        *(u32 *)(unsigned long)list[1] = (u32)(unsigned long)arg1;
    }
    list[1] = (u32)(unsigned long)arg1;
    if (list[0] == 0) {
        list[0] = (u32)(unsigned long)arg1;
    }
}
''',
'func_80104154': r'''extern u32 D_8004AD78;
s32 func_80104154(s32 arg0) {
    void *p = (void *)(unsigned long)*(u32 *)&D_8004AD78;
    s32 size = (arg0 + 3) & ~3;
    s32 w;
    s32 pad;
    s32 used;
    while (p != NULL) {
        w = *(s32 *)((u8 *)p + 8);
        pad = 4 - (w & 3);
        used = *(s32 *)((u8 *)p + 0xC) & 0xFFFFFF;
        if (used >= pad && (u32)(used - pad) >= (u32)size) {
            return (w + 3) & ~3;
        }
        p = (void *)(unsigned long)*(u32 *)p;
    }
    return 0;
}
''',
'func_80104A5C': r'''extern s32 D_8004AE30;
extern u8 D_8004AEAC[], D_8004AEA8[], D_8004AE10[], D_8004ADF8[], D_8004ADE8[], D_8004AE08[];
extern u8 D_8004AE48[], D_8004AE98[], D_8004AE40[], D_8004AE90[], D_8004AE00[], D_8004AE38[], D_8004AEA0[];
extern char D_B1A8F6E0[], D_B1AA8E60[], D_B1A38330[], D_B1133AB0[], D_B10F55D0[], D_B0FADFC0[];
extern char D_B0E20520[], D_B0F8A6A0[], D_B113E450[], D_B11438C0[], D_B0B9E5F0[], D_B08C2010[], D_B004C000[];
#define PC_SET(base, val, field) do { *(u32 *)(base) = (u32)(unsigned long)(val); *(s32 *)((u8 *)(base) + 4) = (field); } while (0)
void func_80104A5C(void) {
    PC_SET(D_8004AEAC, D_B1A8F6E0, 0);
    PC_SET(D_8004AEA8, D_B1AA8E60, 0);
    D_8004AE30 = (s32)((unsigned long)D_B1AA8E60 - (unsigned long)D_B1A8F6E0);
    PC_SET(D_8004AE10, D_B1A38330, 0xB6);
    PC_SET(D_8004ADF8, D_B1133AB0, 0x58);
    PC_SET(D_8004ADE8, D_B10F55D0, 0x91);
    PC_SET(D_8004AE08, D_B0FADFC0, 0x72);
    PC_SET(D_8004AE48, D_B0E20520, 0x2F9);
    PC_SET(D_8004AE98, D_B0F8A6A0, 0x77);
    PC_SET(D_8004AE40, D_B113E450, 0xE8);
    PC_SET(D_8004AE90, D_B11438C0, 0x92);
    PC_SET(D_8004AE00, D_B0B9E5F0, 1);
    PC_SET(D_8004AE38, D_B08C2010, 0x4A1);
    PC_SET(D_8004AEA0, D_B004C000, 0x258);
}
''',
'func_80105510': r'''typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
void func_80105510(void *arg0, s32 arg1, void *arg2) {
    u8 *b = (u8 *)arg0;
    u32 sz = ((u32)b[4] << 24) | ((u32)b[5] << 16) | ((u32)b[6] << 8) | b[7];
    *(s32 *)((char *)arg2 + 4) = (s32)(unsigned long)(b + 0x12);
    *(s32 *)((char *)arg2 + 8) = arg1;
    *(s32 *)((char *)arg2 + 0xC) = arg1 + (s32)sz;
    *(s8 *)((char *)arg2 + 0) = 0;
}
''',
'func_801046A0': r'''typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
s32 func_801048F8(s32, s32);
u32 func_801049E4(u8 *, u32);
void func_80105350(s32, u8 *, s32);
s32 func_801046A0(s32 arg0, s32 arg1, u8 *arg2, s32 arg3) {
    s32 result;
    u32 expected, count, usize, sum;
    u8 *h = (u8 *)(unsigned long)arg1;
    for (count = 1; count < 0x1E; count++) {
        result = func_801048F8(arg0, arg1);
        expected = ((u32)h[0xC] << 24) | ((u32)h[0xD] << 16) | ((u32)h[0xE] << 8) | h[0xF];
        usize = ((u32)h[4] << 24) | ((u32)h[5] << 16) | ((u32)h[6] << 8) | h[7];
        func_80105350(arg1, arg2, arg3);
        sum = func_801049E4(arg2, usize);
        if (sum == expected) {
            arg0 += result;
            return arg0;
        }
    }
    return 0;
}
''',
'func_80104500': r'''typedef signed int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define F32(expr, off) (*(s32 *)((u8 *)(expr) + (off)))
#define F16(expr, off) (*(s16 *)((u8 *)(expr) + (off)))
s32 func_80104758(s32, s32, s32, s32);
s32 func_80104A14(s32);
s32 func_80116D80(void *, void **, s32);
s32 func_80116EB0(void *, s32, s32);
s32 osCreateMesgQueue(void *, void *, s32);
extern u8 D_8004AD90[];
extern u8 D_8004ADB0[];
extern u8 D_8004AE18[];
extern u8 D_8004AE50[];
void func_80104500(void) {
    void *sp10;
    s32 *temp_s1;
    s32 temp_s0;
    s32 temp_s2;
    s32 magic = 0x0C0DFACE;
    osCreateMesgQueue(D_8004AD90, D_8004ADB0, 0xA);
    osCreateMesgQueue(D_8004AE18, D_8004AE50, 0xA);
    for (;;) {
        func_80116D80(D_8004AD90, &sp10, 1);
        temp_s1 = (s32 *)(unsigned long)(unsigned int)F32(sp10, 0);
        temp_s0 = F16(sp10, 0xC) * 0xC;
        temp_s2 = func_80104A14(*temp_s1 + temp_s0) + *temp_s1;
        func_80104758(temp_s2, F32(sp10, 4), func_80104A14(*temp_s1 + temp_s0 + 8), func_80104A14(*temp_s1 + temp_s0 + 4));
        func_80116EB0((void *)(unsigned long)(unsigned int)F32(sp10, 0x14), magic, 1);
    }
}
''',
'func_80236594': r'''typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
extern u8 D_800619A8[];
s32 *func_802365B8(s32, s32, void (*)(s32 *));
s32 *func_80236594(s32 a0, s32 a1, void (*a2)(s32 *)) {
    s32 *r = func_802365B8(a0, a1, a2);
    *(u32 *)(unsigned long)&D_800619A8 = (u32)(unsigned long)r;
    return r;
}
''',
'func_802365B8': r'''typedef signed int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;
extern u8 D_80061990[], D_80061994[], D_800619B0[];
s32 func_801043F8(s32, s32, s32);
typedef struct PcNode { u32 next, prev; s32 pad8; s32 callback; s32 arg0; s16 arg1; u16 refs; } PcNode;
static u32 pc_rd32(u32 a) { return *(u32 *)(unsigned long)a; }
static void pc_wr32(u32 a, u32 v) { *(u32 *)(unsigned long)a = v; }
s32 *func_802365B8(s32 arg0, s32 arg1, void (*arg2)(s32 *)) {
    u32 rta = (u32)(unsigned long)&D_80061990;
    u32 rtb = (u32)(unsigned long)&D_800619B0;
    u32 var_s0 = pc_rd32((u32)(unsigned long)&D_80061994);
    s32 var_v1 = 0;
    u32 temp_v0;
    if (var_s0 != rtb) {
        for (;;) {
            PcNode *n = (PcNode *)(unsigned long)var_s0;
            if (n->callback == (s32)(unsigned long)arg2 && n->arg0 == arg0 && (s32)n->arg1 == arg1) var_v1 = 1;
            else { var_s0 = n->prev; if (var_s0 != rtb) continue; }
            break;
        }
    }
    if (var_v1 == 0) var_s0 = rta;
    if (var_v1 == 1) {
        PcNode *n = (PcNode *)(unsigned long)var_s0;
        n->refs++;
        return (s32 *)(unsigned long)var_s0;
    }
    temp_v0 = (u32)(unsigned long)func_801043F8(0x18, 2, 0);
    if (temp_v0 != 0) {
        PcNode *n = (PcNode *)(unsigned long)temp_v0;
        u32 prev = pc_rd32(var_s0 + 4);
        n->prev = prev;
        n->next = var_s0;
        pc_wr32(prev + 0, temp_v0);
        pc_wr32(var_s0 + 4, temp_v0);
        n->arg0 = arg0;
        n->arg1 = (s16)arg1;
        n->callback = (s32)(unsigned long)arg2;
        n->refs = 1;
        if (arg2) arg2((s32 *)(unsigned long)temp_v0);
        return (s32 *)(unsigned long)temp_v0;
    }
    return 0;
}
''',
'func_80104EC4': r'''typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
u8 func_80104F44(s32);
s32 func_80104EC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *dst = (u8 *)(unsigned long)(u32)arg0;
    s32 total = arg1 * arg2;
    s32 i = 0, k;
    if (arg1 == 2 || arg1 == 4) {
        for (; i + arg1 <= total; i += arg1) {
            u8 tmp[8];
            for (k = 0; k < arg1; k++) tmp[k] = func_80104F44(arg3);
            for (k = 0; k < arg1; k++) dst[i + k] = tmp[arg1 - 1 - k];
        }
        for (; i < total; i++) dst[i] = func_80104F44(arg3);
    } else {
        for (; i < total; i++) dst[i] = func_80104F44(arg3);
    }
    return arg2;
}
''',
'func_802364D0': r'''typedef signed int s32; typedef unsigned char u8;
u8 func_80104F44(s32);
s32 func_802364D0(s32 arg0) {
    s32 b3 = func_80104F44(arg0) & 0xFF;
    s32 b2 = func_80104F44(arg0) & 0xFF;
    s32 b1 = func_80104F44(arg0) & 0xFF;
    s32 b0 = func_80104F44(arg0) & 0xFF;
    return b0 + (b1 << 8) + (b2 << 16) + (b3 << 24);
}
''',
'func_8023646C': r'''typedef unsigned char u8; typedef int s32;
u8 func_80104F44(s32);
u8 func_8023646C(s32 arg0) { return func_80104F44(arg0) & 0xFF; }
''',
'func_80105074': r'''typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
s32 func_80103878(s32, s32, s32);
s32 func_80104A14(s32);
extern u8 D_8004ADE0[];
static u32 pc_tbl_get(void) { return *(u32 *)(unsigned long)&D_8004ADE0; }
void func_80105074(s32 *arg0, s32 arg1, void *arg2) {
    s32 pos, size, i;
    u32 tag;
    s32 flags = *(s32 *)((u8 *)arg2 + 0xC);
    u32 *table_slot = (u32 *)((u8 *)arg2 + 0x14);
    pos = func_80104A14(*arg0 + arg1 * 0xC) + *arg0;
    size = func_80104A14(*arg0 + arg1 * 0xC + 4);
    if (func_80104A14(pos) == 0x52415721) {
        *table_slot = 0;
        if (flags & 2) *table_slot = (u32)(unsigned long)func_80103878(4, 3, 0);
        else *table_slot = pc_tbl_get();
        *(u32 *)(unsigned long)*table_slot = (u32)pos;
        return;
    }
    i = (u32)(size + 0x4000) >> 14;
    if (flags & 2) *table_slot = (u32)(unsigned long)func_80103878(i * 4, 3, 0);
    else *table_slot = pc_tbl_get();
    i = 0;
    do {
        tag = (u32)func_80104A14(pos);
        switch (tag) {
        case 0x524E4301: case 0x524E4302: case 0x524E5801: case 0x524E5802:
            *(u32 *)(unsigned long)(*table_slot + i * 4) = (u32)pos;
            i++;
            pos += ((u32)(func_80104A14(pos + 8) + 0x19) >> 3) * 8;
            break;
        case 0x46494C4C:
            *(u32 *)(unsigned long)(*table_slot + i * 4) = (u32)pos;
            i++;
            pos += 8;
            break;
        case 0x454E4421:
            break;
        }
    } while (tag != 0x454E4421);
}
''',
'func_80104F44': r'''typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
s32 func_801046A0(s32, s32, s32, s32);
s32 func_801048A4(s32, s32);
s32 func_8010526C(s32, s32, s32);
u32 func_80104A14(s32);
u8 func_80104F44(s32 arg0) {
    u8 *s = (u8 *)(unsigned long)(u32)arg0;
    s32 temp_s1;
    u32 block, offset;
    if (*(u32 *)(s + 4) >= *(u32 *)(s + 8)) return 0xFF;
    block = *(u32 *)(s + 4) >> 14;
    if (*(u32 *)(s + 0x24) != block) {
        *(u32 *)(s + 0x24) = block;
        if (*(u32 *)(s + 0x18) == 1) {
            offset = *(u32 *)(unsigned long)*(u32 *)(s + 0x14);
            offset += block << 14;
            offset += 8;
            func_8010526C((s32)offset, *(s32 *)(s + 0x20), 0x4000);
        } else if (*(u32 *)(s + 0x18) == 0) {
            temp_s1 = *(s32 *)(unsigned long)(*(u32 *)(s + 0x14) + block * 4);
            switch (func_80104A14(temp_s1)) {
            case 0x524E5801: case 0x524E4301:
                func_801046A0(temp_s1, *(s32 *)(s + 0x1C), *(s32 *)(s + 0x20), *(s32 *)(s + 0x28));
                break;
            case 0x46494C4C:
                func_801048A4(temp_s1, *(s32 *)(s + 0x20));
                break;
            case 0x524E4302: case 0x524E5802:
                break;
            }
        }
    }
    offset = *(u32 *)(s + 4) & 0x3FFF;
    *(u32 *)(s + 4) = *(u32 *)(s + 4) + 1;
    return ((u8 *)(unsigned long)*(u32 *)(s + 0x20))[offset];
}
''',
'func_8010580C': r'''typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u8 bits; u8 pad[3]; u32 ptr; u32 out; u32 end; u32 buf; } BS8010580C;
u16 func_8010580C(u8 count, BS8010580C *s) {
    u16 result = 0;
    u16 mask = 1;
    while (count-- != 0) {
        if (s->bits == 0) {
            u8 *p = (u8 *)(unsigned long)s->ptr;
            s->buf = ((u32)p[3] << 24) + ((u32)p[2] << 16) + ((u32)p[1] << 8) + p[0];
            s->bits = 0x10;
            s->ptr = (u32)(unsigned long)(p + 2);
        }
        if (s->buf & 1) result |= mask;
        mask <<= 1;
        s->buf >>= 1;
        s->bits--;
    }
    return result;
}
''',
'func_801058BC': r'''typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u8 bits; u8 pad[3]; u32 ptr; u32 out; u32 end; u32 buf; } BS801058BC;
typedef struct { u32 pad0; u32 pad4; u32 code; u16 len; u16 padE; } HuffEntry801058BC;
static u16 pc_readbits(u8 count, BS801058BC *s) {
    u16 result = 0;
    u16 mask = 1;
    while (count-- != 0) {
        if (s->bits == 0) {
            u8 *p = (u8 *)(unsigned long)s->ptr;
            s->buf = ((u32)p[3] << 24) + ((u32)p[2] << 16) + ((u32)p[1] << 8) + p[0];
            s->bits = 0x10;
            s->ptr = (u32)(unsigned long)(p + 2);
        }
        if (s->buf & 1) result |= mask;
        mask <<= 1;
        s->buf >>= 1;
        s->bits--;
    }
    return result;
}
u16 func_801058BC(HuffEntry801058BC *t, BS801058BC *s) {
    HuffEntry801058BC *e = t;
    u8 i = 0;
    while (e->len == 0 || (s->buf & ((1 << e->len) - 1)) != e->code) { e++; i++; }
    pc_readbits(e->len, s);
    if (i < 2) return i;
    return pc_readbits((u8)(i - 1), s) | (1 << (i - 1));
}
''',
'func_80105350': r'''typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u8 bits; u8 pad[3]; u32 in; u32 out; u32 end; u32 buf; u8 t0[0x100]; u8 t1[0x100]; u8 t2[0x100]; } Unp80105350;
void func_80105510(void *, s32, void *);
void func_80105530(void *, s32, void *);
s32 func_8010580C(s32, void *);
s32 func_801058BC(void *, void *);
void func_80105350(void *arg0, s32 arg1, void *arg2) {
    Unp80105350 *p = (Unp80105350 *)arg2;
    u16 count, n;
    u8 *src, *out, *in;
    func_80105510(arg0, arg1, p);
    func_8010580C(2, p);
    while (p->out < p->end) {
        func_80105530(p->t0, 0x10, p);
        func_80105530(p->t1, 0x10, p);
        func_80105530(p->t2, 0x10, p);
        count = (u16)func_8010580C(0x10, p);
        goto lit;
match:
        out = (u8 *)(unsigned long)p->out;
        src = out - ((u16)func_801058BC(p->t1, p) + 1);
        n = (u16)func_801058BC(p->t2, p) + 2;
        while (n--) *out++ = *src++;
        p->out = (u32)(unsigned long)out;
lit:
        n = (u16)func_801058BC(p->t0, p);
        out = (u8 *)(unsigned long)p->out;
        in = (u8 *)(unsigned long)p->in;
        while (n--) *out++ = *in++;
        p->out = (u32)(unsigned long)out;
        p->in = (u32)(unsigned long)in;
        p->buf = ((((u32)in[2] << 16) + ((u32)in[1] << 8) + in[0]) << p->bits) + (p->buf & ((1u << p->bits) - 1));
        if (--count) goto match;
    }
}
''',
'func_801041C4': r'''typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u8 D_8004A510[];
extern u8 D_8004A5A0[];
extern u8 D_8004AD78[];
extern s32 D_100540;
s32 func_80103878(s32, s32, s32 *);
s32 func_80104114(u32);
void *memcpy(void *, const void *, u32);
void func_801041C4(void) {
    u32 p;
    s16 i;
    u32 head = *(u32 *)(D_8004AD78 + 0);
    u32 used = *(u32 *)(D_8004AD78 + 4);
    *(u16 *)(D_8004A510 + 4) = 0x64;
    *(u32 *)(D_8004A510 + 0x88) = (u32)(unsigned long)func_80103878(0x7D0, 3, &D_100540);
    *(u16 *)(D_8004A510 + 0) = (u16)func_80104114(head);
    *(u16 *)(D_8004A510 + 2) = (u16)func_80104114(used);
    p = head;
    for (i = 0; i < *(u16 *)(D_8004A510 + 0); i++) {
        *(u32 *)(D_8004A510 + 8 + i * 4) = p;
        p = *(u32 *)(unsigned long)p;
    }
    p = used;
    for (i = 0; i < *(u16 *)(D_8004A510 + 2); i++) {
        *(u32 *)(D_8004A510 + 0x48 + i * 4) = p;
        p = *(u32 *)(unsigned long)p;
    }
    memcpy((void *)(unsigned long)*(u32 *)(D_8004A510 + 0x88), D_8004A5A0, *(u16 *)(D_8004A510 + 4) * 0x14);
}
''',
'func_801042FC': r'''typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u8 D_8004A510[];
extern u8 D_8004A5A0[];
extern u8 D_8004AD78[];
void func_801035A4(void);
void *memcpy(void *, const void *, u32);
s32 func_801035A4_hack_placeholder;
void func_801042FC(void) {
    s16 i;
    u32 cnt0 = *(u16 *)(D_8004A510 + 0);
    u32 cnt1 = *(u16 *)(D_8004A510 + 2);
    u32 cnt2 = *(u16 *)(D_8004A510 + 4);
    func_801035A4();
    memcpy(D_8004A5A0, (void *)(unsigned long)*(u32 *)(D_8004A510 + 0x88), cnt2 * 0x14);
    u32 *pp = (u32 *)(D_8004AD78 + 0);
    for (i = 0; i < cnt0; i++) {
        *pp = *(u32 *)(D_8004A510 + 8 + i * 4);
        pp = (u32 *)(unsigned long)*pp;
    }
    pp = (u32 *)(D_8004AD78 + 4);
    for (i = 0; i < cnt1; i++) {
        *pp = *(u32 *)(D_8004A510 + 0x48 + i * 4);
        pp = (u32 *)(unsigned long)*pp;
    }
}
''',
'func_8011BA20': r'''typedef signed char s8;
typedef signed int s32;
s8 *func_8011BA20(s8 *arg0, s8 arg1, s32 arg2) {
    s8 *p = arg0;
    s32 n = arg2;
    while (n > 0) { *p++ = arg1; n--; }
    return arg0;
}
''',
'func_8022D440': r'''typedef signed int s32;
s32 func_80103878(s32, s32, s32 *);
s32 func_8022D440(s32 arg0, s32 arg1, void *tag) {
    s32 r;
    (void)arg1; (void)tag;
    if (arg0 <= 0) return 0;
    r = func_80103878(arg0, 12, 0);
    return r;
}
''',
'func_8022D6A8': r'''typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef float f32;
typedef struct { s16 unk0[5]; s16 a, b, c, d, e, f; } Out8022D6A8;
extern Out8022D6A8 D_800597B0;
static s16 pc_k16(const u8 *keys, int i) {
    return (s16)(((u16)keys[i * 10] << 8) | keys[i * 10 + 1]);
}
static s8 pc_k8(const u8 *keys, int i, int j) {
    return (s8)keys[i * 10 + 4 + j];
}
void func_8022D6A8(s32 keys_ptr, s32 t, s32 unused) {
    const u8 *keys = (const u8 *)(unsigned long)keys_ptr;
    s32 n, i, lo = 0, hi = 0;
    f32 frac;
    (void)unused;
    D_800597B0.a = 0; D_800597B0.b = 0; D_800597B0.c = 0; D_800597B0.d = 0;
    for (i = 0; pc_k16(keys, i) != 0; i++) { }
    n = i;
    if (n <= 0) { D_800597B0.a = D_800597B0.b = D_800597B0.c = D_800597B0.d = D_800597B0.e = D_800597B0.f = 0; return; }
    if (t < pc_k16(keys, 0)) lo = hi = 0;
    if (t >= pc_k16(keys, n - 1)) lo = hi = n - 1;
    for (i = 0; i < n - 1; i++) {
        if (t >= pc_k16(keys, i) && t < pc_k16(keys, i + 1)) { lo = i; hi = i + 1; }
    }
    if (hi == lo) frac = 0.0f;
    else frac = (f32)(t - pc_k16(keys, lo)) / (f32)(pc_k16(keys, hi) - pc_k16(keys, lo));
    D_800597B0.a = (s16)(pc_k8(keys, lo, 0) + frac * (pc_k8(keys, hi, 0) - pc_k8(keys, lo, 0)));
    D_800597B0.b = (s16)(pc_k8(keys, lo, 1) + frac * (pc_k8(keys, hi, 1) - pc_k8(keys, lo, 1)));
    D_800597B0.c = (s16)(pc_k8(keys, lo, 2) + frac * (pc_k8(keys, hi, 2) - pc_k8(keys, lo, 2)));
    D_800597B0.d = (s16)(pc_k8(keys, lo, 3) + frac * (pc_k8(keys, hi, 3) - pc_k8(keys, lo, 3)));
    D_800597B0.e = (s16)((pc_k8(keys, lo, 4) + 8) + frac * (pc_k8(keys, hi, 4) - pc_k8(keys, lo, 4)));
    D_800597B0.f = (s16)((pc_k8(keys, lo, 5) + 8) + frac * (pc_k8(keys, hi, 5) - pc_k8(keys, lo, 5)));
}
''',
'func_80106930': r'''typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;
s32 func_80104A14(s32);
u8 *func_80106930(s32 *arg0, s16 arg1) {
    s32 off = func_80104A14(*arg0 + (arg1 * 0xC));
    return (u8 *)(unsigned long)((u32)(*arg0 + off + 8));
}
''',
'func_80246F50': r'''typedef signed int s32; typedef unsigned int u32; typedef unsigned short u16; typedef signed char s8; typedef unsigned char u8;
s32 func_80230A3C(); s32 func_802470A0(); s32 func_8025BF10(); s32 func_8026D780();
extern volatile long D_8002DBD0[]; extern u16 D_80075B40[]; extern char D_8007DB78[];
void func_80246F50(s32 arg0, s32 arg1) {
    u8 *slot = (u8 *)D_8002DBD0 + arg1 * 0x10;
    func_8026D780(arg1);
    u32 p = *(u32 *)(slot + 0);
    if (p != 0) {
        u32 q = *(u32 *)(unsigned long)(p + 8);
        if (q != 0) {
            u32 r = *(u32 *)(unsigned long)(q + 0x64);
            if (r != 0) *(u16 *)(unsigned long)(r + 0x3C) |= 4;
        }
        func_8025BF10(p);
        *(u32 *)(slot + 0) = 0;
        *(s32 *)(slot + 8) = 0;
        *(s32 *)(slot + 4) = -1;
    }
    if (arg0 != -1) {
        if (D_80075B40[arg1] != 0xFFFF) func_80230A3C(D_80075B40[arg1]);
        *(s32 *)(slot + 8) = 1;
        *(s32 *)(slot + 4) = arg0;
        func_802470A0(arg0, arg1);
        return;
    }
    {
        u16 *ps = (u16 *)((u8 *)D_80075B40 + arg1 * 2);
        if (*ps != 0xFFFF) func_80230A3C(*ps);
        *ps = 0xFFFF;
    }
    *(s32 *)(slot + 4) = arg0;
    *(s32 *)((u8 *)D_8007DB78 + arg1 * 4 + 0x30) = arg0;
    *(s8 *)((u8 *)D_8007DB78 + arg1 + 0x2C) = 0;
}
''',
'func_80268E6C': r'''typedef signed int s32;
typedef unsigned int u32;
s32 func_80268E6C(s32 arg0, s32 arg1) {
    u32 p = *(u32 *)(unsigned long)(0x80030EE0UL + (u32)arg0 * 4U);
    return ((s32 (*)(s32))(unsigned long)p)(arg1);
}
''',
'func_80230048': r'''typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
static u32 pc30048_be32(const u8 *p) { return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | (u32)p[3]; }
static u16 pc30048_be16(const u8 *p) { return (u16)(((u16)p[0] << 8) | (u16)p[1]); }
static u32 pc30048_rd(u8 *p, u32 off) { return pc30048_be32(p + off); }
static void pc30048_wr(u8 *p, u32 off, u32 v) { p[off] = (u8)v; p[off+1] = (u8)(v >> 8); p[off+2] = (u8)(v >> 16); p[off+3] = (u8)(v >> 24); }
static u32 pc30048_le32(const u8 *p) { return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24); }
static void pc30048_swap16(u8 *p, u32 n) {
    for (u32 i = 0; i + 1 < n; i += 2) { u8 t = p[i]; p[i] = p[i + 1]; p[i + 1] = t; }
}
static void pc30048_swap32(u8 *p, u32 n) {
    for (u32 i = 0; i + 3 < n; i += 4) {
        u8 t = p[i]; p[i] = p[i + 3]; p[i + 3] = t;
        t = p[i + 1]; p[i + 1] = p[i + 2]; p[i + 2] = t;
    }
}
static void pc30048_fix_track_table(u8 *p, u32 table_off, u32 keys_off, u32 key_size, u32 count, u32 stride) {
    u32 tbl_addr = *(u32 *)(p + table_off);
    u32 keys_addr = *(u32 *)(p + keys_off);
    u8 *keys;
    s32 *tbl;
    u32 done[256];
    u32 ndone = 0;
    if (!tbl_addr || !keys_addr) return;
    tbl = (s32 *)(unsigned long)tbl_addr;
    keys = (u8 *)(unsigned long)keys_addr;
    for (u32 i = 0; i < count; i++) {
        u32 w = (u32)tbl[i];
        u32 baseaddr, nkeys = 1;
        u8 *base;
        if (!w) continue;
        baseaddr = w & ~1u;
        base = (u8 *)(unsigned long)baseaddr;
        if (w & 1) {
            /* single key value */
        } else {
            u32 words = stride / 4;
            nkeys = 0;
            for (u32 k = 0; k < words; k++) { u32 x = pc30048_le32(keys + k * 4); while (x) { nkeys += (u32)(x & 1u); x >>= 1; } }
            pc30048_swap32(keys, words * 4);
            keys += stride;
        }
        {
            int seen = 0;
            for (u32 d = 0; d < ndone; d++) if (done[d] == baseaddr) { seen = 1; break; }
            if (!seen) {
                pc30048_swap16(base, nkeys * key_size);
                if (ndone < 256) done[ndone++] = baseaddr;
            }
        }
    }
}
void func_80230048(u32 arg0, void *arg1v) {
    u8 *p = (u8 *)arg1v;
    u32 raw = (arg0 == 0);
    u32 delta = (u32)(unsigned long)arg1v - arg0;
    u32 count = raw ? pc30048_be16(p + 4) : (u32)((u16)p[4] | ((u16)p[5] << 8));
    u32 v, p10, p14;
    if (raw) {
        v = pc30048_be16(p + 0); p[0] = (u8)v; p[1] = (u8)(v >> 8);
        v = pc30048_be16(p + 2); p[2] = (u8)v; p[3] = (u8)(v >> 8);
        v = pc30048_be16(p + 6); p[6] = (u8)v; p[7] = (u8)(v >> 8);
        pc30048_wr(p, 0x18, pc30048_be32(p + 0x18));
        pc30048_wr(p, 0x1C, pc30048_be32(p + 0x1C));
        pc30048_wr(p, 0x20, pc30048_be32(p + 0x20));
    }
    p[4] = (u8)count; p[5] = (u8)(count >> 8);
    v = (raw ? pc30048_be32(p + 8) : pc30048_le32(p + 8)) + delta; pc30048_wr(p, 8, v);
    v = (raw ? pc30048_be32(p + 0xC) : pc30048_le32(p + 0xC)) + delta; pc30048_wr(p, 0xC, v);
    p10 = (raw ? pc30048_be32(p + 0x10) : pc30048_le32(p + 0x10)) + delta; pc30048_wr(p, 0x10, p10);
    p14 = (raw ? pc30048_be32(p + 0x14) : pc30048_le32(p + 0x14)) + delta; pc30048_wr(p, 0x14, p14);
    for (u32 i = 0; i < count; i++) {
        u32 a = p10 + i * 4;
        u8 *q = (u8 *)(unsigned long)a;
        v = raw ? pc30048_be32(q) : pc30048_le32(q);
        if (v) pc30048_wr(q, 0, v + delta);
        a = p14 + i * 4;
        q = (u8 *)(unsigned long)a;
        v = raw ? pc30048_be32(q) : pc30048_le32(q);
        if (v) pc30048_wr(q, 0, v + delta);
    }
    {
        u32 a = p14 + count * 4;
        u8 *q = (u8 *)(unsigned long)a;
        v = raw ? pc30048_be32(q) : pc30048_le32(q);
        if (v) pc30048_wr(q, 0, v + delta);
    }
    if (raw) {
        u32 stride = (u32)((u16)p[6] | ((u16)p[7] << 8));
        pc30048_fix_track_table(p, 0x10, 0x08, 8, count, stride);
        pc30048_fix_track_table(p, 0x14, 0x0C, 6, count, stride);
    }
}
''',
'func_80104A14': r'''typedef unsigned int u32;
typedef unsigned char u8;
s32 func_80104A14(s32 arg0) {
    u32 a = (u32)arg0;
    u8 *b = (u8 *)(unsigned long)a;
    if ((a & 0x80000000u) || (a >= 0x00200000u && a < 0x00300000u)) {
        return (s32)(((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | (u32)b[3]);
    }
    return *(s32 *)(unsigned long)a;
}
''',
'func_8010670C': r'''void *func_80103878(s32, s32, s32 *);
s32 func_80116D80(s32 *, s32 *, s32);
s32 func_80116EB0(s32 *, void *, s32);
s32 osCreateMesgQueue(s32 *, s32 *, s32);
extern s32 D_8004B44C;
typedef struct { s16 type; s16 pad; s32 val; s32 p; s32 q; } Msg;
s32 func_8010670C(s32 arg0, s32 arg1) {
    s32 q[6];
    Msg m;
    s32 buf[2];
    s32 temp_s1;
    u32 var_s0;
    void *temp_v0;
    var_s0 = ((u32)(arg0 + 0xFFF)) >> 0xC;
    temp_s1 = (var_s0 + 1) & (~1);
    if (!(arg1 & 1)) {
        var_s0 = 0;
    }
    osCreateMesgQueue(q, &buf[0], 1);
    m.type = 3;
    m.val = arg0;
    m.q = (s32)(unsigned long)q;
    temp_v0 = func_80103878(var_s0 * 4 + (temp_s1 + 0x18), 3, 0);
    m.p = (s32)(unsigned long)temp_v0;
    *((s32 *)((u8 *)temp_v0 + 8)) = arg1;
    func_80116EB0(&D_8004B44C, &m, 1);
    func_80116D80(q, &buf[1], 1);
    return buf[1];
}
''',
'func_80104CFC': r'''typedef s32 M2C_UNK;
void *func_80103878(M2C_UNK, M2C_UNK, M2C_UNK *);
s32 func_80104A14(s32);
M2C_UNK func_80105074(s32 *, s32, void *);
extern M2C_UNK D_100560;
extern M2C_UNK D_10056C;
s32 func_80104CFC(s32 *arg0, s32 arg1) {
    void *temp_s0;
    temp_s0 = func_80103878(0x2C, 3, NULL);
    *(s32 *)((u8 *)temp_s0 + 8) = func_80104A14(*arg0 + (arg1 * 0xC) + 4);
    *(s32 *)((u8 *)temp_s0 + 0xC) = 3;
    *(s32 *)((u8 *)temp_s0 + 4) = 0;
    *(void **)((u8 *)temp_s0 + 0x1C) = func_80103878(0x4200, 5, &D_10056C);
    *(void **)((u8 *)temp_s0 + 0x20) = func_80103878(0x4200, 5, &D_10056C);
    *(void **)((u8 *)temp_s0 + 0x28) = func_80103878(0x314, 4, &D_100560);
    *(s32 *)((u8 *)temp_s0 + 0x24) = -1;
    *(s32 *)((u8 *)temp_s0 + 0x18) = 0;
    func_80105074(arg0, arg1, temp_s0);
    return (s32)(unsigned long)temp_s0;
}
''',
'func_80103210': r'''typedef s32 M2C_UNK;
M2C_UNK func_80104460();
M2C_UNK func_80105AB0();
M2C_UNK func_801061A0();
M2C_UNK func_801064BC();
M2C_UNK func_80107BC0();
M2C_UNK func_80115EA0(M2C_UNK);
M2C_UNK func_80116200(M2C_UNK *);
M2C_UNK func_8021D5A0(s32);
M2C_UNK func_8022D404();
M2C_UNK func_8022F430();
M2C_UNK func_802305A0();
M2C_UNK osViBlack(M2C_UNK);
extern M2C_UNK D_80027940;
void func_80103210(s32 arg0) {
    func_80115EA0(0xFE);    func_80116200(&D_80027940);    osViBlack(1);    func_80105AB0();    func_801061A0();    func_801064BC();    func_80104460();    func_80107BC0();    func_8022F430();    func_802305A0();    func_8022D404();    func_8021D5A0(arg0);
}
''',
'func_80103298': r'''void func_801069C0(void *, int, int, int);
void func_80117040(int, int);
extern void osYieldThread(void);
extern int D_103210;

void func_80103298(void) {
    func_801069C0(&D_103210, 0x800, 0x74, 1);
    func_80117040(0, 0);
    for (;;) {
        osYieldThread();
    }
}
''',
'func_8021F804': r'''typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef short s16; typedef int s32;
typedef struct { u32 next; s16 unk04; u16 count; } RampHdr;
extern u32 D_800569C0;
extern u32 D_800569C4;
extern u32 D_800569C8;
void *func_8021E320(s32);
void *func_8021F804(void) {
    void *var_a1;
    void *tmp;
    if (*(u32 *)(&D_800569C8) != 0) {
        var_a1 = (void *)(unsigned long)*(u32 *)(&D_800569C8);
        *(u32 *)(&D_800569C8) = (u32)(unsigned long)((char *)var_a1 + 0x1C);
        RampHdr *h = (RampHdr *)(unsigned long)*(u32 *)(&D_800569C4);
        h->count++;
        if ((s16)h->count >= h->unk04) *(u32 *)(&D_800569C8) = 0;
    } else {
        tmp = func_8021E320(0x1C08);
        var_a1 = NULL;
        if (tmp != NULL) {
            RampHdr *h = (RampHdr *)tmp;
            h->count = 1;
            h->next = 0;
            h->unk04 = 0x100;
            if (*(u32 *)(&D_800569C0) != 0) {
                u32 old = *(u32 *)(&D_800569C4);
                *(u32 *)(&D_800569C4) = (u32)(unsigned long)tmp;
                *(u32 *)(unsigned long)old = (u32)(unsigned long)tmp;
            } else {
                *(u32 *)(&D_800569C4) = (u32)(unsigned long)tmp;
                *(u32 *)(&D_800569C0) = (u32)(unsigned long)tmp;
            }
            var_a1 = (char *)tmp + 8;
            *(u32 *)(&D_800569C8) = (u32)(unsigned long)((char *)tmp + 0x24);
        }
    }
    return var_a1;
}
''',
'func_8021E1B8': r'''typedef struct { u32 p0; s32 v4; u32 p8; s32 pad; s32 p10; } Ent;
extern s32 D_8002C114[];
extern u8 D_8002C1C0[];
extern s32 D_8002C240;
extern u8 D_8004AECC[];
extern u8 D_800527D0[];
extern u8 D_80053860[];
void osWritebackDCacheAll(void *, s32 *);
void func_80116EB0(void *, unsigned long, s32);
void func_8021E1B8(void) {
    Ent *e = (Ent *)(D_800527D0 + (D_8002C240 * 0x14));
    s32 *q = &D_8002C114[D_8002C240];
    e->p0 = (u32)(unsigned long)(D_8002C1C0 + (D_8002C240 << 6));
    e->p8 = (u32)(unsigned long)D_80053860;
    e->v4 = *q;
    e->p10 = 0x13;
    osWritebackDCacheAll(e, q);
    func_80116EB0(D_8004AECC, (unsigned long)(D_800527D0 + (D_8002C240 * 0x14)), 1);
    D_8002C240 = (D_8002C240 + 1) % 2;
}
''',
'func_801159C8': r'''/* PC HLE: RSP microcode loading/SP DMA is handled by runtime task completion events. */
void func_801159C8(void *arg0) { (void)arg0; }
''',
'func_80105F34': r'''typedef unsigned char u8; typedef unsigned int u32; typedef int s32;
extern u32 D_8004AEB8;
extern u32 D_8004AEC4;
s32 func_80115E60(void);
void func_80105F34(s32 *mode_p, u32 *out, u32 *out2) {
    s32 mode = *mode_p;
    u8 *gb = (u8 *)&D_8004AEB8;
    u32 head = *(u32 *)(gb + 8);
    u32 tail = *(u32 *)(gb + 0x0C);
    if ((head != 0) && (mode & 1)) {
        *out = head;
        *(u32 *)(gb + 8) = *(u32 *)((unsigned long)head + 0xC);
        return;
    }
    if ((tail != 0) && (*(s32 *)((unsigned long)tail + 4) != func_80115E60())) {
        s32 flags = *(s32 *)((unsigned long)tail + 0x10);
        if (flags & 8) {
            if (mode & 1) {
                *out = tail;
                *(s32 *)((unsigned long)tail + 0x10) = flags & ~8;
                D_8004AEC4 = *(u32 *)((unsigned long)tail + 0xC);
            }
        } else if (mode == 3) {
            *out2 = tail;
            *out = tail;
            D_8004AEC4 = *(u32 *)((unsigned long)tail + 0xC);
        }
    }
}
''',
'func_80106010': r'''typedef unsigned char u8; typedef unsigned int u32; typedef int s32;
extern u32 D_8004AEB8;
void func_80105F34(s32 *, u32 *, u32 *);
void func_801159C8(void *);
void osSpTaskStartGo(void *);
void osWritebackDCacheAll(void);
void func_80106010(void) {
    s32 mode;
    u32 task = 0, same = 0;
    u8 *gb = (u8 *)&D_8004AEB8;
    u32 cur = *(u32 *)(gb + 0);
    u32 inflight = *(u32 *)(gb + 4);
    mode = (cur == 0) ? 1 : 0;
    if (inflight == 0) mode |= 2;
    func_80105F34(&mode, &task, &same);
    if (task != 0) {
        u8 *node = (u8 *)(unsigned long)task;
        u8 *tp = (u8 *)(unsigned long)*(u32 *)node;
        if (*(s32 *)tp == 2) osWritebackDCacheAll();
        func_801159C8(tp);
        osSpTaskStartGo(tp);
        *(u32 *)(gb + 0) = task;
        if (task == same) *(u32 *)(gb + 4) = task;
    }
}
''',
'func_80105EE8': r'''typedef unsigned char u8; typedef unsigned int u32; typedef int s32;
extern u32 D_8004AEB8;
extern u32 D_8004AEC0;
void func_80105EE8(void *arg0) {
    u8 *node = (u8 *)(unsigned long)(u32)(unsigned long)arg0;
    u8 *hdr = (u8 *)(unsigned long)*(u32 *)node;
    *(u32 *)(node + 0xC) = 0;
    s32 type = *(s32 *)hdr;
    if (type == 2) {
        D_8004AEC0 = (u32)(unsigned long)node;
        return;
    }
    if (type == 1) {
        u8 *gb = (u8 *)&D_8004AEB8;
        u32 t = *(u32 *)(gb + 0x0C);
        if (t != 0) {
            *(u32 *)((unsigned long)t + 0x0C) = (u32)(unsigned long)node;
            return;
        }
        *(u32 *)(gb + 0x0C) = (u32)(unsigned long)node;
    }
}
''',
'func_80105E18': r'''typedef unsigned int u32; typedef int s32;
typedef struct { s32 unk0, unk4, unk8, next, flags; } Node80105E18;
extern u32 D_8004AEB8;
extern u32 D_8004AEC4;
s32 func_80105D98(void *);
s32 func_80115C90(s32);
void func_80105E18(void) {
    u8 *gb = (u8 *)&D_8004AEB8;
    Node80105E18 *node = (Node80105E18 *)(unsigned long)*(u32 *)(gb + 0);
    *(u32 *)(gb + 0) = 0;
    if ((node->flags & 4) && func_80115C90(node->unk0) != 0) {
        node->flags = (node->flags & ~4) | 8;
        if (*(u32 *)(gb + 8) != 0) {
            node->next = *(s32 *)(gb + 8);
        } else {
            node->next = 0;
        }
        D_8004AEC4 = (u32)(unsigned long)node;
    } else {
        node->flags &= ~1;
        func_80105D98(node);
    }
}
''',
'func_80105EB0': r'''typedef unsigned int u32; typedef int s32;
extern u32 D_8004AEB8;
s32 func_80105D98(void *);
void func_80105EB0(void) {
    u8 *gb = (u8 *)&D_8004AEB8;
    u8 *node = (u8 *)(unsigned long)*(u32 *)(gb + 4);
    *(u32 *)(gb + 4) = 0;
    if (node == NULL) return;
    *(s32 *)(node + 0x10) &= ~2;
    func_80105D98(node);
}
''',
'func_80115D60': r'''void func_8011BA20(void *, s32, s32);
void func_80116410(void);
extern s32 D_80000300;
typedef struct {
    s16 unk0;
    s16 unk2;
    u32 unk4;
    u32 unk8;
    s32 unkC;
    u8 pad10[0x20];
} Rec_80027720;
extern Rec_80027720 D_80027720[2];
extern u32 D_80027780;
extern u32 D_80027784;
extern s32 D_800277B0[];
extern s32 D_80027800[];
extern s32 D_80027850[];
void func_80115D60(void) {
    Rec_80027720 *ptr;
    s32 sel;
    func_8011BA20(D_80027720, 0, 0x60);
    sel = D_80000300;
    D_80027784 = (u32)(unsigned long)&D_80027720[1];
    D_80027720[1].unk2 = 1;
    D_80027720[0].unk2 = 1;
    D_80027780 = (u32)(unsigned long)&D_80027720[0];
    D_80027720[1].unk4 = 0x80000000;
    D_80027720[0].unk4 = 0x80000000;
    if (sel == 0) {
        D_80027720[1].unk8 = (u32)(unsigned long)D_80027800;
    } else if (sel == 2) {
        D_80027720[1].unk8 = (u32)(unsigned long)D_80027850;
    } else {
        D_80027720[1].unk8 = (u32)(unsigned long)D_800277B0;
    }
    ptr = (Rec_80027720 *)(unsigned long)D_80027784;
    ptr->unk0 = 0x20;
    ptr->unkC = ((s32 *)(unsigned long)ptr->unk8)[1];
    while (*(volatile u32 *)0xA4400010 > 10) {
    }
    *(volatile u32 *)0xA4400000 = 0;
    func_80116410();
}
''',
'func_80116010': r'''typedef struct { u16 type; u8 pri; u8 status; u32 retQueue; } IoHdr;
typedef struct { IoHdr hdr; s32 pad[4]; } IoMesg;
typedef struct { s32 active; void *thread; void *cmdQueue; void *evtQueue; void *acsQueue; void *dma; void *edma; } DevMgr;
typedef struct { u16 state; u16 retraceCount; u32 framep; u32 modep; u32 control; u32 msgq; u32 msg; } ViContext;
extern u16 D_8004F0E0;
extern u32 D_80050430;
extern u32 D_80050434;
extern u64 D_80050438;
ViContext *func_80116190(void);
s32 func_80116D80(void *, void *, s32);
s32 func_80116EB0(void *, unsigned long, s32);
void func_80116410(void);
u32 osGetCount(void);
void __osTimerInterrupt(void);

void func_80116010(void *arg) {
    ViContext *vc;
    DevMgr *dm;
    IoMesg *mb;
    u32 count;
    s32 first;
    mb = 0;
    first = 0;
    vc = func_80116190();
    D_8004F0E0 = vc->retraceCount;
    if (D_8004F0E0 == 0) {
        D_8004F0E0 = 1;
    }
    dm = (DevMgr *)arg;
    while (1) {
        func_80116D80(dm->evtQueue, &mb, 1);
        switch (mb->hdr.type) {
        case 13:
            func_80116410();
            D_8004F0E0--;
            if (D_8004F0E0 == 0) {
                vc = func_80116190();
                if (vc->msgq != 0) {
                    func_80116EB0((void *)(unsigned long)vc->msgq, (unsigned long)vc->msg, 0);
                }
                D_8004F0E0 = vc->retraceCount;
            }
            D_80050434++;
            if (first) {
                count = osGetCount();
                D_80050438 = count;
                first = 0;
            }
            count = D_80050430;
            D_80050430 = osGetCount();
            count = D_80050430 - count;
            D_80050438 = D_80050438 + count;
            break;
        case 14:
            __osTimerInterrupt();
            break;
        }
    }
}
''',
'func_80107BC0': r'''/* PC: audio subsystem init deferred until the CPU audio mixer is wired in. */
void func_80107BC0(void) { }
''',
'func_8022F430': r'''typedef struct { u16 unk0; u16 unk2; u32 data; } E74;
typedef struct { u32 owner; s16 id; s16 state; u8 pad[0x18]; } E70;
typedef struct { u8 pad0[0x2C]; s16 anim; u8 pad2E[0xA]; } E4F4;
s32 func_801043F8();
void func_8022F60C(void);
extern s16 D_2021A0[];
extern s16 D_2021F4[];
extern u32 D_80000318;
extern E4F4 D_8003A4F4[];
extern u8 D_8004AE48[];
extern E74 *D_80059874;
extern u8 *D_80059878;
extern E70 *D_80059870;
extern u16 D_80059880;

void func_8022F430(void) {
    u32 i;
    s16 *list;
    s32 j;
    func_8022F60C();
    D_80059880 = (D_80000318 > 0x400000) ? 0x600 : 0x300;
    D_80059874 = (E74 *)(unsigned long)(unsigned int)func_801043F8(D_80059880 * 8, 3, 0);
    D_80059878 = (u8 *)(unsigned long)(unsigned int)func_801043F8(D_80059880 << 8, 3, 0);
    D_80059870 = (E70 *)(unsigned long)(unsigned int)func_801043F8(0xED80, 3, 0);
    {
        u8 *data = D_80059878;
        for (i = 0; i < D_80059880; i++) {
            D_80059874[i].data = (u32)(unsigned long)data;
            data += 0x100;
            D_80059874[i].unk0 = 0xFFFF;
            D_80059874[i].unk2 = 0;
        }
    }
    list = (D_80000318 > 0x400000) ? D_2021A0 : D_2021F4;
    if (*list != -1) {
        j = 0;
        do {
            s32 anim;
            s32 found;
            anim = D_8003A4F4[list[j++]].anim;
            found = 0;
            for (i = 0; i < 0x76C; i++) {
                if (D_80059870[i].owner == (u32)(unsigned long)D_8004AE48 && D_80059870[i].id == anim) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                for (i = 0; i < 0x76C; i++) {
                    if (D_80059870[i].owner == 0 && D_80059870[i].id == 0) {
                        D_80059870[i].owner = (u32)(unsigned long)D_8004AE48;
                        D_80059870[i].id = anim;
                        D_80059870[i].state = 4;
                        break;
                    }
                }
            }
        } while (list[j] != -1);
    }
}
''',
'func_802305A0': r'''extern u32 D_80000318;
extern void *D_80059890;
extern void *D_80059894;
extern u32 D_8005989C;
extern u32 D_800598A0;
void *func_801043F8(s32, s32, s32);
void func_8011BA20(void *, s32, s32);
void func_8023067C(void);

void func_802305A0(void) {
    u8 *row;
    u8 *buf;
    u32 i;
    func_8023067C();
    func_8011BA20(&D_800598A0, 0, 0x4E20);
    D_8005989C = (D_80000318 > 0x400000) ? 0x400 : 0x200;
    D_80059890 = func_801043F8(D_8005989C * 8, 3, 0);
    buf = (u8 *)func_801043F8(D_8005989C << 8, 3, 0);
    D_80059894 = buf;
    row = (u8 *)D_80059890;
    for (i = 0; i < D_8005989C; i++) {
        *(u16 *)(row + 0) = 0xFFFF;
        *(u16 *)(row + 2) = 0;
        *(u32 *)(row + 4) = (u32)(unsigned long)buf;
        buf += 0x100;
        row += 8;
    }
}
''',
'func_8022EFF4': r'''typedef signed int s32; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
s32 func_80104BF0(s32, s32);
void func_80104980(s32, s32, s32, s32);
extern u8 D_8004AE18[];
static u32 pc2eff4_be32(const u8 *p) { return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | (u32)p[3]; }
u32 *func_8022EFF4(s32 arg0, s16 arg1, u32 *arg2) {
    u32 *s0;
    u32 n, i;
    if (arg2 == 0) s0 = (u32 *)(unsigned long)func_80104BF0(arg0, arg1);
    else { s0 = arg2; func_80104980(arg1, (s32)(unsigned long)s0, arg0, (s32)(unsigned long)D_8004AE18); }
    n = pc2eff4_be32((const u8 *)s0) >> 2;
    for (i = 0; i < n; i++) {
        u32 v = pc2eff4_be32((const u8 *)(s0 + i)) + (u32)(unsigned long)s0;
        s0[i] = v;
    }
    return s0;
}
''',
'func_80104BC0': r'''typedef signed int s32;
s32 func_80104A14(s32);
s32 func_80104BC0(s32 *arg0, s32 arg1) {
    return func_80104A14(*arg0 + (arg1 * 0xC) + 4);
}
''',
'func_80104BF0': r'''typedef signed int s32;
s32 func_80103878(s32, s32, s32 *);
s32 func_80104BC0(s32 *, s32);
void func_80104980(s32, s32, s32, s32 *);
extern s32 D_8004AE18;
s32 func_80104BF0(s32 arg0, s32 arg1) {
    s32 t = func_80103878(func_80104BC0((s32 *)arg0, arg1), 3, 0);
    func_80104980(arg1, t, arg0, &D_8004AE18);
    return t;
}
''',
'func_802D1544': r'''typedef signed int s32; typedef unsigned int u32; typedef unsigned char u8; typedef signed char s8; typedef short s16;
extern u32 D_8005E9F0;
extern s32 D_8005E9FC;
s8 func_8023646C(s32);
s32 func_802D1544(s32 arg0) {
    s32 total = arg0;
    u32 h = D_8005E9F0;
    u32 leafbase = *(u32 *)(unsigned long)(h + 8);
    s16 n = *(s16 *)(unsigned long)(h + 0x20);
    s32 cnt = (n + 7) / 8;
    for (s32 i = 0; i < n; i++) {
        u32 rec = leafbase + (u32)i * 0x28;
        *(u32 *)(unsigned long)(rec + 0x20) = (u32)total;
        for (s32 j = 0; j < cnt; j++)
            *(s8 *)(unsigned long)(total + j) = func_8023646C(D_8005E9FC);
        total += cnt;
    }
    return total;
}
''',
'func_802D166C': r'''typedef signed int s32; typedef unsigned int u32; typedef unsigned char u8; typedef signed char s8; typedef short s16;
extern u32 D_8005E9F0;
extern s32 D_8005E9FC;
s8 func_8023646C(s32);
s32 func_802D166C(u8 *arg0) {
    u32 h = D_8005E9F0;
    s16 n = *(s16 *)(unsigned long)(h + 0x20);
    *(u32 *)(unsigned long)(h + 0x18) = (u32)(unsigned long)arg0;
    s32 cnt = (n + 7) / 8;
    for (s32 i = 0; i < cnt; i++)
        arg0[i] = func_8023646C(D_8005E9FC);
    return (s32)(unsigned long)(arg0 + cnt);
}
''',
'func_802390CC': r'''typedef signed int s32; typedef unsigned int u32;
s32 func_80239408(void);
u32 func_802390CC(void) {
    u32 p = (u32)func_80239408();
    *(u32 *)(unsigned long)(p + 0x18) = 0;
    return p;
}
''',
'func_802391FC': r'''typedef unsigned int u32;
void func_80239454(void);
void func_802391FC(void *arg0) {
    u32 next = *(u32 *)((unsigned char *)arg0 + 0);
    u32 prev = *(u32 *)((unsigned char *)arg0 + 4);
    if (prev != 0) {
        if (next != 0) {
            *(u32 *)(unsigned long)prev = next;
            *(u32 *)(unsigned long)(next + 4) = prev;
        }
    }
    func_80239454();
}
''',
'func_80239174': r'''typedef signed int s32; typedef unsigned int u32; typedef unsigned char u8; typedef short s16;
unsigned int func_802390CC(void);
void *func_80239174(void **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 head = (u32)(unsigned long)arg0;
    u32 node = func_802390CC();
    if (node != 0) {
        u8 *n = (u8 *)(unsigned long)node;
        u32 oldnext = *(volatile u32 *)(unsigned long)head;
        *(u32 *)(n + 0) = oldnext;
        *(u32 *)(n + 4) = head;
        *(u32 *)(unsigned long)(oldnext + 4) = node;
        *(u32 *)(unsigned long)head = node;
        *(s16 *)(n + 0x14) = (s16)arg2;
        *(s32 *)(n + 8) = arg1;
        *(s32 *)(n + 0x10) = arg3;
        *(s16 *)(n + 0x16) = 0;
        *(s32 *)(n + 0x18) = arg4;
        return (void *)(unsigned long)node;
    }
    return 0;
}
''',
'func_80233CD8': r'''typedef signed int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Pos33;
extern u32 D_8005EA14;
extern Pos33 D_8005EA30;
void *func_80233CD8(s32 unused, s32 id) {
    u32 arr = D_8005EA14;
    u32 link = *(volatile u32 *)(unsigned long)arr;
    Pos33 *dest = &D_8005EA30;
    (void)unused;
    if (*(volatile u32 *)(unsigned long)link != 0) {
        do {
            u32 objp = *(volatile u32 *)(unsigned long)(link + 8);
            u32 idp = *(volatile u32 *)(unsigned long)(objp + 0x6C);
            if (*(volatile s32 *)(unsigned long)idp == id) {
                dest->x = *(s32 *)(unsigned long)(objp + 0x24);
                dest->y = *(s32 *)(unsigned long)(objp + 0x28);
                dest->z = *(s32 *)(unsigned long)(objp + 0x2C);
                return (void *)(unsigned long)objp;
            }
            link = *(volatile u32 *)(unsigned long)link;
        } while (*(volatile u32 *)(unsigned long)link != 0);
    }
    return 0;
}
''',
'func_80103AFC': r'''typedef unsigned char u8; typedef unsigned int u32; typedef int s32;
extern u32 D_8004AD78;
void memBlockAppend(void *, void *);
s32 func_80103AFC(s32 id) {
    u8 *base = (u8 *)&D_8004AD78;
    u32 head = *(u32 *)(base + 4);
    while (head != 0) {
        u8 *n = (u8 *)(unsigned long)head;
        if (*(s32 *)(n + 8) == id) {
            if (!(*(u8 *)(n + 0xC) & 4)) {
                u32 prev = *(u32 *)(n + 4);
                u32 next = *(u32 *)(n + 0);
                if (prev) *(u32 *)(unsigned long)prev = next;
                if (next) *(u32 *)((unsigned long)next + 4) = prev;
                *(u32 *)(n + 4) = 0;
                *(u32 *)n = 0;
                memBlockAppend(n, (void *)(unsigned long)*(u32 *)(base + 0));
                return 0;
            }
            return 0;
        }
        head = *(u32 *)n;
    }
    return -1;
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

def _skip_ws(t, i):
    while i < len(t) and t[i] in ' \t\r\n':
        i += 1
    return i

def _match_parens(t, i):
    # t[i] == '('; returns index just past matching ')'
    depth = 0
    n = len(t)
    while i < n:
        c = t[i]
        if c in '"\'':
            q = c; i += 1
            while i < n and t[i] != q:
                if t[i] == '\\': i += 1
                i += 1
        elif c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return n

def _match_bracket(t, i):
    depth = 0
    n = len(t)
    while i < n:
        if t[i] == '[':
            depth += 1
        elif t[i] == ']':
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return n

def _parse_operand(t, i):
    i = _skip_ws(t, i)
    if i >= len(t): return i
    if t[i] in '&*':
        j = _parse_operand(t, i + 1)
        return j if j > i + 1 else i
    if t[i] == '(':
        end = _match_parens(t, i)
    else:
        m = re.match(r'(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*', t[i:])
        if not m:
            m = re.match(r'[A-Za-z_]\w*', t[i:])
        if not m:
            return i
        end = i + m.end()
    # postfix chains: [..], (..), ->x, .x
    while True:
        j = _skip_ws(t, end)
        if j < len(t) and t[j] == '[':
            end = _match_bracket(t, j)
        elif j < len(t) and t[j] == '(':
            end = _match_parens(t, j)
        elif t[j:j+2] == '->' or (j < len(t) and t[j] == '.'):
            k = j + (2 if t[j:j+2] == '->' else 1)
            k = _skip_ws(t, k)
            mm = re.match(r'[A-Za-z_]\w*', t[k:])
            if mm:
                end = k + mm.end()
            else:
                break
        else:
            break
    return end

def _stmt_end(t, i):
    depth = 0
    n = len(t)
    while i < n:
        c = t[i]
        if c in '"\'':
            q = c; i += 1
            while i < n and t[i] != q:
                if t[i] == '\\': i += 1
                i += 1
        elif c in '([{':
            depth += 1
        elif c in ')]}':
            if depth == 0:
                return i
            depth -= 1
        elif depth == 0 and c in ';,':
            return i
        i += 1
    return n

def _wrap_parens(t, start, end):
    while start > 0 and t[start - 1] == '(':
        k = start - 2
        while k >= 0 and t[k] in ' \t\r\n': k -= 1
        if k >= 0 and (t[k].isalnum() or t[k] in '_)'):
            break  # function call / keyword paren, not a grouping paren
        j = _skip_ws(t, end)
        if j < len(t) and t[j] == ')':
            start -= 1
            end = j + 1
        else:
            break
    return start, end

def _prev_nonspace(t, i):
    j = i - 1
    while j >= 0 and t[j] in ' \t\r\n': j -= 1
    return t[j] if j >= 0 else ''

def _in_define_line(t, idx):
    ls = t.rfind('\n', 0, idx) + 1
    return t[ls:idx].lstrip().startswith('#define')

def _rewrite_store_or_load(t, start, end, operand, result_cast, base):
    # t[start:end] is the deref expression (possibly parenthesized), operand is address expr
    force_load = _prev_nonspace(t, start) == '*'
    if not force_load:
        before = t[max(0, start - 60):start]
        if re.search(r'\*\s*\(\s*[A-Za-z_][A-Za-z0-9_ ]*\s*\*+\s*\)\s*$', before):
            force_load = True
    j = _skip_ws(t, end)
    if not force_load and t[j:j+2] in ('++', '--'):
        op = '+' if t[j:j+2] == '++' else '-'
        new = (f'({{ u32 *_pc = (u32 *)({operand}); u32 _pv = *_pc; '
               f'*_pc = _pv {op} (u32)sizeof({base}); ({result_cast})(unsigned long)_pv; }})')
        return new, j + 2
    if not force_load and t[j] == '=' and not t[j:j+2] == '==':
        rhs_start = _skip_ws(t, j + 1)
        rhs_end = _stmt_end(t, rhs_start)
        rhs = t[rhs_start:rhs_end].strip()
        new = f'(*(u32 *)({operand}) = (u32)(unsigned long)({rhs}))'
        return new, rhs_end
    new = f'(({result_cast})(unsigned long)*(u32 *)({operand}))'
    return new, end

def _transform_n64_ptrs_pass(text: str):
    changed = False
    # 1) *(T **)(expr) loads/stores of N64 32-bit pointer slots
    out = []
    i = 0
    pat = re.compile(r'\*\(\s*([A-Za-z_][A-Za-z0-9_ ]*?)\s*\*\*\s*\)')
    while True:
        m = pat.search(text, i)
        if not m:
            out.append(text[i:]); break
        if _in_define_line(text, m.start()):
            out.append(text[i:m.end()]); i = m.end(); continue
        op_start = _skip_ws(text, m.end())
        op_end = _parse_operand(text, op_start)
        if op_end <= op_start:
            out.append(text[i:m.end()]); i = m.end(); continue
        operand = text[op_start:op_end]
        start, end = _wrap_parens(text, m.start(), op_end)
        out.append(text[i:start])
        base = m.group(1).strip()
        cast = base + ' *'
        new, nxt = _rewrite_store_or_load(text, start, end, operand, cast, base)
        out.append(new)
        i = nxt
        changed = True
    text = ''.join(out)
    # 2) M2C_FIELD(expr, T **, off) loads/stores
    out = []
    i = 0
    key = 'M2C_FIELD('
    while True:
        idx = text.find(key, i)
        if idx < 0:
            out.append(text[i:]); break
        end = _match_parens(text, idx + len(key) - 1)
        if _in_define_line(text, idx):
            out.append(text[i:end]); i = end; continue
        inner = text[idx + len(key) - 1 + 1:end - 1]
        # split top-level args
        args = []; depth = 0; last = 0
        for k, c in enumerate(inner):
            if c in '([': depth += 1
            elif c in ')]': depth -= 1
            elif c == ',' and depth == 0:
                args.append(inner[last:k].strip()); last = k + 1
        args.append(inner[last:].strip())
        is_obj_pp = (len(args) == 3 and re.match(r'^[A-Za-z_][A-Za-z0-9_ ]*\s*\*\*$', args[1]))
        is_fn_pp = (len(args) == 3 and re.search(r'\(\s*\*\*\s*\)', args[1]))
        if is_obj_pp or is_fn_pp:
            start, send = _wrap_parens(text, idx, end)
            out.append(text[i:start])
            ty = args[1].strip()
            if is_fn_pp:
                mm = re.match(r'^(.*?)\(\s*\*\*\s*\)(.*)$', ty)
                res_ty = (mm.group(1) + '(*)' + mm.group(2)).strip() if mm else 'void *'
                base = 'void'
            else:
                base = ty.rsplit('*', 2)[0].strip()
                res_ty = base + ' *'
            addr = f'(s8 *)({args[0]}) + ({args[2]})'
            new, nxt = _rewrite_store_or_load(text, start, send, addr, res_ty, base)
            out.append(new)
            i = nxt
            changed = True
        else:
            out.append(text[i:end])
            i = end
    return ''.join(out), changed

def transform_ptr_macros(text: str) -> str:
    # Find object-pointer macros like:
    #   #define PTR(base, offset) (*(void **)((u8 *)(base) + (offset)))
    # and rewrite call sites with 32-bit slot store/load semantics.
    def strip_outer(e):
        e = e.strip()
        if e.startswith('(') and e.endswith(')'):
            depth = 0
            for k, c in enumerate(e):
                if c == '(':
                    depth += 1
                elif c == ')':
                    depth -= 1
                    if depth == 0:
                        if k == len(e) - 1:
                            return e[1:-1].strip()
                        break
        return None
    macros = {}
    for line in text.splitlines():
        m = re.match(r'\s*#define\s+(\w+)\((\w+),\s*(\w+)\)\s+(.+)$', line)
        if not m:
            continue
        name, p1, p2, body = m.group(1), m.group(2), m.group(3), m.group(4).strip()
        if '**' not in body:
            continue
        b = strip_outer(body) or body
        mm = re.match(r'^\*\s*\(\s*([A-Za-z_][A-Za-z0-9_ ]*?)\s*\*\*\s*\)\s*(.+)$', b)
        if mm:
            ty = mm.group(1).strip()
            expr = mm.group(2).strip()
            so = strip_outer(expr)
            if so is not None:
                expr = so
            macros[name] = (p1, p2, ty, expr)
    for name, (p1, p2, ty, expr) in macros.items():
        out = []
        i = 0
        pat = re.compile(r'\b' + re.escape(name) + r'\s*\(')
        while True:
            m = pat.search(text, i)
            if not m:
                out.append(text[i:]); break
            if _in_define_line(text, m.start()):
                out.append(text[i:m.end()]); i = m.end(); continue
            call_start = m.start()
            po = m.end() - 1
            call_end = _match_parens(text, po)
            inner = text[po + 1:call_end - 1]
            args = []; depth = 0; last = 0
            for k, c in enumerate(inner):
                if c in '([': depth += 1
                elif c in ')]': depth -= 1
                elif c == ',' and depth == 0:
                    args.append(inner[last:k].strip()); last = k + 1
            args.append(inner[last:].strip())
            if len(args) != 2:
                out.append(text[i:call_end]); i = call_end; continue
            # Build address operand from macro body expression by substituting params
            operand = expr
            operand = re.sub(r'\b' + re.escape(p1) + r'\b', f'({args[0]})', operand)
            operand = re.sub(r'\b' + re.escape(p2) + r'\b', f'({args[1]})', operand)
            start, end = call_start, call_end
            out.append(text[i:start])
            new, nxt = _rewrite_store_or_load(text, start, end, operand, ty + ' *', ty)
            out.append(new)
            i = nxt
        text = ''.join(out)
    return text

def transform_n64_ptrs(text: str) -> str:
    text = transform_ptr_macros(text)
    for _ in range(6):
        text, changed = _transform_n64_ptrs_pass(text)
        if not changed:
            break
    return text

def transform_ptr_casts(text: str) -> str:
    # On x86-64, casting a negative s32 (e.g. an N64 KSEG0 address) to a
    # pointer sign-extends.  All real addresses in this port fit in 32 bits,
    # so make every pointer cast zero-extend its operand explicitly.
    pat = re.compile(r'\(\s*((?:[A-Za-z_][A-Za-z0-9_]*\s+)*[A-Za-z_][A-Za-z0-9_]*)\s*(\*+)\s*\)')
    out = []
    i = 0
    while True:
        m = pat.search(text, i)
        if not m:
            out.append(text[i:]); break
        end = m.end()
        j = end
        while j < len(text) and text[j] in ' \t\r\n': j += 1
        nxt = text[j] if j < len(text) else ''
        rest = text[j:j+40]
        if nxt in ',;){}\0' or rest.startswith('(unsigned long)(unsigned int)'):
            out.append(text[i:end]); i = end; continue
        # Skip casts inside preprocessor #include/#if lines etc? casts in #define are fine.
        base = m.group(1).strip()
        stars = m.group(2)
        if base in ('sizeof', 'return'):
            out.append(text[i:end]); i = end; continue
        out.append(text[i:m.start()])
        out.append(f'({base} {stars})(unsigned long)(unsigned int)')
        i = end
    return ''.join(out)

def transform_ptr_globals(text: str) -> str:
    # Normalize multi-declarator pointer externs: extern T *A, *B; -> separate lines
    norm_lines = []
    for line in text.splitlines(keepends=True):
        m = re.match(r'^(\s*)extern\s+([^;()]+);(\s*)$', line)
        if m and ',' in m.group(2):
            indent, body, tail = m.group(1), m.group(2), m.group(3)
            parts = [p.strip() for p in body.split(',')]
            fm = re.match(r'^((?:[A-Za-z_]\w*\s+)*[A-Za-z_]\w*)\s*(\*+)\s*([A-Za-z_]\w*)\s*$', parts[0])
            if fm:
                base, stars, first = fm.group(1).strip(), fm.group(2), fm.group(3)
                pieces = [f'extern {base} {stars}{first};']
                for part in parts[1:]:
                    sm = re.match(r'^(\*+)\s*([A-Za-z_]\w*)\s*$', part)
                    if sm:
                        pieces.append(f'extern {base} {sm.group(1)}{sm.group(2)};')
                    else:
                        nm = re.match(r'^([A-Za-z_]\w*)\s*$', part)
                        if nm:
                            pieces.append(f'extern {base} {nm.group(1)};')
                        else:
                            pieces = None; break
                if pieces is not None:
                    norm_lines.append('\n'.join(indent + p for p in pieces) + '\n')
                    continue
        norm_lines.append(line)
    text = ''.join(norm_lines)
    # Rewrite pointer-typed extern globals (`extern T *G;`) into 32-bit slots
    # accessed via casts, matching N64 storage when data lives at N64 addresses.
    decl_pat = re.compile(r'^\s*extern\s+((?:[A-Za-z_]\w*\s+)*[A-Za-z_]\w*)\s*(\*+)\s*([A-Za-z_]\w*)\s*;\s*$', re.M)
    fndecl_pat = re.compile(r'^\s*extern\s+((?:[A-Za-z_]\w*\s+)*[A-Za-z_]\w*)\s*\(\s*\*\s*([A-Za-z_]\w*)\s*\)\s*(\([^;]*\))\s*;\s*$', re.M)
    decls = {}
    fn_types = {}
    placeholders = {}
    def repl_decl(m):
        base, stars, name = m.group(1).strip(), m.group(2), m.group(3)
        if name in decls:
            return ''
        decls[name] = (base, stars)
        ph = f'/*PC_PTR_DECL_{len(decls)}*/'
        placeholders[ph] = name
        return ph
    def repl_fndecl(m):
        base, name, params = m.group(1).strip(), m.group(2), m.group(3)
        if name in decls:
            return ''
        decls[name] = (base, '*')
        fn_types[name] = f'{base} (*){params}'
        ph = f'/*PC_PTR_DECL_{len(decls)}*/'
        placeholders[ph] = name
        return ph
    text = fndecl_pat.sub(repl_fndecl, text)
    text = decl_pat.sub(repl_decl, text)
    if not decls:
        return text
    for name, (base, stars) in decls.items():
        post_rx = re.compile(r'\(\s*' + re.escape(name) + r'\s*\)\s*(\+\+|--)')
        def repl_post(pm):
            op = '+' if pm.group(1) == '++' else '-'
            return (f'({{ unsigned int *_pc = (unsigned int *)(&{name}); unsigned int _pv = *_pc; '
                    f'*_pc = _pv {op} (unsigned int)sizeof({base}); ({base} {stars})(unsigned long)_pv; }})')
        text = post_rx.sub(repl_post, text)
        pat = re.compile(r'\b' + re.escape(name) + r'\b')
        out = []
        i = 0
        while True:
            m = pat.search(text, i)
            if not m:
                out.append(text[i:]); break
            out.append(text[i:m.start()])
            j = _skip_ws(text, m.end())
            k = m.start() - 1
            while k >= 0 and text[k] in ' \t\r\n': k -= 1
            is_addr = False
            if k >= 0 and text[k] == '&':
                k2 = k - 1
                while k2 >= 0 and text[k2] in ' \t\r\n': k2 -= 1
                is_addr = not (k2 >= 0 and text[k2] == '&')
            if is_addr and not (text[j:j+2] == '->' or (j < len(text) and text[j] in '.[')):
                out.append(name)
                i = m.end(); continue
            force_read = (k >= 0 and text[k] in '*)')
            if not force_read and j < len(text) and text[j] == '=' and not text[j:j+2] == '==':
                rhs_start = _skip_ws(text, j + 1)
                rhs_end = _stmt_end(text, rhs_start)
                rhs = text[rhs_start:rhs_end].strip()
                out.append(f'(*(u32 *)(&{name}) = (u32)(unsigned long)({rhs}), (({base} {stars})(unsigned long)*(u32 *)(&{name})))')
                i = rhs_end; continue
            if text[j:j+2] in ('++', '--'):
                op = '+' if text[j:j+2] == '++' else '-'
                out.append(f'({{ unsigned int *_pc = (unsigned int *)(&{name}); unsigned int _pv = *_pc; '
                           f'*_pc = _pv {op} (unsigned int)sizeof({base}); ({base} {stars})(unsigned long)_pv; }})')
                i = j + 2; continue
            if name in fn_types:
                out.append(f'(({fn_types[name]})(unsigned long)*(u32 *)(&{name}))')
            else:
                out.append(f'(({base} {stars})(unsigned long)*(u32 *)(&{name}))')
            i = m.end()
        text = ''.join(out)
    for ph, name in placeholders.items():
        text = text.replace(ph, f'extern unsigned int {name};')
    return text

def transform_source(name: str, text: str) -> str:
    if name == 'func_801186D0':
        return '''/* PC host variadic sprintf (matches func_801186D0 sysv varargs). */
#include <stdarg.h>
#include <stdio.h>
int func_801186D0(char *dst, const char *fmt, ...) {
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vsprintf(dst, fmt, ap);
    va_end(ap);
    return n;
}
'''
    if name == 'func_80232E84':
        return r'''typedef signed int s32; typedef unsigned char u8; typedef signed short s16;
s32 func_8023646C(s32);
s16 func_8023648C(s32);
extern s32 D_8005E9FC;
void func_80232E84(u8 *arg0, s32 arg1) {
    s16 sum = 0;
    for (s32 i = 0; i < arg1; i++) {
        u8 b0 = (u8)func_8023646C(D_8005E9FC);
        u8 b2 = (u8)func_8023646C(D_8005E9FC);
        u8 flags = (u8)func_8023646C(D_8005E9FC);
        arg0[0] = b0;
        arg0[1] = (u8)((arg0[1] & 0x80) | ((flags >> 1) & 0x3F));
        arg0[2] = b2;
        *(s16 *)(arg0 + 6) = sum;
        sum = (s16)(sum + arg0[0]);
        *(s16 *)(arg0 + 8) = func_8023648C(D_8005E9FC);
        arg0 += 0x12;
    }
}
'''
    if name in ALLOCATOR_PORT:
        text = ALLOCATOR_PORT[name]
        text = transform_n64_ptrs(text)
        text = transform_ptr_casts(text)
        return transform_ptr_globals(text)
    text = re.sub(r'\bvoid\s*\*\s*queue\s*;', 'unsigned int queue;', text)
    if name == 'func_8029F170':
        text = text.replace('    ProjectNormal *normals;', '    u32 normals;')
        text = text.replace('    ProjectCollision *collision;', '    u32 collision;')
        text = text.replace('    ProjectHit *hit;', '    u32 hit;')
        text = text.replace('    ProjectLink *link;', '    u32 link;')
        text = text.replace('    ProjectFrame *frame;', '    u32 frame;')
        text = text.replace('normal = result->collision->normals + result->hit->normal;',
                            'normal = (ProjectNormal *)(unsigned long)((ProjectCollision *)(unsigned long)result->collision)->normals'
                            ' + ((ProjectHit *)(unsigned long)result->hit)->normal;')
        text = text.replace('if (result->link && (result->link->flags & 2)) {',
                            'if (result->link && (((ProjectLink *)(unsigned long)result->link)->flags & 2)) {')
        text = text.replace('func_80239974(work.rotation, result->link->frame->matrix, work.rotation);',
                            'func_80239974(work.rotation, ((ProjectFrame *)(unsigned long)((ProjectLink *)(unsigned long)result->link)->frame)->matrix, work.rotation);')
    if name == 'func_8010B5DC':
        text = text.replace('u8 *f8C; u8 *f90; } D_8006A510;', 'u32 f8C; u32 f90; } D_8006A510;')
        text = text.replace('D_8006A510.f90[2];', '((u8 *)(unsigned long)D_8006A510.f90)[2];')
    if name == 'func_802C3934':
        text = text.replace('    u8 *obj;', '    u32 obj;')
        text = text.replace('FLD(D_80075518.obj,', 'FLD((u8 *)(unsigned long)D_80075518.obj,')
    if name == 'func_802C30D8':
        text = text.replace('Sub_30D8 *data;', 'u32 data;')
        text = text.replace('D_80075518.data->unk410', '((Sub_30D8 *)(unsigned long)D_80075518.data)->unk410')
        text = text.replace('D_80075518.data->unk40C', '((Sub_30D8 *)(unsigned long)D_80075518.data)->unk40C')
        text = text.replace('Sub_30D8 *unk30;', 'u32 unk30;')
        text = text.replace('D_80075518.unk30->', '((Sub_30D8 *)(unsigned long)D_80075518.unk30)->')
    if name == 'func_802C3274':
        text = text.replace('State802C3274 *entries;', 'u32 entries;')
        text = text.replace('D_80075518.entries->unk410', '((State802C3274 *)(unsigned long)D_80075518.entries)->unk410')
        text = text.replace('D_80075518.entries->unk40C', '((State802C3274 *)(unsigned long)D_80075518.entries)->unk40C')
        text = text.replace('    State802C3274 *state;', '    u32 state;')
        text = text.replace('D_80075518.state->', '((State802C3274 *)(unsigned long)D_80075518.state)->')
    if name == 'func_802401D0':
        text = text.replace('typedef struct { u8 pad_00[0x64]; T_401D0 *unk_64; u8 pad_68[4]; s32 unk_6C; } R_401D0;',
                            'typedef struct { u8 pad_00[0x64]; u32 unk_64; u8 pad_68[4]; s32 unk_6C; } R_401D0;')
    if name == 'func_802244AC':
        text = text.replace('typedef struct {\n    char pad0[0x64];\n    Rec *m64;\n} Obj;',
                            'typedef struct {\n    char pad0[0x64];\n    u32 m64;\n} Obj;')
        text = text.replace('Rec *r = arg0->m64;', 'Rec *r = (Rec *)(unsigned long)arg0->m64;')
        text = text.replace('Rec *modelRecord = modelObject->m64;', 'Rec *modelRecord = (Rec *)(unsigned long)modelObject->m64;')
        text = text.replace('func_802249B0(r, 0, arg0->m64->m32, arg1 & 0xFF);',
                            'func_802249B0(r, 0, ((Rec *)(unsigned long)arg0->m64)->m32, arg1 & 0xFF);')
        text = text.replace('func_802249B0(modelRecord, 0, modelObject->m64->m32, drawMode & 0xFF);',
                            'func_802249B0(modelRecord, 0, ((Rec *)(unsigned long)modelObject->m64)->m32, drawMode & 0xFF);')
    if name == 'func_8026CB74':
        text = text.replace('''typedef struct {
    u8 pad0[0x18];
    ModelPos *pos;
    u8 pad1C[4];
    ModelVert *verts;
    ModelUv *uvs;
    ModelColor *colors;
    u8 pad2C[0xA];
    u16 count;
} Model;''', '''typedef struct {
    u8 pad0[0x18];
    u32 pos;
    u8 pad1C[4];
    u32 verts;
    u32 uvs;
    u32 colors;
    u8 pad2C[0xA];
    u16 count;
} Model;''')
        text = text.replace('typedef struct { u8 pad0[0x64]; Model *model; } ModelObj;',
                            'typedef struct { u8 pad0[0x64]; u32 model; } ModelObj;')
        text = text.replace('Model *model = obj->model;', 'Model *model = (Model *)(unsigned long)obj->model;')
        text = text.replace('ModelVert *v = model->verts;', 'ModelVert *v = (ModelVert *)(unsigned long)model->verts;')
        text = text.replace('ModelPos *pos = model->pos;', 'ModelPos *pos = (ModelPos *)(unsigned long)model->pos;')
        text = text.replace('ModelUv *uvs = model->uvs;', 'ModelUv *uvs = (ModelUv *)(unsigned long)model->uvs;')
        text = text.replace('ModelColor *colors = model->colors;', 'ModelColor *colors = (ModelColor *)(unsigned long)model->colors;')
    if name == 'func_8026CF68':
        text = text.replace('''typedef struct {
    u8 pad0[0x18];
    Pos_CF68 *pos;
    u8 pad1C[4];
    Idx_CF68 *idx;
    Uv_CF68 *uv;
    Col_CF68 *col;
    u8 pad2C[0xA];
    u16 count;
} Mesh_CF68;''', '''typedef struct {
    u8 pad0[0x18];
    u32 pos;
    u8 pad1C[4];
    u32 idx;
    u32 uv;
    u32 col;
    u8 pad2C[0xA];
    u16 count;
} Mesh_CF68;''')
        text = text.replace('typedef struct { u8 pad0[0x64]; Mesh_CF68 *mesh; } Obj_CF68;',
                            'typedef struct { u8 pad0[0x64]; u32 mesh; } Obj_CF68;')
        text = text.replace('Mesh_CF68 *mesh = obj->mesh;', 'Mesh_CF68 *mesh = (Mesh_CF68 *)(unsigned long)obj->mesh;')
        text = text.replace('Idx_CF68 *idx = mesh->idx;', 'Idx_CF68 *idx = (Idx_CF68 *)(unsigned long)mesh->idx;')
        text = text.replace('Col_CF68 *col = mesh->col;', 'Col_CF68 *col = (Col_CF68 *)(unsigned long)mesh->col;')
        text = text.replace('Uv_CF68 *uv = mesh->uv;', 'Uv_CF68 *uv = (Uv_CF68 *)(unsigned long)mesh->uv;')
        text = text.replace('pos = mesh->pos;', 'pos = (Pos_CF68 *)(unsigned long)mesh->pos;')
    if name == 'func_8026F6BC':
        text = text.replace('typedef struct { u8 pad0[0x64]; void *unk64; u8 pad68[0x18]; s32 unk80; } Obj;',
                            'typedef struct { u8 pad0[0x64]; u32 unk64; u8 pad68[0x18]; s32 unk80; } Obj;')
        text = text.replace('typedef struct { u8 pad0[0x64]; void *shape; u8 pad68[0x18]; s32 unk80; } Obj;',
                            'typedef struct { u8 pad0[0x64]; u32 shape; u8 pad68[0x18]; s32 unk80; } Obj;')
        text = text.replace('Sub *motionData;', 'u32 motionData;')
        text = text.replace('D_8006A4FC->shape = func_8023A1D0(D_212078[weaponIndex].file, D_212078[weaponIndex].anim);',
                            'D_8006A4FC->shape = (u32)(unsigned long)func_8023A1D0(D_212078[weaponIndex].file, D_212078[weaponIndex].anim);')
        text = text.replace('Sub *motionData = D_8007AFF8->motionData;', 'Sub *motionData = (Sub *)(unsigned long)D_8007AFF8->motionData;')
        text = text.replace('func_8023CD3C(motionData->indexSource, D_8006A4FC->shape);', 'func_8023CD3C(motionData->indexSource, (void *)(unsigned long)D_8006A4FC->shape);')
        text = text.replace('typedef struct { u8 pad0[0x10C]; Sub *unk10C; } Actor;',
                            'typedef struct { u8 pad0[0x10C]; u32 unk10C; } Actor;')
        text = text.replace('D_8006A4FC->unk64 = func_8023A1D0(D_212078[arg0].file, D_212078[arg0].anim);',
                            'D_8006A4FC->unk64 = (u32)(unsigned long)func_8023A1D0(D_212078[arg0].file, D_212078[arg0].anim);')
        text = text.replace('{ Sub *s = D_8007AFF8->unk10C;',
                            '{ Sub *s = (Sub *)(unsigned long)D_8007AFF8->unk10C;')
        text = text.replace('func_8023CD3C(s->unk48, D_8006A4FC->unk64);',
                            'func_8023CD3C(s->unk48, (void *)(unsigned long)D_8006A4FC->unk64);')
    if name == 'func_8023CEE0':
        text = '#include <stdio.h>\n' + text
        text = text.replace(
            '        var_s5 = ((__repair_record_arg1 *) arg1)->field_40 + (temp_v0 << 6);',
            '        var_s5 = ((__repair_record_arg1 *) arg1)->field_40 + (temp_v0 << 6);\n'
            '        if ((unsigned int)temp_v0 > 0x1000u || (unsigned int)var_s5 > 0x00FFFFFFu) {\n'
            '            fprintf(stderr, "[CEE0] temp_v0=%08x var_s5=%08x field_40=%08x list=%p\\n",\n'
            '                    (unsigned int)temp_v0, (unsigned int)var_s5,\n'
            '                    (unsigned int)(((__repair_record_arg1 *) arg1)->field_40), var_s2);\n'
            '            if ((unsigned long)var_s2 > 0x1000UL && (unsigned long)var_s2 < 0x80000000UL) {\n'
            '                unsigned int *pc_C = (unsigned int *)(unsigned long)(unsigned int)(unsigned long)var_s2;\n'
            '                fprintf(stderr, "[CEE0ctx] -2:%08x -1:%08x [0]:%08x 1:%08x 2:%08x 3:%08x 4:%08x 5:%08x\\n",\n'
            '                        pc_C[-2], pc_C[-1], pc_C[0], pc_C[1], pc_C[2], pc_C[3], pc_C[4], pc_C[5]);\n'
            '            }\n'
            '        }')
    if name == 'func_8023B8B8':
        text = '#include <stdio.h>\n' + text
        text = text.replace('    func_80104EC4(PTR(skin, 8), 12, U16(skin, 0), stream);',
            '    func_80104EC4(PTR(skin, 8), 12, U16(skin, 0), stream);\n    { u8 *pp = (u8 *)PTR(skin, 8); u32 pn = (u32)U16(skin, 0) * 12; for (u32 pk = 0; pk + 1 < pn; pk += 2) { u8 pt = pp[pk]; pp[pk] = pp[pk+1]; pp[pk+1] = pt; } }')
        text = text.replace('    func_80104EC4(PTR(skin, 0x10), 2, U16(skin, 4), stream);',
            '    func_80104EC4(PTR(skin, 0x10), 2, U16(skin, 4), stream);')
        text = text.replace('    func_80104EC4(triples, 6, cnt, stream);',
            '    func_80104EC4(triples, 6, cnt, stream);\n    { u8 *pp = (u8 *)triples; u32 pn = (u32)cnt * 6; for (u32 pk = 0; pk + 1 < pn; pk += 2) { u8 pt = pp[pk]; pp[pk] = pp[pk+1]; pp[pk+1] = pt; } }')
        text = text.replace('*modelOut = NULL;', '*(u32 *)(unsigned long)modelOut = 0;')
        text = text.replace('buffer = *modelOut;', 'buffer = (u8 *)(unsigned long)*(u32 *)(unsigned long)modelOut;')
        text = text.replace('aux = *modelOut;', 'aux = (u8 *)(unsigned long)*(u32 *)(unsigned long)modelOut;')
        text = text.replace('*modelOut = model;', '*(u32 *)(unsigned long)modelOut = (u32)(unsigned long)model;')
        text = text.replace('*auxOut = NULL;', '*(u32 *)(unsigned long)auxOut = 0;')
        text = text.replace('aux = *auxOut;', 'aux = (u8 *)(unsigned long)*(u32 *)(unsigned long)auxOut;')
        text = text.replace('*auxOut = skin;', '*(u32 *)(unsigned long)auxOut = (u32)(unsigned long)skin;')
    if name == 'func_8022F17C':
        text = text.replace('typedef struct { u8 pad[0x28]; u8 *rows; u8 pad2[0xE]; u16 count; } Obj8022F17C;',
                            'typedef struct { u8 pad[0x28]; u32 rows; u8 pad2[0xE]; u16 count; } Obj8022F17C;')
        text = text.replace('typedef struct { u8 pad[0x64]; Obj8022F17C *obj; u8 pad2[0x18]; s32 buf; } S80075568;',
                            'typedef struct { u8 pad[0x64]; u32 obj; u8 pad2[0x18]; s32 buf; } S80075568;')
        text = text.replace('D_80075568.obj->count', '((Obj8022F17C *)(unsigned long)D_80075568.obj)->count')
        text = text.replace('D_80075568.obj->rows', '((Obj8022F17C *)(unsigned long)D_80075568.obj)->rows')
        text = text.replace('func_802BFBB0(D_80075568.obj, 0.5f);', 'func_802BFBB0((void *)(unsigned long)D_80075568.obj, 0.5f);')
    if name == 'func_80223F4C':
        text = text.replace('  u8 *verts;', '  u32 verts;')
        text = text.replace('typedef struct { char pad0[0x64]; LRec *rec; } LObj;',
                            'typedef struct { char pad0[0x64]; u32 rec; } LObj;')
        text = text.replace('LRec *rec = obj->rec;',
                            'LRec *rec = (LRec *)(unsigned long)obj->rec;')
        text = text.replace('verts = rec->verts;',
                            'verts = (u8 *)(unsigned long)rec->verts;')
        text = text.replace('vertCursor = rec->verts;',
                            'vertCursor = (u8 *)(unsigned long)rec->verts;')
    if name == 'func_80224240':
        text = text.replace('    u8 pad0[0x14];\n    Vtx224 *verts;',
                            '    u8 pad0[0x14];\n    u32 verts;')
        text = text.replace('typedef struct { u8 pad0[0x64]; Rec224 *rec; } Obj224;',
                            'typedef struct { u8 pad0[0x64]; u32 rec; } Obj224;')
        text = text.replace('Rec224 *rec = arg0->rec;',
                            'Rec224 *rec = (Rec224 *)(unsigned long)arg0->rec;')
        text = text.replace('verts = rec->verts;',
                            'verts = (Vtx224 *)(unsigned long)rec->verts;')
    if name == 'func_80224820':
        text = text.replace('    V3s *verts;', '    u32 verts;')
        text = text.replace('V3s *v = &model->verts[start];',
                            'V3s *v = (V3s *)(unsigned long)model->verts + start;')
    if name == 'func_802249B0':
        text = text.replace('typedef struct { u8 pad0[0x18]; SVtx *verts; } XModel;',
                            'typedef struct { u8 pad0[0x18]; u32 verts; } XModel;')
        text = text.replace('SVtx *v = &model->verts[first];',
                            'SVtx *v = (SVtx *)(unsigned long)model->verts + first;')
    if name == 'func_8026A828':
        text = text.replace('s32 **func_80261408(void);', 's32 *func_80261408(void);')
        text = text.replace('func_80239398(func_80261408()[D_8005EA0C], obj, type, D_25B6C0, 2)',
                            'func_80239398((s32 *)(unsigned long)(unsigned int)func_80261408()[D_8005EA0C], obj, type, D_25B6C0, 2)')
        text = text.replace('  u16 *ids;\n  u8 pad04[8];', '  u32 ids;\n  u8 pad04[8];')
        text = text.replace('*D_200468[resource].ids', '*(u16 *)(unsigned long)D_200468[resource].ids')
        text = text.replace('  SpawnObject *owner;\n  const SpawnDefinition *definition;',
                            '  u32 owner;\n  u32 definition;')
        text = text.replace('  SpawnModel *model;', '  u32 model;')
        text = text.replace('  SpawnNode *node;', '  u32 node;')
        text = text.replace('obj->model->flags', '((SpawnModel *)(unsigned long)obj->model)->flags')
        text = text.replace('object->model->flags', '((SpawnModel *)(unsigned long)object->model)->flags')
        text = text.replace('func_80231380(obj->model, (u8 *)obj->model + 0xC);',
                            'func_80231380((void *)(unsigned long)obj->model, (u8 *)(unsigned long)obj->model + 0xC);')
        text = text.replace('func_80231380(object->model, (u8 *)object->model + 0xC);',
                            'func_80231380((void *)(unsigned long)object->model, (u8 *)(unsigned long)object->model + 0xC);')
        text = text.replace('obj->node->definition = &D_203A10[type];',
                            '((SpawnNode *)(unsigned long)obj->node)->definition = (u32)(unsigned long)&D_203A10[type];')
        text = text.replace('object->node->definition = &D_203A10[actorType];',
                            '((SpawnNode *)(unsigned long)object->node)->definition = (u32)(unsigned long)&D_203A10[actorType];')
        text = text.replace('func_80230D88(D_80075B40[slot], &obj->node->owner->model);',
                            'func_80230D88(D_80075B40[slot], (void *)(unsigned long)&((SpawnObject *)(unsigned long)((SpawnNode *)(unsigned long)obj->node)->owner)->model);')
        text = text.replace('&object->node->owner->model', '(void *)(unsigned long)&((SpawnObject *)(unsigned long)((SpawnNode *)(unsigned long)object->node)->owner)->model');
    if name == 'func_80230D88':
        text = text.replace('void func_80230D88(s16 arg0) {', 'void func_80230D88(s16 arg0, void *arg1) {')
        text = text.replace('func_80230D28((arg0 * 0x28) + D_800598A0);',
                            'func_80230D28((arg0 * 0x28) + D_800598A0, (s32)(unsigned long)arg1);')
    if name == 'func_802308A4':
        text = text.replace('    s32 *data;', '    u32 data;')
        text = text.replace('*arg1 = *entry->data;', '*arg1 = *(s32 *)(unsigned long)entry->data;')
        text = text.replace('*modelSlot = *entry->data;', '*modelSlot = *(s32 *)(unsigned long)entry->data;')
    if name == 'func_80296738':
        text = text.replace('s32 func_80230834(s16);', 's32 func_80230834(s16, void *);')
        text = text.replace('func_80230834(entry->assetId);', 'func_80230834(entry->assetId, entry);')
        text = text.replace('func_80230834(e->h10);', 'func_80230834(e->h10, e);')
    if name == 'func_8026B618':
        text = text.replace('extern E200E6C *D_200E6C[];', 'extern u32 D_200E6C[];')
        text = text.replace('e = &D_200E6C[D_8007DB78.unk30[arg0]][func_8026B72C(arg0)];',
                            'e = (E200E6C *)(unsigned long)D_200E6C[D_8007DB78.unk30[arg0]] + func_8026B72C(arg0);')
        text = text.replace('effectDef = &D_200E6C[D_8007DB78.unk30[channel]][func_8026B72C(channel)];',
                            'effectDef = (E200E6C *)(unsigned long)D_200E6C[D_8007DB78.unk30[channel]] + func_8026B72C(channel);')
    if name == 'func_8027F9B0':
        text = text.replace('m2c_initial_frame.offsetY.value', 'm2c_initial_frame.view_sp4C.value')
        text = text.replace('m2c_initial_frame.offsetZ.value', 'm2c_initial_frame.view_sp50.value')
    if name == 'func_8026AF1C':
        text = text.replace('extern E200E6C *D_200E6C[];', 'extern u32 D_200E6C[];')
        text = text.replace('e = &D_200E6C[v][D_8007DB78.unk48[arg0]];',
                            'e = (E200E6C *)(unsigned long)D_200E6C[v] + D_8007DB78.unk48[arg0];')
        text = text.replace('effect = &D_200E6C[v][D_8007DB78.unk48[channel]];',
                            'effect = (E200E6C *)(unsigned long)D_200E6C[v] + D_8007DB78.unk48[channel];')
    if name == 'func_8026B17C':
        text = text.replace('typedef struct { u8 count; Part *parts; } Entry;',
                            'typedef struct { u8 count; u8 pad1[3]; u32 parts; } Entry;')
        text = text.replace('typedef struct { s32 unk0; Entry *entries; u8 pad8[0x30]; } Set;',
                            'typedef struct { s32 unk0; u32 entries; u8 pad8[0x30]; } Set;')
        text = text.replace('typedef struct { u8 pad0[0x28]; u8 *color; u8 pad2C[0xE]; u16 count; u16 flags; } Model;',
                            'typedef struct { u8 pad0[0x28]; u32 color; u8 pad2C[0xE]; u16 count; u16 flags; } Model;')
        text = text.replace('    Model *model;\n', '    u32 model;\n')
        text = text.replace('typedef struct { u8 pad0[8]; Obj *obj; u8 padC[8]; s16 slot; } Arg;',
                            'typedef struct { u8 pad0[8]; u32 obj; u8 padC[8]; s16 slot; } Arg;')
        text = text.replace('extern Set *D_200E6C[];', 'extern u32 D_200E6C[];')
        text = text.replace('set = &D_200E6C[D_8007DB78.set[slot]][func_8026B72C(slot)];',
                            'set = (Set *)(unsigned long)D_200E6C[D_8007DB78.set[slot]] + func_8026B72C(slot);')
        text = text.replace('entry = &set->entries[(u32) D_8007DB78.entry[slot]];',
                            'entry = (Entry *)(unsigned long)set->entries + (u32)D_8007DB78.entry[slot];')
        text = text.replace('part = &entry->parts[i];',
                            'part = (Part *)(unsigned long)entry->parts + i;')
        text = text.replace('obj = arg0->obj;', 'obj = (Obj *)(unsigned long)arg0->obj;')
        text = text.replace('obj->model = func_802968C0(part->id, part->frame);',
                            'obj->model = (u32)(unsigned long)func_802968C0(part->id, part->frame);')
        text = text.replace('obj->model == NULL', 'obj->model == 0')
        text = text.replace('obj->model->flags', '((Model *)(unsigned long)obj->model)->flags')
        text = text.replace('func_8025DD44(obj->model);',
                            'func_8025DD44((void *)(unsigned long)obj->model);')
        text = text.replace('Model *model = obj->model;',
                            'Model *model = (Model *)(unsigned long)obj->model;')
        text = text.replace('color = model->color;',
                            'color = (u8 *)(unsigned long)model->color;')
    if name == 'func_802470A0':
        text = text.replace('typedef struct { u8 pad0[0x18]; V3 rot; V3 pos; u8 pad30[0x34]; Model *model; } Ent;',
                            'typedef struct { u8 pad0[0x18]; V3 rot; V3 pos; u8 pad30[0x34]; u32 model; } Ent;')
        text = text.replace('typedef struct { u8 pad0[8]; Ent *ent; u8 padC[4]; void *func; s16 id; } Obj;',
                            'typedef struct { u8 pad0[8]; u32 ent; u8 padC[4]; u32 func; s16 id; } Obj;')
        text = text.replace('typedef struct { Obj *obj; s32 id; s32 unk8; s32 unkC; } Rec;',
                            'typedef struct { u32 obj; s32 id; s32 unk8; s32 unkC; } Rec;')
        text = text.replace('D_8002DBD0[arg1].obj = func_8026A828(',
                            'D_8002DBD0[arg1].obj = (u32)(unsigned long)func_8026A828(')
        text = text.replace('D_8002DBD0[slot].obj = func_8026A828(',
                            'D_8002DBD0[slot].obj = (u32)(unsigned long)func_8026A828(')
        text = text.replace('func_802393D4(D_8002DBD0[arg1].obj,',
                            'func_802393D4((void *)(unsigned long)D_8002DBD0[arg1].obj,')
        text = text.replace('func_802393D4(D_8002DBD0[slot].obj,',
                            'func_802393D4((void *)(unsigned long)D_8002DBD0[slot].obj,')
        text = text.replace('D_8002DBD0[arg1].obj->func = D_002473F0;',
                            '((Obj *)(unsigned long)D_8002DBD0[arg1].obj)->func = (u32)(unsigned long)D_002473F0;')
        text = text.replace('D_8002DBD0[slot].obj->func = D_002473F0;',
                            '((Obj *)(unsigned long)D_8002DBD0[slot].obj)->func = (u32)(unsigned long)D_002473F0;')
        text = text.replace('entity->model->flags', '((Model *)(unsigned long)entity->model)->flags');
        text = text.replace('entity = D_8002DBD0[slot].obj->ent;',
                            'entity = (Ent *)(unsigned long)((Obj *)(unsigned long)D_8002DBD0[slot].obj)->ent;')
        text = text.replace('D_8002DBD0[arg1].obj->id = arg1;',
                            '((Obj *)(unsigned long)D_8002DBD0[arg1].obj)->id = arg1;')
        text = text.replace('D_8002DBD0[slot].obj->id = slot;',
                            '((Obj *)(unsigned long)D_8002DBD0[slot].obj)->id = slot;')
        text = text.replace('ent = D_8002DBD0[arg1].obj->ent;',
                            'ent = (Ent *)(unsigned long)((Obj *)(unsigned long)D_8002DBD0[arg1].obj)->ent;')
        text = text.replace('ent->model->flags', '((Model *)(unsigned long)ent->model)->flags')
    if name == 'func_802C4700':
        text = text.replace('typedef struct { s16 motionIndex0;', 'typedef struct { char pad00[4]; u16 flags; char pad06[0x32]; } Tab518_4700;\ntypedef struct { s16 motionIndex0;')
        text = text.replace('struct { char pad00[4]; u16 flags; char pad06[0x32]; } *motionTable;', 'u32 motionTable;')
        text = text.replace('D_80075518.motionTable[', '((Tab518_4700 *)(unsigned long)D_80075518.motionTable)[')
        text = text.replace('typedef struct { s16 pad0; s16 pad2; char pad[0x2C]; struct { char p[4]; u16 flags; char q[0x32]; } *tab; } S518;',
                            'typedef struct { char p[4]; u16 flags; char q[0x32]; } Tab518;\ntypedef struct { s16 pad0; s16 pad2; char pad[0x2C]; u32 tab; } S518;')
        text = text.replace('D_80075518.tab[', '((Tab518 *)(unsigned long)D_80075518.tab)[')
    if name == 'func_802C24F0':
        text = text.replace('#define AIM_RANGE_OBJ(x) (*(O802C24F0 **)(x))', '#define AIM_RANGE_OBJ(x) ((O802C24F0 *)(unsigned long)*(u32 *)(unsigned long)(x))')
        text = text.replace('if (D_209890[D_80074BB0].aimRangeOverride == 0) { extern O802C24F0 *D_2177F4; return D_2177F4->rangePerUnit * D_2177F4->rangeScale; }',
            'if (D_209890[D_80074BB0].aimRangeOverride == 0) { extern unsigned int D_2177F4; return ((O802C24F0 *)(unsigned long)D_2177F4)->rangePerUnit * ((O802C24F0 *)(unsigned long)D_2177F4)->rangeScale; }')
        text = text.replace('#define OBJ(x) (*(O802C24F0 **)(x))',
                            '#define OBJ(x) ((O802C24F0 *)(unsigned long)(*(u32 *)(unsigned long)(x)))')
        text = text.replace('if (D_00209890[D_80074BB0].flag == 0) { extern O802C24F0 *D_002177F4; return D_002177F4->b * D_002177F4->a; }',
                            'if ((s16)((*(u8 *)((u8 *)D_00209890 + D_80074BB0 * 0x34 + 8) << 8) | *(u8 *)((u8 *)D_00209890 + D_80074BB0 * 0x34 + 9)) == 0) { extern u32 D_002177F4; return ((O802C24F0 *)(unsigned long)D_002177F4)->b * ((O802C24F0 *)(unsigned long)D_002177F4)->a; }')
    if name == 'func_80263DFC':
        text = text.replace('AnimEntry *entries; } AnimObj;', 'u32 entries; } AnimObj;')
        text = text.replace('D_80075518.entries[D_80075518.cur].flags',
                            '((AnimEntry *)(unsigned long)D_80075518.entries)[D_80075518.cur].flags')
    if name in ('func_80266C04', 'func_80266D74'):
        text = '#define PC_TBL_DEREF(T, I) (*(s32 *)(unsigned long)((unsigned int *)(unsigned long)(T))[(I)])\n' + text
        text = text.replace('extern s32 **D_80030C58;', 'extern unsigned int D_80030C58;')
        text = text.replace('extern s32 **D_80030C5C;', 'extern unsigned int D_80030C5C;')
        text = text.replace('*D_80030C5C[D_8002D2B4]', 'PC_TBL_DEREF(D_80030C5C, D_8002D2B4)')
        text = text.replace('*D_80030C5C[D_80074CF8[i]]', 'PC_TBL_DEREF(D_80030C5C, D_80074CF8[i])')
        text = text.replace('*D_80030C58[D_8002D2B4]', 'PC_TBL_DEREF(D_80030C58, D_8002D2B4)')
        text = text.replace('*D_80030C58[D_80074CF8[i]]', 'PC_TBL_DEREF(D_80030C58, D_80074CF8[i])')
    if name == 'func_802C296C':
        text = text.replace('Item296C *items;', 'u32 items;')
        text = text.replace('Obj296C *unk88;', 'u32 unk88;')
        text = text.replace('typedef struct { Ent296C *a; Ent296C *b; Ent296C *cur; } Sel296C;',
                            'typedef struct { u32 a; u32 b; u32 cur; } Sel296C;')
        text = text.replace('g->items[', '((Item296C *)(unsigned long)g->items)[')
        text = text.replace('cameraMotion->items[', '((Item296C *)(unsigned long)cameraMotion->items)[')
        text = text.replace('D_80075518.items[', '((Item296C *)(unsigned long)D_80075518.items)[')
        text = text.replace('D_8007BDE8.a != NULL', 'D_8007BDE8.a != 0')
        text = text.replace('D_8007BDE8.b != NULL', 'D_8007BDE8.b != 0')
        text = text.replace('ent = ((volatile Sel296C *)&D_8007BDE8)->cur;',
                            'ent = (Ent296C *)(unsigned long)((volatile Sel296C *)&D_8007BDE8)->cur;')
        text = text.replace('previousTarget = ((volatile Sel296C *)&D_8007BDE8)->cur;',
                            'previousTarget = (Ent296C *)(unsigned long)((volatile Sel296C *)&D_8007BDE8)->cur;')
        text = text.replace('D_8007BDE8.cur = NULL;', 'D_8007BDE8.cur = 0;')
    if name == 'func_802D9924':
        text = text.replace('    MenuItem *next;\n    MenuItem *previous;',
                            '    u32 next;\n    u32 previous;')
        text = text.replace('typedef struct { s32 pad[2]; MenuItem *selected; } MenuList;',
                            'typedef struct { s32 pad[2]; u32 selected; } MenuList;')
        text = text.replace('typedef struct { u8 pad00[0x28]; MenuList *menu; u8 pad2C[0xA]; u16 flags; } MenuOwner;',
                            'typedef struct { u8 pad00[0x28]; u32 menu; u8 pad2C[0xA]; u16 flags; } MenuOwner;')
        text = text.replace('owner->menu == NULL', 'owner->menu == 0')
        text = text.replace('func_80229AAC(owner->menu)', 'func_80229AAC((MenuList *)(unsigned long)owner->menu)')
        text = text.replace('func_80229AD8(owner->menu,', 'func_80229AD8((MenuList *)(unsigned long)owner->menu,')
        text = text.replace('owner->menu->selected->next',
                            '((MenuItem *)(unsigned long)((MenuList *)(unsigned long)owner->menu)->selected)->next')
        text = text.replace('owner->menu->selected->previous',
                            '((MenuItem *)(unsigned long)((MenuList *)(unsigned long)owner->menu)->selected)->previous')
        text = text.replace('owner->menu->selected', '((MenuList *)(unsigned long)owner->menu)->selected')
        text = text.replace('item = item->next;', 'item = (MenuItem *)(unsigned long)item->next;')
    if name == 'func_802C1DA0':
        text = text.replace('    Ent *entries;\n', '    u32 entries;\n')
        text = text.replace('D_80075518.entries[D_80075518.firstEntry]', '((Ent *)(unsigned long)D_80075518.entries)[D_80075518.firstEntry]')
        text = text.replace('D_80075518.entries[D_80075518.secondEntry]', '((Ent *)(unsigned long)D_80075518.entries)[D_80075518.secondEntry]')
        text = text.replace('    Ent *ents;\n', '    u32 ents;\n')
        text = text.replace('D_80075518.ents[', '((Ent *)(unsigned long)D_80075518.ents)[')
    if name == 'func_802C6C1C':
        text = text.replace('typedef struct { s32 unk0; s16 state; u8 pad6[0x3E]; Parts *parts; } Actor;',
                            'typedef struct { s32 unk0; s16 state; u8 pad6[0x3E]; u32 parts; } Actor;')
        text = text.replace('D_80075518.parts->',
                            '((Parts *)(unsigned long)D_80075518.parts)->')
    if name == 'func_802C3274':
        text = text.replace('State802C3274 *state;', 'u32 state;')
        text = text.replace('D_80075518.state->unk410',
                            '((State802C3274 *)(unsigned long)D_80075518.state)->unk410')
        text = text.replace('D_80075518.state->unk40C',
                            '((State802C3274 *)(unsigned long)D_80075518.state)->unk40C')
        text = text.replace('    Plane802C3274 *planes;\n} Model802C3274;', '    u32 planes;\n} Model802C3274;')
        text = text.replace('    Model802C3274 *model;\n    Object802C3274 *object;\n    Face802C3274 *face;\n} Hit802C3274;',
                            '    u32 model;\n    u32 object;\n    u32 face;\n} Hit802C3274;')
        text = text.replace('D_80044EB0.hits[i].model == (Model802C3274 *)-1',
                            'D_80044EB0.hits[i].model == 0xFFFFFFFFu')
        text = text.replace('face = D_80044EB0.hits[i].face;',
                            'face = (Face802C3274 *)(unsigned long)D_80044EB0.hits[i].face;')
        text = text.replace('D_80044EB0.hits[i].object != NULL', 'D_80044EB0.hits[i].object != 0')
        text = text.replace('D_80044EB0.hits[i].object->unk88',
                            '((Object802C3274 *)(unsigned long)D_80044EB0.hits[i].object)->unk88')
        text = text.replace('D_80061A10 = D_80044EB0.hits[i].model;',
                            'D_80061A10 = (Model802C3274 *)(unsigned long)D_80044EB0.hits[i].model;')
        text = text.replace('plane = &D_80061A10->planes[face->plane];',
                            'plane = &((Plane802C3274 *)(unsigned long)D_80061A10->planes)[face->plane];')
        text = text.replace('if (D_80061A10->planes != NULL)', 'if (D_80061A10->planes != 0)')
        text = text.replace('&D_80044EB0.hits[i].object->mtx',
                            '&((Object802C3274 *)(unsigned long)D_80044EB0.hits[i].object)->mtx')
    if name == 'func_80234F44':
        text = text.replace('Face4F44 *faces;', 'u32 faces;')
        text = text.replace('Plane4F44 *planes;', 'u32 planes;')
        text = text.replace('typedef struct { Model4F44 *model; void *obj; Face4F44 *face; } Hit4F44;',
                            'typedef struct { u32 model; u32 obj; u32 face; } Hit4F44;')
        text = text.replace('Face4F44 *face = D_80061A10->faces + first;',
                            'Face4F44 *face = (Face4F44 *)(unsigned long)D_80061A10->faces + first;')
        text = text.replace('Plane4F44 *planes = D_80061A10->planes;',
                            'Plane4F44 *planes = (Plane4F44 *)(unsigned long)D_80061A10->planes;')
        text = text.replace('hit->model = D_80061A10;',
                            'hit->model = (u32)(unsigned long)D_80061A10;')
        text = text.replace('hit->face = face;',
                            'hit->face = (u32)(unsigned long)face;')
        text = text.replace('hit->obj = D_8005E9EC;',
                            'hit->obj = (u32)(unsigned long)D_8005E9EC;')
    if name == 'func_8011365C':
        text = text.replace('typedef long Mtx_t[4][4];',
                            'typedef int Mtx_t[4][4];')
    if name == 'func_802262A4':
        text = text.replace('    Face262 *faces;\n    Pos262 *pos;\n    u8 pad1C[4];\n    Index262 *indices;\n    UV262 *uv;\n    Color262 *colors;',
                            '    u32 faces;\n    u32 pos;\n    u8 pad1C[4];\n    u32 indices;\n    u32 uv;\n    u32 colors;')
        text = text.replace('Index262 *ix = &mesh->indices[face->first];',
                            'Index262 *ix = (Index262 *)(unsigned long)mesh->indices + face->first;')
        text = text.replace('UV262 *uv = mesh->uv;',
                            'UV262 *uv = (UV262 *)(unsigned long)mesh->uv;')
        text = text.replace('Color262 *col = mesh->colors;',
                            'Color262 *col = (Color262 *)(unsigned long)mesh->colors;')
        text = text.replace('Pos262 *p = &mesh->pos[ix->pos];',
                            'Pos262 *p = (Pos262 *)(unsigned long)mesh->pos + ix->pos;')
        text = text.replace('Face262 *face = &mesh->faces[fi];',
                            'Face262 *face = (Face262 *)(unsigned long)mesh->faces + fi;')
    if name == 'func_80225E2C':
        text = text.replace('    Face80225 *faces;\n    void *vertices;\n    Plane80225 *planes;\n    Index80225 *indices;',
                            '    u32 faces;\n    u32 vertices;\n    u32 planes;\n    u32 indices;')
        text = text.replace('face = &model->faces[start];',
                            'face = (Face80225 *)(unsigned long)model->faces + start;')
        text = text.replace('plane = &model->planes[face->plane];',
                            'plane = (Plane80225 *)(unsigned long)model->planes + face->plane;')
        text = text.replace('entry = &model->indices[face->indexStart];',
                            'entry = (Index80225 *)(unsigned long)model->indices + face->indexStart;')
    if name == 'func_802327B4':
        text = text.replace('f32 *p[6];', 'u32 p[6];')
        for _pi in range(6):
            text = text.replace('(*p->p[%d])' % _pi,
                                '(*(f32 *)(unsigned long)p->p[%d])' % _pi)
    if name == 'func_80231C20':
        for _hx in ('0x10', '0x14', '0x18', '0x1C', '0x20', '0x24'):
            _old = '*(*((f32 **) (((char *) var_v1) + %s)))' % _hx
            _new = '(*(f32 *)(unsigned long)(*(u32 *) (((char *) var_v1) + %s)))' % _hx
            text = text.replace(_old, _new)
    if name == 'func_80232310':
        text = text.replace('void *model;', 'u32 model;')
        text = text.replace('model = ((Arg0 *) object)->model;', 'model = (void *)(unsigned long)((Arg0 *) object)->model;')
        text = text.replace('void *m64;', 'u32 m64;')
        text = text.replace('temp_a0 = ((Arg0 *) arg0)->m64;',
                            'temp_a0 = (void *)(unsigned long)((Arg0 *) arg0)->m64;')
    if name == 'func_80268840':
        text = text.replace('void *p64;', 'u32 p64;')
        text = text.replace('D_80075610.p64 = v;',
                            'D_80075610.p64 = (u32)(unsigned long)v;')
    if name == 'func_8025D4C4':
        text = text.replace('typedef struct N { struct N *next; } N;',
                            'typedef struct N { u32 next; } N;')
        text = text.replace('if ((cur = node->next) != 0) {',
                            'if ((cur = (N *)(unsigned long)node->next) != 0) {')
        text = text.replace('first = cur->next;',
                            'first = (N *)(unsigned long)cur->next;')
    if name == 'func_80236B64':
        text = text.replace('entry->vtx->shadeSaved', 'entry->vtx->saved')
    if name == 'func_80238548':
        text = text.replace('typedef struct { u8 pad0[0x34]; f32 mtx[12]; Model *model; } Obj;',
                            'typedef struct { u8 pad0[0x34]; f32 mtx[12]; u32 model; } Obj;')
        text = text.replace('transform(&pos, &obj->model->center, obj->mtx);',
                            'transform(&pos, &((Model *)(unsigned long)obj->model)->center, obj->mtx);')
        text = text.replace('transform(&worldPos, &obj->model->center, obj->mtx);',
                            'transform(&worldPos, &((Model *)(unsigned long)obj->model)->center, obj->mtx);')
    if name == 'func_802383C0':
        text = text.replace('*(s32 *)(*(u8 **)(arg0 + 0x64) + 0x3C)',
                            '*(s32 *)((unsigned long)*(volatile u32 *)(arg0 + 0x64) + 0x3C)')
        text = text.replace('*(s32 *)(*(u8 **)(instance + 0x64) + 0x3C)',
                            '*(s32 *)((unsigned long)*(volatile u32 *)(instance + 0x64) + 0x3C)')
    if name == 'func_8023EB4C':
        text = text.replace('&inst->srcElems[row->vtx]', '&((Elem8023EB4C *)(unsigned long)inst->srcElems)[row->vtx]')
        text = text.replace('&inst->srcElems[childFirstVert]', '&((Elem8023EB4C *)(unsigned long)inst->srcElems)[childFirstVert]')
        text = text.replace('childBase = &info->children[childStart];', 'childBase = &((Child8023EB4C *)(unsigned long)info->children)[childStart];')
        text = text.replace('Row8023EB4C *parts;', 'u32 parts;')
        text = text.replace('Child8023EB4C *children;', 'u32 children;')
        text = text.replace('Mtx8023EB4C *mtx;', 'u32 mtx;')
        text = text.replace('Model8023EB4C *info;', 'u32 info;')
        text = text.replace('Elem8023EB4C *srcElems;', 'u32 srcElems;')
        text = text.replace('typedef struct { s32 unk0[2]; Row8023EB4C *rows; Child8023EB4C *children; } Model8023EB4C;',
                            'typedef struct { s32 unk0[2]; u32 rows; u32 children; } Model8023EB4C;')
        text = text.replace('    Mtx8023EB4C *mtx;\n    s32 unk44;\n    Model8023EB4C *model;\n    Elem8023EB4C *src;',
                            '    u32 mtx;\n    s32 unk44;\n    u32 model;\n    u32 src;')
        text = text.replace('typedef struct { char pad0[0x28]; Elem8023EB4C *dst; } Dest8023EB4C;',
                            'typedef struct { char pad0[0x28]; u32 dst; } Dest8023EB4C;')
        text = text.replace('Mtx8023EB4C *mtx = obj->mtx;', 'Mtx8023EB4C *mtx = (Mtx8023EB4C *)(unsigned long)obj->mtx;')
        text = text.replace('Model8023EB4C *model = obj->model;', 'Model8023EB4C *model = (Model8023EB4C *)(unsigned long)obj->model;')
        text = text.replace('Elem8023EB4C *dst = arg0->dst;', 'Elem8023EB4C *dst = (Elem8023EB4C *)(unsigned long)arg0->dst;')
        text = text.replace('Row8023EB4C *row = model->rows;', 'Row8023EB4C *row = (Row8023EB4C *)(unsigned long)model->rows;')
        text = text.replace('base = &model->children[first];',
                            'base = (Child8023EB4C *)(unsigned long)model->children + first;')
        text = text.replace('(s8 *)&obj->src[row->vtx]',
                            '(s8 *)((Elem8023EB4C *)(unsigned long)obj->src + row->vtx)')
        text = text.replace('(s8 *)&obj->src[v]',
                            '(s8 *)((Elem8023EB4C *)(unsigned long)obj->src + v)')
    if name == 'func_8023E4F8':
        text = text.replace('  SVtx *verts;\n} XModel;', '  u32 verts;\n} XModel;')
        text = text.replace('v = &D_80061A10->verts[arg0];',
                            'v = (SVtx *)(unsigned long)D_80061A10->verts + arg0;')
    if name == 'func_8023E2AC':
        text = text.replace('    Part8023E2AC *parts;\n    Child8023E2AC *children;',
                            '    u32 parts;\n    u32 children;')
        text = text.replace('    u8 *matrices;\n    u8 pad44[4];\n    Info8023E2AC *info;',
                            '    u32 matrices;\n    u8 pad44[4];\n    u32 info;')
        text = text.replace('    Model8023E2AC *model;', '    u32 model;')
        text = text.replace('D_80061A10 = arg0->model;',
                            'D_80061A10 = (Model8023E2AC *)(unsigned long)arg0->model;')
        text = text.replace('info = arg1->info;',
                            'info = (Info8023E2AC *)(unsigned long)arg1->info;')
        text = text.replace('part = info->parts;',
                            'part = (Part8023E2AC *)(unsigned long)info->parts;')
        text = text.replace('mtx = arg1->matrices;',
                            'mtx = (u8 *)(unsigned long)arg1->matrices;')
        text = text.replace('child = &info->children[part->childStart];',
                            'child = (Child8023E2AC *)(unsigned long)info->children + part->childStart;')
    if name == 'func_802691D0':
        text = text.replace('*D_80075AA8.texturePalette', '*(int *)(unsigned long)D_80075AA8.texturePalette')
        text = text.replace('int *texturePalette;', 'u32 texturePalette;')
        text = text.replace('struct S { float x, y; int pad[2]; int *p; char pad2[0x57]; unsigned char b; };',
                            'struct S { float x, y; int pad[2]; unsigned int p; char pad2[0x57]; unsigned char b; };')
        text = text.replace('*D_80075AA8.p', '*(int *)(unsigned long)D_80075AA8.p')
    if name == 'func_802690B4':
        text = text.replace('    s32 *p10;', '    u32 p10;')
        text = text.replace('D_80075AA8.p10[1]', '((s32 *)(unsigned long)D_80075AA8.p10)[1]')
    if name == 'func_80269224':
        text = text.replace('    s32 *p10;', '    u32 p10;')
        text = text.replace('*D_80075AA8.p10', '*(s32 *)(unsigned long)D_80075AA8.p10')
    if name == 'func_80269374':
        text = text.replace('Tex9374 *fC;', 'u32 fC;')
        text = text.replace('D_80075AA8.fC->f4', '((Tex9374 *)(unsigned long)D_80075AA8.fC)->f4')
    if name == 'func_80269604':
        text = text.replace('Tex9604 *fC;', 'u32 fC;')
        text = text.replace('D_80075AA8.fC->f8', '((Tex9604 *)(unsigned long)D_80075AA8.fC)->f8')
    if name == 'func_8026974C':
        text = text.replace('Tex9374 *fC;', 'u32 fC;')
        text = text.replace('D_80075AA8.fC->fC', '((Tex9374 *)(unsigned long)D_80075AA8.fC)->fC')
    if name == 'func_802694BC':
        text = text.replace('Tex94BC *fC;', 'u32 fC;')
        text = text.replace('D_80075AA8.fC->texture0', '((Tex94BC *)(unsigned long)D_80075AA8.fC)->texture0')
        text = text.replace('typedef struct { s32 f0; f32 f4; s32 f8; Tex94BC *fC; u8 pad10[0x5B]; u8 f6B; u8 pad6C[0x1C]; s32 f88; } S94BC;',
                            'typedef struct { s32 f0; f32 f4; s32 f8; u32 fC; u8 pad10[0x5B]; u8 f6B; u8 pad6C[0x1C]; s32 f88; } S94BC;')
        text = text.replace('D_80075AA8.fC->f0', '((Tex94BC *)(unsigned long)D_80075AA8.fC)->f0')
    if name == 'func_80268FE4':
        text = text.replace('Q *q; char pad2[0x54];', 'u32 q; char pad2[0x54];')
        text = text.replace('typedef struct { char pad[4]; char *q; } Q;',
                            'typedef struct { char pad[4]; unsigned int q; } Q;')
        text = text.replace('typedef struct { f32 x, y; char pad[8]; Q *q; char pad2[0x54]; s32 n; } S;',
                            'typedef struct { f32 x, y; char pad[8]; unsigned int q; char pad2[0x54]; s32 n; } S;')
        text = text.replace('D_80075AA8.q->q + 0x200',
                            '(char *)(unsigned long)((Q *)(unsigned long)D_80075AA8.q)->q + 0x200')
    if name == 'func_80240BC4':
        text = text.replace('    SweepTri *tris;\n    void *verts;\n    SweepPlane *planes;\n} SweepMesh;',
                            '    u32 tris;\n    u32 verts;\n    u32 planes;\n} SweepMesh;')
        text = text.replace('    SweepMesh *mesh;\n    SweepTri *tri;', '    u32 mesh;\n    u32 tri;')
        text = text.replace('tri = &D_80061A10->tris[first];',
                            'tri = (SweepTri *)(unsigned long)D_80061A10->tris + first;')
        text = text.replace('plane = &D_80061A10->planes[tri->plane];',
                            'plane = (SweepPlane *)(unsigned long)D_80061A10->planes + tri->plane;')
    if name == 'func_8010A05C':
        text = text.replace('goto *jtbl_100730[D_80074BB0];',
            '{ static void *const pc_jt[20] = { &&Lclear, &&L2, &&L1, &&L0, &&L3, &&L7, &&L4, &&L4, &&L5, &&L8, &&L19, &&L5, &&L6, &&L5, &&L6, &&L5, &&Lclear, &&L2, &&L1, &&L0 }; goto *pc_jt[D_80074BB0]; }')
        text = text.replace('Lend:\n}', 'Lclear:\n    D_8004E050 = 0;\n    goto Lend;\nLend:\n}', 1)
    if name == 'func_802D9658':
        text = text.replace('goto *jtbl_2D6DD8[res - 2];',
            '{ static void *const pc_jt[6] = { &&inner_b, &&inner_a, &&inner_c, &&inner_c, &&inner_c, &&inner_d }; goto *pc_jt[res - 2]; }')
    if name == 'func_8024A970':
        text = text.replace('goto *(void *)jtbl_202E18[state->unk_00];',
            '{ static void *const pc_jt[6] = { &&case_0, &&case_1, &&case_2, &&case_3, &&case_5, &&case_4 }; goto *pc_jt[state->unk_00]; }')
        text = text.replace('goto *(void *)jtbl_202E18[sequence->stage];',
            '{ static void *const pc_jt[6] = { &&case_0, &&case_1, &&case_2, &&case_3, &&case_5, &&case_4 }; goto *pc_jt[sequence->stage]; }')
    if name == 'func_8024FDB0':
        text = text.replace('goto *jtbl_203168[D_8002DC88];',
            '{ static void *const pc_jt[5] = { &&end, &&case_a, &&case_b, &&end, &&case_c }; goto *pc_jt[D_8002DC88]; }')
    if name == 'func_80109AD4':
        text = text.replace('goto *(void *)jtbl_1006A0[swv];',
            '{ static void *const pc_jt[19] = { &&Lb, &&Lend, &&La, &&Ldef, &&Ldef, &&Ldef, &&Ldef, &&Ldef, &&Ldef, &&Lb, &&Ldef, &&Ldef, &&Lb, &&Ldef, &&Ldef, &&Ldef, &&Lb, &&Lend, &&La }; goto *pc_jt[swv]; }')
    if name == 'func_80118D24':
        cmap = {'c':'case_c','d':'case_d','i':'case_d','X':'case_x','o':'case_x','u':'case_x','x':'case_x',
                'E':'case_e','G':'case_e','e':'case_e','f':'case_e','g':'case_e',
                'n':'case_n','p':'case_p','s':'case_s','%':'case_percent'}
        entries = ', '.join('&&' + cmap.get(chr(0x25 + i), 'case_default') for i in range(84))
        text = text.replace("goto *jtbl_1026B8[spec - '%'];",
            "{ static void *const pc_jt[84] = { " + entries + " }; goto *pc_jt[spec - '%']; }")
        text = text.replace("goto *jtbl_1026B8[code - '%'];",
            "{ static void *const pc_jt[84] = { " + entries + " }; goto *pc_jt[code - '%']; }")
    if name == 'func_80278130':
        m = {0:'case0_lbl',1:'case3_lbl',2:'case4_lbl',12:'case5_lbl',13:'case2_lbl',14:'case1_lbl',20:'case6_lbl'}
        entries = ', '.join('&&' + m.get(i, 'default_lbl') for i in range(21))
        text = text.replace('void **jtbl = jtbl_214318;\n            goto *jtbl[temp_v1];',
            '{ static void *const pc_jt[21] = { ' + entries + ' }; goto *pc_jt[temp_v1]; }')
    if name == 'func_80288780':
        m = [0,1,4,13,6,9,18,10,19,11,19,7,8,16,15,14,12,19,3,5,17,2]
        labels = ['Lcase%d' % i for i in range(18)] + ['Lcase21', 'Ldone']
        entries = ', '.join('&&' + labels[k] for k in m)
        text = text.replace('goto *jtbl_2150D0[state];',
            '{ static void *const pc_jt[22] = { ' + entries + ' }; goto *pc_jt[state]; }')
        text = text.replace('goto *jtbl_2150D0[brainState];',
            '{ static void *const pc_jt[22] = { ' + entries + ' }; goto *pc_jt[brainState]; }')
    if name == 'func_802B7760':
        t1 = ['a_3','a_2','a_2','a_1','a_1','a_1','a_4','a_3','a_3','a_3','a_3']
        t2 = ['b_3','b_1','b_1','b_2','b_2','b_2','b_4','b_3','b_3','b_3','b_3']
        text = text.replace('goto *firstJumpTable[tableIndex];',
            '{ static void *const pc_t1[11] = { ' + ', '.join('&&'+x for x in t1) + ' }; goto *pc_t1[tableIndex]; }')
        text = text.replace('goto *secondJumpTable[tableIndex];',
            '{ static void *const pc_t2[11] = { ' + ', '.join('&&'+x for x in t2) + ' }; goto *pc_t2[tableIndex]; }')
        text = text.replace('firstJumpTable = jtbl_217CB0;', '')
        text = text.replace('secondJumpTable = jtbl_217CE0;', '')
        text = text.replace('goto *t1[idx];',
            '{ static void *const pc_t1[11] = { ' + ', '.join('&&'+x for x in t1) + ' }; goto *pc_t1[idx]; }')
        text = text.replace('goto *t2[idx];',
            '{ static void *const pc_t2[11] = { ' + ', '.join('&&'+x for x in t2) + ' }; goto *pc_t2[idx]; }')
        text = text.replace('t1 = jtbl_217CB0;\n        t2 = jtbl_217CE0;\n', '')
    if name == 'func_8026EE9C':
        text = text.replace('goto *((void *) (*((u32 *) ((temp_v1 * 4) + (&jtbl_213E60)))));',
            'if (temp_v1 == 0 || temp_v1 == 1 || temp_v1 == 13 || temp_v1 == 14 || temp_v1 == 17) return 0;')
    if name == 'func_80249B2C':
        text = text.replace('(void *)0x00249C94', '&&case1')
    if name == 'func_802D810C':
        text = text.replace('Obj *ptr;', 'u32 ptr;')
        text = re.sub(r'D_8007DB68\.ptr->', '((Obj *)(unsigned long)D_8007DB68.ptr)->', text)
    if name == 'func_8025BF90':
        text = text.replace('    func_80260E74();\n',
            '    func_80260E74();\n', 1)
    if name == 'func_802D0B28':
        text = text.replace('Model *model;', 'u32 model;')
        text = text.replace('Dest *dest;', 'u32 dest;')
        text = text.replace('D_8007BEF0[objectId].model->', '((Model *)(unsigned long)D_8007BEF0[objectId].model)->')
        text = text.replace('D_8007BEF0[arg1].model->', '((Model *)(unsigned long)D_8007BEF0[arg1].model)->')
        text = text.replace('D_8005E9EC->dest', '(Dest *)(unsigned long)D_8005E9EC->dest')
        text = text.replace('D_8005E9EC->model', '(Model *)(unsigned long)D_8005E9EC->model')
    if name == 'func_802D1834':
        text = text.replace('Inner *model = D_8007BEF0[i].model;', 'Inner *model = (Inner *)(unsigned long)D_8007BEF0[i].model;')
        text = text.replace('Inner *p;', 'u32 p;')
        text = text.replace('D_8007BEF0[i].p;', '(Inner *)(unsigned long)D_8007BEF0[i].p;')
        text = text.replace('D_8007BEF0[i].p->', '((Inner *)(unsigned long)D_8007BEF0[i].p)->')
    if name == 'func_8022F630':
        text = text.replace('Obj *refs[4];', 'u32 refs[4];')
        text = text.replace('D_80059870[i].refs[0]->data',
                            '((Obj *)(unsigned long)D_80059870[i].refs[0])->data')
    if name == 'func_8022F970':
        text = text.replace('func_8022F630();', 'func_8022F630(obj);')
    if name == 'func_802BFE08':
        text = text.replace('void *m30, *m34;', 'u32 m30, m34;')
        text = text.replace('void *m40, *m44;', 'u32 m40, m44;')
        text = text.replace('u16 *m48;', 'u32 m48;')
        text = text.replace('Model *model;', 'u32 model;').replace('Anim *anim;', 'u32 anim;')
        text = text.replace('Instance *a; Anim *b;', 'u32 a; u32 b;')
        text = text.replace('Instance *m8; Anim *mC; u8 pad10[0xC]; Instance *m1C; Anim *m20;',
                            'u32 m8; u32 mC; u8 pad10[0xC]; u32 m1C; u32 m20;')
        text = text.replace('u8 pad00[8]; Instance *m8;', 'u8 pad00[8]; u32 m8;')
        text = text.replace('D_80075518.count = *D_80075518.m48;',
                            'D_80075518.count = *(u16 *)(unsigned long)D_80075518.m48;')
        text = text.replace('D_80075568.model->', '((Model *)(unsigned long)D_80075568.model)->')
    if name == 'func_80233B0C':
        text = text.replace('Tree22 *trees; Node28 *nodes;', 'u32 trees; u32 nodes;')
        text = text.replace('Ent12 *ents;', 'u32 ents;').replace('Ent6 *verts;', 'u32 verts;')
        text = text.replace('Ent12 *entities;', 'u32 entities;')
        text = text.replace('&D_80061A10->entities[', '&((Ent12 *)(unsigned long)D_80061A10->entities)[')
        text = text.replace('&D_8005E9F0->nodes[', '&((Node28 *)(unsigned long)D_8005E9F0->nodes)[')
        text = text.replace('&D_80061A10->ents[', '&((Ent12 *)(unsigned long)D_80061A10->ents)[')
        text = text.replace('&D_80061A10->verts[', '&((Ent6 *)(unsigned long)D_80061A10->verts)[')
        text = text.replace('D_8005E9F0->trees[', '((Tree22 *)(unsigned long)D_8005E9F0->trees)[')
    if name == 'func_802D0868':
        text = text.replace('  A *a;\n  B *b;', '  u32 a;\n  u32 b;')
        text = text.replace('  A *model;\n  B *dest;', '  u32 model;\n  u32 dest;')
        text = re.sub(r'D_8007BEF0\[(i|i_arm)\]\.model->', r'((A *)(unsigned long)D_8007BEF0[\1].model)->', text)
        text = re.sub(r'D_8007BEF0\[(i|i_arm)\]\.dest->', r'((B *)(unsigned long)D_8007BEF0[\1].dest)->', text)
        text = text.replace('(*(A *volatile *)&D_8007BEF0[i].a)->', '((A *)(unsigned long)D_8007BEF0[i].a)->')
        text = text.replace('(*(A *volatile *)&D_8007BEF0[i_arm].a)->', '((A *)(unsigned long)D_8007BEF0[i_arm].a)->')
        text = re.sub(r'D_8007BEF0\[(i|i_arm)\]\.a->', r'((A *)(unsigned long)D_8007BEF0[\1].a)->', text)
        text = re.sub(r'D_8007BEF0\[(i|i_arm)\]\.b->', r'((B *)(unsigned long)D_8007BEF0[\1].b)->', text)
    if name == 'func_80245898':
        text = text.replace('void **ownerOut', 'u32 *ownerOut')
        text = text.replace('*ownerOut = temp_v1;', '*ownerOut = (u32)(unsigned long)temp_v1;')
        text = text.replace('*ownerOut = temp_v1_2;', '*ownerOut = (u32)(unsigned long)temp_v1_2;')
        text = text.replace('node = *D_8002D494;', 'node = (void *)(unsigned long)*(u32 *)(unsigned long)D_8002D494;')
        text = text.replace('node = *D_8002D498;', 'node = (void *)(unsigned long)*(u32 *)(unsigned long)D_8002D498;')
        text = text.replace('node = *D_8002D490;', 'node = (void *)(unsigned long)*(u32 *)(unsigned long)D_8002D490;')
        text = text.replace('node = *var_t0;', 'node = (void *)(unsigned long)*var_t0;')
        text = text.replace('void **arg1', 'u32 *arg1')
        text = text.replace('void **var_t0;', 'u32 *var_t0;')
        text = text.replace('var_v0 = *D_8002D494;', 'var_v0 = (void *)(unsigned long)*(u32 *)(unsigned long)D_8002D494;')
        text = text.replace('var_v0 = *D_8002D498;', 'var_v0 = (void *)(unsigned long)*(u32 *)(unsigned long)D_8002D498;')
        text = text.replace('var_v0 = *D_8002D490;', 'var_v0 = (void *)(unsigned long)*(u32 *)(unsigned long)D_8002D490;')
        text = text.replace('var_v0 = *var_t0;', 'var_v0 = (void *)(unsigned long)*var_t0;')
        text = text.replace('var_v0 = ((void ***)D_80030C5C)[*(s32 *)((s8 *)arg0 + 0x2C)][0];',
            '{ unsigned int _arr = (unsigned int)(unsigned long)D_80030C5C; int _idx = *(s32 *)((s8 *)arg0 + 0x2C); unsigned int _head = *(unsigned int *)(unsigned long)(_arr + _idx * 4); var_v0 = (void *)(unsigned long)*(unsigned int *)(unsigned long)_head; }')
        text = text.replace('    if (D_8005E9D4 >= 0) {\n',
            '    if (D_8005E9D4 >= 0) {\n', 1)
        text = text.replace('            var_v0 = *var_t0;\n',
            '            var_v0 = *var_t0;\n', 1)
    if name == 'func_80245E4C':
        text = text.replace('Owner *owner;', 'u32 owner;')
        text = text.replace('Node *node;', 'u32 node;')
        text = text.replace('Record *recs;', 'u32 recs;')
        text = text.replace('Info88 *f88;', 'u32 f88;')
        text = text.replace('D_8006A9D8[i].owner->f88->id',
                            '((Info88 *)(unsigned long)((Owner *)(unsigned long)D_8006A9D8[i].owner)->f88)->id')
        text = text.replace('D_8006A9D8[i].owner->f6C',
                            '((Owner *)(unsigned long)D_8006A9D8[i].owner)->f6C')
        text = text.replace('D_8006A9D8[i].node->', '((Node *)(unsigned long)D_8006A9D8[i].node)->')
        text = text.replace('rec->node->', '((Node *)(unsigned long)rec->node)->')
        text = text.replace('&rec->node[2]', '&((Node *)(unsigned long)rec->node)[2]')
        text = text.replace('*(Node **)((u8 *)D_8006A9D8[i].owner + 0x18)',
                            '*(u32 *)((u8 *)(unsigned long)D_8006A9D8[i].owner + 0x18)')
        text = text.replace('*(Node **)((u8 *)D_8006A9D8[i].owner + 0x14)',
                            '*(u32 *)((u8 *)(unsigned long)D_8006A9D8[i].owner + 0x14)')
    if name == 'func_8023A8A0':
        for decl in ('void *p4;', 'void *p8;', 'void *m14;', 'void *m18;', 'void *m1C;',
                     'void *m20;', 'void *m24;', 'void *m28;', 'void *m2C;',
                     'Part *parts;', 's32 *m10;'):
            text = text.replace(decl, decl.replace('void *', 'u32 ').replace('Part *', 'u32 ').replace('Obj *', 'u32 ').replace('s32 *', 'u32 '))
        text = text.replace('    u8 pad0[8];\n    Obj *obj;\n    u8 padC[4];',
                            '    u8 pad0[8];\n    u32 obj;\n    u8 padC[4];')
        text = text.replace('obj->parts->', '((Part *)(unsigned long)obj->parts)->')
        text = text.replace('obj->parts[', '((Part *)(unsigned long)obj->parts)[')
    if name == 'func_80220B14':
        text = text.replace('struct SpriteList20B14 *next;', 'u32 next;')
        text = text.replace('list = list->next', 'list = (SpriteList20B14 *)(unsigned long)list->next')
    if name == 'func_802206D4':
        text = text.replace('    u8 *data;\n    s32 unk10;', '    unsigned int data;\n    s32 unk10;')
    if name == 'func_8022DEB0':
        text = text.replace('goto *jtbl_202100[mode];', 'goto *refs[(mode < 2) ? mode : (mode - 1)];')
    if name == 'func_8022C730':
        img_typedef = '''typedef struct {
    u8 type;
    u8 flag : 1;
    u8 unk : 7;
    s16 index;
    u8 width;
    u8 height;
    u16 wflag : 1;
    u16 wlog : 7;
    u16 hflag : 1;
    u16 hlog : 7;
    u32 palette;
    union { s32 offset; u32 data; } image;
} ImageEntry;'''
        text = re.sub(r'typedef struct \{.*?\} ImageEntry;', lambda m: img_typedef, text, count=1, flags=re.S)
        text = re.sub(r'([A-Za-z_]\w*(?:\[[^\]]*\])?)\.image\.data\[', r'((u8 *)(unsigned long)\1.image.data)[', text)
    if name == 'func_8024249C':
        text = text.replace('#define GFX(p, a, b) { GfxW *_g = (p)++; _g->w0 = (a); _g->w1 = (b); }',
            '#define GFX(ps, a, b) { unsigned int *_s = (unsigned int *)(ps); GfxW *_g = (GfxW *)(unsigned long)*_s; *_s += (unsigned int)sizeof(GfxW); _g->w0 = (a); _g->w1 = (b); }')
        text = re.sub(r'GFX\((D_[A-Za-z0-9_]+),', r'GFX(&\1,', text)
    if name == 'func_8022C360':
        text = re.sub(r'dst = \*\(\(u8 \*\*\)\s*\(arg1 \+ 0xC\)\);',
                      'dst = (u8 *)(unsigned long)*(u32 *)(arg1 + 0xC);', text)
    if name == 'func_8023959C':
        text = text.replace('extern void **D_8002E0A0;', 'extern unsigned int D_8002E0A0;')
        text = text.replace('extern s32 *D_80030C54;', 'extern unsigned int D_80030C54;')
        text = text.replace('extern void **D_80030C58;', 'extern unsigned int D_80030C58;')
        text = text.replace('struct Node *next;', 'unsigned int next;')
        text = text.replace('void *info;', 'unsigned int info;')
        text = text.replace('} Node;', '''} Node;
static Node *pc3959c_head(s32 idx) {
    Node *head = (Node *)(unsigned long)*(unsigned int *)(unsigned long)(D_80030C58 + ((unsigned int)idx * 4U));
    return (Node *)(unsigned long)head->next;
}''')
        text = text.replace('n = *(Node **)((void **)D_80030C58)[D_8002D2B4];', 'n = pc3959c_head(D_8002D2B4);')
        text = text.replace('node = *(Node **)((void **)D_80030C58)[D_8002D2B4];', 'node = pc3959c_head(D_8002D2B4);')
        text = text.replace('node = *(Node **)((void **)D_80030C58)[extraListIds[i]];', 'node = pc3959c_head(extraListIds[i]);')
        text = text.replace('node = (Node *)*D_8002E0A0;', 'node = (Node *)(unsigned long)D_8002E0A0;')
        text = text.replace('n = *(Node **)((void **)D_80030C58)[s[i]];', 'n = pc3959c_head(s[i]);')
        text = text.replace('s = D_80030C54 + (D_8002D2B4 << 3);',
                            's = (s32 *)(unsigned long)D_80030C54 + (D_8002D2B4 << 3);')
        text = text.replace('n = (Node *)*D_8002E0A0;',
                            'n = (Node *)(unsigned long)*(unsigned int *)(unsigned long)D_8002E0A0;')
    if name == 'func_80234CE8':
        text = text.replace('Ctx_80234CE8 *unk_64;', 'u32 unk_64;')
        text = text.replace('D_8005E9EC->unk_64', '(Ctx_80234CE8 *)(unsigned long)D_8005E9EC->unk_64')
    if name == 'func_802D1C9C':
        text = text.replace('typedef struct { u8 pad[8]; void (*unk8)(s32); u8 padC[8]; } SC440;',
                            'typedef struct { u8 pad[8]; u32 unk8; u8 padC[8]; } SC440;')
        text = text.replace('typedef struct { u8 pad[8]; void (*callback)(s32); u8 padC[8]; } SC440;',
                            'typedef struct { u8 pad[8]; u32 callback; u8 padC[8]; } SC440;')
        text = text.replace('cb = D_8007C440[D_800458F4].callback;', 'cb = (void (*)(s32))(unsigned long)D_8007C440[D_800458F4].callback;')
        text = text.replace('cb = ((SC440 *)(unsigned long)*(u32 *)(&D_8007C440))[D_800458F4].unk8;',
                            'cb = (void (*)(s32))(unsigned long)((SC440 *)(unsigned long)*(u32 *)(&D_8007C440))[D_800458F4].unk8;')
    if name == 'func_802C074C':
        text = text.replace('    TransitionState *state;\n} TransitionRequest;', '    u32 state;\n} TransitionRequest;')
        text = text.replace('D_80075518.state->', '((TransitionState *)(unsigned long)D_80075518.state)->')
    if name == 'func_80230698':
        text = text.replace('func_80104980(id, obj, D_8004ADE8, D_8004AE18);',
            'func_80104980(id, obj, D_8004ADE8, D_8004AE18);\n            { extern void pc_fixup_words(void *, unsigned int); pc_fixup_words(obj, (unsigned int)func_80104BC0(D_8004ADE8, id)); }')
        text = text.replace('func_80104980(assetId, assetEntries, D_8004ADE8, D_8004AE18);',
            'func_80104980(assetId, assetEntries, D_8004ADE8, D_8004AE18);\n            { extern void pc_fixup_words(void *, unsigned int); pc_fixup_words(assetEntries, (unsigned int)func_80104BC0(D_8004ADE8, assetId)); }')
    if name == 'func_80230AA8':
        text = text.replace('typedef struct { u16 a; u16 b; u8 *data; } E230AA8;',
                            'typedef struct { u16 a; u16 b; u32 data; } E230AA8;')
        text = text.replace('typedef struct { u16 ownerId; u16 blockCount; u8 *block; } E230AA8;',
                            'typedef struct { u16 ownerId; u16 blockCount; u32 block; } E230AA8;')
    if name == 'func_80240418':
        text = text.replace('    Obj418 *unk64;', '    u32 unk64;')
        text = text.replace('    Obj418 *model;', '    u32 model;')
    if name == 'func_802BE3D8':
        text = text.replace('    FrameDamping *damping;\n} FrameObject;', '    u32 damping;\n} FrameObject;')
        text = text.replace('D_80075518.damping->', '((FrameDamping *)(unsigned long)D_80075518.damping)->')
        text = text.replace('    void *m88;\n} Rec_func_802BE3D8_D_8007BE7C;', '    u32 m88;\n} Rec_func_802BE3D8_D_8007BE7C;')
        text = text.replace('    void *mC;\n} Rec_func_802BE3D8_temp_v0_2;', '    u32 mC;\n} Rec_func_802BE3D8_temp_v0_2;')
        text = text.replace('    void *m88;\n} Rec_func_802BE3D8_D_8007BDE8;', '    u32 m88;\n} Rec_func_802BE3D8_D_8007BDE8;')
        text = text.replace('    void *m88;\n} Rec_func_802BE3D8_D_8007BDEC;', '    u32 m88;\n} Rec_func_802BE3D8_D_8007BDEC;')
        text = text.replace('    void *m64;\n} Rec_func_802BE3D8_temp_s2;', '    u32 m64;\n} Rec_func_802BE3D8_temp_s2;')
    if name == 'func_802D5668':
        text = text.replace('entry->node->unkC', '((Node802D5668 *)(unsigned long)entry->node)->unkC')
        text = text.replace('    u8 pad0[0xC];\n    Info802D5668 *unkC;', '    u8 pad0[0xC];\n    u32 unkC;')
        text = text.replace('    u8 *text;\n    Node802D5668 *node;', '    u32 text;\n    u32 node;')
        text = text.replace('func_802D5620(CUR.text)', 'func_802D5620((u8 *)(unsigned long)CUR.text)')
        text = text.replace('func_802D5864(CUR.node, CUR.text + CUR.unkC);', 'func_802D5864((Node802D5668 *)(unsigned long)CUR.node, (u8 *)(unsigned long)CUR.text + CUR.unkC);')
        text = text.replace('    Info802D5668 *unkC;\n} Node802D5668;', '    u32 unkC;\n} Node802D5668;')
        text = text.replace('    Node802D5668 *unk4;\n    u32 unk8;', '    u32 unk4;\n    u32 unk8;')
        text = text.replace('func_802D5864(CUR.unk4, CUR.unk0 + CUR.unkC);',
            'func_802D5864((Node802D5668 *)(unsigned long)CUR.unk4, CUR.unk0 + CUR.unkC);')
        text = text.replace('unkC = e->unk4->unkC;',
            'unkC = (Info802D5668 *)(unsigned long)((Node802D5668 *)(unsigned long)e->unk4)->unkC;')
        text = text.replace('D_8007C8FC = unkC->unk8;',
            'D_8007C8FC = ((Info802D5668 *)(unsigned long)unkC)->unk8;')
        text = text.replace('info = e->unk4->unkC;',
            'info = (Info802D5668 *)(unsigned long)((Node802D5668 *)(unsigned long)e->unk4)->unkC;')
    if name == 'func_8023AFD0':
        text = text.replace('s32 func_8023B228(void);', 's32 func_8023B228(void *);')
        text = text.replace('void *temp_v0 = *((void **) (((char *) arg0) + 0x68));',
            'void *temp_v0 = (void *)(unsigned long)*(unsigned int *)(((char *) arg0) + 0x68);')
        text = text.replace('void *temp_v0 = *((void **) (((char *) object) + 0x68));',
            'void *temp_v0 = (void *)(unsigned long)*(unsigned int *)(((char *) object) + 0x68);')
        text = text.replace('s32 *temp_s0 = *((s32 **) (((char *) temp_v0) + 0x10));',
            's32 *temp_s0 = (s32 *)(unsigned long)*(unsigned int *)(((char *) temp_v0) + 0x10);')
        text = text.replace('temp_v0_2 = *((void **) (((char *) arg0) + 0x6C));',
            'temp_v0_2 = (void *)(unsigned long)*(unsigned int *)(((char *) arg0) + 0x6C);')
        text = text.replace('temp_v0_2 = *((void **) (((char *) object) + 0x6C));',
            'temp_v0_2 = (void *)(unsigned long)*(unsigned int *)(((char *) object) + 0x6C);')
        text = text.replace('func_8023B228();', 'func_8023B228(object);')
        text = text.replace('func_8023B228();', 'func_8023B228(object);')
    if name == 'func_8023B228':
        text = text.replace('    AnimModel *model;\n    u8 pad04[8];\n    s32 value;',
                            '    u32 model;\n    u8 pad04[8];\n    s32 value;')
        text = text.replace('    AnimTrackLimit *limit;', '    u32 limit;')
        text = text.replace('    AnimFrame *frames;', '    u32 frames;')
        text = text.replace('    AnimTrackEntry *tracks;', '    u32 tracks;')
        text = text.replace('    AnimConfig *config;', '    u32 config;')
        text = text.replace('    AnimTrack *track;', '    u32 track;')
        text = text.replace('    AnimModel *model;\n    AnimState *anim;\n    AnimMotion *motion;',
                            '    u32 model;\n    u32 anim;\n    u32 motion;')
        text = text.replace('AnimState *state = entity->anim;',
                            'AnimState *state = (AnimState *)(unsigned long)entity->anim;')
        text = text.replace('AnimConfig *config = state->config;',
                            'AnimConfig *config = (AnimConfig *)(unsigned long)state->config;')
        text = text.replace('config->frames[state->frame].model->flags = entity->model->flags;',
            '((AnimModel *)(unsigned long)((AnimFrame *)(unsigned long)config->frames)[state->frame].model)->flags = ((AnimModel *)(unsigned long)entity->model)->flags;')
        text = text.replace('entity->model = config->frames[state->frame].model;',
            'entity->model = ((AnimFrame *)(unsigned long)config->frames)[state->frame].model;')
        text = text.replace('entity->frameValue = config->frames[state->frame].value;',
            'entity->frameValue = ((AnimFrame *)(unsigned long)config->frames)[state->frame].value;')
        text = text.replace('entry = &config->tracks[state->trackIndex];',
            'entry = &((AnimTrackEntry *)(unsigned long)config->tracks)[state->trackIndex];')
        text = text.replace('motion = entity->motion;', 'motion = (AnimMotion *)(unsigned long)entity->motion;')
        text = text.replace('func_80231198((m)->track, (m)->time, &(m)->position);',
            'func_80231198((AnimTrack *)(unsigned long)(m)->track, (m)->time, &(m)->position);')
        text = text.replace('end = (f32)((s32)entry->limit->end - 10);',
            'end = (f32)((s32)((AnimTrackLimit *)(unsigned long)entry->limit)->end - 10);')
    if name == 'func_8025D2AC':
        text = text.replace('extern u32 *D_8005387C;', 'extern unsigned int D_8005387C;')
        text = text.replace('#define GFX(a, b) { Gfx *g = (*(Gfx **)&D_8005387C)++; g->w0 = (a); g->w1 = (b); }',
            '#define GFX(a, b) { Gfx *g = (Gfx *)(unsigned long)D_8005387C; D_8005387C += 8; g->w0 = (a); g->w1 = (b); }')
    if name == 'func_8025CE84':
        text = text.replace('extern char *D_8005E9F0;', 'extern unsigned int D_8005E9F0;')
        text = text.replace('p = (*((char **) (D_8005E9F0 + 8))) + (idx * 0x28);',
            'p = (char *)(unsigned long)*(u32 *)(unsigned long)(((char *)(unsigned long)D_8005E9F0) + 8) + (idx * 0x28);')
        text = text.replace('sector = (*((char **) (D_8005E9F0 + 8))) + (sectorIndex * 0x28);',
            'sector = (char *)(unsigned long)*(u32 *)(unsigned long)(((char *)(unsigned long)D_8005E9F0) + 8) + (sectorIndex * 0x28);')
    if name == 'func_802688E8':
        text = text.replace('  u8 *bits;\n} LvlL;', '  u32 bits;\n} LvlL;')
        text = text.replace('D_8005E9F0->bits[', '((u8 *)(unsigned long)D_8005E9F0->bits)[')
    if name == 'func_80232908':
        text = text.replace('    u8 pad_00[0x1C];\n    Plane_80232908 *planes;\n} Model_80232908;',
                            '    u8 pad_00[0x1C];\n    u32 planes;\n} Model_80232908;')
        text = text.replace('    Node_80232908 *nodes;\n    u8 pad_08[0xC];\n    Model_80232908 *model;',
                            '    u32 nodes;\n    u8 pad_08[0xC];\n    u32 model;')
        text = text.replace('extern Tree_80232908 *D_8005E9F0;', 'extern unsigned int D_8005E9F0;')
        text = text.replace('extern LevelSectorTree *D_8005E9F0;', 'extern unsigned int D_8005E9F0;')
        text = text.replace('if (D_8005E9F0 == NULL) {', 'if (D_8005E9F0 == 0) {')
        text = text.replace('if (D_8005E9F0 == NULL) {', 'if (D_8005E9F0 == 0) {')
        text = text.replace('nodes = D_8005E9F0->nodes;',
            'nodes = (LevelSectorNode *)(unsigned long)((LevelSectorTree *)(unsigned long)D_8005E9F0)->nodes;')
        text = text.replace('planes = D_8005E9F0->model->planes;',
            'planes = (LevelSectorPlane *)(unsigned long)((LevelSectorModel *)(unsigned long)((LevelSectorTree *)(unsigned long)D_8005E9F0)->model)->planes;')
        text = text.replace('planes = D_8005E9F0->model->planes;',
            'planes = (LevelSectorPlane *)(unsigned long)((LevelSectorModel *)(unsigned long)((LevelSectorTree *)(unsigned long)D_8005E9F0)->model)->planes;')
    if name == 'func_802D2254':
        text = text.replace('typedef struct { s32 a; s32 b; Vec3 *v; s32 c; s32 d; } T45930;',
                            'typedef struct { s32 a; s32 b; u32 v; s32 c; s32 d; } T45930;')
        text = text.replace('toPos = *D_80045930[s_1->targetIndex].v;', 'toPos = *((Vec3 *)(unsigned long)D_80045930[s_1->targetIndex].v);')
        text = text.replace('toPos = *D_80045930[s_3->targetIndex].v;', 'toPos = *((Vec3 *)(unsigned long)D_80045930[s_3->targetIndex].v);')
        text = text.replace('b = *D_80045930[s_1->idx].v;', 'b = *((Vec3 *)(unsigned long)D_80045930[s_1->idx].v);')
        text = text.replace('b = *D_80045930[s_3->idx].v;', 'b = *((Vec3 *)(unsigned long)D_80045930[s_3->idx].v);')
    if name == 'func_8010B918':
        text = text.replace('typedef struct { char pad0[8]; T *t; } H;',
                            'typedef struct { char pad0[8]; u32 t; } H;')
        text = text.replace('typedef struct { char pad0[8]; T *transform; } H;',
                            'typedef struct { char pad0[8]; u32 transform; } H;')
        text = text.replace('typedef struct Node { struct Node *next; struct Node *prev; Ent *entry; } Node;',
                            'typedef struct Node { u32 next; u32 prev; u32 entry; } Node;')
        text = text.replace('Obj *obj; } Ent;', 'u32 obj; } Ent;')
        text = text.replace('Obj *object; } Ent;', 'u32 object; } Ent;')
        text = text.replace('typedef struct Node { struct Node *next; struct Node *prev; Ent *ent; } Node;',
                            'typedef struct Node { u32 next; u32 prev; u32 ent; } Node;')
        text = text.replace('extern H *D_8004EC90[];', 'extern unsigned int D_8004EC90[];')
        text = text.replace('extern Node **D_8002D494;', 'extern unsigned int D_8002D494;')
        text = text.replace('if (D_8002D494 != 0) {\n        for (node = *D_8002D494; node != 0; node = node->next) {',
            'if (D_8002D494 != 0) {\n        node = (Node *)(unsigned long)*(u32 *)(unsigned long)D_8002D494;\n        for (; node != 0; node = (Node *)(unsigned long)node->next) {')
        text = text.replace('for (listNode = *D_8002D494; listNode != 0; listNode = listNode->next) {',
            'listNode = (Node *)(unsigned long)*(u32 *)(unsigned long)D_8002D494;\n        for (; listNode != 0; listNode = (Node *)(unsigned long)listNode->next) {')
        text = text.replace('ent = node->ent;', 'ent = (Ent *)(unsigned long)node->ent;')
        text = text.replace('entry = listNode->entry;', 'entry = (Ent *)(unsigned long)listNode->entry;')
        text = text.replace('obj = ent->obj;', 'obj = (Obj *)(unsigned long)ent->obj;')
        text = text.replace('object = entry->object;', 'object = (Obj *)(unsigned long)entry->object;')
        text = text.replace('T *t = D_8004EC90[ent->idx]->t;',
            'T *t = (T *)(unsigned long)((H *)(unsigned long)D_8004EC90[ent->idx])->t;')
        text = text.replace('T *transform = D_8004EC90[entry->slotIndex]->transform;',
            'T *transform = (T *)(unsigned long)((H *)(unsigned long)D_8004EC90[entry->slotIndex])->transform;')
    if name == 'func_80246720':
        text = text.replace('typedef struct { s16 time; s16 sound; void (*fn)(void); s32 pad; } Ent;',
                            'typedef struct { s16 time; s16 sound; u32 fn; s32 pad; } Ent;')
        text = text.replace('typedef struct { s16 count; s16 pad; Ent *ents; } Tbl;',
                            'typedef struct { s16 count; s16 pad; u32 ents; } Tbl;')
        text = text.replace('typedef struct { Tbl *tbl; u8 pad[0x34]; } Anim;',
                            'typedef struct { u32 tbl; u8 pad[0x34]; } Anim;')
        text = text.replace('  Anim *anims; u8 p2[4];', '  u32 anims; u8 p2[4];')
        text = text.replace('Tbl *tbl = obj->anims[obj->ids[i]].tbl;',
            'Tbl *tbl = (Tbl *)(unsigned long)((Anim *)(unsigned long)obj->anims)[obj->ids[i]].tbl;')
        text = text.replace('Ent *ent = &tbl->ents[obj->next[i]];',
            'Ent *ent = &((Ent *)(unsigned long)tbl->ents)[obj->next[i]];')
        text = text.replace('Ent *event = &tbl->ents[obj->next[i]];',
            'Ent *event = &((Ent *)(unsigned long)tbl->ents)[obj->next[i]];')
        text = text.replace('event->fn();', '((void (*)(void))(unsigned long)event->fn)();')
        text = text.replace('ent->fn();', '((void (*)(void))(unsigned long)ent->fn)();')
        text = text.replace('event->fn();', '((void (*)(void))(unsigned long)event->fn)();')
    if name == 'func_802685F4':
        text = text.replace('struct E { s32 modelData; struct O *object; void *config; };',
                            'struct E { s32 modelData; u32 object; u32 config; };')
        text = text.replace('o = D_80044EB0.slots[i].object;', 'o = (struct O *)(unsigned long)D_80044EB0.slots[i].object;')
        text = text.replace('struct E { s32 id; struct O *obj; s32 c; };',
                            'struct E { s32 id; unsigned int obj; s32 c; };')
        text = text.replace('o = D_80044EB0.ent[i].obj;',
                            'o = (struct O *)(unsigned long)D_80044EB0.ent[i].obj;')
    if name == 'func_80266F18':
        text = text.replace('    MotionEntry *entries;\n} MotionPlayer;', '    u32 entries;\n} MotionPlayer;')
        text = text.replace('entries = D_80075518.entries;',
                            'entries = (MotionEntry *)(unsigned long)D_80075518.entries;')
    if name == 'func_8023DD00':
        text = text.replace('typedef struct { u8 p0[8]; Link *link; u8 p1[0x1C]; void (*callback)(void); s16 seq; s16 loopMode; u8 p2[8]; } Anim;',
                            'typedef struct { u8 p0[8]; u32 link; u8 p1[0x1C]; u32 callback; s16 seq; s16 loopMode; u8 p2[8]; } Anim;')
        text = text.replace('typedef struct { u8 p0[8]; s16 *length; } Seq;',
                            'typedef struct { u8 p0[8]; u32 length; } Seq;')
        text = text.replace('anim->callback();', '((void (*)(void))(unsigned long)anim->callback)();')
        text = text.replace('s16 *seqLength = motions->seqs[seq].length;',
            's16 *seqLength = ((Seq *)(unsigned long)motions->seqs)[seq].length;')
        text = text.replace('s32 seq = motions->anims[motions->ids[i]].seq;',
            's32 seq = ((Anim *)(unsigned long)motions->anims)[motions->ids[i]].seq;')
        text = text.replace('s16 *len = motions->seqs[seq].len;',
            's16 *len = ((Seq *)(unsigned long)motions->seqs)[seq].len;')
        text = text.replace('func_8022F9D8(&motions->seqs[motions->anims[motions->ids[i]].seq]);',
            'func_8022F9D8(&((Seq *)(unsigned long)motions->seqs)[((Anim *)(unsigned long)motions->anims)[motions->ids[i]].seq]);')
        text = text.replace('void (*fn)(void);', 'u32 fn;')
        text = text.replace('u8 p0[8]; Link *link; u8 p1[0x1C];', 'u8 p0[8]; u32 link; u8 p1[0x1C];')
        text = text.replace('typedef struct { u8 p0[8]; s16 *len; } Seq;',
                            'typedef struct { u8 p0[8]; u32 len; } Seq;')
        text = text.replace('    Anim *anims;\n    Seq *seqs;', '    u32 anims;\n    u32 seqs;')
        text = text.replace('a->fn();', '((void (*)(void))(unsigned long)a->fn)();')
        text = text.replace('func_8022F9D8(&obj->seqs[obj->anims[obj->ids[i]].seq]);',
            'func_8022F9D8(&((Seq *)(unsigned long)obj->seqs)[((Anim *)(unsigned long)obj->anims)[obj->ids[i]].seq]);')
        text = text.replace('s32 seq = obj->anims[obj->ids[i]].seq;',
            's32 seq = ((Anim *)(unsigned long)obj->anims)[obj->ids[i]].seq;')
        text = text.replace('s16 *len = obj->seqs[seq].len;',
            's16 *len = (s16 *)(unsigned long)((Seq *)(unsigned long)obj->seqs)[seq].len;')
        text = text.replace('Link *link = a->link;', 'Link *link = (Link *)(unsigned long)a->link;')
    if name == 'func_80266D74':
        text = text.replace('extern s32 **D_80030C58;\nextern s32 **D_80030C5C;',
            '''extern unsigned int D_80030C58;
extern unsigned int D_80030C5C;
static s32 pc66d_head(unsigned int base, s32 idx) {
    unsigned int p = *(unsigned int *)(unsigned long)(base + (unsigned int)idx * 4U);
    if (!p) return 0;
    return (s32)*(unsigned int *)(unsigned long)p;
}''')
        text = text.replace('func_80266BA4(*D_80030C5C[D_8002D2B4], arg0, arg1);',
                            'func_80266BA4(pc66d_head(D_80030C5C, D_8002D2B4), arg0, arg1);')
        text = text.replace('func_80266BA4(*D_80030C5C[D_8002D2B4], flags, callback);',
                            'func_80266BA4(pc66d_head(D_80030C5C, D_8002D2B4), flags, callback);')
        text = text.replace('func_80266BA4(*D_80030C58[D_8002D2B4], arg0, arg1);',
                            'func_80266BA4(pc66d_head(D_80030C58, D_8002D2B4), arg0, arg1);')
        text = text.replace('func_80266BA4(*D_80030C58[D_8002D2B4], flags, callback);',
                            'func_80266BA4(pc66d_head(D_80030C58, D_8002D2B4), flags, callback);')
    if name == 'func_80242BDC':
        text = text.replace('s32 (*check)(O80242BDC *);', 'u32 check;')
        text = text.replace('S80242BDC *unk84; S80242BDC *unk88;', 'u32 unk84; u32 unk88;')
        text = text.replace('M80242BDC *model; E80242BDC *ent;', 'u32 model; u32 ent;')
        text = text.replace('E80242BDC *e = o->ent;', 'E80242BDC *e = (E80242BDC *)(unsigned long)o->ent;')
        text = text.replace('M80242BDC *m = o->model;', 'M80242BDC *m = (M80242BDC *)(unsigned long)o->model;')
        text = text.replace('m->unk84->', '((S80242BDC *)(unsigned long)m->unk84)->')
        text = text.replace('m->unk88->', '((S80242BDC *)(unsigned long)m->unk88)->')
        text = text.replace('model->unk88->', '((S80242BDC *)(unsigned long)model->unk88)->')
        text = text.replace('model->unk84->', '((S80242BDC *)(unsigned long)model->unk84)->')
        text = text.replace('e->check(', '((s32 (*)(O80242BDC *))(unsigned long)e->check)(')
        text = text.replace('trigger->check(', '((s32 (*)(O80242BDC *))(unsigned long)trigger->check)(')
    if name == 'func_802BC4F0':
        text = text.replace('AimEntry *entries;', 'u32 entries;')
        text = text.replace('state->entries[', '((AimEntry *)(unsigned long)state->entries)[')
        text = text.replace('Entry_802BC4F0 *entries;', 'u32 entries;')
        text = text.replace('Ent802BC8F0 *entries;', 'u32 entries;')
        text = text.replace('arg2->entries[', '((Entry_802BC4F0 *)(unsigned long)arg2->entries)[')
    if name == 'func_802BC8F0':
        text = text.replace('D_80075518.entries[', '((Ent802BC8F0 *)(unsigned long)D_80075518.entries)[')
        text = text.replace('typedef struct { s16 ids[2]; u16 level; u8 pad6[0x2A]; Ent802BC8F0 *ents; } S80075518;',
                            'typedef struct { s16 ids[2]; u16 level; u8 pad6[0x2A]; u32 ents; } S80075518;')
        text = text.replace('D_80075518.ents[', '((Ent802BC8F0 *)(unsigned long)D_80075518.ents)[')
    if name == 'func_802BC2F4':
        text = text.replace('E2F4 *entries;', 'u32 entries;')
        text = text.replace('D_80075518.entries[idx]', '((E2F4 *)(unsigned long)D_80075518.entries)[idx]')
        text = text.replace('D_80075518.entries[entryIndex]', '((E2F4 *)(unsigned long)D_80075518.entries)[entryIndex]')
    if name == 'func_802BCA28':
        text = text.replace('Obj802BCA28 *entries;', 'u32 entries;')
        text = text.replace('D_80075518.entries->ents[', '((Obj802BCA28 *)(unsigned long)D_80075518.entries)->ents[')
        text = text.replace('Obj802BCA28 *unk44;', 'u32 unk44;')
        text = text.replace('D_80075518.unk44->', '((Obj802BCA28 *)(unsigned long)D_80075518.unk44)->')
    if name == 'func_802BCB58':
        text = text.replace('E2BCB58 *ents;', 'u32 ents;')
        text = text.replace('&D_80075518.ents[i]', '&((E2BCB58 *)(unsigned long)D_80075518.ents)[i]')
        text = text.replace('D_80075518.ents[i].', '((E2BCB58 *)(unsigned long)D_80075518.ents)[i].')
    if name == 'func_802BD70C':
        text = text.replace('typedef struct { void *active; u8 pad4[0x10]; u16 flags; s16 touched; u8 pad18[0x40]; } Collider;',
                            'typedef struct { u32 active; u8 pad4[0x10]; u16 flags; s16 touched; u8 pad18[0x40]; } Collider;')
        text = text.replace('typedef struct { u8 pad0[0x2C]; Collider *entries; } ColliderSet;',
                            'typedef struct { u8 pad0[0x2C]; u32 entries; } ColliderSet;')
        text = text.replace('typedef struct { u8 pad0[0x24]; void (*touch)(Actor *, s32); } ActorClass;',
                            'typedef struct { u8 pad0[0x24]; u32 touch; } ActorClass;')
        text = text.replace('struct Actor { u8 pad0[0xC]; ActorClass *cls; };',
                            'struct Actor { u8 pad0[0xC]; u32 cls; };')
        text = text.replace('typedef struct { u8 pad0[0x1C]; Plane *planes; } Model;',
                            'typedef struct { u8 pad0[0x1C]; u32 planes; } Model;')
        text = text.replace('    Model *model;\n    u8 pad68[0x16];', '    u32 model;\n    u8 pad68[0x16];')
        text = text.replace('    u8 pad80[8];\n    Actor *actor;', '    u8 pad80[8];\n    u32 actor;')
        text = text.replace('typedef struct { Model *model; Object *object; Face *face; } Candidate;',
                            'typedef struct { u32 model; u32 object; u32 face; } Candidate;')
        text = text.replace('typedef struct { u8 pad0[4]; s16 index; u8 pad6[0x2A]; Surface *surfaces; } World;',
                            'typedef struct { u8 pad0[4]; s16 index; u8 pad6[0x2A]; u32 surfaces; } World;')
        text = text.replace('D_800453D8.entries[i]', '((Collider *)(unsigned long)D_800453D8.entries)[i]')
        text = text.replace('cls = entryObj->actor->cls;', 'cls = (ActorClass *)(unsigned long)((Actor *)(unsigned long)entryObj->actor)->cls;')
        text = text.replace('cls = obj->actor->cls;', 'cls = (ActorClass *)(unsigned long)((Actor *)(unsigned long)obj->actor)->cls;')
        text = text.replace('obj = D_8005EA80[n].object;', 'obj = (Object *)(unsigned long)D_8005EA80[n].object;')
        text = text.replace('D_8005EA80[n].object->', '((Object *)(unsigned long)D_8005EA80[n].object)->')
        text = text.replace('plane = &D_80061A10->planes[D_8005EA80[entry].face->plane];',
            'plane = &((Plane *)(unsigned long)D_80061A10->planes)[((Face *)(unsigned long)D_8005EA80[entry].face)->plane];')
        text = text.replace('D_8005EA80[entry].object->', '((Object *)(unsigned long)D_8005EA80[entry].object)->')
        text = text.replace('D_8005EA80[entry].face->', '((Face *)(unsigned long)D_8005EA80[entry].face)->')
        text = text.replace('D_8005EA80[n].face->', '((Face *)(unsigned long)D_8005EA80[n].face)->')
        text = text.replace('D_80061A10 = D_8005EA80[n].model;', 'D_80061A10 = (Model *)(unsigned long)D_8005EA80[n].model;')
        text = text.replace('plane = &D_80061A10->planes[((Face *)(unsigned long)D_8005EA80[n].face)->plane];',
            'plane = &((Plane *)(unsigned long)D_80061A10->planes)[((Face *)(unsigned long)D_8005EA80[n].face)->plane];')
        text = text.replace('D_80075518.surfaces[D_80075518.index].flags',
                            '((Surface *)(unsigned long)D_80075518.surfaces)[D_80075518.index].flags')
    if name == 'func_802BA800':
        text = text.replace('typedef struct { u8 pad0[0x18]; s16 *verts; NormBA800 *norms; IdxBA800 *idx; } MeshBA800;',
                            'typedef struct { u8 pad0[0x18]; u32 verts; u32 norms; u32 idx; } MeshBA800;')
        text = text.replace('typedef struct { u8 pad0[0x18]; s16 *verts; NormBA800 *planes; IdxBA800 *vertexIndices; } MeshBA800;',
                            'typedef struct { u8 pad0[0x18]; u32 verts; u32 planes; u32 vertexIndices; } MeshBA800;')
        text = text.replace('normal = &D_80061A10->planes[face->planeIndex];',
                            'normal = &((NormBA800 *)(unsigned long)D_80061A10->planes)[face->planeIndex];')
        text = text.replace('edgeEnd = &D_80061A10->vertexIndices[face->firstVertex];',
                            'edgeEnd = &((IdxBA800 *)(unsigned long)D_80061A10->vertexIndices)[face->firstVertex];')
        text = text.replace('edgeStart = &D_80061A10->vertexIndices[face->firstVertex];',
                            'edgeStart = &((IdxBA800 *)(unsigned long)D_80061A10->vertexIndices)[face->firstVertex];')
        text = text.replace('    verts = D_80061A10->verts;',
                            '    verts = (s16 *)(unsigned long)D_80061A10->verts;')
        text = text.replace('n = &D_80061A10->norms[face->normal];',
                            'n = &((NormBA800 *)(unsigned long)D_80061A10->norms)[face->normal];')
        text = text.replace('edgeEnd = &D_80061A10->idx[face->first];',
                            'edgeEnd = &((IdxBA800 *)(unsigned long)D_80061A10->idx)[face->first];')
        text = text.replace('edgeStart = &D_80061A10->idx[face->first];',
                            'edgeStart = &((IdxBA800 *)(unsigned long)D_80061A10->idx)[face->first];')
        text = text.replace('    n = &D_80061A10->norms[poly->normal];',
                            '    n = &((NormBA800 *)(unsigned long)D_80061A10->norms)[poly->normal];')
        text = text.replace('        cur = &D_80061A10->idx[poly->first];',
                            '        cur = &((IdxBA800 *)(unsigned long)D_80061A10->idx)[poly->first];')
        text = text.replace('        prev = &D_80061A10->idx[poly->first];',
                            '        prev = &((IdxBA800 *)(unsigned long)D_80061A10->idx)[poly->first];')
    if name == 'func_802BE2D0':
        text = text.replace('typedef struct { s32 id; u8 *obj; u8 *data; } Slot802BE2D0;',
                            'typedef struct { s32 id; u32 obj; u32 data; } Slot802BE2D0;')
        text = text.replace('D_8004DF50[p->slots[i].data[2]]',
                            'D_8004DF50[((u8 *)(unsigned long)p->slots[i].data)[2]]')
    if name == 'func_802BAF28':
        text = text.replace('  FaceIndex *heights;\n  Vertex *vertices;\n  FaceIndex *faces;',
                            '  u32 heights;\n  u32 vertices;\n  u32 faces;')
        text = text.replace('  ObjectType *type;\n} Object;', '  u32 type;\n} Object;')
        text = text.replace('  Mesh *mesh;\n  Object *object;\n  Region *region;\n} Entry;',
                            '  u32 mesh;\n  u32 object;\n  u32 region;\n} Entry;')
        text = text.replace('  Scene *scenes;\n} SceneState;', '  u32 scenes;\n} SceneState;')
        text = text.replace('D_80075518.scenes[D_80075518.index]',
                            '((Scene *)(unsigned long)D_80075518.scenes)[D_80075518.index]')
        text = text.replace('mesh = owner->entries[i].mesh;',
                            'mesh = (Mesh *)(unsigned long)owner->entries[i].mesh;')
        text = text.replace('region = owner->entries[i].region;',
                            'region = (Region *)(unsigned long)owner->entries[i].region;')
        text = text.replace('vertex = &mesh->vertices[region->vertex];',
                            'vertex = &((Vertex *)(unsigned long)mesh->vertices)[region->vertex];')
        text = text.replace('value = owner->entries[i].object;',
                            'value = (void *)(unsigned long)owner->entries[i].object;')
        text = text.replace('value = ((Object *)value)->type;',
                            'value = (void *)(unsigned long)((Object *)value)->type;')
        text = text.replace('transform(&transformed, &localPos, owner->entries[i].object->matrix);',
                            'transform(&transformed, &localPos, ((Object *)(unsigned long)owner->entries[i].object)->matrix);')
        text = text.replace('transform(&transformed, &local, owner->entries[i].object->matrix);',
                            'transform(&transformed, &local, ((Object *)(unsigned long)owner->entries[i].object)->matrix);')
        text = text.replace('faces = &D_80061A10->faces[region->firstFace];',
                            'faces = &((FaceIndex *)(unsigned long)D_80061A10->faces)[region->firstFace];')
        text = text.replace('heights = D_80061A10->heights;',
                            'heights = (FaceIndex *)(unsigned long)D_80061A10->heights;')
        text = text.replace('object = owner->entries[i].object;',
                            'object = (Object *)(unsigned long)owner->entries[i].object;')
    if name == 'func_802CB828':
        text = text.replace('  Pt802CB828 *pts;\n} Mdl802CB828;', '  u32 pts;\n} Mdl802CB828;')
        text = text.replace('  Mdl802CB828 *mdl;\n  Obj802CB828 *obj;\n  Node802CB828 *node;\n} Ent802CB828;',
                            '  u32 mdl;\n  u32 obj;\n  u32 node;\n} Ent802CB828;')
        text = text.replace('D_80044EB0.e[i].mdl == ((Mdl802CB828 *) (-1))',
                            'D_80044EB0.e[i].mdl == 0xFFFFFFFFu')
        text = text.replace('D_80044EB0.e[i].node == NULL', 'D_80044EB0.e[i].node == 0')
        text = text.replace('D_80044EB0.e[i].obj == NULL', 'D_80044EB0.e[i].obj == 0')
        text = text.replace('D_80044EB0.e[i].obj->m88',
                            '((Obj802CB828 *)(unsigned long)D_80044EB0.e[i].obj)->m88')
        text = text.replace('p = &D_80044EB0.e[i].mdl->pts[D_80044EB0.e[i].node->idx];',
                            'p = &((Pt802CB828 *)(unsigned long)((Mdl802CB828 *)(unsigned long)D_80044EB0.e[i].mdl)->pts)[((Node802CB828 *)(unsigned long)D_80044EB0.e[i].node)->idx];')
        text = text.replace('D_80061A10 = D_80044EB0.e[i].mdl;',
                            'D_80061A10 = (Mdl802CB828 *)(unsigned long)D_80044EB0.e[i].mdl;')
        text = text.replace('y = p->y * D_80044EB0.e[i].obj->scale;',
                            'y = p->y * ((Obj802CB828 *)(unsigned long)D_80044EB0.e[i].obj)->scale;')
    if name == 'func_802CBD70':
        text = text.replace('typedef struct { u8 pad0[0x1C]; Vt *verts; } Mdl;',
                            'typedef struct { u8 pad0[0x1C]; u32 verts; } Mdl;')
        text = text.replace('typedef struct { Mdl *mdl; Obj *obj; Pt *pt; } Ent;',
                            'typedef struct { u32 mdl; u32 obj; u32 pt; } Ent;')
        text = text.replace('object = contacts->ent[i].obj;', 'object = (Obj *)(unsigned long)contacts->ent[i].obj;')
        text = text.replace('Vt *vp = model->verts + pt->idx;', 'Vt *vp = ((Vt *)(unsigned long)model->verts) + pt->idx;')
        text = text.replace('v = &model->verts[pt->idx];', 'v = &((Vt *)(unsigned long)model->verts)[pt->idx];')
        text = text.replace('mdl = s->ent[i].mdl;', 'mdl = (Mdl *)(unsigned long)s->ent[i].mdl;')
        text = text.replace('pt = s->ent[i].pt;', 'pt = (Pt *)(unsigned long)s->ent[i].pt;')
        text = text.replace('obj = s->ent[i].obj;', 'obj = (Obj *)(unsigned long)s->ent[i].obj;')
        text = text.replace('Vt *vp = mdl->verts + pt->idx;',
                            'Vt *vp = ((Vt *)(unsigned long)mdl->verts) + pt->idx;')
        text = text.replace('v = &mdl->verts[pt->idx];',
                            'v = &((Vt *)(unsigned long)mdl->verts)[pt->idx];')
        text = text.replace('contacts->ent[i].obj->m', '((Obj *)(unsigned long)contacts->ent[i].obj)->m')
        text = text.replace('applyMat(&vec, v, s->ent[i].obj->m);',
                            'applyMat(&vec, v, ((Obj *)(unsigned long)s->ent[i].obj)->m);')
    if name == 'func_802C413C':
        text = text.replace('typedef struct { u8 pad0[0x30]; Anim *anim; } Actor;',
                            'typedef struct { u8 pad0[0x30]; u32 anim; } Actor;')
        text = text.replace('D_80075518.anim->', '((Anim *)(unsigned long)D_80075518.anim)->')
    if name == 'func_802D10F0':
        text = text.replace('typedef struct { char pad[0x20]; Inner *p; char pad2[0x4]; } Ent;',
                            'typedef struct { char pad[0x20]; u32 p; char pad2[0x4]; } Ent;')
        text = text.replace('typedef struct { char pad[0x20]; Inner *model; char pad2[0x4]; } Ent;',
                            'typedef struct { char pad[0x20]; u32 model; char pad2[0x4]; } Ent;')
        text = text.replace('D_8007BEF0[entryIndex].model->', '((Inner *)(unsigned long)D_8007BEF0[entryIndex].model)->')
        text = text.replace('D_8007BEF0[entryIndex].p->f3E',
                            '((Inner *)(unsigned long)D_8007BEF0[entryIndex].p)->f3E')
        text = text.replace('D_8007BEF0[arg0].p->f3E',
                            '((Inner *)(unsigned long)D_8007BEF0[arg0].p)->f3E')
    if name == 'func_8023A208':
        text = text.replace('    u8 *unk40;', '    u32 unk40;')
        text = text.replace('    u8 *block2Data;', '    u32 block2Data;')
        text = text.replace('    u8 *block3Data;', '    u32 block3Data;')
        text = text.replace('    u8 *block4Data;', '    u32 block4Data;')
        text = text.replace('func_80104EC4(package->block4Data, size4, 1, stream);',
                            'func_80104EC4((void *)(unsigned long)package->block4Data, size4, 1, stream);')
        text = text.replace('pkg->headerC', 'pkg->unkC')
        text = text.replace('package->headerC', 'package->unkC')
        text = text.replace('pkg->headerE', 'pkg->unkE')
        text = text.replace('package->headerE', 'package->unkE')
        text = text.replace('pkg->header12', 'pkg->unk12')
        text = text.replace('package->header12', 'package->unk12')
        text = text.replace('    u8 pad00[8];\n    void *result;\n} LoadObjectA208;',
                            '    u8 pad00[8];\n    u32 result;\n} LoadObjectA208;')
        text = text.replace('    u8 *unk40;\n    u8 *unk44;\n    u8 *unk48;\n    u8 *unk4C;\n} PackageA208;',
                            '    u32 unk40;\n    u32 unk44;\n    u32 unk48;\n    u32 unk4C;\n} PackageA208;')
        text = text.replace('    void *tlut;\n    void *image;\n} TextureA208;',
                            '    u32 tlut;\n    u32 image;\n} TextureA208;')
        text = text.replace('pkg->unk40 = ptr;', 'pkg->unk40 = (u32)(unsigned long)ptr;')
        text = text.replace('pkg->block1Data = ptr;', 'pkg->unk40 = (u32)(unsigned long)ptr;')
        text = text.replace('package->block1Data = ptr;', 'package->unk40 = ptr;')
        text = text.replace('pkg->unk44 = ptr;', 'pkg->unk44 = (u32)(unsigned long)ptr;')
        text = text.replace('pkg->unk48 = ptr;', 'pkg->unk48 = (u32)(unsigned long)ptr;')
        text = text.replace('pkg->unk4C = ptr;', 'pkg->unk4C = (u32)(unsigned long)ptr;')
        text = text.replace('func_80104EC4(pkg->unk4C, size4, 1, handle);',
                            'func_80104EC4((void *)(unsigned long)pkg->unk4C, size4, 1, handle);')
        text = text.replace('arg0->result = pkg;', 'arg0->result = (u32)(unsigned long)pkg;')
    if name == 'func_80222D10':
        text = text.replace('u32 maskt : 8; void *pal; void *image; } LTex;',
                            'u32 maskt : 8; u32 pal; u32 image; } LTex;')
    if name == 'func_80228A8C':
        text = text.replace('framePixels = D_8002C114[(D_8002C240 + 1) % 2];', 'framePixels = (u16 *)(unsigned long)D_8002C114[(D_8002C240 + 1) % 2];')
        text = text.replace('typedef struct { s32 pad; Ent8A *ent; } Mid8A;',
                            'typedef struct { s32 pad; u32 ent; } Mid8A;')
        text = text.replace('typedef struct { s32 pad; Mid8A *mid; } Root8A;',
                            'typedef struct { s32 pad; u32 mid; } Root8A;')
        text = text.replace('extern u16 *D_8002C114[];', 'extern u32 D_8002C114[];')
        text = text.replace('src = D_8002C114[(D_8002C240 + 1) % 2];',
                            'src = (u16 *)(unsigned long)D_8002C114[(D_8002C240 + 1) % 2];')
        text = text.replace('func_80229470(D_80059648->mid);',
                            'func_80229470((Mid8A *)(unsigned long)D_80059648->mid);')
        text = text.replace('*dst++ = *src++ | 1;',
                            '*dst++ = (u16)__builtin_bswap16((u16)(*src++ | 1));')
        text = text.replace('D_80059648->mid->ent->flags |= 0x80;',
                            '((Ent8A *)(unsigned long)((Mid8A *)(unsigned long)D_80059648->mid)->ent)->flags |= 0x80;')
    if name == 'func_8025FD6C':
        text = text.replace('    char *names[6];', '    u32 names[6];')
        text = text.replace('name = D_800309F0[arg0].names[D_8007DC06];',
                            'name = (char *)(unsigned long)D_800309F0[arg0].names[D_8007DC06];')
        text = text.replace('name = D_800309F0[levelId].names[D_8007DC06];',
                            'name = (char *)(unsigned long)D_800309F0[levelId].names[D_8007DC06];')
    if name == 'func_802296C4':
        text = text.replace('typedef struct {\n    void *ptr;\n    u32 type;\n} Val;',
                            'typedef struct {\n    u32 ptr;\n    u32 type;\n} Val;')
    if name == 'func_8022A3B4':
        text = text.replace('    char **choices;\n} TextValue;', '    u32 choices;\n} TextValue;')
        text = text.replace('    char *format[6];', '    u32 format[6];')
        text = text.replace('\n    TextValue *value;\n    u8 pad2[8];', '\n    u32 value;\n    u8 pad2[8];')
        text = text.replace('    struct TextLine *next;', '    u32 next;')
        text = text.replace('extern u8 *D_8002D180[];', 'extern u32 D_8002D180[];')
        text = text.replace('u8 *font = D_8002D180[line->font];',
                            'u8 *font = (u8 *)(unsigned long)D_8002D180[line->font];')
        text = text.replace('(u8 *)line->format[D_8007DB78[0x8E]]',
                            '(u8 *)(unsigned long)line->format[D_8007DB78[0x8E]]')
        text = text.replace('line->format[D_8007DB78[0x8E]]',
                            '(char *)(unsigned long)line->format[D_8007DB78[0x8E]]')
        text = text.replace('line->format[lang]',
                            '(char *)(unsigned long)line->format[lang]')
        text = text.replace('value = line->value;',
                            'value = (TextValue *)(unsigned long)line->value;')
        text = text.replace('if (value->choices != NULL)',
                            'if (value->choices != 0)')
        text = text.replace('value->choices[(s32)number * 6 + lang]',
                            '(char *)(unsigned long)((u32 *)(unsigned long)value->choices)[(s32)number * 6 + lang]')
        text = text.replace('value->choices[(s32)number]',
                            '(char *)(unsigned long)((u32 *)(unsigned long)value->choices)[(s32)number]')
        text = text.replace('line = line->next;',
                            'line = (TextLine *)(unsigned long)line->next;')
    if name == 'func_8022A984':
        text = text.replace('    s32 image[6];', '    u32 image[6];')
        text = text.replace('    struct TextLine *next;', '    u32 next;')
        text = text.replace('extern u8 *D_8002D180[];', 'extern u32 D_8002D180[];')
        text = text.replace('    u8 **fontTable;', '    u32 *fontTable;')
        text = text.replace('font = fontTable[line->font];',
                            'font = (u8 *)(unsigned long)fontTable[line->font];')
        text = text.replace('line->image[D_8007DB78.language]',
                            '(u8 *)(unsigned long)line->image[D_8007DB78.language]')
        text = text.replace('line = line->next;',
                            'line = (TextLine *)(unsigned long)line->next;')
    if name == 'func_8022A7EC':
        text = text.replace('    void *data;\n  void *pal;', '    u32 data;\n  u32 pal;')
        text = text.replace('  SprImg *img;\n  struct SprNode *next;', '  u32 img;\n  u32 next;')
        pass  # replaced by two-line pattern above
        text = text.replace('    SprImg *img;', '    u32 img;')
        text = text.replace('    struct SprNode *next;', '    u32 next;')
        text = text.replace('img = node->img;', 'img = (SprImg *)(unsigned long)node->img;')
        text = text.replace('if (img->data != NULL)', 'if (img->data != 0)')
        text = text.replace('img->data, (img->flags & 1) ? (img->pal) : (NULL),',
                            '(void *)(unsigned long)img->data, (img->flags & 1) ? (void *)(unsigned long)img->pal : NULL,')
        text = text.replace('node = node->next;', 'node = (SprNode *)(unsigned long)node->next;')
    if name == 'func_80229BF8':
        text = text.replace('Node9BF8 *stack[10];', 'u32 stack[10];')
        text = text.replace('Node9BF8 *cur;', 'u32 cur;')
        text = text.replace('Node9BF8 *next;', 'u32 next;')
        text = text.replace('typedef struct { Node9BF8 *stack[10]; Node9BF8 *cur; u8 unk2C[4]; Node9BF8 *next; s16 sp; u16 flags; s16 alpha; } Obj9BF8;',
                            'typedef struct { u32 stack[10]; u32 cur; u8 unk2C[4]; u32 next; s16 sp; u16 flags; s16 alpha; } Obj9BF8;')
        text = text.replace('Node9BF8 *n = o->next;', 'Node9BF8 *n = (Node9BF8 *)(unsigned long)o->next;')
        text = text.replace('o->cur = n;', 'o->cur = (u32)(unsigned long)n;')
        text = text.replace('Node9BF8 *node = o->cur;', 'Node9BF8 *node = (Node9BF8 *)(unsigned long)o->cur;')
        text = text.replace('node = o->next;', 'node = (Node9BF8 *)(unsigned long)o->next;')
    if name == 'func_80229EDC':
        text = text.replace('struct N *next;', 'u32 next;')
        text = text.replace('    struct N *next;', '    u32 next;')
        text = text.replace('    N *first;', '    u32 first;')
        text = text.replace('arg1 = arg1->next;', 'arg1 = (N *)(unsigned long)arg1->next;')
        text = text.replace('arg1 = arg0->first;', 'arg1 = (N *)(unsigned long)arg0->first;')
    if name == 'func_8022954C':
        text = text.replace('void (*pageCancelFn)(void) = *(void (**)(void))(*(char **)((char *)menuState + 0x28) + 0x24);',
            'void (*pageCancelFn)(void) = (void (*)(void))(unsigned long)*(u32 *)((unsigned long)*(u32 *)((char *)menuState + 0x28) + 0x24);')
        text = text.replace('    void (*fn)(void) = *(void (**)(void))(*(char **)((char *)arg0 + 0x28) + 0x24);',
                            '    void (*fn)(void) = (void (*)(void))(unsigned long)*(u32 *)(unsigned long)(*(u32 *)((char *)arg0 + 0x28) + 0x24);')
    if name == 'func_8022961C':
        text = text.replace('fn = *(void (**)(void *))((char *)arg1 + 0x2C);',
            'fn = (void (*)(void *))(unsigned long)*(u32 *)((char *)arg1 + 0x2C);')
        text = text.replace('    fn = *(void (**)(void *))((char *)arg1 + 0x2C);',
                            '    fn = (void (*)(void *))(unsigned long)*(u32 *)((char *)arg1 + 0x2C);')
    if name == 'func_80109318':
        text = text.replace('entry->idRemap1(soundId)', '((s16 (*)(s16))(unsigned long)entry->idRemap1)(soundId)')
        text = text.replace('entry->idRemap2(soundId)', '((s16 (*)(s16))(unsigned long)entry->idRemap2)(soundId)')
        text = text.replace('SoundIdRemap idRemap1; SoundIdRemap idRemap2;', 'u32 idRemap1; u32 idRemap2;')
        text = text.replace('typedef struct { s32 unk0; Cb80109318 cb1; Cb80109318 cb2; } E80109318;',
                            'typedef struct { s32 unk0; u32 cb1; u32 cb2; } E80109318;')
        text = text.replace('            arg0 = e->cb1(arg0);',
                            '            arg0 = ((Cb80109318)(unsigned long)e->cb1)(arg0);')
        text = text.replace('            arg0 = e->cb2(arg0);',
                            '            arg0 = ((Cb80109318)(unsigned long)e->cb2)(arg0);')
    if name == 'func_80108EEC':
        text = text.replace('D_80044EB0.ent[i].object->', '((Obj *)(unsigned long)D_80044EB0.ent[i].object)->')
        text = text.replace('typedef struct { u8 pad0[0x1C]; u8 *unk1C; } Dat;',
                            'typedef struct { u8 pad0[0x1C]; u32 unk1C; } Dat;')
        text = text.replace('typedef struct { u8 pad0[0x1C]; u8 *data1C; } Dat;',
                            'typedef struct { u8 pad0[0x1C]; u32 data1C; } Dat;')
        text = text.replace('typedef struct { Dat *modelData; Obj *object; Cfg *unk8; } Ent;',
                            'typedef struct { u32 modelData; u32 object; u32 unk8; } Ent;')
        text = text.replace('typedef struct { u8 pad0[0xC]; u8 *unkC; } Sub;',
                            'typedef struct { u8 pad0[0xC]; u32 unkC; } Sub;')
        text = text.replace('s32 unk80; u8 pad84[4]; Sub *unk88; } Obj;',
                            's32 unk80; u8 pad84[4]; u32 unk88; } Obj;')
        text = text.replace('typedef struct { Dat *unk0; Obj *unk4; Cfg *unk8; } Ent;',
                            'typedef struct { u32 unk0; u32 unk4; u32 unk8; } Ent;')
        text = text.replace('if (D_80044EB0.ent[i].unk0 == (Dat *)-1)',
                            'if (D_80044EB0.ent[i].unk0 == 0xFFFFFFFFu)')
        text = text.replace('if (D_80044EB0.ent[i].modelData == (Dat *)-1)',
                            'if (D_80044EB0.ent[i].modelData == 0xFFFFFFFFu)')
        text = text.replace('cfg = D_80044EB0.ent[i].unk8;', 'cfg = (Cfg *)(unsigned long)D_80044EB0.ent[i].unk8;')
        text = text.replace('D_80061A10 = D_80044EB0.ent[i].modelData;', 'D_80061A10 = (Dat *)(unsigned long)D_80044EB0.ent[i].modelData;')
        text = text.replace('c = D_80044EB0.ent[i].unk8;',
                            'c = (Cfg *)(unsigned long)D_80044EB0.ent[i].unk8;')
        text = text.replace('D_80061A10 = D_80044EB0.ent[i].unk0;',
                            'D_80061A10 = (Dat *)(unsigned long)D_80044EB0.ent[i].unk0;')
        text = text.replace('return bestObj->unk88->unkC[0x28];',
                            'return ((Sub *)(unsigned long)bestObj->unk88)->unkC[0x28];')
        text = text.replace('return ((Sub *)(unsigned long)bestObj->unk88)->unkC[0x28];',
                            'return ((u8 *)(unsigned long)((Sub *)(unsigned long)bestObj->unk88)->unkC)[0x28];')
        text = text.replace('a = D_80061A10->unk1C + c->unk8 * 16;',
                            'a = (u8 *)(unsigned long)D_80061A10->unk1C + c->unk8 * 16;')
        text = text.replace('b = D_80044EB0.ent[i].unk4;',
                            'b = (Obj *)(unsigned long)D_80044EB0.ent[i].unk4;')
        text = text.replace('if (b->unk88 == NULL)', 'if (b->unk88 == 0)')
        text = text.replace('D_80044EB0.ent[i].unk4->unk80',
                            '((Obj *)(unsigned long)D_80044EB0.ent[i].unk4)->unk80')
        text = text.replace('obj = D_80044EB0.ent[i].unk4;',
                            'obj = (Obj *)(unsigned long)D_80044EB0.ent[i].unk4;')
        text = text.replace('return obj->unk88->unkC[0x28];',
                            'return ((u8 *)(unsigned long)((Sub *)(unsigned long)obj->unk88)->unkC)[0x28];')
    if name == 'func_802217EC':
        text = text.replace('typedef struct { u16 w; u8 y; u8 h; void *image; } Glyph;',
                            'typedef struct { u16 w; u8 y; u8 h; u32 image; } Glyph;')
        text = text.replace('typedef struct { u16 width; u8 yOffset; u8 height; void *image; } Glyph;',
                            'typedef struct { u16 width; u8 yOffset; u8 height; u32 image; } Glyph;')
        text = text.replace('image = font->glyphs[glyphIndex].image;', 'image = (void *)(unsigned long)font->glyphs[glyphIndex].image;')
        text = text.replace('image = font->glyphs[ch].image;',
                            'image = (void *)(unsigned long)font->glyphs[ch].image;')
        text = text.replace('D_8002C260[font->u.head.is8bit != 0]',
                            'D_8002C260[(((*(u8 *)font) & 0x80) != 0)]')
    if name == 'func_80221614':
        text = text.replace('D_8002C260[*(s32 *)arg0 < zero_cmp]',
                            'D_8002C260[(((*(u8 *)arg0) & 0x80) != 0)]')
        text = text.replace('D_8002C260[*(s32 *)font < zero]',
                            'D_8002C260[(((*(u8 *)font) & 0x80) != 0)]')
    if name == 'func_80229840':
        text = text.replace('    void *unk_00;\n    u32 unk_04;\n    u8 unk_08[0x14];\n    f32 (*unk_1C)(f32);',
                            '    u32 unk_00;\n    u32 unk_04;\n    u8 unk_08[0x14];\n    u32 unk_1C;')
        text = text.replace('    void *destination;', '    u32 destination;')
        text = text.replace('    f32 (*transform)(f32);', '    u32 transform;')
        text = re.sub(r'\*(u8|s8|u16|s16|u32|s32|u64|s64|f32) \)item->destination', r'*(\1 *)(unsigned long)item->destination', text)
        text = text.replace('value = item->transform(value);', 'value = ((f32 (*)(f32))(unsigned long)item->transform)(value);')
        text = text.replace('if (arg0->unk_1C != NULL) value = arg0->unk_1C(value);',
                            'if (arg0->unk_1C != 0) value = ((f32 (*)(f32))(unsigned long)arg0->unk_1C)(value);')
        text = text.replace('*(u8 *)arg0->unk_00', '*(u8 *)(unsigned long)arg0->unk_00')
        text = text.replace('*(s8 *)arg0->unk_00', '*(s8 *)(unsigned long)arg0->unk_00')
        text = text.replace('*(u16 *)arg0->unk_00', '*(u16 *)(unsigned long)arg0->unk_00')
        text = text.replace('*(s16 *)arg0->unk_00', '*(s16 *)(unsigned long)arg0->unk_00')
        text = text.replace('*(u32 *)arg0->unk_00', '*(u32 *)(unsigned long)arg0->unk_00')
        text = text.replace('*(s32 *)arg0->unk_00', '*(s32 *)(unsigned long)arg0->unk_00')
        text = text.replace('*(u64 *)arg0->unk_00', '*(u64 *)(unsigned long)arg0->unk_00')
        text = text.replace('*(s64 *)arg0->unk_00', '*(s64 *)(unsigned long)arg0->unk_00')
        text = text.replace('*(f32 *)arg0->unk_00', '*(f32 *)(unsigned long)arg0->unk_00')
    if name == 'func_80229F98':
        text = text.replace('temp_v0 = (*(s32 (**)(s32 *))((s8 *)temp_s0 + 0x18));',
                            'temp_v0 = (s32 (*)(s32 *))(unsigned long)*(u32 *)((s8 *)temp_s0 + 0x18);')
        text = text.replace('temp_v0_2 = (*(s32 (**)(s32 *))((s8 *)temp_s0_2 + 0x18));',
                            'temp_v0_2 = (s32 (*)(s32 *))(unsigned long)*(u32 *)((s8 *)temp_s0_2 + 0x18);')
    if name == 'func_802DB324':
        text = text.replace('typedef struct { u8 pad00[0x28]; Style **style; u8 pad2C[0xC]; s16 id; } Item;',
                            'typedef struct { u8 pad00[0x28]; u32 style; u8 pad2C[0xC]; s16 id; } Item;')
        text = text.replace('color = (*menuItem->style)->color;',
                            'color = ((Style *)(unsigned long)*(u32 *)(unsigned long)menuItem->style)->color;')
        text = text.replace('color = (*arg0->style)->color;',
                            'color = ((Style *)(unsigned long)*(u32 *)(unsigned long)arg0->style)->color;')
    if name == 'func_80229AAC':
        text = text.replace('typedef struct N { char pad[0x34]; struct N *next; } N;',
                            'typedef struct N { char pad[0x34]; u32 next; } N;')
        text = text.replace('typedef struct H { int pad; N *head; N *tail; } H;',
                            'typedef struct H { int pad; u32 head; u32 tail; } H;')
        text = text.replace('for (p = a->head; p != 0 && p != a->tail; p = p->next) {',
                            'for (p = (N *)(unsigned long)a->head; p != 0 && (u32)(unsigned long)p != a->tail; p = (N *)(unsigned long)p->next) {')
    if name == 'func_802D3F68':
        text = text.replace('typedef struct { s32 p0,p1; O *object; s32 p3,p4; } T;', 'typedef struct { s32 p0,p1; u32 object; s32 p3,p4; } T;')
        text = text.replace('object=D_80045930[stepIn_in->idx].object;', 'object=(O *)(unsigned long)D_80045930[stepIn_in->idx].object;')
        text = text.replace('O *o; s32 p3,p4;', 'u32 o; s32 p3,p4;')
        text = text.replace('o=D_80045930[arg0_in_in->idx].o;',
                            'o=(O *)(unsigned long)D_80045930[arg0_in_in->idx].o;')
    if name == 'func_802D6340':
        text = text.replace('Cmd *(*handler)(Cmd *);', 'u32 handler;')
        text = text.replace('D_2188A0[D_8007BF58.unk36C->handlerIndex].handler(D_8007BF58.unk36C)',
            '((Cmd *(*)(Cmd *))(unsigned long)D_2188A0[D_8007BF58.unk36C->handlerIndex].handler)(D_8007BF58.unk36C)')
        text = text.replace('typedef struct { s32 unk0; Cmd *(*func)(Cmd *); } CmdEntry;',
                            'typedef struct { s32 unk0; u32 func; } CmdEntry;')
        text = text.replace('    u8 pad0[4]; s32 *unk4; u8 pad8[0x33C];',
                            '    u8 pad0[4]; u32 unk4; u8 pad8[0x33C];')
        text = text.replace('Cmd *unk36C;', 'u32 unk36C;')
        text = text.replace('D_2188A0[D_8007BF58.unk36C->type].func(D_8007BF58.unk36C)',
            '((Cmd *(*)(Cmd *))(unsigned long)D_2188A0[((Cmd *)(unsigned long)D_8007BF58.unk36C)->type].func)((Cmd *)(unsigned long)D_8007BF58.unk36C)')
        text = text.replace('*D_8007BF58.unk4', '*(s32 *)(unsigned long)D_8007BF58.unk4')
        text = text.replace('D_8007BF58.unk36C->', '((Cmd *)(unsigned long)D_8007BF58.unk36C)->')
    if name == 'func_802D1F64':
        text = text.replace('func_80104980(assetId, (s32)scriptBuffer, (s32)archive, (s32)&D_8004AE18);',
            'func_80104980(assetId, (s32)scriptBuffer, (s32)archive, (s32)&D_8004AE18);\n    { extern void pc_fixup_payload(void *, unsigned int); pc_fixup_payload(scriptBuffer, (unsigned int)func_80104BC0(archive, assetId)); }')
        text = text.replace('typedef struct { s32 *head; s32 *count; } Hd802D1F64;',
                            'typedef struct { unsigned int head; unsigned int count; } Hd802D1F64;')
        text = text.replace('*D_8007BF58.count', '*(s32 *)(unsigned long)D_8007BF58.count')
        text = text.replace('func_80104980(arg1, (s32)p, (s32)arg0, (s32)&D_8004AE18);',
            'func_80104980(arg1, (s32)p, (s32)arg0, (s32)&D_8004AE18);\n    { extern void pc_fixup_script(void *, unsigned int); pc_fixup_script(p, (unsigned int)func_80104BC0(arg0, arg1)); }')
    if name == 'func_802630C8':
        text = text.replace('CameraObject *object;', 'u32 object;')
        text = text.replace('D_80075518.object->', '((CameraObject *)(unsigned long)D_80075518.object)->')
    if name == 'func_80262ED8':
        text = text.replace('goto *D_0020DD40[cameraMode];', 'goto *dummy[cameraMode];')
        text = text.replace('static void *dummy[] = {&&Lcase0, &&Lcase1, &&Lcase2, &&Lcase3, &&Lcase4, &&Lcase5, &&Lcase6, &&Lcase7};',
                            'static void *dummy[] = {&&Lcase1, &&Lcase7, &&Lcase0, &&Lcase2, &&Lcase3, &&Lcase4, &&Lcase5, &&Lcase6};')
        text = text.replace('goto *D_0020DD40[mode];', 'goto *dummy[mode];')
    if name == 'func_802300F8':
        text = text.replace('    void *data;\n} Slot802300F8;', '    u32 data;\n} Slot802300F8;')
    if name == 'func_8023D030':
        text = text.replace('    u8 *rotKeys;\n    u8 *posKeys;\n    s32 *rotTable;\n    s32 *posTable;',
                            '    u32 rotKeys;\n    u32 posKeys;\n    u32 rotTable;\n    u32 posTable;')
        text = text.replace('typedef struct {\n    s32 unk0;\n    s32 unk4;\n    Track *track;\n} TrackRef;',
                            'typedef struct {\n    s32 unk0;\n    s32 unk4;\n    u32 track;\n} TrackRef;')
        text = text.replace('    Bone *bones;\n    TrackRef *tracks;', '    u32 bones;\n    u32 tracks;')
        text = text.replace('    Range *ranges;\n    Frame3C *frames;', '    u32 ranges;\n    u32 frames;')
        text = text.replace('arg1->bones[', '((Bone *)(unsigned long)arg1->bones)[')
        text = text.replace('arg1->tracks[', '((TrackRef *)(unsigned long)arg1->tracks)[')
        text = text.replace('track->rotTable[', '((s32 *)(unsigned long)track->rotTable)[')
        text = text.replace('track->posTable[', '((s32 *)(unsigned long)track->posTable)[')
        text = text.replace('animTrack->posTable[', '((s32 *)(unsigned long)animTrack->posTable)[')
        text = text.replace('animSet->bones[', '((Bone *)(unsigned long)animSet->bones)[')
        text = text.replace('animSet->tracks[', '((TrackRef *)(unsigned long)animSet->tracks)[')
        text = text.replace('skeleton->ranges[', '((Range *)(unsigned long)skeleton->ranges)[')
        text = text.replace('skeleton->frames[', '((Frame3C *)(unsigned long)skeleton->frames)[')
        text = text.replace('animTrack->rotTable[', '((s32 *)(unsigned long)animTrack->rotTable)[')
        text = text.replace('arg5->ranges[', '((Range *)(unsigned long)arg5->ranges)[')
        text = text.replace('arg5->frames[', '((Frame3C *)(unsigned long)arg5->frames)[')
    if name == 'func_8023CEE0':
        text = text.replace('void *field_48;', 'u32 field_48;')
        text = text.replace('temp_s6 = ((__repair_record_arg1 *) arg1)->field_48;',
                            'temp_s6 = (void *)(unsigned long)((__repair_record_arg1 *) arg1)->field_48;')
        text = text.replace('var_s2_temp = *((s32 **) (((char *) temp_s6) + 0x18));',
                            'var_s2_temp = (s32 *)(unsigned long)*(u32 *)(((char *) temp_s6) + 0x18);')
    if name == 'func_8023567C':
        text = text.replace('    f32 (*planes)[4];', '    u32 planes;')
        text = text.replace('    SweepMesh *mesh;\n    SweepTransform *transform;\n    SweepHit *hit;',
                            '    u32 mesh;\n    u32 transform;\n    u32 hit;')
        text = text.replace('    SweepProbe *probes;', '    u32 probes;')
        text = text.replace('    f32 (*matrix)[3];', '    u32 matrix;')
        text = text.replace('SweepProbe *probe = sweep->probes;',
                            'SweepProbe *probe = (SweepProbe *)(unsigned long)sweep->probes;')
        text = text.replace('probe = sweep->probes;',
                            'probe = (SweepProbe *)(unsigned long)sweep->probes;')
        text = text.replace('D_8005EA80[D_8006197C].mesh;',
                            '(SweepMesh *)(unsigned long)D_8005EA80[D_8006197C].mesh;')
        text = text.replace('D_8005EA80[D_8006197C].transform;',
                            '(SweepTransform *)(unsigned long)D_8005EA80[D_8006197C].transform;')
        text = text.replace('D_8005EA80[D_8006197C].hit;',
                            '(SweepHit *)(unsigned long)D_8005EA80[D_8006197C].hit;')
        text = text.replace('probe->contacts[pass].mesh = (SweepMesh *)-1;',
                            'probe->contacts[pass].mesh = 0xFFFFFFFFu;')
        text = text.replace('func_8023A0DC(ox, oy, oz, &turned, sweep->matrix);',
                            'func_8023A0DC(ox, oy, oz, &turned, (void *)(unsigned long)sweep->matrix);')
        text = text.replace('D_8005EA50 = -D_80061A10->planes[hit->plane][1];',
                            'D_8005EA50 = -(((f32 (*)[4])(unsigned long)D_80061A10->planes)[hit->plane][1]);')

    if name == 'func_80231DC8':
        text = text.replace('Zone *zones;', 'unsigned int zones;')
        text = text.replace('Zone *z = D_8005E9F0->zones;',
                            'Zone *z = (Zone *)(unsigned long)D_8005E9F0->zones;')
        text = text.replace('Zone *zone = D_8005E9F0->zones;',
                            'Zone *zone = (Zone *)(unsigned long)D_8005E9F0->zones;')
    if name == 'func_80234CE8':
        text = text.replace('s32 func_80234CE8(Vec_80234CE8 *arg0, s32 arg1)',
                            's32 func_80234CE8(Vec_80234CE8 *arg0, f32 arg1)')
        text = text.replace('s32 func_80234CE8(Vec_80234CE8 *centre, s32 radius)',
                            's32 func_80234CE8(Vec_80234CE8 *centre, f32 radius)')
        text = text.replace('    s32 unk_0C;\n} Pos_80234CE8;',
                            '    f32 unk_0C;\n} Pos_80234CE8;')
    if name == 'func_8023641C':
        text = text.replace('s32 func_8023641C(s32 arg0, s32 arg1)',
                            's32 func_8023641C(s32 arg0, f32 arg1)')
        text = text.replace('s32 func_8023641C(void *center, s32 radiusBits)',
                            's32 func_8023641C(void *center, f32 radiusBits)')
        text = text.replace('M2C_FIELD(&D_8005EA50, s32 *, 4) = radiusBits;',
                            '*(f32 *)((s8 *)&D_8005EA50 + 4) = radiusBits;')
        text = text.replace('M2C_FIELD(&D_8005EA50, s32 *, 4) = arg1;',
                            '*(f32 *)((s8 *)&D_8005EA50 + 4) = arg1;')
    if name == 'func_802363A0':
        text = text.replace('void func_80235470(s32, s32, void *);',
                            'void func_80235470(s32, f32, void *);')
        text = text.replace('func_80235470(D_8005EA58, *(s32 *)((s8 *)&D_8005EA54), arg1);',
                            'func_80235470(D_8005EA58, *(f32 *)((s8 *)&D_8005EA54), arg1);')
        text = text.replace('func_80235470(D_8005EA58, *(s32 *)((s8 *)&D_8005EA54), object);',
                            'func_80235470(D_8005EA58, *(f32 *)((s8 *)&D_8005EA54), object);')
    if name == 'func_80235470':
        text = text.replace('contactOut->obj = D_80061A10;', 'contactOut->obj = (u32)(unsigned long)D_80061A10;')
        text = text.replace('contactOut->node = node;', 'contactOut->node = (u32)(unsigned long)node;')
        text = text.replace('contactOut->owner = owner;', 'contactOut->owner = (u32)(unsigned long)owner;')
        text = text.replace('Node47 *nodes;', 'u32 nodes;')
        text = text.replace('typedef struct { u8 pad0[0xC]; Sph47 s; Node47 *nodes; u8 pad18[4]; Pln47 *planes; u8 pad20[0x10]; u16 count; } Obj47;',
                            'typedef struct { u8 pad0[0xC]; Sph47 s; u32 nodes; u8 pad18[4]; u32 planes; u8 pad20[0x10]; u16 count; } Obj47;')
        text = text.replace('Obj47 *obj; } Owner47;', 'u32 obj; } Owner47;')
        text = text.replace('typedef struct { Obj47 *obj; void *owner; Node47 *node; } Hit47;',
                            'typedef struct { u32 obj; u32 owner; u32 node; } Hit47;')
        text = text.replace('s = &owner->obj->s;', 's = &((Obj47 *)(unsigned long)owner->obj)->s;')
        text = text.replace('boundsSphere = &owner->obj->s;', 'boundsSphere = &((Obj47 *)(unsigned long)owner->obj)->s;')
        text = text.replace('boundsSphere = &owner->obj->s;', 'boundsSphere = &((Obj47 *)(unsigned long)owner->obj)->s;')
        text = text.replace('D_80061A10 = owner->obj;',
                            'D_80061A10 = (Obj47 *)(unsigned long)owner->obj;')
        text = text.replace('node = D_80061A10->nodes;',
                            'node = (Node47 *)(unsigned long)D_80061A10->nodes;')
        text = text.replace('planes = D_80061A10->planes;',
                            'planes = (Pln47 *)(unsigned long)D_80061A10->planes;')
        text = text.replace('out->obj = D_80061A10;',
                            'out->obj = (u32)(unsigned long)D_80061A10;')
        text = text.replace('out->node = node;',
                            'out->node = (u32)(unsigned long)node;')
        text = text.replace('out->owner = owner;',
                            'out->owner = (u32)(unsigned long)owner;')
    if name == 'func_80235FD8':
        text = text.replace('plane = &D_80061A10->planes[poly->plane];',
                            'plane = &((Plane5FD8 *)(unsigned long)D_80061A10->planes)[poly->plane];')
        text = text.replace('typedef struct { u8 pad00[0x1C]; Plane5FD8 *planes; u8 pad20[0x1C]; u16 flags; } Inst5FD8;',
                            'typedef struct { u8 pad00[0x1C]; u32 planes; u8 pad20[0x1C]; u16 flags; } Inst5FD8;')
        text = text.replace('typedef struct { Inst5FD8 *model; Obj5FD8 *transform; Poly5FD8 *poly; } Ent5FD8;',
                            'typedef struct { u32 model; u32 transform; Poly5FD8 *poly; } Ent5FD8;')
        text = text.replace('typedef struct { u8 pad0[0x1C]; Plane5FD8 *planes; u8 pad20[0x1C]; u16 flags; } Inst5FD8;',
                            'typedef struct { u8 pad0[0x1C]; u32 planes; u8 pad20[0x1C]; u16 flags; } Inst5FD8;')
        text = text.replace('typedef struct { Inst5FD8 *inst; Obj5FD8 *obj; Poly5FD8 *poly; } Ent5FD8;',
                            'typedef struct { u32 inst; u32 obj; u32 poly; } Ent5FD8;')
        old = 'poly = D_8005EA80[i].poly; obj = D_8005EA80[i].obj; D_80061A10 = D_8005EA80[i].inst; plane = &D_80061A10->planes[poly->plane];'
        new = 'poly = (Poly5FD8 *)(unsigned long)D_8005EA80[i].poly; obj = (Obj5FD8 *)(unsigned long)D_8005EA80[i].obj; D_80061A10 = (Inst5FD8 *)(unsigned long)D_8005EA80[i].inst; plane = &((Plane5FD8 *)(unsigned long)D_80061A10->planes)[poly->plane];'
        text = text.replace(old, new)
    if name == 'func_8023567C':
        text = text.replace('extern s32 func_80235FD8(SweepVec *, SweepVec *, s32, s32);',
                            'extern s32 func_80235FD8(SweepVec *, SweepVec *, f32, u16);')
        text = text.replace('    s32 parameter;', '    f32 parameter;')
    if name == 'func_802657F8':
        text = text.replace('M2C_UNK func_8023641C(M2C_UNK *, s32);',
                            'M2C_UNK func_8023641C(M2C_UNK *, f32);')
        text = text.replace('func_8023641C(&D_8007558C, D_800453D8);',
                            'func_8023641C(&D_8007558C, *(f32 *)(&D_800453D8));')
    if name == 'func_802316D4':
        text = text.replace('    Grp316D4 *groups;', '    u32 groups;')
        text = text.replace('    Vtx316D4 *verts;', '    u32 verts;')
        text = text.replace('    Tri316D4 *tris;', '    u32 tris;')
        text = text.replace('Grp316D4 *group = model->groups;', 'Grp316D4 *group = (Grp316D4 *)(unsigned long)model->groups;')
        text = text.replace('Tri316D4 *groupTris = &model->tris[group->firstTri];', 'Tri316D4 *groupTris = &((Tri316D4 *)(unsigned long)model->tris)[group->firstTri];')
        text = text.replace('Vtx316D4 *vertices = model->verts;', 'Vtx316D4 *vertices = (Vtx316D4 *)(unsigned long)model->verts;')
        text = text.replace('  Grp316D4 *groups;\n  Vtx316D4 *verts;\n  u8 pad1C[4];\n  Tri316D4 *tris;',
                            '  u32 groups;\n  u32 verts;\n  u8 pad1C[4];\n  u32 tris;')
        text = text.replace('  Grp316D4 *g = m->groups;',
                            '  Grp316D4 *g = (Grp316D4 *)(unsigned long)m->groups;')
        text = text.replace('    Tri316D4 *t = &m->tris[g->first];',
                            '    Tri316D4 *t = (Tri316D4 *)(unsigned long)m->tris + g->first;')
        text = text.replace('    Vtx316D4 *verts = m->verts;',
                            '    Vtx316D4 *verts = (Vtx316D4 *)(unsigned long)m->verts;')
    if name == 'func_80231380':
        text = text.replace('*((s16 **) (((char *) arg0) + 0x18))',
                            '(s16 *)(unsigned long)*(u32 *)((u8 *)arg0 + 0x18)')
        text = text.replace('*((s16 **) (((char *) shape) + 0x18))',
                            '(s16 *)(unsigned long)*(u32 *)((u8 *)shape + 0x18)')
    if name == 'func_802387D8':
        text = text.replace('typedef struct { u8 unk0[0x28]; Vtx387D8 *verts; u8 unk2C[0xE]; u16 count; } Model387D8;',
                            'typedef struct { u8 unk0[0x28]; u32 verts; u8 unk2C[0xE]; u16 count; } Model387D8;')
        text = text.replace('typedef struct { u8 unk0[0x64]; Model387D8 *model; } Obj387D8;',
                            'typedef struct { u8 unk0[0x64]; u32 model; } Obj387D8;')
        text = text.replace('Vtx387D8 *v = obj->model->verts;',
                            'Vtx387D8 *v = (Vtx387D8 *)(unsigned long)((Model387D8 *)(unsigned long)obj->model)->verts;')
        text = text.replace('n = obj->model->count;',
                            'n = ((Model387D8 *)(unsigned long)obj->model)->count;')
    if name == 'func_80241120':
        text = text.replace('typedef struct { u8 pad0[0x18]; Vert_80241120 *verts; Plane_80241120 *planes; Idx_80241120 *indices; } Data_80241120;',
                            'typedef struct { u8 pad0[0x18]; u32 verts, planes, indices; } Data_80241120;')
        text = text.replace('Idx_80241120 *cur = &D_80061A10->indices[face->first];',
                            'Idx_80241120 *cur = (Idx_80241120 *)(unsigned long)D_80061A10->indices + face->first;')
        text = text.replace('Idx_80241120 *current = &D_80061A10->indices[face->first];',
                            'Idx_80241120 *current = (Idx_80241120 *)(unsigned long)D_80061A10->indices + face->first;')
        text = text.replace('Vert_80241120 *verts = D_80061A10->verts;',
                            'Vert_80241120 *verts = (Vert_80241120 *)(unsigned long)D_80061A10->verts;')
    if name == 'func_802BD2B0':
        text = text.replace('typedef struct { u8 pad0[0x24]; void (*draw)(Item *); } ItemOps;',
                            'typedef struct { u8 pad0[0x24]; u32 draw; } ItemOps;')
        text = text.replace('struct Item { u8 pad0[0xC]; ItemOps *ops; u8 pad10[8]; s32 kind; };',
                            'struct Item { u8 pad0[0xC]; u32 ops; u8 pad10[8]; s32 kind; };')
        text = text.replace('typedef struct { u8 pad0[0x88]; Item *item; } Holder;',
                            'typedef struct { u8 pad0[0x88]; u32 item; } Holder;')
        text = text.replace('typedef struct { Bank *bank; Holder *holder; Ref *ref; } Slot;',
                            'typedef struct { u32 bank; u32 holder; u32 ref; } Slot;')
        text = text.replace('bank = g->slots[j].bank;',
                            'bank = (Bank *)(unsigned long)g->slots[j].bank;')
        text = text.replace('bank = group->slots[j].bank;',
                            'bank = (Bank *)(unsigned long)group->slots[j].bank;')
        text = text.replace('holder = g->slots[j].holder;',
                            'holder = (Holder *)(unsigned long)g->slots[j].holder;')
        text = text.replace('holder = group->slots[j].holder;',
                            'holder = (Holder *)(unsigned long)group->slots[j].holder;')
        text = text.replace('item = holder->item;',
                            'item = (Item *)(unsigned long)holder->item;')
        text = text.replace('ops = item->ops;',
                            'ops = (ItemOps *)(unsigned long)item->ops;')
        text = text.replace('if (ops->draw != NULL) {',
                            'if (ops->draw != 0) {')
        text = text.replace('D_8007BE60 = bank->base + g->slots[j].ref->index * 0x10;',
                            'D_8007BE60 = bank->base + ((Ref *)(unsigned long)g->slots[j].ref)->index * 0x10;')
        text = text.replace('D_8007BE60 = bank->base + group->slots[j].ref->index * 0x10;',
                            'D_8007BE60 = bank->base + ((Ref *)(unsigned long)group->slots[j].ref)->index * 0x10;')
        text = text.replace('ops->draw(holder->item);',
                            '((void (*)(Item *))(unsigned long)ops->draw)((Item *)(unsigned long)holder->item);')
    if name == 'func_802BBD98':
        text = text.replace('typedef struct { u8 pad0[0xC]; ModelInfo_BD98 *info; } Model_BD98;',
                            'typedef struct { u8 pad0[0xC]; u32 info; } Model_BD98;')
        text = text.replace('    Model_BD98 *model;\n} Actor_BD98;',
                            '    u32 model;\n} Actor_BD98;')
        text = text.replace('typedef struct { Actor_BD98 *actor; s32 active; s32 extra; } ActorSlot_BD98;',
                            'typedef struct { u32 actor; s32 active; s32 extra; } ActorSlot_BD98;')
        text = text.replace('typedef struct { u8 pad0[0x78]; s32 hit; u8 pad7C[0x1C]; Model_BD98 *model; } Trace_BD98;',
                            'typedef struct { u8 pad0[0x78]; s32 hit; u8 pad7C[0x1C]; u32 model; } Trace_BD98;')
        text = text.replace('if (list->slots[i].actor == NULL) {',
                            'if (list->slots[i].actor == 0) {')
        text = text.replace('actor = list->slots[i].actor;',
                            'actor = (Actor_BD98 *)(unsigned long)list->slots[i].actor;')
        text = text.replace('if (actor->model->info->flags & 2) {',
                            'if (((ModelInfo_BD98 *)(unsigned long)((Model_BD98 *)(unsigned long)actor->model)->info)->flags & 2) {')
    if 'D_209890' in text:
        text = re.sub(r'D_209890\[([^\]]+)\]\.(?:unk8|mode|flag)\b',
                      r'((s16)(((u32)*(u8 *)((u8 *)D_209890 + (\1) * 0x34UL + 8) << 8) | (u32)*(u8 *)((u8 *)D_209890 + (\1) * 0x34UL + 9)))',
                      text)
    text = transform_n64_ptrs(text)
    text = transform_ptr_casts(text)
    text = transform_ptr_globals(text)
    # PC_ALIAS_52776: BE low-half aliases inside s32 D_80052774
    if 'D_80052776' in text:
        text = re.sub(r'extern\s+u16\s+D_80052776\s*;', '', text)
        text = re.sub(r'\bD_80052776\b', '(*(u16 *)(unsigned long)0x80052774UL)', text)
    if 'D_80052777' in text:
        text = re.sub(r'extern\s+u8\s+D_80052777\s*;', '', text)
        text = re.sub(r'\bD_80052777\b', '(*(u8 *)(unsigned long)0x80052774UL)', text)
    if name == 'func_8021D5A0':
        text = 'extern void pc_frame_tick(void);\n' + text.replace('for (;;) {', 'for (;;) { pc_frame_tick();', 1)
    if name == 'func_8022ADB0':
        text = text.replace('func_80104980(assetIndex, (s32) assetBase, assetId, &D_8004AE18);',
            'func_80104980(assetIndex, (s32) assetBase, assetId, &D_8004AE18);\n  { extern void pc_fixup_payload(void *, unsigned int); pc_fixup_payload(assetBase, (unsigned int)func_80104BC0(assetId, assetIndex)); }')
        old = 'func_80104980(arg1, (s32) base, arg0, &D_8004AE18);'
        new = old + '\n  { extern void pc_fixup_payload(void *, unsigned int); pc_fixup_payload(base, (unsigned int)func_80104BC0(arg0, arg1)); }'
        text = text.replace(old, new)
        text = text.replace('          RELOC(node, 0x24);',
                            '          { extern void pc_fixup_ui_image_node(void *); pc_fixup_ui_image_node(node); }\n          RELOC(node, 0x24);', 1)
        text = text.replace('          TABLE(node, 0x2C);',
                            '          { extern void pc_fixup_ui_text_node(void *); pc_fixup_ui_text_node(node); }\n          TABLE(node, 0x2C);', 1)
        text = text.replace('      TABLE(entry, 0x24);',
                            '      TABLE(entry, 0x24);\n      { extern void pc_fixup_ui_page_record(void *); pc_fixup_ui_page_record(entry); }', 1)
        text = text.replace('      TABLE(e, 0x24);',
                            '      TABLE(e, 0x24);\n      { extern void pc_fixup_ui_page_record(void *); pc_fixup_ui_page_record(e); }', 1)
    # Two-argument game math routine named sqrtf collides with host libc sqrtf.
    if name == 'sqrtf' or has_two_arg_sqrtf(text):
        text = re.sub(r'\bsqrtf\b', 'game_sqrtf2', text)
    # remove non-standard/local memcpy declarations so the header's standard prototype is used
    text = re.sub(
        r'(?m)(^|;)(\s*)(?:extern\s+)?(?:const\s+|unsigned\s+|signed\s+)*[A-Za-z_]\w*(?:\s*\*\s*|\s+)memcpy\s*\([^)]*\)\s*;',
        lambda m: m.group(1) + m.group(2) + '/* PC: removed conflicting memcpy declaration */',
        text)
    if name == 'func_80103060':
        text = re.sub(
            r'    p = \(u32 \*\)\(unsigned long\)\(unsigned int\)\(\(u32\)D_4A440 \| 0x80000000\);\n    for \(i = 0; i < \(u32\)D_34280; i \+= 4\) \{\n        \*p\+\+ = 0;\n    \}\n',
            '    /* PC: the host loader already zero-initialized RAM; skip the N64 alias clear loop. */\n    (void)p; (void)i;\n',
            text)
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

def _canon_name(vram):
    return ('func_%08X' % vram) if vram else None

def _resolve_text(db, v):
    import zlib as _zlib
    if isinstance(v, (bytes, bytearray)):
        if len(v) == 32:
            row = db.execute("SELECT payload FROM text_payloads WHERE hash=?", (bytes(v).hex(),)).fetchone()
            if row:
                return _zlib.decompress(row[0]).decode('utf-8', errors='replace')
        return bytes(v).decode('utf-8', errors='replace')
    return v or ''

_IDENT_RE = re.compile(r'[A-Za-z_]\w*')
_C_KEYWORDS = frozenset("auto break case char const continue default do double else enum extern float for goto if inline int long register restrict return short signed sizeof static struct switch typedef union unsigned void volatile while _Bool _Complex _Imaginary bool true false NULL".split())

def _decl_field_names(body):
    names = []
    for decl in body.split(';'):
        for part in decl.split(','):
            part = re.sub(r'\[[^\]]*\]', '', part)
            ids = _IDENT_RE.findall(part)
            if ids:
                names.append(ids[-1])
    return names

def _file_local_fields(text):
    fields = set()
    for m in re.finditer(r'\b(?:typedef\s+)?struct\s*(?:[A-Za-z_]\w*)?\s*\{([^{}]*)\}', text, re.S):
        fields.update(_decl_field_names(m.group(1)))
    return fields

def _struct_rename_map(old_text, new_text):
    """Learn type/field renames from struct definitions (aligned by order).
    Polish renames file-local typedefs and fields; gates anchor on the old
    names, so map new -> old for definitions and uses alike."""
    out = {}
    def typedef_names(t):
        names = []
        for m in re.finditer(r'\}\s*([A-Za-z_]\w*)\s*;', t):
            names.append(m.group(1))
        return names
    def struct_tags(t):
        return re.findall(r'\bstruct\s+([A-Za-z_]\w*)\s*\{', t)
    def struct_bodies(t):
        return re.findall(r'\bstruct\s*(?:[A-Za-z_]\w*)?\s*\{([^{}]*)\}', t, re.S)
    def field_names(body):
        return _decl_field_names(body)
    for grab in (typedef_names, struct_tags):
        o, n = grab(old_text), grab(new_text)
        if len(o) == len(n):
            for oo, nn in zip(o, n):
                if oo != nn:
                    out[nn] = oo
    ob, nb = struct_bodies(old_text), struct_bodies(new_text)
    if len(ob) == len(nb):
        for o_body, n_body in zip(ob, nb):
            of, nf = field_names(o_body), field_names(n_body)
            if len(of) == len(nf):
                for oo, nn in zip(of, nf):
                    if oo == nn or nn in out:
                        continue
                    # misalignment guard: a mapping that collides with an
                    # identity-kept field on either side would duplicate members
                    if oo in nf or nn in of:
                        continue
                    out[nn] = oo
    return out

def _local_rename_map(old_text, new_text, exclude=frozenset()):
    """Map polished identifiers back to their pre-polish names (new -> old).

    Deliberately conservative: polish inserts doc comments and typedefs, so a
    naive token zip learns garbage. Only mappings observed at least twice in
    aligned lines, never field accesses, header types, function names, or
    primitive typedefs, are kept."""
    import difflib
    from collections import Counter, defaultdict
    old_lines = old_text.splitlines()
    new_lines = new_text.splitlines()
    local_fields = _file_local_fields(new_text)
    # Names declared in the new text (params + typed locals): mapping another
    # identifier onto one of these would collide/redeclare.
    declared_new = set()
    for m in re.finditer(r'\(([^()]*)\)', new_text):
        for part in m.group(1).split(','):
            ids = _IDENT_RE.findall(part)
            if ids:
                declared_new.add(ids[-1])
    for m in re.finditer(r'(?m)^\s*(?:[A-Za-z_]\w*\s+)+\*?\s*([A-Za-z_]\w*)\s*(?:=|\[|;)', new_text):
        declared_new.add(m.group(1))
    obs = Counter()
    def field_flags(line):
        flags = []
        for m in _IDENT_RE.finditer(line):
            st = m.start()
            if st > 0 and (line[st-1].isalnum() or line[st-1] == '_'):
                continue
            before = line[:m.start()].rstrip()
            flags.append(before.endswith('->') or before.endswith('.'))
        return flags
    def ident_tokens(line):
        toks = []
        for m in _IDENT_RE.finditer(line):
            st = m.start()
            if st > 0 and (line[st-1].isalnum() or line[st-1] == '_'):
                continue  # hex/number suffix, not an identifier
            toks.append(m.group(0))
        return toks
    sm = difflib.SequenceMatcher(a=old_lines, b=new_lines, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != 'replace' or (i2 - i1) != (j2 - j1):
            continue
        for oi, ni in zip(range(i1, i2), range(j1, j2)):
            ol, nl = old_lines[oi], new_lines[ni]
            if 'typedef' in ol or 'typedef' in nl:
                continue
            ostrip, nstrip = ol.strip(), nl.strip()
            if ostrip in ('{', '}') or nstrip in ('{', '}'):
                continue
            ot = [(t, f) for t, f in zip(ident_tokens(ol), field_flags(ol))]
            nt = [(t, f) for t, f in zip(ident_tokens(nl), field_flags(nl))]
            if len(ot) != len(nt):
                continue
            _oc = Counter(t for t, _f in ot); _nc = Counter(t for t, _f in nt)
            _common = sum((_oc & _nc).values())
            if _common < 0.5 * max(len(ot), 1):
                continue
            for (o, of), (n, nf) in zip(ot, nt):
                if o == n:
                    continue
                if (of or nf) and n not in local_fields:
                    continue
                if o in _C_KEYWORDS or n in _C_KEYWORDS or o in exclude or n in exclude:
                    continue
                if o in declared_new:
                    continue
                obs[(o, n)] += 1
    by_new = defaultdict(set)
    by_old = defaultdict(set)
    for (o, n), c in obs.items():
        if c >= 1:
            by_new[n].add(o)
            by_old[o].add(n)
    result = {n: next(iter(os_)) for n, os_ in by_new.items() if len(os_) == 1 and len(by_old[next(iter(os_))]) == 1}
    result.update({k: v for k, v in _struct_rename_map(old_text, new_text).items()
                   if k not in exclude and v not in exclude})
    return result

def _apply_renames(text, mapping, field_ok=frozenset()):
    if not mapping:
        return text
    pat = re.compile(r'\b(' + '|'.join(re.escape(k) for k in sorted(mapping, key=len, reverse=True)) + r')\b')
    def repl(m):
        before = text[:m.start()].rstrip()
        if (before.endswith('->') or before.endswith('.')) and m.group(1) not in field_ok:
            return m.group(0)
        return mapping[m.group(1)]
    return pat.sub(repl, text)

def generate():
    for sub in ('src', 'include', 'obj', 'data'):
        d = OUT / sub
        if d.exists(): shutil.rmtree(d)
        d.mkdir(parents=True)
    db=sqlite3.connect('file:'+DB+'?mode=ro', uri=True); db.row_factory=sqlite3.Row
    dbraw=sqlite3.connect('file:'+DB+'?mode=ro', uri=True)
    ctx_units={r['unit'] for r in db.execute("select distinct unit from context_history where project_id=7 and unit != ''")}
    rows=list(db.execute("select name,unit,vram,unpolished_source from functions where project_id=7 and status='matched' and matched_source is not null and gone_mark is null"))
    # Canonical func_<VRAM> name for every matched function: DD polish renamed
    # functions (and locals) to semantic names, but the transform gates below
    # are keyed to the original func_/var_ names. Canonicalize inputs back
    # (semantic -> func_<VRAM>, polished locals -> original locals) so the
    # gates keep firing unchanged.
    global_map={}
    for r in rows:
        cn=_canon_name(r['vram'])
        # SDK names are provided by the runtime under their semantic names
        # (osCreateThread, alSyn*, ...); canonicalizing them would orphan calls.
        if re.match(r'^(__os|os|al|gu)[A-Z]', r['name']):
            continue
        if cn and r['name']!=cn and r['name']!='sqrtf' and r['name'] not in SKIP:
            global_map[r['name']]=cn
    # Polish also renamed globals (D_80075518 -> gCameraMotion etc.) inside
    # function sources. The symbols table maps those semantic names back to
    # their addresses; canonicalize them to D_<ADDR> so D_-anchored gates fire.
    # asm/open functions also carry semantic names now; their implementations
    # (runtime/extra objects) are linked under func_<VRAM> names.
    for r in db.execute("select name,vram from functions where project_id=7 and vram is not null"):
        if re.match(r'^(__os|os|al|gu)[A-Z]', r['name']) or r['name'] in SKIP or r['name'] in ('sqrtf','memcpy'):
            continue
        cn=_canon_name(r['vram'])
        if cn and r['name']!=cn and r['name'] not in global_map:
            global_map[r['name']]=cn
    for r in db.execute("select name,address from symbols where project_id=7 and kind='data'"):
        try:
            addr=int(r['address'])
        except Exception:
            continue
        cn=('D_%08X' % addr) if addr>=0x10000000 else ('D_%X' % addr)
        if r['name']!=cn and r['name'] not in global_map:
            global_map[r['name']]=cn
    # header-defined type names must never be rename-mapped
    type_exclude={'s8','s16','s32','s64','u8','u16','u32','u64','f32','f64','M2C_UNK','M2C_UNK8','M2C_UNK16','M2C_UNK32'}
    for hp in (PROG/'include').glob('*.h'):
        htxt = hp.read_text(errors='replace')
        type_exclude.update(re.findall(r'\btypedef\b[^;{}]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;', htxt, re.S))
        type_exclude.update(re.findall(r'\b(?:struct|union|enum)\s+([A-Za-z_]\w*)', htxt))
        type_exclude.update(re.findall(r'\}\s*([A-Za-z_]\w*)\s*;', htxt))
        for _m in re.finditer(r'\b(?:typedef\s+)?struct\s*(?:[A-Za-z_]\w*)?\s*\{([^{}]*)\}', htxt, re.S):
            type_exclude.update(_decl_field_names(_m.group(1)))
    # headers (declarations canonicalized to func_ names)
    for p in (PROG/'include').glob('*.h'):
        text = sanitize_header(p.read_text(errors='replace'))
        text = _apply_renames(text, global_map)
        text = text.replace('    void *data;\n    u32 valueType;\n} TextValueRef;', '    u32 data;\n    u32 valueType;\n} TextValueRef;')
        if p.name == 'common.h':
            # our header edit added a PORT-only memcpy declaration; remove it so local declarations don't conflict
            text = text.replace('void *memcpy(void *, const void *, unsigned long);\n', '')
        if 'game_sqrtf2' not in text:
            text += '\nf32 game_sqrtf2(f32, f32); /* PC: Shadowman two-argument atan2-like routine, renamed from sqrtf */\n'
        (OUT/'include'/p.name).write_text(text)
    funcs=[]
    for r in rows:
        if r['name']=='sqrtf':
            cn='game_sqrtf2'
        elif re.match(r'^(__os|os|al|gu)[A-Z]', r['name']):
            cn=r['name']  # SDK objects keep semantic symbols (runtime/game split)
        else:
            cn=_canon_name(r['vram']) or r['name']
        if r['name'] in SKIP or cn in SKIP: continue
        unit = r['unit'] if r['unit'] in ctx_units else ''
        header = f'common_{unit}.h' if unit else 'common.h'
        src = (PROG/'src'/(r['name']+'.c')).read_text(errors='replace')
        old_src = _resolve_text(dbraw, r['unpolished_source'])
        local_map = _local_rename_map(old_src, src, exclude=type_exclude | set(global_map)) if old_src else {}
        if cn == 'func_8023B104':
            local_map = {}
        merged = dict(local_map); merged.update(global_map)
        src = _apply_renames(src, merged, field_ok=_file_local_fields(src))
        if os.environ.get('PC_SAVE_CANON'):
            cd = OUT/'canon'; cd.mkdir(exist_ok=True)
            (cd/(cn+'.c')).write_text(src)
        (OUT/'src'/(cn+'.c')).write_text(transform_source(cn, src))
        funcs.append((cn, header, False))
    # data units
    for p in sorted((PROG/'data').glob('*.c')):
        text = p.read_text(errors='replace')
        (OUT/'data'/p.name).write_text(text)
    # PC-only C ports of in-build asm functions / shims
    extra_dir = REPO / 'pc-port' / 'extra'
    if extra_dir.is_dir():
        for p in sorted(extra_dir.glob('*.c')):
            text = p.read_text(errors='replace')
            text = _apply_renames(text, global_map)
            (OUT/'src'/(p.stem+'.c')).write_text(transform_source(p.stem, text))
            funcs.append((p.stem, 'common.h', False))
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
