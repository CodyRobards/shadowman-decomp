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

s32 func_80109918(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_80109A1C(s32, M2C_UNK);                /* extern */
extern f32 D_80074BC0;

void func_80251958(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 var_fv0;
    f32 var_fv0_2;
    u32 temp_v1;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s1, u32 *, 0);
    if (temp_v1 != 2) {
        if (temp_v1 >= 3U) {
            if (temp_v1 != 3) {
                return;
            }
            if (M2C_FIELD(temp_s1, u8 *, 9) != 0) {
                var_fv0 = M2C_FIELD(temp_s0, f32 *, 0x1C) + (M2C_FIELD(temp_s1, f32 *, 4) * D_80074BC0);
            } else {
                var_fv0 = M2C_FIELD(temp_s0, f32 *, 0x1C) - (M2C_FIELD(temp_s1, f32 *, 4) * D_80074BC0);
            }
            M2C_FIELD(temp_s0, f32 *, 0x1C) = var_fv0;
            temp_fv0 = M2C_FIELD(temp_s0, f32 *, 0x1C);
            temp_fv0f = *(f32 *)0x2032A0;
            if (temp_fv0f <= temp_fv0) {
                M2C_FIELD(temp_s0, f32 *, 0x1C) = (f32) (temp_fv0 - temp_fv0f);
            }
            if (M2C_FIELD(temp_s0, f32 *, 0x1C) < 0.0f) {
                M2C_FIELD(temp_s0, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x1C) + temp_fv0f);
            }
            temp_fv0_2 = M2C_FIELD(temp_s1, f32 *, 4) - *(f32 *)0x2032A4;
            temp_fv1 = *(f32 *)0x2032A8;
            M2C_FIELD(temp_s1, f32 *, 4) = temp_fv0_2;
            if (temp_fv0_2 < temp_fv1) {
                M2C_FIELD(temp_s1, f32 *, 4) = 0.0f;
            }
            temp_fv0f_2 = M2C_FIELD(temp_s1, f32 *, 4);
            if (temp_fv0f_2 < *(f32 *)0x2032AC) {
                M2C_FIELD(temp_s1, s8 *, 8) = 0;
                if (temp_fv0f_2 < temp_fv1) {
                    M2C_FIELD(temp_s1, u32 *, 0) = 1U;
                    func_80109A1C(M2C_FIELD(temp_s1, s32 *, 0xC), 2);
                    M2C_FIELD(temp_s1, s32 *, 0xC) = 0;
                }
            }
        } else {
            if (temp_v1 != 0) {
                return;
            }
            M2C_FIELD(temp_s1, u8 *, 9) = (u8) (M2C_FIELD(temp_s0, s16 *, 0x7A) == 1);
            M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
            M2C_FIELD(temp_s1, u32 *, 0) = 2U;
            M2C_FIELD(temp_s1, f32 *, 4) = *(f32 *)(f32 *)0x203298;
            M2C_FIELD(temp_s1, s8 *, 8) = 1;
            M2C_FIELD(temp_s1, s32 *, 0xC) = func_80109918(temp_s0 + 0x24, 0x7F, 0x192);
            goto block_9;
        }
    } else {
block_9:
        if (M2C_FIELD(temp_s1, u8 *, 9) != 0) {
            var_fv0_2 = M2C_FIELD(temp_s0, f32 *, 0x1C) + (M2C_FIELD(temp_s1, f32 *, 4) * D_80074BC0);
        } else {
            var_fv0_2 = M2C_FIELD(temp_s0, f32 *, 0x1C) - (M2C_FIELD(temp_s1, f32 *, 4) * D_80074BC0);
        }
        M2C_FIELD(temp_s0, f32 *, 0x1C) = var_fv0_2;
        temp_fv0_3 = M2C_FIELD(temp_s0, f32 *, 0x1C);
        temp_fv1_2 = *(f32 *)0x20329C;
        if (temp_fv1_2 <= temp_fv0_3) {
            M2C_FIELD(temp_s0, f32 *, 0x1C) = (f32) (temp_fv0_3 - temp_fv1_2);
        }
        temp_fv0f_3 = M2C_FIELD(temp_s0, f32 *, 0x1C);
        if (temp_fv0f_3 < 0.0f) {
            M2C_FIELD(temp_s0, f32 *, 0x1C) = (f32) (temp_fv0f_3 + temp_fv1_2);
        }
        if (M2C_FIELD(temp_s0, s16 *, 0x7A) == 1) {
            M2C_FIELD(temp_s1, u32 *, 0) = 3U;
        }
    }
}
