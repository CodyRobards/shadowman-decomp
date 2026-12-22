#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
extern s32 func_8023646C(s32);
s32 func_80233D40(s32 arg0)
{
    s32 x;
    s32 t;

    x |= 0xFF;
    t = func_8023646C(arg0);
    x &= 0xFFFFFF;
    x |= t << 24;
    t = func_8023646C(arg0);
    x &= 0xFF00FFFF;
    x |= (t & 0xFF) << 16;
    t = func_8023646C(arg0);
    x &= 0xFFFF00FF;
    return x | ((t & 0xFF) << 8);
}
