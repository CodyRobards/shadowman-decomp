#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
extern char D_8004B420[];

s32 func_801074D8(void) {
    s16 idx;
    u16 cur;
    u8 *base;
    u8 *p;
    u8 id;

    base = D_8004B420;
    cur = *(u16 *)(base + 0x1614);
    *(u16 *)(base + 0x1614) = cur + 1;
    idx = cur;
    if ((s16)(cur + 1) >= 0x1F) {
        *(u16 *)(base + 0x1614) = 1;
        idx = cur;
    }
    p = base + idx * 4;
    id = p[0x1582];
    if (id != 0xFF) {
        base[id * 16 + 0x933] = 0xFF;
        p[0x1582] = 0xFF;
    }
    id = p[0x1583];
    if (id != 0xFF) {
        base[id * 16 + 0x933] = 0xFF;
        p[0x1583] = 0xFF;
    }
    return idx;
}
