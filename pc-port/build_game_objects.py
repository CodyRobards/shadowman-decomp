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

extern void pc_log(const char *);
void func_801034E0(void) {
    Block801034E0 *p;
    pc_log("801034E0 enter");
    func_801035A4();
    pc_log("801034E0 after 35A4");
    D_8004AD78.block = (u32)(unsigned long)func_80103E10();
    pc_log("801034E0 after 3E10");
    p = (Block801034E0 *)(unsigned long)D_8004AD78.block;
    D_8004AD78.unk_04 = 0;
    p->start = (u32)(unsigned long)pc_game_heap;
    p->size = 0x4F0000; /* PC: same usable heap size as the original 0x80110000.. window */
    pc_log("801034E0 done");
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

extern void pc_log(const char *);
extern void pc_log_hex(unsigned, unsigned);
u32 func_80103660(u32 size, s32 shift, s32 arg2, s32 flags) {
    Blk103660 *block;
    Blk103660 *node;
    u32 align = 1 << shift;
    u32 aligned;
    u32 need;
    u32 addr;

    pc_log("80103660 enter");
    pc_log_hex(size, (unsigned)(unsigned long)D_8004AD78.head);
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
                    pc_log("80103660 before 3BD8 A");
                    func_80103BD8();
                    pc_log("80103660 ret A");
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
                    pc_log("80103660 before 3BD8 B");
                    func_80103BD8();
                    pc_log("80103660 ret B");
                    return node->addr;
                }
            }
        }
        func_80103FA8(node);
    }
    pc_log("80103660 ret 0");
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
extern void pc_log_hex(unsigned, unsigned);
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
        pc_log_hex(expected, sum);
        pc_log_hex(usize, (unsigned)count);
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
        pc_log_hex((unsigned)(unsigned long)sp10, (unsigned)F32(sp10, 4));
        pc_log_hex((unsigned)F32(sp10, 0x14), (unsigned)F16(sp10, 0xC));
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
extern void pc_log_hex(unsigned, unsigned);
s8 *func_8011BA20(s8 *arg0, s8 arg1, s32 arg2) {
    s8 *p = arg0;
    s32 n = arg2;
    if (n > 0x10000) pc_log_hex((unsigned)(unsigned long)arg0, (unsigned)n);
    while (n > 0) { *p++ = arg1; n--; }
    return arg0;
}
''',
'func_8022D440': r'''typedef signed int s32;
s32 func_80103878(s32, s32, s32 *);
extern void pc_log_hex(unsigned, unsigned);
s32 func_8022D440(s32 arg0, s32 arg1, void *tag) {
    s32 r;
    (void)arg1; (void)tag;
    if (arg0 <= 0) return 0;
    r = func_80103878(arg0, 12, 0);
    pc_log_hex((unsigned)arg0, (unsigned)r);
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
extern void pc_log(const char *);
s32 func_80104CFC(s32 *arg0, s32 arg1) {
    void *temp_s0;
    pc_log("80104CFC: alloc 0x2C");
    temp_s0 = func_80103878(0x2C, 3, NULL);
    pc_log("80104CFC: alloc 0x2C done");
    *(s32 *)((u8 *)temp_s0 + 8) = func_80104A14(*arg0 + (arg1 * 0xC) + 4);
    *(s32 *)((u8 *)temp_s0 + 0xC) = 3;
    *(s32 *)((u8 *)temp_s0 + 4) = 0;
    *(void **)((u8 *)temp_s0 + 0x1C) = func_80103878(0x4200, 5, &D_10056C);
    *(void **)((u8 *)temp_s0 + 0x20) = func_80103878(0x4200, 5, &D_10056C);
    *(void **)((u8 *)temp_s0 + 0x28) = func_80103878(0x314, 4, &D_100560);
    *(s32 *)((u8 *)temp_s0 + 0x24) = -1;
    *(s32 *)((u8 *)temp_s0 + 0x18) = 0;
    pc_log("80104CFC: calling 80105074");
    func_80105074(arg0, arg1, temp_s0);
    pc_log("80104CFC: 80105074 done");
    return (s32)(unsigned long)temp_s0;
}
''',
'func_80103210': r'''typedef s32 M2C_UNK;
M2C_UNK func_80104460();
M2C_UNK func_80105AB0();
M2C_UNK func_801061A0();
M2C_UNK func_801064BC();
M2C_UNK func_80107BC0();
M2C_UNK func_80115EA4(M2C_UNK);
M2C_UNK func_80116200(M2C_UNK *);
M2C_UNK func_8021D5A0(s32);
M2C_UNK func_8022D404();
M2C_UNK func_8022F430();
M2C_UNK func_802305A0();
M2C_UNK osViBlack(M2C_UNK);
extern M2C_UNK D_80027940;
extern void pc_log(const char *);
void func_80103210(s32 arg0) {
    pc_log("80103210: 80115EA4"); func_80115EA4(0xFE);
    pc_log("80103210: 80116200"); func_80116200(&D_80027940);
    pc_log("80103210: osViBlack"); osViBlack(1);
    pc_log("80103210: 80105AB0"); func_80105AB0();
    pc_log("80103210: 801061A0"); func_801061A0();
    pc_log("80103210: 801064BC"); func_801064BC();
    pc_log("80103210: 80104460"); func_80104460();
    pc_log("80103210: 80107BC0"); func_80107BC0();
    pc_log("80103210: 8022F430"); func_8022F430();
    pc_log("80103210: 802305A0"); func_802305A0();
    pc_log("80103210: 8022D404"); func_8022D404();
    pc_log("80103210: 8021D5A0 (main loop)");
    func_8021D5A0(arg0);
    pc_log("80103210: returned from main loop");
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
s32 func_801043F8();
void func_8022F60C(void);
extern u32 D_80000318;
extern E74 *D_80059874;
extern u8 *D_80059878;
extern E70 *D_80059870;
extern u16 D_80059880;
extern u8 D_8004AE48[];

void func_8022F430(void) {
    u32 i;
    u8 *data;
    func_8022F60C();
    D_80059880 = (D_80000318 > 0x400000) ? 0x600 : 0x300;
    D_80059874 = (E74 *)(unsigned long)(unsigned int)func_801043F8(D_80059880 * 8, 3, 0);
    D_80059878 = (u8 *)(unsigned long)(unsigned int)func_801043F8(D_80059880 << 8, 3, 0);
    D_80059870 = (E70 *)(unsigned long)(unsigned int)func_801043F8(0xED80, 3, 0);
    data = D_80059878;
    for (i = 0; i < D_80059880; i++) {
        D_80059874[i].data = (u32)(unsigned long)data;
        data += 0x100;
        D_80059874[i].unk0 = 0xFFFF;
        D_80059874[i].unk2 = 0;
    }
    /* PC: D_2021A0/D_2021F4 animation seed lists are not migrated yet; skip seeding. */
    (void)D_8004AE48;
    (void)D_80059870;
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

extern void pc_log(const char *);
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

    pc_log("80103BD8 enter");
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
    pc_log("80103BD8 exit");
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
    if name in ALLOCATOR_PORT:
        text = ALLOCATOR_PORT[name]
        text = transform_n64_ptrs(text)
        text = transform_ptr_casts(text)
        return transform_ptr_globals(text)
    text = re.sub(r'\bvoid\s*\*\s*queue\s*;', 'unsigned int queue;', text)
    if name == 'func_802D810C':
        text = text.replace('Obj *ptr;', 'u32 ptr;')
        text = re.sub(r'D_8007DB68\.ptr->', '((Obj *)(unsigned long)D_8007DB68.ptr)->', text)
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
    text = transform_n64_ptrs(text)
    text = transform_ptr_casts(text)
    text = transform_ptr_globals(text)
    if name == 'func_8021D5A0':
        text = 'extern void pc_frame_tick(void);\n' + text.replace('for (;;) {', 'for (;;) { pc_frame_tick();', 1)
    if name == 'func_8022ADB0':
        old = 'func_80104980(arg1, (s32) base, arg0, &D_8004AE18);'
        new = old + '\n  { extern void pc_fixup_payload(void *, unsigned int); pc_fixup_payload(base, (unsigned int)func_80104BC0(arg0, arg1)); }'
        text = text.replace(old, new)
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
