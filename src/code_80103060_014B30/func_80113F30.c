#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
/* identical to ai_fifo_full in TWINE (local match library) (matched), with its names changed by decompdecomp */
s32 func_80113F30(void) {
    s32 status = *(volatile s32 *)0xA450000C;
    return (status >> 31) != 0;
}

