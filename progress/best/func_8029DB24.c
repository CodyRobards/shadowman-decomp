/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

void *func_8021E37C(s32);                           /* extern */
M2C_UNK func_80222D10(void *, u32, M2C_UNK, M2C_UNK *, void *); /* extern */
extern M2C_UNK *D_8002C1B0;
extern M2C_UNK D_80036B9C;
extern s32 *D_8007BB24;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x48, 0x4c], gap at: 0x40. */
void func_8029DB24(void *arg0) {
    s32 unksp1B;
    s32 sp18;
    M2C_UNK *var_v0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f11;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f11;
    f32 var_f2_2;
    f32 var_f4;
    f32 var_f5;
    f32 var_f6;
    f32 var_f9;
    f64 var_f2;
    s32 temp_s0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_t1;
    u32 var_a1_2;
    u32 var_s2;
    u32 var_s3;
    u32 var_t2;
    void *temp_a0;
    void *temp_a2;
    void *temp_a3;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1_2;
    void *var_a2;
    void *var_s1;
    void *var_t0;

    if (D_8007BB24 != NULL) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x58);
        temp_f9 = *(f32 *)0x215D00;
        temp_a2 = D_8007BB24 + ((M2C_FIELD(arg0, s8 *, 0x73) * 0x1E04) + 8);
        M2C_FIELD(arg0, f32 *, 0x58) = (f32) (temp_f0 + *(f32 *)0x215CFC);
        if (temp_f9 <= temp_f0) {
            M2C_FIELD(arg0, f32 *, 0x58) = temp_f9;
        }
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x58);
        temp_f9_2 = *(f32 *)0x215D04;
        if (temp_f9_2 <= temp_f0_2) {
            var_s2 = ((s32) (temp_f0_2 - temp_f9_2) | 0x80000000) - 1;
        } else {
            var_s2 = (s32) temp_f0_2 - 1;
        }
        if (var_s2 >= 2U) {
            temp_f11 = M2C_FIELD(arg0, f32 *, 0x50);
            if (temp_f11 != *(f32 *)0x215D08) {
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x54);
                var_v0 = (M2C_UNK *)0x80030000;
                if (temp_f2 != 0.0f) {
                    var_f0 = (temp_f2 / temp_f11) * *(f32 *)0x215D0C;
                    goto block_13;
                }
            } else {
                var_f0 = *(f32 *)0x215D10;
                var_v0 = &D_80036B9C;
block_13:
                temp_f9_3 = *(f32 *)0x215D14;
                D_8002C1B0 = var_v0;
                if (!(temp_f9_3 <= var_f0)) {
                    var_a1 = (s32) var_f0;
                } else {
                    var_a1 = (s32) (var_f0 - temp_f9_3) | 0x80000000;
                }
                temp_v1 = var_s2 + 1;
                var_f2 = (f64) temp_v1;
                sp18 = var_a1;
                temp_f21 = (M2C_FIELD(temp_a2, f32 *, 0x1E00) + *(f32 *)0x215D18) * M2C_FIELD(arg0, f32 *, 0x4C) * *(f32 *)0x215D1C;
                temp_s0 = unksp1B + 0x6415DA00;
                if (temp_v1 < 0) {
                    var_f2 += *(f64 *)0x215D20;
                }
                temp_f20 = temp_f21 / (f32) var_f2;
                var_s3 = 0;
                var_s1 = temp_a2;
loop_19:
                temp_v0 = func_8021E37C(var_s2 * 4);
                var_f11 = temp_f21;
                if (temp_v0 != NULL) {
                    var_t2 = 0;
                    var_t1 = *D_8007BB24;
                    var_a1_2 = 0;
                    temp_v0_2 = var_s1 + (var_t1 * 0xC);
                    var_f9 = M2C_FIELD(temp_v0_2, f32 *, 0);
                    var_f2_2 = M2C_FIELD(temp_v0_2, f32 *, 4);
                    var_f0_2 = M2C_FIELD(temp_v0_2, f32 *, 8);
                    var_f6 = var_f9;
                    var_f5 = var_f2_2;
                    var_f4 = var_f0_2;
                    if (var_s2 != 0) {
                        var_a2 = temp_v0;
                        var_t0 = temp_v0_2;
                        __repair_rows: {
                            var_t0 += 0xC;
                            var_t1 += 1;
                            M2C_FIELD(var_a2, s16 *, 0) = (s16) (s32) var_f9;
                            M2C_FIELD(var_a2, s16 *, 2) = (s16) (s32) var_f2_2;
                            M2C_FIELD(var_a2, s16 *, 4) = (s16) (s32) var_f0_2;
                            temp_a3 = var_a2 + 0x10;
                            M2C_FIELD(var_a2, s16 *, 0x10) = (s16) (s32) var_f6;
                            M2C_FIELD(temp_a3, s16 *, 2) = (s16) (s32) var_f5;
                            M2C_FIELD(temp_a3, s16 *, 4) = (s16) (s32) var_f4;
                            if (var_t1 == 0x1E) {
                                var_t0 = var_s1;
                                var_t1 = 0;
                            }
                            var_f11 -= temp_f20;
                            temp_f9_4 = M2C_FIELD(var_t0, f32 *, 0);
                            temp_f2_2 = M2C_FIELD(var_t0, f32 *, 4);
                            var_f9 = temp_f9_4 + var_f11;
                            temp_f0_3 = M2C_FIELD(var_t0, f32 *, 8);
                            var_f2_2 = temp_f2_2 + var_f11;
                            var_f0_2 = temp_f0_3 + var_f11;
                            var_f6 = temp_f9_4 - var_f11;
                            var_t2 += 1;
                            var_a1_2 += 4;
                            var_f5 = temp_f2_2 - var_f11;
                            temp_a0 = var_a2 + 0x20;
                            temp_v1_2 = var_a2 + 0x30;
                            var_f4 = temp_f0_3 - var_f11;
                            M2C_FIELD(var_a2, s16 *, 0x20) = (s16) (s32) var_f6;
                            M2C_FIELD(temp_a0, s16 *, 2) = (s16) (s32) var_f5;
                            M2C_FIELD(temp_a0, s16 *, 4) = (s16) (s32) var_f4;
                            M2C_FIELD(var_a2, s16 *, 0x30) = (s16) (s32) var_f9;
                            M2C_FIELD(temp_v1_2, s16 *, 2) = (s16) (s32) var_f2_2;
                            M2C_FIELD(temp_v1_2, s16 *, 4) = (s16) (s32) var_f0_2;
                            M2C_FIELD(var_a2, s16 *, 6) = 0;
                            M2C_FIELD(var_a2, s16 *, 0xA) = 0;
                            M2C_FIELD(var_a2, s16 *, 8) = 0;
                            M2C_FIELD(var_a2, s32 *, 0xC) = temp_s0;
                            var_a2 += 0x40;
                            M2C_FIELD(temp_a3, s16 *, 6) = 0;
                            M2C_FIELD(temp_a3, s16 *, 0xA) = 0;
                            M2C_FIELD(temp_a3, s16 *, 8) = 0;
                            M2C_FIELD(temp_a3, s32 *, 0xC) = temp_s0;
                            M2C_FIELD(temp_a0, s16 *, 6) = 0;
                            M2C_FIELD(temp_a0, s16 *, 0xA) = 0;
                            M2C_FIELD(temp_a0, s16 *, 8) = 0;
                            M2C_FIELD(temp_a0, s32 *, 0xC) = temp_s0;
                            M2C_FIELD(temp_v1_2, s16 *, 6) = 0;
                            M2C_FIELD(temp_v1_2, s16 *, 0xA) = 0;
                            M2C_FIELD(temp_v1_2, s16 *, 8) = 0;
                            M2C_FIELD(temp_v1_2, s32 *, 0xC) = temp_s0;
                        }
if (var_t2 < var_s2) goto __repair_rows;
                    }
                    var_s3 += 1;
                    var_s1 += 0x300;
                    func_80222D10(temp_v0, var_a1_2, 4, D_8002C1B0, arg0);
                    if (var_s3 < 0xAU) {
                        goto loop_19;
                    }
                }
            }
        }
    }
}
