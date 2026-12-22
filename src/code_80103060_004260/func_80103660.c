#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct Blk103660 {
    struct Blk103660 *next;
    struct Blk103660 *unk_04;
    u32 addr;
    u32 flags : 8;
    u32 size : 24;
} Blk103660;
typedef struct { Blk103660 *head; Blk103660 *used; } List103660;
extern List103660 D_8004AD78;
extern Blk103660 *D_8004AD84;
extern Blk103660 *D_8004AD88;
void func_80103BD8(void);
Blk103660 *func_80103E10(void);
void func_80103FA8(Blk103660 *);
void func_8010400C(Blk103660 *, Blk103660 *);

u32 func_80103660(u32 size, s32 shift, s32 arg2, s32 flags) {
    Blk103660 *block;
    Blk103660 *node;
    u32 align = 1 << shift;
    u32 aligned;
    u32 tmp; u32 addr; u32 diff;
    u32 need;

    if (flags & 8) {
        for (block = D_8004AD78.head; block != NULL; block = block->next) {
            if (block->size >= size) {
                addr = block->addr; shift = addr - 1; shift += align; aligned = shift & -align;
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
        block = D_8004AD78.head;
        node = func_80103E10();
        for (; block != NULL; block = block->next) {
            if (block->size >= size) {
                addr = block->addr; shift = addr - 1; shift += align; aligned = shift & -align; diff = aligned - addr; need = size + diff;
                if (block->size >= need) {
                    if (D_8004AD78.used != NULL) {
                        func_8010400C(node, D_8004AD78.used);
                    } else {
                        D_8004AD78.used = node;
                    }
                    node->addr = aligned_c;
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



