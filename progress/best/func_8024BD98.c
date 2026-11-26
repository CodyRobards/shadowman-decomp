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
s32 func_8026E2F4(M2C_UNK);                         /* extern */

void func_8024BD98(void *arg0) {
    f32 temp_fs0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 var_fv0;
    f32 var_fv0_2;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if ((M2C_FIELD(temp_s0, s16 *, 0x7A) == 1) || (func_8026E2F4(0xA4) != 0)) {
        var_fv0 = M2C_FIELD(temp_s0, f32 *, 0x1C);
        temp_fv0f = *(f32 *)0x202E98;
        temp_s1 = M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0x68), M2C_UNK **, 0x10);
        if (var_fv0 < temp_fv0f) {
            __repair_rows: {
                var_fv0 += *(f32 *)0x202E9C;
                M2C_FIELD(temp_s0, f32 *, 0x1C) = var_fv0;
            }
if (var_fv0 < temp_fv0f) goto __repair_rows;
            var_fv0 = M2C_FIELD(temp_s0, f32 *, 0x1C);
        }
        temp_fv0f_2 = *(f32 *)0x202EA0;
        if (temp_fv0f_2 < var_fv0) {
            do {
                var_fv0 -= temp_fv0f_2;
                M2C_FIELD(temp_s0, f32 *, 0x1C) = var_fv0;
            } while (temp_fv0f_2 < var_fv0);
        }
        if (!(M2C_FIELD(temp_s0, f32 *, 0x1C) > 0.0f)) {
            M2C_FIELD(temp_s1, f32 *, 0x18) = 0.0f;
            M2C_FIELD(temp_s0, f32 *, 0x1C) = 0.0f;
            M2C_FIELD(temp_s1, f32 *, 0x1C) = *(f32 *)(f32 *)0x202EB0;
            if (func_80113AD0() & 1) {
                var_fv0_2 = M2C_FIELD(temp_s1, f32 *, 0x1C) + *(f32 *)0x202EB4;
            } else {
                var_fv0_2 = M2C_FIELD(temp_s1, f32 *, 0x1C) - *(f32 *)0x202EB8;
            }
            M2C_FIELD(temp_s1, f32 *, 0x1C) = var_fv0_2;
        } else {
            temp_fs0 = *(f32 *)0x202EA4;
            M2C_FIELD(temp_s1, f32 *, 0x18) = *(f32 *)(f32 *)0x202EA8;
            M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x1C) + temp_fs0);
            if (func_80113AD0() & 1) {
                M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x1C) + temp_fs0);
            }
            temp_fv0f_3 = *(f32 *)0x202EAC;
            if (temp_fv0f_3 < M2C_FIELD(temp_s1, f32 *, 0x1C)) {
                M2C_FIELD(temp_s1, f32 *, 0x1C) = temp_fv0f_3;
            }
        }
    }
}
