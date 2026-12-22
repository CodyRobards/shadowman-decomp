#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
extern u8 D_800619E0[], D_800619F0[];
extern s32 D_80061A00, D_80061A04;

void func_80236820(void) {
    s32 i = 0;
    D_80061A04 = -1;
    D_80061A00 = -0x80;
    for (; i < 4; i++) {
        *(s32 *)(D_800619F0 + i * 4) = D_80061A04;
        *(s32 *)(D_800619E0 + i * 4) = D_80061A00;
    }
}
