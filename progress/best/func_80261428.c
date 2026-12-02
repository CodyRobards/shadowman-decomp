#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_80262088();
extern char D_20B440[];
extern s32 D_80030C50;
extern s32 D_80030FC0;
extern s32 D_80075F14;

void func_80261428(s32 arg0, s32 arg1) {
char *__repair_addr;

    s32 (*temp_v0_2)(s32, s32, s32);
    char *var_a0;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s2;
    u32 var_a1;
    u32 var_a2;
    void *var_s1;

    var_s2 = arg1;
    var_s0 = 0;
    if (arg0 > 0) {
        do { do { var_s1 = arg1 + 0x20; } while (0); } while (0);
        do {
            var_a0 = D_20B440;
            do { var_a2 = 0; } while (0);
            var_a1 = 0;
            D_80030C50 += 1;
            for (;;) {
                if ((*(s32 *)((s8 *)var_s1 + 0)) == (*(s32 *)((s8 *)var_a0 + 0))) {
                    temp_v0 = (*(s32 *)((s8 *)var_a0 + 0xC));
                    if (temp_v0 != -1) {
                        (*(s32 *)((s8 *)var_s1 + (-8))) = temp_v0;
                    }
                    temp_v0_2 = (*(s32 (**)(s32, s32, s32))((s8 *)var_a0 + 8));
                    if (temp_v0_2 != NULL) {
                        temp_v0_2(var_s2, (*(s32 *)((s8 *)var_a0 + 4)), 1);
                    }
                    do { var_a2 = 1; } while (0);
                } else {
                    var_a1 += 1;
                    var_a0 += 0x10;
                    if (var_a1 < 0x280U) {
                        continue;
                    }
                }
                break;
            }
            var_s0 += 1;
            if (var_a2 == 0) {
                var_s0_2 = 0;
                if (D_80030FC0 > 0) {
__repair_addr = (char *)((s8 *)var_s1 + 0);

loop_14:
                    if ((*(s32 *)(__repair_addr)) == *(s32 *)((var_s0_2 * 4) + D_80075F14)) {
                        func_80262088(var_s2, var_s0_2, var_a2);
                        var_s0 = var_s0_2 + 1;
                    } else {
                        var_s0_2 += 1;
                        if (var_s0_2 >= D_80030FC0) {
                            goto block_19;
                        }
                        goto loop_14;
                    }
                } else {
block_19:
                    var_s0 = var_s0_2 + 1;
                }
            }
            var_s1 += 0x28;
            var_s2 += 0x28;
        } while (var_s0 < arg0);
    }
}
