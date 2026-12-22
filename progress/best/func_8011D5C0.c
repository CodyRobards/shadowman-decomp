/* Partial candidate from function #64424512824 in project #15; rechecked locally. */
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

#define CLZ(count, x) do { \
    u32 __xr = (u32)(x); \
    u32 __a; \
    if (!(0xffffU < __xr)) { \
        __a = (__xr >= 0x100U) << 3; \
    } else { \
        if (!(0xffffffU < __xr)) __a = 16; \
        else __a = 24; \
    } \
    (count) = 32 - (D_102E00[__xr >> __a] + __a); \
} while (0)

s32 func_8011D5C0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a1_4;
    s32 temp_a2;
    s32 temp_a2_3;
    s32 temp_a2_6;
    s32 temp_a2_8;
    s32 temp_t0;
    s32 temp_t0_2;
    s32 temp_t1;
    s32 var_a2;
    s32 var_a2_3;
    s32 var_t0;
    s32 var_t2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    u32 temp_a2_2;
    u32 temp_a2_4;
    u32 temp_a2_5;
    u32 temp_a2_7;
    u32 temp_a3;
    u32 temp_a3_2;
    u32 temp_hi;
    u32 temp_lo;
    u32 temp_lo_2;
    u32 temp_lo_3;
    u32 temp_lo_4;
    u32 temp_lo_5;
    u32 temp_lo_6;
    u32 temp_lo_7;
    u32 temp_lo_8;
    u32 temp_t0_3;
    u32 temp_v1;
    u32 temp_v1_2;
    u32 temp_v1_3;
    u32 temp_v1_4;
    u32 temp_v1_5;
    u32 temp_v1_6;
    u32 temp_v1_7;
    u32 temp_v1_8;
    u32 var_a0;
    u32 var_a0_2;
    u32 var_a2_2;
    u32 var_a2_4;
    u32 var_t0_2;
    u32 var_t1;
    u32 var_t2_2;
    u32 var_t3;
    u32 var_v1;
    u32 var_v1_2;
    u32 var_v1_3;
    u32 var_v1_4;
    u32 var_v1_5;
    u32 var_v1_6;

    var_a0 = arg0;
    var_t1 = arg3;
    var_t3 = arg1;
    if (arg2 == 0) {
        if (var_a0 < var_t1) {
            if (var_t1 <= 0xFFFFU) {
                var_t0 = (var_t1 >= 0x100U) * 8;
            } else {
                var_t0 = 0x18;
                if (var_t1 <= 0xFFFFFFU) {
                    var_t0 = 0x10;
                }
            }
            temp_a2 = 0x20 - (*((arg3 >> var_t0) + D_800D6600) + var_t0);
            if (temp_a2 != 0) {
                var_t1 <<= temp_a2;
                var_a0 = (var_a0 << temp_a2) | (var_t3 >> (0x20 - temp_a2));
                var_t3 <<= temp_a2;
            }
            temp_a2_2 = var_t1 >> 0x10;
            temp_t0 = var_t1 & 0xFFFF;
            temp_lo = (var_a0 / temp_a2_2) * temp_t0;
            var_v1 = ((var_a0 % temp_a2_2) << 0x10) | (var_t3 >> 0x10);
            if (var_v1 < temp_lo) {
                var_v1 += var_t1;
                if ((var_v1 >= var_t1) && (var_v1 < temp_lo)) {
                    var_v1 += var_t1;
                }
            }
            temp_v1 = var_v1 - temp_lo;
            temp_lo_2 = (temp_v1 / temp_a2_2) * temp_t0;
            temp_v1_2 = ((temp_v1 % temp_a2_2) << 0x10) | (var_t3 & 0xFFFF);
            temp_v1_3 = temp_v1_2 + var_t1;
            if ((temp_v1_2 < temp_lo_2) && (temp_v1_3 >= var_t1) && (temp_v1_3 < temp_lo_2)) {

            }
            goto block_67;
        }
        var_v0 = var_t1 > 0xFFFFU;
        if (var_t1 == 0) {
            var_t1 = 1U / arg2;
            var_v0 = var_t1 > 0xFFFFU;
        }
        if (var_v0 == 0) {
            var_a2 = (var_t1 >= 0x100U) * 8;
        } else {
            var_a2 = 0x18;
            if (var_t1 <= 0xFFFFFFU) {
                var_a2 = 0x10;
            }
        }
        temp_a2_3 = 0x20 - (*((var_t1 >> var_a2) + D_800D6600) + var_a2);
        temp_a1 = 0x20 - temp_a2_3;
        if (temp_a2_3 == 0) {
            var_a0_2 = var_a0 - var_t1;
            var_t2 = 1;
        } else {
            var_t1 <<= temp_a2_3;
            temp_a3 = var_a0 >> temp_a1;
            temp_a0 = (var_a0 << temp_a2_3) | (var_t3 >> temp_a1);
            var_t3 <<= temp_a2_3;
            temp_a2_4 = var_t1 >> 0x10;
            var_t0_2 = temp_a3 / temp_a2_4;
            temp_a1_2 = var_t1 & 0xFFFF;
            temp_lo_3 = var_t0_2 * temp_a1_2;
            var_v1_2 = ((temp_a3 % temp_a2_4) << 0x10) | (temp_a0 >> 0x10);
            if (var_v1_2 < temp_lo_3) {
                var_v1_2 += var_t1;
                var_t0_2 -= 1;
                if ((var_v1_2 >= var_t1) && (var_v1_2 < temp_lo_3)) {
                    var_t0_2 -= 1;
                    var_v1_2 += var_t1;
                }
            }
            temp_v1_4 = var_v1_2 - temp_lo_3;
            var_a2_2 = temp_v1_4 / temp_a2_4;
            temp_lo_4 = var_a2_2 * temp_a1_2;
            var_v1_3 = ((temp_v1_4 % temp_a2_4) << 0x10) | (temp_a0 & 0xFFFF);
            var_v0_2 = var_t0_2 << 0x10;
            if (var_v1_3 < temp_lo_4) {
                var_v1_3 += var_t1;
                var_a2_2 -= 1;
                if (var_v1_3 >= var_t1) {
                    var_v0_2 = var_t0_2 << 0x10;
                    if (var_v1_3 < temp_lo_4) {
                        var_a2_2 -= 1;
                        var_v1_3 += var_t1;
                        goto block_33;
                    }
                } else {
block_33:
                    var_v0_2 = var_t0_2 << 0x10;
                }
            }
            var_t2 = var_v0_2 | var_a2_2;
            var_a0_2 = var_v1_3 - temp_lo_4;
        }
        temp_a2_5 = var_t1 >> 0x10;
        temp_t0_2 = var_t1 & 0xFFFF;
        temp_lo_5 = (var_a0_2 / temp_a2_5) * temp_t0_2;
        var_v1_4 = ((var_a0_2 % temp_a2_5) << 0x10) | (var_t3 >> 0x10);
        if (var_v1_4 < temp_lo_5) {
            var_v1_4 += var_t1;
            if ((var_v1_4 >= var_t1) && (var_v1_4 < temp_lo_5)) {
                var_v1_4 += var_t1;
            }
        }
        temp_v1_5 = var_v1_4 - temp_lo_5;
        temp_lo_6 = (temp_v1_5 / temp_a2_5) * temp_t0_2;
        temp_v1_6 = ((temp_v1_5 % temp_a2_5) << 0x10) | (var_t3 & 0xFFFF);
        temp_v1_7 = temp_v1_6 + var_t1;
        if ((temp_v1_6 < temp_lo_6) && (temp_v1_7 >= var_t1) && (temp_v1_7 < temp_lo_6)) {

        }
    } else {
        if (d1 > n1) {
            q0 = 0;
        } else {
            CLZ(bm, d1);
            if (bm == 0) {
                if (n1 > d1 || n0 >= d0) {
                    q0 = 1;
                    n1 -= d1;
                    n0 -= d0;
                } else {
                    q0 = 0;
                }
            } else {
                u32 m1, m0, n2;
                u64 prod;
                b = 32 - bm;
                d1 = (d1 << bm) | (d0 >> b);
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;
                UDIV(q0, n1, n2, n1, d1);
                {
                    DIu product;
                    product.ll = (u64)q0 * (u64)d0;
                    m1 = product.s.high;
                    m0 = product.s.low;
                }
                if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                    m0 -= d0;
                    q0--;
                    m1 -= d1;
                }
            }
        }
        q1 = 0;
    }
    return var_t2;
}
