#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
extern s32 func_8024319C(void);
extern u16 D_80075534;

s32 func_80243300(void) {
    s32 r = 0;
    if (func_8024319C() == 1) {
        if (D_80075534 & 0x400) r = 1;
    }
    return r;
}

