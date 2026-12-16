#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
extern unsigned char D_80075F68[];
static inline u8 get_byte(u8 idx) {
    return D_80075F68[idx];
}
s32 func_8026E230(s32 arg0) {
    s32 m = 1 << (arg0 % 8);
    return get_byte(arg0 / 8) & m;
}

