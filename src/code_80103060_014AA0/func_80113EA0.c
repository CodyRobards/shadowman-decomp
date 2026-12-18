#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
s32 func_80113F30(void);
s32 func_801176C0(s32);
extern u8 D_800276E0;
extern volatile u32 D_A4500000;

s32 func_80113EA0(s32 address, u32 length)
{
    s32 buffer = address;
    u8 *flag = &D_800276E0;

    if (*flag)
        buffer -= 0x2000;
    if (((address + length) & 0x1FFF) == 0)
        *flag = 1;
    else
        *flag = 0;

    if (func_80113F30())
        return -1;
    *(volatile u32 *)0xA4500000 = func_801176C0(buffer);
    *(volatile u32 *)0xA4500004 = length;
    return 0;
}
