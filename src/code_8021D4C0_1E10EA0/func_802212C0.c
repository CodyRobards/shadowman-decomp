#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
s32 func_80221614(u8 *, s32, s32, s32, s32, s32, s32, s32);

void func_802212C0(u8 *arg0, s32 arg1, u8 *arg2, u16 arg3, u16 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8) {
    
    s16 i;
    u8 c;
    unsigned char temp;
    u16 start;

    start = arg3;
    i = 0;
    if (arg1 <= 0) goto done;
    goto read_char;
    do {
read_char:
        c = *arg2;
        if (c == 0) break;
        if (c == 0xA) {
            arg3 = start;
            arg4 = (u16)(arg4 + (arg0[0] & 0x7F));
        } else {
            temp = (unsigned char)(c - 0x20);
            arg3 += func_80221614(arg0, (s16)arg3, (s16)arg4, temp, arg5 & 0xFF, arg6 & 0xFF, arg7 & 0xFF, arg8 & 0xFF);
        }
        arg2++;
    } while (++i < arg1);
done: ;
}


