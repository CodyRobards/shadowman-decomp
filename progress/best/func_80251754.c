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
M2C_UNK func_8026E4CC(void *, s32);                 /* extern */
extern f32 D_80074BC0;

void func_80251754(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 var_fv0;
    f32 var_fv0_2;
    s16 temp_v1_2;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            if (temp_v1 != 2) {
                return;
            }
            temp_fv1 = M2C_FIELD(temp_s0, f32 *, 4);
            if (temp_fv1 < *(f32 *)0x203288) {
                M2C_FIELD(temp_s0, f32 *, 4) = (f32) (temp_fv1 + (D_80074BC0 * *(f32 *)0x20328C));
            }
            if (M2C_FIELD(temp_s0, u8 *, 8) != 0) {
                var_fv0 = M2C_FIELD(temp_s1, f32 *, 0x1C) + (M2C_FIELD(temp_s0, f32 *, 4) * D_80074BC0);
            } else {
                var_fv0 = M2C_FIELD(temp_s1, f32 *, 0x1C) - (M2C_FIELD(temp_s0, f32 *, 4) * D_80074BC0);
            }
            M2C_FIELD(temp_s1, f32 *, 0x1C) = var_fv0;
            temp_fv0 = M2C_FIELD(temp_s1, f32 *, 0x1C);
            temp_fv1_2 = *(f32 *)0x203290;
            if (temp_fv1_2 <= temp_fv0) {
                M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) (temp_fv0 - temp_fv1_2);
            }
            temp_fv0f = M2C_FIELD(temp_s1, f32 *, 0x1C);
            if (temp_fv0f < 0.0f) {
                M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) (temp_fv0f + temp_fv1_2);
            }
        } else {
            temp_v1_2 = M2C_FIELD(temp_s1, s16 *, 0x7A);
            if (temp_v1_2 != 2) {
                if (temp_v1_2 >= 3) {
                    if (temp_v1_2 != 3) {
                        M2C_FIELD(temp_s0, s32 *, 0) = 1;
                    } else {
                        var_fv0_2 = *(f32 *)0x203284;
                        M2C_FIELD(temp_s1, s16 *, 0x7A) = 1;
                        M2C_FIELD(temp_s0, u8 *, 8) = 1U;
                        goto block_12;
                    }
                } else {
                    if (temp_v1_2 >= 0) {
                        M2C_FIELD(temp_s0, u8 *, 8) = (u8) (temp_v1_2 == 1);
                        M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
                    }
                    goto block_13;
                }
            } else {
                var_fv0_2 = *(f32 *)0x203280;
                M2C_FIELD(temp_s1, s16 *, 0x7A) = 1;
                M2C_FIELD(temp_s0, u8 *, 8) = 0U;
block_12:
                M2C_FIELD(temp_s0, f32 *, 4) = var_fv0_2;
block_13:
                M2C_FIELD(temp_s0, s32 *, 0) = 1;
            }
            M2C_FIELD(temp_s0, s32 *, 0xC) = 0;
        }
    } else if (M2C_FIELD(temp_s1, s16 *, 0x7A) == temp_v1) {
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        M2C_FIELD(temp_s0, f32 *, 4) = 0.0f;
        M2C_FIELD(temp_s0, s32 *, 0xC) = func_80109918(temp_s1 + 0x24, 0x7F, 0x1CA);
        func_8026E4CC(temp_s1, M2C_FIELD(temp_s0, u8 *, 8) + 2);
    }
}
