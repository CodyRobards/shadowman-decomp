#include "common.h"

void func_801193E0(s64 *dst, s64 num, s64 denom) {
    dst[0] = num / denom;
    dst[1] = num % denom;
}
