#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
extern void func_8027003C(char *);
extern void func_8027006C(void);
extern s32 func_8027206C(s32, s32);
extern void *D_8007AFF8;
void func_80289624(char *arg0) {
    s32 bits;
    s32 *p;
    func_8027003C(arg0);
    bits = 0x22088;
    p = (s32 *) D_8007AFF8;
    p[0x44 / 4] |= bits;
    func_8027206C(0, 0x4B);
    func_8027006C();
}
