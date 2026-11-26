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

s32 func_80113AD0();                                /* extern */
M2C_UNK func_8022DDD0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
void *func_802A3AD0(void *, s32);                   /* extern */
void *func_802A5EC4(void *, M2C_UNK *, M2C_UNK *, M2C_UNK, s32, s32); /* extern */
extern M2C_UNK D_21782C;
extern M2C_UNK D_80036B1C;
extern void *D_80045AA0;
extern M2C_UNK D_8007DB88;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x48, 0x4c, 0x58, 0x5c, 0x60, 0x64], gap at: 0x40. */
void func_802A4D64(void *arg0) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fs2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 var_fa0;
    f32 var_fv0;
    f32 var_fv0_2;
    f32 var_fv0_3;
    f32 var_fv0_4;
    f32 var_fv0f;
    s32 var_s1;
    u32 var_s3;
    void *temp_s4;
    void *temp_v0;
    void *temp_v0_2;

    temp_fv0 = (M2C_FIELD(arg0, f32 *, 0x54) * *(f32 *)0x2161C4) + *(f32 *)0x2161C8;
    temp_fv0f = *(f32 *)0x2161CC;
    if (temp_fv0f <= temp_fv0) {
        var_s1 = (s32) (temp_fv0 - temp_fv0f) | 0x80000000;
    } else {
        var_s1 = (s32) temp_fv0;
    }
    temp_fv0f_2 = M2C_FIELD(arg0, f32 *, 0xC);
    if (temp_fv0f_2 <= 0.0f) {
        temp_s4 = D_80045AA0;
        if (temp_s4 == NULL) {
            M2C_FIELD(arg0, s8 *, 0x73) = 2;
            M2C_FIELD(arg0, f32 *, 0x50) = 0.0f;
            M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
        } else {
            var_s3 = 0;
            if (var_s1 != 0) {
                temp_fs1 = *(f32 *)0x2161D0;
                temp_fs0f = *(f32 *)0x2161D4;
                temp_fs2 = *(f32 *)0x2161D8;
                temp_fs0 = *(f32 *)0x2161DC;
                do {
                    sp18 = func_8022EBE8(temp_fs1);
                    sp1C = func_8022EC3C(*(f32 *)0x2161E0);
                    sp20 = func_8022EBE8(temp_fs1);
                    temp_v0 = func_802A3AD0(arg0, func_80113AD0() % 2);
                    if (temp_v0 != NULL) {
                        M2C_FIELD(temp_v0, f32 *, 0x18) = sp18;
                        M2C_FIELD(temp_v0, f32 *, 0x1C) = sp1C;
                        M2C_FIELD(temp_v0, f32 *, 0x20) = sp20;
                    }
                    temp_v0_2 = func_802A5EC4(arg0, &D_80036B1C, &D_21782C, 0, 1, 0);
                    if (temp_v0_2 != NULL) {
                        if ((u32) var_s1 >= 5U) {
                            temp_fv0_2 = func_8022EBE8(*(f32 *)0x2161E4);
                            M2C_FIELD(temp_v0_2, f32 *, 0x6C) = temp_fv0_2;
                            if (temp_fv0_2 < 0.0f) {
                                var_fv0 = temp_fv0_2 - temp_fs0f;
                            } else {
                                var_fv0 = temp_fv0_2 + temp_fs0f;
                            }
                            M2C_FIELD(temp_v0_2, f32 *, 0x6C) = var_fv0;
                            M2C_FIELD(temp_v0_2, f32 *, 0x70) = *(f32 *)(f32 *)0x2161E8;
                            temp_fv0_3 = func_8022EBE8(*(f32 *)0x2161EC);
                            M2C_FIELD(temp_v0_2, f32 *, 0x74) = temp_fv0_3;
                            if (temp_fv0_3 < 0.0f) {
                                var_fv0_2 = temp_fv0_3 - temp_fs0f;
                            } else {
                                var_fv0_2 = temp_fv0_3 + temp_fs0f;
                            }
                            M2C_FIELD(temp_v0_2, f32 *, 0x74) = var_fv0_2;
                            var_fv0f = M2C_FIELD(temp_v0_2, f32 *, 0x54) + func_8022EBE8(temp_fs2);
                            var_fa0 = temp_fs2;
                        } else {
                            temp_fv0_4 = func_8022EBE8(*(f32 *)0x2161F0);
                            M2C_FIELD(temp_v0_2, f32 *, 0x6C) = temp_fv0_4;
                            if (temp_fv0_4 < 0.0f) {
                                var_fv0_3 = temp_fv0_4 - temp_fs0;
                            } else {
                                var_fv0_3 = temp_fv0_4 + temp_fs0;
                            }
                            M2C_FIELD(temp_v0_2, f32 *, 0x6C) = var_fv0_3;
                            M2C_FIELD(temp_v0_2, f32 *, 0x70) = *(f32 *)(f32 *)0x2161F4;
                            temp_fv0_5 = func_8022EBE8(*(f32 *)0x2161F8);
                            M2C_FIELD(temp_v0_2, f32 *, 0x74) = temp_fv0_5;
                            if (temp_fv0_5 < 0.0f) {
                                var_fv0_4 = temp_fv0_5 - temp_fs0;
                            } else {
                                var_fv0_4 = temp_fv0_5 + temp_fs0;
                            }
                            M2C_FIELD(temp_v0_2, f32 *, 0x74) = var_fv0_4;
                            var_fv0f = M2C_FIELD(temp_v0_2, f32 *, 0x54) + func_8022EBE8(temp_fs1);
                            var_fa0 = temp_fs1;
                        }
                        M2C_FIELD(temp_v0_2, f32 *, 0x54) = var_fv0f;
                        M2C_FIELD(temp_v0_2, f32 *, 0x5C) = (f32) (M2C_FIELD(temp_v0_2, f32 *, 0x5C) + func_8022EBE8(var_fa0));
                        M2C_FIELD(temp_v0_2, f32 *, 0x58) = (f32) (M2C_FIELD(temp_v0_2, f32 *, 0x58) + (func_8022EC3C(*(f32 *)0x2161FC) + *(f32 *)0x216200));
                        M2C_FIELD(temp_v0_2, s32 *, 0x60) = (s32) M2C_FIELD(temp_s4, s32 *, 0);
                        M2C_FIELD(temp_v0_2, s32 *, 0x64) = (s32) M2C_FIELD(temp_s4, s32 *, 4);
                        M2C_FIELD(temp_v0_2, s32 *, 0x68) = (s32) M2C_FIELD(temp_s4, s32 *, 8);
                        M2C_FIELD(temp_v0_2, u8 *, 0x50) = (u8) (M2C_FIELD(temp_v0_2, u8 *, 0x50) | 4);
                    }
                    var_s3 += 1;
                } while (var_s3 < (u32) var_s1);
            }
        }
        if ((u32) var_s1 >= 5U) {
            M2C_FIELD(arg0, f32 *, 0xC) = *(f32 *)(f32 *)0x216204;
        } else {
            M2C_FIELD(arg0, f32 *, 0xC) = *(f32 *)(f32 *)0x216208;
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) (temp_fv0f_2 - M2C_FIELD(&D_8007DB88, f32 *, 4));
    }
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) (M2C_FIELD(arg0, f32 *, 0x54) + M2C_FIELD(&D_8007DB88, f32 *, 4));
    if (M2C_FIELD(arg0, s8 *, 0x73) == 2) {
        func_8022DDD0(1, 5, 0xFF, 0xFF, 0xFF);
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0x50) = 0.0f;
    }
}
