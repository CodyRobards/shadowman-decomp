#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
s32 func_8011E050(s32 arg0, u32 arg1, s32 arg2, u32 arg3) {
    if (arg0 < arg2) {
        return 0;
    }
    if (arg2 < arg0) {
        return 2;
    }
    if (arg1 < arg3) {
        return 0;
    }
    if (arg3 < arg1) {
        return 2;
    }
    return 1;
}
