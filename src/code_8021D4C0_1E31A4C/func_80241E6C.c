#include "decompdecomp_sync_5c72f78a49c1f0b6d18e.h"
#line 1 "func.c"
extern char D_8006A710[];
extern char D_8006A820[];

void func_80241E6C(void) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        D_8006A820[i] = i;
        D_8006A710[i + 0xC] = 2;
    }
}
