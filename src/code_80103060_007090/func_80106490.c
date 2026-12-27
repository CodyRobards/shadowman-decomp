#include "common.h"

void func_80106490(u8 *dst, s32 value, s32 count) {
    while (count--) {
        *dst++ = value;
    }
}
