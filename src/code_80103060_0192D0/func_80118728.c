#include "common.h"

extern s32 memcpy(s32 dst, s32 src, s32 n);

s32 func_80118728(s32 a0, s32 a1, s32 a2) {
    s32 r = memcpy(a0, a1, a2);
    return r + a2;
}
