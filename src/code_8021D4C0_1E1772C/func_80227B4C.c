#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
f32 func_8011BA50(f32, f32);
extern u16 D_80000324;
extern u8 D_80059540[];

static inline f32 utof(u32 u, f64 two32) {
    f64 d = (s32)u;
    if ((s32)u < 0) {
        d += two32;
    }
    return d;
}

static inline u32 ftou(f32 f, f32 two31) {
    u32 r;
    if (!(two31 <= f)) {
        r = (s32)f;
    } else {
        r = (s32)(f - two31) | 0x80000000;
    }
    return r;
}

void func_80227B4C(void) {
    f32 scale = *(f32 *)0x200EA0;
    u8 *p = D_80059540;
    f64 two32 = *(f64 *)0x200EA8;
    u16 level = D_80000324;
    f32 max = *(f32 *)0x200EB0;
    f32 k = *(f32 *)0x200EB4;
    f32 two31 = *(f32 *)0x200EB8;
    f32 mul = *(f32 *)0x200EBC;
    f32 sub = *(f32 *)0x200EC0;
    f32 slope = *(f32 *)0x200EC4 - level * k;
    u32 i;

    for (i = 0; i < 256; i++, p++) {
        if (i < 5) {
            u8 *dst = p;
            f32 a = slope * scale;
            f32 v = a * utof(i, two32) * max;
            if (!(v <= max)) {
                v = max;
            }
            *dst = ftou(v, two31);
        } else {
            u8 *dst = p;
            f64 fi = (s32)i;
            f32 e;
            if ((s32)i < 0) {
                fi += two32;
            }
            do {
                e = slope * *(f32 *)0x200EC8;
            } while (0);
            *dst = ((func_8011BA50((f32)fi * scale, e) * mul - sub) * max < max)
                ? ftou((func_8011BA50(utof(i, two32) * scale, e) * mul - sub) * max, two31)
                : 0xFF;
        }
    }
}


