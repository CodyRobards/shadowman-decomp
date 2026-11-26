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

M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
s32 func_80109450(s16, M2C_UNK, void *);            /* extern */
M2C_UNK func_80109A78(s32);                         /* extern */
M2C_UNK func_8026E26C(M2C_UNK);                     /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */

void func_802530D0(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f4;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0xC) = func_80109450(M2C_FIELD(temp_s0, s16 *, 0xE), 0x177, temp_s1 + 0x24);
            var_f4 = (M2C_FIELD(temp_s0, f32 *, 4) - M2C_FIELD(temp_s1, f32 *, 0x1C)) * *(f32 *)0x20335C;
            if (var_f4 < 0.0f) {
                temp_f0 = *(f32 *)0x203360;
                if (var_f4 < temp_f0) {
                    var_f4 = temp_f0;
                }
                temp_f2 = M2C_FIELD(temp_s0, f32 *, 8);
                if (!(var_f4 < temp_f2)) {
                    M2C_FIELD(temp_s0, f32 *, 8) = var_f4;
                } else {
                    M2C_FIELD(temp_s0, f32 *, 8) = (f32) (temp_f2 - *(f32 *)0x203364);
                }
            } else {
                temp_f0_2 = *(f32 *)0x203368;
                if (temp_f0_2 < var_f4) {
                    var_f4 = temp_f0_2;
                }
                temp_f2_2 = M2C_FIELD(temp_s0, f32 *, 8);
                if (!(temp_f2_2 < var_f4)) {
                    M2C_FIELD(temp_s0, f32 *, 8) = var_f4;
                } else {
                    M2C_FIELD(temp_s0, f32 *, 8) = (f32) (temp_f2_2 + *(f32 *)0x20336C);
                }
            }
            temp_f2_3 = M2C_FIELD(temp_s1, f32 *, 0x1C);
            if (fabs((f64) (M2C_FIELD(temp_s0, f32 *, 4) - temp_f2_3)) < *(f64 *)0x203370) {
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
                M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) M2C_FIELD(temp_s0, f32 *, 4);
                func_8026E26C(0x2D);
                func_80109A78(M2C_FIELD(temp_s0, s32 *, 0xC));
                func_80109318(0x178, temp_s1 + 0x24, 0);
                return;
            }
            var_f0 = temp_f2_3 + M2C_FIELD(temp_s0, f32 *, 8);
            goto block_31;
        }
        if (temp_v1 != 0) {
            return;
        }
        var_f0_2 = *(f32 *)0x203354;
        if (M2C_FIELD(arg0, s16 *, 0x14) == 0xBE) {
            var_f0_2 = *(f32 *)0x203358;
        }
        M2C_FIELD(temp_s0, f32 *, 4) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x1C) + var_f0_2);
        if (func_8026E2F4(0x2D) != 0) {
            var_f0 = M2C_FIELD(temp_s0, f32 *, 4);
            M2C_FIELD(temp_s0, s32 *, 0) = 3;
block_31:
            M2C_FIELD(temp_s1, f32 *, 0x1C) = var_f0;
        } else {
            M2C_FIELD(temp_s0, s32 *, 0) = 1;
        }
    } else if (func_8026E2F4(0x2D) != 0) {
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        M2C_FIELD(temp_s0, f32 *, 8) = 0.0f;
        M2C_FIELD(temp_s0, s32 *, 0xC) = -1;
    }
}
