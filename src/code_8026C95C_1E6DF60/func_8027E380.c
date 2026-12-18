#include "decompdecomp_sync_fe0aa1772bb8f0f70446.h"
#line 1 "func.c"
extern char *D_8007AFF8;
void func_8027003C(char *arg0);
void func_8027006C(void);
s32 func_8027206C(s32 arg0, s32 arg1);

void func_8027E380(char *arg0) {
    s32 *p;
    func_8027003C(arg0);
    p = (s32 *) D_8007AFF8;
    p[0x11] |= 0x20080;
    p[0x12] &= ~0x40;
    func_8027206C(0x12, 0);
    func_8027006C();
}

